#!/bin/bash
# Reels v2: build the REAL tweak for the iOS simulator twice (base commit = "before",
# this branch = "after"), load each into a native-like TikTok fixture, run assertions
# and capture compositor screenshots (xcrun simctl io screenshot) at 430x932 points.
set -euo pipefail
ROOT=$(pwd)
BASE=${REELSV2_BASE:-9909689}
OUT=settings-shots/reelsv2
mkdir -p "$OUT"
SDK=$(xcrun --sdk iphonesimulator --show-sdk-path)
ARCH=$(uname -m)
echo "Simulator SDK: $SDK"
build_tweak() { # $1 source dir, $2 output dylib
  local src=$1 out=$2 obj
  obj=$(mktemp -d)
  (cd "$src" && perl "$ROOT/theos/bin/logos.pl" -c generator=internal Tweak.x > "$obj/Tweak.m")
  local CF=(-isysroot "$SDK" -target "$ARCH-apple-ios15.0-simulator" -DHAVE_WZAES -DHAVE_PKCRYPT -DHAVE_ARC4RANDOM_BUF -DHAVE_ICONV -DHAVE_INTTYPES_H -DHAVE_STDINT_H -DHAVE_ZLIB -DZLIB_COMPAT -I"$src" -I"$src/vendor/ZipArchive/minizip")
  for c in "$src"/vendor/ZipArchive/minizip/*.c "$src"/vendor/ZipArchive/minizip/compat/*.c; do clang "${CF[@]}" -c "$c" -o "$obj/$(basename "$c").o"; done
  clang "${CF[@]}" -fobjc-arc -Wno-unguarded-availability-new -Wno-deprecated-declarations -dynamiclib "$obj/Tweak.m" "$obj"/*.o -lz -liconv \
    -framework Foundation -framework CoreGraphics -framework UIKit -framework QuartzCore -framework AVFoundation -framework MetalKit -framework Photos -framework PhotosUI \
    -framework UniformTypeIdentifiers -framework ImageIO -framework CoreMedia -framework CoreVideo -framework Security -o "$out"
}
APP=/tmp/ReelsV2.app
rm -rf "$APP" /tmp/reelsv2-before
mkdir -p "$APP/en.lproj" "$APP/ar.lproj"
echo '"CFBundleName" = "ReelsV2";' > "$APP/en.lproj/InfoPlist.strings"; cp "$APP/en.lproj/InfoPlist.strings" "$APP/ar.lproj/"
build_tweak "$ROOT" "$APP/After.dylib"
git worktree add -f /tmp/reelsv2-before "$BASE"
build_tweak /tmp/reelsv2-before "$APP/Before.dylib"
cp tests/fixtures/reelsv2-frame.jpg tests/fixtures/reelsv2-cover.jpg "$APP/"
clang -isysroot "$SDK" -target "$ARCH-apple-ios15.0-simulator" -fobjc-arc -Wno-deprecated-declarations tests/ReelsV2Smoke.m -framework Foundation -framework CoreGraphics -framework UIKit -framework QuartzCore -o "$APP/ReelsV2"
cat > "$APP/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0"><dict>
<key>CFBundleIdentifier</key><string>test.alaa.reelsv2</string>
<key>CFBundleExecutable</key><string>ReelsV2</string>
<key>CFBundleName</key><string>ReelsV2</string>
<key>CFBundleVersion</key><string>1</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleDevelopmentRegion</key><string>en</string>
<key>CFBundleLocalizations</key><array><string>en</string><string>ar</string></array>
<key>LSRequiresIPhoneOS</key><true/>
<key>UIDeviceFamily</key><array><integer>1</integer></array>
<key>UILaunchScreen</key><dict/>
<key>UIStatusBarStyle</key><string>UIStatusBarStyleLightContent</string>
</dict></plist>
PLIST
codesign --force --sign - "$APP/After.dylib" "$APP/Before.dylib"
codesign --force --sign - "$APP"
# A 430x932-point iPhone (15 Pro Max class), newest iOS runtime.
RUNTIME=$(python3 tests/bounded_simctl.py 60 list runtimes -j | python3 -c 'import json,sys;r=[x for x in json.load(sys.stdin)["runtimes"] if x["isAvailable"] and x["platform"]=="iOS"];r.sort(key=lambda x:[int(p) for p in x["version"].split(".")]);print(r[-1]["identifier"])')
echo "Runtime: $RUNTIME"
UDID=""
for T in iPhone-16-Plus iPhone-15-Pro-Max iPhone-15-Plus iPhone-14-Pro-Max; do
  UDID=$(python3 tests/bounded_simctl.py 60 create "ReelsV2-$T" "com.apple.CoreSimulator.SimDeviceType.$T" "$RUNTIME" 2>/dev/null) && { echo "Device: $T"; break; } || UDID=""
done
if [ -z "$UDID" ]; then
  UDID=$(python3 tests/bounded_simctl.py 60 list devices available -j | python3 -c 'import json,sys;d=json.load(sys.stdin);print(next(x["udid"] for v in d["devices"].values() for x in v if "iPhone" in x["name"]))'); echo "Device: fallback $UDID"
fi
python3 tests/bounded_simctl.py 120 boot "$UDID" || true
python3 tests/bounded_simctl.py 480 bootstatus "$UDID" -b
python3 tests/bounded_simctl.py 60 status_bar "$UDID" override --time "9:41" --batteryState charged --batteryLevel 100 --cellularBars 4 --wifiBars 3 || true
python3 tests/bounded_simctl.py 180 install "$UDID" "$APP"
python3 tests/bounded_simctl.py 60 spawn "$UDID" defaults write com.apple.UIKit UIAnimationDragCoefficient -float 1 || true
CONTAINER=$(python3 tests/bounded_simctl.py 60 get_app_container "$UDID" test.alaa.reelsv2 data)
langargs() { if [ "$1" = ar ]; then echo "-AppleLanguages (ar) -AppleLocale ar_SA"; else echo "-AppleLanguages (en) -AppleLocale en_US"; fi; }
STATUS=0
# Assertions: after build, English and Arabic.
for L in en ar; do
  python3 tests/bounded_simctl.py 240 launch --console --terminate-running-process "$UDID" test.alaa.reelsv2 --test --tweak after $(langargs $L) 2>&1 | tee "$OUT/test-after-$L.txt" || true
  grep -q "RESULT .* fails=0" "$OUT/test-after-$L.txt" || STATUS=1
done
# The old build, same fixture: evidence of the original bugs (not a gate).
shot() { # tweak lang state
  local name="$1-$2-$3"; rm -f "$CONTAINER/Documents/ready-$name"
  python3 tests/bounded_simctl.py 30 terminate "$UDID" test.alaa.reelsv2 >/dev/null 2>&1 || true
  python3 tests/bounded_simctl.py 90 launch "$UDID" test.alaa.reelsv2 --tweak "$1" --state "$3" $(langargs $2) >/dev/null
  for i in $(seq 1 100); do [ -f "$CONTAINER/Documents/ready-$name" ] && break; sleep 0.2; done
  if [ -f "$CONTAINER/Documents/ready-$name" ]; then python3 tests/bounded_simctl.py 60 io "$UDID" screenshot "$OUT/$name.png" >/dev/null 2>&1 && echo "shot $name"; else echo "MISSING $name"; fi
}
for L in en ar; do
  for S in idle auto-on idle-solid scroll-default scroll-shrink scroll-single scroll-hide scroll-transparent settings; do shot after $L $S; done
  for S in idle scroll-shrink scroll-single; do shot before $L $S; done
done
python3 tests/bounded_simctl.py 30 terminate "$UDID" test.alaa.reelsv2 >/dev/null 2>&1 || true
mkdir -p "$OUT/inprocess"; cp "$CONTAINER/Documents/shots/"*.png "$OUT/inprocess/" 2>/dev/null || true
cp "$CONTAINER/Documents/joker_debug.txt" "$OUT/joker_debug.txt" 2>/dev/null || true
python3 tests/bounded_simctl.py 30 list devices | grep -i reelsv2 > "$OUT/device.txt" || true
echo "$RUNTIME" >> "$OUT/device.txt"
ls -la "$OUT"
exit $STATUS
