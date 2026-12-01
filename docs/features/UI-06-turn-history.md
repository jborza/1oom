# UI-06 — Turn history

**Status:** done (v1). Checked on screen with tests/tools/ui_shot.sh.

![Turn log](img/UI-06-turn-log.png)

## Spec (as built)

- **The log:** the 64 most recent entries, newest first. Each has a year, the players who know about it, and up to 99 characters of text.
- **Recorded:**
  - **Technologies** you gain, and how: researched, traded for, stolen.
  - **Planets changing hands:** colonized, taken, lost. Shown to the players involved and to everyone who has explored the star.
  - **Treaty changes:** war, peace, pacts, alliances. Shown to both parties.
  - **Galactic news:** all vanilla random events and broadcasts, for everyone.
  - **EVT-01 and RAC-02 event messages** for the empire they happen to.
- **For humans only:** entries for AI players are not kept, so AIs cannot crowd the log.
- **Formatting:** multi-line news is joined onto one line.
- **No rule:** recording is always on, because it changes nothing in the game.
- **Classic UI:** Races → Status → **L** (header hint "(H)ist (B)attle (L)og"). Long entries wrap.
- **Cmdline UI:** `log`.
- **Save:** an `LOG1` block after the other trailer blocks. Older saves start with an empty log.

## Testing

- **Save round trip:** 40 turns of a cmdline game, then saved and reloaded; the log was the same.
- **AI-played save:** techs, treaties and colonizations all recorded. That run also showed AI entries crowding the log, which led to the humans-only rule.
- **ASAN:** a 60-turn cmdline game ran clean.
- **Vanilla:** 22/22 saves identical up to the trailer.

## Not done

- Battles have their own log (CBT-03, Races → Status → B) and are not repeated here.
- No filtering or paging beyond what fits on one screen. The cmdline `log` lists everything.
