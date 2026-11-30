#!/bin/bash
# Headless classic-UI screenshots (uses the ONEOOM_SCRIPT debug harness in src/hw/sdl/2/hwsdl2.c).
# usage: ui_shot.sh SAVE OUTDIR "SCRIPT" [extra 1oom options]   (SAVE "-" = start at the main menu)
#   SCRIPT steps: "w MS; k KEY; a KEY (Alt); ^ KEY (Ctrl); c X Y; s NAME; q"  (NAME.png lands in OUTDIR, scaled 3x)
# env: BIN (default build-native/src/1oom_classic_sdl2), DATA, CFG (config lines for the classic UI)
SAVE=$1; OUT=$2; SCRIPT=$3; shift 3
BIN=${BIN:-$(dirname "$0")/../../build-native/src/1oom_classic_sdl2}
DATA=${DATA:-$HOME/.local/share/1oom}
mkdir -p "$OUT"
U=$(mktemp -d)
[ -n "$CFG" ] && printf "%b\n" "$CFG" > "$U/1oom_config_game_classic_sdl2.txt"
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ONEOOM_SHOT_DIR="$U" ONEOOM_SCRIPT="$SCRIPT;q" \
  timeout 120 "$BIN" -user "$U" -data "$DATA" $( [ "$SAVE" != "-" ] && echo -load "$SAVE" ) -skipintro "$@" >"$U/out.txt" 2>&1
for f in "$U"/*.ppm; do
  [ -e "$f" ] && convert "$f" -scale 300% "$OUT/$(basename "${f%.ppm}").png"
done
rm -rf "$U"
