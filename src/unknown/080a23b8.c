/* 0x080A23B8 - 5,056 bytes (code and literals; the next function starts at
 * 0x080A3778). BattleCoreFlow_000A23B8: resolves one action record against
 * its target rows. Kind 12 records only adjust the first target's HP.
 * Ordinary actions (action 0 or 223) roll the hit chance, compute the
 * amount (halved for action 223), optionally displace the target and record
 * the amount as damage or drain; other actions run up to three effect passes
 * per row through the routines at 0x0812F328..0x0813388C and record each
 * pass by its result type (1 damage, 2 drain, 3 damage and drain split,
 * 4 MP loss, 6 an extra value, 8 HP reset to the base value). Returns 1 when
 * an effect pass reported status bit 0x200, else 0.
 *
 * Shapes the pinned compiler needs (each measured with tools/quick_match.py):
 * - the row loop writes rec->rows[i].field throughout (no row pointer);
 * - the classification switch is in small inline helpers taking the row
 *   pointer: the inlined argument forms the (rec + i * 44) + 32 row base of
 *   the original, a macro over &rec->rows[i] gives (i * 44 + 32) + rec;
 * - case 3 reuses its split-total variable for the clamped HP
 *   (CLAMP_HP_INTO): the extra uses rank it above the pass value in global
 *   allocation, as in the original;
 * - SignedAmount() is a disclosed lever: the drain test and its mark bit
 *   read one sign-extended amount; written as (s16)amount the front end
 *   shortens both compares to the unsigned halfword;
 * - SetResolverUnits() loads both unit pointers before the two stores;
 * - the displacement deltas are u32 locals holding a byte (operand order of
 *   the sums), the 708-byte work buffer is block-scoped (the out value takes
 *   sp+32 first) and the 0x200 result bit is ORed as a comparison.
 */
#include "ffta/types.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

/* Battle unit fields used by the effect resolver. */
typedef struct BattleUnit {
    u8 unknown_00[24];
    u16 base_hp;            /* +24 */
    u8 unknown_1a[2];
    u16 hp;                 /* +28 */
    u16 max_hp;             /* +30 */
    u8 unknown_20[10];
    u16 slot_values[86];    /* +42, indexed by a signed slot */
    u16 mp;                 /* +214 */
    u8 unknown_d8[25];
    u8 hit_count;           /* +241 */
    u8 hurt_count;          /* +242 */
    u8 status_count;        /* +243 */
    u8 status_count_91;     /* +244 */
    u8 status_count_181;    /* +245 */
    s8 x;                   /* +246 */
    s8 y;                   /* +247 */
    u8 action_tag;          /* +248 */
} BattleUnit;

typedef struct BattleContext {
    BattleUnit *unit;
} BattleContext;

/* One target row of an action record (44 bytes). */
typedef struct TargetRow {
    BattleContext *ctx;     /* +0 */
    u32 motion;             /* +4 */
    u32 knockout;           /* +8 */
    u16 flags;              /* +12 */
    u16 outcome;            /* +14 */
    u32 marks;              /* +16 */
    u8 state[8];            /* +20 */
    s16 shift;              /* +28 */
    s16 damage;             /* +30 */
    s16 drain;              /* +32 */
    u16 mp_damage;          /* +34 */
    u16 extra;              /* +36 */
    u8 unknown_26[2];
    u16 slot_value;         /* +40 */
    u16 last_ability;       /* +42 */
} TargetRow;

typedef struct ActionRecord {
    BattleContext *actor;   /* +0 */
    u16 flags;              /* +4 */
    u16 mp_cost;            /* +6 */
    u8 tag;                 /* +8 */
    u8 kind;                /* +9 */
    s8 x;                   /* +10 */
    s8 y;                   /* +11 */
    u8 unknown_0c[4];
    u16 action;             /* +16 */
    u16 ability;            /* +18 */
    u8 unknown_14[12];
    TargetRow rows[15];     /* +32 */
    u8 unknown_2b4[12];
    u8 count;               /* +704 */
} ActionRecord;

typedef struct ResolverState {
    u8 unknown_00[128];
    u16 pass_values[2];     /* +128 */
    u8 slot;                /* +132 */
    u8 unknown_85;
    u16 status;             /* +134 */
} ResolverState;

typedef struct ResolverUnits {
    BattleUnit *actor;      /* +0 */
    BattleUnit *target;     /* +4 */
    u8 unknown_08[16];
    u16 slot_value;         /* +24 */
    u8 unknown_1a[12];
    u16 status;             /* +38 */
} ResolverUnits;

typedef struct ResolverScratch {
    u8 state[8];            /* +0 */
    u16 clear;              /* +8 */
    u8 unknown_0a[12];
    u16 status;             /* +22 */
} ResolverScratch;

extern ResolverState g_resolver_0200F390;
extern ResolverUnits g_resolver_units_0200F3F0;
extern ResolverScratch g_resolver_scratch_0200F400;
extern u8 g_state_02000000[];
extern void (*g_clear_0836D4B8)(void *destination, u32 size);
extern void (*g_copy_0836D4BC)(void *destination, const void *source, u32 size);

extern s16 func_08002804(void);
extern void func_08099644(BattleContext *lookup, s32 x, s32 y);
extern void func_08099BAC(BattleContext *ctx);
extern u32 func_0809A740(BattleContext *lookup);
extern u32 func_0809A77C(BattleContext *lookup);
extern u8 func_0809AA94(BattleContext *actor, BattleContext *target, u8 *x, u8 *y);
extern u32 func_0809D6BC(s8 dx, s8 dy);
extern u32 func_0809D86C(BattleContext *ctx, u8 direction, s16 shift);
extern void func_080A215C(BattleContext *actor, BattleContext *target);
extern u8 func_080A2210(BattleUnit *unit, s16 amount);
extern s32 func_080A39F8(void *work, BattleContext *actor, BattleContext *lookup,
                         BattleContext *target, s32 x, s32 y, s32 a6, u16 a7,
                         s32 a8, s32 a9, s32 coordinate, u8 nested);
extern u8 func_080A8858(TargetRow *row, s32 kind);
extern u32 func_080A8968(BattleContext *ctx);
extern s32 func_080C7EA4(BattleUnit *unit, u32 selector);
extern u8 func_080C8240(BattleUnit *unit);
extern u8 func_080C8280(BattleUnit *unit);
extern s32 func_080CA7A4(u16 ability, s32 kind);
extern void func_080CA900(u16 ability, s32 value);
extern void func_080CA9E8(u16 ability, s32 value);
extern s32 func_080CCD50(u16 action, s32 kind);
extern u8 func_080CD8CC(BattleUnit *unit);
extern s32 func_0812E0FC(BattleUnit *actor, BattleUnit *target);
extern u8 func_0812E6A4(BattleUnit *unit);
extern s16 func_0812ED98(BattleUnit *unit, u16 action);
extern u8 func_0812EF94(BattleUnit *actor, BattleUnit *target, u16 ability, u8 a3, u8 a4);
extern void func_0812F0CC(BattleUnit *unit, u16 *value);
extern s32 func_0812F0D8(BattleUnit *unit, u16 *value);
extern u8 func_0812F0E4(BattleUnit *unit, s32 x, s32 y);
extern u8 func_0812F154(BattleUnit *unit);
extern u8 func_0812F17C(BattleUnit *unit);
extern u8 func_0812F1DC(u16 chance);
extern void func_0812F2A4(u16 action, u16 ability, u8 nested);
extern void func_0812F328(u8 pass);
extern void func_0812F34C(BattleUnit *unit);
extern u8 func_0812F358(void);
extern void func_0812F39C(s32 pass);
extern u16 func_08130200(BattleUnit *actor, BattleUnit *target, s32 a2, u16 ability, u8 tag, s32 second);
extern s16 func_081302F8(BattleUnit *unit, s8 x, s8 y, s8 to_x, s8 to_y);
extern u8 func_08130654(u16 ability);
extern void func_08130688(u16 ability, u16 action, BattleUnit *unit);
extern u8 func_08130868(BattleUnit *actor, BattleUnit *target);
extern u8 func_08130FBC(void);
extern u8 func_08131024(void);
extern u8 func_08131378(void);
extern s32 func_08131B20(void);
extern void func_08131C58(BattleUnit *unit);
extern s8 func_081329EC(BattleUnit *unit);
extern void func_0813388C(void);
extern s32 func_08133988(void);
extern void func_08133BB4(BattleUnit *unit, s32 kind);
extern u8 func_08133BC4(BattleUnit *unit);
extern s32 func_08133BD4(void);
extern u16 func_08133C00(u16 action);
extern void func_08134170(BattleUnit *actor, BattleUnit *target);

/* Publishes the units the effect engine works on. */
static inline void SetResolverUnits(BattleUnit *actor, BattleUnit *target)
{
    g_resolver_units_0200F3F0.actor = actor;
    g_resolver_units_0200F3F0.target = target;
}

/* The amount as a sign-extended value (see the header). */
static inline s32 SignedAmount(u16 amount)
{
    return (s16)amount;
}

/* Counters stop at 255. */
#define SATURATING_INCREMENT(counter) { \
    u32 value = (counter); \
    if (value < 255) \
        value++; \
    (counter) = value; \
}

/* Records the classification of an amount in the row's mark bits. */
#define MARK_CASES(row) \
    case 1: \
        (row)->marks |= 0x2000; \
        if (func_0812F17C((row)->ctx->unit)) \
            (row)->marks |= 0x1000; \
        func_08099BAC((row)->ctx); \
        break; \
    case 2: \
        (row)->marks |= 0x200; \
        break; \
    case 3: \
        (row)->marks |= 0x100; \
        break;

static inline void MarkRow(TargetRow *row, u8 kind)
{
    switch (kind) {
    MARK_CASES(row)
    }
}

static inline void ClassifyDamage(TargetRow *row)
{
    switch (func_080A2210(row->ctx->unit, row->damage)) {
    MARK_CASES(row)
    }
}

static inline void ClassifyShift(TargetRow *row)
{
    switch (func_080A2210(row->ctx->unit, row->shift)) {
    MARK_CASES(row)
    }
}

/* Hit statistics: the actor's hit count, the target's hurt count and, for a
 * target that 0x080C8240 accepts, a global tally. */
#define COUNT_HIT(rec, row_expr, count_actor) { \
    if (count_actor) \
        SATURATING_INCREMENT((rec)->actor->unit->hit_count); \
    if (!func_080CD8CC((row_expr).ctx->unit)) { \
        SATURATING_INCREMENT((row_expr).ctx->unit->hurt_count); \
        if (func_080C8240((row_expr).ctx->unit)) \
            g_state_02000000[0x3C2B]++; \
    } \
}

/* Stores unit HP minus the row's drain, clamped to [0, max_hp], through NEW_HP. */
#define CLAMP_HP_INTO(row_expr, new_hp) { \
    BattleUnit *healed = (row_expr).ctx->unit; \
    new_hp = healed->hp - (row_expr).drain; \
    if (new_hp < 0) \
        new_hp = 0; \
    if (new_hp > healed->max_hp) \
        new_hp = healed->max_hp; \
    healed->hp = new_hp; \
}

#define CLAMP_HP(row_expr) { \
    s32 clamped_hp; \
    CLAMP_HP_INTO(row_expr, clamped_hp) \
}

/* MP cost bookkeeping for abilities that 0x08130654 marks. */
#define CONSUME_MP(rec, value) { \
    s32 consumed = (s16)(value); \
    if ((rec)->ability != 0 && func_08130654((rec)->ability) && \
        ((rec)->action == 0 || func_080CCD50((rec)->action, 3))) \
        (rec)->mp_cost -= consumed; \
}

/* Common end of an ordinary (action 0/223) row. */
#define FINISH_ORDINARY_ROW(rec, i) { \
    if ((rec)->rows[i].damage != 0) { \
        func_08133BB4((rec)->rows[i].ctx->unit, 21); \
        func_08130688((rec)->ability, (rec)->action, (rec)->rows[i].ctx->unit); \
    } \
    func_08131C58((rec)->rows[i].ctx->unit); \
}

u8 BattleCoreFlow_000A23B8(ActionRecord *rec, BattleContext *actor_ctx,
                           BattleContext *lookup, u8 reaction, u8 option,
                           s32 coordinate, u8 nested, u8 reflect_gate)
{
    u16 stored_value;
    u8 dest_x;
    u8 dest_y;
    s32 i;
    s32 count;
    u8 tag;
    u8 reflected;
    u8 result;
    u8 pass_bits;
    u8 reaction_default;
    u8 displace;
    u16 amount;
    s32 pass;
    s32 old_property;
    u8 old_y;
    u8 old_tag;

    reaction_default = reaction;
    if (rec->actor != NULL)
        func_08099644(lookup, rec->x, rec->y);

    reflected = 0;
    result = 0;
    count = rec->count;
    pass_bits = 0;
    g_resolver_0200F390.pass_values[0] = 0;
    g_resolver_0200F390.pass_values[1] = 0;

    if (rec->kind == 12) {
        s32 cost = func_0812ED98(actor_ctx->unit, rec->action);
        u32 hp = func_080C7EA4(rec->rows[0].ctx->unit, 21);

        hp += cost;

        if (hp > func_080C7EA4(rec->rows[0].ctx->unit, 22))
            hp = func_080C7EA4(rec->rows[0].ctx->unit, 22);
        rec->rows[0].ctx->unit->hp = hp;
        rec->rows[0].flags |= 0x82;
        rec->rows[0].drain = -cost;
        rec->action = 0;
        rec->ability = 0;
        rec->rows[0].knockout = func_080A8968(rec->rows[0].ctx);
        return 0;
    }

    displace = 0;
    if (option == 2)
        displace = 1;

    for (i = 0; i < count; i++) {
        if (rec->rows[i].flags & 0x8000)
            continue;
        if (rec->rows[i].ctx == NULL)
            continue;

        rec->actor->unit->action_tag = rec->tag;
        tag = 0;
        reaction = reaction_default;
        if (reaction) {
            BattleUnit *unit;

            tag = func_0812E6A4(rec->rows[i].ctx->unit);
            unit = rec->rows[i].ctx->unit;
            if (!func_0812F0E4(unit, unit->x, unit->y) || rec->action == 0x109)
                tag = 0;
            if (rec->rows[i].ctx == rec->actor)
                tag = 0;
            if (rec->action != 0) {
                if (tag == 7) {
                    tag = 0;
                    reaction = 0;
                }
                if (tag == 9) {
                    tag = 0;
                    reaction = 0;
                }
                if (tag == 5) {
                    tag = 0;
                    reaction = 0;
                }
            }
        }

        if (rec->action == 0 || rec->action == 223) {
            s8 chance;
            s32 critical;

            chance = func_0812EF94(rec->actor->unit, rec->rows[i].ctx->unit,
                                   rec->ability, reaction, reaction);
            if (func_080C7EA4(rec->rows[i].ctx->unit, 19) == 0)
                chance = 100;
            if (rec->kind == 3)
                chance = 100;
            if (rec->kind == 2) {
                rec->rows[i].outcome = 1;
                rec->rows[i].flags |= 0x80;
                ClassifyDamage(&rec->rows[i]);
                if (func_080A8858(&rec->rows[i], 3)) {
                    COUNT_HIT(rec, rec->rows[i], 1);
                    func_080A215C(rec->actor, rec->rows[i].ctx);
                }
                FINISH_ORDINARY_ROW(rec, i);
                continue;
            }

            amount = 0;
            if (tag == 7) {
                if (!func_0812F0D8(rec->rows[i].ctx->unit, &stored_value))
                    stored_value = 0;
                {
                    u32 work[177];

                    g_clear_0836D4B8(work, sizeof(work));
                    if (func_080A39F8(work, actor_ctx, lookup, rec->rows[i].ctx,
                                      rec->actor->unit->x, rec->actor->unit->y, 0,
                                      stored_value, 4, 0, coordinate, nested) == 1) {
                        rec->rows[i].outcome = 3;
                        rec->flags |= 0x41;
                        func_08134170(rec->actor->unit, rec->rows[i].ctx->unit);
                        continue;
                    }
                }
                chance = func_0812EF94(rec->actor->unit, rec->rows[i].ctx->unit,
                                       rec->ability, 0, 0);
                tag = 0;
            }

            if (rec->action == 0 && tag == 9) {
                if (func_080CA7A4(rec->ability, 3) == 13 ||
                    func_080CA7A4(rec->ability, 3) == 14) {
                    rec->rows[i].outcome = 4;
                    rec->flags |= 2;
                    func_08134170(rec->actor->unit, rec->rows[i].ctx->unit);
                    continue;
                }
            }

            if (func_080C8280(rec->rows[i].ctx->unit))
                chance = 100;
            if (rec->actor != NULL && chance > 0 &&
                !func_080C8240(rec->actor->unit)) {
                chance += 10;
                if (chance > 100)
                    chance = 100;
            }

            if (!func_0812F1DC(chance) && option != 2) {
                rec->rows[i].outcome = 2;
                func_08134170(rec->actor->unit, rec->rows[i].ctx->unit);
                continue;
            }

            rec->rows[i].flags |= 0x80;
            rec->rows[i].outcome = 1;
            switch (rec->kind) {
            case 4:
                tag = 8;
                break;
            case 6:
                tag = 10;
                break;
            default:
                switch (tag) {
                case 4:
                case 10:
                    tag = 0;
                    break;
                }
                break;
            }

            critical = func_0812E0FC(rec->actor->unit, rec->rows[i].ctx->unit);
            amount = func_08130200(rec->actor->unit, rec->rows[i].ctx->unit, 0,
                                   rec->ability, tag, 0);
            if (rec->action == 223) {
                s32 size = (s16)amount;

                if (size < 0)
                    size = -size;
                if (size > 1)
                    amount = (s16)amount >> 1;
            }
            if (func_0812F1DC(critical) && (s16)amount > 0) {
                amount = func_08130200(rec->actor->unit, rec->rows[i].ctx->unit, 0,
                                       rec->ability, tag, 1);
                if (rec->action == 223) {
                    s32 size = (s16)amount;

                    if (size < 0)
                        size = -size;
                    if (size > 1)
                        amount = (s16)amount >> 1;
                }
                displace = 1;
                if (option == 2)
                    option = 1;
            }

            if (displace) {
                u8 moved = func_0809AA94(rec->actor, rec->rows[i].ctx, &dest_x, &dest_y);

                if (option != 2)
                    rec->rows[i].flags |= 0x20;
                if (moved && option != 0) {
                    BattleUnit *unit = rec->rows[i].ctx->unit;
                    u32 dx = (u8)(dest_x - unit->x);
                    u32 dy = (u8)(dest_y - unit->y);
                    BattleContext *ctx;
                    u8 direction;

                    rec->rows[i].shift = func_081302F8(unit, unit->x, unit->y,
                                                       unit->x + dx, unit->y + dy);
                    ctx = rec->rows[i].ctx;
                    direction = func_0809D6BC(dx, dy);
                    rec->rows[i].motion = func_0809D86C(ctx, direction,
                                                        rec->rows[i].shift);
                    rec->rows[i].ctx->unit->x += dx;
                    rec->rows[i].ctx->unit->y += dy;
                    rec->rows[i].flags |= 0x400;
                    rec->flags |= 0x100;
                }
            }

            if ((s16)amount < 0) {
                if (!func_080C8280(rec->rows[i].ctx->unit))
                    rec->rows[i].knockout = func_080A8968(rec->rows[i].ctx);
                else
                    amount = 0;
            }
            if ((s16)amount > 0 &&
                func_08130868(rec->actor->unit, rec->rows[i].ctx->unit))
                amount = 0;

            CONSUME_MP(rec, amount);

            if (tag != 13 || func_080C7EA4(rec->rows[i].ctx->unit, 21) == 0 ||
                SignedAmount(amount) < 0) {
                rec->rows[i].flags |= 1;
                rec->rows[i].damage = amount;
                if (rec->rows[i].flags & 1) {
                    ClassifyDamage(&rec->rows[i]);
                    if (func_080A8858(&rec->rows[i], 3)) {
                        COUNT_HIT(rec, rec->rows[i], 1);
                        func_080A215C(rec->actor, rec->rows[i].ctx);
                    }
                }
            } else {
                rec->rows[i].flags |= 2;
                rec->rows[i].drain = amount;
                CLAMP_HP(rec->rows[i]);
                if (SignedAmount(amount) != 0)
                    rec->rows[i].marks |= 0x80;
            }
            if (rec->rows[i].flags & 0x400) {
                ClassifyShift(&rec->rows[i]);
                if (func_080A8858(&rec->rows[i], 3)) {
                    COUNT_HIT(rec, rec->rows[i], 1);
                    func_080A215C(rec->actor, rec->rows[i].ctx);
                }
            }
            FINISH_ORDINARY_ROW(rec, i);
            continue;
        }

        if (func_080CCD50(rec->action, 18) && reflect_gate == 1 &&
            func_0812F154(rec->rows[i].ctx->unit)) {
            rec->rows[i].outcome = 5;
            reflected = 1;
            rec->rows[i].flags |= 0x8000;
            func_08134170(rec->actor->unit, rec->rows[i].ctx->unit);
            continue;
        }
        if (reflected) {
            rec->rows[i].flags |= 0x200;
            continue;
        }

        func_0812F2A4(rec->action, rec->ability, nested);
        if (func_080C8240(rec->actor->unit))
            g_resolver_0200F390.slot = func_0809A740(lookup);
        else
            g_resolver_0200F390.slot = func_0809A77C(lookup);
        if (func_08133BC4(rec->actor->unit)) {
            u16 item = func_08133C00(rec->action);

            if (item != 0)
                func_080CA9E8(item, 1);
        }
        if (func_080CCD50(rec->action, 27) && func_08133BC4(rec->actor->unit))
            func_080CA9E8(rec->ability, 1);
        func_0812F34C(0);

        for (pass = 0; pass < 3; pass++) {
            TargetRow *row = &rec->rows[i];
            s32 value;
            u8 type;

            SetResolverUnits(rec->actor->unit, row->ctx->unit);
            func_0812F328(pass);

            if (rec->kind != 11) {
                s32 status;

                if (func_08131024() == 6) {
                    if (rec->actor != row->ctx)
                        continue;
                } else if (row->flags & 0x40) {
                    if ((pass_bits >> pass) & 1)
                        func_0812F39C(pass);
                    continue;
                }
                if (!func_08130FBC())
                    continue;

                row->flags |= 0x8000;
                if (func_080CCD50(rec->action, 27)) {
                    if (func_080C8240(rec->actor->unit) == func_080C8240(row->ctx->unit))
                        tag = 0;
                    if (tag == 4) {
                        row->outcome = 6;
                        if (func_08133BC4(row->ctx->unit))
                            func_080CA900(rec->ability, 1);
                        row->last_ability = rec->ability;
                        break;
                    }
                }

                status = func_08131378();
                if (rec->actor != NULL && status > 0 && !func_080C8240(rec->actor->unit)) {
                    status += 10;
                    if (status > 100)
                        status = 100;
                }
                if (!func_0812F1DC(status)) {
                    switch (func_08133BD4()) {
                    case 49: {
                        s8 slot = func_081329EC(row->ctx->unit);

                        if (slot < 0)
                            continue;
                        row->slot_value = row->ctx->unit->slot_values[slot];
                        break;
                    }
                    case 65:
                    case 66:
                        func_0812F0CC(row->ctx->unit, &stored_value);
                        row->slot_value = stored_value;
                        break;
                    }
                    continue;
                }
            }

            pass_bits |= 1 << pass;
            func_0812F34C(row->ctx->unit);
            value = func_08131B20();
            if (pass <= 1)
                g_resolver_0200F390.pass_values[pass] = value;
            type = func_0812F358();
            old_property = func_080C7EA4(row->ctx->unit, 19);
            if (type == 1)
                CONSUME_MP(rec, value);
            if (reaction && !(row->flags & 0x40) && !func_080CCD50(rec->action, 17) &&
                tag == 13 && type == 1 && func_080C7EA4(row->ctx->unit, 21) != 0 &&
                value >= 0) {
                type = 2;
                if (value != 0)
                    row->marks |= 0x80;
            }

            switch (type) {
            case 1:
                row->flags |= 1;
                row->damage = value;
                ClassifyDamage(row);
                if (func_080A8858(row, 3))
                    COUNT_HIT(rec, *row, !(row->flags & 0x40));
                break;
            case 2:
                row->flags |= 2;
                row->drain = value;
                CLAMP_HP(*row);
                break;
            case 3: {
                s32 total = value;
                s32 first = 0;

                if (value != 0) {
                    if (value <= 1)
                        total = 2;
                    first = func_08002804() % total;
                    if (first <= 1)
                        first = 1;
                }
                row->flags |= 3;
                row->damage = first;
                row->drain = total - first;
                ClassifyDamage(row);
                if (func_080A8858(row, 3))
                    COUNT_HIT(rec, *row, !(row->flags & 0x40));
                /* The split total's variable is reused for the new HP. */
                CLAMP_HP_INTO(*row, total);
                break;
            }
            case 8: {
                u16 base_hp = row->ctx->unit->base_hp;
                u8 kind = func_080A2210(row->ctx->unit,
                                        (s16)(base_hp - row->ctx->unit->hp));

                row->ctx->unit->hp = base_hp;
                if (row->ctx->unit->hp > row->ctx->unit->max_hp)
                    row->ctx->unit->hp = row->ctx->unit->max_hp;
                MarkRow(row, kind);
                break;
            }
            case 4: {
                s32 mp;

                row->flags |= 4;
                mp = row->ctx->unit->mp - value;
                if (mp < 0)
                    mp = 0;
                row->ctx->unit->mp = mp;
                row->mp_damage = value;
                break;
            }
            case 6:
                if (value == 0)
                    continue;
                row->flags |= 8;
                row->extra = value;
                break;
            }

            if (func_08133988() > 0)
                row->marks |= 0x400;
            old_tag = func_0812F17C(row->ctx->unit);
            {
                u8 old_x = row->ctx->unit->x;

                old_y = row->ctx->unit->y;
                g_copy_0836D4BC(&g_resolver_scratch_0200F400, row->state, 8);
                g_resolver_scratch_0200F400.clear = 0;
                func_0813388C();
                g_copy_0836D4BC(row->state, &g_resolver_scratch_0200F400, 8);
                if (!(g_resolver_scratch_0200F400.status & 0x100)) {
                    row->flags |= 0x80;
                    func_0812F39C(pass);
                }
                result |= (g_resolver_scratch_0200F400.status & 0x200) != 0;
                if (g_resolver_units_0200F3F0.slot_value != 0) {
                    row->flags |= 0x1000;
                    row->last_ability = g_resolver_units_0200F3F0.slot_value;
                    row->slot_value = g_resolver_units_0200F3F0.slot_value;
                }
                if (g_resolver_units_0200F3F0.status & 8) {
                    u32 direction;
                    u8 new_x;
                    u8 new_y;

                    row->flags |= 0x400;
                    rec->flags |= 0x100;
                    {
                        BattleUnit *unit = row->ctx->unit;

                        row->shift = func_081302F8(unit, old_x, old_y, unit->x, unit->y);
                    }
                    direction = func_0809D6BC(row->ctx->unit->x - old_x,
                                              row->ctx->unit->y - old_y);
                    new_x = row->ctx->unit->x;
                    new_y = row->ctx->unit->y;
                    row->ctx->unit->x = old_x;
                    row->ctx->unit->y = old_y;
                    row->motion = func_0809D86C(row->ctx, direction, row->shift);
                    row->ctx->unit->x = new_x;
                    row->ctx->unit->y = new_y;
                    ClassifyShift(row);
                    if (func_080A8858(row, 3))
                        COUNT_HIT(rec, *row, 1);
                }
            }
            if (g_resolver_0200F390.status & 0x20)
                row->marks |= 0x4000;
            if (g_resolver_0200F390.status & 0x40) {
                row->marks |= 0x800;
                switch (rec->action) {
                case 91:
                    SATURATING_INCREMENT(row->ctx->unit->status_count_91);
                    break;
                case 181:
                    SATURATING_INCREMENT(row->ctx->unit->status_count_181);
                    break;
                default:
                    SATURATING_INCREMENT(row->ctx->unit->status_count);
                    break;
                }
            } else if (old_property != func_080C7EA4(row->ctx->unit, 19) &&
                       func_080C7EA4(row->ctx->unit, 19) == 0) {
                row->marks |= 0x2000;
                if (old_tag)
                    row->marks |= 0x1000;
                func_08099BAC(row->ctx);
            }
        }

        if (func_080A8858(&rec->rows[i], 3))
            func_080A215C(rec->actor, rec->rows[i].ctx);
        if (!(rec->rows[i].flags & 0x80))
            func_08134170(rec->actor->unit, rec->rows[i].ctx->unit);
    }
    return result;
}
