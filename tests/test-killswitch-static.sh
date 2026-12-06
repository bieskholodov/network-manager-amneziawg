#!/bin/sh
set -eu
script="$(dirname "$0")/../scripts/awg-killswitch"
service="$(dirname "$0")/../src/service/nm-amneziawg-service.c"
test -f "$script"
test -f "$service"
grep -q 'policy drop' "$script"
grep -q 'oifname "lo" accept' "$script"
grep -q 'nft delete table' "$script"
grep -q 'family_expr=ip6' "$script"
grep -Eq '^    family_expr=ip$' "$script"
if grep -q 'ct state established,related accept' "$script"; then
    echo "Unexpected permissive established/related rule in Kill Switch" >&2
    exit 1
fi
grep -q 'run_killswitch (TRUE' "$service"
grep -q 'run_killswitch (FALSE' "$service"
grep -q 'self->killswitch_active = TRUE' "$service"
echo "Kill switch static and lifecycle checks passed."
