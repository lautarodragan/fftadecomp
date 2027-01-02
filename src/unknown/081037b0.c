/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: Parked/081037B0/081037B0.c (upstream parked it for a proof-tool
 * check; its text bytes are identical to the ROM)
 * Original SHA-256: 02334782ac610323e0ae6f2f1835e4fb8486c266e0c13eed4cb168135a7dbbab
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505;
 * the seven array initializers are packed-struct initializations from their ROM
 * constants (same memcpy copies and stack slots, no local .rodata).
 * Local adaptation: hex dump removed from a comment.
 */
/* Complete target [0x081037B0, 0x08103E12), 1634 bytes including the literal
 * pools, sha1 of the ROM bytes 699d2607f31ee206aeabbef0dc46e0a85ab00213.
 * The seven array initialisers are the ROM bytes at 0x08149DFC..0x08149E30.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    s16 x, y;
} Point;

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *actor;
    u8 unknown_08[0xE];
    u16 flag;
} Descriptor;

typedef struct {
    u16 phase;
    u16 unknown_02;
    Point *start;
    Point *end;
    u8 *status;
    u8 unknown_10[4];
    u16 index;
    u16 delay;
    u8 unknown_18[4];
} ChildDescriptor;

typedef struct {
    u8 flag;
    u8 unknown_01;
    u16 timer;
    s16 x;
    s16 y;
    u8 index;
    u8 arrow_status[3];
    u8 segment_status[4];
    u8 ready;
    u8 unknown_11[3];
    Point points[5];
    void *arrows[3];
    void *segments[4];
    void *sprites[2];
    void *unknown_4C;
    void *animation;
    void *resource;
    void *actor;
    void *object;
    void *coordinates;
    void *child;
    void *initial;
    void *record;
    void *preparation;
    void *effect;
} Payload;

typedef u32 (*TaskCallback)(void *, ChildDescriptor *, void *);

/* Array initializer constants at their ROM addresses. */
/* Packed: the initializer copies are byte copies (memcpy), as for the
 * original s16[4] arrays; a word-aligned struct would be copied inline. */
typedef struct {
    s16 v[4];
} __attribute__((packed)) Halfwords4;
extern const Halfwords4 data_08149DFC; /* x_offsets = {144, 144, -144, -144} */
extern const Halfwords4 data_08149E04; /* y_offsets = {-96, 96, 96, -96} */
extern const Halfwords4 data_08149E10; /* target_x = {-64, -64, -176, -176} */
extern const Halfwords4 data_08149E18; /* target_y = {-112, -48, -48, -112} */
extern const Halfwords4 data_08149E20; /* sprite_x = {-4, -4, 4, 4} */
extern const Halfwords4 data_08149E28; /* sprite_y = {-10, -14, -14, -10} */
typedef struct {
    u8 v[3];
} __attribute__((packed)) Bytes3;
extern const Bytes3 data_08149E0C; /* delays = {3, 0, 6} */
extern const u8 data_0839F1E8[];
extern const u8 data_0839F224[];
extern const u8 data_0839F254[];
extern const u8 data_0839F268[];
extern const u8 data_0839F274[];
extern const u8 data_0839F27C[];
extern const u8 data_08502A10[];
extern const u8 data_089492DC[];

/* Called by the compiler for the seven array initialisers (0x08103802,
 * 0x0810380E, 0x081039F8, 0x08103A8E, 0x08103A9A, 0x08103AA8, 0x08103AB8). */
extern void *memcpy(void *, const void *, unsigned long);
extern void *func_080E03F8(void *, const void *, u8, u8, u32, void *);
extern void func_080D38B4(void);
extern void *func_080E05DC(void *);
extern u8 func_080D3B54(void *);
extern void *func_080DDF68(void *, void **, u16, u8, u8 *, const void *, u16,
                           u16, void *);
extern void *func_080DD4A4(void *, u8);
extern void *func_080DD4C4(void *);
extern void func_080DBDA0(void *, s16 *, s16 *, s16 *);
extern s8 func_080DBC88(void *);
extern u16 func_08141860(s16 horizontal, s16 vertical);
extern s32 func_08141870(s32 numerator, s32 denominator);
extern s32 func_08007A4C(u8 angle);
extern s16 func_08007A60(u8 angle);
extern void *func_08005B6C(TaskCallback callback, u16 payload_size,
                           ChildDescriptor *descriptor, void *parent);
extern u32 func_081031AC(void *, ChildDescriptor *, void *);
extern u32 func_08103510(void *, ChildDescriptor *, void *);
extern void func_080DE3BC(void *, u8);
extern void *func_080D5DD4(const void *header, u16 index, s16 x, s16 y,
                           u16 height, u8 mode, u8 palette);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern u16 MoveCameraInFrames(s16, s16, u16);
extern void *RemoveSpriteIfFinished(void *);
extern void SetSpriteOamPriority(void *, u8);
extern void HideSpriteWhenFinished(void *);
extern u8 func_080E0570(void **, int);
extern u8 func_080D5F24(void **, u16);
extern u8 func_080D8858(void *, u16);
extern void *func_080DD748(void *, s16 *, s16 *, s16 *);
extern void *func_080D6098(s16, s16, u16, u8, u16, void *, const void *,
                           void *);
extern void *func_080D4704(const void *, void *);
extern void *func_080D4774(void *);
extern void *func_080DCFE4(void *, const void *, u8, u16, u16, void *, s16);
extern void *func_080D6134(void *);
extern u8 func_080DE244(void *);
extern void *func_080DBA5C(void *);

u32 func_081037B0(void *task, Descriptor *d, Payload *p)
{
    u8 mode;
    u16 flags;

    switch (d->phase) {
    case 0:
        p->flag = d->flag;
        p->actor = d->actor;
        mode = 5;
        if (p->flag != 0)
            mode = 0;
        p->initial = func_080E03F8(p->actor, data_0839F1E8, mode, 0, 0, task);
        break;
    case 1:
        func_080D38B4();
        break;
    case 0x100:
        p->initial = func_080E05DC(p->initial);
        if (p->initial != 0)
            break;
        if (func_080D3B54(p->actor) != 0) {
            d->phase = 2;
            break;
        }
        p->preparation = func_080DDF68(p->actor, &p->object, 0x8007, 1,
                                       &p->ready, data_0839F268, 5, 0, task);
        d->phase++;
        break;
    case 0x101: {
        Halfwords4 x_offsets = data_08149DFC;
        Halfwords4 y_offsets = data_08149E04;
        s16 x, y, z;
        u8 facing;
        u8 angle;
        int dx, dy;
        u8 i;

        if (p->ready == 0)
            break;
        p->child = func_080DD4A4(p->actor, 0);
        p->coordinates = func_080DD4C4(p->child);
        func_080DBDA0(p->coordinates, &x, &y, &z);
        p->points[4].x = x;
        p->points[4].y = y - 16;
        facing = func_080DBC88(p->object);
        p->points[0].x = p->points[4].x + x_offsets.v[facing];
        p->points[0].y = p->points[4].y + y_offsets.v[facing];
        dx = p->points[4].x - p->points[0].x;
        dy = p->points[4].y - p->points[0].y;
        angle = func_08141860(dx, dy) >> 8;
        dx = func_08141870(dx, 4);
        dy = func_08141870(dy, 4);
        for (i = 1; i < 4; i++) {
            p->points[i].x = p->points[i - 1].x + dx;
            p->points[i].y = p->points[i - 1].y + dy;
        }
        /* Three assignments each: the sine is in r5 (0x0810399C), the
         * product goes back to r5 (0x081039A2) and the shift stays apart
         * (0x081039A4).  One expression folds to an asrs #5. */
        dx = (s16)func_08007A4C(angle);
        dx *= 40;
        dx >>= 8;
        dy = func_08007A60(angle);
        dy *= 40;
        dy >>= 8;
        for (i = 1; i < 4; i++) {
            if (i & 1) {
                p->points[i].x -= dx;
                p->points[i].y += dy;
            } else {
                p->points[i].x += dx;
                p->points[i].y -= dy;
            }
        }
        d->phase++;
        break;
    }
    case 0x102: {
        Bytes3 delays = data_08149E0C;
        ChildDescriptor child;
        s16 x, y, z;
        Point position;
        u8 i;

        func_080DBDA0(p->object, &x, &y, &z);
        position.x = x;
        position.y = y - 12;
        child.start = &position;
        child.end = &p->points[0];
        for (i = 0; i < 3; i++) {
            child.status = &p->arrow_status[i];
            child.index = i;
            child.delay = delays.v[i];
            p->arrows[i] = func_08005B6C(func_081031AC, 0x120, &child, task);
        }
        d->phase++;
        break;
    }
    case 0x103: {
        Halfwords4 target_x = data_08149E10;
        Halfwords4 target_y = data_08149E18;
        Halfwords4 sprite_x = data_08149E20;
        Halfwords4 sprite_y = data_08149E28;
        s16 x, y, z;
        u8 facing;
        u8 i;

        if (p->arrow_status[0] == 0 || p->arrow_status[1] == 0 ||
            p->arrow_status[2] == 0)
            break;
        func_080DE3BC(p->object, 0);
        func_080DBDA0(p->object, &x, &y, &z);
        facing = func_080DBC88(p->object);
        p->sprites[0] = func_080D5DD4(data_08502A10, 11, x + sprite_x.v[facing],
                                      y + sprite_y.v[facing], 0x393, 6, 0);
        p->effect = func_080DFD8C(data_0839F27C, 2, 4, 0, task);
        for (i = 0; i < 3; i++)
            p->arrow_status[i] = 2;
        MoveCameraInFrames(p->points[4].x + target_x.v[facing],
                      p->points[4].y + target_y.v[facing], 60);
        d->phase++;
        break;
    }
    case 0x104:
        p->sprites[0] = RemoveSpriteIfFinished(p->sprites[0]);
        if (p->sprites[0] != 0)
            break;
        if (p->arrow_status[0] != 3)
            break;
        p->sprites[0] = func_080D5DD4(data_08502A10, 11, p->points[0].x,
                                      p->points[0].y, 0x393, 6, 0);
        SetSpriteOamPriority(p->sprites[0], 0xFF);
        HideSpriteWhenFinished(p->sprites[0]);
        p->timer = 20;
        d->phase++;
        break;
    case 0x105:
        if (--p->timer != 0)
            break;
        p->sprites[1] = func_080D5DD4(data_08502A10, 12, p->points[0].x,
                                      p->points[0].y, 0x393, 6, 0);
        SetSpriteOamPriority(p->sprites[1], 0xFF);
        HideSpriteWhenFinished(p->sprites[1]);
        d->phase++;
        break;
    case 0x106: {
        ChildDescriptor child;

        for (p->index = 0; p->index < 4; p->index++) {
            child.index = p->index;
            child.start = &p->points[p->index];
            child.end = &p->points[p->index + 1];
            child.status = &p->segment_status[p->index];
            p->segments[p->index] = func_08005B6C(func_08103510, 0x48, &child,
                                                  task);
        }
        p->index = 0;
        p->timer = 24;
        d->phase++;
        break;
    }
    case 0x107:
        if (p->timer != 0 && --p->timer != 0)
            break;
        if (p->segment_status[0] == 0)
            break;
        p->segment_status[0] = 2;
        p->index++;
        d->phase++;
        break;
    case 0x108:
        /* BUG (possible, not reproduced): nothing bounds p->index here.  The
         * index reaches 4 in this phase (0x08103CF6..0x08103CFC).  If
         * func_080D5F24 has not reported both sprites done on the frame the
         * index reaches 4, this phase runs again and the loads at 0x08103CD2
         * and 0x08103CDC read segment_status[4], which is p->ready; the store
         * at 0x08103CE4 can set it to 2.  Not reproduced. */
#ifdef BUGFIX
        if (p->index < 4 && p->segment_status[p->index] <= 1 &&
            p->segment_status[p->index - 1] == 3) {
#else
        if (p->segment_status[p->index] <= 1 &&
            p->segment_status[p->index - 1] == 3) {
#endif
            p->segment_status[p->index] = 2;
            p->index++;
        }
        func_080E0570(p->segments, 4);
        if (p->index <= 3)
            break;
        if (func_080D5F24(p->sprites, 2))
            d->phase++;
        break;
    case 0x109:
        if (!func_080E0570(p->arrows, 3))
            break;
        if (p->segment_status[3] <= 2)
            break;
        if (func_080D8858(p->actor, 0) == 0) {
            d->phase = 0x10A;
            break;
        }
        p->coordinates = func_080DD748(p->child, &p->x, &p->y, 0);
        p->animation = func_080D6098(p->x, p->y, 0, 1, 2, p->sprites,
                                     data_0839F224, task);
        p->resource = func_080D4704(data_089492DC, task);
        /* The 4 is loaded at 0x08103D7A, ahead of the first argument
         * (0x08103D7C); a literal argument is loaded after the second
         * (it compiles to ldr r0; ldr r1; movs r2,#4). */
        flags = 4;
        p->record = func_080DCFE4(p->child, data_0839F254, 12, 20, flags, task,
                                  20);
        p->effect = func_080DFD8C(data_0839F274, 1, 20, 0, task);
        d->phase++;
        break;
    case 0x10A:
        if (!func_080E0570(p->segments, 4))
            break;
        p->resource = func_080D4774(p->resource);
        if (p->resource != 0)
            break;
        p->animation = func_080D6134(p->animation);
        if (p->animation != 0)
            break;
        if (!func_080DE244(p->object))
            break;
        p->record = func_080DBA5C(p->record);
        if (p->record == 0)
            d->phase = 2;
        break;
    }
    return 0;
}
