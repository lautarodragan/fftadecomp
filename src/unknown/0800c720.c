/* Fill byte-paired samples from an eight-byte state, with a prefix and a tail. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct WaveFillState {
    u16 base;
    u8 prefix_count;
    u8 last_wave_index;
    u8 phase;
    u8 amplitude;
    u8 phase_advance;
    u8 phase_step;
};

extern s32 RetailCall_08007a4c(u32 index);

struct Halfword { volatile u8 low : 8; volatile u8 high : 8; } __attribute__((packed));

static inline void WriteSample(u8 *destination, u32 low, u32 high)
{
    ((struct Halfword *)destination)->low = low;
    ((struct Halfword *)destination)->high = high;
}

/* One wave sample around the base; the two bytes are stored separately. */
static inline void WriteWave(u8 *destination, u32 phase, u8 amplitude, s16 base)
{
    u32 sample = 0;
    s32 sum;
    u32 low, high;

    if (amplitude != 0)
        sample = (u16)((s16)RetailCall_08007a4c(phase) * amplitude >> 8);
    sum = (s16)sample + (s16)base;
    sample = (u16)sum;
    low = sample & 0xff;
    ((struct Halfword *)destination)->low = low;
    high = sample >> 8;
    ((struct Halfword *)destination)->high = high;
}

void Buffer55_0000C720(struct WaveFillState *state, volatile u8 *output, u32 stride_input)
{
    u8 *destination = (u8 *)output;
    u8 stride = stride_input;
    u32 base = state->base;
    u32 amplitude;
    u8 phase;
    u8 index;

    state->phase += state->phase_advance;
    amplitude = state->amplitude;
    phase = state->phase;
    for (index = 0; index < state->prefix_count; index++) {
        WriteSample(destination, base & 0xff, base >> 8);
        phase += state->phase_step;
        destination += stride;
    }
    for (; index <= state->last_wave_index; index++) {
        WriteWave(destination, phase, amplitude, base);
        phase += state->phase_step;
        destination += stride;
    }
    for (; index < 160; index++) {
        WriteSample(destination, base & 0xff, base >> 8);
        destination += stride;
    }
}
