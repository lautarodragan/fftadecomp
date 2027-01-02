// Complete target [0x080F72B0, 0x080F7720): 1136 bytes.
#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080F72B0.c; SHA256 67fcff3015434cbc5b39929b71bc349f429dea2972aecbf10fe9ea1dd22a00a3; original notices retained. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"
#include "abi/upstream/shubshub/headers-abf21d825bd8/effect_task.h"

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *actor;
    u8 unknown_08[14];
    u16 flag;
} Descriptor080F72B0;

typedef struct {
    u16 value;
    u16 unknown_02;
    u32 unknown_04;
    u32 unknown_08;
} Interpolation080F72B0;

typedef struct {
    u16 counter;
    u8 flag;
    u8 unknown_03;
    s16 x;
    s16 y;
    void *actor;
    void *actor_state;
    void *position;
    void *outputs;
    u32 unknown_18;
    void *window;
    void *first_text;
    u32 unknown_24;
    void *second_text;
    void *image;
    void *sprite;
    Interpolation080F72B0 fade;
    void *blink_child;
    void *tile_child;
    void *initial_child;
    void *transition_child;
    void *sequence;
} Payload080F72B0;

extern u16 data_03003920[];
extern u8 data_088F46F0[], data_0894A3E4[], data_0894ABA0[], data_0894D69C[];
extern u8 data_0839BB48[], data_0839BB90[], data_0839BBA8[], data_0839BBD8[];

extern void *func_080E03F8(void *, const void *, u8, u8, u32, void *);
extern void func_080D38B4(void);
extern void *func_080E05DC(void *);
extern u8 func_080D8858(void *, u16);
extern void *func_080DD4A4(void *, u8);
extern void *func_080DD748(void *, s16 *, s16 *, s16 *);
extern void *func_080D4704(const void *, void *);
extern void *func_080D3E9C(const void *, void *);
extern void func_080D7220(const void *, u8, u8, s16, s16, u16);
extern void *func_080D6098(s16, s16, u16, u8, u16, void **, const void *, void *);
extern void *func_080D4724(const void *, void *, u16);
extern u8 func_080DD580(const void *);
extern void *func_080DC1E8(void *, u8, u8, u8, void *, void *, void *);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void *func_080D4774(void *);
extern void *func_080D3F08(void *);
extern void *func_080D6134(void *);
extern void *func_080DBB14(void *, u8, u8, u16, void *);
extern void *func_080DBA5C(void *);
extern u32 GetMapBaseBits(u32);
extern u32 GetTileBaseBits(u32);
extern void SetBackgroundControl(u16, u8);
extern void func_080DC224(void *, s16, s16, s16 *, s16 *);
extern void SetBackgroundScrollX(s16, u8);
extern void SetBackgroundScrollY(s16, u8);
extern void *func_080DAB84(u8, u8, u8, void *);
extern void func_080D9BA8(void *, u8);
extern u16 GetFirstBlendTargetBit(u8);
extern void LightenColors(const u16 *, u16 *, u16, u8);
extern u16 GetFirstBlendTargetBit2(u8);
extern u16 GetBackgroundDisplayBit(u8);
extern void func_080E0608(Interpolation080F72B0 *, s16, s16, s16);
extern void func_080E064C(Interpolation080F72B0 *);
extern void func_080DAC40(void *, s16, s16, u16);
extern u8 func_080E0690(Interpolation080F72B0 *);
extern void *func_080D9B64(void *);
extern void func_080DBEB4(void *, u8);

u32 func_080F72B0(void *task, Descriptor080F72B0 *descriptor,
                  Payload080F72B0 *payload)
{
    switch (descriptor->phase) {
    case 0: {
        u8 mode;
        void *actor;

        payload->flag = descriptor->flag;
        actor = descriptor->actor;
        payload->actor = actor;
        mode = 6;
        if (payload->flag != 0)
            mode = 0;
        payload->initial_child = func_080E03F8(actor,
            data_0839BB48, mode, 7, 0, task);
        break;
    }
    case 1:
        func_080D38B4();
        break;
    case 0x100: {
        u8 count;

        payload->initial_child = func_080E05DC(payload->initial_child);
        if (payload->initial_child != 0)
            break;
        if (!func_080D8858(payload->actor, 0)) {
            descriptor->phase = 2;
            break;
        }
        payload->actor_state = func_080DD4A4(payload->actor, 0);
        payload->position = func_080DD748(payload->actor_state,
            &payload->x, &payload->y, 0);
        payload->first_text = func_080D4704(data_0894A3E4, task);
        payload->image = func_080D3E9C(data_0894D69C, task);
        func_080D7220(data_088F46F0, 0, 2, payload->x, payload->y, 0);
        payload->window = func_080D6098(payload->x, payload->y, 0, 1, 1,
            &payload->outputs, data_0839BB90, task);
        payload->second_text = func_080D4724(data_0894ABA0, task, 30);
        count = 2;
        if (func_080DD580(payload->actor_state)) {
            payload->tile_child = func_080DC1E8(payload->position, 0, 0, 6,
                (void *)0x0600F8C0, (void *)0x06005000, task);
            count = 3;
        }
        payload->sequence = func_080DFD8C(data_0839BBD8, count, 4,
            0, task);
        descriptor->phase++;
        break;
    }
    case 0x101:
        payload->first_text = func_080D4774(payload->first_text);
        if (payload->first_text != 0)
            break;
        payload->image = func_080D3F08(payload->image);
        if (payload->image != 0)
            break;
        payload->window = func_080D6134(payload->window);
        if (payload->window != 0)
            break;
        if (func_080DD580(payload->actor_state)) {
            payload->blink_child = func_080DBB14(payload->position, 2, 12, 0,
                task);
            payload->counter = 10;
            descriptor->phase++;
        } else {
            descriptor->phase = 0x103;
        }
        break;
    case 0x102: {
        s16 x;
        s16 y;

        if (--payload->counter != 0)
            break;
        payload->tile_child = func_080DBA5C(payload->tile_child);
        if (payload->tile_child != 0)
            break;
        SetBackgroundControl(GetMapBaseBits(0x06005000)
                      | GetTileBaseBits(0x06008000), 3);
        func_080DC224(payload->position, payload->x, payload->y, &x, &y);
        SetBackgroundScrollX(x, 3);
        SetBackgroundScrollY(y, 3);
        descriptor->phase++;
        break;
    }
    case 0x103:
        /* On the no-tile path blink_child is still NULL (the scheduler
         * zero-fills the payload), and func_080DBA5C(NULL) returns NULL. */
        payload->blink_child = func_080DBA5C(payload->blink_child);
        if (payload->blink_child != 0)
            break;
        payload->sprite = func_080DAB84(0, 0, 0, task);
        func_080D9BA8(payload->sprite, 1);
        gDisplayRegisters.winin_lo = 0x3f & ~GetFirstBlendTargetBit(2);
        gDisplayRegisters.winout_lo = 0x3f & ~GetFirstBlendTargetBit(3);
        gDisplayRegisters.win0h_hi = 0;
        gDisplayRegisters.win0h_lo = 255;
        gDisplayRegisters.win0v_hi = 0;
        gDisplayRegisters.win0v_lo = 255;
        gDisplayRegisters.display |= 0x2000;
        LightenColors(data_03003920, data_03003920, 16, 8);
        gDisplayRegisters.bldcnt_lo |= GetFirstBlendTargetBit2(3);
        gDisplayRegisters.display |= GetBackgroundDisplayBit(3);
        func_080E0608(&payload->fade, 0, 24, 60);
        descriptor->phase++;
        break;
    case 0x104:
        func_080E064C(&payload->fade);
        func_080DAC40(payload->sprite, payload->x, payload->y - 8,
                      payload->fade.value);
        if (!func_080E0690(&payload->fade))
            break;
        payload->sprite = func_080D9B64(payload->sprite);
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
        gDisplayRegisters.display &= 0xdfff;
        if (func_080DD580(payload->actor_state)) {
            gDisplayRegisters.winout_hi = 0x3f & ~GetFirstBlendTargetBit(3);
            gDisplayRegisters.winout_lo = 0x3f;
            gDisplayRegisters.display |= 0x8000;
            func_080DBEB4(payload->position, 0);
            payload->window = func_080D6098(payload->x, payload->y, 0, 1, 2,
                &payload->outputs, data_0839BBA8, task);
            payload->counter = 70;
            descriptor->phase++;
        } else {
            payload->transition_child = func_080DCFE4(payload->actor_state,
                0, 12, 0, 2, task, 0);
            descriptor->phase = 0x106;
        }
        break;
    case 0x105:
        if (payload->counter != 0) {
            if (--payload->counter == 0) {
                gDisplayRegisters.display &= ~GetBackgroundDisplayBit(3);
                gDisplayRegisters.display &= 0x7fff;
            }
        }
        payload->window = func_080D6134(payload->window);
        if (payload->window == 0)
            descriptor->phase++;
        break;
    case 0x106:
        payload->second_text = func_080D4774(payload->second_text);
        if (payload->second_text != 0)
            break;
        payload->sprite = func_080D9B64(payload->sprite);
        if (payload->sprite != 0)
            break;
        payload->transition_child = func_080DBA5C(payload->transition_child);
        if (payload->transition_child != 0)
            break;
        descriptor->phase = 2;
        break;
    }
    return 0;
}
