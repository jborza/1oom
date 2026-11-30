#!/bin/bash
# Head-to-head AI test: improved AI on players 1,3,5 then on 2,4,6 over the same seeds.
# Prints the improved empires' share of all planets and population at the end (50% = no difference).
# usage: ai_h2h.sh BINARY TURNS SEED... (env: DATA, CFG = extra config lines, EXTRA = extra options, e.g. -realbattles)
BIN=$1; TURNS=$2; shift 2
DATA=${DATA:-$HOME/.local/share/1oom}
ip=0; tp=0; ipop=0; tpop=0
for seed in "$@"; do for mask in 21 42; do
  U=$(mktemp -d)
  [ -n "$CFG" ] && printf "%b\n" "$CFG" > "$U/1oom_config_game_cmdline_nop.txt"
  timeout 900 "$BIN" -user "$U" -data "$DATA" -new 632:0:0:$seed:0 -aiimproved $mask $EXTRA -simturns $TURNS </dev/null >/dev/null 2>&1
  while read -r pl planets pop; do
    tp=$((tp + planets)); tpop=$((tpop + pop))
    if (( (mask >> pl) & 1 )); then ip=$((ip + planets)); ipop=$((ipop + pop)); fi
  done < <(grep '^Sim: player' "$U/1oom_log.txt" | awk '{print $3, $(NF-8), $(NF-6)}')
  rm -rf "$U"
done; done
echo "improved share: planets $((100 * ip / (tp > 0 ? tp : 1)))% ($ip/$tp), pop $((100 * ipop / (tpop > 0 ? tpop : 1)))% ($ipop/$tpop)"
