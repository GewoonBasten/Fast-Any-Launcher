#!/bin/sh
# Builds dist/sms_fastany_launcher.zip from an already built loader/loader.dol.
set -e
cd "$(dirname "$0")/.."
rm -rf dist/pkg && mkdir -p dist/pkg/apps/sms_fastany
cp loader/loader.dol dist/pkg/apps/sms_fastany/boot.dol
cp fastany/app/meta.xml fastany/app/icon.png dist/pkg/apps/sms_fastany/
cp fastany/README.md dist/pkg/apps/sms_fastany/README.md
(cd dist/pkg && rm -f ../sms_fastany_launcher.zip && zip -qr ../sms_fastany_launcher.zip apps)
echo dist/sms_fastany_launcher.zip
