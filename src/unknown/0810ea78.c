/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0810EA78.c
 * Original SHA-256: 2beefd3cf5ce8a9918dc92337d5b840904647163c23cd894caa52eda560cdc7e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
// 0x0810EA78: complete 396-byte function, including the literal pool.
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u16 phase;
    u16 unknown_02;
} Event;

typedef struct {
    u8 unknown_00[8];
    void *script;
    void *top;
    void *record_child;
} State;

extern const u8 data_083A2E00[];
extern const u8 data_088F46CC[];
extern const u8 data_0894DBA4[];
extern u16 gPaletteBuffer[];
extern u8 data_0600CC00[];
extern u8 data_06007000[];
extern u8 data_06007800[];
extern void GetCamera(s16 *first, s16 *second);
extern void GetMapBackgrounds(u8 *first, u8 *second);
extern u16 MoveCameraAtSpeed(s16 x, s16 y, u16 speed);
extern u8 IsCameraMoving(void);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern u32 GetBackgroundDisplayBit(u8);
extern void func_080DBED4(int, int, int, int);
extern void func_080D72C8(const void *, u8, u8, s16, s16, u16, u8);
extern void *func_080D3E9C(const void *, void *);
extern void *func_080D89D0(int, int, int, int, int, int, void *, void *, int, int, int, int, int, void *);
extern void *func_080D3F08(void *);
extern void *func_080D8AEC(void *);
extern void *func_080D3AF8(void);
extern void QueueDmaFill16(void *, int, void *, unsigned);

int func_0810EA78(void *owner, Event *event, State *s)
{
    s16 first;
    s16 second;
    u8 a, b;
    u8 busy;
    int y;

    switch (event->phase) {
    case 0:
    case 1:
        break;
    case 0x100:
        GetCamera(&first, &second);
        y = -0xC0;
        second = y;
        MoveCameraAtSpeed(first, y, 8);
        s->record_child = func_080DFD8C(data_083A2E00, 1, 4, 0, owner);
        event->phase++;
        break;
    case 0x101:
        busy = IsCameraMoving();
        if (busy == 0) {
            GetMapBackgrounds(&a, &b);
            gDisplayRegisters.display &= ~GetBackgroundDisplayBit(a);
            gDisplayRegisters.display &= ~GetBackgroundDisplayBit(b);
            func_080DBED4(0, 0, 0, 0);
            gPaletteBuffer[0x71] = 0x65C9;
            func_080D72C8(data_088F46CC, 1, 3, 0, 0, 0, 3);
            s->script = func_080D3E9C(data_0894DBA4, owner);
            s->top = func_080D89D0(0, 0, 0, 0, 0x260, 0x100, data_0600CC00, data_06007000, 0x3FF, 0, 0, 0x40, 0x40, owner);
            event->phase++;
        }
        break;
    case 0x102:
        if (!(s->script = func_080D3F08(s->script)) &&
            !(s->top = func_080D8AEC(s->top))) {
            QueueDmaFill16(func_080D3AF8(), 0x3FF, data_06007800, 0x400);
            event->phase++;
        }
        break;
    case 0x103:
        event->phase = 2;
        break;
    }
    return 0;
}
