typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

struct SampleWave {
    u8 phase;
    u8 amplitude;
    u8 frame_step;
    u8 sample_step;
    const u8 *amplitudes;
    const u8 *steps;
};

struct SampleBuffer {
    u16 base;
    u8 first_sample;
    u8 last_sample;
    struct SampleWave primary;
    struct SampleWave secondary;
};

typedef char SampleBufferStride[sizeof(struct SampleBuffer) == 28 ? 1 : -1];
extern s32 RetailCall_08007a4c(u32 index);

struct Halfword {
    volatile u8 low : 8;
    volatile u8 high : 8;
} __attribute__((packed));

static inline void WriteSample(u8 *destination, u32 low, u32 high)
{
    ((struct Halfword *)destination)->low = low;
    ((struct Halfword *)destination)->high = high;
}

#define SCALE_WAVE(sample, wave, phase, amplitude) { \
    sample = 0; \
    if ((wave).amplitudes == 0) { \
        gain = (amplitude); \
        if (gain != 0) \
            sample = (u16)((s16)RetailCall_08007a4c(phase) * gain >> 8); \
    } else if ((wave).amplitudes[index] != 0) { \
        sample = (u16)((s16)RetailCall_08007a4c(phase) * (wave).amplitudes[index] >> 8); \
    } \
}

void Buffer55_0000C804(struct SampleBuffer *buffer, u8 *destination, u8 stride)
{
    u8 gain;
    u32 has_secondary;
    u32 primary_amplitude, secondary_amplitude;
    u32 base;
    u8 primary_phase, secondary_phase;
    u8 index;

    secondary_phase = 0;
    secondary_amplitude = 0;
    base = buffer->base;
    has_secondary = buffer->secondary.amplitude != 0;
    buffer->primary.phase += buffer->primary.frame_step;
    primary_amplitude = buffer->primary.amplitude;
    primary_phase = buffer->primary.phase;
    if (has_secondary) {
        buffer->secondary.phase += buffer->secondary.frame_step;
        secondary_amplitude = buffer->secondary.amplitude;
        secondary_phase = buffer->secondary.phase;
    }
    for (index = 0; index < buffer->first_sample; index++) {
        WriteSample(destination, base & 0xff, base >> 8);
        primary_phase += buffer->primary.sample_step;
        secondary_phase += buffer->secondary.sample_step;
        destination += stride;
    }
    for (; index <= buffer->last_sample; index++) {
        u32 sample;
        s32 sum;
        u32 low, high;

        SCALE_WAVE(sample, buffer->primary, primary_phase, primary_amplitude);
        if (has_secondary) {
            u32 extra;
            s32 mixed;

            SCALE_WAVE(extra, buffer->secondary, secondary_phase, secondary_amplitude);
            mixed = (s16)sample + (s16)extra;
            sample = (u16)mixed;
        }
        sum = (s16)sample;
        sum += (s16)base;
        sample = (u16)sum;
        low = sample & 0xff;
        ((struct Halfword *)destination)->low = low;
        high = sample >> 8;
        ((struct Halfword *)destination)->high = high;
        primary_phase += buffer->primary.steps ? buffer->primary.steps[index] : buffer->primary.sample_step;
        if (has_secondary)
            secondary_phase += buffer->secondary.steps ? buffer->secondary.steps[index] : buffer->secondary.sample_step;
        destination += stride;
    }
    for (; index < 160; index++) {
        WriteSample(destination, base & 0xff, base >> 8);
        destination += stride;
    }
}
