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
    u16 phase;                      /* +0x00, UpdateOptions */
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
 * pointer, as SetDefaultNames does: the options address is formed at run time
 * from the 0x02000000 base (ldr; movs #0xbf; lsls #6; adds at 0x08008CBE and
 * 0x08008D00), not loaded as one literal. */
typedef struct {
    u8 unknown_0000[0x2FC0];
    Options08008954 options;        /* +0x2FC0 */
} Game08008954;

/* The record at 0x020020D0; StartOptions names the s16 at +0xB0. */
typedef struct {
    u8 unknown_00[0xB0];
    s16 depth;                      /* +0xB0 */
} Control08008954;

extern State08008954 *gOptionsMenu;
extern Game08008954 g_state_02000000;
extern Control08008954 gTextContext;
extern const u8 gDefaultSettings[];

void OpenOptionsWindow(void);
u16 StepOptionsWindowClosing(u32 context);
void DrawOptionsMenu(void);
/* The call passes the state pointer: ldr r0, [r6] at 0x080089E6, ahead of
 * the bl at 0x080089E8. */
u8 HandleOptionsKeys(State08008954 *state);
void ShowOptionsQuestionWindow(void);
void HideOptionsQuestionWindow(void);
u8 StartVBlankJob(u16 (*callback)(u32), u32 context);
void SetCursorSpeed(u8 mode);
u8 IsVBlankJobDone(u32 handle);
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
void *memcpy(void *destination, const void *source, u32 bytes);

/* The state stack, as func_0804CBB4 spells it: PUSH_STATE saves the current
 * state, POP_STATE resumes the last one saved. */
#define PUSH_STATE() \
    (gOptionsMenu->history[gOptionsMenu->depth++] = gOptionsMenu->state)
#define POP_STATE() \
    (gOptionsMenu->state = gOptionsMenu->history[--gOptionsMenu->depth])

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
u8 UpdateOptionsMenu(void)
{
    switch (gOptionsMenu->state) {
    case 0:
        OpenOptionsWindow();
        gOptionsMenu->state = 4;
        PUSH_STATE();
        gOptionsMenu->state = 2;
        break;
    case 2:
        if (IsVBlankJobDone(gOptionsMenu->handle)) {
            DrawOptionsMenu();
            POP_STATE();
        }
        break;
    case 4: {
        u8 selection = HandleOptionsKeys(gOptionsMenu);

        UpdateMenuCursors(gOptionsMenu->window);
        switch (selection) {
        case 0:
            break;
        case 2:
            gOptionsMenu->state = 6;
            break;
        case 3:
            gOptionsMenu->command = 0x1D;
            gOptionsMenu->state = 9;
            PUSH_STATE();
            gOptionsMenu->state = 4;
            PUSH_STATE();
            gOptionsMenu->state = 8;
            PUSH_STATE();
            gOptionsMenu->state = 7;
            break;
        case 4:
            gOptionsMenu->command = 0x1E;
            gOptionsMenu->state = 10;
            PUSH_STATE();
            gOptionsMenu->state = 6;
            PUSH_STATE();
            gOptionsMenu->state = 8;
            PUSH_STATE();
            gOptionsMenu->state = 7;
            break;
        default:
            gOptionsMenu->state = 4;
            PUSH_STATE();
            gOptionsMenu->state = 5;
            break;
        }
        break;
    }
    case 6: {
        Descriptor08008954 *descriptor = &gOptionsMenu->descriptor;
        Game08008954 *game = &g_state_02000000;

        SetCursorSpeed(game->options.speed);
        CloseWindow(gOptionsMenu->window, descriptor->mode);
        gOptionsMenu->handle = StartVBlankJob(StepOptionsWindowClosing, 0);
        gOptionsMenu->state = 3;
        break;
    }
    case 5:
        UpdateScrollArrowFlags(&gOptionsMenu->menu);
        UpdateMenuCursors(gOptionsMenu->window);
        POP_STATE();
        break;
    case 3:
        if (IsVBlankJobDone(gOptionsMenu->handle)) {
            gOptionsMenu->depth = 0;
            gOptionsMenu->state = 1;
        }
        break;
    case 7: {
        Panel08008954 *panel = &gOptionsMenu->panel;
        Panel08008954 *menu = &gOptionsMenu->menu;

        StartDialog(gOptionsMenu->dialog, 1, gOptionsMenu->command,
                      gOptionsMenu->first, gOptionsMenu->second,
                      2, 2, 24, 4, 0x3A0);
        SetDialogConfirmKeys(2);
        SetDialogCallbacks((u32)ShowOptionsQuestionWindow, (u32)HideOptionsQuestionWindow);
        SetDialogCursorTile(gTextContext.depth);
        if (panel->extent + panel->limit <= 63)
            SetListCursorFlags(panel, 0);
        else
            SetListCursorFlags(panel, 1);
        show_menu(menu);
        UpdateMenuCursors(gOptionsMenu->window);
        POP_STATE();
        break;
    }
    case 8:
        if (UpdateDialog()) {
            s16 result = GetDialogChoice();

            hide_menu(&gOptionsMenu->menu);
            if (result < 0) {
                SetListCursorFlags(&gOptionsMenu->panel, 7);
                gOptionsMenu->depth = 0;
                gOptionsMenu->state = 4;
            } else if (result > 0) {
                SetListCursorFlags(&gOptionsMenu->panel, 7);
                POP_STATE();
                gOptionsMenu->depth = 0;
            } else {
                POP_STATE();
                POP_STATE();
            }
        }
        UpdateMenuCursors(gOptionsMenu->window);
        break;
    case 9: {
        Game08008954 *game;

        memcpy(gOptionsMenu->settings, gDefaultSettings, 4);
        game = &g_state_02000000;
        memcpy(&game->options, gOptionsMenu->settings, 4);
        SetCursorSpeed(game->options.speed);
        SetListCursorFlags(&gOptionsMenu->panel, 7);
        UpdateMenuCursors(gOptionsMenu->window);
        gOptionsMenu->depth = 0;
        gOptionsMenu->state = 6;
        break;
    }
    case 10: {
        Game08008954 *game = &g_state_02000000;

        memcpy(&game->options, gOptionsMenu->settings, 4);
        SetCursorSpeed(game->options.speed);
        UpdateMenuCursors(gOptionsMenu->window);
        gOptionsMenu->depth = 0;
        gOptionsMenu->state = 6;
        break;
    }
    case 1:
        return 1;
    }
    return 0;
}
