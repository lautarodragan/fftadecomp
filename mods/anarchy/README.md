# anarchy

Battles have no laws: nothing is forbidden, and the judge gives no cards.

This is a C version of **Anarchy**, a hack published as romhacking.net hack 941
(<https://www.romhacking.net/hacks/941/>). The idea and the choice of what to
change are its author's. That hack is an 11-byte binary patch; its changes were
traced back to three functions and written again as C. The original patch file is
not included.

| Function | Change | What you see |
| --- | --- | --- |
| `BuildSceneSelectionEntryList` (0x0802DA00) | The laws of the day are stored as 0, "none" | "-" in every row of the law windows. No law can be broken |
| the same | The number of law slots is always 4 (retail: laws + 1) | SYSTEM > Laws in battle always has four rows. The extra slots are where law cards add laws |
| `InitializeBattlePairSelectionContext` (0x0802FB94) | Rows = slots (retail: slots - 1) | The law window opened with SELECT before the battle shows four rows instead of three |
| `IsContentActionGateOpen` (0x0802FB64) | Open with more than 0 slots (retail: more than 1) | No visible effect: with four slots it is open either way |

Nothing grows, so this mod also works at the original addresses:

```sh
python3 tools/mod.py build anarchy --layout retail --input ROM --output OUT.gba
```

## Checked

In an emulator, from the same save, on the day and place of Herb Picking, with
the day's law set to "Fight" in both games. Retail: attacking brings the judge and
"Yellow card for Caines!". This mod: the same attack gives experience and nothing
else. The mod at the original addresses, the mod with moved code, and the original
binary patch gave the same picture and sound for 9,237 frames of that battle.

## What keeps its laws

The function sets the laws of some battles before it reaches the part that
changed, in the original hack too:

- the first fight in Ivalice (phase 2): Items is forbidden. Seen in the emulator;
- mission index 0x2B and 0x2E: Law Cards;
- mission index 0x2C: Law Cards and NoClr Magic;
- mission index 0x2D: Law Cards and Target All.

The last three are read from the source and were not played; which missions they
are is not known yet.

The code of the law cards is unchanged, so a card can presumably still add a law.
That was not tried.
