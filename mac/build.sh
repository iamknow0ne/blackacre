#!/bin/bash
# Builds "Black Acre.app" next to this folder. usage: ./mac/build.sh
set -e; cd "$(dirname "$0")/.."; A="Black Acre.app"; mkdir -p "$A/Contents/MacOS" "$A/Contents/Resources"
rsync -a --delete game/ "$A/Contents/Resources/game/"
swiftc -O mac/main.swift -o "$A/Contents/MacOS/BlackAcre" -framework Cocoa -framework WebKit
if [ -f mac/icon.png ]; then T=$(mktemp -d)/i.iconset; mkdir -p "$T"; for s in 16 32 128 256 512; do sips -z $s $s mac/icon.png --out "$T/icon_${s}x$s.png" >/dev/null; sips -z $((s*2)) $((s*2)) mac/icon.png --out "$T/icon_${s}x$s@2x.png" >/dev/null; done; iconutil -c icns "$T" -o "$A/Contents/Resources/icon.icns"; fi
cat > "$A/Contents/Info.plist" <<P
<?xml version="1.0" encoding="UTF-8"?><!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict><key>CFBundleName</key><string>Black Acre</string><key>CFBundleIdentifier</key><string>com.iamknow0ne.blackacre</string><key>CFBundleExecutable</key><string>BlackAcre</string><key>CFBundleIconFile</key><string>icon</string><key>CFBundlePackageType</key><string>APPL</string><key>CFBundleShortVersionString</key><string>0.1</string><key>NSHighResolutionCapable</key><true/><key>LSMinimumSystemVersion</key><string>13.0</string><key>LSApplicationCategoryType</key><string>public.app-category.action-games</string></dict></plist>
P
codesign --force --deep -s - "$A"; echo built
