/* 0x080EBB58 - 2,944 bytes (2,942 of code and literals, 2 of trailing
 * alignment): a graphics object callback that scrolls a scanline window.
 *
 * Phases 0 and 256 place the actor and start a timer, 257 loads the
 * graphics, builds a 160-row scanline renderer from the attribute table at
 * 0x0894E6C0 and opens window 0; 258-261 run the same scanline update each
 * frame (inline `update_scanlines`, expanded four times like the original)
 * and differ only in how they advance; 262 closes the window again and 263/264
 * run the final effect.
 *
 * Matching notes (agbcc -O2):
 * - The ramps are function locals passed to the inline helper by address:
 *   the parameters are set once to a frame address, CSE substitutes that
 *   address into the call arguments and the `ramp = upper` copies, and every
 *   use is rematerialized as `add r0, sp, #28`, as in the original. Written
 *   as a macro (direct `&upper`), GCSE's PRE hoists the two addresses into
 *   callee-saved registers instead.
 * - Ramp.value is volatile: the original reads it with `ldrh` and then
 *   sign-extends it with `lsls/asrs`; a plain field is combined into `ldrsh`.
 * - The window display bits are set and cleared in two steps through a u16
 *   (`| 0x2000` then `| 0x8000`, `& 0xDFFF` then `& 0x7FFF`), which keeps
 *   the two constants apart.
 */
#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"

typedef struct { volatile u16 value; u8 rest[10]; } Ramp;
typedef struct { u16 phase; u16 reserved; void *record; u8 pad[14]; u16 mode; } Event;
typedef struct {
    u8 mode, unused1;
    u16 delay;
    s32 phase, vertical;
    void *child, *background, *windows[2], *sequence, *renderer;
    u32 unused36;
    void *record, *initial, *final, *extra, *timer;
} Work;
typedef struct { u32 unused0; s32 vertical; u32 unused8; u16 attribute; u8 rest[6]; } Row;
typedef struct { u8 unused0[4]; void *record; u8 unused8[20]; } ChildPayload;
typedef char WorkMustBe60[sizeof(Work) == 60 ? 1 : -1];
typedef char RowMustBe20[sizeof(Row) == 20 ? 1 : -1];
typedef char PayloadMustBe28[sizeof(ChildPayload) == 28 ? 1 : -1];

/* The scanline table: a halfword row count followed by one attribute
 * halfword per row, both unaligned (read a byte at a time). */
typedef struct __attribute__((packed)) { u16 count; u16 attribute[160]; } ScanTable;

extern u32 GetBackgroundDisplayBit(u32);
extern u32 GetFirstBlendTargetBit(u32);
extern void SetDisplayMode(u32);
extern void DestroyTask(void *);
typedef struct Descriptor080EBAA0 Descriptor080EBAA0;
typedef struct Payload080EBAA0 Payload080EBAA0;
extern u32 func_080EBAA0(void *, Descriptor080EBAA0 *, Payload080EBAA0 *);
extern void *CreateTask(u32 (*)(void *, Descriptor080EBAA0 *, Payload080EBAA0 *),
                        u16, ChildPayload *, void *);
extern u32 IsTaskDone(void *);
extern void SetCoordinates(void *, s32, s32, u32);
extern void MoveCameraInFrames(s32, s32, u32);
extern void GetCamera(u16 *, u16 *);
extern void Cleanup(void);
extern void *CreateSequence(const void *, void *);
extern void *PollSequence(void *);
extern void *CreateBackground(s32, u16, s32, u32, u32, void **, const void *, void *);
extern void DestroyBackground(void *);
extern void EnableBackground(void *);
extern void LoadGraphic(const void *, u32, u32, u32, u32, u32);
extern u32 RecordAllowsFinal(void *, u32);
extern void *CreateRenderer(u8, u32, u32, u16, u16, u16, u16, u16, void *);
extern Row *RendererRows(void *);
extern void DestroyRenderer(void *);
extern void DisableRenderer(void *);
extern void EnableRenderer(void *, u32);
extern void ReadActorPosition(u32, u32, u16 *, u16 *, u16 *);
extern u32 RecordActor(void *);
extern void *CreateTimer(u32, u32, void *);
extern void *CreateExtra(const void *, u32, u32, u32, void *);
extern void *PollTimer(void *);
extern void *CreateInitial(void *, const void *, u32, u32, const u32 *, void *);
extern void *PollInitial(void *);
extern void StartRamp(Ramp *, s32, s32, u32);
extern void StepRamp(Ramp *);
extern void *CreateFinal(void *, u32, void *);
extern void *PollFinal(void *);

extern const ScanTable data_0894E6C0;
extern const u8 data_088F4D70[];
extern const u8 data_08399088[];
extern const u8 data_08399080[];
extern const u8 data_08399074[];
extern const u8 data_08399044[];
extern const u8 data_08399014[];

#define DISPLAY (&gDisplayRegisters)
#define SCAN_TABLE (&data_0894E6C0)

static inline void initialize_scanline_renderer(void *parent, Work *w)
{
    void *renderer;
    Row *rows;
    u16 row;
    u16 last;
    const ScanTable *table;

    renderer = CreateRenderer(2, 0x8000, 0, 120, 80, 256, 256, 0, parent);
    rows = RendererRows(renderer);
    table = SCAN_TABLE;
    for (row = 0; row < table->count; row++)
        rows[row].attribute = table->attribute[row];
    last = rows[row - 1].attribute;
    for (; row <= 159; row++)
        rows[row].attribute = last;
    EnableRenderer(renderer, 1);
    SetDisplayMode(1);
    w->renderer = renderer;
}

/* One frame of the scanline scroll: rows above the window edge repeat the
 * first attribute, the visible rows follow the table and the two ramps, and
 * the rest repeat the last attribute. */
static inline void update_scanlines(Work *w, Ramp *upper, Ramp *lower)
{
    s32 phase = w->phase;
    s32 vertical = w->vertical;
    s32 start = phase >> 8;
    s32 base = vertical >> 8;
    void *renderer = w->renderer;
    void **windows = w->windows;
    const ScanTable *table = SCAN_TABLE;
    Row *rows = RendererRows(renderer);
    s32 accumulated;
    u16 row;
    s16 i;
    u16 last;

    base <<= 8;
    accumulated = 0;
    row = 0;
    if (start <= 0) {
        for (i = start; i < 0; i++) {
            rows[row].attribute = table->attribute[0];
            rows[row].vertical = base + accumulated;
            accumulated += 64;
            row++;
        }
        DISPLAY->win0v_lo = -start;
        SetCoordinates(windows[0], 0, (s16)-start, 0);
        SetCoordinates(windows[1], 240, (s16)-start, 0);
    }
    StartRamp(upper, 64, 256, 31);
    StartRamp(lower, 256, 64, 127);
    if (start > 0) {
        for (i = 0; i < start && i <= 159; i++) {
            if (i <= 31)
                StepRamp(upper);
            else
                StepRamp(lower);
        }
        if (start <= 64) {
            SetCoordinates(windows[0], 0, (s16)-start, 0);
            SetCoordinates(windows[1], 240, (s16)-start, 0);
        }
    }
    i = 0;
    if (start >= 0)
        i = start;
    for (; i < table->count && row <= 159; i++, row++) {
        Ramp *ramp;
        u16 value;

        rows[row].attribute = table->attribute[i];
        if (i <= 31) {
            StepRamp(upper);
            ramp = upper;
        } else {
            StepRamp(lower);
            ramp = lower;
        }
        value = ramp->value;
        accumulated += (s16)value;
        rows[row].vertical = base + accumulated;
    }
    last = table->attribute[table->count - 1];
    for (; row <= 159; row++) {
        rows[row].attribute = last;
        rows[row].vertical = base + accumulated;
        accumulated += 64;
    }
    w->vertical -= 192;
}

u32 GraphicsObjectCallback48RetailAsm(void *parent, Event *event, Work *w)
{
    u16 actor[3];
    Ramp upper, lower;
    u16 camera[2];
    ChildPayload childEvent;
    u16 unusedCamera[2];
    u32 packedPoint;

    switch (event->phase) {
    case 0:
        w->mode = event->mode;
        w->record = event->record;
        if (w->mode == 0) {
            u32 actorId = RecordActor(w->record);
            u16 *y = &actor[1];
            u32 dy;

            ReadActorPosition(6, actorId, &actor[0], y, &actor[2]);
            actor[0] -= 120;
            dy = *y - 240;
            *y = dy;
            {
                u16 *x = &actor[0];
                u32 high = dy << 16;
                packedPoint = *x | high;
            }
            w->initial = CreateInitial(w->record, data_08399014,
                                       4, 6, &packedPoint, parent);
            w->vertical = 0;
            w->phase = -40960;
        }
        break;
    case 1:
        Cleanup();
        break;
    case 256:
        if (w->mode != 0) {
            w->initial = PollInitial(w->initial);
            if (w->initial == 0)
                event->phase = 263;
        } else {
            w->timer = CreateTimer(1, 30, parent);
            event->phase++;
        }
        break;
    case 257:
        w->initial = PollInitial(w->initial);
        if (w->initial == 0) {
            w->timer = PollTimer(w->timer);
            if (w->timer == 0) {
                u16 control;

                LoadGraphic(data_088F4D70, 0, 2, 0, 0, 1);
                w->sequence = CreateSequence(data_08399074, parent);
                initialize_scanline_renderer(parent, w);
                DISPLAY->winin_lo = 63 & ~GetFirstBlendTargetBit(2);
                DISPLAY->winout_lo = 63;
                DISPLAY->winout_hi = 63 & ~GetFirstBlendTargetBit(2);
                DISPLAY->win0h_hi = 148;
                DISPLAY->win0h_lo = 92;
                DISPLAY->win0v_hi = 0;
                DISPLAY->win0v_lo = 255;
                control = DISPLAY->display | 0x2000;
                DISPLAY->display = control | 0x8000;
                w->background = CreateBackground(0, 80, 0, 0, 2,
                        &w->windows[0], data_08399044, parent);
                EnableBackground(w->background);
                w->extra = CreateExtra(data_08399080, 1, 4, 0, parent);
                event->phase++;
            }
        }
        break;
    case 258:
        update_scanlines(w, &upper, &lower);
        w->sequence = PollSequence(w->sequence);
        if (w->sequence == 0) {
            u16 *cameraY = &camera[1];

            GetCamera(&camera[0], cameraY);
            MoveCameraInFrames((s16)camera[0], (s16)(*cameraY + 160), 80);
            event->phase++;
        }
        break;
    case 259:
        update_scanlines(w, &upper, &lower);
        w->phase += 512;
        if (w->phase >= 0) {
            w->phase = 0;
            w->delay = 90;
            event->phase++;
        }
        break;
    case 260:
        update_scanlines(w, &upper, &lower);
        if (--w->delay == 0) {
            childEvent.record = w->record;
            w->child = CreateTask(func_080EBAA0, 20, &childEvent, parent);
            GetCamera(&unusedCamera[0], &unusedCamera[1]);
            w->extra = CreateExtra(data_08399088, 3, 4, 0, parent);
            event->phase++;
        }
        break;
    case 261:
        update_scanlines(w, &upper, &lower);
        w->phase += 512;
        if (w->phase > 419 && IsTaskDone(w->child) != 0) {
            DestroyTask(w->child);
            w->child = 0;
            DestroyRenderer(w->renderer);
            DestroyBackground(w->background);
            event->phase++;
        }
        break;
    case 262: {
        u16 control;

        DISPLAY->display &= ~GetBackgroundDisplayBit(2);
        DisableRenderer(w->renderer);
        control = DISPLAY->display & 0xDFFF;
        DISPLAY->display = control & 0x7FFF;
        SetDisplayMode(0);
        if ((u8)RecordAllowsFinal(w->record, 0))
            event->phase++;
        else
            event->phase = 2;
        break;
    }
    case 263:
        w->final = CreateFinal(w->record, 5, parent);
        event->phase++;
        break;
    case 264:
        w->final = PollFinal(w->final);
        if (w->final == 0)
            event->phase = 2;
        break;
    }
    return 0;
}
