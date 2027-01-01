# Making a mod

A mod is a directory in `mods/` with a source patch and, if it needs any, added C
files. It is built with the [movable-code build](shiftable-build.md), so functions
may grow and new ones may be added. Your checkout stays untouched: the tool works
on copies.

You need the same tools and the same ROM as for the
[exact build](build-completed-sources.md).

## Build a mod that exists

```sh
python3 tools/mod.py build hello-world --input /path/ffta-us.gba --output /path/hello.gba
```

It prints which functions changed. The first build takes a few minutes, later ones
about ten seconds.

| Mod | What it does |
| --- | --- |
| [hello-world](../mods/hello-world/README.md) | A page of text before the first line of the game. The example for added functions |
| [anarchy](../mods/anarchy/README.md) | No laws in battle. The example for changing a few lines |

## Make your own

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

That writes `mods/my-mod/mod.patch` (only the lines you changed) and copies your
added files next to it. Say in the README what the mod does.

## Rules of thumb

- Call an added function from the original code by declaring it `extern` there and
  using its name. Added code can call any function that has a name in `src/`.
- No new global or static variables that change: there is no memory reserved for
  them. Constant data is fine.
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
