#!/usr/bin/env bash
# Runs inside the AppImage build container and is called by GitHub Actions.
set -euo pipefail
cd /src
export APPIMAGE_EXTRACT_AND_RUN=1 HOME=/tmp

rm -rf build-appimage AppDir
cmake -S . -B build-appimage -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr \
      -DLIVINGDECK_STATIC_STDLIB=ON
cmake --build build-appimage
DESTDIR="$PWD/AppDir" cmake --install build-appimage

# The launcher uses this font when it runs as an AppImage (so text works without system fonts).
install -Dm644 /usr/share/fonts/truetype/dejavu/DejaVuSans.ttf AppDir/usr/share/livingdeck/fonts/DejaVuSans.ttf
install -Dm644 /usr/share/doc/fonts-dejavu-core/copyright AppDir/usr/share/doc/livingdeck/DejaVu-LICENSE || true

# SDL2_image loads the PNG/JPEG/WebP libraries on demand, so linuxdeploy does not see them as
# dependencies: add them explicitly so wallpapers work on systems without those libraries.
extra=()
for lib in libpng16.so.16 libjpeg.so.8 libwebp.so.7; do
    found="$(ldconfig -p | awk -v l="$lib" '$1 == l { print $NF; exit }')"
    if [ -n "$found" ]; then extra+=(--library "$found"); fi
done

export LINUXDEPLOY_OUTPUT_VERSION="$(cat packaging/VERSION)"
export LDAI_UPDATE_INFORMATION="gh-releases-zsync|KarlikKad|LivingDeck|latest|LivingDeck-*-x86_64.AppImage.zsync"
linuxdeploy --appdir AppDir \
    --desktop-file packaging/livingdeck.desktop \
    --icon-file packaging/livingdeck.png \
    "${extra[@]}" \
    --output appimage

mkdir -p dist
find . -maxdepth 1 \( -name '*.AppImage' -o -name '*.AppImage.zsync' \) -exec mv -f {} dist/ \;
if ! compgen -G "dist/*.AppImage.zsync" >/dev/null; then
    echo "Expected AppImage zsync update metadata was not generated" >&2
    exit 1
fi
rm -rf AppDir build-appimage
echo "Built:"; ls -l dist/
