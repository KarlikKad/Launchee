# LivingDeck

A fullscreen, controller-friendly Linux app launcher built with C++17 and SDL2.

## Features

- Keyboard and gamepad navigation
- Binary, AppImage, Flatpak, and Snap applications
- Add, edit, and remove apps from inside the launcher
- Themes, wallpapers, animated GIF/WEBP wallpapers, and slideshow folders
- App icons and configurable tile layouts
- Portable AppImage packaging

## Dependencies

- CMake
- Ninja
- SDL2
- SDL2_ttf
- SDL2_image
- nlohmann-json

On Ubuntu/Debian:

```bash
sudo apt install build-essential cmake ninja-build \
  libsdl2-dev libsdl2-ttf-dev libsdl2-image-dev nlohmann-json3-dev
```

## Build

```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/livingdeck
```

The optional AppImage build uses Docker:

```bash
./build-appimage.sh
```

## Packages

GitHub Actions builds four formats and publishes them in the GitHub Releases
section when a version tag is pushed:

- Arch Linux: `.pkg.tar.zst`
- Debian/Ubuntu: `.deb`
- Fedora/RHEL-based distributions: `.rpm`
- Other distributions: portable `.AppImage`

Create a release tag such as `v0.1.0` to trigger the package workflow.

## Configuration

The launcher stores app and user settings in:

```text
~/.config/livingdeck/
```

Apps can be added from the launcher UI. No manual configuration is required.

## License

LivingDeck is released under the MIT License. See the [LICENSE](LICENSE) file
for the complete license text.
