# Making a mod

A mod is a directory in `mods/` with a source patch and, if it needs any, added C
files. It is built with the [movable-code build](shiftable-build.md), so functions
may grow and new ones may be added. Your checkout stays untouched: the tool works
on copies.

You need the same tools and the same ROM as for the
[exact build](build-completed-sources.md).

## Steps

```sh
python3 tools/mod.py new my-mod       # creates mods/my-mod/README.md
python3 tools/mod.py open my-mod      # an editable copy in build/mods/my-mod/
```

Edit any file in `build/mods/my-mod/src/`. New C files go in
`build/mods/my-mod/src/mods/my-mod/`. Try it as often as you like:

```sh
python3 tools/mod.py build my-mod --working --input ROM --output OUT.gba
```

When it works, store it:

```sh
python3 tools/mod.py save my-mod
```

The first build takes a few minutes, later ones about ten seconds. It prints which
functions changed. Without `--working` it builds what is stored in `mods/my-mod/`,
also one that you got from somebody else.

`save` writes `mods/my-mod/mod.patch` (only the lines you changed) and copies your
added files next to it. Say in the README what the mod does.

## Example: no laws in battle

In `src/laws/set_laws_of_the_day.c`, `SetLawsOfTheDay` ends by copying up to three law
numbers from the table of the day. Store `LAW_NONE` instead:

```c
    battle->laws[0] = LAW_NONE;
```

and the same for `laws[1]` and `laws[2]`. That is the whole mod. [The law
system](laws.md) lists other places to change. [Text](text.md) has examples that show a
line, a message or a question, and [the battle map](battle-map.md) explains cells and
camera.

Two complete mods used to be in this repository: `mods/anarchy` (this idea) and
`mods/hello-world`, which adds a function with its own text. Both were played and
work. They are in the history: `git show 84cc9198:mods/hello-world/README.md`.

## Rules of thumb

- Call an added function from the original code by declaring it `extern` there and
  using its name. Added code can call any function that has a name in `src/`.
- No new global or static variables that change: there is no memory reserved for
  them. Constant data is fine. A few bits can live in the
  [game flags](engine.md#game-flags), and anything bigger on a heap of the screen.
- Code that runs from IWRAM and the start-up code cannot grow. The build says so.
- If the original source changes later in the lines a mod edits, the build stops
  and names the file. Open the mod again from an older commit, or edit the patch.
- `--elf FILE` writes function names and addresses for a debugger.
- To find the function behind something on screen, see
  [the emulator comparison tool](../tools/emulator/README.md).

## Sharing

Share the directory, not the ROM. A binary patch (IPS, BPS) of a moved build is not
a substitute: it contains most of the game's code, because all of it changed place.
A mod that fits at the original addresses (`--layout retail`) gives a small one.
