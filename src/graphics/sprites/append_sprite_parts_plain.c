/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: Parked/080016D4/080016D4.c
 * Original SHA-256: d2f7b4ff8695e38e3f94e225ed950e3e53928ee68d1ff3fba2b6c25ee132def9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include path pinned under include/abi/upstream/shubshub/pin-ee15e505;
 * the raw and bitfield SpriteEntry views are volatile-qualified, as the
 * upstream README's archived reconstruction describes (424 -> 460 bytes).
 */
/* 0x080016D4, 460 bytes. Emit the visible records into an OAM shadow list. */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef union SpriteEntry SpriteEntry;

typedef struct {
    s16 width, height;
} SpriteSize;

extern const SpriteSize gSpriteSizes[16];

/* The VBlank transfer reads the published OAM shadow bank.  Both views are
 * volatile: the original reads each destination halfword (and the Y byte)
 * immediately before replacing it, the agbcc volatile-bitfield store shape
 * (patterns.md: 0x08A39458, control_flags.h). */
union SpriteEntry {
    volatile struct {
        u16 attr0 : 16;
        u16 attr1 : 16;
        u16 attr2 : 16;
        u16 affine;
    } raw;
    volatile struct {
        u16 y : 8;
        u16 attr0_flags : 8;
        u16 x : 9;
        u16 attr1_flags : 7;
        u16 tile : 10;
        u16 priority : 2;
        u16 palette : 4;
        u16 affine;
    } fields;
};

static inline s32 ReadSpriteHalfword(const u8 *p)
{
    s32 low = p[0];
    s32 high = p[1];
    return (high << 8) | low;
}

s32 AppendSpritePartsPlain(const void *source, s32 x, s32 y, s32 tile,
                  u8 priority, u32 palette, SpriteEntry *out,
                  s32 capacity, s32 count)
{
    const u8 *record;
    s16 remaining;

    if (count >= capacity)
        return count;

    out += count;
    record = (const u8 *)source + 2;
    remaining = ReadSpriteHalfword(source);
    for (; remaining > 0; remaining--, record += 6) {
        const SpriteSize *size;
        s16 dx, dy;
        s32 screen_x;
        u8 x_low, x_high;
        s32 y_low;

        if (count >= capacity)
            return count;

        size = &gSpriteSizes[(record[1] >> 6) * 4 + (record[3] >> 6)];
        x_low = record[2];
        x_high = record[3];
        dx = x_low;
        dx |= (x_high & 1) << 8;

        if (dx & 0x100)
            dx |= -0x100;
        screen_x = (s16)(dx + x);
        if ((screen_x < 0 && screen_x + size->width < 0) ||
            (screen_x > 239 && screen_x + size->width > 239))
            continue;

        y_low = record[0];
        dy = y_low;
        if (dy & 0x80)
            dy |= -0x80;
        dy += y;
        if ((dy < 0 && dy + size->height < 0) ||
            (dy > 159 && dy + size->height > 159))
            continue;

        out->raw.attr0 = (record[1] << 8) | y_low;
        {
            u32 x_low_byte = record[2];
            out->raw.attr1 = (record[3] << 8) | x_low_byte;
        }
        {
            u32 tile_low = record[4];
            out->raw.attr2 = (record[5] << 8) | tile_low;
        }
        out->fields.y = dy;
        out->fields.x = screen_x;
        out->fields.tile += tile;
        out->fields.priority += priority;
        out->fields.palette += palette;
        out++;
        count++;
    }
    return count;
}
