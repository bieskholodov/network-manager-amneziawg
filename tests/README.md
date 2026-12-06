# Manual integration test plan

Run these checks on a disposable Debian 13 GNOME system. The current repository is a scaffold; these tests are not automated and no pass status is implied.

## 1. Package and UI

- [ ] Build the Debian package from the reconciled upstream source tree.
- [ ] Install on a clean Debian 13 system and check dependencies.
- [ ] Confirm the AmneziaWG connection type appears in NetworkManager/GNOME Settings.
- [ ] Import a known-good client configuration and verify connection.
- [ ] Test disconnect, reconnect and reboot behavior.

## 2. IPv4 and IPv6 routing

With a full-tunnel profile:

- [ ] Confirm `ip -4 route get 1.1.1.1` selects the VPN.
- [ ] Confirm `ip -6 route get 2606:4700:4700::1111` selects the VPN.
- [ ] Confirm public IPv4 and IPv6 match expected VPN egress.
- [ ] Check DNS and IPv6 connectivity independently.
- [ ] Confirm no physical-interface fallback if IPv6 through VPN is unavailable.

## 3. Kill switch

The kill switch is not implemented yet. Before considering it complete:

- [ ] Define explicit enable/disable semantics and a safe recovery path.
- [ ] Verify firewall rules cover IPv4 and IPv6.
- [ ] Verify DNS cannot bypass the tunnel while protection is active.
- [ ] Permit only the VPN endpoint transport outside the tunnel.
- [ ] Capture packets on the physical interface during tunnel loss and reconnect.
- [ ] Test NetworkManager restart, reboot, sleep/resume and endpoint changes.
- [ ] Verify disabling protection restores ordinary connectivity.
- [ ] Test locally before enabling persistent rules; avoid risking remote lockout.

## 4. Release criteria

Do not tag a release or call the package production-ready until package build/install tests and all routing and kill-switch tests pass.
