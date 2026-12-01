#!/bin/bash
# Generate comparable saves: 4 galaxy sizes x 3 seeds, the new galaxy (init_*) and after 20 turns (turn_*).
# usage: gen_saves.sh BINARY OUTDIR [extra args]   (env: DATA=moo data dir, CFGLINE=one config line)
# Vanilla check: run with an unmodified 1oom_cmdline and with this build, then cmp the two OUTDIRs.
# Saves now end with a UI-10 history trailer, so compare only the vanilla length:
#   for f in A/*; do cmp -n $(stat -c%s $f) $f B/$(basename $f); done
BIN=$1; OUT=$2; shift 2
DATA=${DATA:-$HOME/.local/share/1oom}
mkdir -p "$OUT"
for sz in 0 1 2 3; do for gs in 0x1234 0xdeadbeef 0x7; do
  U=$(mktemp -d)
  [ -n "$CFGLINE" ] && echo "$CFGLINE" > "$U/1oom_config_game_cmdline_nop.txt"
  { for i in $(seq 20); do echo n; done; echo quit; } | timeout 120 "$BIN" -user "$U" -data "$DATA" -new 6${sz}2:0:0:$gs:1 "$@" >"$U/out.txt" 2>&1
  cp "$U/1oom_save9.bin" "$OUT/init_${sz}_$gs.bin"
  cp "$U/1oom_save7.bin" "$OUT/turn_${sz}_$gs.bin" 2>/dev/null
  rm -rf "$U"
done; done
