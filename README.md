# NetworkManager AmneziaWG for Debian 13 (GNOME)

This repository packages a native NetworkManager VPN service and connection editor for AmneziaWG. The code is based on the GPL-2.0-or-later project [vovochka404/network-manager-amneziawg](https://github.com/vovochka404/network-manager-amneziawg); see `COPYING` and the upstream attribution in the source files.

## Current implementation

- NetworkManager VPN D-Bus service and connection editor for GTK 3 and GTK 4.
- Import of AmneziaWG configuration files.
- IPv4 and IPv6 configuration/routes, including full-tunnel AllowedIPs (`0.0.0.0/0, ::/0`).
- Direct netlink management with an awg-quick fallback.
- CMake build, Debian packaging and upstream parser/netlink tests.
- Debian 13 CI builds a real `.deb` artifact.

## Requirements

- Debian 13 (Trixie), GNOME and NetworkManager.
- Compatible AmneziaWG kernel module. The upstream implementation documents module version `v1.0.20251004` or newer; AWG 3.1 configuration parameters require the 3.0-series module.
- `amneziawg-tools` is recommended for awg-quick fallback mode.

A VPN client profile containing `AllowedIPs = 0.0.0.0/0, ::/0` only routes IPv6 through the tunnel if the server also has working IPv6 forwarding, addressing and upstream routing. Client routes alone cannot provide IPv6 connectivity on the VPN server.

## Build on Debian 13

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config debhelper devscripts \
  libglib2.0-dev libnm-dev libgtk-3-dev libnma-dev \
  libgtk-4-dev libnma-gtk4-dev gettext intltool
dpkg-buildpackage -us -uc -b
```

The resulting package is written to the parent directory. In GitHub Actions, download the artifact named `network-manager-amneziawg-debian13`.

## Install and verify

```bash
sudo apt install ./../network-manager-amneziawg_*.deb
nmcli connection import type amneziawg file /path/to/profile.conf
nmcli connection up 'profile name'
```

After connecting, verify both address families:

```bash
ip -4 route get 1.1.1.1
ip -6 route get 2606:4700:4700::1111
curl -4 --max-time 10 https://api.ipify.org
curl -6 --max-time 10 https://api6.ipify.org
```

## Kill Switch status

The legacy `scripts/awg-killswitch` helper is retained, but its lifecycle is **not yet wired into the NetworkManager VPN service**. Do not treat the current package as providing a verified system-wide Kill Switch until that integration is implemented and tested against tunnel loss, service crash, reboot, IPv4 and IPv6 packet leaks. This is intentionally called out rather than claiming unverified protection.

## License

GPL-2.0-or-later. See `COPYING`.
