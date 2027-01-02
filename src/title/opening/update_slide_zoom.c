#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08140BAC.c; original SHA256 120d4c0fb168664d243221aa3d8bfe03284521b292c15d4fce4d52c53c2acd49; original notices retained; no additional license grant. Local adaptation: hex dump removed from a comment. */

/* Complete target [0x08140BAC, 0x08140EB8): 780 bytes, 323 instructions.
 */

typedef struct TransferRecord08140BAC {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    const void *source;
    void *destination;
    u32 control;
    u8 unknown_10[8];
    struct TransferRecord08140BAC *next;
} TransferRecord08140BAC;

typedef struct ExtendedRequestNode08140BAC {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    u32 first;
    u32 second;
    u32 control;
    u16 field_10;
    u16 field_12;
    u16 field_14;
    u8 unknown_16[2];
    struct ExtendedRequestNode08140BAC *next;
} ExtendedRequestNode08140BAC;

typedef struct {
    const u8 *image;
    s32 x;
    s32 y;
    s32 destination_x;
    s32 destination_y;
    s32 unknown_14;
    s32 lifetime;
    s32 speed;
    u16 scale;
    u16 frame;
} Particle08140BAC;

typedef struct {
    u16 current;
    u16 depth;
    u16 stack[34];
} Phases08140BAC;

typedef struct {
    TransferRecord08140BAC transfer;
    ExtendedRequestNode08140BAC request;
    TransferRecord08140BAC sprite_transfer;
    u8 tiles[0x258];
    Particle08140BAC particles[16];
    u8 stage;
    u8 unknown_4ed;
    s16 scale;
    s32 angle;
    s32 speed;
    s16 timer;
    s8 fade;
    u8 unknown_4fb;
    void *effect;
    Phases08140BAC phases;
} State08140BAC;

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 unknown_0c;
    u8 unknown_0d;
    u8 *tiles;
    u16 *destination;
} Display08140BAC;

typedef void (*BufferCopier08140BAC)(void *destination, const void *source,
                                     u32 size);
typedef void (*BufferFiller08140BAC)(void *destination, u32, u32);

extern const BufferCopier08140BAC gCopyBytes[];
extern const BufferFiller08140BAC gFillBytes[];
/* One palette buffer: the ROM loads 0x03003A60 (row 16) at 0x08140BE8 and
 * reaches 0x03003860 (row 0) by adding -0x200 at 0x08140BFA. */
extern u16 gPaletteBuffer[][16];
extern Display08140BAC gBackground2;
extern u8 data_06010000[];
extern const u16 data_08998C40[];
extern const u8 data_08993F64[];
extern const u16 data_0899F25C[];
extern const u16 data_08998BC0[];
extern const u8 data_08985080[];

extern void InitializeZoomDisplay(void);
extern void QueueDmaCopy16(TransferRecord08140BAC *transfer, const void *source,
                          void *destination, u16 size);
extern void QueueDmaCopyRows16(ExtendedRequestNode08140BAC *request,
                          const void *source, void *destination, u16, u16,
                          u16, u16);
/* The angle argument is narrowed to 16 bits at both calls (lsls #8; lsrs #16
 * at 0x08140C76 and 0x08140E06). */
extern void SetBackground2Matrix(s16 texture_x, s16 texture_y, s16 screen_x,
                          s16 screen_y, s16 scale_x, s16 scale_y, u16 angle);
extern void *FadePaletteToColors(u16 first, u16 count, u16 duration,
                           const u16 *colors);
extern void *FadePaletteToWhite(u16 first, u16 count, u16 duration);
extern u32 IsPaletteEffectFinished(void *effect);
extern void *FreeFinishedPaletteEffect(void *effect);
extern void StartZoomParticle(Particle08140BAC *particle, s16 x, s16 y);
extern void MoveZoomParticle(Particle08140BAC *particle);

/* The text of push_phase in src/080B5278.c.  The ROM repeats this block in
 * UpdateSlideLogo_Maybe (0x08140404) and UpdateSlideStrip (0x08141164). */
static inline void push_phase(Phases08140BAC *phases)
{
    phases->stack[phases->depth++] = phases->current;
}

/* Pops what push_phase pushed, the operation of pop_option in
 * src/080BD1EC.c.  The ROM repeats this block in UpdateSlideLogo_Maybe (0x08140482)
 * and UpdateSlideStrip (0x0814123A). */
static inline void pop_phase(Phases08140BAC *phases)
{
    phases->current = phases->stack[--phases->depth];
}

/* The ROM compares the counter with the count itself, cmp r2, #0x10; blt at
 * 0x08140D4E; a literal bound of 16 compiles to cmp #0xF; ble. */
static inline Particle08140BAC *find_free_particle(Particle08140BAC *particle,
                                                   s32 count)
{
    s32 i;

    for (i = 0; i < count; i++, particle++)
        if (particle->image == 0)
            return particle;
    return 0;
}

/* Called with a count of 1; the ROM keeps the loop: counter r4 = 0 at
 * 0x08140D2A, incremented at 0x08140D3A, cmp r4, #1; bge at 0x08140D3C (a
 * literal bound of 1 compiles to cmp #0; bgt) and the back branch bne at
 * 0x08140D56. */
static inline void spawn_particles(Particle08140BAC *particles, s32 count)
{
    Particle08140BAC *particle;
    s32 n;

    for (n = 0; n < count; n++) {
        particle = find_free_particle(particles, 16);
        if (particle == 0)
            break;
        StartZoomParticle(particle, 0x78, 0x50);
    }
}

u32 UpdateSlideZoom(State08140BAC *state, u8 skip)
{
    u32 i;
    const u16 *source;
    s32 n;
    Particle08140BAC *particle;

    switch (state->phases.current) {
    case 0:
        if (skip)
            return 0;
        InitializeZoomDisplay();
        gCopyBytes[0](gPaletteBuffer[16], data_08998C40, 0x20);
        gFillBytes[0](gPaletteBuffer[0], 0x80, 0xFF);
        QueueDmaCopy16(&state->transfer, data_08993F64, gBackground2.tiles,
                      0x8C0);
        source = data_0899F25C;
        for (i = 0; i < 0x258; i++, source++)
            state->tiles[i] = *source;
        QueueDmaCopyRows16(&state->request, state->tiles,
                      gBackground2.destination, 3, 0x10, 6, 0x20);
        state->angle = 0;
        state->speed = 0x500;
        SetBackground2Matrix(0x18, 0x40, 0x78, 0x50, 0x100, 0x100,
                      state->angle >> 8);
        state->effect = FadePaletteToColors(0, 0x40, 0x30, data_08998BC0);
        state->scale = 0x80;
        state->phases.current = 2;
        push_phase(&state->phases);
        state->phases.current = 1;
        break;
    case 1:
        QueueDmaCopy16(&state->sprite_transfer, data_08985080, data_06010000,
                      0x80);
        pop_phase(&state->phases);
        break;
    case 2:
        spawn_particles(state->particles, 1);
        if (state->effect != 0 && IsPaletteEffectFinished(state->effect) != 0) {
            FreeFinishedPaletteEffect(state->effect);
            state->effect = 0;
        }
        if (state->effect == 0) {
            switch (state->fade) {
            case 0:
                if (skip) {
                    state->timer = 0x20;
                    state->stage = 2;
                }
                if (state->timer < 0x20) {
                    state->timer++;
                } else if (state->stage > 1) {
                    state->effect = FadePaletteToWhite(0, 0x200, 0x30);
                    state->fade++;
                }
                break;
            case 1:
                return 0;
            }
        }
        SetBackground2Matrix(0x18, 0x40, 0x78, 0x50, state->scale, state->scale,
                      state->angle >> 8);
        state->scale++;
        state->angle += state->speed;
        if (state->angle < 0)
            state->angle += 0x100;
        if (state->angle > 0x10000) {
            state->angle -= 0x10000;
            state->stage++;
            if (state->stage > 1) {
                state->speed = 0;
                state->angle = 0;
            }
        }
        if (state->stage <= 1) {
            state->speed -= 5;
            if (state->speed < 0x100)
                state->speed = 0x100;
        }
        break;
    }

    particle = state->particles;
    for (n = 0; n < 16; n++, particle++)
        if (particle->image != 0)
            MoveZoomParticle(particle);
    return 1;
}
