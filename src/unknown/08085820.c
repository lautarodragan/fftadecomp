
#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;
struct JobRow { u8 enabled; u8 unknown_01[4]; u8 style; u8 unknown_06[22]; };
struct JobMenu {
    u8 unknown_0000[0x1270];
    s32 count;
    u8 unknown_1274;
    u8 cursor;
    s8 slide;
    u8 unknown_1277[13];
    struct JobRow rows[12];
    u8 unknown_13d4[16];
    struct { s32 x, y; } path[32];
};
extern struct JobMenu *JobMenuOwner;
extern void *JobMenuResources[];
extern const u8 JobRowFrames[];
extern const u8 JobRowGraphics[];
extern void PrepareJobRow(void *, u16);
extern void SortJobRowKeys(u16 *, s32, s32);
extern void ConfigureJobRow(void *, u16, u32, u8, u8, u32, u32,
                            const u8 *, const u8 *, u16, s8);

u32 UpdateJobRowsAndSlide(void) __asm__("CoreScene34_00085820");
u32 UpdateJobRowsAndSlide(void)
{
    u16 keys[12];
    s32 index, draw;
    struct JobMenu *menu;
    s32 y;

    for (index = 0; index < JobMenuOwner->count; index++)
        PrepareJobRow(JobMenuResources[1], index);
    for (index = 0; index < JobMenuOwner->count; index++) {
        s32 ordinal, count, phase;

        menu = JobMenuOwner;
        ordinal = index + menu->cursor;
        count = menu->count;
        phase = ordinal % count;
        if (phase != 0 || menu->slide >= 0) {
            phase *= 8;
            phase += menu->slide;
        } else {
            s32 last = (count - 1) * 8;

            phase = menu->slide + last;
            phase += 7;
        }

        y = menu->path[phase].y;
        y ^= 255;
        keys[index] = (y << 8) | index;
    }
    SortJobRowKeys(keys, 0, JobMenuOwner->count - 1);
    for (draw = 0; draw < JobMenuOwner->count; draw++) {
        s32 selected = (u8)keys[draw];
        s32 count;
        s32 mirror;
        s32 phase;
        s32 x;

        menu = JobMenuOwner;
        count = menu->count;
        mirror = (count - selected) % count;
        phase = (selected + menu->cursor) % count;
        if (phase != 0 || menu->slide >= 0) {
            phase *= 8;
            phase += menu->slide;
        } else {
            s32 last = (count - 1) * 8;

            phase = menu->slide + last;
            phase += 7;
        }

        x = menu->path[phase].x;
        y = menu->path[phase].y;
        if (y > 0 && y <= 191 && x > -16 && x <= 219) {
            u32 tile;
            u32 style;

            if (selected <= 7)
                tile = selected * 20 + 128;
            else
                tile = (selected - 8) * 20 + 664;
            style = JobMenuOwner->rows[selected].style;
            if (!JobMenuOwner->rows[mirror].enabled)
                style += 3;
            ConfigureJobRow(JobMenuResources[1], draw, 0, x, y, 0, 1, JobRowFrames, JobRowGraphics, tile, style);
        }
    }
    if (JobMenuOwner->slide != 0) {
        if (JobMenuOwner->slide > 0) {
            if (++JobMenuOwner->slide > 8) {
                JobMenuOwner->slide = 0;
                return 0;
            }
        } else {
            if (--JobMenuOwner->slide < -8) {
                JobMenuOwner->slide = 0;
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
