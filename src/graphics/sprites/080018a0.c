/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: Parked/080018A0/080018A0.c
 * Original SHA-256: 6615696bbe2988eb0b9460e3677e1669a9ba56cf423d2c5f95fdd2c210f2efad
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation (2026-12-29, 2026-12-30):
 * [0x080018A0, 0x08001BBC), 796 bytes, exact.
 * - The OAM entry views are volatile and the piece/header/entry types are
 *   those of the matched sibling 0x08A3915C (68% of the opcode skeleton):
 *   the published parked source was 740 bytes.
 * - The local matrix copy is written in the function body, not through the
 *   build_matrix pointer: the original forms each halfword address from sp
 *   (mov r0,sp / adds r0,#2 / add r0,sp,#4), and the destination is
 *   volatile (dead ldrh before each strh).
 * - With the parked `x_high & 1` on a u8, CSE reuses that QImode constant 1
 *   for the mosaic and colour-mode inserts, so loop.c cannot hoist
 *   `(mosaic & 1) << 4` / `(color_mode & 1) << 5` to the original's stack
 *   slots; the piece bitfields avoid it.
 * - The piece height is read once into its own variable and copied into a
 *   separate extent per axis: one `extent` reassigned for both axes is a
 *   single pseudo live across the X test, which kept a copy of the height
 *   in ip and spilled double_size (frame 64 instead of 60). */
#include "abi/upstream/shubshub/pin-ee15e505/oam_lists.h"

typedef struct {
    s16 width, height;
} SpriteSize;

typedef struct {
    u32 scale_x : 16;
    u32 scale_y : 16;
    u32 angle : 16;
} ObjAffineSource;

typedef struct {
    u16 count;
} __attribute__((packed)) SpritePacketHeader;

typedef union {
    struct {
        u32 y : 8;
        u32 unknown_01 : 6;
        u32 shape : 2;
        u32 x : 9;
        u32 unknown_03 : 5;
        u32 size : 2;
        u16 unknown_04;
    } __attribute__((packed)) field;
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
    } __attribute__((packed)) word;
} __attribute__((packed)) SpritePiece;

typedef volatile union {
    struct {
        u32 y : 8;
        u32 affine_mode : 2;
        u32 object_mode : 2;
        u32 mosaic : 1;
        u32 color_mode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 matrix : 5;
        u32 size : 2;
        u16 tile : 10;
        u16 priority : 2;
        u16 palette : 4;
        u16 affine;
    } field;
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
        u16 affine;
    } word;
} SpriteEntry;

extern const SpriteSize data_08149510[16];
extern void func_08141894(const ObjAffineSource *, AffineMatrix *, s32, s32);
extern int func_08000FC8(const volatile AffineMatrix *);

static inline s32 read_sprite_halfword(const u8 *record)
{
    s32 low = record[0];
    s32 high = record[1];
    return (high << 8) | low;
}

/* Complete [0x080018A0, 0x08001BBC), 796 bytes. */
void func_080018A0(const void *source, s32 x, s32 y, u8 object_mode,
                   u8 mosaic, u8 color_mode, u32 tile, u8 priority,
                   u32 palette, s16 scale_x, s16 scale_y, u16 angle,
                   u8 double_size)
{
    volatile AffineMatrix matrix;
    ObjAffineSource transform;
    AffineMatrix result;
    const SpritePiece *piece;
    SpriteEntry *out;
    s16 n;
    s32 slot;
    s32 count = data_03000020[data_03000028];

    if (count >= 128)
        return;

    transform.scale_x = scale_x;
    transform.scale_y = scale_y;
    transform.angle = angle;
    func_08141894(&transform, &result, 1, 2);
    matrix.pa = result.pa;
    matrix.pb = result.pb;
    matrix.pc = result.pc;
    matrix.pd = result.pd;
    slot = func_08000FC8(&matrix);

    out = (SpriteEntry *)data_03000030[data_03000028];
    out += count;
    piece = (const SpritePiece *)((const u8 *)source + 2);
    for (n = ((const SpritePacketHeader *)source)->count; n > 0; n--, piece++) {
        const SpriteSize *size;
        s16 dx, dy;
        s16 extent, extent_y;
        s16 height;

        if (count >= 128) {
            data_03000020[data_03000028] = count;
            return;
        }
        size = &data_08149510[piece->field.shape * 4 + piece->field.size];
        dx = piece->field.x;
        if (dx & 0x100)
            dx |= 0xFF00;
        dx += (s16)x;

        /* The renderer uses the height as the clip extent on both axes. */
        height = size->height;
        extent = height;
        if (double_size) {
            dx -= size->width >> 1;
            extent *= 2;
        }
        if ((dx < 0 && dx + extent < 0) || dx > 239)
            continue;

        dy = piece->field.y;
        if (dy & 0x80)
            dy |= 0xFF80;
        dy += (s16)y;
        extent_y = height;
        if (double_size) {
            dy -= extent_y >> 1;
            extent_y *= 2;
        }
        if ((dy < 0 && dy + extent_y < 0) || dy > 159)
            continue;

        out->word.attr0 = piece->word.attr0;
        out->word.attr1 = piece->word.attr1;
        out->word.attr2 = piece->word.attr2;
        out->field.affine_mode = double_size ? 3 : 1;
        if (object_mode != 3)
            out->field.object_mode = object_mode;
        out->field.mosaic = mosaic;
        out->field.color_mode = color_mode;
        out->field.y = dy;
        out->field.x = dx;
        out->word.attr1 &= 0xC1FF;
        out->word.attr1 |= slot << 9;
        out->field.tile += tile;
        out->field.priority += priority;
        out->field.palette += palette;
        out++;
        count++;
    }
    data_03000020[data_03000028] = count;
}
