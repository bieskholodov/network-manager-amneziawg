# NetworkManager AmneziaWG — Debian 13 / GNOME

An independent Debian packaging and integration effort for the NetworkManager AmneziaWG VPN plugin.

## What is included in this branch

- NetworkManager VPN service (nm-amneziawg-service) and D-Bus service registration.
- libnm editor plugin for GNOME Settings (GTK4) and nm-connection-editor (GTK3).
- Import of AmneziaWG .conf files, including obfuscation parameters.
- IPv4 and IPv6 address/route configuration through NetworkManager.
- Debian package build and upstream unit tests.
- An explicit nftables Kill Switch helper at /usr/libexec/network-manager-amneziawg/awg-killswitch.

The plugin implementation is derived from https://github.com/MadeFrost/network-manager-amneziawg, GPL-2.0-or-later. This repository preserves the upstream license and source notices.

## Important status / safety

This is the integration branch, not a certified production release. In particular, the Kill Switch helper is currently an explicit administrative command; automatic lifecycle integration with NetworkManager (enable before traffic can escape, keep the policy on service crash, and safely disable on intentional disconnect) still needs to be completed and tested. Do not treat the Kill Switch as automatically active just because the plugin is installed.

The plugin also cannot manufacture IPv6 connectivity on the VPN server. For working IPv6, the server must route/forward IPv6 for the client prefix and have suitable upstream connectivity. If the server does not provide IPv6, a full-tunnel client must fail closed for IPv6 rather than silently use the physical network.

## Build on Debian 13

Install build dependencies:

```sh
sudo apt update
sudo apt install build-essential debhelper devscripts meson pkgconf gettext \
  libglib2.0-dev libnm-dev libgtk-4-dev libgtk-3-dev
```

Build the package:

```sh
dpkg-buildpackage -us -uc -b
```

The package is written to the parent directory. Runtime dependencies include NetworkManager, amneziawg-tools, nftables and iproute2; the AmneziaWG kernel module must also be installed and loadable.

## Verify IPv4 and IPv6

After importing a valid AmneziaWG configuration in Settings → Network → VPN, activate it and check:

```sh
ip -4 route get 1.1.1.1
ip -6 route get 2606:4700:4700::1111
curl -4 --max-time 10 https://api.ipify.org
curl -6 --max-time 10 https://api6.ipify.org
```

The public IPv4/IPv6 addresses should match the VPN exit. Also test IPv6 while the tunnel is active; if curl -6 fails, check IPv6 forwarding and routes on the server rather than adding an arbitrary ULA prefix without configuring the server.

## Kill Switch helper

The current helper is deliberately opt-in and requires root. Its interface is:

```sh
sudo /usr/libexec/network-manager-amneziawg/awg-killswitch enable ENDPOINT_IP ENDPOINT_PORT udp TUNNEL_IFACE
sudo /usr/libexec/network-manager-amneziawg/awg-killswitch status
sudo /usr/libexec/network-manager-amneziawg/awg-killswitch disable
```

**Caution:** enabling a default-drop output policy can cut off all non-VPN traffic, including network administration sessions. Only enable it locally after confirming the endpoint IP/port and tunnel interface. The current helper does not yet discover the endpoint automatically or bind its lifecycle to the NetworkManager connection.

## Upstream

- Plugin source: https://github.com/MadeFrost/network-manager-amneziawg
- License: GPL-2.0-or-later
