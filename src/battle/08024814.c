/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08024814.c
 * Original SHA-256: 80a0c5e66e30751887a3c49bdc392ea3d53b14e9dd4e0581ed2dbb4aa34a68c0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* 0x08024814..0x0802485E: 74 bytes / 32 instructions. */
struct Object08024814 {
    u8 unknown_00[4];
    u8 state;
    u8 unknown_05[2];
    u8 counter;
};

struct Input08024814 {
    u8 unknown_00[0x14];
    u16 buttons;
};

extern struct Input08024814 g_state_0200F390;
extern void func_08025174(struct Object08024814 *object);
extern void func_08024AD8(struct Object08024814 *object);

void func_08024814(struct Object08024814 *object)
{
    if (object->state == 0)
        return;

    if (object->state == 3) {
        func_08025174(object);
    } else if (object->state != 4) {
        if (g_state_0200F390.buttons & 0xF0) {
            object->state = 1;
            func_08024AD8(object);
        }
    }

    if (object->counter > 40)
        object->counter = 0;
    else
        ++object->counter;
}
