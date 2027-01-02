#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0802DA00.c; SHA256 6d7ead173bd611a86a09f72cff94ea8aafcc9452b3ff72c6023d1d0c0da5c58a; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* The object at 0x02002FC4 as src/0802D7A0.c and src/08063060.c declare it,
   with the index at 0x3C28 of src/08062CA4.c.  Here the ROM forms its address
   as the 0x02000000 block plus 0x2FC4 (0x0802DA1E), so it is a member. */
typedef struct {
    u8 unknown_000[0xC64];
    u16 index;
    u8 unknown_C66[8];
    u8 total;
    u8 count;
    u16 entries[4];
} SelectionState;

typedef struct {
    u8 unknown_0000[0x1F6A];
    u8 row;
    u8 unknown_1F6B[0x2190 - 0x1F6B];
    u8 phase;
    u8 unknown_2191[0x2FC4 - 0x2191];
    SelectionState selection;
} GlobalState;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern GlobalState gSceneSelectionGlobals __asm__("g_state_02000000");
extern const u16 gSceneSelectionEntryRows[][20] __asm__("g_table_08528E1C");
extern BufferInitializer const gSceneSelectionClearCallbacks[] __asm__("g_callbacks_0836D4B8");
extern u8 GetGameFlag(u16 bitIndex) __asm__("func_080C9540");

enum SceneSelectionEntryFlag {
    SELECTION_SECOND_ENTRY_GAME_FLAG = 0x206,
    SELECTION_THIRD_ENTRY_GAME_FLAG = 0x211
};

/* Complete target: [0x0802DA00, 0x0802DBA0), 416 bytes, 161 instructions.
 */
void BuildSceneSelectionEntryList(u8 value) __asm__("func_0802DA00");
void BuildSceneSelectionEntryList(u8 value)
{
    const u16 *row = gSceneSelectionEntryRows[gSceneSelectionGlobals.row];
    u8 column = value;
    SelectionState *selection = &gSceneSelectionGlobals.selection;

    gSceneSelectionClearCallbacks[0](selection->entries, sizeof(selection->entries));
    selection->count = 0;

    if (gSceneSelectionGlobals.phase == 1)
        return;
    if (gSceneSelectionGlobals.phase == 2) {
        selection->entries[0] = 0x14;
        selection->count = 1;
        selection->total = selection->count + 1;
        return;
    }

    switch (selection->index) {
    case 0x2C:
        selection->entries[0] = 0x53;
        selection->entries[1] = 0x54;
        selection->count = 2;
        selection->total = selection->count + 1;
        return;
    case 0x2B:
    case 0x2E:
        selection->entries[0] = 0x53;
        selection->count = 1;
        selection->total = selection->count + 1;
        return;
    case 0x2D:
        selection->entries[0] = 0x53;
        selection->entries[1] = 0x24;
        selection->count = 2;
        selection->total = selection->count + 1;
        return;
    }

    selection->entries[0] = row[column++];
    selection->count++;
    if (GetGameFlag(SELECTION_SECOND_ENTRY_GAME_FLAG)) {
        column = column < 20 ? column : 0;
        selection->entries[1] = row[column++];
        selection->count++;
    }
    if (GetGameFlag(SELECTION_THIRD_ENTRY_GAME_FLAG)) {
        column = column < 20 ? column : 0;
        selection->entries[2] = row[column];
        selection->count++;
    }
    selection->total = selection->count + 1;
}
