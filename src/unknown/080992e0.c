#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080992E0.c; SHA256 e2c9090ef9d99ae451355d20895a5f3b090a2b0a52a809bf039048ef594cdedc; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete target [0x080992E0, 0x080993F4): 276 bytes, 127 instructions.
 */

typedef struct {
    u8 unknown_00[4];
    u8 active;
    u8 unknown_05[0x23];
    u16 flags;
    u8 unknown_2A[0xCE];
    u8 facing;
    u8 unknown_F9[0x0F];
} SceneRecord;

typedef struct {
    u8 unknown_00[0x80];
    SceneRecord first[24];
    u8 unknown_1940[0x1684];
    SceneRecord second[12];
} SceneState;

extern u8 func_080C84C0(const void *object);
extern void *func_08092440(void *context, SceneRecord *record);

/* The body both loops run on a record. The ROM holds two expansions of it
 * (0x08099302 and 0x08099374) and no out-of-line copy. */
static inline void show_record(void *context, SceneRecord *record)
{
    if (record->active == 0)
        return;
    if (!(record->flags & 1))
        return;
    if (record->flags & 0x20)
        return;
    if (record->flags & 0x100)
        return;
    if (func_080C84C0(record) && (record->facing == 1 || record->facing == 2))
        record->facing = 0;
    func_08092440(context, record);
}

void func_080992E0(void *context, SceneState *scene)
{
    s32 i;

    for (i = 0; i < 24; i++)
        show_record(context, &scene->first[i]);
    for (i = 0; i < 12; i++)
        show_record(context, &scene->second[i]);
}
