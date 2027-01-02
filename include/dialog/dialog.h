#ifndef FFTA_DIALOG_DIALOG_H
#define FFTA_DIALOG_DIALOG_H

#include "text/text.h"
#include "windows/window.h"

/* A window with a text that is printed letter by letter: speech bubbles, questions,
 * messages and help. There is one at a time, gDialog. See docs/text.md. */

/* Chooses the text table and the look, in SetUpDialogKind. */
enum DialogKind {
    DIALOG_MESSAGE = 1,             /* menus: questions, and what was done */
    DIALOG_BATTLE_MESSAGE = 2,
    DIALOG_SCENE = 3,               /* speech of a scene; the table belongs to the scene */
    DIALOG_SHOP = 4,                /* shop, pub, card trader, prison */
    DIALOG_SCENE_TEXT = 5,          /* text of a scene without a window */
    DIALOG_TEXT_6 = 6,
    DIALOG_TEXT_7 = 7,
    DIALOG_MISSION_TEXT = 8,
    DIALOG_MISSION_PAGE = 9,        /* requirements, reward and so on */
    DIALOG_TREASURE = 10,
    DIALOG_MISSION_RESULT = 11,
    DIALOG_FAREWELL = 15,           /* a unit leaves the clan */
    DIALOG_HELP_COMMAND = 16,       /* this and the next: FindHelpText */
    DIALOG_HELP_ABILITY = 17,
    DIALOG_HELP_SKILL_SET = 18,
    DIALOG_HELP_COMBO = 19,
    DIALOG_HELP_TOWN = 20,
    DIALOG_HELP_ITEM = 21,
    DIALOG_HELP_JOB = 22,
    DIALOG_HELP_LAW = 23,
    DIALOG_HELP_LAW_CARD = 24,
    DIALOG_HELP_MISSION_ITEM = 25,
    DIALOG_HELP_TRADE_GOOD = 26,
};

enum DialogState {
    DIALOG_LAY_OUT = 0,
    DIALOG_OPEN_WINDOW = 1,
    DIALOG_WINDOW_OPENING = 2,
    DIALOG_WINDOW_CLOSING = 3,
    DIALOG_START_TEXT = 4,
    DIALOG_PRINT = 5,
    DIALOG_WAIT_FOR_BUTTON = 6,
    DIALOG_WAIT_FRAMES = 7,
    DIALOG_WAIT_FOR_CALLER = 8,
    DIALOG_CHOOSE = 9,
    DIALOG_PAGE_BACK = 10,
    DIALOG_CLOSED = 11,
};

enum DialogOption {
    DIALOG_SHOW_ARROW = 0x001,
    DIALOG_SAVE_BACKGROUND = 0x002,     /* put back what was behind the window */
    DIALOG_LABEL_2 = 0x004,
    DIALOG_LABEL_1 = 0x008,
    DIALOG_LABEL_27 = 0x010,
    DIALOG_LABEL_24 = 0x020,
    DIALOG_PAGE_SOUND = 0x040,
    DIALOG_UNIT_PORTRAIT = 0x080,       /* portrait.unit, not portrait.packed */
    DIALOG_PORTRAIT_VISIBLE = 0x100,
    DIALOG_SAVE_FULL_ROWS = 0x200,
};

enum DialogPortraitSide {
    DIALOG_PORTRAIT_LEFT = 1,
    DIALOG_PORTRAIT_RIGHT = 2,
};

/* The x and y of StartDialog. */
#define DIALOG_CENTERED (-1)
#define DIALOG_AT_END (-2)              /* right or bottom */

enum { MESSAGE_SPEED_FAST = 1 };        /* Settings.message_speed */

/* The text budget, see PrintDialogText. */
#define DIALOG_GLYPH_TIME 0x100
#define DIALOG_SPEED_NORMAL 0x80        /* one glyph in two frames */
#define DIALOG_SPEED_FAST 0x1000
#define DIALOG_TIME_MAX 0x8000
#define DIALOG_TEXT_BYTES 0x200

/* A queued DMA copy, 0x1C bytes. */
typedef struct DialogTransfer {
    u8 opaque[0x1C];
} DialogTransfer;

typedef struct Dialog {
    TextLayer *layer;     /* 0x000: border and text */
    TextLayer *inner_layer;
    u8 state;               /* 0x008: enum DialogState */
    u8 next_state;          /* after one of the waits */
    u8 kind;                /* 0x00A: enum DialogKind */
    u8 motion;              /* enum WindowMotion */
    u16 window_flags;       /* 0x00C: enum WindowFlag */
    s8 x;                   /* 0x00E: tiles, or DIALOG_CENTERED, DIALOG_AT_END */
    s8 y;
    u8 width;               /* 0x010 */
    u8 height;              /* 0x011: rows of text, two for each line */
    u16 tile;               /* 0x012: first tile of the text */
    u16 return_offset;      /* 0x014: into text, after an '@%' or '@r' code */
    u16 speed;              /* 0x016: added to time every frame */
    u16 time;               /* 0x018: a glyph costs DIALOG_GLYPH_TIME */
    u8 text_width;          /* 0x01A: tiles */
    u8 timer;               /* 0x01B: frames */
    u8 automatic;           /* 0x01C: pages do not wait for a button */
    u8 border_tile;
    u8 inner_tile;
    u8 palette;
    u16 confirm_keys;       /* 0x020: next page */
    u16 back_keys;          /* 0x022: page before */
    s16 cursor_tile;        /* 0x024: first tile of arrow and hand */
    u8 waiting_for_caller;  /* 0x026: see ContinueDialog */
    u8 callback_slot;       /* 0x027 */
    u8 silent;              /* 0x028: no sound for the letters */
    u8 page_count;
    u8 page;                /* 0x02A */
    u8 portrait_side;       /* 0x02B: enum DialogPortraitSide, 0: none */
    union {
        void *unit;
        u32 packed;         /* graphics number << 8 | palette number */
    } portrait;
    u32 portrait_vram;      /* 0x030: bytes from 0x06010000 */
    u16 arrow_x;            /* 0x034: pixels */
    u16 arrow_y;
    s8 arrow_phase;         /* 0x038 */
    u8 arrow_timer;
    u16 options;            /* 0x03A: enum DialogOption */
    u16 portrait_x;         /* 0x03C: pixels */
    u16 portrait_y;
    u8 line;                /* 0x040 */
    u8 choice;              /* 0x041: 0, 1, or 0xFF for B */
    u8 choice_vertical;     /* 0x042: up and down instead of left and right */
    u8 choice_width;        /* 0x043: pixels from the first answer to the second */
    Window window;          /* 0x044 */
    TextPen pen;            /* 0x070 */
    u8 *text_tiles;         /* 0x300 */
    u8 *line_tiles;         /* 0x304 */
    u8 *cursor;             /* 0x308: next byte to print */
    u8 text[DIALOG_TEXT_BYTES];     /* 0x30C */
    u8 workspace[DIALOG_TEXT_BYTES]; /* 0x50C: for decompression */
    u8 variable_text[64];   /* 0x70C: of '@%' and '@r' */
    void (*on_open)(void);  /* 0x74C */
    void (*on_close)(void);
    const u8 *portrait_image; /* 0x754 */
    DialogTransfer portrait_transfers[2];
    u16 saved_background[0]; /* 0x790 */
} Dialog;

#define DIALOG_OFFSET(field) ((u32)&((Dialog *)0)->field)
typedef char DialogWindowCheck[DIALOG_OFFSET(window) == 0x44 ? 1 : -1];
typedef char DialogPenCheck[DIALOG_OFFSET(pen) == 0x70 ? 1 : -1];
typedef char DialogTextCheck[DIALOG_OFFSET(text) == 0x30C ? 1 : -1];
typedef char DialogOnOpenCheck[DIALOG_OFFSET(on_open) == 0x74C ? 1 : -1];
typedef char DialogSavedCheck[DIALOG_OFFSET(saved_background) == 0x790 ? 1 : -1];

extern Dialog *gDialog;

/* Open one, then call UpdateDialog every frame until it returns 1. */
extern void StartDialog(Dialog *dialog, u8 kind, u32 entry, TextLayer *layer,
                        TextLayer *inner_layer, s16 x, s16 y, u8 text_width, u8 height,
                        u16 tile);
extern u32 UpdateDialog(void);
extern void ChangeDialogText(u8 kind, u16 entry);
extern void ContinueDialog(void);
extern int GetDialogChoice(void);

/* Between StartDialog and the first UpdateDialog. */
extern void SetDialogPortrait(u8 graphics, u8 palette, u8 right, u32 vram);
extern void SetDialogUnitPortrait(const void *unit, u8 right);
extern void SetDialogUnitPortraitAt(const void *unit, u8 right, u32 vram);
extern void SetDialogConfirmKeys(u16 keys);
extern void SetDialogBackKeys(u32 keys);
extern void SetDialogTextSpeed(u16 speed);
extern void SetDialogCallbacks(void (*on_open)(void), void (*on_close)(void));

/* Steps of the above. */
extern const u8 *SetUpDialogKind(Dialog *dialog, u32 kind, u16 *entry, u8 *prefix);
extern const u8 *SetUpDialogKindForChange(Dialog *dialog, u8 kind, u16 *entry);
extern void LoadDialogText(const u8 *table, const u8 *prefix, u16 entry);
extern void LayOutDialog(void);
extern void OpenDialogWindow(void);
extern void StartDialogText(void);
extern u8 PrintDialogText(u8 at_once);
extern u8 RunTextControl(void);
extern u8 IsSpeechDialog(u8 kind);
extern u8 IsMissionDialog(u8 kind);
extern u8 IsNoticeDialog(u8 kind);
extern u8 IsSpeechOrNoticeDialog(u8 kind);

#endif
