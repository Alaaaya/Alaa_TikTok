#!/bin/bash
set -euo pipefail
command -v xcodegen >/dev/null || brew install xcodegen
mkdir -p /tmp/reference69-ui
cp tests/Reference69Smoke.m tests/Reference69Gestures.swift /tmp/reference69-ui/
cp /tmp/AlaaLaunchSmoke.app/LaunchTweak.dylib /tmp/reference69-ui/
cat > /tmp/reference69-ui/project.yml <<'YAML'
name: Reference69
options:
  deploymentTarget:
    iOS: "15.0"
settings:
  CODE_SIGNING_ALLOWED: NO
targets:
  Fixture:
    type: application
    platform: iOS
    sources:
      - Reference69Smoke.m
      - path: LaunchTweak.dylib
        buildPhase: resources
    settings:
      PRODUCT_BUNDLE_IDENTIFIER: test.alaa.reference69.ui
      GENERATE_INFOPLIST_FILE: YES
      INFOPLIST_KEY_UILaunchScreen_Generation: YES
      TARGETED_DEVICE_FAMILY: 1
      CLANG_ENABLE_OBJC_ARC: YES
  Gestures:
    type: bundle.ui-testing
    platform: iOS
    sources:
      - Reference69Gestures.swift
    dependencies:
      - target: Fixture
    settings:
      PRODUCT_BUNDLE_IDENTIFIER: test.alaa.reference69.gestures
      GENERATE_INFOPLIST_FILE: YES
      SWIFT_VERSION: "5.0"
      TEST_TARGET_NAME: Fixture
schemes:
  Reference69:
    build:
      targets:
        Fixture: all
        Gestures: [test]
    test:
      targets:
        - Gestures
YAML
(cd /tmp/reference69-ui && xcodegen generate)
# The simulator fixture must load the production payload, never an empty shell.
grep -q 'LaunchTweak.dylib in Resources' /tmp/reference69-ui/Reference69.xcodeproj/project.pbxproj
UDID=$(xcrun simctl list devices available -j | python3 -c 'import json,sys;d=json.load(sys.stdin);print(next(x["udid"] for devices in d["devices"].values() for x in devices if "iPhone" in x["name"]))')
xcodebuild test -project /tmp/reference69-ui/Reference69.xcodeproj -scheme Reference69 -destination "platform=iOS Simulator,id=$UDID" -resultBundlePath "$PWD/settings-shots/reference69/Gestures.xcresult" CODE_SIGNING_ALLOWED=NO > settings-shots/reference69/gestures-build.log 2>&1 || { tail -100 settings-shots/reference69/gestures-build.log; exit 1; }
tail -25 settings-shots/reference69/gestures-build.log
