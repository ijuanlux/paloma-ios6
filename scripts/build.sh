#!/bin/zsh
# Builds Paloma.app (armv7, iOS 6) and packages build/paloma_VERSION_iphoneos-arm.deb. Run scripts/setup.sh first.
set -e; setopt null_glob; R=${0:A:h}/..; R=${R:A}; cd $R; V=$(plutil -extract CFBundleShortVersionString raw app/Info.plist)
export RUSTC_BOOTSTRAP=1 IPHONEOS_DEPLOYMENT_TARGET=10.0 CC_armv7_apple_ios=$R/shims/ccios AR_armv7_apple_ios=/usr/bin/ar
CH=${CARGO_HOME:-$HOME/.cargo}; RH=${RUSTUP_HOME:-$HOME/.rustup}
# iOS 6 never wakes up on mio's EVFILT_USER; the remaps keep the builder's home folder out of the binary
export CARGO_TARGET_ARMV7_APPLE_IOS_RUSTFLAGS="--cfg mio_unsupported_force_waker_pipe --remap-path-prefix $R=/paloma --remap-path-prefix $CH=/cargo --remap-path-prefix $RH=/rustup"
(cd core; cargo +1.101.0 build --lib --release --locked --target $R/shims/armv7-apple-ios.json -Z build-std=std,panic_abort -Z json-target-spec)
SDK=$(xcrun --sdk iphoneos --show-sdk-path); B=build; A=$B/Paloma.app; rm -rf $B; mkdir -p $A
cc6() { local a=$1 b=$2; shift 2; xcrun clang -target armv7-apple-ios6.0 -isysroot $SDK -marm -Os -fno-stack-protector -w "$@" -c $a -o $b; }
RING=($CH/registry/src/*/ring-0.17.14); for f in ring-armv7/*.S; do cc6 $f $B/${f:t:r}.o -I$RING[1]/include -I$RING[1]/pregenerated; done
for f in app/*.m; do cc6 $f $B/${f:t:r}.o -fobjc-arc -fobjc-arc-exceptions; done; cc6 shims/ios6.c $B/ios6.o
F=(); for f in Foundation CoreFoundation UIKit CoreGraphics QuartzCore Security AVFoundation MediaPlayer MobileCoreServices AudioToolbox CoreMedia ImageIO AssetsLibrary; do F+=(-needed_framework $f); done
xcrun ld -arch armv7 -platform_version ios 6.0 6.0 -syslibroot $R/sdk-stubs -L/usr/lib -F/System/Library/Frameworks -lSystem -undefined dynamic_lookup -dead_strip -needed-lobjc.A $F $B/*.o core/target/armv7-apple-ios/release/libpaloma_core.a -o $A/Paloma 2>&1 | grep -v 'warning' || true
xcrun strip -x $A/Paloma 2>/dev/null; ${LDID:-ldid} -S $A/Paloma
cp app/Info.plist $A/; cp -R app/Settings.bundle $A/; cp LICENSE THIRD_PARTY.md LICENSES.txt $A/
sips -s format png -Z 72 app/icon.png --out $A/Icon-72.png >/dev/null; sips -s format png -Z 144 app/icon.png --out $A/Icon-72@2x.png >/dev/null
python3 scripts/make_deb.py $A $V $B; ls -lh $B/*.deb
