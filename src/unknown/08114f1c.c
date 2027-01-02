/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08114F1C.c
 * Original SHA-256: 5816e97ed60bdae8b08a90dfd094f4d4438e2343e83889bf2a0a4224910819ff
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/control_flags.h"
// Complete target [0x08114F1C, 0x081151A0), 644 bytes, 278 instructions.

typedef struct {
    u8 key;
    u8 width;
    u16 x;
    u16 y;
    u16 unknown_06;
} WindowEntry;

typedef struct {
    u16 phase;
} Descriptor;

typedef struct {
    u16 delay;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
    u8 index;
    u8 unknown_0B;
    u8 unknown_0C[4];
    void *particle;
    void *child;
    void *window;
    void *effect;
    void *other;
} Payload;

extern const u8 data_083A38D8[], data_0894DC38[], data_088F46CC[], data_083A3978[];
extern const WindowEntry data_083A38F0[];
extern struct { u8 unknown_00[0xE2]; u16 color; } gPaletteBuffer;
extern void *func_080D6098(s16, s16, u16, u8, u16, void *, const void *, void *);
extern void *func_080D6134(void *);
extern void *func_080D3E9C(const void *, void *);
extern void *func_080D3F08(void *);
extern void func_080D3F84(void *, int, int);
extern void func_080D7220(const void *, int, int, int, int, int);
extern void *func_080DAB84(int, s16, s16, void *);
extern u32 GetFirstBlendTargetBit(int);
extern u32 GetBackgroundDisplayBit(int);
extern void func_080DABB4(void *);
extern void func_080DABC4(void *, s16, s16, s16, s16, int);
extern void func_080D9B98(void *);
extern void func_080DADFC(void *);
extern void *FadePaletteToBlack(int, int, int);
extern void *FreeFinishedPaletteEffect(void *);
extern void *func_080DFD8C(const void *, int, int, int, void *);
extern void *func_080D9B64(void *);

u32 func_08114F1C(void *task, Descriptor *descriptor, Payload *p)
{
    u8 i;

    switch (descriptor->phase) {
    case 0:
        p->delay = 10;
        break;
    case 1:
        break;
    case 0x100:
        if (--p->delay == 0) {
            p->particle = func_080D6098(0x78, 0x60, 0, 1, 1, p->unknown_0C,
                                        data_083A38D8, task);
            p->child = func_080D3E9C(data_0894DC38, task);
            func_080D3F84(p->child, 24, 255);
            func_080D7220(data_088F46CC, 1, 3, 0, 0, 0);
            p->window = func_080DAB84(0, 0, 0, task);
            gDisplayRegisters.winin_lo = 63;
            gDisplayRegisters.winout_lo = 63 & ~GetFirstBlendTargetBit(3);
            gDisplayRegisters.win0h_hi = 0;
            gDisplayRegisters.win0h_lo = 0;
            gDisplayRegisters.win0v_hi = 0;
            gDisplayRegisters.win0v_lo = 255;
            gDisplayRegisters.display |= 0x2000;
            p->other = func_080DFD8C(data_083A3978, 1, 4, 0, task);
            ++descriptor->phase;
        }
        break;
    case 0x101:
        for (i = 0; i < 13; i++)
            if (p->delay == data_083A38F0[i].key)
                break;
        p->delay++;
        if (i == 13)
            break;
        gPaletteBuffer.color = 0x7F18;
        p->effect = FadePaletteToBlack(0x71, 1, 5);
        p->x = data_083A38F0[p->index].x;
        p->y = data_083A38F0[p->index].y;
        p->width = data_083A38F0[p->index].width - 1;
        p->height = data_083A38F0[p->index].y;
        func_080DABB4(p->window);
        func_080DADFC(p->window);
        func_080DABC4(p->window, p->x, p->y, (u16)p->x + p->height, 0, 0);
        func_080DABC4(p->window, (u16)p->x + p->width, p->y,
                      p->height + ((u16)p->x + p->width), 0, 1);
        func_080D9B98(p->window);
        ++descriptor->phase;
        break;
    case 0x102:
        p->delay++;
        p->effect = FreeFinishedPaletteEffect(p->effect);
        if (p->effect)
            break;
        if (++p->index <= 12) {
            descriptor->phase = 0x101;
            break;
        }
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(3);
        gDisplayRegisters.display &= 0xDFFF;
        ++descriptor->phase;
        break;
    case 0x103:
        p->child = func_080D3F08(p->child);
        if (p->child)
            break;
        p->particle = func_080D6134(p->particle);
        if (p->particle)
            break;
        p->window = func_080D9B64(p->window);
        if (!p->window) {
            gDisplayRegisters.bldcnt_lo = 0;
            descriptor->phase = 2;
        }
        break;
    }
    return 0;
}
