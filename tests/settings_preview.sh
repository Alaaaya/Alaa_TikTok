#!/bin/bash
set -euo pipefail
LOCAL_FLAGS=""
if [ "${1:-}" = '--local-only' ]; then
  LOCAL_FLAGS="-DRC67_REMOTE_ENABLED=0"
  shift
  set -- --glass-only "$@"
fi
python3 tests/settings_preview.py
SDK=$(xcrun --sdk iphonesimulator --show-sdk-path)
ARCH=$(uname -m)
APP=/tmp/JokerPreview.app
mkdir -p "$APP"
cp tests/player-fixture.mp4 "$APP/player-fixture.mp4"
mkdir -p /tmp/joker-minizip
for src in vendor/ZipArchive/minizip/*.c vendor/ZipArchive/minizip/compat/*.c; do
  clang -isysroot "$SDK" -target "$ARCH-apple-ios15.0-simulator" -DHAVE_WZAES -DHAVE_PKCRYPT -DHAVE_ARC4RANDOM_BUF -DHAVE_ICONV -DHAVE_INTTYPES_H -DHAVE_STDINT_H -DHAVE_ZLIB -DZLIB_COMPAT -Ivendor/ZipArchive/minizip -c "$src" -o "/tmp/joker-minizip/$(basename "$src").o"
done
python3 tests/pack_fixtures.py "$APP"
clang $LOCAL_FLAGS -fobjc-arc -Wno-deprecated-declarations -Wno-incompatible-pointer-types -isysroot "$SDK" -target "$ARCH-apple-ios15.0-simulator"  tests/SettingsPreview.m /tmp/joker-minizip/*.o -lz -liconv -framework AVFoundation -framework CoreMedia -framework Security -framework UIKit -framework Foundation -framework Photos -framework PhotosUI  -framework UniformTypeIdentifiers -framework CoreGraphics -framework QuartzCore -framework ImageIO -o "$APP/JokerPreview"
cat > "$APP/Info.plist" <<'EOF'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
<key>CFBundleIdentifier</key><string>test.joker.preview</string>
<key>CFBundleExecutable</key><string>JokerPreview</string>
<key>CFBundleName</key><string>JokerPreview</string>
<key>CFBundleVersion</key><string>1</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>LSRequiresIPhoneOS</key><true/>
<key>UIDeviceFamily</key><array><integer>1</integer></array>
<key>UILaunchScreen</key><dict/>
</dict></plist>
EOF
UDID=$(xcrun simctl list devices available -j | python3 -c 'import json,sys;d=json.load(sys.stdin);print(next(x["udid"] for devices in d["devices"].values() for x in devices if "iPhone" in x["name"]))')
python3 tests/bounded_simctl.py 90 boot "$UDID" || true
python3 tests/bounded_simctl.py 480 bootstatus "$UDID" -b
python3 tests/bounded_simctl.py 120 spawn "$UDID" defaults write NSGlobalDomain AppleLanguages -array ar
python3 tests/bounded_simctl.py 120 spawn "$UDID" defaults write NSGlobalDomain AppleLocale ar_SA
python3 tests/bounded_simctl.py 120 install "$UDID" "$APP"
# Actual simulator compositor recording, not a claimed device FPS benchmark.
xcrun simctl io "$UDID" recordVideo --codec=h264 /tmp/joker62-fixture.mp4 >/tmp/joker62-video.log 2>&1 &
VIDEO_PID=$!
capture_fixture() {
  kill -INT "$VIDEO_PID" 2>/dev/null || true
  # simctl recordVideo can acknowledge SIGINT without exiting on CI. Never
  # let evidence capture block a completed test suite indefinitely.
  for attempt in {1..25}; do
    kill -0 "$VIDEO_PID" 2>/dev/null || break
    sleep 0.2
  done
  kill -TERM "$VIDEO_PID" 2>/dev/null || true
  for attempt in {1..10}; do
    kill -0 "$VIDEO_PID" 2>/dev/null || break
    sleep 0.2
  done
  kill -KILL "$VIDEO_PID" 2>/dev/null || true
  wait "$VIDEO_PID" 2>/dev/null || true
  mkdir -p settings-shots
  cp /tmp/joker62-fixture.mp4 settings-shots/62-simulator-fixture.mp4 2>/dev/null || true
  cp /tmp/joker-preview.log settings-shots/test-log.txt 2>/dev/null || true
  local container
  container=$(xcrun simctl get_app_container "$UDID" test.joker.preview data) || return 0
  cp "$container/Documents/shots/"*.png settings-shots/ 2>/dev/null || true
}
finish_fixture() {
  local status=$?
  trap - EXIT
  capture_fixture || true
  if [ "$status" -ne 0 ]; then
    python3 tests/picker_failure_diagnostics.py "$UDID" || true
  fi
  exit "$status"
}
trap finish_fixture EXIT
set +e
python3 tests/bounded_simctl.py 240 launch --console "$UDID" test.joker.preview "$@" 2>&1 | tee /tmp/joker-preview.log
LAUNCH_STATUS=${PIPESTATUS[0]}
# simctl may return zero even when the app exits with an assertion failure.
# Never start modal fixtures after a failed synthetic launch.
if grep -q 'FAIL ' /tmp/joker-preview.log; then LAUNCH_STATUS=1; fi
if [ "$LAUNCH_STATUS" -eq 0 ] && [ -z "${1:-}" ]; then
  # Fresh process, same production controller and strict modal assertions.
  python3 tests/bounded_simctl.py 120 launch --console "$UDID" test.joker.preview --native-presentations-only 2>&1 | tee -a /tmp/joker-preview.log
  LAUNCH_STATUS=${PIPESTATUS[0]}
fi
set -e
if [ "$LAUNCH_STATUS" -ne 0 ]; then
  exit "$LAUNCH_STATUS"
fi
! grep -q 'FAIL ' /tmp/joker-preview.log
if [ "${1:-}" = '--glass-only' ]; then
  grep -q 'PASS UIKit glass/caption/arrow targeted smoke' /tmp/joker-preview.log
elif [ "${1:-}" = '--roam-only' ]; then
  grep -q 'PASS UIKit roaming targeted smoke' /tmp/joker-preview.log
else
  grep -q 'PASS UIKit synthetic grid/category/back/layout/art persistence smoke' /tmp/joker-preview.log
  grep -q 'PASS UIKit real native presentations smoke' /tmp/joker-preview.log
  grep -q 'PASS UIKit grid/category/back/layout/art persistence smoke' /tmp/joker-preview.log
fi
CONTAINER=$(xcrun simctl get_app_container "$UDID" test.joker.preview data)
mkdir -p settings-shots
cp "$CONTAINER/Documents/shots/"*.png settings-shots/

cp /tmp/joker62-fixture.mp4 settings-shots/62-simulator-fixture.mp4 2>/dev/null || true
