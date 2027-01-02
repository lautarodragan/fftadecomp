#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0802F560.c; SHA256 02437c7d9f4313aec88330263ae562a058f802b09bdb00a6609dcf42df8c822d; original notices retained. */

// Complete [0x0802F560, 0x0802FB64): 1540 bytes, including the jump table
// and literal pools.  The 48-byte function at 0x0802FB64 (called from
// 0x080B8A5C and 0x080B8E7E) is separate and has its own index row.

typedef struct Root0802F560 {
    u8 unknown_0000[0x1F3C];
    u16 law_cards[0];
    u8 unknown_1F3C[0x1CF8];
    u16 laws[0];
} Root0802F560;

typedef struct ItemEntry0802F560 {
    u8 unknown_00;
    u8 recommended;
    u8 unknown_02[14];
} ItemEntry0802F560;

typedef struct Input0802F560 {
    u16 unknown_00;
    u16 pressed;
    u16 repeated;
} Input0802F560;

typedef struct Menu0802F560 {
    u8 unknown_00[3];
    u8 sound;
} Menu0802F560;

typedef struct Map0802F560 Map0802F560;

typedef struct DrawState0802F560 {
    const void *source;
    s16 x;
    s16 y;
    s16 offset_x;
    s16 offset_y;
} DrawState0802F560;

typedef struct Panel0802F560 {
    u16 x;
    u16 y;
    u8 state;
    u8 next_state;
    u8 unknown_06[2];
    u8 height;
    u8 unknown_09;
    u8 added_name_visible;
    u8 width_step;
    s16 row;
    u8 card_list_open;
    u8 column;
    u8 unknown_10[0x457];
    u8 cards_usable;
    s16 cursor_x;
    u8 unknown_46A[0x3DA];
    u8 text_state[0xA04];
    DrawState0802F560 draw;
} Panel0802F560;

extern Panel0802F560 *gLawWindow;
extern Root0802F560 g_state_02000000;
extern Menu0802F560 g_state_0200F390;
extern const ItemEntry0802F560 gLaws[];
extern Input0802F560 data_03000000;
extern Map0802F560 data_030008B0;
extern Map0802F560 data_03000990;

extern void DrawLawWindowText(void);
extern void CloseLawWindow(void);
extern u8 StepLawWindowOpening(void);
extern u8 CountUsableLawCards(void);
extern u8 StepLawWindowClosing(void);
extern u8 StepLawWindowWidening(void);
extern u8 StepLawWindowNarrowing(void);
extern void func_0802542C(u8 sound);
extern s32 func_08025464(void);
extern s32 func_080254A0(void);
extern void func_080294F0(s16 value);
extern void MarkLawsRemovedByCard(u8 filter);
extern void LoadAddedLawName(u8 identifier);
extern void DrawAddedLawName(void);
extern void ShowMarkedLawsRemoved(void);
extern void RestoreMarkedLaws(void);
extern void DrawAddedLawRecommendation(void);
extern void StartDialog(void *context, u8 kind, u16 selection,
                          Map0802F560 *first, Map0802F560 *second, u32 field5,
                          s32 field6, u32 width, u32 height, u32 tile);
extern void SetDialogConfirmKeys(u16 value);
extern u16 UpdateDialog(void);
extern s8 GetDialogChoice(void);
extern void UseLawCard(void);
extern void func_08141540(u16 sound);
extern void func_08141570(s32 player, u16 sound);
extern void StartLawWindowClosing(void);
extern void func_080023D0(void *input);
extern void DrawLawWindowCursor(u8 update);
extern void OpenHelpDialog(void *state, u16 recommended, Map0802F560 *first,
                          Map0802F560 *second);
extern void DrawLawRowIcons(void);

s16 UpdateBattleLawWindow(void)
{
    u16 pressed;
    u16 repeated;
    u16 item;
    u16 recommended;
    s16 result;
    s8 choice;

    switch (gLawWindow->state) {
    case 0:
        DrawLawWindowText();
        gLawWindow->state = 3;
        break;
    case 1:
        choice = gLawWindow->row;
        CloseLawWindow();
        return choice;
    case 3:
        if (StepLawWindowOpening()) {
            gLawWindow->cards_usable = CountUsableLawCards();
            gLawWindow->state = 5;
        }
        break;
    case 4:
        if (StepLawWindowClosing())
            gLawWindow->state = 1;
        break;
    case 6:
        if (StepLawWindowWidening())
            gLawWindow->state = gLawWindow->next_state;
        break;
    case 7:
        if (StepLawWindowNarrowing())
            gLawWindow->state = gLawWindow->next_state;
        break;
    case 9:
        gLawWindow->card_list_open = 1;
        func_0802542C(g_state_0200F390.sound);
        g_control_flags_03000940.winout_lo = 0x1F;
        g_control_flags_03000940.winin_lo = 0x3F;
        g_control_flags_03000940.win0h_hi = 0x88;
        g_control_flags_03000940.win0v_hi = 0x30;
        g_control_flags_03000940.win0h_lo = 0xF8;
        g_control_flags_03000940.win0v_lo = 0x90;
        g_control_flags_03000940.display |= 0x2000;
        gLawWindow->state = 10;
        break;
    case 10:
        if ((result = func_08025464()) != 0) {
            u8 selection;

            if (result < 0) {
                gLawWindow->state = 6;
                gLawWindow->next_state = 5;
                gLawWindow->width_step = 6;
                gLawWindow->row = 0;
                break;
            }
            gLawWindow->row = func_080254A0();
            selection = g_state_02000000.law_cards[gLawWindow->row];
            func_080294F0(selection);
            if (selection > 0x55) {
                MarkLawsRemovedByCard(selection);
                gLawWindow->added_name_visible = 0;
                gLawWindow->state = 6;
                gLawWindow->next_state = 0xD;
                gLawWindow->width_step = 6;
            } else {
                LoadAddedLawName(selection);
                gLawWindow->added_name_visible = 1;
                gLawWindow->state = 6;
                gLawWindow->next_state = 0xB;
                gLawWindow->width_step = 6;
            }
        }
        break;
    case 11:
        {
            s16 x = gLawWindow->cursor_x;
            s16 next = 8;
            s32 distance = 8 - x;

            if (distance != 0) {
                s32 step = distance / 4;

                if (step == 0)
                    step = distance / (distance < 0 ? -distance : distance);
                next = x + step;
            }
            if (next != x)
                gLawWindow->cursor_x = next;
            else {
                gLawWindow->state = 8;
                gLawWindow->next_state = 0xF;
            }
        }
        DrawAddedLawName();
        break;
    case 12:
        gLawWindow->cursor_x -= 0x10;
        if (gLawWindow->cursor_x < -0x68) {
            gLawWindow->cursor_x = -0x68;
            gLawWindow->state = 9;
        }
        DrawAddedLawName();
        break;
    case 13:
        ShowMarkedLawsRemoved();
        gLawWindow->state = 0xF;
        break;
    case 14:
        RestoreMarkedLaws();
        gLawWindow->state = 9;
        break;
    case 8:
        DrawAddedLawRecommendation();
        gLawWindow->state = gLawWindow->next_state;
        break;
    case 15:
        g_control_flags_03000940.win0v_hi = 0x50;
        StartDialog(gLawWindow->text_state, 1, 8, &data_030008B0,
                      &data_03000990, 2, 2, 0x18, 4, 0x3A0);
        SetDialogConfirmKeys(2);
        gLawWindow->state = 0x10;
        DrawAddedLawName();
        break;
    case 16:
        DrawAddedLawName();
        if (UpdateDialog()) {
            if (!GetDialogChoice()) {
                gLawWindow->state = 2;
            } else {
                /* Both arms store width_step (0x0802F8A2, 0x0802F8BA) and
                 * reload the panel through r3 (0x0802F8A4, 0x0802F8BC); only
                 * the tail from 0x0802F8C0 is shared. */
                if (g_state_02000000.law_cards[gLawWindow->row] > 0x55) {
                    gLawWindow->width_step = 0;
                    gLawWindow->next_state = 0xE;
                    gLawWindow->state = 7;
                } else {
                    gLawWindow->width_step = 0;
                    gLawWindow->next_state = 0xC;
                    gLawWindow->state = 7;
                }
                g_control_flags_03000940.win0v_hi = 0x30;
            }
        }
        break;
    case 2:
        DrawAddedLawName();
        UseLawCard();
        gLawWindow->row = 1;
        gLawWindow->state = 4;
        break;
    case 5:
        pressed = data_03000000.pressed;
        repeated = data_03000000.repeated;
        gLawWindow->card_list_open = 0;
        if (pressed & 4) {
            item = g_state_02000000.laws[gLawWindow->row];
            /* The 0x11 store at 0x0802F956 uses the panel pointer loaded at
             * 0x0802F910 for both of its paths, and one sound call at
             * 0x0802F938 serves two tests. */
            if (item == 0)
                func_08141570(1, 0x6B);
            else if (gLawWindow->column == 0)
                gLawWindow->state = 0x11;
            else if ((gLaws + item)->recommended == 0)
                func_08141570(1, 0x6B);
            else
                gLawWindow->state = 0x11;
        } else if (pressed & 1) {
            func_08141540(0x64);
            if (gLawWindow->cards_usable) {
                gLawWindow->width_step = 0;
                gLawWindow->state = 7;
                gLawWindow->next_state = 9;
            } else {
                StartLawWindowClosing();
                gLawWindow->row = 1;
                gLawWindow->state = 4;
                func_080294F0(-1);
                break;
            }
        } else if (pressed & 2) {
            func_08141570(1, 0x69);
            StartLawWindowClosing();
            gLawWindow->row = -1;
            gLawWindow->state = 4;
            func_080294F0(-1);
            break;
        } else {
            if (repeated & 0x30) {
                gLawWindow->column ^= 1;
                if (gLawWindow->column == 0)
                    gLawWindow->draw.x = (gLawWindow->x - 1) * 8 + 2;
                else
                    gLawWindow->draw.x = (gLawWindow->x + 11) * 8 + 6;
                func_08141540(0x6D);
            }
            if (gLawWindow->height > 1) {
                if (repeated & 0x80) {
                    func_080023D0(&data_03000000);
                    func_08141540(0x6D);
                    if (gLawWindow->row < gLawWindow->height - 1)
                        gLawWindow->row++;
                    else
                        gLawWindow->row = 0;
                } else if (repeated & 0x40) {
                    func_080023D0(&data_03000000);
                    func_08141540(0x6D);
                    if (gLawWindow->row > 0)
                        gLawWindow->row--;
                    else
                        gLawWindow->row = gLawWindow->height - 1;
                }
            }
        }
        DrawLawWindowCursor(1);
        break;
    case 0x11:
        recommended = g_state_02000000.laws[gLawWindow->row] + 0x4B8;
        if (gLawWindow->column != 0)
            recommended += 0x106;
        g_control_flags_03000940.bldcnt_lo =
            (g_control_flags_03000940.bldcnt_hi = 0);
        g_control_flags_03000940.winout_lo = 0;
        g_control_flags_03000940.winin_lo = 0;
        g_control_flags_03000940.win0h_hi = (g_control_flags_03000940.win0v_hi = 0);
        g_control_flags_03000940.win0h_lo = (g_control_flags_03000940.win0v_lo = 0);
        g_control_flags_03000940.display &= 0xDFFF;
        OpenHelpDialog(gLawWindow->text_state, recommended, &data_030008B0,
                      &data_03000990);
        DrawLawWindowCursor(0);
        gLawWindow->state = 0x12;
        break;
    case 0x12:
        DrawLawWindowCursor(0);
        if (UpdateDialog())
            gLawWindow->state = 5;
        break;
    }
    DrawLawRowIcons();
    return 0;
}
