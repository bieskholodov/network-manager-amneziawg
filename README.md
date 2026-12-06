# NetworkManager AmneziaWG for Debian 13

An integration project for using AmneziaWG connections through NetworkManager on Debian 13 (Trixie) with GNOME.

> **Status: initial packaging scaffold.** This repository does not yet contain a completed plugin implementation or a verified Debian package. The upstream project is the implementation baseline. IPv4/IPv6 routing and disconnect protection must be validated on a real Debian 13 system before production use.

## Goals

- Integrate AmneziaWG connections with NetworkManager and GNOME Settings.
- Route IPv4 and IPv6 traffic through the tunnel.
- Implement a fail-closed kill switch to prevent physical-interface leaks when VPN is disconnected.
- Build and validate a Debian .deb package.
- Run checks in GitHub Actions.

## Upstream

Implementation baseline: https://github.com/amnezia-vpn/network-manager-amneziawg

Review the upstream README and licensing before building. This repository is a Debian packaging and validation scaffold; it does not claim that the upstream code has already been copied or modified here.

## Build prerequisites

On Debian 13, install common build tools:

    sudo apt update
    sudo apt install -y git build-essential cmake pkg-config debhelper devscripts libglib2.0-dev libnm-dev gettext

Clone the upstream project and follow its current build instructions:

    git clone https://github.com/amnezia-vpn/network-manager-amneziawg.git
    cd network-manager-amneziawg

The exact build dependencies and CMake options may change upstream. This scaffold alone does not yet produce an installable package.

## Importing a connection

After the plugin and AmneziaWG tools/module are installed, the upstream version may support importing with:

    nmcli connection import type amneziawg file /path/to/client.conf

Then inspect the connection in GNOME Settings → Network → VPN.

## IPv4 and IPv6 validation

For full tunnel routing, the peer should allow both families:

    AllowedIPs = 0.0.0.0/0, ::/0

Check routes and public addresses while connected:

    ip -4 route get 1.1.1.1
    ip -6 route get 2606:4700:4700::1111
    curl -4 --max-time 10 https://api.ipify.org
    curl -6 --max-time 10 https://api6.ipify.org

A private IPv6 address on the tunnel alone does not prove IPv6 internet traffic exits through the VPN. Confirm the public IPv6 address and server-side IPv6 forwarding/routing.

## Kill switch — important

**The kill switch is not implemented in this initial scaffold. Do not treat this project as leak-proof.** A correct implementation must cover IPv4, IPv6, DNS, reconnects, NetworkManager restarts and boot-time behavior, while allowing only the VPN endpoint's transport traffic outside the tunnel. Test packet captures on the physical interface during disconnect and reconnect. Do not enable untested persistent firewall rules on a remote machine.

## Package status

The debian/ directory contains initial packaging metadata only. A successful .deb build and installation test have not been confirmed. Packaging must be reconciled with the actual upstream source layout and build targets.

See tests/README.md for the manual validation plan. Do not publish a release until the package builds and all IPv4/IPv6 and kill-switch tests pass on Debian 13.
