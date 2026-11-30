# UI-04 — Research comparison

**Status:** done (checked on screen)

## 1. How it worked before

When a project completes, the "choose the area of research" popup lists the possible next techs by name. 1oom already shows the *highlighted* option's cost at the end of its description, so comparing meant moving the highlight over each option in turn.

## 3. Spec (as built)

- **Classic UI:** every option's label carries its research cost, e.g. "Deep Space Scanner (480)". The same Rules-screen cost multipliers apply as in the description.
- **Command-line UI:** the list shows `Name (N RP)`.

The cost is part of the label because the list rows are drawn over anything the screen's draw callback paints.
