#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;
extern u8 *volatile JobMenuOwner;
extern void *JobMenuResources[];
extern const u8 JobRowFrames[];
extern const u8 JobRowGraphics[];
extern void PrepareJobRow(void *, u16);
extern s32 SignedRemainder(s32, s32);
extern void SortJobRowKeys(u16 *, s32, s32);
extern void ConfigureJobRow(void *, u16, u32, u8, u8, u32, u32,
                            const u8 *, const u8 *, u16, s8);

#define WORD_AT(p,o) (*(s32 *)((u8 *)(p)+(o)))
u32 UpdateJobRowsAndSlide(void) __asm__("CoreScene34_00085820");
u32 UpdateJobRowsAndSlide(void)
{
    u16 keys[12]; /* Real24B local buffer at originalSP28;28B outgoing words. */
    register s32 index __asm__("r6");
    index = 0;
    while (index < WORD_AT(JobMenuOwner, 0x1270)) {
        PrepareJobRow(JobMenuResources[1], (u16)index);
        index++;
    }
    index = 0;
    {
        u8 *volatile *cell_working = &JobMenuOwner;
        s32 initial_count;
        u32 count_offset;
        u8 *count_owner;
        u8 *volatile *owner_cell;
        count_owner = *cell_working;
        count_offset = 0x1270;
        initial_count = WORD_AT(count_owner, count_offset);
        owner_cell = cell_working;
        if (index < initial_count) {
            u16 *key = keys;
            do {
                u8 *owner = *cell_working;
                s32 count;
                u8 *count_address;
                s32 numerator = index + owner[0x1275];
                s32 row;
                register s32 phase __asm__("r1");
                register u32 y __asm__("r2");
                /* Capture argument0 before loading the actual denominator. */
                count_address = owner + count_offset;
                count = WORD_AT(count_address, 0);
                row = SignedRemainder(numerator, count);
                {
                    u8 *wrap_slide;
                    u32 last_row_offset;
                    if (row == 0) {
                        wrap_slide = owner + 0x1276;
                        if (*(s8 *)wrap_slide < 0)
                            goto key_wrapped;
                    }
                    phase = row * 8 + *(s8 *)(owner + 0x1276);
                    goto key_phase_ready;
                key_wrapped:
                    last_row_offset = ((u32)count - 1) << 3;
                    phase = *(s8 *)wrap_slide;
                    phase = (s32)((u32)phase + last_row_offset);
                    phase = (s32)((u32)phase + 7);
                key_phase_ready:
                    ;
                }
                /* Original phase becomes a wrapping full-word byte offset in R1. */
                phase = (s32)((u32)phase << 3);
                {
                    u8 *y_field_base = owner + 0x13E8;
                    y = WORD_AT(y_field_base, phase);
                }
                {
                    u32 mask = 255;
                    y ^= mask;
                }
                {
                    register u32 packed_key __asm__("r0") = y << 8;
                    *key = packed_key | (u32)index;
                }
                key++;
                index++;
                /* R1 was call-clobbered; redefine it from the preserved cell. */
                cell_working = owner_cell;
                count_owner = *cell_working;
                count_offset = 0x1270;
            } while (index < WORD_AT(count_owner, count_offset));
        }
    }
    SortJobRowKeys(keys, 0, WORD_AT(JobMenuOwner, 0x1270) - 1);
    index = 0;
    {
        register s32 draw_ordinal __asm__("r8") = index;
    while (draw_ordinal < WORD_AT(JobMenuOwner, 0x1270)) {
        s32 ordinal_working = draw_ordinal;
        s32 selected;
        u32 key_byte_offset;
        u8 *draw_field_address;
        u8 *owner;
        s32 count;
        u32 draw_count_offset;
        u32 cursor_offset;
        s32 mirror;
        s32 row;
        register s32 phase __asm__("r1");
        s32 x, y;
        /* The low ordinal is consumed by the key address before selected exists. */
        key_byte_offset = (u32)ordinal_working << 1;
        selected = ((u8 *)keys)[key_byte_offset];
        /* These three captured values really survive both remainder calls. */
        owner = JobMenuOwner;
        __asm__("" : "+r"(owner));
        draw_count_offset = 0x1270;
        draw_field_address = owner + draw_count_offset;
        count = WORD_AT(draw_field_address, 0);
        mirror = SignedRemainder(count - selected, count);
        cursor_offset = 0x1275;
        draw_field_address = owner + cursor_offset;
        row = SignedRemainder(selected + *draw_field_address, count);
        {
            u8 *wrap_slide;
            u32 last_row_offset;
            if (row == 0) {
                wrap_slide = owner + 0x1276;
                if (*(s8 *)wrap_slide < 0)
                    goto draw_wrapped;
            }
            phase = row * 8 + *(s8 *)(owner + 0x1276);
            goto draw_phase_ready;
        draw_wrapped:
            last_row_offset = ((u32)count - 1) << 3;
            phase = *(s8 *)wrap_slide;
            phase = (s32)((u32)phase + last_row_offset);
                    phase = (s32)((u32)phase + 7);
        draw_phase_ready:
            ;
        }
        phase = (s32)((u32)phase << 3);
        {
            u32 field_offset = 0x13E4;
            register u8 *field_base __asm__("r0");
            /* Original field address is formed before adding the row byte offset. */
            field_base = owner + field_offset;
            x = WORD_AT(field_base, phase);
            field_offset += 4;
            field_base = owner + field_offset;
            y = WORD_AT(field_base, phase);
        }
        if ((u32)(y - 1) <= 190 && x > -16 && x <= 219) {
            u32 tile;
            u32 style;
            u32 rows_address;
            u32 selected_address;
            if (selected <= 7)
                tile = selected * 20 + 128;
            else
                tile = (selected - 8) * 20 + 664;
            rows_address = (u32)JobMenuOwner;
            selected_address = rows_address + (u32)selected * 28u;
            style = *(u8 *)(selected_address + 0x1289);
            /* Root becomes the actual mirror-record partial base only after that read. */
            rows_address += (u32)mirror * 28u;
            if (!*(u8 *)(rows_address + 0x1284))
                style += 3;
            ConfigureJobRow(JobMenuResources[1], (u16)draw_ordinal, 0, (u8)x, (u8)y,
                            0, 1, JobRowFrames, JobRowGraphics, (u16)tile, (s8)style);
        }
        draw_ordinal++;
    }
    }
    {
        u8 *volatile *slide_cell = &JobMenuOwner;
        register u32 slide_offset __asm__("r4");
        u8 *slide_owner;
        u8 *slide;
        u32 raw_slide;
        s32 signed_slide;
        /* Both original address components remain live to the fresh-root clear. */
        slide_owner = *slide_cell;
        slide_offset = 0x1276;
        slide = slide_owner + slide_offset;
        raw_slide = *slide;
        signed_slide = *(s8 *)slide;
        __asm__("" : "+r"(signed_slide));
        if (!signed_slide)
            goto inactive;
        if (signed_slide > 0) {
            raw_slide++;
            *slide = raw_slide;
            if ((s8)raw_slide <= 8)
                goto active;
        clear_slide:
            (*slide_cell)[slide_offset] = 0;
            goto inactive;
        } else {
            raw_slide--;
            *slide = raw_slide;
            if ((s8)raw_slide < -8)
                goto clear_slide;
        }
    active:
        return 1;
    inactive:
        return 0;
    }
}
