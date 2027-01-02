#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0809ED38.c; SHA256 f59599ff54313996dee90f8aada93515f87cb009cd57a9c65a0c09faae9c8985; original notices retained. Local adaptation: hex dump removed from a comment. */

/* Complete [0x0809ED38, 0x0809F78A): 2642 bytes, 1109 instructions,
 * including the 42-entry jump table at 0x0809ED60 and the literal pools.
 * Steps the context func_0809EA60 (src/0809EA60.c) sets up.
 */

typedef struct {
    u8 unknown_00[0x18];
    u16 hp;
    u8 unknown_1A[0xDC];
    u8 tile_x;
    u8 tile_z;
    s8 direction;
} Unit0809ED38;

typedef struct {
    Unit0809ED38 *unit;
    u8 unknown_04[4];
    s16 x;
    s16 y;
    s16 z;
    u8 unknown_0E[0x1A];
    u32 events;
    u8 unknown_2C[4];
    u32 flags;
    u8 unknown_34[0x4C];
    void *scene;
} Subject0809ED38;

/* The 0x2C4-byte group of func_080A87B4 (src/080A87B4.c): func_080A880C
 * returns the group itself, func_080A8810 one of its 0x2C-byte entries. */
typedef struct Group0809ED38 Group0809ED38;

typedef struct {
    Subject0809ED38 *subject;
    u8 unknown_04[6];
    u8 tile_x;
    u8 tile_z;
} Header0809ED38;

/* The four bytes func_0813388C works on, copied through data_0200F3F0. */
typedef struct {
    u32 unknown_0 : 1;
    u32 unknown_1 : 31;
} Status0809ED38;

typedef struct {
    Subject0809ED38 *subject;
    u8 unknown_04[8];
    u16 flags;
    u8 unknown_0E[2];
    u32 state;
    Status0809ED38 status;
    u8 unknown_18[6];
    u16 damage;
    u8 unknown_20[0xC];
} Entry0809ED38;

typedef struct {
    Subject0809ED38 *subject;
    u8 unknown_04[0x48];
} Action0809ED38;

typedef struct {
    u16 current;
    u16 depth;
    u16 history[34];
} Sequence0809ED38;

/* The context func_0809EA60 (src/0809EA60.c) clears and fills. */
typedef struct {
    Subject0809ED38 *source;
    void *task;
    Group0809ED38 *group;
    void *effect;
    Action0809ED38 action;
    s16 recovery;
    s16 damage;
    s16 timer;
    u8 unknown_62[2];
    u32 timestamp;
    u8 link[0x60];
    u8 flags;
    s8 delay;
    u8 unknown_CA[2];
    Sequence0809ED38 sequence;
} Context0809ED38;

typedef struct {
    Unit0809ED38 *source;
    Unit0809ED38 *target;
    u8 unknown_08[8];
    Status0809ED38 status;
    u8 unknown_14[0xC];
    u16 damage[2];
} ActionState0809ED38;

typedef struct {
    u8 unknown_00[0x16];
    u16 filtered_pressed;
} InputState0809ED38;

typedef struct {
    u8 flags;
} Mode0809ED38;

typedef void (*BufferInitializer0809ED38)(void *destination, u32 size);
typedef void (*BufferCopier0809ED38)(void *destination, const void *source,
                                     u32 size);

extern Mode0809ED38 data_030028A0;
extern InputState0809ED38 g_state_0200F390;
extern ActionState0809ED38 data_0200F3F0;
extern BufferInitializer0809ED38 g_callbacks_0836D4B8[];
extern BufferCopier0809ED38 data_0836D4BC[];

extern u32 *func_08002830(void);
extern s32 func_08025464(void);
extern void func_08025688(u16 identifier, u16 value, const void *argument);
extern void func_08029514(void);
extern void func_0809836C(void *object, u16 action, s8 value, u16 option);
extern Subject0809ED38 *func_08099494(void *owner, Subject0809ED38 *state);
extern void func_08099BAC(void *state);
extern u8 func_0809A204(void *scene);
extern void func_0809A260(void *scene, u32 value);
extern u8 func_0809E8F8(Action0809ED38 *action);
extern u8 func_080A7C9C(void *task);
extern Group0809ED38 *func_080A87B4(void);
extern void func_080A87DC(Group0809ED38 *group);
extern void func_080A8800(Group0809ED38 *group, u8 count);
extern Header0809ED38 *func_080A880C(Group0809ED38 *group);
extern Entry0809ED38 *func_080A8810(Group0809ED38 *group, s32 index);
extern void *func_080A8968(void *context);
extern void func_080A8990(void *object);
extern void func_080A9270(void);
extern void func_080A9298(void);
extern void func_080A929C(void);
extern void func_080A92E4(s16 mode, s16 x, s16 y, s16 z, u32 effect);
extern s32 func_080A9448(void);
extern void func_080C73C4(void *link, void *value, u16 width, u8 mode);
extern u8 func_080C73D8(void *link);
extern void func_080C746C(void *link);
extern u32 ReadUnitField(const void *object, u32 selector) __asm__("func_080C7EA4");
extern u8 func_080C8280(const void *unit);
extern u8 func_080C95A8(u16 index);
extern u8 IsUnitStateE8Bit2Set(const void *object) __asm__("func_080CD8CC");
extern u8 func_080CD8E4(const void *object);
extern u8 func_080CD974(const void *object);
extern void func_080CDD40(void *object, u8 enabled);
extern void func_080CE1B0(void *object, u8 enabled);
extern void *func_080D3508(u16 id, void *object, u32 arg);
extern void func_080D3864(void *task);
extern u8 func_080D3878(const void *task);
extern void func_080D376C(void);
extern void func_080D37AC(void);
extern u8 func_080D37C4(void);
extern u8 func_080D37F8(void);
extern u8 func_080D39B0(void);
extern u8 ReadNormalizedUnitStateE8Bit2(void *unit) __asm__("func_0812F17C");
extern void func_0812F2A4(u16 action, u16 equipment, u8 kind);
extern void func_0812F328(u8 index);
extern void func_0812F34C(u32 value);
extern void func_0812F39C(s32 index);
extern s16 CalculateEighthMaxHpRandomDamage(const void *object) __asm__("func_081303AC");
extern s16 CalculateRandomizedUnitValue(const void *object) __asm__("func_081303FC");
extern u8 func_08130FBC(void);
extern s32 func_08131B20(void);
extern void func_0813388C(void);
extern void func_08141520(u16 sound);

/* The two halves of the state stack: push_state as in src/0809EA60.c, and
 * pop_state, whose one shared copy is the tail at 0x0809F56A-0x0809F582. */
static inline void push_state(Sequence0809ED38 *sequence)
{
    sequence->history[sequence->depth++] = sequence->current;
}

static inline void pop_state(Sequence0809ED38 *sequence)
{
    sequence->current = sequence->history[--sequence->depth];
}

/* Clears the action and gives it its subject, as func_080A8968
 * (src/080A8968.c) does for the 0x50-byte effect state. */
static inline void start_action(Action0809ED38 *action,
                                Subject0809ED38 *subject)
{
    g_callbacks_0836D4B8[0](action, sizeof(*action));
    action->subject = subject;
}

/* Gives a fresh group one entry for the subject: the ROM has it twice, at
 * 0x0809F1F4-0x0809F22A and 0x0809F5C2-0x0809F5F4. */
static inline void attach_subject(Group0809ED38 *group,
                                  Subject0809ED38 *subject)
{
    Header0809ED38 *header;
    Entry0809ED38 *entry;

    func_080A8800(group, 1);
    header = func_080A880C(group);
    entry = func_080A8810(group, 0);
    header->tile_x = subject->unit->tile_x;
    header->tile_z = subject->unit->tile_z;
    header->subject = subject;
    entry->subject = subject;
    entry->flags |= 0x80;
}

/* Refreshes the subject but keeps the flag func_080CD8CC reads: twice in
 * the ROM, at 0x0809F256-0x0809F270 and 0x0809F41A-0x0809F436. */
static inline void refresh_subject(Context0809ED38 *context)
{
    u8 enabled = IsUnitStateE8Bit2Set(context->source->unit);

    func_08099BAC(context->source);
    func_080CDD40(context->source->unit, enabled);
}

enum BattleEffectSequenceState {
    BATTLE_EFFECT_RECOVER_HP = 2,
    BATTLE_EFFECT_APPLY_RANDOM_DAMAGE = 5,
    BATTLE_EFFECT_WAIT_DELAY = 35,
    BATTLE_EFFECT_FINISH = 39
};

u32 StepBattleEffectSequence(Context0809ED38 *context) __asm__("func_0809ED38");
u32 StepBattleEffectSequence(Context0809ED38 *context)
{
    switch (context->sequence.current) {
    case 0x28:
        func_080C73C4(context->link, &context->timestamp, 4,
                      !(data_030028A0.flags & 8));
        context->sequence.current = 0x29;
        break;
    case 0x29:
        if (func_080C73D8(context->link))
            break;
        func_080C746C(context->link);
        pop_state(&context->sequence);
        break;
    case 0x24:
        func_080A9270();
        context->sequence.current = 0x25;
        break;
    case 0x25:
        func_080A9298();
        pop_state(&context->sequence);
        break;
    case 0xA:
        if (context->source->events & 6) {
            func_08025688(0x16, 0,
                          (const void *)ReadUnitField(context->source->unit, 0));
            context->sequence.current = 0x1B;
            break;
        }
        pop_state(&context->sequence);
        break;
    case 0xB:
        if (context->source->events & 8) {
            func_08025688(0x17, 0,
                          (const void *)ReadUnitField(context->source->unit, 0));
            context->sequence.current = 0x1B;
            break;
        }
        pop_state(&context->sequence);
        break;
    case 0xC:
        if (context->source->events & 0x10) {
            func_08025688(0x18, 0,
                          (const void *)ReadUnitField(context->source->unit, 0));
            context->sequence.current = 0x1B;
            break;
        }
        pop_state(&context->sequence);
        break;
    case 0xD:
        if (context->source->events & 0x20) {
            func_08025688(0x19, 0,
                          (const void *)ReadUnitField(context->source->unit, 0));
            context->sequence.current = 0x1B;
            break;
        }
        pop_state(&context->sequence);
        break;
    case 0xE:
        if (context->source->events & 0x40) {
            func_08025688(0x1A, 0,
                          (const void *)ReadUnitField(context->source->unit, 0));
            context->sequence.current = 0x1B;
            break;
        }
        pop_state(&context->sequence);
        break;
    case 0xF:
        if (context->source->events & 0x80) {
            func_08025688(0x1B, 0,
                          (const void *)ReadUnitField(context->source->unit, 0));
            context->sequence.current = 0x1B;
            break;
        }
        pop_state(&context->sequence);
        break;
    case 0x10:
        if (context->source->events & 0x300) {
            func_08025688(0x1C, 0,
                          (const void *)ReadUnitField(context->source->unit, 0));
            context->sequence.current = 0x1B;
            break;
        }
        pop_state(&context->sequence);
        break;
    case 0x11:
        if (context->source->events & 0x400) {
            func_08025688(0x1D, 0,
                          (const void *)ReadUnitField(context->source->unit, 0));
            context->sequence.current = 0x1B;
            break;
        }
        pop_state(&context->sequence);
        break;
    case 0x12:
        if (context->source->events & 0x800) {
            func_08025688(0x1E, 0,
                          (const void *)ReadUnitField(context->source->unit, 0));
            context->sequence.current = 0x1B;
            break;
        }
        pop_state(&context->sequence);
        break;
    case 0x13:
        if (context->source->events & 0x1000) {
            func_08025688(0x1F, 0,
                          (const void *)ReadUnitField(context->source->unit, 0));
            context->sequence.current = 0x1B;
            break;
        }
        pop_state(&context->sequence);
        break;
    case 0x14:
        if (context->source->events & 0x4000) {
            func_08025688(0x24, 0,
                          (const void *)ReadUnitField(context->source->unit, 0));
            context->sequence.current = 0x1B;
            break;
        }
        pop_state(&context->sequence);
        break;
    case 0x1B:
        context->timer = 0;
        context->sequence.current = 0x1C;
        break;
    case 0x1C:
        if (++context->timer > 15 && (g_state_0200F390.filtered_pressed & 3))
            context->timer = 120;
        func_08025464();
        if (context->timer > 119) {
            func_08029514();
            context->sequence.current = 0x1D;
        }
        break;
    case 0x1D:
        if ((u16)func_08025464())
            pop_state(&context->sequence);
        break;
    case 0x26:
        if (func_080A9448() != 0)
            break;
        func_080A929C();
        pop_state(&context->sequence);
        break;
    case 0x15:
        func_080A87DC(context->group);
        context->group = 0;
        pop_state(&context->sequence);
        break;
    case 0x22:
        func_0809A260(context->source->scene, 0);
        if (func_0809A204(context->source->scene))
            break;
        pop_state(&context->sequence);
        break;
    case 0x16:
        if (!(context->flags & 1)) {
            func_080D376C();
            context->flags |= 1;
        } else if (func_080D37F8() || func_080D39B0()) {
            pop_state(&context->sequence);
        }
        break;
    case 0x17:
        if (context->flags & 2) {
            pop_state(&context->sequence);
        } else {
            context->flags |= 2;
            context->task = func_080D3508(0x156, 0, 1);
            context->sequence.current = 0x19;
        }
        break;
    case 0x18:
        if (!(context->flags & 2)) {
            pop_state(&context->sequence);
        } else {
            context->flags &= ~2;
            context->task = func_080D3508(0x157, 0, 1);
            context->sequence.current = 0x19;
        }
        break;
    case 0x19:
        if (!func_080D3878(context->task))
            break;
        func_080D3864(context->task);
        context->task = 0;
        pop_state(&context->sequence);
        break;
    case 0x1A:
        if (context->flags & 1) {
            func_080D37AC();
            context->flags &= ~1;
        } else if (func_080D37C4()) {
            pop_state(&context->sequence);
        }
        break;
    case 0x20:
        start_action(&context->action, context->source);
        context->source->events &= ~0x8000;
        context->sequence.current = 0x21;
        break;
    case 0x21:
        if (func_0809E8F8(&context->action))
            break;
        context->source->flags &= ~0x20;
        pop_state(&context->sequence);
        break;
    case 8:
        context->task = func_080D3508(0x15D, 0, (u32)context->source);
        context->source->unit->hp =
            ReadUnitField(context->source->unit, 0x14) >> 1;
        func_08141520(0x8F);
        context->sequence.current = 9;
        push_state(&context->sequence);
        context->sequence.current = 0x19;
        break;
    case 9:
        func_080A92E4(-context->source->unit->hp, context->source->x,
                      context->source->y + 0x30, context->source->z, 0);
        pop_state(&context->sequence);
        break;
    case 0: {
        Entry0809ED38 *entry;

        if (!(context->source->events & 1)) {
            pop_state(&context->sequence);
            break;
        }
        context->source->events &= ~1;
        func_0809836C(context->source, 9, context->source->unit->direction, 0);
        context->group = func_080A87B4();
        attach_subject(context->group, context->source);
        context->source->events = 0;
        context->source->unit->hp = 0;
        entry = func_080A8810(context->group, 0);
        entry->status.unknown_0 = 1;
        entry->state |= 0x2000;
        context->source->flags |= 0x10;
        refresh_subject(context);
        pop_state(&context->sequence);
        push_state(&context->sequence);
        context->sequence.current = 0x1F;
        push_state(&context->sequence);
        context->sequence.current = 0x15;
        push_state(&context->sequence);
        context->sequence.current = 1;
        push_state(&context->sequence);
        context->sequence.current = 0x17;
        push_state(&context->sequence);
        context->sequence.current = 0x16;
        push_state(&context->sequence);
        context->sequence.current = 0x22;
        break;
    }
    case 1:
        context->task = func_080D3508(0x3D, context->group, 0);
        context->sequence.current = 0x19;
        break;
    case BATTLE_EFFECT_RECOVER_HP:
        if (!func_080CD8E4(context->source->unit)) {
            pop_state(&context->sequence);
            break;
        }
        context->delay = 0x20;
        if (func_080C95A8(0xD))
            *func_08002830() = context->timestamp;
        context->recovery = -CalculateRandomizedUnitValue(context->source->unit);
        context->timestamp = *func_08002830();
        context->source->unit->hp -= context->recovery;
        if (ReadUnitField(context->source->unit, 0x13) >
            ReadUnitField(context->source->unit, 0x14))
            context->source->unit->hp =
                ReadUnitField(context->source->unit, 0x14);
        func_080A92E4(context->recovery, context->source->x,
                      context->source->y + 0x30, context->source->z, 0);
        context->sequence.current = 7;
        context->effect = func_080A8968(context->source);
        break;
    case 7:
        if (func_080A7C9C(context->effect))
            break;
        func_080A8990(context->effect);
        context->effect = 0;
        context->sequence.current = BATTLE_EFFECT_WAIT_DELAY;
        break;
    case BATTLE_EFFECT_WAIT_DELAY:
        if (context->delay <= 0)
            pop_state(&context->sequence);
        else
            context->delay--;
        break;
    case 4:
        if (!func_080C8280(context->source->unit) ||
            (context->source->flags & 0x10)) {
            pop_state(&context->sequence);
            break;
        }
        pop_state(&context->sequence);
        refresh_subject(context);
        push_state(&context->sequence);
        context->sequence.current = 0x1F;
        push_state(&context->sequence);
        context->sequence.current = 0x1E;
        push_state(&context->sequence);
        context->sequence.current = 0x16;
        push_state(&context->sequence);
        context->sequence.current = 0x22;
        break;
    case 0x1F:
        func_0809836C(context->source, 10, context->source->unit->direction, 0);
        pop_state(&context->sequence);
        break;
    case 0x1E:
        context->task = func_080D3508(0x15C, 0, (u32)context->source);
        context->source->events = 0;
        context->sequence.current = 0x19;
        break;
    case BATTLE_EFFECT_APPLY_RANDOM_DAMAGE: {
        s32 hp;

        if (!func_080CD974(context->source->unit)) {
            pop_state(&context->sequence);
            break;
        }
        context->delay = 0x20;
        if (func_080C95A8(0xD))
            *func_08002830() = context->timestamp;
        context->damage = CalculateEighthMaxHpRandomDamage(context->source->unit);
        context->timestamp = *func_08002830();
        hp = context->source->unit->hp - context->damage;
        if (hp <= 0)
            hp = 0;
        context->source->unit->hp = hp;
        func_080A92E4(context->damage, context->source->x,
                      context->source->y + 0x30, context->source->z, 0);
        func_0809836C(context->source, 5, context->source->unit->direction, 0);
        func_08141520(0x89);
        context->sequence.current = BATTLE_EFFECT_WAIT_DELAY;
        break;
    }
    case 6: {
        Subject0809ED38 *member;
        Entry0809ED38 *entry;
        s32 i;
        s32 damage;
        s32 hp;

        if (!ReadNormalizedUnitStateE8Bit2(context->source->unit) ||
            context->source->unit->hp != 0) {
            if (context->source->unit->hp == 0)
                func_08099BAC(context->source);
            pop_state(&context->sequence);
            break;
        }
        func_08099BAC(context->source);
        while ((member = func_08099494(context->source->scene,
                                       context->source)) != 0)
            func_080CE1B0(member->unit, 0);
        func_080CDD40(context->source->unit, 0);
        context->group = func_080A87B4();
        attach_subject(context->group, context->source);
        entry = func_080A8810(context->group, 0);
        func_0812F2A4(5, 0, 0);
        data_0200F3F0.source = context->source->unit;
        data_0200F3F0.target = context->source->unit;
        for (i = 0; i < 3; i++) {
            func_0812F34C(0);
            func_0812F328(i);
            if (func_08130FBC()) {
                func_0812F39C(i);
                func_0812F34C((u32)context->source->unit);
                damage = func_08131B20();
                hp = context->source->unit->hp - damage;
                if (hp < 0)
                    hp = 0;
                if (hp >= ReadUnitField(context->source->unit, 0x14))
                    hp = ReadUnitField(context->source->unit, 0x14);
                context->source->unit->hp = hp;
                entry->damage = damage;
                entry->flags |= 1;
                entry->state |= 0x4000;
                if (i < 2)
                    data_0200F3F0.damage[i] = damage;
                data_0836D4BC[0](&data_0200F3F0.status, &entry->status,
                                 sizeof(entry->status));
                func_0813388C();
                data_0836D4BC[0](&entry->status, &data_0200F3F0.status,
                                 sizeof(entry->status));
            }
        }
        pop_state(&context->sequence);
        push_state(&context->sequence);
        context->sequence.current = 0x15;
        push_state(&context->sequence);
        context->sequence.current = 3;
        push_state(&context->sequence);
        context->sequence.current = 0x17;
        push_state(&context->sequence);
        context->sequence.current = 0x16;
        push_state(&context->sequence);
        context->sequence.current = 0x22;
        break;
    }
    case 3:
        context->task = func_080D3508(6, context->group, 0);
        context->sequence.current = 0x19;
        break;
    case BATTLE_EFFECT_FINISH:
        func_0809A260(context->source->scene, 1);
        func_0809836C(context->source, 10, context->source->unit->direction, 0);
        return 0;
    }
    return 1;
}
