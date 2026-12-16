#!/bin/bash
set -euo pipefail
SDK=$(xcrun --sdk iphonesimulator --show-sdk-path)
ARCH=$(uname -m)
APP=/tmp/Reference69.app
mkdir -p "$APP" settings-shots/reference69
cp /tmp/AlaaLaunchSmoke.app/LaunchTweak.dylib "$APP/LaunchTweak.dylib"
clang -isysroot "$SDK" -target "$ARCH-apple-ios15.0-simulator" -fobjc-arc -Wno-deprecated-declarations tests/Reference69Smoke.m -framework Foundation -framework CoreGraphics -framework UIKit -framework QuartzCore -o "$APP/Reference69"
cat > "$APP/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0"><dict>
<key>CFBundleIdentifier</key><string>test.alaa.reference69</string>
<key>CFBundleExecutable</key><string>Reference69</string>
<key>CFBundleName</key><string>Reference69</string>
<key>CFBundleVersion</key><string>1</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>LSRequiresIPhoneOS</key><true/>
<key>UIDeviceFamily</key><array><integer>1</integer></array>
<key>UILaunchScreen</key><dict/>
</dict></plist>
PLIST
codesign --force --sign - "$APP/LaunchTweak.dylib"
codesign --force --sign - "$APP"
UDID=$(xcrun simctl list devices available -j | python3 -c 'import json,sys;d=json.load(sys.stdin);print(next(x["udid"] for devices in d["devices"].values() for x in devices if "iPhone" in x["name"]))')
# Preserve rendered evidence even when a strict native assertion exits early.
collect_reference69_shots() {
  local status=$?
  if [ "$status" -ne 0 ]; then python3 tests/picker_failure_diagnostics.py "$UDID" || true; fi
  mkdir -p settings-shots/reference69/crash-reports
  find "$HOME/Library/Logs/DiagnosticReports" -maxdepth 1 -name 'Reference69*' -exec cp {} settings-shots/reference69/crash-reports/ \; 2>/dev/null || true
  local container
  container=$(xcrun simctl get_app_container "$UDID" test.alaa.reference69 data) || return 0
  if [ -d "$container/Documents/shots" ]; then
    find "$container/Documents/shots" -name '*.png' -exec cp {} settings-shots/reference69/ \;
  fi
}
trap collect_reference69_shots EXIT
python3 tests/bounded_simctl.py 120 install "$UDID" "$APP"
for mode in --settings-default --settings-off-relaunch --settings-on-relaunch --settings-zero-relaunch; do
  python3 tests/bounded_simctl.py 150 launch --console "$UDID" test.alaa.reference69 "$mode" 2>&1 | tee -a settings-shots/reference69/settings-log.txt
done
! grep -q 'FAIL ' settings-shots/reference69/settings-log.txt
test "$(grep -c 'PASS Reference69 TikDog settings' settings-shots/reference69/settings-log.txt)" -eq 4
python3 tests/bounded_simctl.py 150 launch --console "$UDID" test.alaa.reference69 --scroll-idle 2>&1 | tee settings-shots/reference69/scroll-idle-log.txt
! grep -q 'FAIL ' settings-shots/reference69/scroll-idle-log.txt
grep -q 'PASS Reference69 scroll idle restore' settings-shots/reference69/scroll-idle-log.txt
python3 tests/bounded_simctl.py 150 launch --console "$UDID" test.alaa.reference69 2>&1 | tee settings-shots/reference69/test-log.txt
! grep -q 'FAIL ' settings-shots/reference69/test-log.txt
grep -q 'PASS Reference69 production layout, native routing, reuse and restoration' settings-shots/reference69/test-log.txt
CONTAINER=$(xcrun simctl get_app_container "$UDID" test.alaa.reference69 data)
cp "$CONTAINER/Documents/shots/"*.png settings-shots/reference69/
