#!/bin/bash
set -euo pipefail
SDK=$(xcrun --sdk iphonesimulator --show-sdk-path)
ARCH=$(uname -m)
APP=/tmp/AlaaLaunchSmoke.app
mkdir -p "$APP" /tmp/alaa-launch-objects settings-shots
perl theos/bin/logos.pl -c generator=internal Tweak.x > /tmp/alaa-launch-objects/Tweak.m
CFLAGS=(-isysroot "$SDK" -target "$ARCH-apple-ios15.0-simulator" -DHAVE_WZAES -DHAVE_PKCRYPT -DHAVE_ARC4RANDOM_BUF -DHAVE_ICONV -DHAVE_INTTYPES_H -DHAVE_STDINT_H -DHAVE_ZLIB -DZLIB_COMPAT -I. -Ivendor/ZipArchive/minizip)
for src in vendor/ZipArchive/minizip/*.c vendor/ZipArchive/minizip/compat/*.c; do
 clang "${CFLAGS[@]}" -c "$src" -o "/tmp/alaa-launch-objects/$(basename "$src").o"
done
clang "${CFLAGS[@]}" -fobjc-arc -Wno-unguarded-availability-new -Wno-deprecated-declarations -dynamiclib /tmp/alaa-launch-objects/Tweak.m /tmp/alaa-launch-objects/*.o -lz -liconv -framework Foundation -framework CoreGraphics -framework UIKit -framework QuartzCore -framework AVFoundation -framework MetalKit -framework Photos -framework PhotosUI -framework UniformTypeIdentifiers -framework ImageIO -framework CoreMedia -framework CoreVideo -framework Security -o "$APP/LaunchTweak.dylib"
clang "${CFLAGS[@]}" -fobjc-arc -Wno-deprecated-declarations tests/LaunchSmoke.m -framework Foundation -framework CoreGraphics -framework UIKit -framework QuartzCore -o "$APP/AlaaLaunchSmoke"
cat > "$APP/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0"><dict>
<key>CFBundleIdentifier</key><string>test.alaa.launch</string>
<key>CFBundleExecutable</key><string>AlaaLaunchSmoke</string>
<key>CFBundleName</key><string>AlaaLaunchSmoke</string>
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
python3 tests/bounded_simctl.py 90 boot "$UDID" || true
python3 tests/bounded_simctl.py 480 bootstatus "$UDID" -b
# CoreSimulator can report boot completion before installd becomes responsive.
# Recover infrastructure once, before the test executable has ever launched.
if ! python3 tests/bounded_simctl.py 120 install "$UDID" "$APP"; then
  echo "Simulator install failed before launch; restarting the same simulator once"
  python3 tests/bounded_simctl.py 60 shutdown "$UDID" || true
  python3 tests/bounded_simctl.py 90 boot "$UDID"
  python3 tests/bounded_simctl.py 480 bootstatus "$UDID" -b
  python3 tests/bounded_simctl.py 180 install "$UDID" "$APP"
fi
# Preserve UIKit/system evidence for any failure, including missing completion.
trap 'status=$?; if [ "$status" -ne 0 ]; then python3 tests/picker_failure_diagnostics.py "$UDID" || true; fi; exit "$status"' EXIT
python3 - "$UDID" <<'PY' 
import pathlib,subprocess,sys
log=pathlib.Path('settings-shots/production-launch.txt')
with log.open('w') as output:
    try:
        r=subprocess.run(['xcrun','simctl','launch','--console',sys.argv[1],'test.alaa.launch'],stdout=output,stderr=subprocess.STDOUT,text=True,timeout=180)
    except subprocess.TimeoutExpired:
        print(log.read_text(),flush=True)
        with pathlib.Path('settings-shots/production-launch-diagnostics.txt').open('w') as diagnostic:
            try:
                pids=subprocess.check_output(['pgrep','-x','AlaaLaunchSmoke'],text=True,timeout=10).split()
                for pid in pids:
                    subprocess.run(['sample',pid,'3'],stdout=diagnostic,stderr=subprocess.STDOUT,timeout=20,check=False)
            except (subprocess.SubprocessError,OSError) as error:
                print(error,file=diagnostic)
        print(pathlib.Path('settings-shots/production-launch-diagnostics.txt').read_text(),flush=True)
        raise
print(log.read_text())
assert r.returncode==0,r.returncode
assert 'PASS production dylib dlopen, native hooks, startup and repeated UIKit lifecycle' in log.read_text()
PY
