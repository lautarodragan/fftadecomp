# The engine

What runs every frame, and how to add something of your own. Names and their evidence
are in [`config/names/platform.csv`](../config/names/platform.csv). Saves have
[their own page](saves.md).

## One frame

`AgbMain` sets everything up once and then repeats: wait for the V-blank interrupt,
run `UpdateFrame`.

| During V-blank: `OnVBlank` | After it: `UpdateFrame` |
| --- | --- |
| DMA queue (`RunDmaQueue`) | empty the sprite lists of this frame |
| `gVBlankRoutines` | `gMainRoutines`: the game itself |
| display registers, palette | one step of the random numbers |
| sprites of the last frame | swap the sprite buffers |
| play time, sound, palette effects | read the keys |

Nothing in `UpdateFrame` writes to the hardware. It fills copies in RAM, and the next
`OnVBlank` transfers them:

| Copy | Hardware |
| --- | --- |
| `gDisplayRegisters` | display registers |
| `gPaletteBuffer` | palette memory, 256 background colours and 256 for sprites |
| the four sprite lists (`DrawFrontSprite` and its siblings) | sprite memory |
| `gDmaQueue` (`QueueDmaCopy16` and its siblings) | anything, mostly video memory |

**When a frame takes too long**, V-blank finds `gMainRoutines.working` still at 1. It
then leaves out the display registers, the palette, its effects, and the DMA requests
marked as waiting, so the picture never shows half a change. The play time and the
sound go on. The main loop waits for the following V-blank: the game slows down by
whole frames.

While a link cable is in use, `UpdateLink` runs before `UpdateFrame`.

## Game modes

`gMainRoutines` has three slots. Slot 0 is `UpdateGameMode`. It looks at the top of
`gGameModeStack` and puts the routine of that mode in slot 1:

| Mode | | Mode | |
| --- | --- | --- | --- |
| 1 | world map | 7 | load screen |
| 2 | battles, story scenes, town screens | 9 | opening |
| 5 | title | 11 | company logos |
| 6 | save screen | 3, 4, 8, 10 | menus reached from the world map |

- `SetGameMode(mode)` replaces the current mode, `PushGameMode(mode)` keeps it below,
  `PopGameMode()` goes back. The change happens in the next frame.
- The versions with `At` also give the first step of the routine. That is how the
  world map knows whether it comes back from the save screen or from a shop.
- There is room for **two** modes on the stack, and no check.

## Three ways to do something every frame

**Routine lists** (`engine/routines.h`). A routine gets its slot and a pointer to one
byte that is 0 at the start and survives until the next call. Nearly every screen of
the game is such a state machine:

```c
void UpdateMyScreen(u8 slot, u8 *step)
{
    switch (*step) {
    case 0: /* set up */ *step = 1; break;
    case 1: if (gKeys.pressed & KEY_B) PopGameMode(); break;
    }
}
```

`SetRoutine(&gMainRoutines, 2, MyRoutine)` uses the third slot. `UpdateGameMode` empties
it at every change of the mode, so this is for things that belong to one screen. For
code that always runs, add a call to your function in `UpdateFrame`.

**V-blank jobs.** `StartVBlankJob(function, argument)` calls a function in every
V-blank until it returns something else than 0, for example while a window opens.
There are four places. It returns the number of the place for `IsVBlankJobDone`, and
**0 also when all four are taken**.

**Tasks** (`engine/tasks.h`). A task is an object with a function, data of its own and
children, on a heap. `CreateTask(function, data bytes, event, parent)` makes one; its
function is called with an event, whose first halfword is the state:

| State | Meaning |
| --- | --- |
| 0 | created; the event holds the arguments |
| 1 | about to be freed: release what you allocated |
| 2 | done (`IsTaskDone`), still there |
| 3 | written by the task: free me and my children |
| 0x100 and up | running; the steps of the task itself |

The function may write a new state in the event. Children are freed with their parent.
`gCurrentTasks` exists only while `UpdateTasks` runs: outside of it use the functions
that end in `In` and give the list.

## Keys

`gKeys` (`engine/keys.h`) is filled once per frame:

- `held`: is down;
- `pressed`: went down in this frame;
- `repeat`: like `pressed`, and again and again while a direction is held. Lists use this.

```c
if (gKeys.pressed & KEY_A) ...
if (gKeys.repeat & KEY_DOWN) ...
```

They do not change while `gSystem.running` is 0, for example while the game saves.
A, B, Start and Select together restart the game, at any time.

## Game flags

1536 bits in `gGame.flags`, all 0 in a new game, saved with the rest:
`GetGameFlag(number)` and `SetGameFlag(number, 0 or 1)`. Nothing checks the number.
Next to them are 352 bytes for numbers, `ReadSaveByte` and `WriteSaveByte`. Scripts of
story scenes and battles use both, so a mod can react to the story by reading a flag,
and change what a script does by setting one.

Known ones: 0x207 law cards exist, 0x206 and 0x211 the second and third law, 0x300 and
up finished missions, 0x5AE all missions finished.

## A new game

`InitializeGame` runs at power-on and fills `gGame` with what a new game starts with:
5000 gil, 10 of item 362, 4 of 367 and 373, 2 of 375, the first units, the settings of
`gDefaultSettings`. Change the numbers there. Story scenes come later and may add to it.

## Memory

There is no general heap. Each screen makes one in a fixed buffer with
`InitializeHeap` and throws it away at the end (`AllocateMemory`, `FreeMemory`). Every
block costs 12 bytes more. `AllocateMemory` returns 0 when nothing fits, but most
callers do not check.

Clearing and copying goes through `gClearBytes`, `gCopyBytes` and `gFillBytes`, which
point to copies of these functions in fast RAM.

## Sprites

`DrawFrontSprite` adds to the main list (128 sprites). `DrawFrontSprite` has a list of 48 that
is always above it: cursors and menus. Two more lists, `DrawUpperSprite` and
`DrawBackSprite`, are only used by the opening. The hardware shows 128 in all, front
list first; what is too much disappears without a message. At most 32 different
rotations and sizes exist per frame (`DrawScaledSprite`); one more gets the first.

## Palette effects

A fade needs one call, for example `FadePaletteToBlack(first, count, frames)`. Colours 0
to 255 are for backgrounds, 256 to 511 for sprites. The call returns an effect:

- it stops older effects on the same colours;
- it stays in memory (512 bytes for all) until someone frees it. Call
  `FreePaletteEffectWhenDone` at once, or `FreeFinishedPaletteEffect` every frame;
- `StartPaletteRotation` moves colours around, as in flowing water.

## Random numbers

`NextRandom` gives 0 to 32767. `UpdateFrame` throws one away in each frame, so results
depend on when a button is pressed. The seed is 1 at power-on: with the same input from
the start, everything happens the same way.

## Sound

`PlayMusic(number)`, `FadeOutMusic(speed)`, `PlaySound(number)`. Songs and sounds are in
one list, `gSongs`. `PlaySound` always uses the second effect player; `PlaySoundOn(1,
number)` uses the first, for sounds that should not be cut off. The driver is Nintendo's
m4a, with the names of the public decompilations.

## Link cable

`UpdateLink` exchanges one packet of 16 bytes per frame with the other console.
`SendLinkData` copies a block to an address of the other side, `SwapLinkData` copies one
each way, six halfwords per packet. The addresses are sent as they are and the receiver
does not check them, so **both consoles need the same build**: two mods, or a mod and
the original, would write over each other's memory.

## Surprises

- A lot of unused code is in the cartridge: conversions of numbers to text in three
  bases, 16-bit strings, and a debug monitor for development cartridges at
  `0x08FE0000` that derives from GDB.
- `InitializeLine` and `StepLine` walk along y only. A line without height ends at once,
  at its end point.
- Save slots, the order of effects in `gIntrTable` and the modes are plain tables and
  switches: new entries need more room in RAM, not only in the ROM.
