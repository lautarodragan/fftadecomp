/* Complete [0x080A8498, 0x080A84E8): 80 bytes.  Not referenced by a call or
 * pointer in the ROM.  It runs func_080A12FC on a 384-byte local motion
 * workspace (the size func_080A0BB8 initializes) with range 1024 and both
 * mode flags clear, the same call shape func_080A39F8 uses. */
typedef signed char s8;
typedef unsigned int u32;

typedef struct {
    u32 words[96];
} MotionWorkspace080A8498;

extern u32 func_080A12FC(MotionWorkspace080A8498 *workspace, void *source,
                         void *target, int x, int y, int radius, int range,
                         void *context_output, void *value_output,
                         void *point, int mode_a, int mode_b);

u32 func_080A8498(void *source, void *target, s8 x, s8 y, s8 radius,
                  void *context_output, void *point, void *value_output)
{
    MotionWorkspace080A8498 workspace;

    return func_080A12FC(&workspace, source, target, x, y, radius, 1024,
                         context_output, value_output, point, 0, 0);
}
