/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08043070.c
 * Original SHA-256: 459d97a9eccbc553dd630466248f9a6f4765c05e6c3fa04c16a42d2d9e24ba34
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x48];
} MenuList;

typedef struct {
    u8 unknown_00[0x78];
    MenuList list;
    u8 unknown_C0[0x0C];
} MenuRecord;

typedef struct {
    u8 unknown_000[0x954];
    MenuRecord records[1];
} MenuContext;

extern MenuContext *g_state_03002810;
extern u16 CountVisibleListRows(MenuList *list);
extern void func_08042D4C(s32 slot, s16 item, MenuList *list);

/* Complete [0x08043070, 0x080430CC): 92 bytes, 38 reachable Thumb instructions.
 */
void func_08043070(s32 slot)
{
    u16 count = CountVisibleListRows(&g_state_03002810->records[slot].list);
    s32 item;

    for (item = 0; item < count; item++)
        func_08042D4C(slot, item, &g_state_03002810->records[slot].list);
}
