/* Scale the two original RGB555 palette banks during the retained transition.
 * The curve has 22 active bytes and 24 bytes of target ABI storage; the runtime
 * palette pointer is asserted at +92.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
struct TransitionState {
    u16 first, second, target_first, target_second;
    u16 step_first, step_second;
    s16 delta_first, delta_second, error, half_second, remaining;
};
struct PaletteRuntime {
    u8 unknown_00[13];
    u8 mode_counter;
    u8 unknown_0e[54];
    struct TransitionState curve;
    const u16 *palette;
};
typedef char PalettePointerAt92[((u32)&((struct PaletteRuntime *)0)->palette) == 92 ? 1 : -1];
typedef void (*PaletteCallback)(u16 *, u32);
extern void RetailCall_080076f4(struct TransitionState *);
extern u32 RetailCall_08007894(const struct TransitionState *);
extern s32 RetailCall_08007a60(u32);
extern void RetailCall_0801db3c(void);
extern void RetailCall_0801db78(void);
extern void RetailCall_08022e58(void);

extern struct TransitionState data_0200F3D4;
extern struct PaletteRuntime g_state_0200F390;
extern const PaletteCallback g_callbacks_0836D4B8[];
extern u16 data_03003860[];

/* Halfword-sized, so that a loaded color is not already a zero-extended word. */
struct HalfColor { u16 value; } __attribute__((packed, aligned(2)));

/* An RGB555 color with each component scaled by scale / 32. */
#define SCALE_COMPONENT(shift, scale) \
    ((((color.value >> (shift)) & 31) * (scale) >> 5) << (shift))
#define SCALED_COLOR(scale) \
    (SCALE_COMPONENT(0, scale) | SCALE_COMPONENT(5, scale) | SCALE_COMPONENT(10, scale))

static inline u16 *OffsetColors(u16 *colors, u32 bytes)
{
    return (u16 *)((u32)colors + bytes);
}

u32 CoreGlobal36_00022F00(u8 mode)
{
    struct TransitionState *curve = &data_0200F3D4;
    const u16 *first;
    const u16 *second;
    u16 *first_output;
    u16 *second_output;
    u16 distance;
    s32 remaining;
    struct HalfColor color;

    switch (mode) {
    case 15: {
        struct PaletteRuntime *owner = (struct PaletteRuntime *)((u8 *)curve - 68);

        if (--owner->mode_counter == 255)
            RetailCall_0801db3c();
        if (RetailCall_08007894(curve) != 0) {
            RetailCall_08022e58();
            return 1;
        }
        break;
    }
    case 16: {
        struct PaletteRuntime *owner = (struct PaletteRuntime *)((u8 *)curve - 68);

        if (--owner->mode_counter == 255)
            RetailCall_0801db78();
        if (RetailCall_08007894(curve) != 0) {
            g_callbacks_0836D4B8[0](data_03003860, 1024);
            return 1;
        }
        break;
    }
    }
    RetailCall_080076f4(curve);
    first = g_state_0200F390.palette;
    second = first + 256;
    first_output = data_03003860;
    second_output = OffsetColors(first_output, 512);
    distance = 32 - ((s16)RetailCall_08007a60((u8)(64 / (s16)curve->target_second * (s16)curve->first)) >> 3);
    for (remaining = 255; remaining >= 0; --remaining, ++first, ++second) {
        color = *(const struct HalfColor *)first;
        *first_output++ = SCALED_COLOR(32 - distance);
        color = *(const struct HalfColor *)second;
        *second_output++ = SCALED_COLOR(32 - distance);
    }
    return 0;
}
