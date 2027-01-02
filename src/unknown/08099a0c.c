#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08099A0C.c; SHA256 5c230e6f7cd9ebf7db42ba6af44a9e1a481a278e45bd7905ad8031c682c3cb4f; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x08099A0C, 0x08099A46): 58 bytes, 28 instructions.
 */
typedef struct {
    u8 unknown_00[0x5C];
    s16 counter;
    u8 unknown_5E[0x22];
    void *owner;
} SceneObject;

s32 func_0809E830(void *context, SceneObject *entry, u16 steps);

s32 func_08099A0C(SceneObject *object, SceneObject *other)
{
    s32 result;

    if (other == object) {
        other->counter = 0;
        return 1;
    }
    result = func_0809E830(object->owner, object, 0);
    object->counter = result;
    if (other != 0 && result == 0)
        return 0;
    return 1;
}
