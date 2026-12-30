typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

extern s32 DivideDisplayOffset(s32, s32);

extern volatile u16 DisplayShadowHalfwords[] __asm__("g_control_flags_03000940");

#define DISPLAY_SHADOW DisplayShadowHalfwords

/* The old shadow halfwords are observed independently before their writes. */
#define WRITE_OFFSETS(first, second)                                   \
    do {                                                                \
        volatile u16 *shadow = DISPLAY_SHADOW;                          \
        (void)shadow[first];                                            \
        shadow[first] = (u16)firstResult;                               \
        (void)shadow[second];                                           \
        shadow[second] = (u16)secondResult;                             \
    } while (0)

u32 InterpolateDisplayOffsetPair(u32 rawMode, u32 rawDuration, u32 rawElapsed,
                                 u32 rawStartA, u32 rawStartB,
                                 u32 rawEndA, u32 rawEndB)
    __asm__("CoreRegistered40_0013DD58");
u32 InterpolateDisplayOffsetPair(u32 rawMode, u32 rawDuration, u32 rawElapsed,
                                 u32 rawStartA, u32 rawStartB,
                                 u32 rawEndA, u32 rawEndB)
{
    u32 mode = (u8)rawMode;
    register u32 duration __asm__("r8") = (u16)rawDuration;
    u32 elapsed = (u16)rawElapsed;
    u32 startA = (u16)rawStartA;
    u32 startB = (u16)rawStartB;
    u32 endA = (u16)rawEndA;
    u32 endB = (u16)rawEndB;
    s32 start, finish;
    u32 firstResult;
    register u32 secondResult __asm__("r4");

    if (duration <= elapsed)
        return 0;

    start = (s16)startA;
    finish = (s16)endA;
    if (elapsed < duration)
        finish = (s32)((u32)start +
                       (u32)DivideDisplayOffset((s32)((u32)(finish - start) * elapsed),
                                                (s32)duration));
    {
        u32 shiftedA;
        shiftedA = (u32)finish << 16;
        firstResult = shiftedA >> 16;
    }

    start = (s16)startB;
    finish = (s16)endB;
    if (elapsed < duration)
        finish = (s32)((u32)start +
                       (u32)DivideDisplayOffset((s32)((u32)(finish - start) * elapsed),
                                                (s32)duration));
    {
        register u32 shiftedB __asm__("r0");
        shiftedB = (u32)finish << 16;
        secondResult = shiftedB >> 16;
    }

    switch ((s32)mode) {
    case 0:
        WRITE_OFFSETS(5, 6);
        break;
    case 1:
        WRITE_OFFSETS(7, 8);
        break;
    case 2:
        WRITE_OFFSETS(9, 10);
        break;
    case 3:
        WRITE_OFFSETS(11, 12);
        break;
    }
    return 1;
}
