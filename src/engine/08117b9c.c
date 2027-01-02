#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08117B9C.c; SHA256 59743526a495219494977808556c5fdb1a5a0d5b3accccad61cf5f5fdeaa3c44; original notices retained. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

/* Target: complete [0x08117B9C, 0x0811802C), 1168 bytes, including the
 * literal pools.
 */

typedef struct {
    u16 phase;
} Descriptor08117B9C;

/* One 16-byte row of data_083A5E6C per piece.  scale_x and scale_y select a
 * row of data_083A569C: 0 is unscaled, 6 is mirrored, and 3-5 and 9 up are
 * the same as 0-2 and 6 up with the second set of frames. */
typedef struct {
    u8 frame;
    u8 scale_x;
    u8 scale_y;
    u8 rotation;
    s8 unknown_04;
    u8 unknown_05;
    s16 x;
    s16 y;
    u8 unknown_0A[2];
    const u8 *offsets;
} Piece08117B9C;

typedef struct {
    u16 timer;
    u8 scaled[24];
    u8 scale_x[24];
    u8 scale_y[24];
    s16 x[24];
    s16 y[24];
    u8 unknown_AA[2];
    void *objects[24];
    const u8 *offsets[24];
    void *timeline;
    void *overlay;
} Payload08117B9C;

extern const s16 *const data_083A569C[];
extern const Piece08117B9C data_083A5E6C[];
extern const u8 data_085071F0[];
extern const u8 data_088F46CC[];
extern const u8 data_0894C2F0[];
extern const u8 data_0894DCF8[];
extern const u8 data_0894DD0C[];

extern void func_080D7220(const void *, u8, u8, s16, s16, u16);
extern void *func_080D3E9C(const void *, void *);
extern void *func_080D4704(const void *, void *);
extern void *func_080D3F08(void *);
extern void *func_080D4774(void *);
extern void *func_080D5CC0(const void *, u16, s16, s16, u16, u8, u8, u32);
extern void SetSpriteObjectMode(void *object, u8 value);
extern void SetSpriteAffine(void *object, u8 value);
extern void SetSpriteDoubleSize(void *object, u8 value);
extern void SetSpriteFlipX(void *object, u8 value);
extern void SetSpriteFlipY(void *object, u8 value);
extern void SetSpriteScale(void *object, s16 scale_x, s16 scale_y, u16 angle);
extern u32 GetFirstBlendTargetBit(u8);
extern u32 GetBackgroundDisplayBit(u8);
extern void func_080107D4(void *, s16, s16, s16);
extern void func_080D5F74(void **, u16);

u32 func_08117B9C(void *task, Descriptor08117B9C *descriptor,
                  Payload08117B9C *payload)
{
    switch (descriptor->phase) {
    case 0:
        func_080D7220(data_088F46CC, 0, 2, 0, 0, 0);
        payload->timeline = func_080D3E9C(data_0894DCF8, task);
        payload->overlay = func_080D4704(data_0894C2F0, task);
        payload->timer = 11;
        break;
    case 1:
        break;
    case 0x100: {
        u8 i;

        if (--payload->timer != 0)
            break;
        for (i = 0; i < 24; i++) {
            u8 alternate = 0;
            u8 frame = data_083A5E6C[i].frame;
            s16 x = data_083A5E6C[i].x;
            s16 y = data_083A5E6C[i].y;
            u8 scale_x = data_083A5E6C[i].scale_x;
            u8 scale_y = data_083A5E6C[i].scale_y;

            if ((scale_x >= 3 && scale_x <= 5) || scale_x > 8) {
                scale_x -= 3;
                alternate = 1;
            }
            if ((scale_y >= 3 && scale_y <= 5) || scale_y > 8) {
                scale_y -= 3;
                alternate = 1;
            }
            if (alternate)
                frame += 4;
            payload->x[i] = x + 120;
            payload->y[i] = y + 80;
            payload->offsets[i] = data_083A5E6C[i].offsets;
            payload->objects[i] = func_080D5CC0(data_085071F0, frame,
                                                x + 120, y + 80,
                                                0x2CF, 6, 0, 0);
            SetSpriteObjectMode(payload->objects[i], 2);
            if ((scale_x != 0 && scale_x != 6) ||
                (scale_y != 0 && scale_y != 6) ||
                data_083A5E6C[i].rotation != 0 ||
                data_083A5E6C[i].unknown_04 != 0) {
                SetSpriteAffine(payload->objects[i], 1);
                payload->scaled[i] = 1;
                if (data_083A5E6C[i].frame == 2 || data_083A5E6C[i].frame == 6)
                    SetSpriteDoubleSize(payload->objects[i], 1);
            } else {
                if (scale_x == 6)
                    SetSpriteFlipX(payload->objects[i], 1);
                if (scale_y == 6)
                    SetSpriteFlipY(payload->objects[i], 1);
            }
            payload->scale_x[i] = scale_x;
            payload->scale_y[i] = scale_y;
            if (payload->scaled[i]) {
                s16 sx, sy;
                u16 angle;

                sx = 0x100;
                if (data_083A569C[scale_x] != 0)
                    sx = *data_083A569C[scale_x];
                else if (scale_x > 5)
                    sx = -0x100;
                sy = 0x100;
                if (data_083A569C[scale_y] != 0)
                    sy = *data_083A569C[scale_y];
                else if (scale_y > 5)
                    sy = -0x100;
                angle = 0;
                if (data_083A5E6C[i].rotation == 1)
                    angle = 0xC000;
                else if (data_083A5E6C[i].rotation == 2)
                    angle = 0x4000;
                else if (data_083A5E6C[i].rotation == 3)
                    angle = 0x8000;
                SetSpriteScale(payload->objects[i], sx, sy, angle);
            }
        }
        func_080D7220(data_088F46CC, 1, 3, 0, 0, 0);
        gDisplayRegisters.winout_lo = 0x3F & ~GetFirstBlendTargetBit(2);
        gDisplayRegisters.winout_hi = 0x3F & ~GetFirstBlendTargetBit(3);
        gDisplayRegisters.display |= 0x8000;
        payload->timer = 10;
        descriptor->phase++;
        break;
    }
    case 0x101:
        if (--payload->timer == 0)
            descriptor->phase++;
        break;
    case 0x102: {
        u8 j;

        /* BUG: the timer is stepped before it indexes the curves (adds at
         * 0x08117E9E; lookups at 0x08117EE6, 0x08117F2E and 0x08117F4E), and
         * the phase ends only once it is over 0x95 (cmp at 0x08117F72).
         * Every curve has 150 entries (the thirteen byte curves at
         * 0x083A56CC-0x083A5E6A, the four scale curves at
         * 0x083A51EC-0x083A569C), and entry 0 is the state phase 0x100 set
         * up.  So passes 1 to 149 read entries 1 to 149, and the 150th
         * pass, the one that removes the pieces (0x08117F7A), reads entry
         * 150, one past the end of every curve: the next curve's first
         * entry or the pad at 0x083A5E6A.  Nothing it reads is drawn: the
         * pieces go in the same call.  The same code is in func_08116514.
         * docs/bugs/08117B9C/ has the case. */
        payload->timer++;
#ifdef BUGFIX
        if (payload->timer > 0x95)
            goto finish;
#endif
        for (j = 0; j < 24; j++) {
            func_080107D4(payload->objects[j], payload->x[j],
                          payload->y[j] + payload->offsets[j][payload->timer],
                          0);
            if (payload->scaled[j]) {
                s16 sx, sy, angle;

                GetSpriteScale(payload->objects[j], &sx, &sy, &angle);
                if (data_083A569C[payload->scale_x[j]] != 0)
                    sx = data_083A569C[payload->scale_x[j]][payload->timer];
                if (data_083A569C[payload->scale_y[j]] != 0)
                    sy = data_083A569C[payload->scale_y[j]][payload->timer];
                SetSpriteScale(payload->objects[j], sx, sy, angle);
            }
        }
#ifdef BUGFIX
    finish:
#endif
        if (payload->timer > 0x95) {
            func_080D5F74(payload->objects, 24);
            gDisplayRegisters.display &= 0x7FFF;
            gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
            descriptor->phase++;
        }
        break;
    }
    case 0x103:
        payload->timeline = func_080D3F08(payload->timeline);
        if (payload->timeline != 0)
            break;
        payload->overlay = func_080D4774(payload->overlay);
        if (payload->overlay != 0)
            break;
        payload->timeline = func_080D3E9C(data_0894DD0C, task);
        descriptor->phase++;
        break;
    case 0x104:
        payload->timeline = func_080D3F08(payload->timeline);
        if (payload->timeline != 0)
            break;
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(3);
        gDisplayRegisters.bldcnt_lo = 0;
        descriptor->phase = 2;
        break;
    }
    return 0;
}
