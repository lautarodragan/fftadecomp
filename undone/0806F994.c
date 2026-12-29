/* Unmatched pure-C candidate for [0x0806F994, 0x0806FABC), 296 bytes.
 * Same size, one residual: after `menu->cells[i]++` the original re-reads
 * the byte (ldrb r0,[r6]; lsrs #6) where this source reuses the stored value
 * (lsls #24; lsrs #30).  CSE1 records the store; tried and rejected: every
 * combination of cell pointer / menu->cells[i] / cells[i] for the increment,
 * the reread and the clear, pre-increment in the condition, volatile on the
 * reread or the whole cell (changes allocation), s8 store view, a duplicated
 * increment for cross-jumping, a packed 6/2-bit bitfield view (rereads, but
 * through an unmerged address).  Everything else matches: the list pointer
 * set in both branches of the 0x1B test gives the original 27-path, and
 * width8/icon/first_index as variables assigned in the loop body give the
 * original spill-slot order (see patterns.md, "Spill slots").
 * Previous mixed candidate: git show 0df4c8db:undone/0806F994.c.
 * Near-miss sweep (2026-12-29): CSE1 already forwards the store (the cell
 * address is a loop-top variable and the frame-0 block is skipped with
 * skip_blocks, so the increment shares the loop top's EBB). do/while(0) or
 * for(;;){break;} around the increment or the test did not stop it (r6/r7
 * swap only); an increment duplicated in both arms rereads but loses the
 * cell pointer (else arm reuses the top value, no cross-jump, +16 bytes). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u16 name;
    u8 unknown_02[6];
    u8 kind;
    u8 unknown_09[0x17];
} ItemRecord;

typedef struct {
    u16 id;
    u16 kind;
    u8 sources[4];
} GrantedAbility;

typedef union {
    struct { u16 count; u16 unknown_02; GrantedAbility entries[3]; } records;
    struct { u8 header[8]; u8 sources[20]; } columns;
} GrantedAbilities;

typedef struct { u8 unknown_00[0x10]; u8 *tiles; } Graphics;

typedef struct {
    u8 unknown_00[2];
    u8 cells[4];
    u16 item;
    u8 unknown_08[0x12];
    u8 width;
    u8 height;
    u8 unknown_1C[0x18];
    u8 list[0x1C];
    u16 first_tile;
} Menu0806F994;

extern const ItemRecord g_table_0851D180[];
extern Graphics data_030008B0;
extern u8 func_080C8D14(u16 id, GrantedAbilities *list);
extern void func_080CB9E0(void *destination, u32 graphic);
extern void func_0814186C(const void *source, void *destination, u32 control);
extern u32 func_080CBA14(u8 graphic);
extern void func_0802AB64(void *list, u16 index, u16 tile, u8 width, u8 height,
                          u16 palette, u8 flag);
extern void func_0806F5FC(void *list, u8 width, u8 height);

void CoreRegion_0006F994(Menu0806F994 *menu)
{
    GrantedAbilities abilities;
    u16 buffer[128];
    u8 count;
    u8 width = menu->width;
    u8 i;
    u32 width8;
    u16 *icon;
    u32 first_index;
    void *list;

    if (g_table_0851D180[menu->item].kind == 0x1B) {
        list = menu->list;
    } else {
        count = func_080C8D14(menu->item, &abilities);
        i = 0;
        list = menu->list;
    for (; i < count; i++) {
        u8 *cells = menu->cells; u8 *cell = cells + i;
        u8 value = *cell;
        u32 frame = value & 0x3F;
        width8 = width << 3;
        icon = buffer;
        first_index = width8 - width + 1;
        if (frame == 0) {
            u32 group = value >> 6;
            u16 tile = menu->first_tile + width8 + (i << 3);
            u32 index = group + (i << 3);
            u8 *sources = abilities.columns.sources;
            u8 *source = sources + index;
            u8 palette;
            func_080CB9E0(icon, *source);
            func_0814186C(icon, data_030008B0.tiles + tile * 32, 0x80);
            palette = func_080CBA14(*source);
            func_0802AB64(list, first_index + i * (width << 2),
                          tile, width, 4, palette, frame);
        }
        menu->cells[i]++;
        if ((menu->cells[i] >> 6) == abilities.records.entries[i].kind)
            menu->cells[i] = 0;
    }
    }
    func_0806F5FC(list, menu->width, menu->height);
}
