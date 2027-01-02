/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080ED3B8.c
 * Original SHA-256: a16c35bd3575f116334fbd7f11657447a6ec94cd512db1921eead7554f1bfb9c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

// 0x080ED3B8 - 302 bytes: 142 instructions plus the literal pool.

typedef struct InterpolationState {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} InterpolationState;

typedef struct {
    u8 unknown_00[4];
    s16 base;
    s16 offsets[160];
    u8 phase_a;
    u8 phase_b;
    u16 phase_c;
    u8 unknown_14A[2];
    u16 *samples;
    u8 unknown_150[0x84];
    void *scanline_task;
} Wave080ED3B8;

extern s32 func_08007A4C(u8 angle);
extern u16 *func_080D996C(void *task);
extern void func_080E0608(InterpolationState *state, s16 start, s16 end, s16 duration);
extern void func_080E064C(InterpolationState *state);

void func_080ED3B8(Wave080ED3B8 *wave)
{
    InterpolationState interpolation;
    u16 *buffer;
    u8 phase_a;
    u8 phase_b;
    u8 angle;
    s16 start;
    s16 x;
    s16 sample;
    u16 i;

    buffer = func_080D996C(wave->scanline_task);
    phase_a = wave->phase_a;
    wave->phase_a = phase_a + 4;
    phase_b = wave->phase_b;
    wave->phase_b = phase_b + 2;
    angle = wave->phase_c >> 8;
    wave->phase_c += 0x180;
    start = ((s16)func_08007A4C(angle) >> 3) + ((s16)func_08007A4C(angle) >> 4);
    func_080E0608(&interpolation, start, 0, 160);

    for (i = 0; i < 160; i++) {
        x = (s16)func_08007A4C(phase_a) >> ((i >> 6) + 5);
        phase_a += (i >> 3) + 0x4D;
        sample = (s16)func_08007A4C(phase_b) >> 5;
        phase_b += (i >> 4) + 1;
        sample += interpolation.current;
        func_080E064C(&interpolation);
        x += sample;
        if (wave->offsets[i] > 0) {
            if (i & 1)
                x -= wave->offsets[i];
            else
                x += wave->offsets[i];
        }
        buffer[i] = x + wave->base;
        wave->samples[i] = sample;
    }
}
