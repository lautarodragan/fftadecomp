/* 0x080B5A08 AdvanceActionDecision: the battle command/target decision
 * state machine. RECORD->flow.selector picks the step; PushState saves the
 * running step on a small continuation stack and PopState resumes it.
 *
 * [0x080B5A08, 0x080B7C2C), 8,740 bytes.  Plain C: no inline asm, no register
 * variables.  Callee and data bindings are in asm/interfaces/080b5a08.s.
 *
 * Fresh plain-C reconstruction (lane 53) from the disassembly, taken to exact
 * by lanes 54-58 and 64. Disclosed levers:
 * - the cursor publication at 0x0200F390 is one structure; a few readers take
 *   the low byte of its cell (CURSOR_TILE_X/Y) or go through its address
 *   (CURSOR_CELL), as the original's byte loads and +40 anchored accesses show;
 * - PushState is a macro on the frame pointer (the inline function materializes
 *   the next selector early and loses the just-stored selector);
 * - shared tails (buzzer, confirm sound) are labels where the original has one
 *   copy, and written out where it keeps a copy per site; the pop tail is
 *   written out at every site (lane 56, see below);
 * - (lane 54) the highlight loop passes its state as `(u16)state` from a u32
 *   parameter (the original's hoisted 9 << 16); the palette copies go through
 *   local palette and copy-cell pointers; the fade loop's inner counter reuses
 *   the function-scope coordinate_x (it is spilled as in the original) and
 *   reads the fade factor inside the first product; case 0's automatic branch
 *   jumps to the confirm sound tail; most node pointers are block-locals;
 *   case 5's slot offset 6 is a local (hoisted into r6 as in the original);
 *   case 6's kind is copied into a second block-local after the kind 4 test;
 * - (lane 56) every `return 0` in the body is `goto done` to a single
 *   `return 0` after the switch, so the return jumps land on one shared
 *   `movs r0, #0` before jump2's cross-jumping, as the original's do;
 * - (lane 56) every pop site writes `PopState(&record->flow); goto done;`
 *   out, with no label on case 6's copy: jump2 cross-jumps each copy into
 *   case 6's through a label it creates, and jumps redirected to a created
 *   label do not cross-jump with each other (the original keeps cases 17
 *   and 18 separate; case 18 no longer needs its own member variable);
 * - (lane 56) cases 28/29 store a wait count preset to the long value and
 *   overwritten by the short one; case 14's readiness test is a u8 inline
 *   helper (with a u32 local or s32 helper the 0/1 join is threaded away);
 *   case 20's x is read into an s32 (an s16 local shares one ldrh with the
 *   x >> 5 argument; the original reads it again with ldrsh); case 10 kind
 *   1's facing is an s32 (the original loads it with ldrsb); case 6 kind 4
 *   reads action, equipment, source and then the points address into locals
 *   before the capture setup and passes the same points pointer on to
 *   BuildExchangeList (the original keeps it in r4 across VisitContext);
 *   case 6's step facing is a u8 local passed to BuildCoordinateList's s8
 *   direction parameter (the callee, src/battle/080b4a1c.c, defines it s8;
 *   the original caller sign-extends the argument); the step's next selector is an if/else with a
 *   store per arm; the member refresh loops of cases 30 and 10 take the
 *   count and list into locals, tested before the loop copies them (the
 *   original's `adds r5, r1, #0; adds r4, r0, #0` after the test), and
 *   case 5's slot loop likewise; case 9's
 *   point scan the same way: &point_count, the points cursor, the count,
 *   the entry test, then copies of the target cell for the do/while; case
 *   6's step reads the primary node into a block-local at each of its three
 *   reads and narrows the turn direction at the compare (after the reload of
 *   the node, as the original orders it);
 * - (lane 58) FindPendingTarget reads its source node inside a do/while (0),
 *   a one-trip loop whose depth weights the node's references, so global
 *   allocation ranks it ahead of the function-wide &program_index pseudo (in
 *   the original the node takes r7 and &program_index r9);
 * - (lane 58) case 9 kind 1's two mask tests (`flags & kind`, `flags &
 *   mode_bit`) each sit in a do/while (0) with the mask cast to u16: the
 *   loop depth weights the masks' references (mode_bit takes r7 ahead of the
 *   &action pseudo, &action r9), and with the flags operand a subreg regmove
 *   ties the and's result to the dying mask (`ands r6, r0`, `ands r7, r0`).
 *   The mode_bit test jumps out of its loop to the store of 4 (with the
 *   stores inside the loop, busy and the saved_mode address are weighted
 *   too);
 * - (lane 58) case 9 publishes its result cells through a PublishCell macro
 *   (a do/while around StorePackedPoint); matching_coordinate's list scan is
 *   a `for (;;)` whose exit test stores the reset selection and breaks (the
 *   original's loop keeps its invariant addresses inside the loop and
 *   duplicates the exit store at the entry test, as this form does);
 * - (lane 58) case 8's corner mode is an s32 local set to 2 at the top of the
 *   case and passed to the u8 parameter (the original's hoisted, unfolded
 *   `2 << 24` and the `lsrs #24` in the loop) and its point loop is an
 *   up-counting `for (i = 0; i < point_count; i++, point++)` that loop.c
 *   reverses into the original's down-counting copy of the count;
 * - (lane 58) the fade loop addresses the palette by byte offset from an
 *   up-counting cell index starting at 2 (`(u8 *)palette + (cell * 2 +
 *   bank * 32)`, and + 192 for the faded copy): gcse hoists `bank << 5` and
 *   inserts `bank + 1` right after it, loop.c reverses the counter to the
 *   original's 13..0 and strength-reduces both addresses into the original's
 *   stepping pointers with the +4/+196 in their inits; the function-scope
 *   coordinate_x counter is gone;
 * - (lane 64) the fade loop reads each colour through a halfword pointer,
 *   `*source & 0x3e0`, `*source & 0x7c00` and `(u16)full & *source`: all
 *   three ands are then done in HImode, so the colour is one HImode pseudo
 *   and both operands of each and are paradoxical subregs.  regmove only
 *   copies a REG operand into a two-address insn's output, so it leaves the
 *   green and alone, and local-alloc ties the dying HImode mask to the
 *   result (the mask is built in a reload register and moved into it:
 *   `movs r3, #248; lsls r3, #2; adds r0, r3, #0; ands r0, r1`, as in the
 *   original).  With a promoted u16 colour local the colour is an SImode
 *   REG, which regmove copies into the output instead;
 * - (lane 58) case 9's transition start is `(s16)((selection.x << 5) + 16)`:
 *   with a shift the narrowing conversion is done in 16 bits (convert.c
 *   passes truncation through a constant left shift but not through `* 32`),
 *   so the packed word is shifted without the halfword's zero extension, as
 *   in the original; case 6 stores the capture's `out` through the scratch
 *   object and the rest through the capture pointer (the original's sp and
 *   r7 addressing);
 * - (lane 58) case 26 reads the request twice through a pointer to the
 *   action's definition (the original loads the table base after the
 *   multiply, with the action copied first). */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct BattleNode {
    void *unit;
    u32 field04;
    s16 x, height, y;
    u8 field0e[16];
    u8 state;
    s8 direction;
    u8 field20[96];
    void *context;
};
struct ExchangeList {
    void *context;
    struct BattleNode *nodes[13];
    u8 saved_states[13];
    u8 node_marks[13];
    u8 field52[3];
    s8 selected;
    s8 count;
    u8 field57[73];
};
/* Rows start at byte274, not the compiler's default four-byte alignment. */
struct GridPoint { u8 x, y, height, field03; } __attribute__((packed));
/* One observed control frame: shared base +0 selector, +2 depth, +4 entries. */
struct ContinuationFrame { u16 selector, depth; u16 entries[34]; };
struct ActionDecision {
    struct BattleNode *primary, *first, *second, *temporary, *saved;
    struct BattleNode *members[13];
    u8 member_count, saved_direction;
    u8 field4a[2];
    struct ExchangeList list;
    u16 action, equipment;
    u8 fieldf0[4];
    u8 parameter, saved_mode;
    s8 program_index;
    u8 fieldf7;
    u8 options[4];
    u16 program[4];
    u8 fade_tick;
    s8 fade_factor;
    u8 fade_increment, fade_cycles;
    u8 variant, result_x, result_y, requested_x, requested_y;
    u8 field10d, wait_count, field10f;
    s16 point_count;
    struct GridPoint points[1024];
    u16 flags, delay, field1116;
    struct ContinuationFrame flow;
};
/* These array extents describe the allocation's physical spacing. They do not
 * establish a natural count domain or authorize a capacity clamp. */
#define OFFSET_CHECK(type, field, offset) \
    typedef char check_##type##_##field[((u32)&((struct type *)0)->field == (offset)) ? 1 : -1]
OFFSET_CHECK(BattleNode, state, 30);
OFFSET_CHECK(BattleNode, context, 128);
OFFSET_CHECK(ExchangeList, selected, 85);
OFFSET_CHECK(ExchangeList, count, 86);
OFFSET_CHECK(ActionDecision, list, 76);
OFFSET_CHECK(ActionDecision, action, 236);
OFFSET_CHECK(ActionDecision, program_index, 246);
OFFSET_CHECK(ActionDecision, points, 274);
OFFSET_CHECK(ActionDecision, flags, 0x1112);
OFFSET_CHECK(ActionDecision, flow, 0x1118);
OFFSET_CHECK(ContinuationFrame, selector, 0);
OFFSET_CHECK(ContinuationFrame, depth, 2);
OFFSET_CHECK(ContinuationFrame, entries, 4);
typedef char check_record_size[sizeof(struct ActionDecision) == 0x1160 ? 1 : -1];

/* A map-cell position (x, height, y) as the cursor publishes it. */
struct PackedPoint { u16 x, height, y, pad; };
typedef char check_packed_point_size[sizeof(struct PackedPoint) == 8 ? 1 : -1];
struct EntryMetadata { u16 copy_high[8]; };
struct ActionRequest { void *unit; u8 x, y, target_x, target_y; u16 action, equipment; };
struct Capture { struct BattleNode *source; struct GridPoint *out; u32 count; u16 action, equipment; };
/* Original SP20 scratch: byte OUT/request starts at0; visitor starts at4.
 * The owners are mutually exclusive source paths, not simultaneous objects. */
union ActionScratch {
    struct ActionRequest request;
    struct { u32 field00; struct Capture capture; } visitor;
    u8 slot;
};
OFFSET_CHECK(Capture, count, 8);
typedef char check_action_scratch[sizeof(union ActionScratch) == 20 ? 1 : -1];

u8 ReadCellHeight(u8, u8);
void EvaluateCellCorners(u8, u8, u8);
u32 IsSharedSelectorThree(void);
void SetSharedUpdateTwo(void);
void ResetContinuationBuffers(void);
u16 ReadUnitSlot(void *, u8 *);
void SetHighlightModes(u8, u8);
void RunDisplaySetup(void);
void SetCursorMode(void *, u8);
s32 ServiceManagedResult(void);
u32 GetManagedResultCode(void);
void BeginActionChoice(void);
void ResetManagedHalfwords(void);
void RequestFlaggedAction(u16);
void *CreateUnitTask(void *, u16);
u32 ReadUnitTaskState(void *);
void CloseUnitTask(void *);
void NotifyWorkspaceEnded(void);
void *GetUnitTask(u32);
void BeginCoordinateTransition(s16, s16, s16);
u32 PollCoordinateTransition(void);
void ApplyEntityOperation(struct BattleNode *, u32, s32, u32);
struct BattleNode *FindActor(void *, s32, s32);
void VisitContext(void *, u32 (*)(struct BattleNode *, struct Capture *), struct Capture *);
u32 ExchangeNodeState(struct BattleNode *, u32);
void SetContextFlag(void *, u32);
void RefreshNodeStatus(struct BattleNode *);
s32 DirectionFromDelta(s32, s32);
u32 QueryCursorUnitFlags(void);
void StoreDirectionParameter(u32);
void InitializeDirection(struct BattleNode *, s32, s32, s32, s32);
s32 PollDirection(u32, u32);
void BeginBattleTransition(void);
u8 QueryMemberList(struct BattleNode *, struct BattleNode *, struct BattleNode **, u8);
u32 BuildCoordinateList(struct ActionRequest *, s8, u8, struct GridPoint *);
u8 PendingEffect(void *, void *, u16, u16);
void BuildExchangeList(void *, struct BattleNode *, struct ExchangeList *, struct GridPoint *, s32, u16, u16, u8, u8);
void StepListColors(struct ExchangeList *, u32);
u32 AdvanceListSelection(struct ExchangeList *, u32, s32, s32);
u32 TestPairCode(struct BattleNode *, struct BattleNode *, u16);
void PreparePairTasks(struct BattleNode *, struct BattleNode *, u16, u16, u8, u8);
void RefreshCursorActor(void *, u8, u8);
u32 PendingArea(struct BattleNode *, u8, u8, u16, u16);
u32 ReadAdvanceMode(void);
u8 ReadGameFlag(u16);
void PlaySound(u32);
s32 SignedDivide(s32, s32);
u32 CaptureCoordinates(struct BattleNode *, struct Capture *);
/* The existing indirect-call veneers forward these exact argument registers.
 * The callback-cell load stays at the individual source callsite. */
void CallClear(void *, u32, void (*)(void *, u32));
void CallCopy(void *, const void *, u32, void (*)(void *, const void *, u32));

/* The palette buffer, 16 colors per row. Rows 6-8 hold faded copies of
 * rows 0-2; row 9 is reloaded from row 15 for the target highlight. */
extern u16 data_03003A60[][16];
#define ADDR_0836D4B8 0x0836d4b8
#define ADDR_0836D4BC 0x0836d4bc
/* 28-byte action definitions; +22 names the flagged request to start. */
struct ActionDefinition { u8 field00[22]; u16 request; u8 field18[4]; };
extern const struct ActionDefinition data_0855187C[];


/* Save the running selector on the continuation stack and run NEXT. */
#define PushState(flow, next) \
    ((flow)->entries[(flow)->depth++] = (flow)->selector, (flow)->selector = (next))

/* Resume the most recently saved selector. */
static inline void PopState(struct ContinuationFrame *flow)
{
    u32 depth = flow->depth - 1u;
    flow->depth = depth;
    flow->selector = flow->entries[(u16)depth];
}

/* The cursor publication: the current and target cells are copied whole. */
struct CursorPointState {
    u8 field00[28];
    u8 mode_state[4];
    u8 mode;
    u8 field21[5];
    u8 dirty, field27;
    struct PackedPoint current, target;
};
extern struct CursorPointState data_0200F390;
/* Some readers take only the low byte of the published cursor cell. */
#define CURSOR_CELL (&data_0200F390.current)
#define CURSOR_TILE_X (*(u8 *)&data_0200F390.current.x)
#define CURSOR_TILE_Y (*(u8 *)&data_0200F390.current.y)
struct MarkerState { u8 field00[8]; u8 marker_x; s8 marker_y; u8 field0a[2]; };
extern struct MarkerState data_02010050;
#define StorePackedPoint(point) do { \
    data_0200F390.target = (point); \
    data_0200F390.current = (point); \
    data_0200F390.dirty = 1; \
} while (0)
/* Publish the cell (x, y) with its map height. Its do/while nests the
 * stores one loop deeper than StorePackedPoint alone, which the original's
 * local allocation in case 9 reflects (lane 58). */
#define PublishCell(point, cell_x, cell_y) do { \
    (point).x = (cell_x); \
    (point).y = (cell_y); \
    (point).height = ReadCellHeight((u8)(point).x, (u8)(point).y); \
    StorePackedPoint(point); \
} while (0)
#define PublishPoint(node_value, point) do { \
    const struct BattleNode *publish_node = (node_value); \
    (point).x = publish_node->x >> 5; \
    (point).y = publish_node->y >> 5; \
    (point).height = publish_node->height >> 4; \
    StorePackedPoint(point); \
} while (0)

/* These three callers consume only the published cursor state. The packed
 * temporary belongs to that inline publication, not to the controller. */
static inline void PublishNodePoint(const struct BattleNode *node)
{
    struct PackedPoint point;
    PublishPoint(node, point);
}

/* The unit at (x, y) if the current action has a pending effect on it.
 * The source node is read inside a do/while (0): the one-trip loop weights
 * its references by loop depth, so global allocation ranks the node ahead of
 * the function-wide &program_index pseudo (the original gives the node r7 in
 * case 10 and &program_index r9; see the file header). */
static inline struct BattleNode *FindPendingTarget(struct ActionDecision *record, u8 x, u8 y)
{
    u16 action = record->action;
    u16 equipment = record->equipment;
    struct BattleNode *source;
    struct BattleNode *target;
    struct BattleNode *found;
    do {
        source = record->primary;
    } while (0);
    target = FindActor(source->context, (s8)x, (s8)y);
    if (target != 0 && (u8)PendingEffect(source->unit, target->unit, action, equipment) != 0)
        found = target;
    else
        found = 0;
    return found;
}

/* Give the listed nodes (or only ONLY, when set) the highlight STATE. */
static inline void HighlightListNodes(struct ExchangeList *list, struct BattleNode *only, u32 state)
{
    s32 i;
    for (i = 0; i < list->count; i++) {
        if (only == 0 || list->nodes[i] == only) {
            ExchangeNodeState(list->nodes[i], (u16)state);
            list->node_marks[i] = 0;
        }
    }
}

/* Collect the cells SOURCE can reach with the current action into
 * CAPTURE->out, which the caller has set (CAPTURE->count is the number of
 * points). The caller stores `out` through the scratch object itself: the
 * original addresses that store from sp and the others from the capture
 * pointer. */
static inline void CollectPoints(struct Capture *capture,
                                u16 action, u16 equipment, struct BattleNode *source)
{
    capture->count = 0;
    capture->source = source;
    capture->action = action;
    capture->equipment = equipment;
    VisitContext(source->context, CaptureCoordinates, capture);
}

/* Whether both unit tasks are idle (state 3, ignoring bit 4) or absent. The
 * narrow return type is observed to matter: with an s32 helper or a u32 local
 * the `return 0` arm is threaded past case 14's test (the original keeps the
 * 0/1 join in r0). */
static inline u8 UnitTasksReady(void)
{
    if ((GetUnitTask(1) != 0 && ((u8)ReadUnitTaskState(GetUnitTask(1)) & ~0x10) != 3)
     || (GetUnitTask(0) != 0 && ((u8)ReadUnitTaskState(GetUnitTask(0)) & ~0x10) != 3))
        return 0;
    return 1;
}

u32 AdvanceActionDecision(struct ActionDecision *record, u32 first_input,
                          u32 second_input)
{
    u16 input = first_input;
    u16 secondary = second_input;
    s32 count, result;
    s32 direction;
    struct BattleNode *node;
    union ActionScratch scratch;

    if (record->flags & 0xc0) {
        if (record->delay <= 15)
            record->delay++;
        else if (record->flags & 0x80) {
            record->flags &= ~0x80;
            ResetManagedHalfwords();
        }
        if ((u16)ServiceManagedResult() != 0)
            record->flags &= ~0x40;
    }
    if (record->flags & 0x20)
        StepListColors(&record->list, 9);
    if (record->flags & 0x10) {
        record->fade_tick--;
        if ((s8)record->fade_tick <= 0) {
            record->fade_factor += record->fade_increment;
            if (record->fade_factor <= 0) {
                record->fade_factor = 0;
                record->fade_increment = 8;
                record->fade_cycles--;
                if (record->fade_cycles == 0) {
                    record->fade_cycles = 2;
                    record->fade_tick = 24;
                }
            }
            if (record->fade_factor > 30) {
                record->fade_factor = 31;
                record->fade_increment = (u8)-8;
            }
            if ((s8)record->fade_tick == 0) {
                s32 bank;
                u16 (*palette)[16] = data_03003A60;
                for (bank = 0; bank <= 2; bank++) {
                    s32 full = 31;
                    s32 cell;
                    for (cell = 2; cell < 16; cell++) {
                        const u16 *source = (const u16 *)((u8 *)palette + (cell * 2 + bank * 32));
                        s32 red = (u16)full & *source;
                        s32 green = (*source & 0x3e0) >> 5;
                        s32 blue = (*source & 0x7c00) >> 10;
                        s32 factor;
                        red += SignedDivide((full - red) * (factor = record->fade_factor), 31);
                        green += SignedDivide((full - green) * factor, 31);
                        blue += SignedDivide((full - blue) * factor, 31);
                        if (red > 30) red = 31;
                        if (green > 30) green = 31;
                        if (blue > 30) blue = 31;
                        *(u16 *)((u8 *)palette + (cell * 2 + bank * 32) + 192) = red | ((u32)green << 5) | ((u32)blue << 10);
                    }
                }
                record->fade_tick = 4;
            }
        }
    }
    if (record->flags & 0x80) goto done;
    if (record->flags & 1) {
        secondary = 0;
        input &= 1;
        if (ReadGameFlag(13) != 0 && (u8)ReadAdvanceMode() == 2)
            input |= 1;
        if ((s8)record->wait_count != 0) {
            if (--record->wait_count == 0) input = 1;
        } else
            input |= 1;
    }

    switch (record->flow.selector) {
    case 26:
        if (record->action != 0) {
            const struct ActionDefinition *definition = &data_0855187C[record->action];
            if (definition->request != 0) {
                RequestFlaggedAction(definition->request);
                record->flags |= 0x40;
                record->delay = 0;
            }
        }
        { PopState(&record->flow); goto done; }
    case 31: {
        if (record->flags & 0x20) {
            struct ExchangeList *list = &record->list;
            s32 member_index;
            for (member_index = 0; member_index < list->count; member_index++)
                ExchangeNodeState(list->nodes[member_index], list->saved_states[member_index]);
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x20;
        }
        if (record->primary->direction != record->saved_direction)
            ApplyEntityOperation(record->primary, 10, (s8)record->saved_direction, 0);
        PublishNodePoint(record->primary);
        return 2;
    }
    case 30:
        if (record->flags & 0x10) {
            {
                s32 total = record->member_count;
                struct BattleNode **members = record->members;
                if (total != 0) {
                    struct BattleNode **member = members;
                    count = total;
                    do {
                        RefreshNodeStatus(*member++);
                    } while (--count != 0);
                }
            }
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x10;
        }
        if (record->flags & 0x20) {
            struct ExchangeList *list = &record->list;
            s32 member_index;
            for (member_index = 0; member_index < list->count; member_index++)
                ExchangeNodeState(list->nodes[member_index], list->saved_states[member_index]);
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x20;
        }
        return 1;
    case 20:
        {
            s32 x = record->temporary->x;
            u32 height = (u8)ReadCellHeight((u8)(record->temporary->x >> 5),
                                           (u8)(record->temporary->y >> 5));
            BeginCoordinateTransition(x, height << 4, record->temporary->y);
            record->flow.selector = 21;
            goto done;
        }
    case 21:
        if (PollCoordinateTransition() != 0) goto done;
        { PopState(&record->flow); goto done; }
    case 13:
        CloseUnitTask(GetUnitTask(1));
        CloseUnitTask(GetUnitTask(0));
        record->flow.selector = 14;
        goto done;
    case 14: {
        if (UnitTasksReady()) {
            record->flags &= ~0x0c;
            { PopState(&record->flow); goto done; }
        }
        goto done;
    }
    case 25:
        if (record->saved != 0) {
            PublishNodePoint(record->saved);
            RefreshCursorActor(record->primary->context, (u8)data_0200F390.current.x, (u8)data_0200F390.current.y);
        }
        { PopState(&record->flow); goto done; }
    case 24:
        if (record->saved != 0) {
            void *unit = record->saved->unit;
            u32 flags = QueryCursorUnitFlags();
            CreateUnitTask(unit, (u8)(flags | 1));
        }
        { PopState(&record->flow); goto done; }
    case 28:
        {
        s32 wait = 32;
        if (ReadGameFlag(13) && (u8)ReadAdvanceMode() == 2)
            wait = 8;
        record->wait_count = wait;
        }
        { PopState(&record->flow); goto done; }
    case 29:
        {
        s32 wait = 64;
        if (ReadGameFlag(13) && (u8)ReadAdvanceMode() == 2)
            wait = 16;
        record->wait_count = wait;
        }
        { PopState(&record->flow); goto done; }
    case 22:
        record->saved_mode = data_0200F390.mode;
        SetCursorMode(data_0200F390.mode_state, 0);
        { PopState(&record->flow); goto done; }
    case 23:
        if (record->saved != 0) {
            PublishNodePoint(record->saved);
        }
        SetCursorMode(data_0200F390.mode_state, record->saved_mode);
        { PopState(&record->flow); goto done; }
    case 15:
        if (GetUnitTask(1) != 0) {
            PreparePairTasks(record->first, record->second, record->action,
                             record->equipment, record->variant, record->parameter);
            CreateUnitTask(record->first->unit, 34);
        } else {
            TestPairCode(record->first, record->second, record->action);
            CreateUnitTask(record->first->unit, 34);
            PreparePairTasks(record->first, record->second, record->action,
                             record->equipment, record->variant, record->parameter);
        }
        if (record->second != 0) {
            result = (u8)TestPairCode(record->first, record->second, record->action);
            CreateUnitTask(record->second->unit, result ? 231 : 227);
            record->flags |= 8;
        }
        record->flags |= 4;
        record->flow.selector = 16;
        goto done;
    case 16:
        if ((record->flags & 4) && ((u8)ReadUnitTaskState(GetUnitTask(1)) & ~0x10) != 2)
            goto done;
        if ((record->flags & 8) && ((u8)ReadUnitTaskState(GetUnitTask(0)) & ~0x10) != 2)
            goto done;
        { PopState(&record->flow); goto done; }
    case 17:
        if (record->first != 0) {
            if (!(record->flags & 4)) CreateUnitTask(record->first->unit, 2);
            record->flags |= 4;
            PreparePairTasks(record->first, record->second, record->action,
                             record->equipment, record->variant, record->parameter);
        }
        if (record->second != 0) {
            if (!(record->flags & 8)) CreateUnitTask(record->second->unit, 195);
            record->flags |= 8;
        }
        { PopState(&record->flow); goto done; }
    case 18: {
        
        if (record->first != 0) {
            if (!(record->flags & 4)) CreateUnitTask(record->first->unit, 2);
            record->flags |= 4;
            PreparePairTasks(record->first, record->second, record->action,
                             record->equipment, record->variant, record->parameter);
        }
        if (record->second != 0) {
            if (!(record->flags & 8)) CreateUnitTask(record->second->unit, 195);
            record->flags |= 8;
        }
        { PopState(&record->flow); goto done; }
    }
    case 4:
        if (!(record->flags & 0x10)) {
            struct BattleNode *leader = record->primary;
            record->member_count = QueryMemberList(leader,
                FindActor(leader->context, (s8)record->result_x, (s8)record->result_y),
                record->members, 0);
        }
        /* The original falls through to the same initialization join as 5. */
    case 5:
        record->fade_cycles = 2;
        record->fade_tick = 0;
        {
            s32 total = record->member_count;
            struct BattleNode **members = record->members;
            u32 first_state = 6;
            if (total != 0) {
                struct BattleNode **member = members;
                count = total;
                do {
                    ReadUnitSlot((*member)->unit, &scratch.slot);
                    ExchangeNodeState(*member++, (u32)scratch.slot + first_state);
                } while (--count != 0);
            }
        }
        {
        void (**copy)(void *, const void *, u32) = (void (**)(void *, const void *, u32))ADDR_0836D4BC;
        CallCopy(data_03003A60[6], data_03003A60[0], 96, *copy);
        }
        record->fade_increment = 8;
        record->fade_tick = 4;
        record->fade_factor = 0;
        record->flags |= 0x10;
        SetContextFlag(record->primary->context, 0);
        /* Native case5 owns an inline pop with its retained entries root;
         * the other selectors use the separate shared pop tail. */
        PopState(&record->flow);
        goto done;
    case 3: {
        /* Run the next two program entries: the first now, the second after it. */
        struct ContinuationFrame *flow = &record->flow;
        flow->selector = record->program[record->program_index];
        record->program_index++;
        PushState(flow, record->program[record->program_index]);
        goto done;
    }
    case 0:
        /* Pick how the command is chosen: forced, automatic, or by menu. */
        if (record->flags & 0x100) {
            record->flow.selector = 30;
            PushState(&record->flow, 13);
            goto done;
        }
        if (record->flags & 1) {
            if (!(input & 1))
                goto done;
            record->flow.selector = 30;
            PushState(&record->flow, 13);
            goto confirm_sound;
        }
        if (record->flags & 2) {
            BeginActionChoice();
            record->flow.selector = 2;
            goto done;
        }
        record->flow.selector = 1;
        goto done;
    case 1:
        BeginActionChoice();
        record->flow.selector = 2;
        goto done;
    case 2:
        /* Wait for the command menu; a cancel steps back one entry. */
        switch ((s16)ServiceManagedResult()) {
        case 0:
            goto done;
        case -1:
            record->program_index--;
            { PopState(&record->flow); goto done; }
        default:
            if ((u16)GetManagedResultCode() == 18) {
                record->flow.selector = 30;
                PushState(&record->flow, 13);
                goto done;
            }
            record->program_index--;
            { PopState(&record->flow); goto done; }
        }
    case 19:
        record->temporary = record->primary;
        record->flow.selector = 20;
        goto done;
    case 11:
        ResetContinuationBuffers();
        { PopState(&record->flow); goto done; }
    case 12:
        RunDisplaySetup();
        NotifyWorkspaceEnded();
        { PopState(&record->flow); goto done; }
    case 6: {
        s32 kind;
        if (record->program_index < 0) {
            PopState(&record->flow);
            goto done;
        }
        kind = record->program[record->program_index] & 15;
        if (kind == 4) {
            if (record->program_index == 0) {
                BeginBattleTransition();
                if (record->flags & 0x20) {
                    struct ExchangeList *list = &record->list;
                    s32 member_index;
                    for (member_index = 0; member_index < list->count; member_index++)
                        ExchangeNodeState(list->nodes[member_index], list->saved_states[member_index]);
                    SetContextFlag(record->primary->context, 1);
                    record->flags &= ~0x20;
                }
                CallClear(&record->list, 160, *(void (**)(void *, u32))ADDR_0836D4B8);
                {
                u16 action = record->action;
                u16 equipment = record->equipment;
                struct BattleNode *source = record->primary;
                struct GridPoint *points = record->points;
                scratch.visitor.capture.out = points;
                CollectPoints(&scratch.visitor.capture, action, equipment, source);
                record->point_count = scratch.visitor.capture.count;
                {
                struct BattleNode *list_source = record->primary;
                BuildExchangeList(list_source->context, list_source, &record->list,
                    points, record->point_count, record->action,
                    record->equipment, 255, 255);
                }
                }
                HighlightListNodes(&record->list, 0, 9);
                {
                void (**copy)(void *, const void *, u32) = (void (**)(void *, const void *, u32))ADDR_0836D4BC;
                u16 (*palette)[16] = data_03003A60;
                CallCopy(palette[9], palette[15], 32, *copy);
                }
                record->flags |= 0x20;
                SetContextFlag(record->primary->context, 0);
            }
            record->temporary = record->primary;
            SetCursorMode(data_0200F390.mode_state, 0);
            PushState(&record->flow, 13);
            PushState(&record->flow, 0);
            if (record->flags & 1) PushState(&record->flow, 28);
            PushState(&record->flow, 20);
            PushState(&record->flow, 13);
            goto done;
        }
        {
        s32 step_kind;
        struct BattleNode *mover = record->primary;
        step_kind = kind;
        if (step_kind == 1 && (record->flags & 1)) {
            struct BattleNode *turning;
            s32 turn = DirectionFromDelta((s8)(record->requested_x - (mover->x >> 5)),
                                        (s8)(record->requested_y - (mover->y >> 5)));
            turning = record->primary;
            if ((s8)turn != turning->direction)
                ApplyEntityOperation(turning, 0, (s8)turn, 0);
        }
        {
        struct BattleNode *requester = record->primary;
        scratch.request.unit = requester->unit;
        scratch.request.x = (u16)requester->x >> 5;
        scratch.request.y = (u16)requester->y >> 5;
        scratch.request.equipment = record->equipment;
        scratch.request.action = record->action;
        scratch.request.target_x = record->result_x;
        scratch.request.target_y = record->result_y;
        {
        u8 facing;
        if (record->program_index == 0)
            facing = requester->direction;
        else {
            facing = DirectionFromDelta((s8)(record->result_x - scratch.request.x),
                                        (s8)(record->result_y - scratch.request.y));
            if ((s8)facing < 0) facing = record->primary->direction;
        }
        record->point_count = BuildCoordinateList(&scratch.request, facing,
            record->options[record->program_index], record->points);
        }
        }
        if ((u16)(step_kind - 2) <= 1)
            record->flow.selector = 9;
        else
            record->flow.selector = 7;
        }
        goto done;
    }
    case 7:
        if (record->flags & 0x40) goto done;
        if (record->flags & 2) SetHighlightModes(4, 4);
        else SetHighlightModes(3, 3);
        record->flow.selector = 8;
        goto done;
    case 8: {
        s32 point_count;
        struct GridPoint *point;
        /* Set before the readiness test: cse1 does not see the constant in
         * the loop body, so the hoisted `mode << 24` of the u8 argument's
         * conversion stays unfolded (`movs r0, #2; lsls r6, r0, #24`). */
        s32 mode = 2;
        if ((u8)IsSharedSelectorThree() == 0) goto done;
        point_count = record->point_count;
        point = record->points;
        {
            s32 i;
            for (i = 0; i < point_count; i++, point++)
                EvaluateCellCorners(point->x, point->y, mode);
        }
        SetSharedUpdateTwo();
        record->flow.selector = 9;
        goto done;
    }
    case 9: {
        s32 kind;
        s32 mode_bit;
        record->flow.selector = 10;
        if (record->flags & 0x20) {
            struct ExchangeList *list = &record->list;
            s32 member_index;
            for (member_index = 0; member_index < list->count; member_index++)
                ExchangeNodeState(list->nodes[member_index], list->saved_states[member_index]);
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x20;
        }
        CallClear(&record->list, 160, *(void (**)(void *, u32))ADDR_0836D4B8);
        kind = record->program[record->program_index] & 15;
        mode_bit = kind;
        switch (kind) {
        case 0: {
            if (record->flags & 0x0c) {
                record->flow.selector = 9;
                PushState(&record->flow, 13);
                goto done;
            }
            if (data_0200F390.mode == 0) {
                struct PackedPoint point9a;
                PublishCell(point9a, (s8)record->result_x, (s8)record->result_y);
            }
            {
            struct BattleNode *list_source = record->primary;
            BuildExchangeList(list_source->context, list_source, &record->list,
                record->points, record->point_count, record->action, record->equipment,
                (u8)data_0200F390.current.x, (u8)data_0200F390.current.y);
            }
            if (record->flags & 1) {
                SetCursorMode(data_0200F390.mode_state, 0);
                record->saved_mode = 0;
                record->saved = FindActor(record->primary->context,
                    (s8)record->requested_x, (s8)record->requested_y);
                {
                s32 start_x = (s8)record->requested_x * 32 + 16;
                s32 height = (u8)ReadCellHeight(record->requested_x, record->requested_y);
                BeginCoordinateTransition(start_x, height << 4,
                    (s8)record->requested_y * 32 + 16);
                }
                PushState(&record->flow, 28);
                PushState(&record->flow, 23);
                PushState(&record->flow, 24);
                PushState(&record->flow, 21);
            } else
                SetCursorMode(data_0200F390.mode_state, 1);
            {
            void (**clear)(void *, u32) = (void (**)(void *, u32))ADDR_0836D4B8;
            CallClear(&data_02010050, 12, *clear);
            }
            data_02010050.marker_x = 255;
            data_02010050.marker_y = -1;
            goto done;
        }
        case 1: {
            u32 busy;
            CallClear(&data_02010050, 12, *(void (**)(void *, u32))ADDR_0836D4B8);
            data_02010050.marker_x = 255;
            data_02010050.marker_y = -1;
            /* The two mask tests of kind 1 run in one-trip loops (see the
             * file header): the loop depth weights the masks' references,
             * and `(u16)` keeps the flags operand a subreg, so regmove puts
             * the and into the dying mask register as the original does. */
            do {
                if (record->flags & (u16)kind)
                    PushState(&record->flow, 28);
            } while (0);
            busy = record->flags & 0x0c;
            if (busy) {
                record->flow.selector = 9;
                PushState(&record->flow, 13);
                goto done;
            }
            {
            struct BattleNode *list_source = record->primary;
            BuildExchangeList(list_source->context, list_source, &record->list,
                record->points, record->point_count, record->action, record->equipment,
                CURSOR_TILE_X, CURSOR_TILE_Y);
            }
            SetCursorMode(data_0200F390.mode_state, 0);
            if (record->list.count == 0) {
                BeginCoordinateTransition(record->primary->x,
                    (u8)ReadCellHeight(record->primary->x >> 5, record->primary->y >> 5) << 4,
                    record->primary->y);
                BeginBattleTransition();
                PushState(&record->flow, 21);
            } else {
            struct BattleNode *first_node = record->list.nodes[0];
            record->temporary = first_node;
            record->saved = first_node;
            record->result_x = *((u8 *)first_node->unit + 246);
            record->result_y = *((u8 *)record->saved->unit + 247);
            {
            struct BattleNode *list_source = record->primary;
            BuildExchangeList(list_source->context, list_source, &record->list,
                record->points, record->point_count, record->action, record->equipment,
                record->saved->x >> 5, record->saved->y >> 5);
            }
            do {
                if (!(record->flags & (u16)mode_bit))
                    goto no_mode;
            } while (0);
            record->saved_mode = busy;
            goto mode_done;
no_mode:
            record->saved_mode = 4;
mode_done:
            PushState(&record->flow, 23);
            if (record->flags & 1)
                PushState(&record->flow, 24);
            else
                PushState(&record->flow, 25);
            PushState(&record->flow, 20);
            CloseUnitTask(GetUnitTask(0));
            }
            /* Face the unit toward the requested cell before it acts. */
            {
                u8 facing = record->primary->direction;
                struct BattleNode *unit_node = record->primary;
                if (record->flags & 1)
                    facing = DirectionFromDelta((s8)(record->requested_x - (unit_node->x >> 5)),
                                                (s8)(record->requested_y - (unit_node->y >> 5)));
                {
                struct BattleNode *facing_node = record->primary;
                direction = (s8)facing;
                if (direction != facing_node->direction)
                    ApplyEntityOperation(facing_node, 0, direction, 0);
                }
                InitializeDirection(record->primary, -1, -1, -1, direction);
                StoreDirectionParameter(0);
            }
            goto done;
        }
        default:
            goto done;
        case 2:
        case 3: {
        struct PackedPoint selection;
        BeginBattleTransition();
        {
        struct PackedPoint point9b;
        PublishCell(point9b, (s8)record->result_x, (s8)record->result_y);
        }
        {
        struct BattleNode *list_source = record->primary;
        BuildExchangeList(list_source->context, list_source, &record->list,
            record->points, record->point_count, record->action, record->equipment,
            record->result_x, record->result_y);
        }
        if (record->list.count > 0 && !(record->flags & 1)) SetCursorMode(data_0200F390.mode_state, 4);
        else SetCursorMode(data_0200F390.mode_state, 0);

        /* Original B7004: shared by the two area kinds after their own setup. */
        PushState(&record->flow, 29);
        PushState(&record->flow, 26);
        {
        struct BattleNode *target = FindPendingTarget(record, record->result_x, record->result_y);
        HighlightListNodes(&record->list, (record->flags & 2) ? target : 0, 9);
        }
        {
        void (**copy)(void *, const void *, u32) = (void (**)(void *, const void *, u32))ADDR_0836D4BC;
        u16 (*palette)[16] = data_03003A60;
        CallCopy(palette[9], palette[15], 32, *copy);
        }
        record->flags |= 0x20;
        SetContextFlag(record->primary->context, 0);
        record->first = record->primary;
        if (!(record->flags & 2)) {
            record->second = record->saved;
            PushState(&record->flow, 15);
        } else
            PushState(&record->flow, 4);
        if (!(record->flags & 0x0c)) PushState(&record->flow, 13);
        {
            s32 working_x, working_y, point_total, point_index;
            working_x = (s8)record->result_x;
            selection.x = working_x;
            working_y = (s8)record->result_y;
            selection.y = working_y;
            {
            s16 *total_ref = &record->point_count;
            struct GridPoint *point = record->points;
            point_total = *total_ref;
            point_index = 0;
            if (point_index < point_total) {
                s32 x = working_x, y = working_y;
                do {
                    if (x == point->x && y == point->y)
                        goto matching_coordinate;
                    point_index++, point++;
                } while (point_index < point_total);
            }
            }
        }
        if (record->list.count > 0) {
            struct PackedPoint point9c;
            PublishPoint(record->list.nodes[0], point9c);
            record->second = FindPendingTarget(record, (s8)point9c.x, (s8)point9c.y);
            record->list.selected = 0;
            selection.x = point9c.x;
            selection.y = point9c.y;
        } else {
            struct PackedPoint point9d;
            PublishCell(point9d, (s8)record->result_x, (s8)record->result_y);
        }
        goto transition_to_selection;

matching_coordinate:
        node = FindPendingTarget(record, record->result_x, record->result_y);
        record->second = node;
        if (node != 0) {
            record->list.selected = 0;
            for (;;) {
                struct BattleNode *entry;
                if (record->list.selected >= record->list.count) {
                    record->list.selected = 0;
                    break;
                }
                entry = record->list.nodes[record->list.selected];
                if ((entry->x >> 5) == (s8)record->result_x &&
                    (entry->y >> 5) == (s8)record->result_y)
                    break;
                record->list.selected++;
            }
        } else if (record->list.count > 0) {
            struct PackedPoint point9e;
            PublishPoint(record->list.nodes[0], point9e);
            record->second = FindActor(record->primary->context, (s8)point9e.x, (s8)point9e.y);
            record->list.selected = 0;
        }
transition_to_selection:
        {
        s32 start_x = (s16)((selection.x << 5) + 16);
        s32 height = (u8)ReadCellHeight((u8)selection.x, (u8)selection.y);
        BeginCoordinateTransition(start_x, height << 4, (s16)((selection.y << 5) + 16));
        }
        PushState(&record->flow, 21);
        goto done;
        }
    }
    }
    case 10: {
        /* The targeting prompt: move the list cursor, or act on the input. */
        u8 kind;
        u32 moved;
        kind = record->program[record->program_index] & 15;
        moved = 0;
        if (!(record->flags & 2) || kind != 2)
            moved = (u8)AdvanceListSelection(&record->list, input,
                (s8)CURSOR_TILE_X, (s8)CURSOR_TILE_Y);
        if (moved) {
            struct BattleNode *selected = record->list.nodes[record->list.selected];
            record->temporary = selected;
            record->saved = selected;
            if (record->options[record->program_index] == 0) {
                record->second = selected;
                PushState(&record->flow, 23);
                if (data_0200F390.mode != 1) {
                    if (record->flags & 1)
                        PushState(&record->flow, 24);
                    else
                        PushState(&record->flow, 25);
                }
                PushState(&record->flow, 20);
                PushState(&record->flow, 22);
                CloseUnitTask(GetUnitTask(0));
                CloseUnitTask(GetUnitTask(1));
                goto done;
            }
            record->second = selected;
            PushState(&record->flow, 23);
            PushState(&record->flow, 20);
            PushState(&record->flow, 15);
            PushState(&record->flow, 22);
            goto done;
        }
        switch (kind) {
        case 2:
        case 3:
            if (input & 1) {
                if ((u8)PendingArea(record->primary, record->result_x, record->result_y,
                                    record->equipment, record->action) != 0)
                    goto confirm_area;
                goto buzzer;
            }
            goto cancel_area;
        case 0:
            if (input & 1) {
                s32 target_x, target_y, point_total, point_index;
                struct GridPoint *point;
                s16 *total_ref;
                if (record->flags & 1) {
                    record->result_x = record->requested_x;
                    record->result_y = record->requested_y;
                } else {
                    record->result_x = CURSOR_CELL->x;
                    record->result_y = CURSOR_CELL->y;
                }
                if (!(record->program[record->program_index] & 0x200) || (record->flags & 2)) {
                    /* The chosen cell must be one of the listed points. */
                    total_ref = &record->point_count;
                    target_x = (s8)record->result_x;
                    target_y = (s8)record->result_y;
                    point = record->points;
                    point_total = *total_ref;
                    for (point_index = 0; point_index < point_total; point_index++, point++) {
                        if (target_x == point->x && target_y == point->y)
                            goto selection_allowed;
                    }
                    goto buzzer;
                }
selection_allowed:
                {
                struct BattleNode *allowed_node = FindPendingTarget(record, record->result_x, record->result_y);
                if ((record->program[record->program_index] & 0x80) &&
                    (u8)PendingArea(record->primary, record->result_x, record->result_y,
                                    record->equipment, record->action) == 0)
                    goto buzzer;
                if ((record->program[record->program_index] & 0x100) && record->primary == allowed_node)
                    goto buzzer;
                }
                record->program_index++;
                record->flow.selector = 6;
                if (record->flags & 1) {
                    PushState(&record->flow, 28);
                    SetCursorMode(data_0200F390.mode_state, 0);
                } else
                    SetCursorMode(data_0200F390.mode_state, 4);
                PushState(&record->flow, 12);
                PushState(&record->flow, 11);
                PlaySound(100);
                goto done;
            }
            if (input & 2) {
                if (--record->program_index < 0) {
                    struct BattleNode *actor = record->primary;
                    if ((actor->x >> 5) == CURSOR_CELL->x &&
                        (actor->y >> 5) == CURSOR_CELL->y)
                        SetCursorMode(data_0200F390.mode_state, 4);
                    else
                        SetCursorMode(data_0200F390.mode_state, 0);
                } else
                    SetCursorMode(data_0200F390.mode_state, 4);
                record->flow.selector = 6;
                PushState(&record->flow, 12);
                PushState(&record->flow, 11);
                PlaySound(104);
            }
            if (!(record->flags & 1))
                RefreshCursorActor(record->primary->context, CURSOR_TILE_X, CURSOR_TILE_Y);
            goto done;
        case 1: {
            s32 facing = record->primary->direction;
            switch (PollDirection(input, secondary)) {
            case -1:
                /* Confirmed without a target: only a turn can end the prompt. */
                if (facing == record->primary->direction)
                    goto done;
                if (!(record->program[record->program_index] & 0x70))
                    goto done;
                SetCursorMode(data_0200F390.mode_state, 0);
                CloseUnitTask(GetUnitTask(0));
                record->second = 0;
                record->flow.selector = 6;
                PushState(&record->flow, 12);
                PushState(&record->flow, 11);
                goto done;
            case -2:
                record->program_index--;
                SetCursorMode(data_0200F390.mode_state, 0);
                CloseUnitTask(GetUnitTask(0));
                record->flow.selector = 6;
                PushState(&record->flow, 12);
                PushState(&record->flow, 11);
                PlaySound(104);
                goto done;
            default:
                if (record->list.count == 0) {
buzzer:
                    PlaySound(106);
                    goto done;
                }
                PlaySound(100);
                record->program_index++;
                record->flow.selector = 6;
                PushState(&record->flow, 12);
                PushState(&record->flow, 11);
                goto done;
            }
        }
        }
        goto done;
confirm_area:
        record->program_index++;
        record->flow.selector = 6;
        PushState(&record->flow, 13);
        if (record->flags & 0x40)
            record->flags |= 0x80;
confirm_sound:
        PlaySound(100);
        goto done;
cancel_area:
        if (!(input & 2))
            goto done;
        if (record->flags & 0x10) {
            s32 total = record->member_count;
            struct BattleNode **members = record->members;
            if (total != 0) {
                struct BattleNode **member = members;
                count = total;
                do {
                    RefreshNodeStatus(*member++);
                } while (--count != 0);
            }
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x10;
        }
        if (record->flags & 0x20) {
            struct ExchangeList *list = &record->list;
            s32 member_index;
            for (member_index = 0; member_index < list->count; member_index++)
                ExchangeNodeState(list->nodes[member_index], list->saved_states[member_index]);
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x20;
        }
        record->program_index--;
        record->flow.selector = 6;
        PushState(&record->flow, 13);
        PlaySound(104);
        if (record->flags & 0x40)
            record->flags |= 0x80;
        goto done;
    }
    case 27:
        goto done;
    default:
        goto done;
    }
done:
    return 0;
}

/* Original external calls are linked by the declarative symbol map. */
