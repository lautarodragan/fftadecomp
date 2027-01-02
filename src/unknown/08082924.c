#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08082924.c; SHA256 2a3ac947d1087f0115e09a49d8ec098755450ee1b0f03b498a9f85c433c0beb7; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete target [0x08082924,0x08082AEC), 456 bytes.
 */

typedef struct {
    u8 unknown_00[8];
    u16 *unknown_08;
    u16 *unknown_0C;
    u16 unknown_10;
    u8 unknown_12[3];
    u8 unknown_15;
    u8 unknown_16;
    u8 unknown_17;
    u8 unknown_18[2];
    u16 unknown_1A;
    u8 unknown_1C[2];
    u8 unknown_1E;
    u8 unknown_1F;
} List08082924;

typedef struct {
    u8 panel[0x2C];
    List08082924 list;
    u8 cursor[0x14];
    u8 settings[0x14];
} Menu08082924;

typedef struct {
    u8 unknown_00[0x30];
    u16 object_id;
    u8 unknown_32[0x16];
    s32 *count;
    Menu08082924 menu;
    const void *resource;
    u8 unknown_C4[8];
} Slot08082924;

typedef struct {
    u8 unknown_0000[0x2C88];
    Slot08082924 slots[1];
} State08082924;

typedef struct {
    u8 unknown_00[0x0E];
    u16 height;
    u8 unknown_10[0x3C];
} RenderObject08082924;

typedef void (*Callback08082924)();

extern State08082924 *data_03002818;
extern RenderObject08082924 data_030009E0[];
extern void InitializeMenuListForWindow(void *object, const void *content, u16 first, u16 second);
extern void func_08081960(List08082924 *list);
extern u16 CountVisibleListRows(List08082924 *list);
extern void func_080814B4(u32 slot, s16 row, List08082924 *list);
extern s32 func_08142950(s32 first, s32 second);
extern void func_0814186C(const void *source, void *destination, u32 count);
extern void InitializeListCursor(u8 *cursor, List08082924 *list, Callback08082924 callback, u8 flags);
extern void InitializeScrollArrows(u8 *settings, List08082924 *list, Callback08082924 callback, u8 flags);
extern void func_08081078(u32 index, void *geometry);
extern void func_0808118C(u32 index, void *context);
extern void func_08085378(void);

/* An inlined copy of func_08085558 (src/08085558.c). */
static inline void inlined_08085558(List08082924 *state, u16 index)
{
    u16 rows = CountVisibleListRows(state) * 2;
    int width = state->unknown_15;
    u16 *destination = state->unknown_08;
    u32 remaining = rows;

    while (remaining != 0) {
        index = (u16)func_08142950(index, state->unknown_17 * 2);
        func_0814186C(state->unknown_0C + width * index,
                      destination, ((u32)(width * sizeof(u16)) >> 1) & 0x001FFFFF);
        destination += state->unknown_1E;
        remaining--;
        index++;
    }
}

static inline void attach_menu(Menu08082924 *menu, Callback08082924 select,
                               Callback08082924 change)
{
    List08082924 *list = &menu->list;

    InitializeListCursor(menu->cursor, list, select, 0);
    InitializeScrollArrows(menu->settings, list, change, 13);
}

void func_08082924(s32 index, u32 refresh)
{
    u16 object_id = data_03002818->slots[index].object_id;
    u16 count;
    s32 row;

    if (!refresh) {
        InitializeMenuListForWindow(data_03002818->slots[index].menu.panel,
                      data_03002818->slots[index].resource,
                      data_030009E0[object_id].height,
                      *data_03002818->slots[index].count);
        func_08081960((List08082924 *)(index * sizeof(Slot08082924) + (u32)data_03002818 + 0x2D00));
    }

    data_03002818->slots[index].menu.list.unknown_10 |= 2;
    count = CountVisibleListRows(&data_03002818->slots[index].menu.list);
    for (row = 0; row < count; row++)
        func_080814B4(index, row, &data_03002818->slots[index].menu.list);

    inlined_08085558(&data_03002818->slots[index].menu.list,
                     data_03002818->slots[index].menu.list.unknown_1A * 2);

    if (!refresh) {
        if (*data_03002818->slots[index].count > 0)
            attach_menu(&data_03002818->slots[index].menu, func_08081078, func_0808118C);
        else
            attach_menu(&data_03002818->slots[index].menu, func_08085378, func_0808118C);
    }
}
