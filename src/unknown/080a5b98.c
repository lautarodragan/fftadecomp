/* BattleCallbackProducer_000A5B98: one step of the battle action sequencer,
 * [0x080A5B98, 0x080A6F20), 5,000 bytes.  Plain C: no inline asm, no
 * register variables.
 *
 * The root holds 14 action sequences (0x2C4 bytes each, current one at
 * +0x26BC), status flags at +0x26C0, the running effect task at +0x26C4 and a
 * small state machine at +0x3450 (phase, depth, return stack at +0x3454).
 * Before the dispatch the step polls the pending work the flags name (unit
 * list, entry effects, the +0x26B8 object, the effect task, the camera and
 * the wait flags); then it runs phases 0..36 until a phase neither returns
 * nor asks for another pass (`again`).  PUSH starts a sub-phase and keeps
 * the current one on the stack, POP returns to it.  Returns 0 only from
 * phase 36, when the sequence is over.
 *
 * Shape choices the output depends on (docs/near-miss-triage.md, lane 44):
 * - The dispatch is a switch in the original's case layout order inside a
 *   for (;;) loop; loop.c does not touch that loop (the jump table labels
 *   invalidate it), so blocks that return stay in place only because each
 *   one starts at a case label.
 * - PUSH is a plain `{ }` block macro, not do/while (0): the loop notes of
 *   do/while end cse's block at every push, and the original shares one
 *   stack base across consecutive pushes.  The stack store is an inline
 *   helper (SavePhase) so that integrate folds the base into
 *   `battle + 0x3454`; gcse then treats it as one expression across blocks
 *   and keeps it in r9 where the pushes of phases 10 and 35 span several
 *   blocks.  The current phase is read through a promoted u16 local after
 *   the slot address, which keeps a just-stored phase in its register.
 * - The sequence count, the moving-target scan and the sequence reset are
 *   inline helpers for the same reason (folded `+ 0x2C0` / `+ 0x26BD`
 *   addresses that gcse shares between the loop's two tests).
 * - Phase 10 and phase 30 dispatch on the sequence kind with a switch whose
 *   default comes first; phase 10 reaches its common part through a goto.
 *   Phase 10's per-mode phase stores repeat the two pushes in every arm
 *   (the original cross-jumps those tails), and its kind tail is a switch
 *   (case ranges give the signed compare tree).
 * - The prologue's 0x100 test clears the flag in each arm
 *   (`if (!unknown_06) clear; else if (!f()) clear;`): the first arm reuses
 *   the flags value already in r1, which keeps r1 live over the ldrsh and
 *   gives the original's reload register choice; jump2 merges the two tails.
 * - Phases 20 and 24 set the flag inside the negated test
 *   (`if (!(flags & 8)) { flags |= 8; ... }`), not after an early POP: combine
 *   then builds the OR with the test's constant as the tied operand, which is
 *   copied (`adds r0, r3, #0; orrs r0, r1`) as in the original.
 *
 * Levers (all plain C): the statement shapes above; no inline asm, no register
 * variables, no raw bytes.
 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u8 unknown_00[4];
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
} Unit080A5B98;

typedef struct {
    Unit080A5B98 *unit;
    u8 unknown_04[4];
    s16 x;
    s16 height;
    s16 y;
    u8 unknown_0e[0x1f - 0x0e];
    u8 direction;
    u8 unknown_20[0x10];
    u32 flags;
    u16 unknown_34;
    u8 unknown_36[0x0e];
    void *model;
} Actor080A5B98;

typedef struct {
    Actor080A5B98 *object;
    u8 unknown_04[8];
    u16 flags;
    u16 kind;
    u8 unknown_10[0x1c];
} Entry080A5B98;

typedef struct {
    u32 first;
    u32 second;
} Span080A5B98;

typedef struct {
    Actor080A5B98 *actor;
    u16 flags;
    s16 unknown_06;
    s8 unknown_08;
    u8 kind;
    s8 x;
    s8 y;
    u8 unknown_0c;
    u8 unknown_0d;
    u16 unknown_0e;
    u16 resource;
    u16 target;
    Span080A5B98 span;
    u8 selection;
    u8 unknown_1d[3];
    Entry080A5B98 entries[14];
    void *tasks[14];
    u8 count;
    u8 unknown_2c1[3];
} Sequence080A5B98;

typedef struct {
    void *first[6];
    void *second[6];
    u16 count;
    u8 unknown_32[2];
    u16 phase;
} SelectionList080A5B98;

typedef struct {
    Actor080A5B98 *actor;
    Span080A5B98 span;
    void *result;
    u16 target;
    u8 unknown_12[2];
    u16 unknown_14;
    u8 unknown_16[0x5c - 0x16];
} Action080A5B98;

typedef struct {
    u16 phase;
    u16 depth;
} Machine080A5B98;

typedef struct {
    Sequence080A5B98 sequences[14];
    void *unknown_26b8;
    u8 current;
    u8 count;
    u8 entry;
    u8 unknown_26bf;
    u16 flags;
    u8 unknown_26c2[2];
    void *task;
    u8 unknown_26c8[0x298c - 0x26c8];
    Action080A5B98 action;
    u8 unknown_29e8[0x3370 - 0x29e8];
    u32 unknown_3370;
    u8 unknown_3374[0x33c4 - 0x3374];
    SelectionList080A5B98 selection;
    u8 unknown_33fc[0x3440 - 0x33fc];
    void *unknown_3440;
    u8 unknown_3444[4];
    void *unknown_3448;
    u16 unknown_344c;
    u16 unknown_344e;
    Machine080A5B98 machine;
    u16 stack[16];
} Battle080A5B98;

typedef struct {
    u32 x : 16;
    u32 height : 16;
    u32 y : 16;
    u32 unused : 16;
} Position080A5B98;

typedef void (*BufferInitializer)(void *destination, u32 size);
typedef void (*BufferCopier)(void *destination, const void *source, u32 size);

extern BufferInitializer g_callbacks_0836D4B8[];
extern BufferCopier data_0836D4BC[];
extern u8 data_0200F898[];
extern u8 data_03003B20[];

extern s32 func_0809FDC0(void *list);
extern s32 func_080A52D4(Sequence080A5B98 *sequence);
extern s32 func_080B351C(void);
extern void func_080B4238(void *object);
extern u8 func_080D3878(void *task);
extern void func_080D3864(void *task);
extern void func_0808F7F8(void);
extern u8 func_080A8858(const void *entry, u8 selector);
extern void func_080D376C(void);
extern u8 func_080D37F8(void);
extern u8 func_080D39B0(void);
extern u8 func_080A5994(Sequence080A5B98 *sequence);
extern u8 func_080A5A7C(Battle080A5B98 *battle, Sequence080A5B98 *sequence);
extern u8 func_08099C34(void *actor);
extern s32 func_08099C64(void *actor);
extern void func_08141520(u16 sound);
extern void *func_080CBB40(void);
extern void func_080A9270(void);
extern void func_080A9298(void);
extern void *func_08096D7C(void);
extern u8 func_080A1E2C(SelectionList080A5B98 *selection, void *context,
                        u32 fade);
extern void func_080B336C(void *object);
extern void func_080B4278(void *object);
extern void func_0812EF08(void *unit, u16 *first, u16 *second, u8 selection);
extern s32 func_08021054(u16 value);
extern s32 func_08021C8C(void *model);
extern void func_08021C84(void *model, u16 first, u16 second);
extern void *func_08022840(u32 size);
extern void func_08022854(void *object);
extern void func_0812F194(u8 selection, u16 *first, u16 *second);
extern void *func_080D3508(u16 effect, void *sequence, u32 argument);
extern void func_0809A6C4(void *context, u32 value);
extern void func_0809A6EC(void *context);
extern s32 func_080CA7A4(u16 target, u32 mode);
extern s32 func_080C92F0(void *unit, u32 field);
extern s32 func_08099C1C(void *object, s8 x, s8 y);
extern s32 func_0812EED0(void *unit, u16 target);
extern void func_080A10D4(Action080A5B98 *action, Actor080A5B98 *actor,
                          Position080A5B98 *position, u16 target, s32 value,
                          u32 flags, u8 first, u16 second, u8 single,
                          u8 double_);
extern s32 func_080A1600(Action080A5B98 *action);
extern s32 func_080A1A14(Action080A5B98 *action);
extern void func_080A5580(Sequence080A5B98 *sequence);
extern void func_0809A68C(void *actor, u32 value);
extern void func_0809836C(void *actor, u8 animation, s8 value, u16 target);
extern s8 func_0801CC18(u8 x, u8 y);
extern void func_0809A570(void *actor, u32 first, u32 second);
extern void func_0809A09C(void *actor);
extern s32 func_080A9448(void);
extern s32 func_080CCD50(u16 id, u32 selector);
extern void func_08096F3C(s16 x, s16 height, s16 y);
extern u8 func_080BD130(u32 mode);
extern void func_080D37AC(void);
extern u8 func_080D37C4(void);
extern s32 func_08096F7C(void);
extern void *func_08099C30(void *context);
extern void *func_08021854(void *object, u32 value);
extern s32 func_0802192C(void *object, u32 value);
extern void func_0802200C(void *object);
extern void func_0809801C(void *actor);
extern void func_080A929C(void);
extern void func_080A54E0(Sequence080A5B98 *sequence);

static inline void SavePhase(Battle080A5B98 *battle, Machine080A5B98 *machine)
{
    u16 current;

    battle->stack[machine->depth++] = (current = machine->phase, current);
}

#define PUSH(next)                                           \
    {                                                        \
        Machine080A5B98 *m_ = &battle->machine;              \
        SavePhase(battle, m_);                               \
        m_->phase = (next);                                  \
    }

#define POP()                                                \
    do {                                                     \
        Machine080A5B98 *m_ = &battle->machine;              \
        m_->phase = battle->stack[--m_->depth];              \
    } while (0)

static inline void StartSelection(SelectionList080A5B98 *selection)
{
    if (selection->count)
        selection->phase = 0;
    else
        selection->phase = 7;
}

static inline u8 IsFieldResource(u16 resource)
{
    switch (resource) {
    case 1 ... 3:
    case 43 ... 50:
    case 103:
        return 1;
    }
    return 0;
}

static inline u8 HasEntry(Sequence080A5B98 *sequence, u8 selector)
{
    s32 i;

    for (i = 0; i < sequence->count; i++) {
        if (func_080A8858(&sequence->entries[i], selector))
            return 1;
    }
    return 0;
}

static inline u8 HasFlaggedEntry(Sequence080A5B98 *sequence)
{
    s32 i;

    if (sequence->flags & 0x1000)
        return 1;
    for (i = 0; i < sequence->count; i++) {
        if (func_080A8858(&sequence->entries[i], 3))
            return 1;
    }
    return 0;
}

static inline s32 HasMovingTarget(Sequence080A5B98 *sequence)
{
    s32 moving = 0;
    s32 i;

    for (i = 0; i < sequence->count; i++) {
        if (sequence->entries[i].kind == 1
            && !func_08099C64(sequence->entries[i].object))
            moving = 1;
    }
    return moving;
}

static inline void ResetSequences(Battle080A5B98 *battle)
{
    s32 i;

    for (i = 0; i < battle->count; i++)
        func_080A54E0(&battle->sequences[i]);
}

u8 BattleCallbackProducer_000A5B98(Battle080A5B98 *battle)
{
    Sequence080A5B98 *sequence;
    u32 again;
    s32 i;
    s32 result;

    sequence = &battle->sequences[battle->current];

    if (battle->flags & 1) {
        if (!func_0809FDC0(data_0200F898))
            battle->flags &= ~1;
    }
    if (battle->flags & 4) {
        if (!func_080A52D4(sequence))
            battle->flags &= ~0x24;
    }
    if (battle->flags & 2) {
        if (battle->unknown_26b8 == 0) {
            battle->flags &= ~2;
            return 1;
        }
        result = func_080B351C();
        if (result)
            return 1;
        func_080B4238(battle->unknown_26b8);
        battle->flags &= ~2;
        battle->unknown_26b8 = (void *)result;
        return 1;
    }
    if ((battle->flags & 8) && battle->task) {
        if (!func_080D3878(battle->task)) {
            if (!IsFieldResource(sequence->resource))
                return 1;
            func_0808F7F8();
            return 1;
        }
        func_080D3864(battle->task);
        battle->task = 0;
    }

    if (!(battle->flags & 7)) {
        if (battle->flags & 0x40) {
            if (sequence->resource != 0 && sequence->resource != 223) {
                battle->flags &= ~0x40;
                for (i = 0; i < sequence->count; i++) {
                    if (func_080A8858(&sequence->entries[i], 3))
                        sequence->entries[i].object->flags |= 0x10;
                }
            } else if (!(battle->flags & 8)) {
                if (!(battle->flags & 0x400)) {
                    func_080D376C();
                    battle->flags |= 8;
                }
            } else if (func_080D37F8() && func_080D39B0() && !battle->task
                       && !func_080A5994(sequence)) {
                battle->flags &= ~0x40;
            }
        } else if (battle->flags & 0x100) {
            if (sequence->unknown_06 == 0)
                battle->flags &= ~0x100;
            else if (!func_080A5A7C(battle, sequence))
                battle->flags &= ~0x100;
        }
    }
    if (battle->flags & 0x200) {
        if (!func_08099C34(sequence->actor))
            func_08141520(236);
        if (func_08099C64(sequence->actor))
            battle->flags &= ~0x200;
    }

    for (;;) {
        again = 0;
        sequence = &battle->sequences[battle->current];
        switch (battle->machine.phase) {
        case 0:
            data_0836D4BC[0](data_03003B20, func_080CBB40(), 12);
            func_080A9270();
            battle->machine.phase = 1;
            break;
        case 1:
            func_080A9298();
            if (battle->unknown_26b8)
                battle->machine.phase = 3;
            else
                battle->machine.phase = 8;
            battle->flags &= ~0x80;
            StartSelection(&battle->selection);
            PUSH(2);
            break;
        case 2:
            if (func_080A1E2C(&battle->selection, func_08096D7C(),
                              !(battle->flags & 0x80)))
                break;
            POP();
            break;
        case 3:
            func_080B336C(battle->unknown_26b8);
            battle->machine.phase = 4;
            break;
        case 4:
            func_080B4278(battle->unknown_26b8);
            battle->machine.phase = 8;
            break;
        case 8:
            battle->machine.phase = 9;
            if (!HasEntry(sequence, 7))
                continue;
            battle->entry = 0;
            PUSH(27);
            PUSH(20);
            break;
        case 9: {
            u16 first;
            u16 second;
            u16 value;
            void *model;

            battle->machine.phase = 10;
            if (sequence->selection == 0xff)
                continue;
            func_0812EF08(sequence->actor->unit, &battle->unknown_344c,
                          &battle->unknown_344e, sequence->selection);
            value = func_08021054(battle->unknown_344c);
            model = sequence->actor->model;
            func_08021C84(model, func_08021C8C(model), value);
            battle->unknown_3448 = func_08022840(0x108);
            data_0836D4BC[0](battle->unknown_3448, sequence->actor->unit,
                             0x108);
            func_0812F194(sequence->selection, &first, &second);
            sequence->actor->unit->b4 = 1;
            sequence->actor->unit->b6 = second;
            sequence->actor->unit->b5 = first;
            sequence->actor->unit->b7 = first;
            PUSH(7);
            PUSH(5);
            PUSH(24);
            PUSH(20);
            PUSH(18);
            break;
        }
        case 10: {
            s32 mode;

            switch (sequence->kind) {
            default:
                if (sequence->resource != 0x109)
                    goto case10_rest;
                battle->machine.phase = 11;
                PUSH(26);
                PUSH(25);
                break;
            case 8:
                battle->flags |= 8;
                battle->task = func_080D3508(37, sequence, 0);
                func_0809A6C4(func_08096D7C(), 0);
                battle->machine.phase = 13;
                return 1;
            case 10:
                battle->machine.phase = 30;
                PUSH(24);
                PUSH(20);
                return 1;
            }
            break;
        case10_rest:
            if (sequence->target == 0)
                mode = 1;
            else
                mode = func_080CA7A4(sequence->target, 3);
            if (sequence->flags & 4)
                mode = 1;
            if (sequence->actor && (func_080C92F0(sequence->actor->unit, 40) & 4))
                mode = 19;
            if (sequence->resource != 0 && sequence->resource != 223) {
                battle->machine.phase = 30;
                if (!(sequence->flags & 0x208))
                    PUSH(22);
                PUSH(24);
                if (sequence->kind == 11) {
                    PUSH(29);
                    PUSH(6);
                }
                PUSH(20);
            } else if (sequence->kind == 3) {
                battle->machine.phase = 14;
                PUSH(26);
                PUSH(25);
            } else if (mode == 13 || mode == 14) {
                battle->machine.phase = 14;
                PUSH(26);
                PUSH(25);
            } else if (mode == 19) {
                battle->machine.phase = 16;
                PUSH(26);
                PUSH(25);
            } else {
                battle->machine.phase = 11;
                PUSH(26);
                PUSH(25);
            }
            switch (sequence->kind) {
            case 3 ... 7:
            case 12:
                PUSH(29);
                PUSH(20);
                PUSH(6);
                break;
            }
            break;
        }
        case 14: {
            Position080A5B98 position;
            s32 value;

            position.x = (sequence->x << 5) + 16;
            position.y = (sequence->y << 5) + 16;
            position.height = func_08099C1C(sequence->entries[0].object,
                                            sequence->x, sequence->y) << 4;
            value = (s8)func_0812EED0(sequence->actor->unit, sequence->target);
            func_080A10D4(&battle->action, sequence->actor, &position,
                          sequence->kind == 3 ? 0 : sequence->target, value,
                          sequence->kind == 2 ? 0x900 : 0x400,
                          sequence->unknown_0c, sequence->unknown_0e,
                          sequence->kind == 3, sequence->kind == 2);
            battle->machine.phase = 15;
            break;
        }
        case 15:
            if (func_080A1600(&battle->action))
                break;
            func_080A5580(sequence);
            battle->flags |= 0x164;
            if (sequence->kind == 2)
                battle->flags |= 2;
            if (battle->unknown_3370)
                battle->flags |= 1;
            battle->machine.phase = 13;
            break;
        case 16: {
            u16 target = sequence->target;
            Action080A5B98 *action = &battle->action;
            Actor080A5B98 *actor = sequence->actor;

            g_callbacks_0836D4B8[0](action, sizeof(*action));
            action->actor = actor;
            action->span = sequence->span;
            action->target = target;
            action->unknown_14 = 0;
            battle->machine.phase = 17;
            break;
        }
        case 17:
            if (func_080A1A14(&battle->action))
                break;
            func_080A5580(sequence);
            battle->flags |= 0x164;
            if (sequence->kind == 2)
                battle->flags |= 2;
            if (battle->action.result)
                battle->flags |= 1;
            battle->machine.phase = 13;
            break;
        case 11:
            if (sequence->kind == 12) {
                func_080A5580(sequence);
                battle->flags |= 0x164;
                again = 1;
                battle->machine.phase = 13;
                break;
            }
            if (sequence->flags & 0x40)
                sequence->actor->flags |= 2;
            else
                data_0836D4BC[0](data_03003B20, func_080CBB40(), 12);
            func_0809A68C(sequence->actor, 1);
            {
                Actor080A5B98 *actor = sequence->actor;

                actor->flags &= ~2;
                if (sequence->resource == 0x109) {
                    func_0809836C(actor, 7, sequence->unknown_08,
                                  sequence->target);
                    battle->flags |= 0x200;
                    battle->machine.phase = 13;
                } else {
                    Actor080A5B98 *mover = actor;
                    s32 height = (s8)(mover->height >> 4);
                    s32 rise = func_0801CC18(sequence->x, sequence->y) - height;
                    s32 distance = rise;
                    u8 animation;

                    if (rise < 0)
                        distance = -rise;
                    animation = 7;
                    if (distance > 1) {
                        animation = 8;
                        if (rise > 0)
                            animation = 6;
                    }
                    func_0809836C(mover, animation, sequence->unknown_08,
                                  sequence->target);
                    battle->machine.phase = 12;
                }
            }
            if (!(sequence->flags & 4))
                break;
            func_0809A570(sequence->actor, 0, 0x100);
            battle->machine.phase = 34;
            break;
        case 12:
            if (func_08099C34(sequence->actor))
                break;
            if (sequence->count)
                func_080A5580(sequence);
            battle->flags |= 0x124;
            if (HasFlaggedEntry(sequence))
                battle->flags |= 0x440;
            if (sequence->flags & 0x1000)
                battle->flags |= 0x440;
            if (sequence->kind == 2)
                battle->flags |= 2;
            again = 1;
            battle->machine.phase = 13;
            break;
        case 13: {
            {
                Actor080A5B98 *actor = sequence->actor;

                if (actor) {
                    if (battle->flags & 0x400) {
                        if (!func_08099C64(actor))
                            break;
                        func_0809A09C(sequence->actor);
                        battle->flags &= ~0x400;
                    }
                } else {
                    battle->flags &= ~0x400;
                }
                if (battle->flags & 0x366)
                    break;
                if (sequence->flags & 2) {
                    battle->machine.phase = 34;
                    break;
                }
                if (sequence->flags & 1) {
                    battle->machine.phase = 34;
                    continue;
                }
                if (HasMovingTarget(sequence))
                    break;
                if (battle->count <= battle->current + 1 && func_080A9448())
                    break;
                battle->machine.phase = 34;
                break;
            }
        }
        case 30: {
            s32 effect;

            switch (sequence->kind) {
            default:
                effect = func_080CCD50(sequence->resource, 32);
                break;
            case 10:
                sequence->resource = 5;
                effect = 6;
                break;
            case 11:
                switch (sequence->resource) {
                case 7:
                case 34:
                case 42:
                    effect = func_080CCD50(sequence->resource, 32);
                    battle->task = func_080D3508(effect, sequence, 0);
                    battle->flags |= 0x48;
                    battle->machine.phase = 13;
                    return 1;
                case 234:
                    battle->flags |= 0x48;
                    effect = 0x15f;
                    battle->task = func_080D3508(effect, 0,
                                                 (u32)sequence->entries[0].object);
                    battle->machine.phase = 13;
                    return 1;
                case 72:
                    battle->flags |= 0x48;
                    effect = 0x160;
                    battle->task = func_080D3508(effect, 0,
                                                 (u32)sequence->entries[0].object);
                    battle->machine.phase = 13;
                    return 1;
                default:
                    battle->flags |= 0x48;
                    effect = 0x15f;
                    battle->task = func_080D3508(effect, 0,
                                                 (u32)sequence->entries[0].object);
                    battle->machine.phase = 13;
                    return 1;
                }
            }
            func_0809A6C4(func_08096D7C(), 0);
            battle->flags |= 0x48;
            if (sequence->flags & 0x2000)
                battle->task = func_080D3508(func_080CCD50(233, 32), sequence,
                                             effect);
            else if (sequence->flags & 0x4000)
                battle->task = func_080D3508(func_080CCD50(0x149, 32),
                                             sequence, effect);
            else
                battle->task = func_080D3508(effect, sequence, 0);
            battle->machine.phase = 13;
            break;
        }
        case 5:
        case 6: {
            Actor080A5B98 *actor = sequence->actor;

            func_08096F3C(actor->x, actor->height, actor->y);
            battle->machine.phase = 31;
            break;
        }
        case 7:
            battle->task = func_080D3508(0x166, sequence,
                                         (u32)&battle->unknown_344c);
            battle->flags |= 8;
            battle->machine.phase = 23;
            break;
        case 22:
            if (battle->task)
                break;
            func_0809A6C4(func_08096D7C(), 0);
            sequence->actor->direction = sequence->unknown_08;
            if (sequence->flags & 0x2000)
                battle->task = func_080D3508(0x159, sequence,
                                             func_080CCD50(233, 32));
            else if (sequence->flags & 0x4000)
                battle->task = func_080D3508(0x159, sequence,
                                             func_080CCD50(0x149, 32));
            else
                battle->task = func_080D3508(0x159, sequence,
                                             func_080CCD50(sequence->resource, 32));
            battle->flags |= 8;
            battle->machine.phase = 23;
            break;
        case 23:
            if (battle->task)
                break;
            POP();
            break;
        case 20:
            if (!(battle->flags & 8)) {
                battle->flags |= 8;
                func_080D376C();
                battle->machine.phase = 21;
            } else
                POP();
            break;
        case 21:
            if (!func_080D37F8())
                break;
            if (!func_080D39B0())
                break;
            POP();
            break;
        case 24:
            if (func_080BD130(0))
                break;
            if (!(battle->flags & 0x10)) {
                battle->flags |= 0x10;
                func_0809A6C4(func_08096D7C(), 0);
                battle->task = func_080D3508(0x156, 0, 1);
            }
            POP();
            break;
        case 25:
            if (func_080BD130(1))
                break;
            if (!(battle->flags & 0x10)) {
                POP();
                break;
            }
            battle->flags &= ~0x10;
            func_0809A6C4(func_08096D7C(), 0);
            battle->task = func_080D3508(0x157, 0, 1);
            POP();
            break;
        case 26:
            if (battle->flags & 8) {
                battle->flags &= ~8;
                func_080D37AC();
                break;
            }
            if (!func_080D37C4())
                break;
            POP();
            break;
        case 31:
            if (func_08096F7C())
                break;
            POP();
            break;
        case 27:
            for (; battle->entry < sequence->count; battle->entry++) {
                if (func_080A8858(&sequence->entries[battle->entry], 7))
                    break;
            }
            if (battle->entry >= sequence->count) {
                battle->entry = 0;
                if (battle->current == 0) {
                    Actor080A5B98 *actor = sequence->actor;

                    func_08096F3C(actor->x, actor->height, actor->y);
                }
                battle->machine.phase = 31;
                break;
            }
            {
                Actor080A5B98 *object = sequence->entries[battle->entry].object;

                func_08096F3C(object->x, object->height, object->y);
            }
            PUSH(28);
            PUSH(20);
            PUSH(31);
            break;
        case 28:
            battle->flags |= 8;
            battle->task = func_080D3508(0x161, 0,
                                         (u32)sequence->entries[battle->entry].object);
            battle->entry++;
            POP();
            break;
        case 29:
            battle->flags |= 8;
            battle->task = func_080D3508(0x161, 0, (u32)sequence->actor);
            POP();
            break;
        case 18:
            battle->unknown_3440 = func_08021854(
                func_08099C30(func_08096D7C()), 0);
            battle->machine.phase = 19;
            break;
        case 19: {
            s32 busy = func_0802192C(battle->unknown_3440, 1);

            if (busy)
                break;
            func_0802200C(battle->unknown_3440);
            battle->unknown_3440 = (void *)busy;
            POP();
            break;
        }
        case 33:
            data_0836D4BC[0](sequence->actor->unit, battle->unknown_3448, 0x108);
            func_08022854(battle->unknown_3448);
            battle->unknown_3448 = 0;
            battle->task = func_080D3508(0x167, sequence, 0);
            battle->flags |= 8;
            battle->machine.phase = 23;
            break;
        case 32: {
            u16 value;
            void *model;

            func_0809801C(sequence->actor);
            value = func_08021054(sequence->actor->unknown_34);
            model = sequence->actor->model;
            func_08021C84(model, func_08021C8C(model), value);
            battle->machine.phase = 18;
            break;
        }
        case 34:
            battle->machine.phase = 35;
            if (sequence->selection != 0xff) {
                PUSH(32);
                PUSH(33);
                PUSH(5);
                break;
            }
            /* fall through */
        case 35:
            if (battle->count <= battle->current + 1) {
                func_080A929C();
                ResetSequences(battle);
                battle->machine.phase = 36;
                battle->flags |= 0x80;
                StartSelection(&battle->selection);
                PUSH(2);
                PUSH(26);
                PUSH(25);
            } else {
                battle->current++;
                battle->machine.phase = 8;
            }
            break;
        case 36:
            func_0809A6C4(func_08096D7C(), 0);
            func_0809A6EC(func_08096D7C());
            return 0;
        }
        if (!again)
            break;
    }
    return 1;
}
#define CHECK(n, c) typedef char check_##n[(c) ? 1 : -1]
#define OFF(t, m) ((u32)&((t *)0)->m)
CHECK(a, OFF(Battle080A5B98, machine) == 0x3450);
CHECK(b, OFF(Battle080A5B98, stack) == 0x3454);
CHECK(c, OFF(Battle080A5B98, unknown_3440) == 0x3440);
CHECK(d, OFF(Battle080A5B98, unknown_3448) == 0x3448);
CHECK(e, OFF(Battle080A5B98, selection) == 0x33c4);
CHECK(f, OFF(Battle080A5B98, unknown_3370) == 0x3370);
CHECK(g, OFF(Battle080A5B98, action) == 0x298c);
CHECK(h, OFF(Battle080A5B98, task) == 0x26c4);
CHECK(i, OFF(Battle080A5B98, flags) == 0x26c0);
CHECK(j, OFF(Sequence080A5B98, count) == 0x2c0);
CHECK(k, OFF(Sequence080A5B98, selection) == 0x1c);
CHECK(l, OFF(Actor080A5B98, model) == 0x44);
CHECK(m, OFF(Actor080A5B98, flags) == 0x30);
CHECK(n, OFF(Action080A5B98, unknown_14) == 0x14);
CHECK(o, OFF(Battle080A5B98, unknown_344c) == 0x344c);
