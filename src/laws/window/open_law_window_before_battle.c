/* 0x0802FB94 OpenLawWindowBeforeBattle */
#include "laws/functions.h"
#include "laws/law_window.h"

extern void (*const ClearPairContextCell)(void *destination, u32 size);
extern void *AllocatePairContext_08022840(u32 size);
extern void SetPairCursorDescriptor_08017FA8(LawWindowSprite *sprite, const void *image, s16 x, s16 y);
extern void RequestPairService_08141540(u32 sound);
extern void LoadLawWindowGraphics(u32 before_battle);
extern const u8 PairAssetA[], PairAssetB[], PairAssetC[];

/* The window for SELECT before the battle. Cards cannot be used here, so the free
 * slot for a card gets no row. */
void OpenLawWindowBeforeBattle(void)
{
    void *allocation;
    LawWindow *window, *placed, *configured;
    Game *game;

    CompactLawCards();
    allocation = AllocatePairContext_08022840(7168);
    gLawWindow = allocation;
    ClearPairContextCell(allocation, sizeof(LawWindow));
    window = gLawWindow;
    game = &gGame;
    window->rows = game->battle.law_slots - 1;
    placed = gLawWindow;
    placed->x = 3;
    placed->y = 7 - placed->rows;
    placed->allocation = allocation;
    gLawWindow->card_count = CountLawCards();
    gLawWindow->law_count = CountActiveLaws();
    gLawWindow->column = 0;
    configured = gLawWindow;
    configured->name_middle = PairAssetA;
    configured->name_right = PairAssetB;
    configured->name_left = PairAssetC;
    {
        int cursor_x = (configured->x - 1) * 8 + 2;
        int cursor_y = configured->y + 2;

        SetPairCursorDescriptor_08017FA8(&configured->cursor, PairAssetC,
            (s16)cursor_x, (s16)(cursor_y * 8));
    }
    gLawWindow->unknown_1254 = 160;
    RequestPairService_08141540(101);
    LoadLawWindowGraphics(1);
    gLawWindow->state = 0;
}
