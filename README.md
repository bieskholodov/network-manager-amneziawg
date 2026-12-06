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

This is an integration branch, not a certified production release. The VPN service now invokes the Kill Switch helper before publishing VPN routes to NetworkManager, keeps the firewall policy if the service crashes (fail closed), and removes it on an intentional disconnect. This lifecycle has not yet been validated on a real Debian 13 desktop, so treat the first activation as a controlled test and keep local console access available.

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

The helper is invoked by the VPN service and can also be used manually for recovery. It requires root. Its interface is:

```sh
sudo /usr/libexec/network-manager-amneziawg/awg-killswitch enable ENDPOINT_IP ENDPOINT_PORT udp TUNNEL_IFACE
sudo /usr/libexec/network-manager-amneziawg/awg-killswitch status
sudo /usr/libexec/network-manager-amneziawg/awg-killswitch disable
```

**Caution:** while the VPN is active, a default-drop output policy can cut off all non-VPN traffic, including network administration sessions. The service resolves the endpoint and installs the policy before it publishes VPN routes. If the service crashes or activation fails after the rules are installed, the policy may remain in place intentionally; restore ordinary networking with the helper's disable command from a local console.

## Upstream

- Plugin source: https://github.com/MadeFrost/network-manager-amneziawg
- License: GPL-2.0-or-later
