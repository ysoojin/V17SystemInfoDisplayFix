# V17SystemInfoDisplayFix

System Info compatibility fix for Display & Brightness on iOS 17. Based on the MIT-licensed SystemInfoDisplayFix by sahinkaa.

## Compatibility

- iOS 17.0, iPhone 14 Pro Max, RootHide: confirmed working by the device owner with 1.2-test1.
- Standard Dopamine rootless: builds successfully; runtime not yet confirmed.
- Other iOS versions and devices: not verified.

## Installation

Download the matching DEB from [Releases](https://github.com/ysoojin/V17SystemInfoDisplayFix/releases). The official release provides iphoneos-arm64e for RootHide only. Install System Info separately, install the DEB with Sileo, then restart Settings or respring. Enable Settings tweak injection in your jailbreak environment.

The fix intentionally removes the legacy display resolution and backlight power rows; other System Info features are intended to remain unchanged. Uninstall the fix if problems occur.

## Build

The Publish RootHide DEB workflow automatically builds and publishes only the native iphoneos-arm64e package and its SHA256 checksum on source changes to main, or on manual dispatch. Update Version in control for a new release tag. Existing version assets are replaced on rebuild.

## Credits

System Info: ARX8x. Original compatibility fix: sahinkaa. iOS 17 adaptation: ysoojin with ChatGPT. MIT license applies to this compatibility shim only.
