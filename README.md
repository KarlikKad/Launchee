# LivingDeck

A fullscreen, controller-friendly Linux app launcher built with C++17 and SDL2.

[Visit the LivingDeck website](https://karlikkad.github.io/LivingDeck/).
Česká verze: [web LivingDecku](https://karlikkad.github.io/LivingDeck/cs/).

On first launch, choose English or Czech in the language picker; LivingDeck
remembers your choice. Change it later under **Settings → Language**. The first
choice is preselected from your system locale. You can also set
`LIVINGDECK_LANG=en` or `LIVINGDECK_LANG=cs` to choose a language manually.

## Features

- Keyboard and gamepad navigation
- Binary, AppImage, Flatpak, and Snap applications
- Add, edit, and remove apps from inside the launcher
- Themes, wallpapers, animated GIF/WEBP wallpapers, and slideshow folders
- App icons and configurable tile layouts
- Portable AppImage packaging
- AppStream metadata for software catalogs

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

On Arch Linux or CachyOS:

```bash
sudo pacman -S --needed base-devel cmake ninja sdl2 sdl2_image \
  sdl2_ttf nlohmann-json
```

On Fedora or another RPM-based distribution:

```bash
sudo dnf install gcc-c++ cmake ninja-build SDL2-devel \
  SDL2_image-devel SDL2_ttf-devel json-devel
```

## Build

Run these commands from the project directory on any supported distribution:

```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/livingdeck
```

To build an Arch package on Arch Linux or CachyOS:

```bash
cd packaging
makepkg -si
```

To build an RPM package on Fedora:

```bash
sudo dnf install rpm-build
mkdir -p ~/rpmbuild/{BUILD,BUILDROOT,RPMS,SOURCES,SPECS,SRPMS}
tar --transform 's,^,livingdeck-0.2.0/,' \
  --exclude=.git --exclude=build --exclude=dist \
  -czf ~/rpmbuild/SOURCES/livingdeck-0.2.0.tar.gz .
cp packaging/livingdeck.spec ~/rpmbuild/SPECS/
rpmbuild -ba ~/rpmbuild/SPECS/livingdeck.spec
```

## Packages

### Download LivingDeck

**[Open the latest LivingDeck release and choose the package for your Linux distribution](https://github.com/KarlikKad/LivingDeck/releases/latest).**

You do not need to clone the source code or use the command line to download a
package. Choose one file from the release:

- Arch Linux: `.pkg.tar.zst`
- Debian/Ubuntu: `.deb`
- Fedora/RHEL-based distributions: `.rpm`
- Most other distributions: portable `.AppImage`

For an AppImage, download the `.AppImage` file, allow it to run in your file
manager's Properties/Permissions dialog, then double-click it. Alternatively:

```bash
chmod +x LivingDeck-*-x86_64.AppImage
./LivingDeck-*-x86_64.AppImage
```

The AppImage release includes update information and a matching `.zsync` file.
With [AppImageUpdate](https://github.com/AppImageCommunity/AppImageUpdate)
installed, you can use it to download only the changed parts of a newer release.

For a Debian/Ubuntu package, open the downloaded `.deb` with your software
installer, or install it from a terminal with `sudo apt install ./livingdeck_*.deb`.
For Fedora, open the `.rpm` with the software installer, or use
`sudo dnf install ./livingdeck-*.rpm`. On Arch Linux, install the `.pkg.tar.zst`
with `sudo pacman -U ./livingdeck-*.pkg.tar.zst`.

The package workflow builds all four formats and publishes them on the latest
release whenever a version tag is pushed. For source code and project details,
see the [LivingDeck repository](https://github.com/KarlikKad/LivingDeck).

## Configuration

The launcher stores app and user settings in:

```text
~/.config/livingdeck/
```

Apps can be added from the launcher UI. No manual configuration is required.
The app list is stored as JSON in `apps.json`. If the file contains invalid JSON
or invalid app fields, LivingDeck reports the problem and leaves the file and
current app list untouched so the data can be repaired without losing entries.
The same protection applies to `settings.json`; invalid settings are reported
and are not saved over until the file is repaired. Before reporting an invalid
file, LivingDeck creates a timestamped sibling backup such as
`apps.json.invalid-20261206-151500-123`. To restore a backup, close LivingDeck
and copy that backup over the original JSON file. You can also edit the original
file directly; keep the backup until the repaired file loads successfully.

Example:

```json
{
  "apps": [
    {
      "name": "Text Editor",
      "type": "binary",
      "target": "/usr/bin/gedit",
      "args": [],
      "icon": ""
    }
  ]
}
```

## License

LivingDeck is released under the MIT License. See the [LICENSE](LICENSE) file
for the complete license text.

## Project checklist

See [TODO.md](TODO.md) for planned testing, reliability, usability, and
distribution work.
