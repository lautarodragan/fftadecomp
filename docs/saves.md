# Saves

The cartridge has a flash chip with 16 sectors of 4 KB. Code:
[`src/saves/flash/`](../src/saves/flash/) and the two screens in
[`src/saves/screen/`](../src/saves/screen/).

## What is saved

`gGame`, the block at 0x02000000, byte for byte. There are three saves:

| Slot | | Bytes |
| --- | --- | ---: |
| 0, 1 | the two saves of the save screen | 0x2FC4: everything before `gGame.battle` |
| 2 | the suspended game | 0x3CA8: with the battle |

The first 0x80 bytes are the header, `SaveHeader` in
[`saves/save.h`](../include/saves/save.h): signature, number, checksum, slot, sectors,
and what the save screen shows.

## Where it is

A save has four parts of one sector each, in any four sectors. `FindSaves` reads the
beginning of all 16 when the game starts and after each write, and keeps
`gSaveSectors`: for each sector, whose part it holds.

Writing (`WriteSaveSlot`):

1. Take free sectors, from a place that depends on how many frames the game has been
   running. This spreads the wear.
2. Write the parts from the last to the first. The first one has the header, so an
   interrupted save has no valid header.
3. Erase the sectors of the old save. Until then the old one is complete.

Two saves and a suspended one need 12 of the 16 sectors, which leaves the four for the
next write.

## Checksum

CRC-32 (the one of zip files) over the whole save, with the checksum, the four sector
numbers and byte 0x16 set to 0. To edit a save: join the four parts by the numbers in
the header, change them, clear these fields, calculate, put them back. `ReadSaveSlot` tries
three times and then refuses the save.

## Names are numbers in a save

A unit holds a pointer to its name. `SaveGame` replaces the pointers by numbers, writes,
and puts them back; `LoadGame` turns them into pointers. So saves survive a mod that
moves the texts. They do not survive one that inserts names in the middle of the list.

## For a mod

- Free bytes of `gGame` are saved without further work. Few are proven to be free; the
  game flags ([engine](engine.md#game-flags)) are the safest place.
- Making `gGame` bigger breaks old saves and the size of `SAVE_BYTES`. All four sectors
  together have room for 0x4000 bytes, so 0x358 are left in the suspended game.
- Saving on the save screen erases the suspended game.
- `LoadGame` ignores the result while it converts the names, see
  [original bugs](original-bugs.md).
