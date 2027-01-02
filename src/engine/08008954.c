#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08008954.c; SHA256 9a6aafea039ec07c0dee7c58958f7d0f11cee431f1a605215b094f9b912f784c; original notices retained. Local adaptation: hex dump removed from a comment. */

/* Complete [0x08008954, 0x08008D4E): 1018 bytes, 414 instructions, the
 * eleven-entry jump table at 0x08008978, five alignment halfwords and
 * nineteen literal words.
 */

typedef struct {
    u8 unknown_00[8];
    u8 mode;                        /* +0x08 */
    u8 unknown_09[7];
} Descriptor08008954;

typedef struct {
    u32 unknown_00;
    void *owner;                    /* +0x04 */
    u16 position;                   /* +0x08 */
    u16 extent;                     /* +0x0A */
    u16 unknown_0c;
    u16 limit;                      /* +0x0E */
    u8 flags;                       /* +0x10 */
    u8 unknown_11[3];
} Panel08008954;

typedef struct {
    u16 phase;                      /* +0x00, func_08008880 */
    u16 row;                        /* +0x02 */
    u16 state;                      /* +0x04 */
    u16 depth;                      /* +0x06 */
    u16 history[8];                 /* +0x08 */
    void *first;                    /* +0x18 */
    void *second;                   /* +0x1C */
    u8 handle;                      /* +0x20 */
    u8 count;                       /* +0x21 */
    u8 command;                     /* +0x22 */
    u8 unknown_23[0x291];
    Descriptor08008954 descriptor;  /* +0x2B4 */
    u8 window[0x2C];                /* +0x2C4 */
    u8 list[0x20];                  /* +0x2F0 */
    Panel08008954 panel;            /* +0x310 */
    Panel08008954 menu;             /* +0x324 */
    u8 unknown_338[0xE90];
    u8 dialog[0xA04];               /* +0x11C8 */
    u8 settings[4];                 /* +0x1BCC */
} State08008954;

/* The options byte at 0x02002FC0: bits 1-2 are read as a two-bit field
 * (lsls #29; lsrs #30 at 0x08008AC2, 0x08008CD4 and 0x08008D18). */
typedef struct {
    u8 unknown_0 : 1;
    u8 speed : 2;
    u8 unknown_3 : 5;
    u8 unknown_1[3];
} Options08008954;

/* The game state at 0x02000000.  Cases 6, 9 and 10 reach it through a local
 * pointer, as func_080099C4 does: the options address is formed at run time
 * from the 0x02000000 base (ldr; movs #0xbf; lsls #6; adds at 0x08008CBE and
 * 0x08008D00), not loaded as one literal. */
typedef struct {
    u8 unknown_0000[0x2FC0];
    Options08008954 options;        /* +0x2FC0 */
} Game08008954;

/* The record at 0x020020D0; func_08008818 names the s16 at +0xB0. */
typedef struct {
    u8 unknown_00[0xB0];
    s16 depth;                      /* +0xB0 */
} Control08008954;

extern State08008954 *data_02009188;
extern Game08008954 g_state_02000000;
extern Control08008954 gTextContext;
extern const u8 g_table_0851BA4E[];

void func_08008D50(void);
u16 func_08008E78(u32 context);
void func_08008E94(void);
/* The call passes the state pointer: ldr r0, [r6] at 0x080089E6, ahead of
 * the bl at 0x080089E8. */
u8 func_08009140(State08008954 *state);
void func_080096E0(void);
void func_08009728(void);
u8 func_080098F4(u16 (*callback)(u32), u32 context);
void func_08009920(u8 mode);
u8 func_080099A4(u32 handle);
void StartDialog(void *window, u32 kind, u8 index, void *first,
                   void *second, u32 x, u32 y, u32 width, u32 height,
                   u32 tile);
u16 UpdateDialog(void);
s8 GetDialogChoice(void);
void SetDialogConfirmKeys(u16 value);
void SetDialogCallbacks(u32 first, u32 second);
void SetDialogCursorTile(s16 value);
void UpdateMenuCursors(void *window);
void CloseWindow(void *window, u8 value);
void SetListCursorFlags(Panel08008954 *panel, u8 flags);
void UpdateScrollArrowFlags(Panel08008954 *panel);
void *func_081443FC(void *destination, const void *source, u32 bytes);

/* The state stack, as func_0804CBB4 spells it: PUSH_STATE saves the current
 * state, POP_STATE resumes the last one saved. */
#define PUSH_STATE() \
    (data_02009188->history[data_02009188->depth++] = data_02009188->state)
#define POP_STATE() \
    (data_02009188->state = data_02009188->history[--data_02009188->depth])

/* The menu panel's flag updates are null-guarded, as func_0804F060's
 * prepare_cursor and func_0804F0F4's deactivate_cursor are: the ROM tests
 * the panel pointer before each (cmp r5, #0 at 0x08008BB8; cmp r2, #0 at
 * 0x08008C12). */
static inline void show_menu(Panel08008954 *menu)
{
    if (menu)
        menu->flags = (menu->flags & ~4) | 0x40;
}

static inline void hide_menu(Panel08008954 *menu)
{
    if (menu)
        menu->flags = (menu->flags & ~0x40) | 4;
}

/* The cases are written in the order of their bodies in the ROM (the jump
 * table at 0x08008978 lists them by value). */
u8 func_08008954(void)
{
    switch (data_02009188->state) {
    case 0:
        func_08008D50();
        data_02009188->state = 4;
        PUSH_STATE();
        data_02009188->state = 2;
        break;
    case 2:
        if (func_080099A4(data_02009188->handle)) {
            func_08008E94();
            POP_STATE();
        }
        break;
    case 4: {
        u8 selection = func_08009140(data_02009188);

        UpdateMenuCursors(data_02009188->window);
        switch (selection) {
        case 0:
            break;
        case 2:
            data_02009188->state = 6;
            break;
        case 3:
            data_02009188->command = 0x1D;
            data_02009188->state = 9;
            PUSH_STATE();
            data_02009188->state = 4;
            PUSH_STATE();
            data_02009188->state = 8;
            PUSH_STATE();
            data_02009188->state = 7;
            break;
        case 4:
            data_02009188->command = 0x1E;
            data_02009188->state = 10;
            PUSH_STATE();
            data_02009188->state = 6;
            PUSH_STATE();
            data_02009188->state = 8;
            PUSH_STATE();
            data_02009188->state = 7;
            break;
        default:
            data_02009188->state = 4;
            PUSH_STATE();
            data_02009188->state = 5;
            break;
        }
        break;
    }
    case 6: {
        Descriptor08008954 *descriptor = &data_02009188->descriptor;
        Game08008954 *game = &g_state_02000000;

        func_08009920(game->options.speed);
        CloseWindow(data_02009188->window, descriptor->mode);
        data_02009188->handle = func_080098F4(func_08008E78, 0);
        data_02009188->state = 3;
        break;
    }
    case 5:
        UpdateScrollArrowFlags(&data_02009188->menu);
        UpdateMenuCursors(data_02009188->window);
        POP_STATE();
        break;
    case 3:
        if (func_080099A4(data_02009188->handle)) {
            data_02009188->depth = 0;
            data_02009188->state = 1;
        }
        break;
    case 7: {
        Panel08008954 *panel = &data_02009188->panel;
        Panel08008954 *menu = &data_02009188->menu;

        StartDialog(data_02009188->dialog, 1, data_02009188->command,
                      data_02009188->first, data_02009188->second,
                      2, 2, 24, 4, 0x3A0);
        SetDialogConfirmKeys(2);
        SetDialogCallbacks((u32)func_080096E0, (u32)func_08009728);
        SetDialogCursorTile(gTextContext.depth);
        if (panel->extent + panel->limit <= 63)
            SetListCursorFlags(panel, 0);
        else
            SetListCursorFlags(panel, 1);
        show_menu(menu);
        UpdateMenuCursors(data_02009188->window);
        POP_STATE();
        break;
    }
    case 8:
        if (UpdateDialog()) {
            s16 result = GetDialogChoice();

            hide_menu(&data_02009188->menu);
            if (result < 0) {
                SetListCursorFlags(&data_02009188->panel, 7);
                data_02009188->depth = 0;
                data_02009188->state = 4;
            } else if (result > 0) {
                SetListCursorFlags(&data_02009188->panel, 7);
                POP_STATE();
                data_02009188->depth = 0;
            } else {
                POP_STATE();
                POP_STATE();
            }
        }
        UpdateMenuCursors(data_02009188->window);
        break;
    case 9: {
        Game08008954 *game;

        func_081443FC(data_02009188->settings, g_table_0851BA4E, 4);
        game = &g_state_02000000;
        func_081443FC(&game->options, data_02009188->settings, 4);
        func_08009920(game->options.speed);
        SetListCursorFlags(&data_02009188->panel, 7);
        UpdateMenuCursors(data_02009188->window);
        data_02009188->depth = 0;
        data_02009188->state = 6;
        break;
    }
    case 10: {
        Game08008954 *game = &g_state_02000000;

        func_081443FC(&game->options, data_02009188->settings, 4);
        func_08009920(game->options.speed);
        UpdateMenuCursors(data_02009188->window);
        data_02009188->depth = 0;
        data_02009188->state = 6;
        break;
    }
    case 1:
        return 1;
    }
    return 0;
}
