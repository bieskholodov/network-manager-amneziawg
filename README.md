# NetworkManager AmneziaWG for Debian 13

A VPN plugin that integrates **AmneziaWG** with NetworkManager and GNOME on Debian 13 (Trixie). This repository contains the project source code, Debian packaging, and CI workflow for building the `.deb` package.

> **Status:** The package builds successfully in GitHub Actions. Before using it on your main system, verify installation and connectivity with your own configuration. A successful CI build alone does not guarantee compatibility with every kernel, server, or configuration.

## Features and package contents

- Integrates the AmneziaWG VPN type with NetworkManager / GNOME Settings.
- Bundles the AmneziaWG tools `awg` and `awg-quick`.
- Installs AmneziaWG kernel-module source files in `/usr/src/amneziawg-1.0.0` for DKMS.
- Declares the required NetworkManager, GNOME, DKMS, and kernel-header dependencies for supported architectures.
- CI checks package build success and verifies that the bundled tools and DKMS files are present.

AmneziaWG sources are taken from upstream repositories at pinned commit SHAs to make builds more reproducible.

## Download the package

1. Open the [GitHub Actions workflow](https://github.com/bieskholodov/network-manager-amneziawg/actions/workflows/debian13.yml).
2. Select the latest successful **Debian 13 build and tests** run on the `main` branch.
3. Under **Artifacts**, download `network-manager-amneziawg-debian13` and extract the ZIP archive. The `.deb` package is inside.

Actions artifacts are temporary and are typically available for 14 days. If an artifact is no longer available, open a newer successful run. Avoid using an artifact from an older run if the package has been fixed since then.

## Install on Debian 13 (Trixie)

After downloading and extracting the archive, open a terminal in the directory containing the `.deb` file and run:

```sh
sudo apt update
sudo apt install ./network-manager-amneziawg_*_*.deb
```

If the filename differs, replace the pattern with the actual package filename. `apt` will install available dependencies from your configured Debian repositories.

The package bundles its own `awg` / `awg-quick` tools and DKMS source files. Therefore, it declares `Conflicts` and `Replaces` for the separate `amneziawg-tools` and `amneziawg-dkms` packages, which contain overlapping files. If either package is already installed, carefully review APT's proposed changes before confirming.

DKMS needs kernel headers matching the running kernel. After installation, check the status:

```sh
uname -r
dkms status
```

If the module build fails, check that the appropriate kernel headers are installed and review the DKMS build log.

## Configure the VPN

1. Make sure the package is installed and NetworkManager is running.
2. Open **Settings → Network → VPN** (or the NetworkManager connection editor).
3. Add an AmneziaWG connection if the connection type is available.
4. Import a `.conf` configuration file if the installed editor version offers that option, or create the connection through the interface.
5. Activate the connection and check your routes and public IP address.

Support for specific options depends on the client and server configuration. Do not publish configuration files: they may contain a private key and other secrets.

## Check IPv4 and IPv6

Check the routes with:

```sh
ip -4 route get 1.1.1.1
ip -6 route get 2606:4700:4700::1111
```

Check the public IP addresses with:

```sh
curl -4 --max-time 10 https://api.ipify.org
curl -6 --max-time 10 https://api6.ipify.org
```

For a full tunnel, the configuration usually needs the routes `0.0.0.0/0` and `::/0`. Adding an IPv6 route on the client is not enough for IPv6 connectivity: the VPN server and its network connection must also support IPv6. If the VPN server has no IPv6 connectivity, `curl -6` may fail.

## Kill Switch and security

**The Kill Switch is not enabled in the current package.** Do not assume that direct traffic is blocked when the VPN disconnects. If leak protection is required, use a separately verified firewall solution and test it locally first: incorrect rules can cut off network access.

Before relying on the package on an important system, test connectivity, IPv4/IPv6 routing, and behavior when the VPN connection drops. Never put private keys in public issues or CI logs.

## Build from source

CI builds the package in a Debian Trixie environment. To build locally on Debian 13, install the build tools:

```sh
sudo apt update
sudo apt install build-essential debhelper devscripts dkms dh-dkms \
  curl ca-certificates meson pkgconf gettext libglib2.0-dev libnm-dev \
  libgtk-4-dev libgtk-3-dev check shellcheck
```

Then clone the repository and build the package:

```sh
git clone https://github.com/bieskholodov/network-manager-amneziawg.git
cd network-manager-amneziawg
dpkg-buildpackage -us -uc -b
```

The resulting `.deb` will be created in the parent directory. The build downloads pinned upstream AmneziaWG sources, so network access is required.

## CI and tests

Workflow: [Debian 13 build and tests](https://github.com/bieskholodov/network-manager-amneziawg/actions/workflows/debian13.yml).

The workflow builds the Debian package, runs script checks, and verifies that `awg`, `awg-quick`, and the DKMS source files are included. This does not replace testing installation and an actual VPN connection on a clean system.

## Upstream projects

- [AmneziaWG tools](https://github.com/amnezia-vpn/amneziawg-tools)
- [AmneziaWG Linux kernel module](https://github.com/amnezia-vpn/amneziawg-linux-kernel-module)

## License

See the [LICENSE](LICENSE) file in this repository. The corresponding upstream licenses for bundled AmneziaWG components are also preserved in the package.
