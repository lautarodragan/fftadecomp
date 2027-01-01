/* 0x08046A4C AdvanceProgressionController: the post-mission progression
 * controller (reward amounts and counts, the candidate/unit selection, the
 * learned-ability pass over the roster and its panels). One public entry
 * dispatches on the slot's state byte; every state shares one frame and the
 * common exit.
 *
 * [0x08046A4C, 0x08049C20), 12,756 bytes, frame 112.  Plain C: no inline asm,
 * no register variables.  Callee prototypes are in
 * include/items/interfaces/08046a4c_bindings.h; the data symbols (named with
 * their address) are bound in asm/interfaces/08046a4c.s.
 *
 * Rewritten from the disassembly and taken to exact by lanes 28-68 (the steps
 * and every failed control are in the undone/ history and in
 * .agents/skills/ffta-decomp/references/patterns.md, lanes 57, 61, 66, 68).
 * Disclosed levers, besides those listed in the comments below:
 * - three volatile u16 locals/reads remain, each keeping the original's
 *   code: fill and tile_fill (the zero sources of the CpuSet fills: plain,
 *   cse keeps the zero in a register and the fills' frame slots and states
 *   1/12/13/29/48/86 (fill, 52 bytes short) and 31/37 (tile_fill) change)
 *   and state 86's re-read of SELECTION_FLAGS through a volatile lvalue
 *   (plain or through its integer address the state is 12/20 bytes longer);
 * - state 5 reads `preferred` after IP03_BuildCandidateList(&preferred, ...)
 *   without initialising it, as the original does (the callee, 0x08045CF8,
 *   writes it only when a unit carries the 0x400 flag; state 3, the
 *   only other caller, presets it to -1). Its address is taken, so this is an
 *   indeterminate int read, not undefined behaviour, and it is the original's
 *   own behaviour (docs/original-bugs.md);
 * - (lane 68) state 29's learned mark is a two-byte packed struct (an HImode
 *   pseudo) and the retained bit is ANDed in SImode, so reload_cse_regs keeps
 *   the AND's own movs r0, #128; the reward sum carries a trailing + 0 so it
 *   is not narrowed to a QImode add; state 20's roll is an s32 local; state
 *   13's phase AND goes through one-byte packed mask/field structs so regmove
 *   leaves the AND to local-alloc, which ties it to the field register.
 */
#include "items/interfaces/08046a4c_bindings.h"

/* Disclosed levers: states that share text are expanded per state by
 * macros taking the state as a constant; block-scope temporaries where the
 * original keeps a value in a fresh register; the volatiles kept (measured
 * plain at lane 66, SCORE 17): fill (plain: 1132, 52 bytes short, states
 * 1/12/13/29/48/86 change), tile_fill (plain: 62, states 31 and 37 +3 each)
 * and state 86's SELECTION_FLAGS re-read (plain or through its integer
 * address: +12/+20 bytes); reward_category is a plain
 * local (its address is passed to the callee that fills it); in
 * states 78 and 81 NEXT_STATE is stored through its integer address
 * (NEXT_STATE_AT_ADDRESS; the store may alias RETURN_STATE, so the original's
 * re-read of RETURN_STATE follows it with no volatile), state 78 keeps the
 * value in the function-scope state variable and 81 in a block local (the
 * original gives them r4 and r2); state 18's two
 * identical NEXT_STATE arms (the original's dead mode subtraction); the
 * stage outcome as a word-aligned struct (frame slot order); state 9's
 * roster store through the ProgressionRosterNode structure (the structure's
 * alias set covers the node pointer, so the node is read again after the
 * store as in the original), and state 1's 0xffff store and state 85's
 * record-id and mode stores through the same structure for the same
 * reason; state 0's row-byte clear through an s8 lvalue (a QImode AND,
 * whose constant is the original's -25). The slot state
 * byte and the learned-ability rows are fields of overlay structures
 * (ProgressionSlotArea, ProgressionLearnArea): with a field access the
 * constant part of the offset is added when the store is emitted (after the
 * stored value is read) and the context comes first in the sum, as in the
 * original; a flat byte offset gives (204 * slot) + context. */


/* Addressing forms follow the literal pools of the original:
 * - the 0x0201F4F0.. progression globals and the context pointer at
 *   0x03002810 are separate variables (each gets its own literal; none is
 *   reached as another's base plus an offset);
 * - 0x02000000 and 0x030009E0 are structures: a scalar field is reached as
 *   symbol plus offset register, an array address folds into one literal;
 * - the ROM tables are symbols indexed as arrays, so a field offset stays in
 *   the load ([rN, #k]) instead of folding into the table address.
 * Symbols carry their address as a suffix (quick_match binds them). The
 * remaining integer constants are addresses the original also loads whole. */
#define PROGRESSION_ADDRESS_03002810 0x03002810
#define PROGRESSION_ADDRESS_030009E0 0x030009e0
#define PROGRESSION_ADDRESS_02002CBA ((u32)&gProgressionSave_02000000 + 0x2cba)
#define PROGRESSION_ADDRESS_020020D0 ((u32)&gProgressionSave_02000000 + 0x20d0)
#define PROGRESSION_ADDRESS_02003C24 ((u32)&gProgressionSave_02000000 + 0x3c24)
#define PROGRESSION_ADDRESS_08564671_U 0x08564671U
#define PROGRESSION_ADDRESS_03000002 0x03000002
#define PROGRESSION_ADDRESS_02000096_U ((u32)&gProgressionSave_02000000 + 0x96U)
#define PROGRESSION_ADDRESS_02000080_U ((u32)&gProgressionSave_02000000 + 0x80U)
#define PROGRESSION_ADDRESS_0855AE4C_U 0x0855ae4cU
#define PROGRESSION_ADDRESS_08391B61_U 0x08391b61U
#define PROGRESSION_ADDRESS_08391B62_U 0x08391b62U
#define PROGRESSION_ADDRESS_020020D4 ((u32)&gProgressionSave_02000000 + 0x20d4)
#define PROGRESSION_ADDRESS_02003C2B ((u32)&gProgressionSave_02000000 + 0x3c2b)
#define PROGRESSION_ADDRESS_08564670_U 0x08564670U
#define PROGRESSION_ADDRESS_08391B60_U 0x08391b60U
#define PROGRESSION_ADDRESS_0851D180_U 0x0851d180U
#define PROGRESSION_ADDRESS_02001F64 ((u32)&gProgressionSave_02000000 + 0x1f64)
#define PROGRESSION_ADDRESS_08520080_U 0x08520080U
#define PROGRESSION_ADDRESS_0851D19D_U 0x0851d19dU
#define PROGRESSION_ADDRESS_02002FC4 ((u32)&gProgressionSave_02000000 + 0x2fc4)
#define PROGRESSION_ADDRESS_03000990 0x03000990
#define PROGRESSION_ADDRESS_030008B0 0x030008b0
#define PROGRESSION_ADDRESS_020021B4 ((u32)&gProgressionSave_02000000 + 0x21b4)
#define PROGRESSION_ADDRESS_020021B5 ((u32)&gProgressionSave_02000000 + 0x21b5)
#define PROGRESSION_ADDRESS_02003DB0 ((u32)gProgressionText_02003CB0[1])
#define PROGRESSION_ADDRESS_083917FA 0x083917fa
#define PROGRESSION_ADDRESS_085669DC 0x085669dc
#define PROGRESSION_ADDRESS_085668B0 0x085668b0
#define PROGRESSION_ADDRESS_02003CB0 ((u32)gProgressionText_02003CB0[0])
#define PROGRESSION_ADDRESS_083917FD 0x083917fd
#define PROGRESSION_ADDRESS_02002CC1_U ((u32)&gProgressionSave_02000000 + 0x2cc1U)
#define PROGRESSION_ADDRESS_083919EE 0x083919ee

#define PROGRESSION_ACCUMULATED_VALUE_CAP 99999999U

extern u8 *gProgressionContext_03002810;
#define CURRENT_CONTEXT gProgressionContext_03002810
#define PANELS gProgressionPanels_030009E0
extern u8 gProgressionNextState_0201F4F0;
extern u8 gProgressionReturnState_0201F4F1;
extern u16 gProgressionWaitCounter_0201F502;
extern u8 gProgressionServiceEnabled_0201F4F2;
extern u8 gProgressionSelectionMode_0201F4F3;
extern u8 gProgressionDisplayReady_0201F4F4;
extern u8 gProgressionEntryNodeMode_0201F4F5;
extern u8 gProgressionPreviousPanel_0201F4F6;
extern u8 gProgressionAuxiliaryFlag_0201F4F7;
extern u8 gProgressionIndicatorPhase_0201F4F8;
extern u8 gProgressionRecordProperty_0201F4F9;
extern u16 gProgressionRecordId_0201F4FA;
extern u16 gProgressionChosenIndex_0201F4FC;
extern u16 gProgressionCandidateCount_0201F4FE;
extern u16 gProgressionSelectionFlags_0201F500;
extern u16 gProgressionFlags_0201F504;
extern const u8 *gProgressionCurrentDefinition_0201F508;
extern u32 gProgressionRewardAmount_0201F510;
extern u16 gProgressionRewardCount_0201F514;
extern const u8 *gProgressionThresholds_0201F530;
extern const u8 *gProgressionCurrentRecord_0201F50C;
extern u8 gProgressionCandidateList_0201F518[];

#define NEXT_STATE gProgressionNextState_0201F4F0
#define RETURN_STATE gProgressionReturnState_0201F4F1
/* NEXT_STATE stored through its integer address: the store may alias any
 * byte, so RETURN_STATE is read again after it, as in the original. */
#define NEXT_STATE_AT_ADDRESS (*(u8 *)0x0201F4F0)
#define WAIT_COUNTER gProgressionWaitCounter_0201F502
#define SERVICE_ENABLED gProgressionServiceEnabled_0201F4F2
#define SELECTION_MODE gProgressionSelectionMode_0201F4F3
#define DISPLAY_READY gProgressionDisplayReady_0201F4F4
#define ENTRY_NODE_MODE gProgressionEntryNodeMode_0201F4F5
#define PREVIOUS_PANEL gProgressionPreviousPanel_0201F4F6
#define AUXILIARY_FLAG gProgressionAuxiliaryFlag_0201F4F7
#define INDICATOR_PHASE gProgressionIndicatorPhase_0201F4F8
#define RECORD_PROPERTY gProgressionRecordProperty_0201F4F9
#define RECORD_ID gProgressionRecordId_0201F4FA
#define CHOSEN_INDEX gProgressionChosenIndex_0201F4FC
#define CANDIDATE_COUNT gProgressionCandidateCount_0201F4FE
#define SELECTION_FLAGS gProgressionSelectionFlags_0201F500
#define PROGRESSION_FLAGS gProgressionFlags_0201F504
#define CURRENT_DEFINITION gProgressionCurrentDefinition_0201F508
#define REWARD_AMOUNT gProgressionRewardAmount_0201F510
#define REWARD_COUNT gProgressionRewardCount_0201F514
#define PROGRESSION_THRESHOLDS gProgressionThresholds_0201F530
#define CURRENT_RECORD gProgressionCurrentRecord_0201F50C
#define CANDIDATE_LIST gProgressionCandidateList_0201F518

/* Layout inferred from the offsets this function touches. */
struct ProgressionSaveEntry {
    u8 unknown_0[2];
    u8 value_2;
    u8 unknown_3[6];
    u8 flags_9;
    u8 unknown_a[2];
};
/* The unit records: 264 bytes each from 0x80 (the record id at +0x16). */
struct ProgressionSaveUnit {
    u8 unknown_00[0x16];
    u16 record_id;                              /* 0x16 */
    u8 unknown_18[264 - 0x18];
};
struct ProgressionSave {
    u8 unknown_0000[0x80];
    struct ProgressionSaveUnit units[24];       /* 0x0080 */
    u8 unknown_1940[0x1f64 - 0x1940];
    u32 money;                                  /* 0x1F64 */
    u8 unknown_1f68[0x21b4 - 0x1f68];
    u8 counter_high;                            /* 0x21B4 */
    u8 counter_low;                             /* 0x21B5 */
    u8 unknown_21b6[0x2cb8 - 0x21b6];
    struct ProgressionSaveEntry entries[64];    /* 0x2CB8 */
    u8 unknown_2fb8[0x3c24 - 0x2fb8];
    u32 flags_3c24;                             /* 0x3C24 */
    u8 unknown_3c28[3];
    u8 flag_3c2b;                               /* 0x3C2B */
};
#define SAVE gProgressionSave_02000000
extern u8 gProgressionText_02003CB0[2][0x100];  /* two text buffers */
extern const u8 *const gContentPointers_085567F0[];  /* ability names */
/* The 10-byte records at 0x08527E62 (as in src/unknown/080cbc14.c). */
struct AmountAdjustmentRecord {
    u8 prefix[8];
    u8 percentage_reduction;
    u8 unknown_09;
} __attribute__((packed));
extern const struct AmountAdjustmentRecord gAmountRecords10[];

/* ROM tables. */
struct ProgressionRewardRate {
    u8 unknown_0;
    u8 amount_rate;
    u8 count_rate;
    u8 unknown_3;
};
struct ProgressionItem { u8 bytes[32]; };
struct ProgressionAbilityGroup { u8 bytes[20]; };
extern const struct ProgressionRewardRate gProgressionRewardRates_08391B60[];
extern const u8 gProgressionMissionRecords_08564670[];   /* 27-byte records */
extern const u8 gProgressionDefinitions_0855AE4C[];      /* 70-byte records */
extern const struct ProgressionItem gProgressionItems_0851D180[];
extern const struct ProgressionAbilityGroup gProgressionAbilityGroups_08520080[];
extern const u8 *const gProgressionTexts_085668B0[];
#define REWARD_RATES gProgressionRewardRates_08391B60
#define MISSION_RECORDS gProgressionMissionRecords_08564670
#define DEFINITIONS gProgressionDefinitions_0855AE4C
#define ITEMS gProgressionItems_0851D180
#define ABILITY_GROUPS gProgressionAbilityGroups_08520080
struct ProgressionSelection {
    const u8 *record;
    const u8 *unit;
};
#define SELECTION ((struct ProgressionSelection *)PROGRESSION_ADDRESS_020020D0)
extern struct ProgressionSave gProgressionSave_02000000;
struct ProgressionPanel {
    u8 active;
    u8 unknown_1;
    u8 style : 3;
    u8 unknown_2 : 5;
    u8 unknown_3[2];
    u8 request;
    u8 unknown_6[70];
};
extern struct ProgressionPanel gProgressionPanels_030009E0[8];
struct ProgressionKeys { u16 held; u16 pressed; };
extern struct ProgressionKeys gProgressionKeys_03000000;

/* One byte of an ability group's (job, ability) pairs. The offset comes
 * first and the pair column is added to the group pointer by the caller, so
 * each read is formed as (group + column) + offset, as in the original: the
 * two reads stay separate givs that loop.c does not combine or reduce. */
static inline u8 ability_group_byte(u32 offset, const u8 *column)
{
    return column[offset];
}

static inline u16 unit_halfword(u32 offset, const u8 *column)
{
    return *(const u16 *)(column + offset);
}

static inline u8 *unit_byte(u32 offset, u8 *column)
{
    return column + offset;
}

static inline const u8 *mission_record(u32 index)
{
    return &MISSION_RECORDS[27U * index];
}

/* The progression node's roster part: a store to one of its fields may
 * alias the node pointer itself. */
struct ProgressionRosterNode {
    u8 head[32];
    u16 record_id;              /* +32 */
    u16 selected;               /* +34 */
    const u8 *records[16];      /* +36 */
    u8 unknown_100[2];          /* +100 */
    u8 row;                     /* +102 */
    u8 unknown_103[63];         /* +103 */
    u16 value_166;              /* +166 */
    u8 unknown_168;
    u8 mode;                    /* +169 */
};
typedef char ProgressionRosterNodeCheck[
    (u32)&((struct ProgressionRosterNode *)0)->mode == 169 ? 1 : -1];

static inline u8 *node_from(u8 *context)
{
    return *(u8 **)(context + 4);
}

/* A base count plus its rate share (percent). */
static inline u32 add_rate_share(u32 base, u32 rate)
{
    return base + IP03_SignedDivide(base * rate, 100);
}

/* The same id through promoted byte locals: the AND then ties to the high
 * byte and the shared 3 stays in its register, as in states 9 and 20. */
static inline u16 packed_record_id_hi_first(const u8 *record)
{
    u32 lo = record[0], hi = record[1];
    return ((hi & 3U) << 8) | lo;
}

/* Always 0: the upper half of a u16 (only combine sees it, through
 * nonzero_bits), so cse does not share it with other zeros. */
static inline u32 Zero(s32 value)
{
    return (u16)value >> 16;
}

static inline u16 packed_record_id(const u8 *record)
{
    u32 lo = record[0], hi = record[1];
    return lo | ((hi & 3U) << 8);
}

/* The slot's state byte (each slot record is 204 bytes; the byte is at +0x987). */
struct ProgressionLearnRow {
    u8 unit;
    u8 count;
    u8 abilities[34];
};
struct ProgressionLearnArea {
    u8 head[0x694];
    struct ProgressionLearnRow rows[8];
};
#define LEARN_ROWS(context) (((struct ProgressionLearnArea *)(context))->rows)
struct ProgressionSlot {
    u8 head[195];
    u8 state;
    u8 tail[8];
};
struct ProgressionSlotArea {
    u8 head[2244];
    struct ProgressionSlot slots[1];
};
#define SLOT_STATE(slot) (((struct ProgressionSlotArea *)CURRENT_CONTEXT)->slots[slot].state)
#define set_state(slot, value) (SLOT_STATE(slot) = (value))

/* Ordered, short-circuit property tests shared by the message-producing
 * branches. The roster pointer is a snapshot even if a helper changes it.
 * Each arm returns its own sum: the original folds the suffix into every
 * constant (movs r1, #51 for 48 + 3) instead of adding it once after the
 * chain. */
/* Flag bytes of the progression node (+0, +142). Clearing a bit through a
 * bitfield is a QImode AND with -33/-65 (movs/negs), as in the original;
 * `&= (u8)~0x20U` is an SImode AND with 0xDF. */
struct NodeFlags { u8 low : 5; u8 bit5 : 1; u8 bit6 : 1; u8 bit7 : 1; };

static inline u32 unit_message_base(const u8 *unit, u32 suffix)
{
    if ((u8)IP03_TestUnitCondition(unit, 2))
        return (u8)(0 + suffix);
    else if ((u8)IP03_TestUnitCondition(unit, 94))
        return (u8)(80 + suffix);
    else if ((u8)IP03_TestUnitCondition(unit, 10))
        return (u8)(48 + suffix);
    else if ((u8)IP03_TestUnitCondition(unit, 9))
        return (u8)(56 + suffix);
    else if ((u8)IP03_TestUnitCondition(unit, 4))
        return (u8)(64 + suffix);
    else if ((u8)IP03_TestUnitCondition(unit, 12))
        return (u8)(72 + suffix);
    else if (suffix == 0)
        return (u8)(((unit[6] & 31U) << 3) + suffix);
    else
        return (u8)((unit[6] << 3) + suffix);
}

/* States 11, 12, 17, 20 share this text; the original compiles a
 * separate copy for each (its jump table has one target per state). */
#define PROGRESSION_STATE_11_12_17_20(state) { \
    unit = (const u8 *)(PROGRESSION_ADDRESS_02000080_U + 264U * CHOSEN_INDEX);                                 \
    if (state == 12)                                                                                           \
        IP03_ClearBuffer(outcome, 0, 8);                                                                       \
    ((struct NodeFlags *)node_from(CURRENT_CONTEXT))->bit5 = 0;                                                \
    ((struct NodeFlags *)node_from(CURRENT_CONTEXT))->bit6 = 0;                                                \
    PANELS[3].style = 6;                                                                                       \
    PANELS[2].style = 6;                                                                                       \
    IT03_EmitInterfaceEvent(66);                                                                               \
    if (state == 20) {                                                                                         \
        const u8 *definition20;                                                                                \
        CURRENT_DEFINITION = definition20 =                                                                    \
            &DEFINITIONS[70U * packed_record_id_hi_first(CURRENT_RECORD)];                                     \
        REWARD_AMOUNT = definition20[51] *                                                                       \
            (100U + REWARD_RATES[SELECTION_FLAGS - 1].amount_rate) * 2U;                                          \
        mode = node_from(CURRENT_CONTEXT)[169];                                                                \
        if ((u8)(mode - 6) <= 1)                                                                               \
            REWARD_COUNT = 0;                                                                                  \
        else {                                                                                                 \
            REWARD_COUNT = add_rate_share(definition20[52],                                                      \
                                          REWARD_RATES[SELECTION_FLAGS - 1].count_rate);                       \
        }                                                                                                      \
    } else if (state == 12) {                                                                                  \
        outcome[0] = IP03_ReadStagePrimary();                                                                  \
        outcome[2] = IP03_ReadStageSecondary();                                                                \
        REWARD_AMOUNT = (u16)IP03_ReadStageAmount();                                                           \
        {                                                                                                      \
            u32 count12 = IP03_ReadStageCount();                                                               \
            REWARD_COUNT = count12;                                                                            \
            if (RECORD_PROPERTY == 1)                                                                          \
                REWARD_COUNT = count12 + 2;                                                                    \
            else if (RECORD_PROPERTY == 2)                                                                     \
                REWARD_COUNT = count12 * 2;                                                                    \
        }                                                                                                      \
    }                                                                                                          \
    if (state == 20) {                                                                          \
        if (RECORD_PROPERTY == 1)                                                                              \
            REWARD_COUNT += 2;                                                                                 \
        else if (RECORD_PROPERTY == 2)                                                                         \
            REWARD_COUNT *= 2;                                                                                 \
    }                                                                                                          \
    SELECTION->unit =                                                               \
        (const u8 *)(PROGRESSION_ADDRESS_02000080_U + 264U * CHOSEN_INDEX);                                    \
    SERVICE_ENABLED = 1;                                                                                       \
    if (state == 20) {                                                                                         \
        message = unit_message_base(unit, 0);                                                                  \
        value = IP03_AdjustSelectionAmounts(                                                                   \
            &REWARD_AMOUNT, &REWARD_COUNT);                         \
        if (value != 0 ||                                                                                      \
            REWARD_RATES[SELECTION_FLAGS - 1].amount_rate == 0) {                                                 \
            /* The roll as an s32 local: (s16)x % 2 is shortened to a short   \
             * remainder, whose (u8) sum is narrowed to a QImode add that      \
             * expand_binop swaps (adds r1, r1, r4; the original r4, r1). */   \
            s32 roll = (s16)IP03_RandomWord();                                                                 \
            IT03_SetInterfaceParameter(11, (u8)(message + roll % 2 + 1), CHOSEN_INDEX);                        \
        } else                                                                                                 \
            IT03_SetInterfaceParameter(11, message, CHOSEN_INDEX);                                             \
    } else if (state == 12) {                                                                                  \
        IP03_AdjustSelectionAmounts(&REWARD_AMOUNT, &REWARD_COUNT); \
        IT03_SetInterfaceParameter(11, unit_message_base(unit, 3), CHOSEN_INDEX);                              \
    } else if (state == 11)                                                                                    \
        IT03_SetInterfaceParameter(11, unit_message_base(unit, 7), CHOSEN_INDEX);                              \
    else {                                                                                                     \
        message = unit_message_base(unit, 4);                                                                  \
        IT03_SetInterfaceParameter(11, (u8)(message +                                                          \
            IT03_SignedRemainder((s16)IP03_RandomWord(), 3)), CHOSEN_INDEX);                                   \
    }                                                                                                          \
    if (state == 11 || state == 17)                                                                            \
        set_state(slot, 18);                                                                                 \
    else {                                                                                                     \
        IP03_RefreshSelectionRecord();                                                                         \
        IP03_ApplyRecordOutcome(CURRENT_RECORD, REWARD_AMOUNT,                                                 \
            REWARD_COUNT, state == 12 ? (const void *)outcome :                                                \
                                       (const void *)(CURRENT_DEFINITION + 34));                               \
        set_state(slot, 21);                                                                                 \
    }                                                                                                          \
    goto shared_exit;                                                                                          \
}

/* States 60, 62 share this text; the original compiles a
 * separate copy for each (its jump table has one target per state). */
#define PROGRESSION_STATE_60_62(state) { \
    if (gProgressionKeys_03000000.pressed & 1) { \
        IT01_ChangePanel(6, 10);                             \
        set_state(slot, state == 60 ? NEXT_STATE : 61);    \
    }                                                        \
    goto shared_exit;                                        \
}

/* States 15, 16 share this text; the original compiles a
 * separate copy for each (its jump table has one target per state). */
#define PROGRESSION_STATE_15_16(state) { \
    s32 last;                                                               \
    const u8 *alt_record;                                                   \
    last = -1;                                                              \
    SELECTION_MODE = 1;                                                     \
    alt_record = IP03_ResolveRecord(*(u16 *)(node_from(CURRENT_CONTEXT) + 32)); \
    CURRENT_RECORD = alt_record;                                                \
    SELECTION->record = alt_record;                    \
    RECORD_ID = (u16)packed_record_id_hi_first(alt_record);                                   \
    count = IP03_BuildAlternateList(CANDIDATE_LIST, &last);                 \
    if (state == 16) {                                                      \
        /* This arm intentionally ignores count and the helper's choice. */ \
        CHOSEN_INDEX = 0;                                                   \
        if (node_from(CURRENT_CONTEXT)[169] == 7) {                         \
            SELECTION_FLAGS = 0;                                            \
            set_state(slot, 8);                                           \
        }                                                                   \
    } else {                                                                \
        CANDIDATE_COUNT = count;                                            \
        if (count == 1)                                                     \
            CHOSEN_INDEX = CANDIDATE_LIST[0];                               \
        else if (last != -1)                                                \
            CHOSEN_INDEX = last;                                            \
        else {                                                              \
            CHOSEN_INDEX = *(u8 *)((u32)CANDIDATE_LIST +                    \
                IT03_SignedRemainder((s16)IP03_RandomWord(), count));       \
        }                                                                   \
        SELECTION_FLAGS = 0;                                                \
        set_state(slot, 8);                                               \
    }                                                                       \
    goto shared_exit;                                                       \
}

/* States 42, 44 share this text; the original compiles a
 * separate copy for each (its jump table has one target per state). */
#define PROGRESSION_STATE_42_44(state) { \
    PREVIOUS_PANEL = 4;                 \
    PANELS[PREVIOUS_PANEL].request = 1;                   \
    IT01_ChangePanel(4, 12);            \
    NEXT_STATE = state == 42 ? 43 : 86; \
    set_state(slot, 46);              \
    goto shared_exit;                   \
}

/* States 32, 33 share this text; the original compiles a
 * separate copy for each (its jump table has one target per state). */
#define PROGRESSION_STATE_32_33(state) { \
    if (state == 32)                              \
        ++CURRENT_CONTEXT[0x68c];                 \
    IT01_PlaySound(105);                          \
    PREVIOUS_PANEL = 6;                           \
    IT01_ChangePanel(6, 10);                      \
    if (state == 32) {                            \
        context = CURRENT_CONTEXT;                \
        context[133] = context[133] + 1;          \
        /* An if/else: the original stores in each arm. */ \
        if (context[133] > 24)                    \
            NEXT_STATE = 27;                      \
        else                                      \
            NEXT_STATE = 30;                      \
    } else                                        \
        NEXT_STATE = 27;                          \
    set_state(slot, 34);                        \
    goto shared_exit;                             \
}

/* States 87, 253 share this text; the original compiles a
 * separate copy for each (its jump table has one target per state). */
#define PROGRESSION_STATE_87_253(state) { \
    if (PANELS[PREVIOUS_PANEL].active == 0) \
        set_state(slot, NEXT_STATE);      \
    goto shared_exit;                       \
}

/* States 68, 69 share this text; the original compiles a
 * separate copy for each (its jump table has one target per state). */
#define PROGRESSION_STATE_68_69(state) { \
    if (state == 69 && !(gProgressionKeys_03000000.pressed & 1)) \
        goto shared_exit;                                                    \
    IT01_PlaySound(105);                                                     \
    PANELS[PREVIOUS_PANEL].request = 2;                                   \
    IT01_ChangePanel(PREVIOUS_PANEL, state == 68 ? 12 : 13);                 \
    set_state(slot, 87);                                                   \
    goto shared_exit;                                                        \
}

/* State 86 helpers: the original repeats these per mode and per arm. */
#define PROGRESSION_SCENE(offset)                                          \
    do {                                                                   \
        u32 lo = record[offset], hi = record[(offset) + 1];               \
        u32 scene = (hi << 8) | lo;                                        \
        if (scene != 0)                                                    \
            SceneHelper_080C9574(scene, (u16)(s8)record[(offset) + 3]);    \
    } while (0)
#define PROGRESSION_LIVE(arg)                                              \
    do {                                                                   \
        record_pool = *(u8 **)CURRENT_CONTEXT + 548;                       \
        IP03_ApplyLiveRecord(CURRENT_RECORD, arg);                         \
    } while (0)
#define PROGRESSION_AUX(arg)                                               \
    do {                                                                   \
        u8 *aux_context = CURRENT_CONTEXT;                                 \
        record_pool = *(u8 **)aux_context + 548;                           \
        IP03_ApplyAuxiliaryRecord(*(u8 **)aux_context + 542U +             \
                                  6U * node_from(aux_context)[170], arg);  \
    } while (0)
#define PROGRESSION_CLEAR_PENDING()                                        \
    do {                                                                   \
        if (node_from(CURRENT_CONTEXT)[102] != 0) {                        \
            IP03_AdvanceEmptyRecord(record_pool + (6U * node_from(CURRENT_CONTEXT)[102] - 6U)); \
            fill = 0;                                                      \
            IT02_CpuSet((u16 *)&fill, CURRENT_CONTEXT + 1976U + 52U * node_from(CURRENT_CONTEXT)[102], 0x0100001a); \
            node_from(CURRENT_CONTEXT)[102] = 0;                           \
        }                                                                  \
    } while (0)

/* The 52-byte per-node rows at context + 0x7B8. */
/* A node row seen from its second byte (context + 0x7b9 + 52 * row). */
/* A node row seen from its phase byte (context + 0x7e9 + 52 * row). */
struct ProgressionRowPhase {
    u8 phase : 4;
    u8 unknown_0_4 : 4;
    u8 unknown_1[3];
};
struct ProgressionRowFlags {
    u8 unknown_0 : 3;
    u8 blink : 2;
    u8 unknown_5 : 3;
    u8 unknown_1[51];
};
struct ProgressionNodeRow {
    u8 unknown_00;
    u8 unknown_01_0 : 3;
    u8 blink : 2;
    u8 unknown_01_5 : 3;
    u8 unknown_02[47];
    u8 phase : 4;
    u8 unknown_31_4 : 4;
    u8 unknown_32[2];
};

/* One ordinary public entry owns every shared-frame state and exit. */
/* ORIGINAL BUG, kept on purpose: state 5 may read `preferred` before anything
 * has written it (see the comment at case 5 and docs/original-bugs.md). */
void AdvanceProgressionController(u32 slot)
{
    /* One variable per set (lanes 43 and 45, kept one at a time by the
     * per-state diff): state 13, state 0 (its two row pointers), state 31,
     * state 30's learner context, state 13's tick context, state 31's
     * ability context, state 35's counter, state 40's collection index,
     * state 9's roster record, state 85's record-id context.
     * Declared here, ahead of the volatile locals, the pseudos number as
     * the measured candidate did. */
    const u8 *roster_record;
    u8 *ability_context;
    u8 *tick_context;
    u8 *phase_row;
    u8 *blink_row;
    u32 counter_high;
    u8 *learner_context;
    u32 collection_index;
    u8 *record_context;
    /* The addressed locals get their frame slots when declared, ahead of
     * the per-state locals, as the original frame shows (fill at sp+28, the
     * outcome at sp+32, tile_fill at sp+40, reward_category at sp+42). */
    volatile u16 fill;
    u16 outcome[4];
    volatile u16 tile_fill;
    u8 reward_category;
    u8 *blink_context;
    u8 *row_context;
    const u8 *named_unit;
    u8 *context;
    u8 *context255;
    u8 *context13;
    u8 *context1;
    u8 *row;
    u8 *counter;
    const u8 *record;
    u8 state;
    u32 phase;
    u8 mode;
    u16 sf;
    u32 wait;
    u16 reward37;
    u8 *mode_node;
    u8 mode86;
    const u8 *unit;
    const u8 *definition;
    u32 message;
    s32 ability_entry;
    u32 ability_index;
    const u8 *unit_name;
    const u8 *ability_name;
    u8 *record_pool;
    u32 use_direct_record;
    u32 application_value;
    u32 index;
    u32 value;
    s32 count;

    /* A deferred selector overrides this slot exactly once, before dispatch. */
    {
        u8 *entry_context = CURRENT_CONTEXT;
        u8 selector;
        /* The selector as its own variable, set in a one-trip loop: its
         * doubled refs put it after the entry context (r4), as in the
         * original (context r4, selector r5). */
        do { selector = entry_context[132]; } while (0);
        if (selector != 0) {
            ((struct ProgressionSlotArea *)entry_context)->slots[slot].state = selector;
            CURRENT_CONTEXT[132] = 0;
        }
    }
    state = SLOT_STATE(slot);

    switch (state) {
    case 13: {
        u8 tick;
        tick_context = CURRENT_CONTEXT;
        tick = tick_context[0x7b4];
        if (tick > 70) {
            u8 *pool13 = *(u8 **)tick_context + 548;
            u32 offset13 = 6U * node_from(tick_context)[102];
            const u8 *entry13 = (const u8 *)(offset13 + (u32)pool13) - 6;
            u32 lo = entry13[4], hi = entry13[5];
            if ((((hi & 1U) << 8) | lo) == 0)
                IP03_AdvanceEmptyRecord(pool13 + (offset13 - 6));
            ((struct ProgressionNodeRow *)(CURRENT_CONTEXT + 0x7b8))->phase = 0;
            /* MOVS r4,#1 at46EDA replaces the earlier548 pool base;
             * shared491F6 stores that preserved byte, returning to init. */
            set_state(slot, 1);
            goto shared_exit;
        }
        if (tick > 60) {
            u16 *remaining = (u16 *)(tick_context + 0x7e2);
            s32 left = *remaining;
            u32 row = tick_context[0x7bb];
            if (left > (s32)(8U * (*(const u8 **)(tick_context + 0x67c))[20U * row]))
                --*remaining;
        }
        blink_context = CURRENT_CONTEXT;
        if (blink_context[0x7b4] == 60) {
            fill = 0;
            IT02_CpuSet((u16 *)&fill, blink_context + 1976U +
                        52U * node_from(blink_context)[102], 0x0100001a);
        } else {
            if (blink_context[0x7b4] & 1) {
                u8 *phase_byte = blink_context + 52U * node_from(blink_context)[102] + 0x7e9;
                ((struct ProgressionRowPhase *)phase_byte)->phase++;
                {
                    /* The field and the 7 as one-byte packed structs (QImode
                     * pseudos, not promoted), the field copied before the 7
                     * is set and the 7 first in the AND: the narrowed AND
                     * then has the 7 as its paradoxical-subreg operand 1,
                     * which regmove skips, and the field copy as operand 2,
                     * so the result is tied to the field register (the
                     * original's movs r2, #7; ands r1, r2) and the 7 is set
                     * after the first insertion's OR. */
                    struct __attribute__((packed)) { u8 v; } mask, field;
                    field.v = ((struct ProgressionRowPhase *)phase_byte)->phase;
                    mask.v = 7;
                    ((struct ProgressionRowPhase *)phase_byte)->phase = mask.v & field.v;
                }
            }
            context13 = CURRENT_CONTEXT;
            if ((context13[0x7b4] & 3) == 0) {
                u8 *flags_row = context13 + 52U * node_from(context13)[102] + 0x7b9;
                ((struct ProgressionRowFlags *)flags_row)->blink ^= 2;
            }
        }
        ++CURRENT_CONTEXT[0x7b4];
        goto shared_exit;
    }
    case 0: {
        u8 *context;
        u32 value;
        /* Not a plain 0: cse would keep that zero in a call-saved register
         * for the 0x7b4 store after the call; the original sets a fresh
         * zero there. */
        DISPLAY_READY = Zero(slot);
        ENTRY_NODE_MODE = node_from(CURRENT_CONTEXT)[169];
        value = SAVE.entries[0].value_2;
        if (value == 0 || ENTRY_NODE_MODE <= 2)
            goto initialize_selection;
        IP03_StopSound(158);
        CURRENT_CONTEXT[0x7b4] = 0;
        ((struct ProgressionRosterNode *)node_from(CURRENT_CONTEXT))->row = SAVE.entries[0].value_2;
        row_context = CURRENT_CONTEXT;
        blink_row = row_context + 52U * node_from(row_context)[102] + 0x7b9;
        *blink_row |= 4;
        context = CURRENT_CONTEXT;
        phase_row = context + 52U * node_from(context)[102] + 0x7b9;
        *(s8 *)phase_row &= ~0x18;
        set_state(slot, 13);
        goto shared_exit;
    }
    case 1:
initialize_selection:
        /* One chained assignment: the original loads the six addresses
         * first (outermost first) and stores innermost first. */
        RECORD_PROPERTY = SELECTION_MODE = PROGRESSION_FLAGS =
            SERVICE_ENABLED = INDICATOR_PHASE = AUXILIARY_FLAG = 0;
        IP03_ResetInterface();
        IT01_ClearPendingRows();
        SELECTION_FLAGS = gProgressionSave_02000000.flags_3c24 & 1;
        context1 = CURRENT_CONTEXT;
        {
            /* A block local read straight from the context: the node
             * (r1 in the original) is its own pseudo here, state 48 uses
             * another one (a shared one conflicts with 48's context). */
            u8 *node;
            node = *(u8 **)(context1 + 4);
            switch (node[169]) {
            case 2:
                set_state(slot, 3);
                goto shared_exit;
            case 3:
                set_state(slot, 4);
                goto shared_exit;
            case 4:
            case 5:
                if (SELECTION_FLAGS != 0) {
                    set_state(slot, 5);
                    goto shared_exit;
                }
                set_state(slot, 15);
                goto shared_exit;
            case 6:
                set_state(slot, 14);
                goto shared_exit;
            case 7:
                set_state(slot, 16);
                goto shared_exit;
            }
            if (node[172] != 0) {
                const u8 *record;
                ((struct ProgressionRosterNode *)node)->selected = 0xffff;
                CURRENT_RECORD = record = *(const u8 **)(node_from(context1) + 36);
                SELECTION->record = record;
                /* The record is a block local (r1) and RECORD_ID's address is
                 * taken before the record bytes are read, as in the original
                 * (the written-out store loads it after them). */
                {
                    u16 *record_id = &RECORD_ID;
                    *record_id = packed_record_id_hi_first(record);
                }
                CHOSEN_INDEX = 0;
                /* A do/while after the first test: the test follows the
                 * conditional exit, so loop.c does not hoist the RECORD_ID load
                 * (the original reads it again in every iteration). Written with
                 * a plain `!=` the loop comes out rotated, with the first
                 * increment folded to a constant store; the subtraction keeps
                 * the original's layout. */
                if (SAVE.units[CHOSEN_INDEX].record_id != RECORD_ID)
                    do {
                        if (++CHOSEN_INDEX > 23)
                            break;
                    } while (SAVE.units[CHOSEN_INDEX].record_id - RECORD_ID != 0);
                set_state(slot, 2);
            } else
                ((struct ProgressionSlotArea *)context1)->slots[slot].state = 255;
        }
        goto shared_exit;
    case 2:
        SELECTION_MODE = 0;
        if (DISPLAY_READY == 0) {
            ++DISPLAY_READY;
            IT01_PlaySound(101);
            IP03_PrepareSelectionDisplay();
            PREVIOUS_PANEL = 4;
            PANELS[PREVIOUS_PANEL].request = 2;
            IT01_ChangePanel(4, 11);
            NEXT_STATE = 6;
            set_state(slot, 87);
        } else
            set_state(slot, 7);
        goto shared_exit;
    case 3: {
        const u8 *record;
        s32 preferred;
        s32 last;
        last = -1;
        SELECTION_MODE = 1;
        preferred = -1;
        record = IP03_ResolveRecord(*(u16 *)(node_from(CURRENT_CONTEXT) + 32));
        CURRENT_RECORD = record;
        SELECTION->record = record;
        RECORD_ID = (u16)packed_record_id_hi_first(record);
        count = IP03_BuildCandidateList(CANDIDATE_LIST, &preferred, &last);
        {
            /* Through a local: the property address is loaded after the
             * call (a direct store loads it before, into r4). */
            u8 property = IP03_ReadRecordProperty(CURRENT_RECORD);
            RECORD_PROPERTY = property;
        }
        CANDIDATE_COUNT = count;
        if (count == 1)
            CHOSEN_INDEX = CANDIDATE_LIST[0];
        else if (last != -1)
            CHOSEN_INDEX = last;
        else if (preferred >= 0)
            CHOSEN_INDEX = preferred;
        else {
            CHOSEN_INDEX = *(u8 *)((u32)CANDIDATE_LIST +
                IT03_SignedRemainder((s16)IP03_RandomWord(), count));
        }
        SELECTION_FLAGS = SAVE.flags_3c24 & 1;
        set_state(slot, 8);
        goto shared_exit;
    }
    case 5: {
        u8 *context;
        /* ORIGINAL BUG, kept on purpose. `preferred` is not initialised here,
         * while state 3 presets the same argument to -1. The callee
         * (0x08045CF8) writes it only when an eligible unit has flag 0x400,
         * so without one the test below reads whatever the stack held: a
         * leftover >= 0 becomes CHOSEN_INDEX, a negative one falls through to
         * the random pick. The fix would be `preferred = -1;`, but it adds a
         * store the retail code does not have. See docs/original-bugs.md. */
        s32 preferred;
        s32 last;
        const u8 *record5;
        last = -1;
        SELECTION_MODE = 1;
        record5 = IP03_ResolveRecord(*(u16 *)(node_from(CURRENT_CONTEXT) + 32));
        CURRENT_RECORD = record5;
        SELECTION->record = record5;
        RECORD_ID = (u16)packed_record_id_hi_first(record5);
        {
            u8 property = IP03_ReadRecordProperty(record5);
            RECORD_PROPERTY = property;
        }
        count = IP03_BuildCandidateList(CANDIDATE_LIST, &preferred, &last);
        CANDIDATE_COUNT = count;
        if (count == 1)
            CHOSEN_INDEX = CANDIDATE_LIST[0];
        else if (last != -1)
            CHOSEN_INDEX = last;
        else if (preferred >= 0)
            CHOSEN_INDEX = preferred;
        else {
            CHOSEN_INDEX = *(u8 *)((u32)CANDIDATE_LIST +
                IT03_SignedRemainder((s16)IP03_RandomWord(), count));
        }
        context = CURRENT_CONTEXT;
        if ((u8)(node_from(context)[169] - 4) <= 1) {
            SELECTION_FLAGS = 1;
            set_state(slot, 8);
        } else if (node_from(context)[169] == 6) {
            index = node_from(context)[168];
            if (!(mission_record(index)[1] & 2)) {
                SELECTION_FLAGS = 1;
                set_state(slot, 8);
            } else {
                SELECTION_FLAGS = 0;
                set_state(slot, 8);
            }
        } else if (node_from(context)[169] == 7) {
            SELECTION_FLAGS = 0;
            set_state(slot, 8);
        }
        goto shared_exit;
    }
    case 4: {
        s32 last;
        last = -1;
        SELECTION_MODE = 2;
        count = IP03_BuildAlternateList(CANDIDATE_LIST, &last);
        CANDIDATE_COUNT = count;
        if (count == 1)
            CHOSEN_INDEX = CANDIDATE_LIST[0];
        else if (last != -1)
            CHOSEN_INDEX = last;
        else {
            /* No temporary: the CHOSEN_INDEX address is loaded before the
             * calls and kept in a call-saved register, as in the original. */
            CHOSEN_INDEX = *(u8 *)((u32)CANDIDATE_LIST +
                IT03_SignedRemainder((s16)IP03_RandomWord(), count));
        }
        SELECTION_FLAGS = SAVE.flags_3c24 & 1;
        set_state(slot, 10);
        goto shared_exit;
    }
    case 6:
        if ((gProgressionKeys_03000000.pressed & 1) != 0) {
            IT01_PlaySound(105);
            PREVIOUS_PANEL = 4;
            PANELS[PREVIOUS_PANEL].request = 2;
            IT01_ChangePanel(4, 12);
            NEXT_STATE = 7;
            set_state(slot, 87);
        }
        goto shared_exit;
    case 7:
        IT01_SetSlotMode(1, 16);
        set_state(slot, 9);
        goto shared_exit;
    case 9: {
        u8 *node;
        u8 *context9 = CURRENT_CONTEXT;
        if (context9[0xa52] != 255)
            goto shared_exit;
        node = node_from(context9);
        ((struct ProgressionRosterNode *)node)->selected = *(u16 *)(context9 + 0xa60);
        CURRENT_RECORD = roster_record = ((struct ProgressionRosterNode *)node_from(context9))->records[
                              ((struct ProgressionRosterNode *)node_from(context9))->selected];
        *(u16 *)(node_from(context9) + 32) = packed_record_id_hi_first(roster_record);
        SELECTION->record = roster_record;
        RECORD_ID = (u16)packed_record_id_hi_first(roster_record);
        {
            u8 property = IP03_ReadRecordProperty(roster_record);
            RECORD_PROPERTY = property;
        }
        {
            s32 found = 0;
            /* A block s32 counter (lane 31 found it matches this loop; with
             * the later one-variable-per-set splits it also puts r7 in the
             * reload set, as in the original). */
            s32 unit;
            for (unit = 0; unit < 24; ++unit) {
                /* The property helper can change the live selected ID. */
                if (*(u16 *)(PROGRESSION_ADDRESS_02000096_U + 264U * unit) == RECORD_ID)
                    CANDIDATE_LIST[found++] = unit;
            }
            CANDIDATE_COUNT = found;
        }
        CHOSEN_INDEX = CANDIDATE_LIST[0];
        {
            /* The flags address first, the low byte next, the OR tied to
             * the shifted high byte. */
            u16 *flags = &SELECTION_FLAGS;
            u32 lo = CURRENT_RECORD[6], hi = CURRENT_RECORD[7];
            *flags = (hi << 8) | lo;
        }
        set_state(slot, 8);
        goto shared_exit;
    }
    case 8:
        /* set_state in both arms: the original keeps a store tail per arm
         * (the two differ in their reload registers, so jump2 keeps both). */
        if (SELECTION_FLAGS != 0) {
            IT02_SelectionSound(2);
            NEXT_STATE = 20;
            set_state(slot, 87);
        } else {
            IT02_SelectionSound(3);
            NEXT_STATE = 17;
            set_state(slot, 87);
        }
        goto shared_exit;
    case 20:
        PROGRESSION_STATE_11_12_17_20(20)
    case 10:
        if (SELECTION_FLAGS != 0) {
            IT02_SelectionSound(2);
            NEXT_STATE = 12;
            set_state(slot, 87);
        } else {
            IT02_SelectionSound(3);
            NEXT_STATE = 11;
            set_state(slot, 87);
        }
        goto shared_exit;
    case 12:
        PROGRESSION_STATE_11_12_17_20(12)
    case 11:
        PROGRESSION_STATE_11_12_17_20(11)
    case 58:
        if (IT01_CommitPending()) {
            IT01_ClearText();
            NEXT_STATE = 48;
            set_state(slot, 83);
        } else {
            IT01_ClearText();
            NEXT_STATE = 64;
            set_state(slot, 83);
        }
        goto shared_exit;
    case 59:
        if (gProgressionKeys_03000000.pressed & 1) {
            NEXT_STATE = 61;
            set_state(slot, 60);
        }
        goto shared_exit;
    case 60:
        PROGRESSION_STATE_60_62(60)
    case 62:
        PROGRESSION_STATE_60_62(62)
    case 64:
        IT01_SetSlotMode(1, 17);
        set_state(slot, 65);
        goto shared_exit;
    case 65:
        if (CURRENT_CONTEXT[0xa53] == 255)
            set_state(slot, 48);
        goto shared_exit;
    case 14: {
        u32 index;
        const u8 *record;
        SELECTION_MODE = 1;
        record = IP03_ResolveRecord(*(u16 *)(node_from(CURRENT_CONTEXT) + 32));
        CURRENT_RECORD = record;
        SELECTION->record = record;
        RECORD_ID = (u16)packed_record_id_hi_first(record);
        {
            u8 property = IP03_ReadRecordProperty(record);
            RECORD_PROPERTY = property;
        }
        CHOSEN_INDEX = 0;
        index = node_from(CURRENT_CONTEXT)[168];
        if (!(mission_record(index)[1] & 2))
            SELECTION_FLAGS = 1;
        else
            SELECTION_FLAGS = 0;
        set_state(slot, 8);
        goto shared_exit;
    }
    case 16:
        PROGRESSION_STATE_15_16(16)
    case 15:
        PROGRESSION_STATE_15_16(15)
    case 17:
        PROGRESSION_STATE_11_12_17_20(17)
    case 18:
        if ((u16)IT01_PollText() != 0) {
            /* Both arms store 48. jump2 merges them after flow has run, so
             * the original keeps the dead (u8)(mode - 4) computation. */
            if ((u8)(node_from(CURRENT_CONTEXT)[169] - 4) <= 1)
                NEXT_STATE = 48;
            else
                NEXT_STATE = 48;
            set_state(slot, 19);
        }
        goto shared_exit;
    case 19:
        if (gProgressionKeys_03000000.pressed & 1)
            set_state(slot, NEXT_STATE);
        goto shared_exit;
    case 86:
        record = &MISSION_RECORDS[27U * node_from(CURRENT_CONTEXT)[168]];
        if (SELECTION_FLAGS != 0) {
            u32 *reward = &REWARD_AMOUNT;
            u32 total;
            *reward = total = SAVE.money + *reward;
            if (total > PROGRESSION_ACCUMULATED_VALUE_CAP)
                SAVE.money = PROGRESSION_ACCUMULATED_VALUE_CAP;
            else
                SAVE.money = total;
        }
        if (IP03_TestMissionProgressRoute(
                *(u16 *)(node_from(CURRENT_CONTEXT) + 32)) != 0) {
            if (*(u16 *)(node_from(CURRENT_CONTEXT) + 32) != 0) {
                definition = &DEFINITIONS[70U * *(u16 *)(node_from(CURRENT_CONTEXT) + 32)];
                if (SELECTION_FLAGS != 0) {
                    u32 lo = definition[2] >> 6, hi = definition[3];
                    IP03_ApplyMissionProgress(((hi & 15U) << 2) | lo);
                } else {
                    u32 lo = definition[2] >> 6, hi = definition[3];
                    IP03_ApplyMissionFailure(((hi & 15U) << 2) | lo);
                }
            }
        }
        mode_node = *(u8 **)(CURRENT_CONTEXT + 4);
        if (mode_node[169] == 6) {
            PROGRESSION_SCENE(18);
            sf = SELECTION_FLAGS;
            if (sf != 0 && (record[13] & 48U) == 16U) {
                PROGRESSION_LIVE(1);
                PROGRESSION_CLEAR_PENDING();
            } else if (sf != 0) {
                PROGRESSION_AUX(1);
                PROGRESSION_CLEAR_PENDING();
            } else if ((record[13] & 12U) == 4U) {
                PROGRESSION_LIVE(0);
                PROGRESSION_CLEAR_PENDING();
            } else {
                PROGRESSION_AUX(0);
                PROGRESSION_CLEAR_PENDING();
            }
            {
                u8 group = IP03_AdvanceRecordGroup(0, 6);
                node_from(CURRENT_CONTEXT)[172] = group;
            }
            IP03_ActivateProgressionRules(0);
        } else if ((u8)(mode_node[169] - 4) <= 1) {
            if (mode_node[169] == 4)
                PROGRESSION_SCENE(18);
            else if (mode_node[169] == 5)
                PROGRESSION_SCENE(22);
            sf = SELECTION_FLAGS;
            if (sf != 0 && (record[13] & 3U) == 1U) {
                PROGRESSION_LIVE(1);
                PROGRESSION_CLEAR_PENDING();
            } else if (sf != 0) {
                /* The original reloads the flag here. */
                PROGRESSION_AUX(*(volatile u16 *)&SELECTION_FLAGS);
                PROGRESSION_CLEAR_PENDING();
            } else if ((record[13] & 12U) == 4U) {
                PROGRESSION_LIVE(0);
                PROGRESSION_CLEAR_PENDING();
            } else {
                PROGRESSION_AUX(0);
                PROGRESSION_CLEAR_PENDING();
            }
            {
                u8 group = IP03_AdvanceRecordGroup(1, node_from(CURRENT_CONTEXT)[169]);
                node_from(CURRENT_CONTEXT)[172] = group;
            }
            IP03_ActivateProgressionRules(0);
        } else if (mode_node[169] == 7) {
            PROGRESSION_SCENE(22);
            if ((record[13] & 192U) == 64U) {
                PROGRESSION_LIVE(0);
                PROGRESSION_CLEAR_PENDING();
            } else {
                PROGRESSION_AUX(0);
                PROGRESSION_CLEAR_PENDING();
            }
            {
                u8 group = IP03_AdvanceRecordGroup(0, 7);
                node_from(CURRENT_CONTEXT)[172] = group;
            }
            IP03_ActivateProgressionRules(0);
        } else if (mode_node[172] != 0 &&
                   CURRENT_RECORD != 0) {
            IP03_ApplyLiveRecord(CURRENT_RECORD, SELECTION_FLAGS);
            IP03_ActivateProgressionRules(0);
        } else if (SELECTION_MODE != 2) {
            u8 *live_pool = *(u8 **)CURRENT_CONTEXT + 548;
            IP03_ApplyLiveRecord(CURRENT_RECORD, SELECTION_FLAGS);
            if (node_from(CURRENT_CONTEXT)[102] != 0)
                IP03_AdvanceEmptyRecord(live_pool + (6U * node_from(CURRENT_CONTEXT)[102] - 6U));
            {
                u8 group = IP03_AdvanceRecordGroup(1, 3);
                node_from(CURRENT_CONTEXT)[172] = group;
            }
            IP03_ActivateProgressionRules(0);
        }
        ((struct NodeFlags *)(node_from(CURRENT_CONTEXT) + 142))->bit5 = 0;
        if (SELECTION_FLAGS != 0) {
            if (*(u16 *)(node_from(CURRENT_CONTEXT) + 32) != 0) {
                const u8 *mission = &DEFINITIONS[70U * *(u16 *)(node_from(CURRENT_CONTEXT) + 32)];
                u32 lo = mission[18], hi = mission[19];
                if (((hi << 8) | lo) == 1664) {
                    u8 *mission_node;
                    {
                        u8 field = IP03_ReadProgressionField(128);
                        node_from(CURRENT_CONTEXT)[140] = field;
                    }
                    mission_node = node_from(CURRENT_CONTEXT);
                    if (mission_node[140] == 1)
                        mission_node[26] = 28;
                    else if (node_from(CURRENT_CONTEXT)[140] == 30)
                        node_from(CURRENT_CONTEXT)[26] = 9;
                }
            }
        }
        set_state(slot, 85);
        goto shared_exit;
    case 48: {
        /* The context pointer's address is taken before the count call:
         * the original loads it into r4 there and reads the context
         * through it after the call. */
        u8 **context_ref;
        u32 value;
        IT03_EmitInterfaceEvent(253);
        context_ref = &CURRENT_CONTEXT;
        value = IP03_CountUnitSlots();
        context = *context_ref;
        /* State 86's function-scope node pointer: a global pseudo, as the
         * original's node here (a block local gets copies). */
        mode_node = node_from(context);
        *(u32 *)(mode_node + 104) = value;
        /* The u32 store does not alias the context pointer: the original
         * reuses the context it has read for these two stores. */
        if (value == 0) {
            ((struct ProgressionSlotArea *)context)->slots[slot].state = 40;
            goto shared_exit;
        }
        if (SELECTION_FLAGS == 0) {
            ((struct ProgressionSlotArea *)context)->slots[slot].state = 86;
            goto shared_exit;
        }
        value = IP03_SelectMissionReward(*(u16 *)(mode_node + 32),
                                             (u8 *)PROGRESSION_ADDRESS_02002FC4);
        if ((u8)value == 0) {
            set_state(slot, 40);
            goto shared_exit;
        }
        IP03_StopSound(16);
        IP03_InitializeResultText(*(void **)(CURRENT_CONTEXT + 0xc08),
            1, 20, (void *)PROGRESSION_ADDRESS_03000990, (void *)PROGRESSION_ADDRESS_030008B0,
            2, 1, 24, 4, 203);
        CURRENT_CONTEXT[157] = 0;
        RETURN_STATE = 49;
        NEXT_STATE = 54;
        set_state(slot, 53);
        goto shared_exit;
    }
    case 49:
        RETURN_STATE = 52;
        NEXT_STATE = 52;
        set_state(slot, 79);
        goto shared_exit;
    case 56:
        set_state(slot, 40);
        goto shared_exit;
    case 53:
        IT01_PollText();
        if (((gProgressionKeys_03000000.pressed & 1) &&
             CURRENT_CONTEXT[157] > 30) || CURRENT_CONTEXT[157] > 90) {
            CURRENT_CONTEXT[157] = 0;
            IT01_ClearText();
            NEXT_STATE = RETURN_STATE;
            set_state(slot, RETURN_STATE);
        } else
            ++CURRENT_CONTEXT[157];
        goto shared_exit;
    case 54:
        /* A post-increment: the original re-extends the old byte
         * (lsls/lsrs #24) before the compare. */
        IT01_PollText();
        if (CURRENT_CONTEXT[157]++ > 15)
            set_state(slot, NEXT_STATE);
        goto shared_exit;
    case 40: {
        u8 *context;
        const u8 *definition;
        context = CURRENT_CONTEXT;
        definition = &DEFINITIONS[70U * *(u16 *)(node_from(context) + 32)];
        /* The definition byte read at both uses, the low part first: cse
         * reuses the QImode load, so the 56 test is an AND of a subreg that
         * regmove leaves alone and the AND goes into the constant register,
         * as in the original (a u32 local gives `ands value, 56`). */
        {
            u32 lo = definition[2] >> 6;
            u32 hi = definition[3];
            collection_index = ((hi & 15U) << 2) | lo;
        }
        /* Two tests with a store each: the original computes the state
         * address twice and shares only the final movs/strb. */
        if (SELECTION_FLAGS == 0) {
            set_state(slot, 86);
            goto shared_exit;
        }
        if ((definition[2] & 56U) != 16U) {
            set_state(slot, 86);
            goto shared_exit;
        }
        IT03_EmitInterfaceEvent(254);
        SAVE.entries[collection_index - 1].flags_9 |= 2;
        if ((u8)IP03_TestCollectionFlag(collection_index))
            IP03_ClearCollectionFlag(collection_index);
        IP03_StopSound(16);
        CURRENT_CONTEXT[0x686] = collection_index - 1;
        CURRENT_CONTEXT[0x687] = 255;
        CURRENT_CONTEXT[0x688] = 0;
        CURRENT_CONTEXT[0x685] = 3;
        IP03_ConfigureProgressionPanel(-1, 1);
        IP03_RefreshProgressionPanel();
        PREVIOUS_PANEL = 4;
        PANELS[PREVIOUS_PANEL].request = 1;
        IT01_ChangePanel(4, 11);
        RETURN_STATE = 41;
        NEXT_STATE = 45;
        set_state(slot, 46);
        goto shared_exit;
    }
    case 41:
        if (gProgressionKeys_03000000.pressed & 1) {
            IT01_PlaySound(100);
            set_state(slot, 42);
        }
        goto shared_exit;
    case 42:
        PROGRESSION_STATE_42_44(42)
    case 43: {
        u32 value;
        const u8 *definition43;
        value = (u8)(30U - CountStatusRecordsWithBits0And1());
        IP03_ConfigureProgressionPanel(0, 2);
        definition43 = CURRENT_DEFINITION;
        {
            u32 lo = definition43[2] >> 6, hi = definition43[3];
            IP03_SetProgressionPanelRecord(((hi & 15U) << 2) | lo, value);
        }
        PREVIOUS_PANEL = 4;
        PANELS[PREVIOUS_PANEL].request = 1;
        IT01_ChangePanel(4, 11);
        CURRENT_CONTEXT[0x685] = 0;
        RETURN_STATE = 44;
        NEXT_STATE = 47;
        set_state(slot, 46);
        goto shared_exit;
    }
    case 44:
        PROGRESSION_STATE_42_44(44)
    case 45:
        if (node_from(CURRENT_CONTEXT)[17] == 0) {
            set_state(slot, NEXT_STATE);
            NEXT_STATE = RETURN_STATE;
        }
        goto shared_exit;
    case 46:
        if (PANELS[PREVIOUS_PANEL].active == 0) {
            set_state(slot, NEXT_STATE);
            NEXT_STATE = RETURN_STATE;
        }
        goto shared_exit;
    case 47:
        if (gProgressionKeys_03000000.pressed & 1) {
            IT01_PlaySound(100);
            set_state(slot, NEXT_STATE);
            NEXT_STATE = RETURN_STATE;
        }
        goto shared_exit;
    case 85: {
        s32 position;
        s32 word;
        u32 cleared;
        node_from(CURRENT_CONTEXT)[169] = cleared = 0;
        node_from(CURRENT_CONTEXT)[174] = cleared;
        position = IP03_FindRecordPosition(
            *(u16 *)(node_from(CURRENT_CONTEXT) + 32));
        if (position == -1) {
            for (word = 0; word < 16; ++word)
                *(u32 *)unit_byte(4U * word, node_from(CURRENT_CONTEXT) + 36) = 0;
            IT01_ClearText();
            ((struct ProgressionRosterNode *)node_from(CURRENT_CONTEXT))->mode = ENTRY_NODE_MODE;
            record_context = CURRENT_CONTEXT;
            ((struct ProgressionRosterNode *)node_from(record_context))->record_id = 0;
            RETURN_STATE = 255;
            node_from(record_context)[169] = 0;
            node_from(CURRENT_CONTEXT)[173] = 0;
            context = CURRENT_CONTEXT;
            ((struct ProgressionRosterNode *)node_from(context))->value_166 = 0;
            if (node_from(context)[140] != 0)
                NEXT_STATE = 76;
            else
                NEXT_STATE = 255;
            /* One store per branch (the original's two address
             * computations; jump2 shares the last two insns). */
            set_state(slot, 83);
        } else {
            if (position == 0)
                node_from(CURRENT_CONTEXT)[172] = 1;
            IT01_ClearText();
            context = CURRENT_CONTEXT;
            ((struct ProgressionRosterNode *)node_from(context))->record_id = cleared;
            if (node_from(context)[140] != 0) {
                RETURN_STATE = 1;
                NEXT_STATE = 76;
            } else {
                RETURN_STATE = 1;
                NEXT_STATE = 1;
            }
            set_state(slot, 83);
        }
        goto shared_exit;
    }
    case 21:
        if ((u16)IT01_PollText() != 0) {
            INDICATOR_PHASE = 0;
            PREVIOUS_PANEL = 5;
            PANELS[PREVIOUS_PANEL].request = 2;
            IT01_ChangePanel(5, 11);
            NEXT_STATE = 29;
            set_state(slot, 87);
        }
        goto shared_exit;
    case 29: {
        s32 roster_index;
        u32 any_learned;
        u32 unit_job;
        const u8 *ability_group;
        s32 ability_count;
        /* A u8 post-increment: the original's (u8)(n + 1) comes before the
         * row address. */
        u8 learned_count;
        /* A u8: the original spills it (sp+100) and reloads it into r6,
         * which gives its 112-byte frame. */
        u8 ability_index;
        s32 equipment_index;
        u8 limit;
        u32 gained;
        s32 ability_entry;
        const u8 *unit;
        u8 *counter;
        u32 progress;
        u32 retained_flag;
        u32 threshold;
        u32 value;
        u32 low;
        /* The learned mark as a two-byte struct: an HImode pseudo (not
         * promoted to SImode like a u16 local), so its reload through r0 is
         * recorded in HImode and reload_cse_regs keeps the SImode 128 the AND
         * below loads again (the original's second movs r0, #128). */
        struct __attribute__((packed, aligned(2))) { u16 v; } mark;
        u32 retained_word;
        if (!(gProgressionKeys_03000000.pressed & 1))
            goto shared_exit;
        fill = 0;
        IT02_CpuSet((u16 *)&fill, CURRENT_CONTEXT + 0x4c4, 0x0100000c);
        CURRENT_CONTEXT[0x68c] = 0;
        CURRENT_CONTEXT[0x68d] = 0;
        for (roster_index = 0; roster_index < 8; ++roster_index) {
            LEARN_ROWS(CURRENT_CONTEXT)[roster_index].unit |= 0xff;
            LEARN_ROWS(CURRENT_CONTEXT)[roster_index].count = 0;
        }
        for (roster_index = 0; roster_index < CANDIDATE_COUNT; ++roster_index) {
            learned_count = 0;
            unit = (const u8 *)(PROGRESSION_ADDRESS_02000080_U +
                                264U * CANDIDATE_LIST[roster_index]);
            unit_job = unit[7];
            any_learned = 0;
            for (equipment_index = 0; equipment_index < 5; ++equipment_index) {
                value = unit_halfword(2U * equipment_index, unit + 42);
                if (value == 0)
                    continue;
                /* (ITEMS + value)->: the symbol is loaded after the shift
                 * (ITEMS[value] loads it first). */
                ability_group = ABILITY_GROUPS[(ITEMS + value)->bytes[29]].bytes;
                ability_count = ability_group[0];
                for (ability_entry = 0; ability_entry < ability_count;
                     ++ability_entry) {
                    if (ability_group_byte(2U * ability_entry, ability_group + 2) != unit_job)
                        continue;
                    ability_index = ability_group_byte(2U * ability_entry, ability_group + 3);
                    {
                        /* Row base first, then the index (the original's
                         * single adds r7, r0, r6). */
                        u8 *row = (u8 *)unit + 64;
                        counter = row + ability_index;
                    }
                    progress = *counter;
                    threshold = IP03_ResolveUnitAbilityRow(unit[6],
                                                         ability_index)[7];
                    if (progress == threshold + 128U)
                        continue;
                    low = progress & 127U;
                    /* The learned mark is a variable set here: the original
                     * keeps that 128 in r9 for the OR below, and the AND
                     * loads its own 128. */
                    mark.v = 128U;
                    /* An SImode AND (a u32 word, then the u8): a narrowed
                     * (u8)(progress & 128U) loads a QImode 128 that
                     * reload_cse_regs deletes as a no-op. */
                    retained_word = progress & 128U;
                    retained_flag = (u8)retained_word;
                    limit = (u8)threshold;
                    if (low >= limit)
                        continue;
                    /* The sum in SImode, low first: the trailing + 0 keeps
                     * convert from narrowing the (u8) sum to a QImode add
                     * (whose expansion swaps the operands, giving adds r0, r0,
                     * r2); the count's low byte is read as a byte. */
                    gained = (u8)(low + *(u8 *)&REWARD_COUNT + 0);
                    if (gained >= limit) {
                        any_learned = 1;
                        gained = (u16)(threshold | mark.v);
                        LEARN_ROWS(CURRENT_CONTEXT)[roster_index].abilities[learned_count++] =
                            ability_index;
                    }
                    *counter = gained | retained_flag;
                    IP03_RefreshUnitAbility((void *)unit, ability_index);
                }
            }
            {
                /* The flag row base first, then the index (the original
                 * adds 0x4c4 to the context before the roster index). */
                u8 *learned_flags = CURRENT_CONTEXT + 0x4c4;
                learned_flags[roster_index] = any_learned;
            }
            if (learned_count != 0) {
                LEARN_ROWS(CURRENT_CONTEXT)[roster_index].unit =
                    CANDIDATE_LIST[roster_index];
                LEARN_ROWS(CURRENT_CONTEXT)[roster_index].count = learned_count;
            }
        }
        CURRENT_CONTEXT[133] = 0;
        set_state(slot, 30);
        goto shared_exit;
    }
    case 30: {
        s32 learner;
        const u8 *learned_unit;
        u8 next = 27;
        for (learner = CURRENT_CONTEXT[133]; learner < CANDIDATE_COUNT; ++learner) {
            if (CURRENT_CONTEXT[0x695U + 36U * learner] != 0) {
                u8 cleared;
                learned_unit = (const u8 *)(PROGRESSION_ADDRESS_02000080_U +
                                    264U * CANDIDATE_LIST[learner]);
                {
                    u8 *learner_slot = CURRENT_CONTEXT + 133;
                    cleared = 0;
                    *learner_slot = learner;
                }
                IP03_ShowLearnedUnit();
                IT03_EmitInterfaceEvent(111);
                IT01_ChangePanel(6, 2);
                learner_context = CURRENT_CONTEXT;
                *(const u8 **)(learner_context + 0x690) = learned_unit;
                learner_context[0x68d] = cleared;
                CURRENT_CONTEXT[0x68c] = learner;
                next = 31;
                break;
            }
        }
        set_state(slot, next);
        goto shared_exit;
    }
    case 31: {
        const u8 *unit;
        u32 index;
        const u8 *record;
        u8 *entry_byte;
        const u8 *count_byte;
        u8 *text;
        u8 *name_text;
        u8 *vram;
        ability_context = CURRENT_CONTEXT;
        index = ability_context[0x68c];
        entry_byte = ability_context + 0x68d;
        count_byte = ability_context + 36U * index + 0x695;
        if (*entry_byte >= *count_byte) {
            state = 32;
            goto advance_message_unit;
        }
        /* The two text buffers right after the count test (cse computes
         * the second as the first + 0x100, as in the original). */
        text = gProgressionText_02003CB0[0];
        name_text = gProgressionText_02003CB0[1];
        named_unit = (const u8 *)(PROGRESSION_ADDRESS_02000080_U +
                            264U * CANDIDATE_LIST[index]);
        ability_index = LEARN_ROWS(ability_context)[index].abilities[(*entry_byte)++];
        unit_name = IP03_GetUnitName(named_unit, 0);
        IP03_FormatThreeStrings(name_text, unit_name,
            (const u8 *)PROGRESSION_ADDRESS_083917FA, gProgressionTexts_085668B0[75]);
        unit = *(const u8 **)(CURRENT_CONTEXT + 0x690);
        record = IP03_ResolveUnitAbilityRow(unit[6], ability_index);
        ability_name = gContentPointers_085567F0[*(const u16 *)record];
        IP03_FormatFourStrings(text,
            name_text, (const u8 *)PROGRESSION_ADDRESS_083917FA,
            ability_name, (const u8 *)PROGRESSION_ADDRESS_083917FD);
        IT01_PlaySound(103);
        IT01_WaitForVBlank();
        /* The VRAM row as a local set before each render (the original
         * copies it into r1 from r7 at each call). */
        vram = (u8 *)0x0600c9e0;
        tile_fill = 0;
        IT02_CpuSet((u16 *)&tile_fill, vram, 0x01000700);
        IT01_RenderText(CURRENT_CONTEXT + 0xc4c, vram,
                         name_text, 5, 1);
        IP03_FormatTwoStrings(text, ability_name,
                              (const u8 *)PROGRESSION_ADDRESS_083917FD);
        vram = (u8 *)0x0600cfe0;
        IT01_RenderText(CURRENT_CONTEXT + 0xc4c, vram,
                         text, 5, 1);
        WAIT_COUNTER = 120;
        NEXT_STATE = 31;
        set_state(slot, 82);
        goto shared_exit;
    }
    case 32:
advance_message_unit:
        PROGRESSION_STATE_32_33(32)
    case 33:
        PROGRESSION_STATE_32_33(33)
    case 27:
        PREVIOUS_PANEL = 5;
        set_state(slot, 68);
        /* An if/else: each arm loads the NEXT_STATE address. */
        if ((u8)GetGameFlag(0x203) != 0)
            NEXT_STATE = 28;
        else
            NEXT_STATE = 58;
        goto shared_exit;
    case 28:
        if (SELECTION_MODE == 2)
            set_state(slot, 58);
        else {
            IT01_PlaySound(101);
            IP03_RefreshSelectionRecord();
            IP03_ShowProgressionRecord(CURRENT_RECORD, 0);
            PREVIOUS_PANEL = 5;
            PANELS[PREVIOUS_PANEL].request = 1;
            IT01_ChangePanel(5, 11);
            NEXT_STATE = 35;
            set_state(slot, 87);
        }
        goto shared_exit;
    case 35: {
        u32 index;
        PROGRESSION_FLAGS = 0;
        counter_high = SAVE.counter_high;
        if (counter_high <= 98) {
            u32 low = SAVE.counter_low;
            /* The definition byte in index's register, the sum in low's. */
            index = CURRENT_DEFINITION[42];
            index = (u8)(low + index);
            if (index > 99) {
                index = (u8)IP03_UnsignedRemainder(index, 100);
                counter_high = (u8)(counter_high + 1);
                PROGRESSION_FLAGS = 1;
            }
            /* One-trip loops weight these stores' address references, so
             * &counter_low and &counter_high outrank the flags address. */
            do { SAVE.counter_high = counter_high; } while (0);
            do { SAVE.counter_low = index; } while (0);
        } else
            SAVE.counter_low = 0;
        if (PROGRESSION_FLAGS & 1) {
            IT03_SetAudioParameter(1, 8);
            IP03_ShowProgressionIncrease();
            IT03_EmitInterfaceEvent(87);
            PROGRESSION_THRESHOLDS = (const u8 *)&gAmountRecords10[counter_high];
            IP03_ActivateProgressionRules(1);
            IP03_RefreshProgressionRules();
            IT01_ChangePanel(6, 2);
            WAIT_COUNTER = 160;
            NEXT_STATE = 36;
            set_state(slot, 82);
        } else {
            PROGRESSION_THRESHOLDS = (const u8 *)gAmountRecords10;
            IP03_ActivateProgressionRules(0);
            WAIT_COUNTER = 1;
            set_state(slot, 37);
        }
        goto shared_exit;
    }
    case 36:
        WAIT_COUNTER = 0;
        IT01_PlaySound(105);
        PREVIOUS_PANEL = 6;
        IT01_ChangePanel(6, 10);
        NEXT_STATE = 37;
        set_state(slot, 87);
        goto shared_exit;
    case 37:
        wait = WAIT_COUNTER + 1;
        WAIT_COUNTER = wait;
        if ((u16)wait == 1) {
            IP03_ShowProgressionRecord(CURRENT_RECORD, PROGRESSION_FLAGS);
            IT01_ChangePanel(5, 2);
            goto shared_exit;
        }
        WAIT_COUNTER = wait + 1;
        if ((u16)wait <= 30)
            goto shared_exit;
        WAIT_COUNTER = 0;
        IT03_EmitInterfaceEvent(66);
        IP03_ApplyProgressionThreshold(CURRENT_DEFINITION, &PROGRESSION_FLAGS, 1, 2, PROGRESSION_THRESHOLDS[0]);
        IP03_ApplyProgressionThreshold(CURRENT_DEFINITION, &PROGRESSION_FLAGS, 2, 4, PROGRESSION_THRESHOLDS[1]);
        IP03_ApplyProgressionThreshold(CURRENT_DEFINITION, &PROGRESSION_FLAGS, 3, 8, PROGRESSION_THRESHOLDS[2]);
        IP03_ApplyProgressionThreshold(CURRENT_DEFINITION, &PROGRESSION_FLAGS, 4, 16, PROGRESSION_THRESHOLDS[3]);
        IP03_ApplyProgressionThreshold(CURRENT_DEFINITION, &PROGRESSION_FLAGS, 5, 32, PROGRESSION_THRESHOLDS[4]);
        IP03_ApplyProgressionThreshold(CURRENT_DEFINITION, &PROGRESSION_FLAGS, 6, 64, PROGRESSION_THRESHOLDS[5]);
        IP03_ApplyProgressionThreshold(CURRENT_DEFINITION, &PROGRESSION_FLAGS, 7, 128, PROGRESSION_THRESHOLDS[6]);
        IP03_ApplyProgressionThreshold(CURRENT_DEFINITION, &PROGRESSION_FLAGS, 8, 256, PROGRESSION_THRESHOLDS[7]);
        if ((PROGRESSION_FLAGS & 510U) != 0) {
        reward37 = (u16)IP03_ResolveThresholdReward((u8 *)&reward_category);
        if (reward37 != 0) {
            IT03_SetAudioParameter(1, 8);
            IP03_ShowThresholdReward(reward37, reward_category);
            IT03_EmitInterfaceEvent(111);
            PREVIOUS_PANEL = 6;
            IT01_ChangePanel(6, 2);
            WAIT_COUNTER = 160;
            NEXT_STATE = 38;
            set_state(slot, 82);
        } else {
            IT03_SetAudioParameter(1, 8);
            IP03_ShowThresholdIncrease();
            IT03_EmitInterfaceEvent(87);
            PREVIOUS_PANEL = 6;
            IT01_ChangePanel(6, 2);
            WAIT_COUNTER = 160;
            NEXT_STATE = 38;
            set_state(slot, 82);
        }
        } else
            set_state(slot, 39);
        goto shared_exit;
    case 38:
        IT03_EmitInterfaceEvent(87);
        IT01_PlaySound(105);
        IT01_ChangePanel(PREVIOUS_PANEL, 10);
        WAIT_COUNTER = 10;
        NEXT_STATE = 39;
        set_state(slot, 82);
        goto shared_exit;
    case 39:
        IP03_ShowProgressionRecord(CURRENT_RECORD, PROGRESSION_FLAGS);
        IT01_ChangePanel(5, 2);
        WAIT_COUNTER = 60;
        NEXT_STATE = 57;
        set_state(slot, 82);
        goto shared_exit;
    case 57:
        if (gProgressionKeys_03000000.pressed & 1) {
            PREVIOUS_PANEL = 5;
            NEXT_STATE = 58;
            set_state(slot, 68);
        }
        goto shared_exit;
    case 82: {
        u32 value;
        if (WAIT_COUNTER != 0)
            --WAIT_COUNTER;
        value = WAIT_COUNTER;
        if (value <= 60 &&
            (value == 0 || (gProgressionKeys_03000000.pressed & 1)))
            set_state(slot, NEXT_STATE);
        goto shared_exit;
    }
    case 83:
        if ((u16)IT01_PollText() != 0)
            set_state(slot, NEXT_STATE);
        goto shared_exit;
    case 87:
        PROGRESSION_STATE_87_253(87)
    case 34:
        if (PANELS[PREVIOUS_PANEL].active == 0) {
            IT03_EmitInterfaceEvent(66);
            set_state(slot, NEXT_STATE);
        }
        goto shared_exit;
    case 68:
        PROGRESSION_STATE_68_69(68)
    case 69:
        PROGRESSION_STATE_68_69(69)
    case 253:
        PROGRESSION_STATE_87_253(253)
    case 76:
        IP03_ResetInterface();
        set_state(slot, 77);
        goto shared_exit;
    case 78:
        /* The function-scope state variable: a global pseudo that takes r4
         * in the original (the reload registers after it start at r5). */
        NEXT_STATE_AT_ADDRESS = RETURN_STATE;
        state = RETURN_STATE;
        set_state(slot, state);
        goto shared_exit;
    case 79:
        set_state(slot, 80);
        goto shared_exit;
    case 81: {
        /* A block local here: local-alloc gives it r2, as in the original. */
        u8 resumed;
        NEXT_STATE_AT_ADDRESS = RETURN_STATE;
        resumed = RETURN_STATE;
        set_state(slot, resumed);
        goto shared_exit;
    }
    case 255:
        {
            /* One zero for the four node clears (the original stores r1 at all
             * four; a plain 0 gives the halfword stores their own constant). */
            u8 cleared;
            node_from(CURRENT_CONTEXT)[169] = cleared = 0;
            node_from(CURRENT_CONTEXT)[173] = cleared;
            context255 = CURRENT_CONTEXT;
            ((struct ProgressionRosterNode *)node_from(context255))->record_id = cleared;
            *(u16 *)(node_from(context255) + 166) = cleared;
        }
        SAVE.flag_3c2b = 0;
        SceneHelper_080C9574(69, 0);
        IT02_SelectionSound(12);
        if (SELECTION_MODE == 0)
            node_from(CURRENT_CONTEXT)[172] = 0;
        IT03_RefreshCurrency();
        IP03_ResetInterface();
        node_from(CURRENT_CONTEXT)[0] |= 0x20;
        node_from(CURRENT_CONTEXT)[0] |= 0x40;
        PANELS[3].style = 5;
        PANELS[2].style = 5;
        {
            /* The context plus 1208 first, then the slot, as in the original. */
            u8 *slot_flags = CURRENT_CONTEXT + 1208U;
            slot_flags[slot] = 0;
        }
        break;
    }

shared_exit:
    if (SERVICE_ENABLED != 0)
        IT01_ServiceText();
    /* A u32 copy used as its low byte: the original tests the byte shifted
     * up (lsls #24) and draws from that shifted value (lsrs #28). */
    phase = INDICATOR_PHASE;
    if ((u8)phase != 0) {
        IP03_DrawIndicator((const u8 *)PROGRESSION_ADDRESS_083919EE, 112,
            ((u8)phase >> 4) + 158, 0, 0, 0, 0, 1, 0, 0, 0);
        /* The draw helper may have changed the byte: increment it in memory
         * (the store comes before the zero extension of the compare). */
        if ((u8)++INDICATOR_PHASE > 40)
            INDICATOR_PHASE = 1;
    }
}
