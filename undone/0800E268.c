/* func_0800E268: [0x0800E268, 0x0800E454), 492 bytes; unmatched candidate
 * (fresh reconstruction, near-miss lane 2026-12-30): 456 bytes, 154
 * instructions differ.  The shape-table version of src/unknown/0800e1a0.c
 * (same span state, kind 10 frames carry an offset): clears the 160 spans,
 * looks the frame's shape up through the offset table at +0x288, writes
 * its rows clipped to 0..159 and advances the frame timer (999 marks a
 * looping frame).  Remaining: the row loop (the original re-reads the
 * shape count with ldrh and sign-extends it in a register, and keeps
 * row << 16 as an induction variable, which spills the frame count to the
 * stack) and the frame-pointer copies. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u16 start;
    u16 end;
} Range;

typedef struct {
    u16 count;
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
    s16 x;
    s16 y;
    u8 kind;
    u8 unknown_05;
    u16 flags;
    Range ranges[160];
    const s32 *shapes;
    const void *frames;
    u16 frame;
    u16 countdown;
    u16 frame_count;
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
    s16 x;
    u16 row;
    Range *ranges;

    for (i = 159; i >= 0; i--) {
        range->start = start;
        range->end = end;
        range++;
    }

    dx = 0;
    dy = 0;
    frame_count = state->frame_count;
    if (state->kind == 10) {
        const PlacedFrame *frame = PLACED(state);

        shape = (const Shape *)((const u8 *)state->shapes + state->shapes[(s16)frame->shape]);
        dx = frame->x;
        dy = frame->y;
    } else {
        const Frame *frame = PLAIN(state);

        shape = (const Shape *)((const u8 *)state->shapes + state->shapes[(s16)frame->shape]);
    }

    x = (s16)dx + state->x;
    ranges = state->ranges;
    row = (s16)((s16)dy + state->y) - shape->top;
    for (i = 0; i < (s16)shape->count; i++, row++) {
        if ((s16)row < 0)
            continue;
        if ((s16)row > 159)
            break;
        ranges[(s16)row].start = x + shape->spans[i].start;
        ranges[(s16)row].end = x + shape->spans[i].end;
    }

    if (--state->countdown == 0) {
        if (++state->frame == frame_count) {
            if (state->flags & 2)
                goto restart;
            state->frame = frame_count - 1;
            state->flags |= 0x8000;
        } else {
            u16 duration;

            if (state->kind == 10)
                duration = PLACED(state)->duration;
            else
                duration = PLAIN(state)->duration;
            if (duration == 999)
            restart:
                state->frame = 0;
        }
        if (state->kind == 10)
            state->countdown = PLACED(state)->duration;
        else
            state->countdown = PLAIN(state)->duration;
    }
}
