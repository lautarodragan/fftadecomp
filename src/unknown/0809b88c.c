/* AdvanceBattleSceneRecordProgression (0x0809B88C, 3,626 bytes plus 2 of
 * trailing alignment, to 0x0809C6B6; the old catalogue's 2,376-byte span and
 * the "helper" rows after it (PushRecordState .. DirectionForDelta) are the
 * inlined helpers and the rest of this one function).
 *
 * Steps a battle route record through its scene state machine (state at
 * +220, a continuation stack at +222/+224) until a state yields: state 0
 * dispatches on the 0x0809B470 command, states 1-4 allocate the route
 * workspace, walk the route segment by segment and free it, the others play
 * node animations, fades and waits. Returns 1 while the record is still
 * running, 0 once it has finished (state 28).
 *
 * Shapes the pinned compiler needs (each measured with tools/quick_match.py):
 * - the continuation pushes go through inline helpers that take the state's
 *   address: the depth is read as state[1] (the ROM's [sl, #2]) and a
 *   just-pushed state is reused as a constant; the new state is stored by
 *   SetStateAt(next, PushStateAt(...)), whose arguments are evaluated right
 *   to left, so the constant is loaded at the store;
 * - in states 4-7 of the dispatch the 38 != 3 pushes are the then-arm and
 *   the call the else-arm, so cases 4 and 5 cross-jump into 6 and 7;
 * - the node is read as RecordNode(record) in each expression rather than
 *   through a `node` local, except where the ROM keeps it in a register;
 *   the node position stores go through a union (NodePosition), so they may
 *   alias the node pointer and it is re-read after each, as in the ROM;
 * - state 1 casts the allocation (a non-call right-hand side, so the
 *   global's address is formed before the call), state 2 leaves the switch
 *   with `break` after the route check (a jump straight to the shared
 *   return keeps the workspace address in r6), and blocks that re-read the
 *   workspace use block-local bases;
 * - state 3's walk loop exits with goto (a break exit lets stmt.c roll the
 *   loop head to the bottom), and its interpolation call sits inside
 *   do { } while (0) (a disclosed loop-depth lever: the interpolation
 *   pointer's local r6 then wins global.c's kick test against the state
 *   pointer, which takes sl); the saved route position is kept in x, and
 *   saved_height is declared before accumulated (spill slot order);
 * - the route coordinates are doubles (__fixdfsi) and the direction sign and
 *   the height index are plain divisions (__divsi3, whose libcall loads the
 *   sign-extended divisor first); the height table is an array member.
 * Bindings: the route workspace pointer at 0x0200F738 and the scene fade
 * counter at 0x03000940 + 76 (asm/interfaces/0809b88c.s); callees by name in
 * asm/external_thumb_symbols.s. */
#include "abi/interfaces/0809b88c_bindings.h"

/* The route workspace holds the route as two arrays of doubles (x at
 * +0x464, y at +0xC64, one per route point); the conversions call libgcc's
 * __fixdfsi (0x081438BC), the divisions __divsi3 (0x081426B8). */
#define RouteCoordinate(base, offset) (*(double *)RecordAt(base, offset))

enum RecordOffsets {
    RecordSpeed = 28,
    RecordDirection = 39,
    RecordAnimation = 40,
    RecordFlags = 41,
    RecordState = 220,
    RecordDepth = 222,
    RecordContinuations = 224
};

/* state (+220) is followed by the continuation depth (+222) and stack (+224). */
typedef struct {
    record_u8 unknown_00[RecordState];
    record_u16 state;
    record_u16 depth;
    record_u16 continuations[1];
} RecordProgression;

#define Progression(record) ((RecordProgression *)(record))

/* Continuation stack. The helpers take the state's address, so the depth is
 * read as state[1] (the original's [state, #2]) and a just-pushed state is
 * known to the next push. Push stores the current state and returns the
 * state pointer; the new state is stored after it (SetStateAt's arguments
 * are evaluated right to left, so the constant is loaded at the store). */
static inline record_u16 *PushStateAt(void *record, record_u16 *state)
{
    Progression(record)->continuations[state[1]++] = state[0];
    return state;
}

static inline void PopStateAt(void *record, record_u16 *state)
{
    state[0] = Progression(record)->continuations[--state[1]];
}

static inline void SetStateAt(record_u32 next, record_u16 *state)
{
    *state = next;
}

#define PushRecordState(record, next) \
    SetStateAt(next, PushStateAt(record, &Progression(record)->state))
#define PopRecordState(record) PopStateAt(record, &Progression(record)->state)

static inline void SynchronizeRecordNode(void *record)
{
    void *node = RecordNode(record);
    record_u32 kind;
    if ((record_s8)RecordByte(node, 31) == (record_s8)RecordByte(record, RecordDirection)) {
        kind = RetailCall_0809a398(RecordNode(node));
        if (RecordHalf(node, 54) == (record_u16)kind)
            goto synchronized;
    }
    RetailCall_0809836c(RecordNode(record), 11,
        (record_s8)RecordByte(record, RecordDirection), 0);
    RetailCall_0809a570(RecordNode(record), 0, 256);
synchronized:
    if (RetailCall_0809b120(record) != 0)
        RetailCall_0809a530(RecordNode(record), RecordByte(record, RecordAnimation));
}

static inline void NormalizeRecordAnimation(void *record)
{
    switch (RecordByte(record, RecordAnimation)) {
    case 0:
    case 1:
        RecordByte(record, RecordAnimation) = 1;
        break;
    case 2:
    case 3:
        RecordByte(record, RecordAnimation) = 3;
        break;
    }
    RetailCall_0809a530(RecordNode(record), RecordByte(record, RecordAnimation));
}

static inline record_u32 FinishRecordNode(void *record)
{
    void *node = RecordNode(record);
    RecordByte(node, 28) &= 251;
    RetailCall_0809a570(RecordNode(record), 0, 2);
    return 0;
}

static inline void SelectRecordSpeed(void *record, void *workspace)
{
    if (RecordSignedHalf(workspace, 0x1472) > RecordSignedHalf(workspace, 0x1470))
        RecordHalf(record, RecordSpeed) = RecordHalf(record, 34);
    else
        RecordHalf(record, RecordSpeed) = RecordHalf(record, 32);
}

static inline record_u32 DirectionForDelta(record_s32 x, record_s32 y)
{
    record_u32 direction;
    if (x > 0)
        direction = 3;
    else if (x < 0)
        direction = 1;
    else if (y > 0)
        direction = 0;
    else
        direction = y < 0 ? 2 : 0;
    return direction;
}

/* Position on the route: point (position >> 5) plus (position % 32, even)
 * steps toward the next point. The remainder is formed from the quotient
 * in the remainder's own variable (the original's register for both). */
static inline void RoutePointAt(record_u8 *route, record_s32 count,
    record_s32 position, record_s32 *x, record_s32 *y)
{
    record_s32 remainder = position / 32;
    record_s32 index;
    record_s32 dx, dy;

    remainder = (position - remainder * 32) & ~1;
    index = position >> 5;

    route += index * 4;
    *x = route[0] * 32 + 16;
    *y = route[1] * 32 + 16;
    if (index < count) {
        dx = route[4] - route[0];
        dy = route[5] - route[1];
        if (dx != 0)
            dx = dx / (dx >= 0 ? dx : -dx);
        if (dy != 0)
            dy = dy / (dy >= 0 ? dy : -dy);
        *x += remainder * dx;
        *y += remainder * dy;
    }
}

/* The node's position (+8 x, +10 height, +12 y) is a union member in the
 * original's node type: a store to it may alias the record's node pointer,
 * which the original re-reads after each store. */
typedef union {
    record_u16 half[8];
    record_u32 word[4];
} NodeWords;
#define NodePosition(node, offset) (((NodeWords *)(node))->half[(offset) / 2])

typedef struct {
    record_u8 unknown_00[144];
    record_u16 heights[32];
} RecordHeights;

extern volatile record_u8 gDisplayRegisters[];
#define SceneFade (gDisplayRegisters[76])

record_u32 AdvanceBattleSceneRecordProgression(void *record)
{
    record_u32 value;
    record_s32 step, saved_height, accumulated;
    record_s32 route_index, x, y, old_limit;
    void *node, *workspace;

    if (Progression(record)->state == 28) {
        return 0;
    finish:
        return FinishRecordNode(record);
    }
    for (;;) {
        switch (Progression(record)->state) {
        case 0:
            switch (RetailCall_0809b470(record)) {
            case 1:
                RetailCall_0809a570(RecordNode(record), 0, 256);
                value = RetailCall_0809a53c(RecordNode(record));
                RecordByte(record, RecordAnimation) = value;
                if ((record_u8)value != 0)
                    RecordByte(record, RecordAnimation) = value - 1;
                SynchronizeRecordNode(record);
                PushRecordState(record, 5);
                continue;
            case 4:
                RecordHalf(record, RecordSpeed) = RecordHalf(record, 34);
                RetailCall_0809b218(record);
                if (RecordByte(record, 38) != 3) {
                    PushRecordState(record, 8);
                    PushRecordState(record, 24);
                }
                PushRecordState(record, 6);
                if (RecordByte(record, 38) != 3) {
                    PushRecordState(record, 27);
                    PushRecordState(record, 8);
                    PushRecordState(record, 24);
                } else {
                    RetailCall_0809836c(RecordNode(record), 1,
                        (record_s8)RecordByte(record, RecordDirection), 0);
                }
                continue;
            case 6:
                RecordHalf(record, RecordSpeed) = RecordHalf(record, 36);
                RetailCall_0809b218(record);
                if (RecordByte(record, 38) != 3) {
                    PushRecordState(record, 8);
                    PushRecordState(record, 24);
                }
                PushRecordState(record, 6);
                if (RecordByte(record, 38) != 3) {
                    PushRecordState(record, 27);
                    PushRecordState(record, 8);
                    PushRecordState(record, 24);
                } else {
                    RetailCall_0809836c(RecordNode(record), 1,
                        (record_s8)RecordByte(record, RecordDirection), 0);
                }
                continue;
            case 2:
                RecordHalf(record, RecordSpeed) = RecordHalf(record, 36);
                RetailCall_0809b218(record);
                PushRecordState(record, 6);
                PushRecordState(record, 23);
                continue;
            case 5:
                RecordHalf(record, RecordSpeed) = RecordHalf(record, 34);
                RetailCall_0809b218(record);
                if (RecordByte(record, 38) != 3) {
                    PushRecordState(record, 8);
                    PushRecordState(record, 26);
                    PushRecordState(record, 8);
                    PushRecordState(record, 24);
                }
                PushRecordState(record, 6);
                if (RecordByte(record, 38) != 3) {
                    PushRecordState(record, 27);
                    PushRecordState(record, 8);
                    PushRecordState(record, 24);
                } else {
                    RetailCall_0809836c(RecordNode(record), 1,
                        (record_s8)RecordByte(record, RecordDirection), 0);
                }
                continue;
            case 7:
                RecordHalf(record, RecordSpeed) = RecordHalf(record, 36);
                RetailCall_0809b218(record);
                PushRecordState(record, 6);
                if (RecordByte(record, 38) != 3) {
                    PushRecordState(record, 27);
                    PushRecordState(record, 8);
                    PushRecordState(record, 24);
                } else {
                    RetailCall_0809836c(RecordNode(record), 1,
                        (record_s8)RecordByte(record, RecordDirection), 0);
                }
                continue;
            case 3:
                RecordHalf(record, RecordSpeed) = RecordHalf(record, 36);
                RetailCall_0809b218(record);
                PushRecordState(record, 7);
                PushRecordState(record, 23);
                return 1;
            }
            if (RecordByte(record, RecordFlags) & 1)
                goto finish;
            RetailCall_0809836c(RecordNode(record), 0,
                (record_s8)RecordByte(RecordNode(record), 31), 0);
            NormalizeRecordAnimation(record);
            RetailCall_0809a570(RecordNode(record), 256, 2);
            FinishRecordNode(record);
            Progression(record)->state = 28;
            return 0;
        case 10:
            RetailCall_080d376c();
            Progression(record)->state = 11;
            break;
        case 11:
            if ((record_u8)RetailCall_080d37f8() == 0)
                return 1;
            if ((record_u8)RetailCall_080d39b0() == 0)
                return 1;
            Progression(record)->state = 12;
            break;
        case 12:
            RecordWord(RecordNode(record), 48) &= ~8u;
            RecordWord(record, 44) = (record_u32)RetailCall_080d3508(356, 0, RecordNode(record));
            Progression(record)->state = 13;
            PushRecordState(record, 19);
            break;
        case 13:
            RecordWord(record, 44) = 0;
            NodePosition(RecordNode(record), 8) = RecordHalf(record, 16);
            NodePosition(RecordNode(record), 10) = RecordHalf(record, 18);
            NodePosition(RecordNode(record), 12) = RecordHalf(record, 20);
            Progression(record)->state = 21;
            RetailCall_08096f3c(RecordSignedHalf(RecordNode(record), 8),
                RecordSignedHalf(RecordNode(record), 10),
                RecordSignedHalf(RecordNode(record), 12));
            PushRecordState(record, 8);
            PushRecordState(record, 8);
            PushRecordState(record, 22);
            break;
        case 22:
            if (RetailCall_08096f7c() != 0)
                return 1;
            PopRecordState(record);
            break;
        case 19:
            if ((record_u8)RetailCall_080d3878((void *)RecordWord(record, 44)) == 0)
                return 1;
            RetailCall_080d3864((void *)RecordWord(record, 44));
            RecordWord(record, 44) = 0;
            PopRecordState(record);
            break;
        case 20:
            if (SceneFade <= 15) {
                if (SceneFade == 0)
                    PlaySoundOnOwnPlayer(144);
                SceneFade++;
            } else {
                Progression(record)->state = 21;
            }
            break;
        case 21:
            RecordWord(record, 44) = (record_u32)RetailCall_080d3508(357, 0, RecordNode(record));
            Progression(record)->state = 16;
            break;
        case 16:
            if ((record_u8)RetailCall_080d3878((void *)RecordWord(record, 44)) == 0)
                return 1;
            RetailCall_080d3864((void *)RecordWord(record, 44));
            Progression(record)->state = 17;
            break;
        case 17:
            RetailCall_080d37ac();
            Progression(record)->state = 18;
            break;
        case 18:
            if ((record_u8)RetailCall_080d37c4() == 0)
                return 1;
            RetailCall_0809836c(RecordNode(record), 10,
                (record_s8)RecordByte(RecordNode(record), 31), 0);
            Progression(record)->state = 28;
            return 0;
        case 1:
            RecordHalf(record, RecordSpeed) = RecordHalf(record, 32);
            RecordWorkspace = (record_u8 *)RetailCall_08022840(0x1494);
            ((RecordClearFunction)*(volatile record_u32 *)0x0836d4b8)(RecordWorkspace, 0x1494);
            RetailCall_0809aef8(RecordWorkspace, RecordRoute(record),
                RecordSignedHalf(record, 24), RecordSignedHalf(record, RecordSpeed));
            Progression(record)->state = 2;
            break;
        case 2:
            workspace = RecordWorkspace;
            if (StepPathSmoothing((record_u8 *)workspace + 328,
                    (record_u8 *)workspace + 0x464,
                    (record_u8 *)workspace + 0xc64) != 0)
                break;
            {
                record_u8 *interpolation = (record_u8 *)RecordWorkspace + 0x1464;
                record_u8 *pair = (record_u8 *)RecordWorkspace + RecordWord(RecordWorkspace, 0x1484) * 8;
                record_s32 target_x = (record_s16)RouteCoordinate(pair, 0x464);
                record_s32 target_y = (record_s16)RouteCoordinate(pair, 0xc64);
                RetailCall_0809adec(interpolation, 0, 0, target_x, target_y,
                    RecordSignedHalf(record, 30));
            }
            {
                void *base = RecordWorkspace;
                RecordWord(base, 0x1490) = 8;
                SelectRecordSpeed(record, base);
            }
            {
                record_u8 *start = RecordRoute(record);
                record_s32 step_x = start[4] - start[0];
                record_s32 step_y = start[5] - start[1];
                RecordByte(record, RecordDirection) = DirectionForDelta(step_x, step_y);
            }
            PushRecordState(record, 3);
            PushRecordState(record, 8);
            PushRecordState(record, 27);
            PushRecordState(record, 8);
            PushRecordState(record, 24);
            break;
        case 3:
            if (RecordWord(RecordWorkspace, 0x1490) != 0 && --RecordWord(RecordWorkspace, 0x1490) == 0) {
                if (RecordHalf(RecordNode(record), 54) != 64)
                    RetailCall_0809836c(RecordNode(record), 2,
                        (record_s8)RecordByte(record, RecordDirection), 0);
                return 1;
            }
            x = RecordSignedHalf(RecordWorkspace, 0x1464);
            saved_height = RecordSignedHalf(RecordWorkspace, 0x1466);
            accumulated = 0;
            /* The exits are gotos past the loop: with break (jumps to the
             * loop's own end label) stmt.c rolls the head of the body up to
             * the first exit to the bottom, which the original does not. */
            while (accumulated < RecordSignedHalf(record, RecordSpeed)) {
                step = RetailCall_0809ae84((record_u8 *)RecordWorkspace + 0x1464);
                workspace = RecordWorkspace;
                if (step >= RecordSignedHalf(workspace, 0x1478))
                    goto positioned;
                RecordWord(workspace, 0x1484) += 1;
                if (step == 0) {
                    RecordHalf(workspace, 0x1464) = x;
                    RecordHalf(workspace, 0x1466) = saved_height;
                }
                workspace = RecordWorkspace;
                if (RecordSignedHalf(workspace, 324) < RecordSignedWord(workspace, 0x1484))
                    goto positioned;
                value = RecordWord(workspace, 0x1484);
                {
                    record_u8 *interpolation = (record_u8 *)workspace + 0x1464;
                    record_s32 start_x = RecordSignedHalf(workspace, 0x1464);
                    record_s32 start_y = RecordSignedHalf(workspace, 0x1466);
                    record_u8 *pair = (record_u8 *)workspace + value * 8;
                    record_s32 target_x = (record_s16)RouteCoordinate(pair, 0x464);
                    record_s32 target_y = (record_s16)RouteCoordinate(pair, 0xc64);
                    /* Loop depth for the call's operands: the interpolation
                     * pointer keeps r6 against the state pointer. */
                    do {
                        RetailCall_0809adec(interpolation, start_x, start_y,
                            target_x, target_y, RecordSignedHalf(record, RecordSpeed));
                    } while (0);
                }
                SelectRecordSpeed(record, RecordWorkspace);
                if (step == 0)
                    goto positioned;
                {
                    record_u8 *base = RecordWorkspace;
                    record_s32 walked;
                    old_limit = RecordSignedHalf(base, 0x1478);
                    RecordHalf(base, 0x1478) = step;
                    walked = RetailCall_0809ae84(base + 0x1464);
                    RecordHalf(RecordWorkspace, 0x1478) = old_limit;
                    /* GBA word additions wrap before the signed comparisons. */
                    accumulated = (record_s32)((record_u32)accumulated + (record_u32)walked);
                    if (walked >= step)
                        goto positioned;
                }
                accumulated = (record_s32)((record_u32)accumulated + (record_u32)step);
            }
        positioned:
            RoutePointAt(RecordRoute(record), RecordSignedHalf(record, 24),
                RecordSignedHalf(RecordWorkspace, 0x1464), &x, &y);
            NodePosition(RecordNode(record), 10) = RecordWord(RecordWorkspace, 0x1480) + RecordHalf(RecordWorkspace, 0x1466);
            RecordHalf(record, 26) = RecordSignedHalf(RecordWorkspace, 0x1464) >> 5;
            route_index = RecordSignedHalf(record, 26);
            if (route_index < RecordSignedHalf(record, 24) - 1) {
                {
                    record_u8 *point = (record_u8 *)(route_index * 4 + (record_u32)RecordRoute(record));
                    record_s32 step_x = point[4] - point[0];
                    record_s32 step_y = point[5] - point[1];
                    value = DirectionForDelta(step_x, step_y);
                }
                RecordByte(record, RecordDirection) = value;
                if ((record_s32)value != (record_s8)RecordByte(RecordNode(record), 31)) {
                    RetailCall_0809836c(RecordNode(record), 2, value, 0);
                    RetailCall_0809a530(RecordNode(record), RecordByte(record, RecordAnimation));
                    RetailCall_0809a570(RecordNode(record), 2, 256);
                }
            }
            NodePosition(RecordNode(record), 8) = x;
            NodePosition(RecordNode(record), 12) = y;
            if (RecordWord(RecordWorkspace, 0x1490) == 0 && RetailCall_0809b120(record) != 0) {
                RetailCall_0809a530(RecordNode(record), RecordByte(record, RecordAnimation));
                RetailCall_0809a570(RecordNode(record), 2, 256);
            }
            if (RecordSignedHalf(RecordWorkspace, 324) >= RecordSignedWord(RecordWorkspace, 0x1484))
                return 1;
            Progression(record)->state = 4;
            PushRecordState(record, 8);
            PushRecordState(record, 24);
            PushRecordState(record, 8);
            PushRecordState(record, 27);
            break;
        case 4:
            RetailCall_08022854(RecordWorkspace);
            RecordWorkspace = 0;
            if (RecordByte(record, RecordFlags) & 1)
                goto finish;
            RetailCall_0809836c(RecordNode(record), 0,
                (record_s8)RecordByte(record, RecordDirection), 0);
            NormalizeRecordAnimation(record);
            RetailCall_0809a570(RecordNode(record), 256, 2);
            FinishRecordNode(record);
            Progression(record)->state = 28;
            return 0;
        case 25:
            if (RecordHalf(RecordNode(record), 54) != 4)
                RetailCall_0809836c(RecordNode(record), 11, (record_s8)RecordByte(record, RecordDirection), 0);
            RetailCall_0809a570(RecordNode(record), 0, 256);
            PopRecordState(record);
            break;
        case 27:
            RetailCall_0809836c(RecordNode(record), 3,
                (record_s8)RecordByte(record, RecordDirection), 0);
            PopRecordState(record);
            break;
        case 23:
            node = RecordNode(record);
            if (RecordHalf(node, 54) != 4 ||
                (record_s8)RecordByte(node, 31) != (record_s8)RecordByte(record, RecordDirection))
                RetailCall_0809836c(node, 1, (record_s8)RecordByte(record, RecordDirection), 0);
            RetailCall_0809a570(RecordNode(record), 0, 256);
            RetailCall_0809b7c0(record);
            PopRecordState(record);
            continue;
        case 24:
            RetailCall_0809836c(RecordNode(record), 4,
                (record_s8)RecordByte(record, RecordDirection), 0);
            RetailCall_0809a570(RecordNode(record), 258, 0);
            PopRecordState(record);
            continue;
        case 26:
            if (RecordHalf(RecordNode(record), 54) != 4)
                RetailCall_0809836c(RecordNode(record), 1, (record_s8)RecordByte(record, RecordDirection), 0);
            NormalizeRecordAnimation(record);
            RetailCall_0809a570(RecordNode(record), 0, 256);
            PopRecordState(record);
            continue;
        case 6:
        case 7:
            RecordWord(record, 208) += RecordSignedHalf(record, RecordSpeed);
            if (RecordSignedWord(record, 208) > RecordSignedWord(record, 212))
                RecordWord(record, 208) = RecordWord(record, 212);
            NodePosition(RecordNode(record), 10) = ((RecordHeights *)record)->heights[
                RecordSignedWord(record, 208) / RecordSignedHalf(record, RecordSpeed)];
            if (RetailCall_0809b6d0(record) != 0)
                return 1;
            NodePosition(RecordNode(record), 10) = RecordHalf(record, 18);
            RecordHalf(record, RecordSpeed) = RecordHalf(record, 30);
            PopRecordState(record);
            continue;
        case 8:
            RecordWord(record, 216) = 8;
            Progression(record)->state = 9;
            /* The first countdown decrement occurs in this same invocation. */
        case 9:
            if (RecordSignedWord(record, 216) > 0)
                RecordWord(record, 216) -= 1;
            if (RecordWord(record, 216) == 0)
                PopRecordState(record);
            break;
        case 5:
            SynchronizeRecordNode(record);
            if (RetailCall_0809b6d0(record) != 0)
                return 1;
            PopRecordState(record);
            continue;
        case 14:
        case 15:
            break;
        default:
            return 0;
        }
        return 1;
    }
}
