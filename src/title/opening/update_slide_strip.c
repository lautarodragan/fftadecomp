/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08140EB8.c
 * Original SHA-256: fa6b3719acf5d1b4935d45122c0069efd6ea3272dcb7b79cb0155ddd5003ab72
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete target [0x08140EB8, 0x08141316): 1118 bytes, 438 reachable
 * instructions.  A five-phase screen step of the 08140638/08140BAC family.
 * Nothing in the ROM reaches it: no literal word holds its address (at any
 * alignment), and no Thumb or ARM branch targets it.  The task runner
 * RunSlides calls only the callbacks of the table that CreateSlides
 * installs (0x083A93A4, count 1), whose one entry is UpdateSlideLogo_Maybe; merged
 * 08140638 and 08140BAC are unreferenced in the same way.
 */

/* The ROM compares each incremented index unsigned (bhi/bls at 0x08140FBC,
 * 0x0814101E, 0x0814105A, 0x08141132, 0x081412B8) and runs every loop
 * counter against its bound unsigned (bls at 0x08141072, 0x0814115A,
 * 0x081411FE, 0x08141286): the bounds are sizeof-derived element counts. */
#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

typedef struct TransferRecord08140EB8 {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    const void *source;
    void *destination;
    u32 control;
    u8 unknown_10[8];
    struct TransferRecord08140EB8 *next;
} TransferRecord08140EB8;

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 unknown_0c;
    u8 unknown_0d;
    u8 *tiles;
    u16 *destination;
} Display08140EB8;

typedef struct {
    const u16 *map;
    s16 duration;
    u16 unknown_06;
} Frame08140EB8;

/* The stack fills the state out to 0x6BC bytes, the task data size in
 * src/08141318.c. */
typedef struct {
    u16 current;
    u16 depth;
    u16 stack[34];
} Phases08140EB8;

typedef struct {
    u16 tiles[0x258];
    u16 scanlines[161];
    TransferRecord08140EB8 transfers[4];
    void *effect;
    u8 buffer;
    u8 frame;
    u8 scanline_dma;
    u8 unknown_66b;
    u16 unknown_66c;
    s16 timer;
    u8 faded;
    u8 unknown_671[3];
    Phases08140EB8 phases;
} State08140EB8;

typedef void (*BufferCopier08140EB8)(void *destination, const void *source,
                                     u32 size);

extern const BufferCopier08140EB8 gCopyBytes[];
extern u16 gPaletteBuffer[];
extern Display08140EB8 gBackground0;
extern Display08140EB8 gBackground1;
extern const u16 data_08998B20[];
extern const u8 data_0898BA64[];
/* Three frames: the word after them, 0x083A93A4, is UpdateSlideLogo_Maybe's
 * address (a callback table). */
extern const Frame08140EB8 data_083A938C[3];

extern void InitializeStripDisplay(void);
extern void QueueDmaCopy16(TransferRecord08140EB8 *transfer, const void *source,
                          void *destination, u16 size);
extern void QueueDmaFill16(TransferRecord08140EB8 *transfer, u16 first,
                          void *destination, u16 size);
extern void QueueDmaCopyRows16(TransferRecord08140EB8 *transfer, const void *source,
                          void *destination, u16, u16, u16, u16);
extern void StartHBlankDma(u32 channel, const void *source, void *destination,
                          u32 control);
extern void StopHBlankDma(u32 channel);
extern void *FadePaletteToWhite(u16 first, u16 count, u16 duration);
extern u32 IsPaletteEffectFinished(void *effect);
extern void *FreeFinishedPaletteEffect(void *effect);

/* The text of push_phase in src/08140BAC.c (from src/080B5278.c). */
static inline void push_phase(Phases08140EB8 *phases)
{
    phases->stack[phases->depth++] = phases->current;
}

/* The text of pop_phase in src/08140BAC.c. */
static inline void pop_phase(Phases08140EB8 *phases)
{
    phases->current = phases->stack[--phases->depth];
}

u32 UpdateSlideStrip(State08140EB8 *state, u8 skip)
{
    if (skip && state->effect == 0 && state->phases.current != 0
        && !state->faded)
        state->effect = FadePaletteToWhite(0, 0x100, 0x20);
    if (state->effect != 0 && IsPaletteEffectFinished(state->effect) != 0) {
        FreeFinishedPaletteEffect(state->effect);
        state->effect = 0;
        state->faded = 1;
        if (state->scanline_dma) {
            StopHBlankDma(3);
            state->scanline_dma = 0;
        }
        state->phases.current = 4;
    }

    /* Each case declares its own counter: the ROM keeps the counters in
     * different registers (r1 at 0x08141060, r2 at 0x08141140 and
     * 0x081411D0, r3 at 0x0814126A). */
    switch (state->phases.current) {
    case 0: {
        s32 i;

        if (skip)
            return 0;
        InitializeStripDisplay();
        gCopyBytes[0](gPaletteBuffer, data_08998B20, 0xA0);
        /* A plain halfword store: ldr r2, =0xFFFF; adds r0, r2, #0;
         * strh r0, [r4] at 0x08140F8E-0x08140F92. */
        *gPaletteBuffer = 0xFFFF;
        QueueDmaCopy16(&state->transfers[state->buffer], data_0898BA64,
                      gBackground0.tiles, 0x4280);
        if (state->buffer + 1 < ARRAY_COUNT(state->transfers))
            state->buffer++;
        else
            state->buffer = 0;
        *gBackground0.vertical_offset = 0;
        *gBackground1.vertical_offset = 0;
        *gBackground0.horizontal_offset = 0;
        *gBackground1.horizontal_offset = 0;
        QueueDmaFill16(&state->transfers[state->buffer], 0,
                      gBackground0.destination, 0x400);
        if (state->buffer + 1 < ARRAY_COUNT(state->transfers))
            state->buffer++;
        else
            state->buffer = 0;
        QueueDmaFill16(&state->transfers[state->buffer], 0,
                      gBackground1.destination, 0x400);
        if (state->buffer + 1 < ARRAY_COUNT(state->transfers))
            state->buffer++;
        else
            state->buffer = 0;
        for (i = 0; i < ARRAY_COUNT(state->scanlines); i++)
            state->scanlines[i] = 0xA0;
        StartHBlankDma(3, state->scanlines, (void *)0x04000012, 0x20400001);
        state->scanline_dma = 1;
        state->phases.current = 1;
        break;
    }
    case 1: {
        s32 i;

        if (state->frame >= ARRAY_COUNT(data_083A938C)) {
            StopHBlankDma(3);
            state->scanline_dma = 0;
            if (state->effect == 0)
                state->effect = FadePaletteToWhite(0, 0x100, 0x20);
            state->phases.current = 4;
            break;
        }
        QueueDmaCopyRows16(&state->transfers[state->buffer],
                      data_083A938C[state->frame].map,
                      gBackground0.destination, 0x1E, 0x14, 0x3C, 0x40);
        if (state->buffer + 1 < ARRAY_COUNT(state->transfers))
            state->buffer++;
        else
            state->buffer = 0;
        state->unknown_66c = 0;
        for (i = 0; i < ARRAY_COUNT(state->scanlines); i++)
            state->scanlines[i] = 0xA0 - i;
        state->timer = 0;
        push_phase(&state->phases);
        state->phases.current = 3;
        push_phase(&state->phases);
        state->phases.current = 2;
        break;
    }
    case 2: {
        s32 i;
        s16 line;

        state->timer++;
        line = state->timer * 0xA0 / data_083A938C[state->frame].duration;
        for (i = 0; i < ARRAY_COUNT(state->scanlines); i++) {
            if (i < line)
                state->scanlines[i] = 0;
            else
                state->scanlines[i] = line - i;
        }
        if (state->timer >= data_083A938C[state->frame].duration)
            pop_phase(&state->phases);
        break;
    }
    case 3: {
        s32 i;
        u16 *tile;
        const u16 *source;

        if (state->frame + 1 >= ARRAY_COUNT(data_083A938C)) {
            state->frame++;
            pop_phase(&state->phases);
            break;
        }
        /* The ROM sets the destination (adds r2, r5, #0 at 0x08141260)
         * before it looks up the map, and steps it after the counter
         * (0x0814127E-0x08141282). */
        tile = state->tiles;
        source = data_083A938C[state->frame].map;
        for (i = 0; i < ARRAY_COUNT(state->tiles); i++, tile++, source++)
            if (*source)
                *tile = *source;
        QueueDmaCopyRows16(&state->transfers[state->buffer], state->tiles,
                      gBackground1.destination, 0x1E, 0x14, 0x3C, 0x40);
        if (state->buffer + 1 < ARRAY_COUNT(state->transfers))
            state->buffer++;
        else
            state->buffer = 0;
        state->frame++;
        pop_phase(&state->phases);
        break;
    }
    case 4:
        if (state->effect == 0)
            return 0;
        break;
    }
    return 1;
}
