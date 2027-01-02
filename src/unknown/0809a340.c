/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0809A340.c
 * Original SHA-256: b18fde82c58146351ed3ce7c81070400e616c30f025233371f6ad65f122f960d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    void *data;
    u8 unknown_04[0x1A];
    u8 value_1E;
    u8 unknown_1F[0x11];
    u32 flags_30;
    u16 value_34;
} ScriptObject;

extern u16 func_08022238(void *object, u8 *output);

/* 0x0809A340..0x0809A36C: 44 complete bytes.
 */
void func_0809A340(ScriptObject *object)
{
    u8 output;

    object->value_34 = func_08022238(object->data, &output);
    if (object->flags_30 & 0x20)
        object->value_34 = 0x2A;
    object->value_1E = output;
}
