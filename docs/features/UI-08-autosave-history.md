# UI-08 — Auto-save history

**Status:** done (classic menu not yet checked on screen)
**Wishlist:** Multiple historical autosaves.

## 1. How it worked before

1oom already had optional yearly saves (`-yearsave`, config `yearsave`): one `1oom_save_YEAR.bin` per turn, loadable only via `-load YEAR`. Nothing limited how many piled up, and the classic UI could neither enable nor load them.

## 3. Spec (as built)

- **Keep limit:** config `yearsave_keep` (default 0 = keep all, as before). After each yearly save, the save from KEEP years earlier is deleted.
- **Classic UI:** Options → UI Options → Misc gets "Yearly Autosave" and "Autosaves Kept (0=all)". Main menu → Game gets "Load Autosave" (shown when yearly saves exist): pick a year, then Load.
- Command-line UI: unchanged (`-load YEAR`).

## Tests

- 10 turns with keep = 3 leave exactly the 3 newest yearly saves; `-load 2309` loads the newest.

## 4. Open questions

- Toggling the option off and on can leave older saves outside the limit; they are not cleaned up.
