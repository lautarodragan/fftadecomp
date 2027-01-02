/* Target 0x080DC34C..0x080DC414, 200 bytes including the literal at 0x080DC410.
 */
#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080DC34C.c; SHA256 780c2ec88a2c2674e96e18f8cfed3a6cab4c1be78e490917ec09d41570d06d06; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

struct ValueOwner;

extern u16 data_03003A60[][16];

extern void *func_080DD350(void *object);
extern u32 func_08099C04(const struct ValueOwner *owner, u8 *first, u8 *second);
extern u16 func_08099BF4(void *object);
extern u8 func_08099C10(const void *object);
extern void func_0814186C(const void *source, void *destination, u32 control);
extern u32 CreateAnimatedSprite(u32, u32, u16, u8, s16, s16, s16, s16, s16, u16);
extern void SetSpriteFlipX(void *object, u8 value);
extern void SetSpriteFlipY(void *object, u8 value);

/* An inlined copy of func_080DBD30 (src/080DBD30.c). */
static inline u32 inlined_080DBD30(void *object, u8 *first, u8 *second)
{
    return func_08099C04(func_080DD350(object), first, second);
}

/* An inlined copy of func_080DBD48 (src/080DBD48.c). */
static inline u16 inlined_080DBD48(void *object)
{
    return func_08099BF4(func_080DD350(object));
}

void *func_080DC34C(void *source, u8 layer, s16 x, s16 y, s16 z, u8 palette)
{
    u8 first;
    u8 second;
    u32 resource;
    u16 frame;
    u8 current;
    void *object;

    resource = inlined_080DBD30(source, &first, &second);
    frame = inlined_080DBD48(source);
    current = func_08099C10(source);
    if (palette != 0xFF) {
        func_0814186C(data_03003A60[current], data_03003A60[palette], 16);
        current = palette;
    }
    object = (void *)CreateAnimatedSprite(resource, 0, 0, layer, x, y, z, (s16)frame,
                                   current, 6);
    SetSpriteFlipX(object, first);
    SetSpriteFlipY(object, second);
    return object;
}
