/* func_0800E268 (0x0800E268, 492 bytes including its literal pool, to
 * 0x0800E454): the shape-table version of src/unknown/0800e1a0.c (same span
 * state; kind 10 frames carry an offset). Clears the 160 spans to 245..250,
 * looks the frame's shape up through the offset table at +0x288, writes its
 * rows clipped to 0..159 and advances the frame timer. Past the last frame
 * the animation goes back to frame 0 if flag 2 is set, otherwise it stays on
 * the last frame and sets flag 0x8000; a frame whose duration is 999 also
 * sends it back to frame 0.
 *
 * Shapes the pinned compiler needs (each measured with tools/quick_match.py):
 * - the shape count is a volatile field read into a u16 local in the loop
 *   condition, so it stays ldrh + lsls/asrs (combine never merges a volatile
 *   load into ldrsh);
 * - the row loop's variables are scoped to their own block (local pseudos:
 *   frame_count is spilled, the 4-byte frame);
 * - every placed-frame read goes through one function-scope pointer
 *   assigned at each use (a global pseudo, so the offset temporary is not
 *   tied to it: `mov r2, sl; adds r3, r2, r0` each time); plain-frame reads
 *   go through block-local pointers;
 * - each row is written by two static inline helpers, SetRange and
 *   Offset(u16, s16). Offset's s16 parameter re-extends the already
 *   sign-extended left edge, which combine reduces to a register copy after
 *   cse2: the body keeps that extra local (`mov r1, r8`), which leaves the
 *   edge in r8, the ranges base in r7 and the row in r3, and gives the
 *   loop's entry test `count > 0` with a jump into the row checks;
 * - the coordinate block keeps x's narrowing split around y's sum
 *   (`x <<= 16; ... left = x >> 16`) and reads the shape's top into a local
 *   before `y = (s16)y - top`;
 * - the countdown decrement goes through an s32 temporary (the decremented
 *   value is stored before it is narrowed, and no 0xFFFF constant is shared
 *   with the frame compare);
 * - the restart stores are written in each arm (`state->frame = 0`, so CSE
 *   keeps &state->frame in r2 and the stored zero in r4); jump2 cross-jumps
 *   them and the two duration tests into the ROM's shared tails.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u16 start;
    u16 end;
} Range;

typedef struct {
    volatile u16 count;
    u16 top;
    Range spans[1];
} Shape;

typedef struct __attribute__((packed)) {
    u16 shape;
    u16 duration;
    u16 x;
    u16 y;
} PlacedFrame;

typedef struct __attribute__((packed)) {
    u16 shape;
    u16 duration;
} Frame;

typedef struct {
    u16 x;
    u16 y;
    u8 kind;
    u8 unknown_05;
    u16 flags;
    Range ranges[160];
    const s32 *shapes;
    const void *frames;
    u16 frame;
    u16 countdown;
    u16 frame_count;
    u16 unknown_296;
} State;

typedef struct __attribute__((packed)) {
    u8 header[2];
    PlacedFrame entries[1];
} PlacedFrames;

typedef struct __attribute__((packed)) {
    u8 header[2];
    Frame entries[1];
} Frames;

#define PLACED(state) (&placed->entries[(state)->frame])
#define PLAIN(state) (&plain->entries[(state)->frame])

static inline s32 Offset(u16 v, s16 left)
{
    return left + v;
}

static inline void SetRange(Range *dst, const Shape *shape, s32 i, s32 left)
{
    dst->start = Offset(shape->spans[i].start, left);
    dst->end = Offset(shape->spans[i].end, left);
}

void func_0800E268(State *state)
{
    const PlacedFrames *placed = state->frames;
    const Frames *plain = placed;
    u16 start = 245;
    u16 end = 250;
    Range *range = state->ranges;
    s32 i;
    u16 dx;
    u16 dy;
    u32 frame_count;
    const Shape *shape;
    u16 countdown;
    const PlacedFrame *pf;

    for (i = 159; i >= 0; i--) {
        range->start = start;
        range->end = end;
        range++;
    }

    dx = 0;
    dy = 0;
    frame_count = state->frame_count;
    if (state->kind == 10) {
        pf = PLACED(state);
        shape = (const Shape *)((const u8 *)state->shapes + state->shapes[(s16)pf->shape]);
        dx = pf->x;
        dy = pf->y;
    } else {
        const Frame *frame = PLAIN(state);

        shape = (const Shape *)((const u8 *)state->shapes + state->shapes[(s16)frame->shape]);
    }

    {
        s32 x;
        s32 y;
        s32 i;
        u16 row;
        s32 next;
        u16 count;
        Range *ranges;
        s32 left;
        u16 top;

        x = (s16)dx + state->x;
        x <<= 16;
        y = (s16)dy + state->y;
        left = x >> 16;
        ranges = state->ranges;
        top = shape->top;
        y = (s16)y - top;
        row = y;
        for (i = 0; count = shape->count, i < (s16)count; i++, next = (s16)row, row = next + 1) {
            if ((s16)row < 0)
                continue;
            if ((s16)row > 159)
                break;
            SetRange(&ranges[(s16)row], shape, i, left);
        }
    }

    {
        s32 c = state->countdown - 1;

        state->countdown = c;
        countdown = c;
    }
    if (countdown == 0) {
        if (++state->frame == frame_count) {
            if (state->flags & 2)
                state->frame = 0;
            else {
                state->frame = frame_count - 1;
                state->flags |= 0x8000;
            }
        } else if (state->kind == 10) {
            pf = PLACED(state);
            if (pf->duration == 999)
                state->frame = 0;
        } else {
            const Frame *frame = PLAIN(state);

            if (frame->duration == 999)
                state->frame = 0;
        }
        if (state->kind == 10) {
            pf = PLACED(state);
            state->countdown = pf->duration;
        } else {
            const Frame *frame = PLAIN(state);

            state->countdown = frame->duration;
        }
    }
}
