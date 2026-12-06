#!/bin/sh
set -eu
script="$(dirname "$0")/../scripts/awg-killswitch"
test -f "$script"
grep -q 'policy drop' "$script"
grep -q 'ct state established,related accept' "$script"
grep -q 'oifname "lo" accept' "$script"
grep -q 'nft delete table' "$script"
grep -q 'family_expr=ip6' "$script"
echo "Kill switch static checks passed."
