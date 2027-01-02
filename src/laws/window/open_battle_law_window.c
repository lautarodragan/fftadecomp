/* 0x0802F400 OpenBattleLawWindow */
#include "laws/functions.h"
#include "laws/law_window.h"

extern void (*const gClearBytes)(void *destination, u32 size);
extern void *AllocatePairContext_08022840(u32 size);
extern void SetCursorSprite(LawWindowSprite *sprite, const void *image, s16 x, s16 y);
extern void PlaySound(u32 sound);
extern void LoadLawWindowGraphics(u32 before_battle);
extern const u8 PairAssetA[], PairAssetB[], PairAssetC[];

extern void ResetPairWidget_080255FC(u32 sound);
extern u8 gTitleResult[];
struct gDisplayRegisters { u8 before[74]; volatile u8 byte74, byte75; };
extern struct gDisplayRegisters gDisplayRegisters;

/* SYSTEM > Laws in a battle: one row for each slot, with the free one. */
void OpenBattleLawWindow(u32 allocation_bytes)
{
    void *allocation;
    LawWindow *window, *placed, *configured, *pointed;
    Game *game;
    u8 zero;

    gDisplayRegisters.byte75 = 0;
    zero = gDisplayRegisters.byte75;
    gDisplayRegisters.byte74 = zero;
    CompactLawCards();
    allocation = AllocatePairContext_08022840(allocation_bytes);
    gLawWindow = allocation;
    gClearBytes(allocation, sizeof(LawWindow));
    window = gLawWindow;
    game = &gGame;
    window->rows = game->battle.law_slots;
    placed = gLawWindow;
    placed->x = 1;
    placed->y = 9;
    placed->allocation = allocation;
    gLawWindow->card_count = CountLawCards();
    gLawWindow->law_count = CountActiveLaws();
    gLawWindow->column = 0;
    configured = gLawWindow;
    configured->name_middle = PairAssetA;
    configured->name_right = PairAssetB;
    configured->name_left = PairAssetC;
    LoadLawWindowGraphics(0);
    pointed = gLawWindow;
    {
        int cursor_x = (pointed->x - 1) * 8 + 2;
        int cursor_y = pointed->y + 2;

        SetCursorSprite(&pointed->cursor, PairAssetC,
            (s16)cursor_x, (s16)(cursor_y * 8));
    }
    ResetPairWidget_080255FC(gTitleResult[3]);
    PlaySound(101);
    gLawWindow->state = 0;
}
