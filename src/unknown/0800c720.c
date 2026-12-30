/* Fill byte-paired samples from an eight-byte state, with a prefix and tail.
 * Empty ASM operands constrain initialized C values at original lifetime phases;
 * they emit no instructions. In particular, r7 is never explicitly bound.
 */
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

void Buffer55_0000C720(struct WaveFillState *input_state, volatile u8 *input_destination,
    u32 input_stride)
{
    struct WaveFillState *state = input_state;
    volatile u8 *incoming_destination = input_destination;
    u32 incoming_stride = input_stride;
    volatile u8 *destination;
    u32 stride;
    u32 base;
    u32 amplitude;
    u8 phase;
    u8 index;
    u32 prefix_count;
    register u32 initial_wave_end asm("r1");

    /* Capture actual incoming arguments before preserving destination/stride. */
    destination = incoming_destination;
    stride = (u8)incoming_stride;
    base = state->base;
    {
        register u32 advance asm("r0") = state->phase_advance;
        u32 old_phase;
        old_phase = *(volatile u8 *)&state->phase;
        asm("" : "+r"(old_phase));
        *(volatile u8 *)&state->phase = advance + old_phase;
    }
    {
        register u32 loaded_amplitude asm("r2") = state->amplitude;
        asm("" : "+r"(loaded_amplitude));
        amplitude = loaded_amplitude;
    }
    /* The ordinary RAM byte is reloaded through the live context after its store. */
    phase = state->phase;
    index = 0;
    prefix_count = state->prefix_count;
    if (index < prefix_count) {
        u32 low_byte = 0xff;
        register u32 projected_base asm("r2") = base;
        register u32 high_byte asm("r12");
        u32 captured_count;
        u32 phase_step;
        low_byte &= projected_base;
        projected_base >>= 8;
        high_byte = projected_base;
        captured_count = prefix_count;
        /* Prefix count and step are snapshots even if destination aliases state. */
        phase_step = state->phase_step;
        do {
            (void)destination[0];
            destination[0] = low_byte;
            (void)destination[1];
            destination[1] = high_byte;
            phase = (u8)(phase + phase_step);
            destination += stride;
            ++index;
        } while (index < captured_count);
    }
    initial_wave_end = state->last_wave_index;
    asm("" : "+r"(initial_wave_end));
    if (index <= initial_wave_end) {
        u32 captured_amplitude = amplitude;
        u32 wave_amplitude;
        s32 signed_base;
        register u32 wave_base asm("r2");
        register s32 normalized_base asm("r0");
        wave_amplitude = captured_amplitude;
        wave_base = base;
        asm("" : "+r"(wave_base));
        normalized_base = (s16)wave_base;
        asm("" : "+r"(normalized_base));
        signed_base = normalized_base;
        do {
            register u32 adjustment asm("r2") = 0;
            s32 signed_adjustment;
            u32 shifted_value;
            register u32 low_byte asm("r2");
            if (wave_amplitude != 0) {
                s32 sample = (s16)RetailCall_08007a4c(phase);
                register u32 shifted_product asm("r0") =
                    (u32)(sample * (s32)wave_amplitude) << 8;
                adjustment = shifted_product >> 16;
            }
            signed_adjustment = (s16)adjustment;
            shifted_value = ((u32)signed_adjustment + (u32)signed_base) << 16;
            low_byte = shifted_value >> 16;
            low_byte &= 0xff;
            (void)destination[0];
            destination[0] = low_byte;
            shifted_value >>= 24;
            (void)destination[1];
            destination[1] = shifted_value;
            /* Middle step and bound are reloaded after the output writes. */
            phase = (u8)(phase + state->phase_step);
            destination += stride;
            ++index;
        } while (index <= state->last_wave_index);
    }
    if (index < 160) {
        u32 low_byte = 0xff;
        u32 high_byte = base;
        low_byte &= high_byte;
        high_byte >>= 8;
        do {
            (void)destination[0];
            destination[0] = low_byte;
            (void)destination[1];
            destination[1] = high_byte;
            destination += stride;
            ++index;
        } while (index < 160);
    }
}
