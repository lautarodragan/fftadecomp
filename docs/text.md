# Text, dialogs and windows

What the code in [`src/text/`](../src/text/), [`src/dialog/`](../src/dialog/),
[`src/caption/`](../src/caption/) and [`src/windows/`](../src/windows/) does. Types
are in [`include/text/`](../include/text/), [`dialog/`](../include/dialog/) and
[`windows/`](../include/windows/). Every name has its evidence in
[`config/names/text.csv`](../config/names/text.csv).

## How a text is stored

In memory a text is a row of bytes that ends with 0:

- **A glyph** is two bytes: 0x80 and the number of the glyph (`0x81`, `0x82`... for
  the next pages of the font).
- **A code** is `@` and a letter, for some letters with one more byte.

| Character | Glyph |
| --- | --- |
| `A` to `Z` | 0xB0 + n |
| `a` to `z` | 0xCA + n |
| `0` to `9` | 0x118 + n (bytes `81 18` for 0) |
| `.` `?` `!` `,` `'` | 0xE4, 0xEA, 0xEB, 0xEC, 0xF4 |

There is no glyph for a space: it is the code `@s`. Names of units may also be a byte
1 and then one byte, glyph + 1, for each letter.

| Code | Effect |
| --- | --- |
| `@n` | New line |
| `@s` | 6 pixels to the right |
| `@p` `@a` | Wait for a button, with and without the arrow |
| `@c` | Clear; the next page begins |
| `@l` n | Colour, 0: normal |
| `@%` n | Put in a text or number, see below |
| `@r` n | Name of a character of the story |
| `@g` n | Icon of 16 pixels |
| `@<` n, `@>` n | Move by n pixels |
| `@y` | The rest of the line at the right edge |
| `@t` n | Wait n frames |
| `@!` n | Play sound 147 + n, and no more sound for the letters |
| `@x`, `@u` | The rest at once; normal speed again |
| `@k` | This and the next pages do not wait for a button |
| `@w` | Wait until the code calls `ContinueDialog` |
| `@S` n | Two answers, see below |

`@f` with two bytes is skipped. All are in `enum TextCode`.

In the ROM texts are in tables: 16-bit offsets, then entries. An entry is a halfword
(`TEXT_ENTRY_COMPACT`, `TEXT_ENTRY_COMPRESSED`, the number of lines in bits 4 to 7) and
the text. Most are compact (one byte for a glyph or a code) and compressed. `LoadText`
turns all of them into the form above, so a mod only has to write that one.

## Dialogs

Speech bubbles, questions, messages and help are one thing, a `Dialog`:

```c
StartDialog(dialog, kind, entry, &gBackground2, &gBackground3, x, y, width, height, tile);
/* every frame, until it returns 1 */
UpdateDialog();
```

The kind chooses the text table (`gDialogTexts`) and the look, in `SetUpDialogKind`:

| Kind | Use | Look |
| --- | --- | --- |
| 1, 2 | Questions and messages | light window, text at once |
| 3 | Speech in a scene; its table belongs to the scene | bubble, portrait left |
| 4 | Shop, pub, card trader, prison | bubble, portrait right |
| 5, 6, 7 | Scene texts and others | no window |
| 8, 9 | Mission: description, and the pages with the details | dark window |
| 10 to 15 | Treasure, result of a mission, farewell | bubble, portrait left |
| 16 to 26 | Help: commands, abilities, items, jobs, laws... | light window |

`OpenHelpDialog` takes one number that counts through all help tables.

`x` and `y` are tiles; `DIALOG_CENTERED` and `DIALOG_AT_END` work for both. Width and
height 0 take the size of the text. `tile` is the first of width × height free tiles of
the background.

**Speed.** Every frame adds `speed` to `time`, and a glyph costs 0x100. Normal is 0x80,
one letter in two frames. `SetDialogTextSpeed` changes it. When the player chose the fast
speed (`gGame.settings.message_speed`), `SetUpDialogKind` and `SetDialogTextSpeed` always
take 0x1000, sixteen letters in one frame.

**Answers.** `@S` n, first answer, 0, second answer, 0. The high half of n is the
layout: 0 one above the other (the first answer then ends with `@n`), 1 side by side.
The low half is the answer that is chosen at the start. Afterwards `GetDialogChoice()`
is 0, 1 or -1 for B. It is kept in a byte of the save, and stays there until the next
question.

## Texts that depend on something: `@%`

`WriteTextVariable` calls one function of `gTextVariables` for each code. They read
`gTextContext` (or `gGame`), so the caller fills it **before** the text is shown. The
ones a mod can use anywhere:

| Code | Shows | Field |
| --- | --- | --- |
| 00, 03 | Name of the player, of the clan | `gGame.player_name`, `clan_name` |
| 04, 0A, 0E, 10, 11, 3A | A number | `value.number` |
| 44 | A number with three digits | `number_0e` |
| 20, 41 | Any text | `value.name` |
| 0C, 53, 54 | Name of a unit | `object.unit` |
| 07, 0F | An item; above 0x178 a law card | `number_0e` |
| 06 | An item | `number_0c` |
| 05 | A trade good | `number_0e` |
| 15 | A mission item | `number_0c` |
| 21, 45, 46, 47 | Item, mission item or law card | `object.reward`: kind << 16 \| number |
| 1C, 32 | Title of a mission | `subject.mission`, or `number_0c` if that is 0 |

The same mission gives 14 (who was sent), 16 to 19, 1A, 24 and 25 (what it requires), 1B
(fee), 1D and 1E (days, goal), 22 and 23 (items taken along), 81 to 85 (rewards) and 88
(place). 1F, 26 to 2E, 2F and 30 are the clan: title, skills, points, areas, missions.
33 to 37, 42 and 43 are another clan in `subject.clan`. 38, 39, 49 to 52 are a forged
weapon.

80, 87, 89, 13, 55, 56 and 90 to AC are different: `LoadText` replaces them at once, with
texts about a mission.

## Showing something from a mod

### Change or add a line of a dialogue

Every dialog gets its text in `LoadDialogText`. It knows the table and the entry, and
`gDialog->text` holds the result: 0x200 bytes. Write there after `LoadText`, or write
your own page first and let the original follow:

```c
    if (table == SCENE_TABLE && entry == 0) {
        length = WriteAsciiText(gDialog->text, "Hello!");
        /* "@p@c": wait, next page */
    }
    LoadText(&gDialog->text[length], table, ...);
```

`length` in that function is one byte: make it `u32` if your page is longer than 255
bytes, about 120 letters.

A function that turns ASCII into the codes above is in the history:
`git show 7b623859^:mods/hello-world/text.c`.

### A line over the battle

A caption is the easiest window: one line in a bar at the top. This shows one while L is
held. Call it from `UpdateMap`, state `MAP_LOAD_UPDATE_RUNTIME`, which runs every frame
of a battle.

```c
#include "engine/keys.h"
#include "text/caption.h"

typedef struct {
    Caption caption;
    u8 text[0x80];
} OurCaption;

void UpdateOurCaption(void)
{
    OurCaption *ours = (OurCaption *)gCaption;

    if (gCaption == 0) {
        if (!(gKeys.pressed & KEY_L))
            return;
        ours = AllocateInBattle(sizeof(OurCaption));        /* func_08022840 */
        ours->text[WriteAsciiText(ours->text, "Hello from a mod!")] = 0;
        InitializeCaption(&ours->caption, ours->text, &gBackground2, &gBackground3, 0xE0);
        ShowCaption(-1, 1, CAPTION_TEXT_ONLY, 24, 0, 0);
    } else if (gCaption->texts != ours->text) {
        return;                                             /* one of the game's */
    }
    UpdateCaption();
    if (gCaption == 0)
        FreeInBattle(ours);                                 /* func_08022854 */
    else if (gCaption->state == CAPTION_SHOWN && !(gKeys.held & KEY_L))
        CloseCaption();
}
```

### A question of your own

The kinds only take entries of the game's tables. Start one, and write over its text
before the first `UpdateDialog`:

```c
static void OnClose(void) {}                /* only to recognize our dialog */

    dialog = AllocateInBattle(sizeof(Dialog) + 26 * 6 * 2 * 2);
    StartDialog(dialog, DIALOG_MESSAGE, 0, &gBackground2, &gBackground3, 2, 2, 24, 4, 0x3A0);
    SetDialogCallbacks(0, OnClose);
    text = dialog->text;
    text += WriteAsciiText(text, "Is this a mod?\n");
    *text++ = TEXT_CODE;
    *text++ = TEXT_CHOICE;
    *text++ = 0x11;                         /* side by side, starts on the second */
    text += WriteAsciiText(text, "Yes");
    *text++ = 0;
    text += WriteAsciiText(text, "No");
    *text++ = 0;
    *text = 0;
```

then `UpdateDialog()` every frame while `gDialog` is set and `gDialog->on_close` is
`OnClose`; when it returns 1, read `GetDialogChoice()` and free the memory. The bytes
after the `Dialog` hold what was behind the window.

Both examples were built and tried in a battle in an emulator.

### What to look out for

- **There is one dialog and one caption.** `gDialog` and `gCaption` are 0 when there is
  none. `StartDialog` does not ask: it replaces the one that is open. Update and free
  only your own.
- **The menu behind it still gets the buttons.** In the example above, B closes the
  question and the command menu. Skip the game's own update while yours is open.
- **Tiles.** Nobody checks that `tile` is free. 0xE0 for a caption and 0x3A0 for 24 × 4
  tiles of a dialog are what the game itself uses in battle.
- **Unknown codes.** `DrawTextLine` never ends when it meets a letter that it does not
  know (`@p`, `@l` and `@y` among them): captions and list rows only take `@n`, `@c`,
  `@s`, `@<`, `@>`, `@!`, `@t`, `@%`, `@g`, `@u` and `@x`.
- Each `@%` has room for 0x2C bytes in lists, 64 in a dialog.

## Windows and lists

`InitializeWindow` takes place, size and look (`enum WindowFlag`); `OpenWindow` starts
it, and `UpdateWindow` draws one step of the opening in each VBlank. To draw it there,
pass it to `StartVBlankJob`; `UpdateCaption` is a short example. `CloseWindow`
works the same way. `GetWindowWidthForText` and `GetWindowHeightForText` give the outer
size.

Text in a window: `ClearTextTiles`, `PlaceWindowTextTiles`, then `DrawText` (a block) or
`DrawTextLine`.

A `Menu` is a `Window`, a `List` and two `ListCursor`s, the hand and the arrows. The
list has a tilemap of its own with all its rows, and `DrawList` copies the visible
ones. `StepList` moves it when `CanScrollList` allows. `get_row_palette` is a function
that gives the colour of a row, for the ones that cannot be chosen.

## Where to change what

| To change | Look at |
| --- | --- |
| Text speed | `SetUpDialogKind`, `SetDialogTextSpeed`, `DIALOG_SPEED_NORMAL` |
| Look or place of a kind of dialog | `SetUpDialogKind` |
| Colours of texts | `gTextColors`, `SetTextPenColor` |
| The font | `gGlyphs` and `gGlyphWidths`; [`tools/font_codec.py`](../tools/font_codec.py) |
| A new `@%` code | `gTextVariables`; the entries 0x57 to 0x7F are free |
| Sounds of dialogs | the `SOUND_` constants in `update_dialog.c`, `open_dialog_window.c` |

The colours other than the normal one share one place in the palette: two of them on the
screen at the same time look the same.
