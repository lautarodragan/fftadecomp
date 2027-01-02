#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080E5978.c; SHA256 05a0e93a3531df311fc883d022a17ef14b632af9638b5ab761768539920dc284; original notices retained. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"
#include "abi/upstream/shubshub/headers-abf21d825bd8/effect_task.h"

// Complete [0x080E5978, 0x080E5F50), 1496 bytes.

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *object;
    u8 unknown_08[12];
    s16 unknown_14;
    u16 mode;
} Descriptor080E5978;

typedef struct {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} InterpolationState;

typedef struct {
    s16 x;
    s16 y;
    u8 countdown;
    u8 variant;
    u8 mode;
    u8 unknown_07;
    InterpolationState motion[4];
    void *coordinate_result;
    void *children[3];
    void *children_task;
    void *second_children[1];
    void *second_task;
    void *third_children[1];
    void *third_task;
    void *resource_task;
    void *first_task;
    void *second_resource_task;
    void *effect_task;
    void *initial_task;
    void *actor;
    void *record_task;
} Payload080E5978;

typedef struct {
    u8 unknown_00[20];
} EffectRecord080E5978;

extern const u8 data_083970F0[];
extern const u8 data_08397150[];
extern const u8 data_08397198[];
extern const u8 data_083971B0[];
extern const s16 data_083971C8[];
extern const EffectRecord080E5978 data_083971F0[];
extern const u8 data_08397218[];
extern const u8 data_08397230[];
extern const u8 data_088F54E0[];
extern const u8 data_088F5514[];
extern const u8 data_0894D8A8[];
extern const u8 data_08949808[];
extern const u8 data_08949820[];
extern const u8 data_08949F18[];
extern u16 data_03003920[];

extern void *func_080E03F8(void *, const void *, u8, u8, u32, void *);
extern void func_080D38B4(void);
extern void *func_080E05DC(void *);
extern u8 func_080D8858(void *, u16);
extern void *func_080DD4A4(void *, u8);
extern void *func_080DD748(void *, s16 *, s16 *, s16 *);
extern void CpuSet(const void *source, void *destination, u32 control);
extern void *func_080D6098(s16, s16, u16, u8, u16, void *, const void *, void *);
extern void *func_080D3E9C(const void *, void *);
extern void SetDisplayMode(u8);
extern u8 func_080DD580(void *);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void func_080D73AC(const void *, u8, u8, s16, s16, u8);
extern void func_080D6E30(const void *, u8, s16, s16, s16, s16, u16);
extern void *func_080D4704(const void *, void *);
extern void *func_080D4774(void *);
extern u32 GetBackgroundDisplayBit(u8);
extern void func_080D7220(const void *, u8, u8, s16, s16, u16);
extern void func_080E0608(InterpolationState *, s16, s16, s16);
extern void func_080E064C(InterpolationState *);
extern u8 func_080E0690(InterpolationState *);
extern void func_080107D4(void *, s16, s16, s16);
extern void func_080D7468(const void *, u8, s16, s16);
extern void func_080D620C(void *, s16);
extern void *func_080D6134(void *);
extern void *func_080D3F08(void *);
extern void *func_080DBA5C(void *);

u32 func_080E5978(void *task, Descriptor080E5978 *descriptor,
                  Payload080E5978 *payload)
{
    switch (descriptor->phase) {
    case 0: {
        u8 animation;

        payload->variant = 0;
        if (descriptor->unknown_14 != 14)
            payload->variant = 1;
        payload->mode = descriptor->mode;
        payload->actor = descriptor->object;
        animation = 8;
        if (payload->mode != 0)
            animation = 0;
        payload->initial_task = func_080E03F8(payload->actor, data_083970F0,
                                              animation, 1, 0, task);
        break;
    }
    case 1:
        func_080D38B4();
        break;
    case 0x100: {
        void *object;
        u8 count;

        payload->initial_task = func_080E05DC(payload->initial_task);
        if (payload->initial_task != 0)
            break;
        if (func_080D8858(payload->actor, 0) == 0) {
            descriptor->phase = 2;
            break;
        }
        object = func_080DD4A4(payload->actor, 0);
        payload->coordinate_result = func_080DD748(object, &payload->x,
                                                   &payload->y, 0);
        {
            u16 fill;
            u16 *fill_source;

            /* CpuFill16(0x7FFF, data_03003920, 0x20): the SDK's vu16
             * temporary, spelled through a pointer as src/0811F95C.c does
             * until fftadecomp-kit#164.  The ROM loads 0x7FFF into r2 and
             * copies it to r0 before the store (0x080E5A6E-0x080E5A72),
             * then forms the source address again for the call
             * (0x080E5A78). */
            fill_source = &fill;
            *fill_source = 0x7FFF;
            CpuSet(fill_source, data_03003920, 0x01000010);
        }
        payload->children_task = func_080D6098(payload->x, payload->y, 0, 0,
                                               3, payload->children,
                                               data_08397150, task);
        payload->resource_task = func_080D3E9C(data_0894D8A8, task);
        payload->countdown = 8;
        SetDisplayMode(1);
        count = 3;
        if (!func_080DD580(object))
            count = 2;
        payload->record_task = func_080DFD8C(
            payload->variant == 0 ? data_08397218 : data_08397230, count, 4, 0,
            task);
        descriptor->phase++;
        break;
    }
    case 0x101:
        payload->countdown--;
        if (payload->countdown != 0)
            break;
        func_080D73AC(data_088F5514, 0, 2, payload->x, payload->y, 0);
        func_080D6E30(data_088F5514, 2, payload->x, payload->y,
                      data_083971C8[payload->countdown],
                      data_083971C8[payload->countdown], 0);
        payload->first_task = func_080D4704(data_08949820, task);
        descriptor->phase++;
        break;
    case 0x102:
        payload->countdown++;
        if (payload->countdown < 20)
            func_080D6E30(data_088F5514, 2, payload->x, payload->y,
                          data_083971C8[payload->countdown],
                          data_083971C8[payload->countdown], 0);
        payload->first_task = func_080D4774(payload->first_task);
        if (payload->first_task != 0)
            break;
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
        func_080D7220(data_088F54E0, 1, 3, payload->x, payload->y, 0);
        SetDisplayMode(0);
        payload->first_task = func_080D4704(data_08949808, task);
        descriptor->phase++;
        break;
    case 0x103: {
        u16 x, y, z;
        u8 i;

        payload->first_task = func_080D4774(payload->first_task);
        if (payload->first_task != 0)
            break;
        for (i = 0; i < 3; i++) {
            if (payload->children[i] != 0) {
                GetSpritePosition(payload->children[i], &x, &y, &z);
                func_080E0608(&payload->motion[i], y, y - 8, 4);
            }
        }
        /* i is 3 here: the ROM indexes motion[] with the loop counter
         * once the loop is done (0x080E5C6A), so the fourth state, the
         * one for payload itself, is reached through i. */
        func_080E0608(&payload->motion[i], payload->y, payload->y - 8, 4);
        descriptor->phase++;
        break;
    }
    case 0x104: {
        u16 x, y, z;
        u8 i;

        for (i = 0; i < 3; i++) {
            if (payload->children[i] != 0) {
                func_080E064C(&payload->motion[i]);
                GetSpritePosition(payload->children[i], &x, &y, &z);
                func_080107D4(payload->children[i], x,
                              payload->motion[i].current, 0);
            }
        }
        func_080E064C(&payload->motion[i]);
        func_080D7468(data_088F54E0, 3, payload->x, payload->motion[i].current);
        if (!func_080E0690(&payload->motion[i]))
            break;
        for (i = 0; i < 3; i++) {
            if (payload->children[i] != 0) {
                GetSpritePosition(payload->children[i], &x, &y, &z);
                func_080E0608(&payload->motion[i], y, y + 40, 20);
            }
        }
        func_080E0608(&payload->motion[i], payload->y - 8, payload->y + 32,
                      20);
        descriptor->phase++;
        break;
    }
    case 0x105: {
        u16 x, y, z;
        u8 i;
        void *object;

        for (i = 0; i < 3; i++) {
            if (payload->children[i] != 0) {
                func_080E064C(&payload->motion[i]);
                GetSpritePosition(payload->children[i], &x, &y, &z);
                func_080107D4(payload->children[i], x,
                              payload->motion[i].current, 0);
            }
        }
        func_080E064C(&payload->motion[i]);
        func_080D7468(data_088F54E0, 3, payload->x, payload->motion[i].current);
        if (!func_080E0690(&payload->motion[i]))
            break;
        object = func_080DD4A4(payload->actor, 0);
        payload->effect_task = func_080DCFE4(object,
                                             &data_083971F0[payload->variant],
                                             12, 8, 2, task, 8);
        if (!func_080DD580(object)) {
            descriptor->phase = 0x107;
            break;
        }
        payload->second_resource_task = func_080D4704(data_08949F18, task);
        descriptor->phase++;
        break;
    }
    case 0x106:
        payload->countdown--;
        if (payload->countdown != 0)
            break;
        payload->second_task = func_080D6098(payload->x, payload->y, 0, 0, 1,
                                             payload->second_children,
                                             data_08397198, task);
        if (payload->variant == 1) {
            payload->third_task = func_080D6098(payload->x, payload->y, 0, 0,
                                                1, payload->third_children,
                                                data_083971B0, task);
            func_080D620C(payload->third_task, -1);
        }
        descriptor->phase++;
        break;
    case 0x107:
        payload->children_task = func_080D6134(payload->children_task);
        if (payload->children_task != 0)
            break;
        payload->second_task = func_080D6134(payload->second_task);
        if (payload->second_task != 0)
            break;
        payload->third_task = func_080D6134(payload->third_task);
        if (payload->third_task != 0)
            break;
        payload->resource_task = func_080D3F08(payload->resource_task);
        if (payload->resource_task != 0)
            break;
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(3);
        payload->second_resource_task = func_080D4774(
            payload->second_resource_task);
        if (payload->second_resource_task != 0)
            break;
        payload->effect_task = func_080DBA5C(payload->effect_task);
        if (payload->effect_task != 0)
            break;
        descriptor->phase = 2;
        break;
    }
    return 0;
}
