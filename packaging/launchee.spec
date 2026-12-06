Name:           launchee
Version:        0.1.0
Release:        1%{?dist}
Summary:        Fullscreen controller-friendly Linux app launcher
License:        MIT
URL:            https://github.com/KarlikKad/Launchee
Source0:        %{name}-%{version}.tar.gz

BuildRequires:  cmake
BuildRequires:  ninja-build
BuildRequires:  gcc-c++
BuildRequires:  SDL2-devel
BuildRequires:  SDL2_image-devel
BuildRequires:  SDL2_ttf-devel
BuildRequires:  json-devel

%description
Launchee is a fullscreen Linux app launcher designed for keyboard and
gamepad use. It supports binaries, AppImages, Flatpaks, and Snaps.

%prep
%setup -q

%build
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX=%{_prefix}
cmake --build build

%install
DESTDIR=%{buildroot} cmake --install build
install -Dm644 packaging/launcher.desktop \
    %{buildroot}%{_datadir}/applications/launchee.desktop
install -Dm644 packaging/launchee.png \
    %{buildroot}%{_datadir}/icons/hicolor/256x256/apps/launchee.png

%files
%license LICENSE
%{_bindir}/launchee
%{_datadir}/applications/launchee.desktop
%{_datadir}/icons/hicolor/256x256/apps/launchee.png

%changelog
* Sun Dec 06 2026 KarlikKad <KarlikKad@users.noreply.github.com> - 0.1.0-1
- Initial RPM package
