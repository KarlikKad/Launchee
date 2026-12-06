#!/usr/bin/env bash
# Builds LivingDeck as a single portable AppImage inside a Docker container.
# Result: dist/LivingDeck-<revision>-x86_64.AppImage
# If your Docker needs root:  sudo ./build-appimage.sh   (the files still end up owned by you)
set -euo pipefail
cd "$(dirname "$0")"
command -v docker >/dev/null || { echo "docker not found" >&2; exit 1; }

docker build -t livingdeck-appimage-builder -f packaging/Dockerfile packaging
docker run --rm \
    -u "${SUDO_UID:-$(id -u)}:${SUDO_GID:-$(id -g)}" \
    -e HOME=/tmp \
    -v "$PWD":/src \
    livingdeck-appimage-builder bash /src/packaging/build-in-container.sh

echo
echo "Done. Try it with:"
echo "  chmod +x dist/LivingDeck-*.AppImage && ./dist/LivingDeck-*.AppImage"
