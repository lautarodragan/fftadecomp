#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0806E384.c; SHA256 b97c657895c297825b8859c40223f5b85838a41876157e6d366db12cc8ba888c; original notices retained. Local adaptation: hex dump removed from a comment. */

/* Complete target: [0x0806E384, 0x0806E48C), 264 bytes, 106 instructions.
 *
 * The item list of one shop category: collect the category's items, draw
 * the window, clear the list's tiles, then restore the saved top row and
 * cursor row (func_0806B6D0 passes them in) clamped to the new item count,
 * four rows being visible.  func_0806E298 (src/0806E298.c) builds the
 * other list the same way, without the clamp. */

typedef struct {
    u8 unknown_00[0xC];
    void *buffer;
    u8 unknown_10[5];
    u8 width;
    u8 height;
} Grid0806E384;

typedef struct {
    u16 item;
    u8 quantity;
    u8 unknown_03;
} Item0806E384;

typedef struct {
    u8 unknown_0000[0x1494];
    u8 window[0x14C0 - 0x1494];
    Grid0806E384 grid;
    u8 unknown_14D8[0x1508 - 0x14D8];
    u8 content[0x446D - 0x1508];
    u8 count;
    u8 unknown_446E[0x4504 - 0x446E];
    Item0806E384 items[0x17C];
} Root0806E384;

typedef struct {
    u8 unknown_00[0x10];
    u8 *destination;
} Display0806E384;

typedef void (*Callback0806E384)(void *);

extern Root0806E384 *data_0200F428;
extern Display0806E384 data_030008B0;
extern u8 data_0600C800[];
extern u16 func_080CC7F8(Item0806E384 *output, u8 selector);
extern void InitializeMenuListForWindow(void *window, const void *content, u16 tile, u16 count);
extern void func_0814186C(const void *source, void *destination, u32 control);
extern void InitializeMenuCursors(void *window, Callback0806E384 draw, Callback0806E384 cursor);
extern void func_0806EB48(void *cursor);
extern void func_0806E170(u16 top, u8 row, u8 mode);
extern void func_0806E48C(void *window);

void func_0806E384(u8 entry, u8 position, u8 row)
{
    u16 fill;
    Grid0806E384 *grid;

    data_0200F428->count = func_080CC7F8(data_0200F428->items, entry);
    InitializeMenuListForWindow(data_0200F428->window, data_0200F428->content,
                  (data_0600C800 - data_030008B0.destination) / 32,
                  data_0200F428->count);
    grid = &data_0200F428->grid;
    /* CpuFill16(0, grid->buffer, width * height << 2): the byte size,
     * halved to halfwords; the * 2 and * 4 spellings give other bytes. */
    fill = 0;
    func_0814186C(&fill, grid->buffer,
                  ((grid->width * grid->height << 2) / 2 & 0x1FFFFF) | 0x01000000);
    InitializeMenuCursors(data_0200F428->window, func_0806EB48, 0);
    if (data_0200F428->count <= position + 4) {
        if (data_0200F428->count > 4) {
            position = data_0200F428->count - 4;
        } else {
            position = 0;
            if (data_0200F428->count <= row)
                row = data_0200F428->count - 1;
        }
    }
    func_0806E170(position, row, 2);
    func_0806E48C(data_0200F428->window);
}
