#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08003660.c; SHA256 f1f3bd36d0e394e14a0d2faec02df820f61ab4c34b3ffa1f10e1df64bf6939cc; original notices retained. Local adaptation: hex dump removed from a comment. */

// Target 0x08003660..0x08003888, 552 bytes including literal pools.

typedef void (*SceneCallback)(u8 index, u8 *phase);

typedef struct SceneRecord {
    struct SceneRecord *previous;
    u16 scene;
} SceneRecord;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern BufferInitializer g_callbacks_0836D4B8[];
extern SceneCallback data_03000830[12];
extern SceneRecord *data_030034B8;
extern SceneRecord data_030034C0[2];
extern u8 data_030034D0;
extern u8 data_030034D1;
/* The scene request word.  The ROM re-reads it with no store or call
 * between: ldrh at 0x080037A6 after 0x0800379E, at 0x08003820 after
 * 0x080037E4 and at 0x0800382C after 0x08003820; a plain declaration
 * drops or merges all three.  The reviewed-ram entry for it in the kit's
 * volatile_objects.json holds this evidence (user ruling, 2026-11-26). */
extern volatile u16 data_030034D2;
extern u16 data_030034D4;
extern Table data_03000E10;

extern void func_08002800(u8, u8 *);
extern void func_08030200(u8, u8 *);
extern void func_08023F00(u8, u8 *);
extern void func_08070414(u8, u8 *);
extern void func_08070604(u8, u8 *);
extern void func_08135890(u8, u8 *);
extern void func_08138EFC(u8, u8 *);
extern void func_08139C70(u8, u8 *);
extern void func_0804C888(u8, u8 *);
extern void func_0813BF5C(u8, u8 *);
extern void func_08070C94(u8, u8 *);
extern void func_0813BCF0(u8, u8 *);
extern void func_08006AF8(Table *, u8, SceneCallback, u8);
extern void func_08006B8C(Table *, u8);
extern void func_08009964(void);
extern void func_08009990(void);

// The same text is the body of func_08003888 after its whole-array clear.
static inline void reset_scene_stack(void)
{
    u8 *count;
    SceneRecord **selected;

    count = &data_030034D0;
    selected = &data_030034B8;
    *count = 1;
    *selected = &data_030034C0[0];
    g_callbacks_0836D4B8[0](*selected, sizeof(**selected));
    (*selected)->scene = 11;
}

void func_08003660(u8 index, u8 *phase)
{
    SceneRecord *record;

    switch (*phase) {
    case 0:
        data_03000830[0] = func_08002800;
        data_03000830[1] = func_08030200;
        data_03000830[2] = func_08023F00;
        data_03000830[3] = func_08070414;
        data_03000830[4] = func_08070604;
        data_03000830[5] = func_08135890;
        data_03000830[6] = func_08138EFC;
        data_03000830[7] = func_08139C70;
        data_03000830[8] = func_0804C888;
        data_03000830[9] = func_0813BF5C;
        data_03000830[10] = func_08070C94;
        data_03000830[11] = func_0813BCF0;
        reset_scene_stack();
        data_030034D1 = 0;
        *phase = 1;
        break;
    case 1:
        if (data_030034B8->scene == 11)
            reset_scene_stack();
        data_030034D4 = data_030034B8->scene <= 11 ? data_030034B8->scene : 0;
        func_08006AF8(&data_03000E10, 1, data_03000830[data_030034D4],
                      data_030034D1);
        func_08009964();
        data_030034D2 = 0xFFFF;
        *phase = 2;
        break;
    case 2:
        if (data_030034D2 == 0xFFFF)
            break;
        if (data_030034D2 == 0xFFFE && data_030034B8->previous == 0) {
            data_030034D2 = 0xFFFF;
            break;
        }
        func_08006B8C(&data_03000E10, 1);
        func_08006B8C(&data_03000E10, 2);
        func_08009990();
        if (data_030034D2 == 0xFFFE) {
            record = data_030034B8;
            if (record->previous != 0) {
                data_030034D2 = record->scene;
                data_030034B8 = record->previous;
                data_030034D0--;
            } else {
                record->scene = 0;
            }
        } else if (data_030034D2 & 0x8000) {
            data_030034D2 &= 0x7FFF;
            data_030034B8->scene = data_030034D2;
        } else {
            record = data_030034B8;
            data_030034B8 = &data_030034C0[data_030034D0++];
            g_callbacks_0836D4B8[0](data_030034B8, sizeof(SceneRecord));
            data_030034B8->previous = record;
            data_030034B8->scene = data_030034D2;
        }
        *phase = 1;
        break;
    }
}
