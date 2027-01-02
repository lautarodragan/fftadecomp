# Emulator comparison

Plays the same input on the retail ROM and on another build, side by side, and
reports every difference. Use it to check that a change does only what it should,
or to see a mod working.

```sh
sh tools/emulator/build.sh       # once: fetches and builds mGBA 0.10.5 in build/emulator/

python3 tools/build_shiftable.py --input RETAIL --output MOVED.gba \
  --address-map MOVED.map --random-padding 2 --max-padding 400
python3 tools/emulator/compare.py --reference RETAIL --rom MOVED.gba \
  --address-map MOVED.map --work /outside/the/checkout new-game first-battles
```

`build.sh` needs cmake, a C compiler, the libpng and zlib headers, and access to
github.com.

## What it compares

- the picture of every frame and all sound samples;
- RAM, video memory and save data at intervals (not the I/O registers). A word may differ if it is a code
  address that maps to the new one in the address map. Differences are printed
  once per place.

It also counts undefined instructions (the old code range of a moved build is
filled with them), and lists how many functions ran and how many of the code
pointers in the resources were read (`--coverage` for each table). A run says
nothing about functions that did not run.

Typical harmless `MEMORY` lines are stack leftovers in which half of an old code
address was overwritten: `08130008` against `08c60008`.

## Input scripts

`inputs/*.txt`, in the order in which they build on each other. Give several names
in one run, or run them one by one with the same work directory.

| Script | Covers | Needs |
| --- | --- | --- |
| `new-game` | Title, first scene, name entry, start of the snowball fight | |
| `first-battles` | The snowball fight to the arrival in Ivalice | `new-game` |
| `ivalice` | First fight in Ivalice, pub, shop, unit menus, world map | `first-battles` |
| `save-and-load` | Save, reset, load; writes the save `world` | `ivalice` |
| `herb-picking` | The first mission with a law | `save-and-load` |
| `breaking-a-law` | The law windows before and in a battle, and a yellow card | `save-and-load` |
| `red-card` | The same attack with a knock-out | `breaking-a-law` |
| `law-cards` | Removing a law with an antilaw card, adding one with a law card | `breaking-a-law` |

Commands, one per line, `#` starts a comment:

| Command | Meaning |
| --- | --- |
| `run N KEYS` | N frames with keys held: `A B s`(elect) `S`(tart) `> < ^ v L R`, `-` for none |
| `press N KEYS [IDLE]` | N times: 6 frames held, then 40 (or IDLE) released |
| `fuzz SEED N [KEYS]` | N random key presses; the same seed gives the same input |
| `picture NAME` | PNG of A, and of B if it differs |
| `save NAME`, `load NAME` | emulator states of both games |
| `write-save NAME`, `read-save NAME` | cartridge save data; reading starts both games again with the save of A |
| `reset` | restart both, keeping the save data |
| `different-games` | B is a mod: always write both pictures, do not compare memory |
| `every N` | compare memory every N frames (default 10) |
| `dump ADDRESS N` | print N bytes of memory of both |
| `poke ADDRESS BYTE [A\|B]` | write a byte, in both or in one |
| `until ADDRESS` | single-step A to a Thumb instruction and print the registers |

Pictures, states and saves hold game data. The tool refuses a work directory inside
the checkout; do not commit or publish them.

## The change to mGBA

`mgba-0.10.5.patch` records which ROM bytes are read and executed, counts undefined
instructions, and removes one detail of the prefetch timing that depends on how
close two functions are in the cartridge. Without the last change two builds with
the same instructions would drift apart in timing. Nothing about a real console
follows from a run.

mGBA is Copyright (c) Jeffrey Pfau, licensed under the
[Mozilla Public License 2.0](https://mozilla.org/MPL/2.0/). The patch is under the
same licence. mGBA itself is downloaded, not included. The other files here are
original and under the licence of [`tools/`](../LICENSE).
