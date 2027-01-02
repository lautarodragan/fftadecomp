#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0806025C.c; SHA256 cd4b9c9bb8b30f408281e60f1e387c58075196cb2b4ee4d044e6b67311f91d90; original notices retained. */

typedef struct {
    u16 selection;
    u16 row;
} Config0806025C;

typedef struct {
    u8 unknown_00;
    u8 flags;
} Record0806025C;

typedef struct {
    u8 unknown_000[0x1B];
    u8 count;
    u8 unknown_01C[4];
    Record0806025C *records[66];
    Config0806025C configs[1];
} State0806025C;

typedef struct {
    Struct08017AC4 core;
    u8 unknown_14[2];
    u8 visible;
    u8 unknown_17[3];
    u16 selection;
    u8 unknown_1c[4];
} List0806025C;

typedef struct {
    u8 unknown_00[4];
    u16 rows;
    u8 unknown_06[3];
    u8 flags;
    u8 unknown_0a[4];
    u16 tile;
} Rect0806025C;

typedef struct {
    u8 mode;
    s8 count;
    u8 unknown_02[0x0e];
    u8 renderer[0x2c];
    List0806025C list;
    u8 cursor[0x28];
    Rect0806025C rect;
    const void *resource;
} Object0806025C;

typedef void (*Callback0806025C)(void *);

extern State0806025C *data_0200F44C;

extern void InitializeMenuListForWindow(void *, const void *, u16, u16);
extern void ChangeListFlags(List0806025C *, u8, u16);
extern u16 CountVisibleListRows(List0806025C *);
/* s16, as 0806094C declares it: this caller sign-extends the row from 16 bits
 * (lsls/asrs #0x10 at 0x0806032C); func_080601D0 narrows it to s8 itself. */
extern void func_080601D0(Object0806025C *, s16);
extern void RedrawList(List0806025C *);
/* s8 row, as 0805F824 and 0804F948 declare it: both calls sign-extend it from
 * 8 bits (asrs #0x18 at 0x08060370, ldrsb at 0x08060392). */
extern void SetListRowPalette(List0806025C *, s8, u8);
extern void func_0806144C(u8);
extern void InitializeMenuCursors(void *, Callback0806025C, Callback0806025C);
extern void SetListCursorRow(void *, u8);
extern void UpdateMenuCursors(void *);
extern void DrawListCursor(void *);
extern void DrawScrollArrows(void *);
extern u8 func_08060100(void *, int);
extern u32 func_080601B4(const void *, u32);
extern u32 func_080601A4(const void *, u32);

/* Complete target: [0x0806025C, 0x080603F4), 408 bytes: 160 instructions,
 * the six-word jump table and the literal pools. */
void func_0806025C(Object0806025C *object)
{
    u8 *renderer = object->renderer;
    List0806025C *list = &object->list;
    u8 *cursor = object->cursor;
    Rect0806025C *rect = &object->rect;
    Callback0806025C secondary = 0;
    Config0806025C *config = &data_0200F44C->configs[object->mode];
    s32 i;

    InitializeMenuListForWindow(renderer, object->resource, 0x1c0 + rect->tile, rect->rows);
    switch (object->mode) {
    case 7:
        /* Falls into case 3: the call at 0x080602EA runs on into 0x080602EE. */
        ChangeListFlags(list, 1, 4);
    case 3:
        SetListRowPaletteCallback(&list->core, (u32)func_08060100, (u32)object);
        break;
    case 5:
        SetListRowPaletteCallback(&list->core, (u32)func_080601B4, (u32)object);
        break;
    case 6:
        SetListRowPaletteCallback(&list->core, (u32)func_080601A4, (u32)object);
        break;
    case 2:
        ChangeListFlags(list, 1, 4);
        break;
    }
    list->selection = config->selection;
    object->count = CountVisibleListRows(list);
    for (i = 0; i < object->count; i++)
        func_080601D0(object, i);
    RedrawList(list);
    if (object->mode == 5) {
        for (i = 0; i < 2; i++) {
            Record0806025C *record = data_0200F44C->records[data_0200F44C->count - 2 + i];

            if (record && (record->flags & 1))
                SetListRowPalette(list, i, 10);
        }
        if (config->row == 2)
            func_0806144C(0);
    }
    SetListRowPalette(list, config->row, 11);
    if (list->visible < rect->rows)
        secondary = DrawScrollArrows;
    else
        rect->flags |= 1;
    InitializeMenuCursors(renderer, DrawListCursor, secondary);
    SetListCursorRow(cursor, config->row);
    if (!(rect->flags & 0x10))
        UpdateMenuCursors(renderer);
}
