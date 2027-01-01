/* BattleCallbackProducer_000B351C: a fourteen-state battle presentation
 * sequence (record fades, blend registers at 0x03000940, motion counters,
 * the selector-driven callback in 0x148C): [0x080B351C, 0x080B41CC), 3,248
 * bytes.  Plain C.
 *
 * Disclosed levers (shape choices that the output depends on):
 * - Zero(v) = (u16)v >> 16, which only combine folds: the record count is
 *   read as context + (0x1536 | Zero(index)) so it is reloaded at each loop
 *   test, and the state-0/1 clear-mask arguments are Zero(index).
 * - The state 2/11/12 record loops are do/while loops (loop notes, so refs
 *   inside count with loop depth: the stack zero outranks the active cell);
 *   the state 0/1/9 loops are goto loops.
 * - The state half (0x157C) and the flag half (0x153C) are written as u32:16
 *   bitfields; node heights and coordinates (+8/+10/+12) through struct
 *   PackedCoordinates bitfields.
 * - State 1: the fourth blend store takes a u8 local set to 0 before the
 *   fade test; state 7: the clear callback's size is a u32 local set to 396
 *   at the top of the state.  Both locals are spilled constants that reload
 *   materializes at the use.
 * - Block-local reads instead of reused variables; the state-4/10 coordinate
 *   bytes as direct (s8) arguments; the 0x3E/0x42 copies through a local.
 * Lanes 13, 38, 40, 41 (docs/near-miss-triage.md). */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

/* Selected upstream control_flags.h retains its original source attribution.
 * This body is reconstructed from complete original B351C..B41CC operations. */

typedef struct Object0809836C Object0809836C;
extern void RetailCall_0809836c(Object0809836C *, u16, s8, u16);
extern s32 RetailCall_08099c1c(u32, s32, s32);
extern u32 RetailCall_08099c64(u32);
extern u32 RetailCall_0809a530(u32, u32);
extern u32 RetailCall_0809a570(u32, u32, u32);
extern u32 RetailCall_0809a6c4(u32, u32);
extern void RetailCall_080a8390(s32, s32, s8 *, s8 *);
extern u32 RetailCall_080a92e4(s32, s32, s32, s32, u32);
extern u32 RetailCall_080ca7a4(u32, u32);
extern u32 RetailCall_080d3508(u32, u32, u32);
extern u32 RetailCall_080d376c(void);
extern u32 RetailCall_080d37ac(void);
extern u32 RetailCall_080d37c4(void);
extern u32 RetailCall_080d37f8(void);
extern u32 RetailCall_080d3864(u32);
extern u32 RetailCall_080d3878(u32);
extern u32 RetailCall_080e2bdc(u32);
extern u32 RetailCall_0812f0d8(u32, u32);
extern u32 RetailCall_08141520(u32);
typedef void (*ClearCallback)(u8 *, u32);
typedef u32 (*BattleRecordCallback)(u32, u32, u32, u32, u32, u32);
extern ClearCallback data_0836D4B8;
extern BattleRecordCallback data_08394034;
extern u32 RetailCall_0814168c(u32);

struct PendingHandleFlagWord { u32 flags; };
extern void RetailCall_08021de4(struct PendingHandleFlagWord *, u16, u16);
extern u32 RetailCall_0809a548(u32, u32, u32);
extern u32 RetailCall_080a83a4(u32, u32, u32, s32, s32);
extern u32 RetailCall_080a9940(u32);
extern u32 RetailCall_080a9d18(u32);
extern u32 RetailCall_080b2f20(u32);
extern u32 RetailCall_080bd130(u32);
extern u32 RetailCall_0814168c(u32);




/* The retail bridge at 0x08142254 branches through the ROM callback word. */

#define CONTEXT_BYTE(offset) (*(u8 *)((u32)context + (u32)(offset)))
#define CONTEXT_HALF(offset) (*(u16 *)((u32)context + (u32)(offset)))
#define CONTEXT_WORD(offset) (*(u32 *)((u32)context + (u32)(offset)))
#define WORD_AT(address) (*(u32 *)(u32)(address))
#define HALF_AT(address) (*(u16 *)(u32)(address))
#define BYTE_AT(address) (*(u8 *)(u32)(address))

/* The four independent 8-byte descriptors are passed as two words to A83A4.
 * Native RMW stores preserve their other halfword. The upper half of word1 is
 * unspecified and ignored by 9FDC0; it is not given an invented initializer. */
struct PackedCoordinates { s32 x : 16; s32 height : 16; s32 z : 16; };
/* Adjacent physical arrays:13 actor words at14E8,13 texture halfwords at151C,
 * then count at1536. No capacity or initialization is added. */
struct RecordList { u32 records[13]; u16 textures[13]; u16 count; };
/* Retail addresses these three actual adjacent words through offsets0/4/8. */
struct MotionCounters { u32 step; u32 value; s32 limit; };
typedef char motion_counter_size[sizeof(struct MotionCounters) == 12 ? 1 : -1];
typedef char list_count_offset[(u32)&((struct RecordList *)0)->count == 0x4e ? 1 : -1];
#define RECORD_LIST ((struct RecordList *)(context + 0x14e8))

typedef char packed_size[sizeof(struct PackedCoordinates) == 8 ? 1 : -1];

extern u32 func_080AB674(u8 *);
extern u32 func_080ABBD8(u8 *);
extern u32 func_080AC05C(u8 *);
extern u32 func_080ACC24(u8 *);
extern u32 func_080AD168(u8 *);
extern u32 func_080AD66C(u8 *);
extern u32 func_080AE7D8(u8 *);
extern u32 func_080AF230(u8 *);
extern u32 func_080AFF70(u8 *);
extern u32 func_080B0510(u8 *);
extern u32 func_080B0E78(u8 *);
extern u32 func_080B18C0(u8 *);
extern u32 func_080B264C(u8 *);

/* Zero(v) is 0 for any value, but only combine sees that (lane 38). The
 * original reloads the count address (0x1536) and the zero clear mask at each
 * use; with plain constants cse and loop.c keep them in callee-saved
 * registers across the loops, one more than the original saves (r8-sl
 * instead of r8-r9). Disclosed lever. */
static inline u32 Zero(s32 value)
{
    return (u16)value >> 16;
}
#define RECORD_COUNT_OFFSET 0x1536
typedef char record_count_offset[0x14e8 + 0x4e == RECORD_COUNT_OFFSET ? 1 : -1];
/* RECORD_LIST->count, addressed as context + (0x1536 | Zero(v)). */
#define RECORD_COUNT_AT(v) (*(u16 *)(context + (RECORD_COUNT_OFFSET | Zero(v))))

/* The state half (0x157c) and the flag half (0x153c) are written as 16-bit
 * bitfields. The bitfield store leaves a zero (its mask) that cse reuses for a
 * later zero in the same block, as the original does in states 9 and 11. */
struct HalfField { u32 value : 16; };
#define CONTEXT_FIELD16(offset) (((struct HalfField *)(context + (offset)))->value)

u32 BattleCallbackProducer_000B351C(u8 *context)
{
    u32 state;
    u32 captured_action;
    s8 turn_a, turn_b;
    struct PackedCoordinates descriptor4, descriptor5, descriptor6, descriptor10;

    /* The entry toggles bit one before polling the retained action object. */
    CONTEXT_HALF(0x153c) = (u16)(CONTEXT_HALF(0x153c) ^ 2u);
    {
        u32 node_address = CONTEXT_WORD(0x14dc);
        if (node_address != 0 &&
            (u8)RetailCall_080d3878(node_address) != 0) {
            node_address = CONTEXT_WORD(0x14dc);
            RetailCall_080d3864(node_address);
            CONTEXT_WORD(0x14dc) = 0;
        }
    }

    captured_action = RetailCall_080a9940((u32)context);
    RetailCall_080a9d18((u32)context);
    state = CONTEXT_HALF(0x157c);
    if (state > 13u)
        goto pending_return;

    switch (state) {
    case 0: {
        s32 index;
        u32 helper_address;
        u8 *node;
        u16 *count_cell;
        if ((u8)RetailCall_080bd130(0) != 0)
            goto pending_return;
        index = 0;
        /* Retail carries this real count-cell address into the initial jump,
         * then replaces it after each helper call. */
        count_cell = &RECORD_LIST->count;
        goto test_state0_records;
    visit_state0_record: {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            u32 clear_mask;
            /* These are the two independent addresses in the retail body:
             * form the table base before adding the actual byte index. */
            
            record_table_base = context + 0x14e8;
            
            node = (u8 *)*(u32 *)(record_table_base + record_byte_offset);
            helper_address = *(u32 *)(node + 68);
            clear_mask = Zero(index);
            /* The original prepares this real clear-mask argument before
             * building the two-instruction 256 set-mask value. */
            
            RetailCall_08021de4((struct PendingHandleFlagWord *)helper_address,
                               (u16)clear_mask, 256);
            ++index;
            /* Keep the actual retained context at the original post-call
             * address phase; the following limit is freshly addressed. */
            
            count_cell = &RECORD_LIST->count;
            }
    test_state0_records:
        if (index < *count_cell)
            goto visit_state0_record;
        CONTEXT_FIELD16(0x157c) = 1;
        goto pending_return;

    }

    case 1: {
        s32 index;
        u32 active_node_address;
        u8 *node;
        u32 *source_record_cell;
        /* Set before the fade test: not a constant cse sees at the store, so
         * the store does not reuse the first bitfield store's zero mask. */
        u8 alpha_off = 0;
        {
        s32 next_fade_frame = CONTEXT_BYTE(0x1540) + 1u;
        CONTEXT_BYTE(0x1540) = (u8)next_fade_frame;
        if ((u8)next_fade_frame <= 16u) {
            if ((u8)RetailCall_0814168c(1) != 0)
                goto pending_return;
            if ((u8)RetailCall_0814168c(2) != 0)
                goto pending_return;
            if ((u8)RetailCall_0814168c(3) != 0)
                goto pending_return;
        }
        }
        RetailCall_0809a570(CONTEXT_WORD(0x1420), 0, 0x8000);
        source_record_cell = &CONTEXT_WORD(0x141c);
        RetailCall_0809a6c4(*(u32 *)(*source_record_cell + 128), 0);
        RetailCall_0809a548(*(u32 *)(*source_record_cell + 128), 0, 0x10006);

        active_node_address = CONTEXT_WORD(0x1420);
        node = (u8 *)active_node_address;
        *(u32 *)(node + 48) &= 0xfffefffbu;
        g_control_flags_03000940.bldcnt_lo = 64;
        g_control_flags_03000940.bldcnt_hi = 63;
        g_control_flags_03000940.bldalpha_lo = 15;
        g_control_flags_03000940.bldalpha_hi = alpha_off;
        index = 0;
        if (index < RECORD_COUNT_AT(index)) {
            BattleRecordCallback *callback_cell = &data_08394034;
            /* Original keeps the callback-slot address across both calls,
             * while re-forming the count address after each iteration. */
            
        visit_state1_record: {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            u32 *candidate_cell;
            struct PendingHandleFlagWord *flag_handle;
            u32 clear_mask;
            u32 active_address;
            u8 *candidate;
            
            record_table_base = context + 0x14e8;
            
            candidate_cell = (u32 *)(record_table_base + record_byte_offset);
            flag_handle = (struct PendingHandleFlagWord *)
                *(u32 *)(*candidate_cell + 68);
            clear_mask = Zero(index);
            
            RetailCall_08021de4(flag_handle, (u16)clear_mask, 256);
            active_address = CONTEXT_WORD(0x1420);
            candidate = (u8 *)*candidate_cell;
            if (active_address != (u32)candidate) {
                u32 callback_argument = *(u32 *)(candidate + 84);
                (*callback_cell)(callback_argument, 1, 0, 0, 0, 0);
            }
            ++index;
            
            }
            if (index < RECORD_COUNT_AT(index))
                goto visit_state1_record;
        }
        CONTEXT_BYTE(0x1540) = 0;
        RetailCall_08141520(0x101);
        CONTEXT_FIELD16(0x157c) = 2;
        goto pending_return;

    }

    case 2: {
        s32 index;
        u32 node_address, helper_address;
        u8 *node;
        {
            /* Its own variable: sharing `index` put the loop counter in r5
             * for the fade too (the original has the fade in r2). */
            u32 fade_frame = CONTEXT_BYTE(0x1540) + 1u;
            CONTEXT_BYTE(0x1540) = (u8)fade_frame;
            if ((u8)fade_frame <= 15u)
                g_control_flags_03000940.bldalpha_hi = (u8)fade_frame;
            else
                g_control_flags_03000940.bldalpha_lo = (u8)(30u - fade_frame);
        }
        if (CONTEXT_BYTE(0x1540) <= 29u)
            goto pending_return;

        helper_address = CONTEXT_WORD(0x141c);
        helper_address = *(u32 *)(helper_address + 128);
        RetailCall_0809a548(helper_address, 0, 1);
        g_control_flags_03000940.bldcnt_lo = 0;
        g_control_flags_03000940.bldcnt_hi = 0;
        g_control_flags_03000940.bldalpha_lo = 15;
        g_control_flags_03000940.bldalpha_hi = 0;
        index = 0;
        if (index < RECORD_COUNT_AT(index)) {
            u32 callback_stack_zero;
            u32 *active_cell_value = &CONTEXT_WORD(0x1420);
            BattleRecordCallback *callback_cell_value = &data_08394034;
            u32 *active_record_cell;
            BattleRecordCallback *callback_cell;
            /* Kept across the loop: the active cell in r8, the callback cell in
             * r9, the stack zero in r7. A do/while gives the loop notes, so
             * the uses inside count with loop depth and the zero outranks
             * the cell as in the original. */
            active_record_cell = active_cell_value; callback_cell = callback_cell_value; callback_stack_zero = 0;
        do {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            u32 *candidate_cell;
            u32 *active_low;
            u32 active_address, candidate_address;
            u8 *candidate;
            
            record_table_base = context + 0x14e8;
            
            candidate_cell = (u32 *)(record_table_base + record_byte_offset);
            
            /* Retail copies the actual retained field address from a high
             * register into R2 before the ordinary word read. */
            active_low = active_record_cell;
            active_address = *active_low;
            candidate_address = *candidate_cell;
            candidate = (u8 *)candidate_address;
            if (active_address != candidate_address) {
                u32 callback_argument = *(u32 *)(candidate + 84);
                /* Keep the real target as a memory function designator:
                 * agbcc loads it after storing the outgoing stack arguments. */
                (*callback_cell)(callback_argument, 0, 0, 0,
                         callback_stack_zero, callback_stack_zero);
            }
            ++index;
            /* Original freshly addresses the count after this call phase. */
            
            } while (index < RECORD_COUNT_AT(index));
        }
        node_address = CONTEXT_WORD(0x1420);
        node = (u8 *)node_address;
        *(u32 *)(node + 48) &= ~1u;
        RetailCall_080d376c();
        CONTEXT_FIELD16(0x157c) = 3;
        goto pending_return;

    }

    case 3: {
        u32 active_node_address;
        u8 *node;
        if ((u8)RetailCall_080d37f8() == 0)
            goto pending_return;
        {
            u32 node_14e0 = RetailCall_080d3508(346, 0, 0);
            CONTEXT_WORD(0x14e0) = node_14e0;
        }
        {
            u32 node_14e4 = RetailCall_080d3508(0x15b, 0, 0);
            CONTEXT_WORD(0x14e4) = node_14e4;
        }
        {
            u32 node_14dc = RetailCall_080d3508(342, 0, 1);
            CONTEXT_WORD(0x14dc) = node_14dc;
        }

        if ((CONTEXT_HALF(0x153c) & 4u) == 0) {
            struct MotionCounters *motion = (struct MotionCounters *)(context + 0x1544);
            u32 value = motion->value;
            u32 step = motion->step;
            s32 maximum;
            value += step;
            motion->value = value;
            step -= 153u;
            motion->step = step;
            maximum = motion->limit;
            if (maximum >= (s32)value && (s32)step <= 0)
                motion->value = (u32)maximum;
            {
                u8 *source_node = (u8 *)CONTEXT_WORD(0x141c);
                RetailCall_0809836c((Object0809836C *)source_node, 6, (s8)source_node[31], CONTEXT_HALF(0x153a));
            }
        }

        {
            u8 *source_node = (u8 *)CONTEXT_WORD(0x141c);
            u8 saved_direction = source_node[31];
            /* Retail 38D2 observes the source before forming the target.
             * Preserve this actual context-address phase and byte value. */
            
            CONTEXT_BYTE(0x1541) = saved_direction;
        }
        active_node_address = CONTEXT_WORD(0x1420);
        node = (u8 *)active_node_address;
        if ((*(u32 *)(node + 48) & 72u) == 64u) {
            RetailCall_0809836c((Object0809836C *)node, 1, (s8)node[31], 0);
            RetailCall_0809a530(CONTEXT_WORD(0x1420), 1);
            RetailCall_0809a570(CONTEXT_WORD(0x1420), 0, 256);
        }
        CONTEXT_FIELD16(0x157c) = 4;
        goto pending_return;

    }

    case 4: {
        u32 next_bits;
        u32 counter_bits;
        s32 next_value;
        s32 counter;
        s32 maximum;
        struct MotionCounters *motion;

        motion = (struct MotionCounters *)(context + 0x1544);
        next_bits = motion->value;
        counter_bits = motion->step;
        next_bits += counter_bits;
        motion->value = next_bits;
        counter_bits -= 153u;
        motion->step = counter_bits;
        next_value = (s32)next_bits;
        counter = (s32)counter_bits;
        maximum = motion->limit;
        if (maximum >= next_value && counter <= 0) {
            motion->value = (u32)maximum;
            goto motion_finished;
        }
        if ((CONTEXT_HALF(0x153c) & 4u) != 0) {
        motion_finished:
            CONTEXT_WORD(0x1544) = 0x00000a00;
            CONTEXT_FIELD16(0x157c) = 5;
            {
                u32 active = CONTEXT_WORD(0x1420);
                u8 *source = (u8 *)*(u32 *)active;
                CONTEXT_WORD(0x154c) = RetailCall_08099c1c(active, (s8)source[246], (s8)source[247]) << 12;
            }
            {
                u8 *active = (u8 *)CONTEXT_WORD(0x1420);
                RetailCall_0809836c((Object0809836C *)active, 5, (s8)active[31], 0);
            }
            RetailCall_0809a570(CONTEXT_WORD(0x1420), 0, 0x8000);
            RetailCall_080a8390((s8)((u8 *)CONTEXT_WORD(0x141c))[31],
                                (s8)((u8 *)CONTEXT_WORD(0x1420))[31],
                                &turn_a, &turn_b);
            if (turn_a != 0)
                RetailCall_0809a570(CONTEXT_WORD(0x1420), 0, 0x200);
            if (turn_b != 0)
                RetailCall_0809a570(CONTEXT_WORD(0x1420), 0, 0x400);
        }

        {
            u32 *descriptor_parent_cell = &CONTEXT_WORD(0x1420);
            u8 *height_target = (u8 *)*descriptor_parent_cell;
            u8 *descriptor_source;
            ((struct PackedCoordinates *)(height_target + 8))->height =
                (s32)CONTEXT_WORD(0x1548) >> 8;
            /* Retail 3A20 independently observes the parent after STRH. */
            
            descriptor_source = (u8 *)*descriptor_parent_cell;
            descriptor4.height = *(u16 *)(descriptor_source + 10);
            descriptor4.x = *(u16 *)(descriptor_source + 8);
            descriptor4.z = *(u16 *)(descriptor_source + 12);
        }
        RetailCall_080a83a4((u32)&descriptor4, 8, 1,
                            (u32)(s32)-120, (u32)(s32)-86);
        goto pending_return;
    }

    case 5: {
        u32 active_node_address, helper_address;
        u8 *node;
        u8 *descriptor_source;
        u8 *height_target;
        u32 *descriptor_parent_cell;
        u32 next_bits;
        u32 counter_bits;
        s32 next_value;
        s32 counter;
        s32 maximum;
        struct MotionCounters *motion;

        active_node_address = CONTEXT_WORD(0x1420);
        node = (u8 *)active_node_address;
        *(u32 *)(node + 48) &= ~1u;
        CONTEXT_FIELD16(0x153c) ^= 1u;
        motion = (struct MotionCounters *)(context + 0x1544);
        next_bits = motion->value;
        counter_bits = motion->step;
        next_bits += counter_bits;
        motion->value = next_bits;
        counter_bits -= 153u;
        motion->step = counter_bits;
        next_value = (s32)next_bits;
        counter = (s32)counter_bits;
        maximum = motion->limit;
        if (maximum >= next_value && counter <= 0)
            motion->value = (u32)maximum;

        if ((s32)CONTEXT_WORD(0x1544) < 0) {
            helper_address = CONTEXT_WORD(0x141c);
            RetailCall_0809a548(*(u32 *)(helper_address + 128), 0, 1);
            active_node_address = CONTEXT_WORD(0x1420);
            node = (u8 *)active_node_address;
            *(u32 *)(node + 48) &= ~1u;
            RetailCall_080b2f20((u32)context);
            RetailCall_0809836c((Object0809836C *)(CONTEXT_WORD(0x141c)), 0,
                                (s32)(s8)CONTEXT_BYTE(0x1541), 0);
            CONTEXT_FIELD16(0x157c) = 6;
        }

        descriptor_parent_cell = (u32 *)(context + 0x1420);
        height_target = (u8 *)*descriptor_parent_cell;
        ((struct PackedCoordinates *)(height_target + 8))->height =
            (s32)CONTEXT_WORD(0x1548) >> 8;
        /* The original retains this same field address while independently
         * observing the parent again after the child halfword store. */
        
        descriptor_source = (u8 *)*descriptor_parent_cell;
        descriptor5.height = *(u16 *)(descriptor_source + 10);
        descriptor5.x = *(u16 *)(descriptor_source + 8);
        descriptor5.z = *(u16 *)(descriptor_source + 12);
        RetailCall_080a83a4((u32)&descriptor5, 8, 1,
                            (u32)(s32)-120, (u32)(s32)-86);
        goto pending_return;
    }

    case 6: {
        u32 *active_record = (u32 *)CONTEXT_WORD(0x1420);
        u32 descriptor_result;
        descriptor6.height = *(u16 *)((u8 *)active_record + 10);
        descriptor6.x = *(u16 *)((u8 *)active_record + 8);
        descriptor6.z = *(u16 *)((u8 *)active_record + 12);
        descriptor_result = RetailCall_080a83a4((u32)&descriptor6, 8, 1,
                                    (u32)(s32)-120, (u32)(s32)-86);
        if (descriptor_result == 0)
            CONTEXT_FIELD16(0x157c) = 7;
        goto pending_return;
    }

    case 7: {
        u32 helper_address;
        u32 selector;
        /* Spilled across the calls below and rematerialized at the call, so
         * the 396 is set after the context argument, as in the original. */
        u32 clear_size = 396;
        if ((u8)RetailCall_080e2bdc(CONTEXT_WORD(0x14e4)) == 0 ||
            captured_action != 0 || CONTEXT_WORD(0x14dc) != 0)
            goto pending_return;
        helper_address = CONTEXT_WORD(0x141c);
        { ClearCallback clear = data_0836D4B8; clear(context, clear_size); }
        CONTEXT_WORD(0) = helper_address;
        CONTEXT_BYTE(0x40) = 1;
        CONTEXT_BYTE(0x3c) = (u8)captured_action;
        {
            u32 found = RetailCall_0812f0d8(*(u32 *)CONTEXT_WORD(0),
                                            (u32)(context + 0x36));
            CONTEXT_BYTE(0x3d) = (u8)found;
            if ((u8)found == 0) {
                CONTEXT_BYTE(0x3d) = 1;
                CONTEXT_HALF(0x36) = 0;
            }
        }
        CONTEXT_HALF(0x14c0) = 0;
        {
            u8 value = CONTEXT_BYTE(0x1542);
            CONTEXT_BYTE(0x3e) = value;
        }
        {
            u16 value = CONTEXT_HALF(0x155c);
            CONTEXT_HALF(0x42) = value;
        }
        if (CONTEXT_HALF(0x36) == 0)
            selector = 17;
        else
            selector = RetailCall_080ca7a4(CONTEXT_HALF(0x36), 3);
        switch (selector) {
        case 3:
        case 17:
            CONTEXT_WORD(0x148c) = (u32)func_080AD168;
            break;
        case 9:
            CONTEXT_WORD(0x148c) = (u32)func_080B264C;
            break;
        case 7:
            CONTEXT_WORD(0x148c) = (u32)func_080B18C0;
            break;
        case 1:
        case 4:
            CONTEXT_WORD(0x148c) = (u32)func_080B0E78;
            break;
        case 2:
        case 5:
        case 6:
            CONTEXT_WORD(0x148c) = (u32)func_080AE7D8;
            break;
        case 18:
            CONTEXT_WORD(0x148c) = (u32)func_080B0510;
            break;
        case 15:
            CONTEXT_WORD(0x148c) = (u32)func_080AC05C;
            break;
        case 8:
            CONTEXT_WORD(0x148c) = (u32)func_080AF230;
            break;
        case 19:
            CONTEXT_WORD(0x148c) = (u32)func_080ACC24;
            break;
        case 13:
        case 14:
            CONTEXT_WORD(0x148c) = (u32)func_080AD66C;
            break;
        case 10:
        case 11:
            CONTEXT_WORD(0x148c) = (u32)func_080AB674;
            break;
        case 16:
            CONTEXT_WORD(0x148c) = (u32)func_080AFF70;
            break;
        case 12:
        default:
            CONTEXT_WORD(0x148c) = (u32)func_080ABBD8;
            break;
        }
        if (CONTEXT_BYTE(0x1538) == 0)
            CONTEXT_BYTE(0x1538) = 1;
        CONTEXT_FIELD16(0x157c) = 8;
        goto pending_return;
    }

    case 8: {
        u32 node_address;
        if (captured_action != 0)
            goto pending_return;
        if (RetailCall_08099c64(CONTEXT_WORD(0x1420)) == 0)
            goto pending_return;
        node_address = CONTEXT_WORD(0x14e4);
        if (node_address != 0) {
            if ((u8)RetailCall_080d3878(node_address) == 0)
                goto pending_return;
            node_address = CONTEXT_WORD(0x14e4);
            RetailCall_080d3864(node_address);
            CONTEXT_WORD(0x14e4) = 0;
        }
        node_address = CONTEXT_WORD(0x14e0);
        if (node_address != 0) {
            if ((u8)RetailCall_080d3878(node_address) == 0)
                goto pending_return;
            node_address = CONTEXT_WORD(0x14e0);
            RetailCall_080d3864(node_address);
            CONTEXT_WORD(0x14e0) = 0;
        }
        if (CONTEXT_WORD(0x14dc) != 0)
            goto pending_return;
        {
            u32 node_14dc = RetailCall_080d3508(0x157, 0, 1);
            CONTEXT_WORD(0x14dc) = node_14dc;
        }
        CONTEXT_FIELD16(0x157c) = 9;
        goto pending_return;
    }

    case 9: {
        s32 index;
        u32 node_address;
        u8 *node;
        u32 *active_record;
        s32 left;
        s32 right;
        s32 result_value;
        u16 *count_cell;
        index = 0;
        count_cell = &RECORD_LIST->count;
        goto test_state9_records;
    visit_state9_record: {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            u16 texture_set_mask;
            struct PendingHandleFlagWord *flag_handle;
            
            record_table_base = context + 0x14e8;
            
            flag_handle = (struct PendingHandleFlagWord *)
                *(u32 *)(*(u32 *)(record_table_base + record_byte_offset) + 68);
            texture_set_mask = RECORD_LIST->textures[index];
            RetailCall_08021de4(flag_handle, 256, texture_set_mask);
            ++index;
            
            count_cell = &RECORD_LIST->count;
        }
    test_state9_records:
        if (index < *count_cell)
            goto visit_state9_record;
        if ((CONTEXT_HALF(0x153c) & 1u) != 0)
            RetailCall_0809a548(*(u32 *)(CONTEXT_WORD(0x141c) + 128), 0, 1);
        else
            RetailCall_0809a548(*(u32 *)(CONTEXT_WORD(0x141c) + 128), 1, 0);

        {
            u8 *active = (u8 *)CONTEXT_WORD(0x1420);
            *(u32 *)(active + 48) &= ~1u;
        }
        CONTEXT_FIELD16(0x153c) ^= 1u;
        {
            u8 *active = (u8 *)CONTEXT_WORD(0x1420);
            RetailCall_0809836c((Object0809836C *)active, 0, (s8)active[31], 0);
        }
        RetailCall_0809a530(CONTEXT_WORD(0x1420), 1);
        RetailCall_0809a570(CONTEXT_WORD(0x1420), 0, 0x100);
        node_address = CONTEXT_WORD(0x141c);
        node = (u8 *)node_address;
        RetailCall_0809836c((Object0809836C *)(node_address), 0,
                            (s32)(s8)CONTEXT_BYTE(0x1541), 0);
        left = (s16)CONTEXT_HALF(0x153e);
        active_record = (u32 *)CONTEXT_WORD(0x1420);
        node = (u8 *)active_record;
        right = (s16)*(u16 *)(node + 8);
        result_value = (s16)((u16)*(u16 *)(node + 10) + 48u);
        RetailCall_080a92e4(left, right, result_value,
                            (s16)*(u16 *)(node + 12), 0);
        CONTEXT_FIELD16(0x157c) = 10;
        goto pending_return;
    }

    case 10: {
        u32 node_address, helper_address;
        u32 *active_record = (u32 *)CONTEXT_WORD(0x1420);
        descriptor10.height = *(u16 *)((u8 *)active_record + 10);
        descriptor10.x = *(u16 *)((u8 *)active_record + 8);
        descriptor10.z = *(u16 *)((u8 *)active_record + 12);
        if (RetailCall_080a83a4((u32)&descriptor10, 8, 1,
                                (u32)(s32)-120, (u32)(s32)-86) != 0 ||
            CONTEXT_WORD(0x14dc) != 0)
            goto pending_return;
        RetailCall_080d37ac();
        {
            u8 *node = (u8 *)CONTEXT_WORD(0x141c);
            u8 *source = (u8 *)*(u32 *)node;
            ((struct PackedCoordinates *)(node + 8))->x = (source[246] << 5) + 16;
        }
        {
            u8 *node = (u8 *)CONTEXT_WORD(0x141c);
            u8 *source = (u8 *)*(u32 *)node;
            ((struct PackedCoordinates *)(node + 8))->z = (source[247] << 5) + 16;
        }
        {
            u32 node = CONTEXT_WORD(0x141c);
            u8 *source = (u8 *)*(u32 *)node;
            s32 height = RetailCall_08099c1c(node, (s8)source[246], (s8)source[247]);
            ((struct PackedCoordinates *)(CONTEXT_WORD(0x141c) + 8))->height = height << 4;
        }
        node_address = CONTEXT_WORD(0x141c);
        helper_address = *(u32 *)(node_address + 128);
        RetailCall_0809a548(helper_address, 0x10006, 0);
        CONTEXT_FIELD16(0x157c) = 11;
        goto pending_return;
    }

    case 11: {
        s32 index;
        if ((u8)RetailCall_080d37c4() == 0)
            goto pending_return;
        CONTEXT_FIELD16(0x157c) = 12;
        g_control_flags_03000940.bldcnt_lo = 64;
        g_control_flags_03000940.bldcnt_hi = 63;
        g_control_flags_03000940.bldalpha_lo = 0;
        g_control_flags_03000940.bldalpha_hi = 15;
        RetailCall_0809a548(*(u32 *)(CONTEXT_WORD(0x141c) + 128), 1, 0);
        index = 0;
        if (index < RECORD_COUNT_AT(index)) {
            u32 callback_stack_zero;
            u32 *active_cell_value = &CONTEXT_WORD(0x1420);
            BattleRecordCallback *callback_cell_value = &data_08394034;
            u32 *active_record_cell;
            BattleRecordCallback *callback_cell;
            /* Kept across the loop: the active cell in r8, the callback cell in
             * r9, the stack zero in r7. A do/while gives the loop notes, so
             * the uses inside count with loop depth and the zero outranks
             * the cell as in the original. */
            active_record_cell = active_cell_value; callback_cell = callback_cell_value; callback_stack_zero = 0;
        do {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            u32 *candidate_cell;
            u32 *active_low;
            u32 active_address, candidate_address;
            u8 *candidate;
            
            record_table_base = context + 0x14e8;
            
            candidate_cell = (u32 *)(record_table_base + record_byte_offset);
            
            /* Retail copies the actual retained field address from a high
             * register into R2 before the ordinary word read. */
            active_low = active_record_cell;
            active_address = *active_low;
            candidate_address = *candidate_cell;
            candidate = (u8 *)candidate_address;
            if (active_address != candidate_address) {
                u32 callback_argument = *(u32 *)(candidate + 84);
                /* Keep the real target as a memory function designator:
                 * agbcc loads it after storing the outgoing stack arguments. */
                (*callback_cell)(callback_argument, 1, 0, 0,
                         callback_stack_zero, callback_stack_zero);
            }
            ++index;
            /* Original freshly addresses the count after this call phase. */
            
            } while (index < RECORD_COUNT_AT(index));
        }
        CONTEXT_BYTE(0x1540) = 0;
        RetailCall_08141520(0x124);
        goto pending_return;
    }

    case 12: {
        s32 index;
        {
            u32 fade_frame = CONTEXT_BYTE(0x1540) + 1u;
            CONTEXT_BYTE(0x1540) = (u8)fade_frame;
            if ((u8)fade_frame <= 15u)
                g_control_flags_03000940.bldalpha_lo = (u8)fade_frame;
            else
                g_control_flags_03000940.bldalpha_hi = (u8)(30u - fade_frame);
        }
        if (CONTEXT_BYTE(0x1540) <= 29u)
            goto pending_return;
        g_control_flags_03000940.bldcnt_lo = 0;
        g_control_flags_03000940.bldcnt_hi = 0;
        g_control_flags_03000940.bldalpha_lo = 15;
        g_control_flags_03000940.bldalpha_hi = 0;
        index = 0;
        if (index < RECORD_COUNT_AT(index)) {
            u32 callback_stack_zero;
            u32 *active_cell_value = &CONTEXT_WORD(0x1420);
            BattleRecordCallback *callback_cell_value = &data_08394034;
            u32 *active_record_cell;
            BattleRecordCallback *callback_cell;
            /* Kept across the loop: the active cell in r8, the callback cell in
             * r9, the stack zero in r7. A do/while gives the loop notes, so
             * the uses inside count with loop depth and the zero outranks
             * the cell as in the original. */
            active_record_cell = active_cell_value; callback_cell = callback_cell_value; callback_stack_zero = 0;
        do {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            u32 *candidate_cell;
            u32 *active_low;
            u32 active_address, candidate_address;
            u8 *candidate;
            
            record_table_base = context + 0x14e8;
            
            candidate_cell = (u32 *)(record_table_base + record_byte_offset);
            
            /* Retail copies the actual retained field address from a high
             * register into R2 before the ordinary word read. */
            active_low = active_record_cell;
            active_address = *active_low;
            candidate_address = *candidate_cell;
            candidate = (u8 *)candidate_address;
            if (active_address != candidate_address) {
                u32 callback_argument = *(u32 *)(candidate + 84);
                /* Keep the real target as a memory function designator:
                 * agbcc loads it after storing the outgoing stack arguments. */
                (*callback_cell)(callback_argument, 0, 0, 0,
                         callback_stack_zero, callback_stack_zero);
            }
            ++index;
            /* Original freshly addresses the count after this call phase. */
            
            } while (index < RECORD_COUNT_AT(index));
        }
        CONTEXT_FIELD16(0x157c) = 13;
        goto pending_return;
    }

    case 13: {
        if ((u8)RetailCall_080bd130(1) != 0)
            goto pending_return;
        return 0;
    }

    default:
        goto pending_return;
    }

pending_return:
    return 1;
}
