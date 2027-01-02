/* Upstream reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b,
 * src/080270CC.c, blob9c3397461a2f945ac4edad5918cc5f567fefe525.
 * Only project scalar include and original export binding adapted.
 * Local adaptation: hex dump removed from a comment. */
#include "ffta/types.h"

typedef struct {
    u8 unknown_00[0xc];
    u8 visible_entries;
    u8 state;
    u8 unknown_0e[6];
} MenuState;

typedef struct {
    u8 unknown_00[0x80];
    MenuState menu;
    s32 *indices;
    u8 *enabled;
} MenuContext;

typedef struct {
    u8 unknown_00[4];
    u16 id;
    u8 type;
    u8 unknown_07;
} MenuEntry;

typedef struct {
    MenuEntry *entries;
    u8 first;
    u8 last;
    u8 kind;
    u8 width;
    u8 severity;
    u8 count;
} MenuList;

typedef struct {
    u16 name;
    u8 unknown_02[2];
    u8 cost;
    u8 category;
    u8 unknown_06[22];
} ResourceEntry;

typedef struct {
    u8 unknown_00[0x1C];
    u16 points;
} Unit;

typedef struct {
    u8 unknown_00[0x18];
    Unit *unit;
} BattleContext;

extern BattleContext *data_0200F438;
extern const ResourceEntry data_0855187C[];
extern const void *g_table_085567F0[];
extern u32 func_080CCD50(u16 index, u8 selector);
extern u8 func_080CDB3C(const Unit *unit);
extern u16 func_080258C4(const void *unit, u16 value);
extern u16 GetTextWidthInTiles(const u8 *text);

/* Raise the list severity for an entry that has a cost: at least 3, and 4
 * when the cost is over 99.  The ROM has this block twice here, register
 * for register: 0x0802715A-0x0802716A and 0x0802718E-0x0802719E.  It is
 * also twice in func_08026D44 (0x08026DFA-0x08026E0A, 0x08026E36-0x08026E46;
 * this macro text reproduces src/08026D44.c) and twice in func_08026F9C
 * (0x0802702E-0x0802703E, 0x08027054-0x08027064). */
#define RAISE_SEVERITY(list, cost)                                     \
    do {                                                               \
        if ((list)->severity < 3)                                      \
            (list)->severity = 3;                                      \
        if ((cost) > 99)                                               \
            (list)->severity = 4;                                      \
    } while (0)

/* Complete target: [0x080270CC, 0x08027208), 316 bytes, 142 instructions.
 */
void CollectFilteredAbilityRows(MenuContext *, MenuList *) asm("Source52_000270CC");

void CollectFilteredAbilityRows(MenuContext *context, MenuList *list)
{
    MenuState *menu = &context->menu;
    s32 i;
    s32 count;

    list->severity = 0;
    i = list->first;
    count = 0;
    for (; i <= list->last; i++) {
        MenuEntry *entry = &list->entries[i];

        if ((entry->type == 1 || entry->type == 4) &&
            func_080CCD50(entry->id, 0x1E)) {
            const ResourceEntry *resource = &data_0855187C[entry->id];
            u8 width;

            context->indices[count] = i;
            if (func_080CDB3C(data_0200F438->unit) &&
                !func_080CCD50(entry->id, 0x14)) {
                if (resource->cost) {
                    u32 cost = (u8)func_080258C4(data_0200F438->unit, resource->cost);

                    RAISE_SEVERITY(list, cost);
                }
                context->enabled[count] = 0;
            } else if (resource->cost) {
                u32 cost = (u8)func_080258C4(data_0200F438->unit, resource->cost);

                RAISE_SEVERITY(list, cost);
                if (data_0200F438->unit->points < cost)
                    context->enabled[count] = 0;
            }
            count++;
            width = GetTextWidthInTiles(g_table_085567F0[resource->name]);
            if (width > list->width)
                list->width = width;
        }
    }
    if (list->severity)
        menu->state = 9;
    list->count = count;
}
