/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: Parked/0800B568/0800B568.c
 * Original SHA-256: 0a48b978d25b3e14a381994a31d0d846044a08e78d4204d066958922f44fe8a6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete [0x0800B568, 0x0800BB60): 1528 bytes, 716 instructions, 13
 * literal words in seven pools.
 *
 * Updates both tile-map records (src/0800AFAC.c, src/0800B0AC.c): clears the
 * record's buffer when it has to be redrawn, steps and draws every node of
 * its list, frees the nodes that finished, and queues the buffer for
 * transfer.  Field names follow the siblings: the node is the table of
 * src/0800ACA8.c, src/0800ADD8.c, src/0800AEA0.c and src/0800AF04.c and the
 * view of src/0800A71C.c and src/0800AA54.c; src/0800B2A4.c creates it.
 */

typedef struct Node {
    u8 index;
    u8 status;
    u16 flags;
    s16 timer;
    s16 current;
    u8 x;
    u8 y;
    u16 loop_start;
    u16 end;
    u16 unknown_0E;
    u16 unknown_10;
    u16 unknown_12;
    const u8 *frames;
    const u8 *data;
    u8 unknown_1C;
    u8 unknown_1D;
    u8 record_width;
    u8 record_height;
    struct Node *previous;
    struct Node *next;
} Node;

typedef struct {
    u8 *buffer;
    u8 *destination;
    u16 format;
    u16 size;
    u8 width;
    u8 height;
    u16 byte_count;
    u16 flags;
    u16 unknown_12;
    u32 fill;
    s16 x;
    s16 y;
    u8 layer;
    u8 unknown_1D;
    s16 scroll_x;
    s16 scroll_y;
    u16 unknown_22;
    Node *head;
} Record02009000;

/* A queued copy, src/08000C08.c: 0x1C bytes, from the ROM's stride
 * (0x0800BAAE-0x0800BAB2). */
typedef struct {
    u8 unknown_00[0x1C];
} Transfer;

extern Record02009000 g_records_02009000[];
extern void *data_02008FF8;
extern u8 data_02009050;
extern Transfer data_02009058[];

extern void CpuFastSet(const void *source, void *destination, u32 control);
extern u16 GetLayerStepNumber(Node *node);
extern void GetLayerStep(Node *node, s16 index, u16 *first, u16 *second,
                          u16 *third, u16 *fourth);
extern void GetLayerPicture(Node *node, u16 index, u32 *offset, u16 *first,
                          u16 *second, u16 *third, u16 *fourth);
extern void DrawLayerPicture(const u8 *layout, Node *node, u8 x, u8 y, u16 flip);
extern void DrawRotatedLayerPicture(const u8 *layout, Node *node, u8 x, u8 y);
extern u8 AdvanceLayerStep(Node *node, u16 delay);
extern void FreeMemory(void *owner, u8 *object);
extern void QueueDmaCopy32(Transfer *transfer, const void *source,
                          void *destination, u16 words);
extern void QueueDmaCopyRows32(Transfer *transfer, const void *source,
                          void *destination, u16 count, u16 first, u16 second,
                          u16 third);
extern void func_0800B0AC(u8 index);

/* An inlined copy of func_0800C224 (src/0800C224.c), at 0x0800BA2C-0x0800BA60.
 * The ROM gives the parameter a register of its own (`adds r4, r6, #0` at
 * 0x0800BA2C, passed on at 0x0800BA5C), which agbcc's inliner does only for a
 * parameter the function assigns. */
static inline void free_node(Node *node)
{
    if (node != 0) {
        Node *previous = node->previous;
        Node *next = node->next;

        if (previous != 0)
            previous->next = next;
        else
            g_records_02009000[node->index].head = next;
        if (next != 0)
            next->previous = previous;
        FreeMemory(data_02008FF8, (u8 *)node);
        node = 0;
    }
}

/* The next of the eight queued copies; the ROM has it twice, at
 * 0x0800BA9A-0x0800BAB6 and 0x0800BAF8-0x0800BB14. */
static inline Transfer *next_transfer(void)
{
    data_02009050++;
    if (data_02009050 > 7)
        data_02009050 = 0;
    return &data_02009058[data_02009050];
}

/* Steps a node whose frame entries carry an offset (flag 8) and draws its
 * frame, 0x0800B612-0x0800B7DC.  This and update_plain are functions of
 * their own in the ROM's source: their eight output halfwords share
 * sp+0x10..0x1F while each `offset` has a slot of its own (sp+0x20, sp+0x24),
 * and the addresses passed in registers are not reused after the calls.
 *
 * `flags | 0x200` is what the ROM tests: it ORs 0x200 into the flags and
 * compares the result with zero (0x0800B6DA-0x0800B6E4, 0x0800B76C-0x0800B778),
 * so the test never fails.  0x200 is a flag src/0800B2A4.c and src/0800B394.c
 * set on a new node, so `&` may have been meant. */
static inline void update_offset(Node *node)
{
    s16 entry;
    u16 delay;
    u16 offset_x;
    u16 offset_y;
    u16 width;
    u16 height;
    u16 origin_x;
    u16 origin_y;
    u32 offset;
    u16 flip;
    s32 flip_x;
    s32 flip_y;
    Record02009000 *record;

    GetLayerStep(node, GetLayerStepNumber(node), (u16 *)&entry, &delay, &offset_x,
                  &offset_y);
    GetLayerPicture(node, entry & 0x3FFF, &offset, &width, &height, &origin_x,
                  &origin_y);
    flip = 0;
    flip_x = 0;
    flip_y = 0;
    if (entry & 0x4000) {
        flip = 0x400;
        flip_x = 1;
    }
    if (entry & 0x8000) {
        flip |= 0x800;
        flip_y = 1;
    }
    entry &= 0x3FFF;
    if (node->flags & 0x400)
        flip_x ^= 1;
    if (node->flags & 0x800)
        flip_y ^= 1;
    record = &g_records_02009000[node->index];
    if (node->flags & 1) {
        if (node->flags | 0x200) {
            if (flip_x)
                g_records_02009000[node->index].scroll_x =
                    width * 8 - origin_x - offset_x;
            else
                g_records_02009000[node->index].scroll_x = origin_x - offset_x;
            if (flip_y)
                g_records_02009000[node->index].scroll_y =
                    height * 8 - origin_y - offset_y;
            else
                g_records_02009000[node->index].scroll_y = origin_y - offset_y;
        }
        if (record->flags & 0x10)
            DrawLayerPicture(node->frames + offset, node, node->x, node->y, flip);
    } else {
        if (node->flags | 0x200) {
            g_records_02009000[node->index].scroll_x = origin_x - offset_x;
            g_records_02009000[node->index].scroll_y = origin_y - offset_y;
        }
        if (record->flags & 0x10)
            DrawRotatedLayerPicture(node->frames + offset, node, node->x, node->y);
    }
    record->flags &= 0xFFEF;
    if (AdvanceLayerStep(node, delay))
        record->flags |= 0x10;
}

/* The same for a node without offsets, 0x0800B7E4-0x0800BA1A; flag 0x1000
 * (src/0800B47C.c) repeats the frame over the record.  The always-true
 * tests are at 0x0800B934-0x0800B940 and 0x0800B9AE-0x0800B9BA. */
static inline void update_plain(Node *node)
{
    s16 entry;
    u16 delay;
    u16 offset_x;
    u16 offset_y;
    u16 width;
    u16 height;
    u16 origin_x;
    u16 origin_y;
    u32 offset;
    u16 flip;
    s32 flip_x;
    s32 flip_y;
    Record02009000 *record;

    GetLayerStep(node, GetLayerStepNumber(node), (u16 *)&entry, &delay, &offset_x,
                  &offset_y);
    GetLayerPicture(node, entry & 0x3FFF, &offset, &width, &height, &origin_x,
                  &origin_y);
    flip = 0;
    flip_x = 0;
    flip_y = 0;
    if (entry & 0x4000) {
        flip = 0x400;
        flip_x = 1;
    }
    if (entry & 0x8000) {
        flip |= 0x800;
        flip_y = 1;
    }
    entry &= 0x3FFF;
    if (node->flags & 0x400)
        flip_x ^= 1;
    if (node->flags & 0x800)
        flip_y ^= 1;
    record = &g_records_02009000[node->index];
    if (node->flags & 1) {
        const u8 *layout = node->frames + offset;

        if (node->flags & 0x1000) {
            if (record->flags & 0x10) {
                u8 right = node->record_width;
                u8 bottom = node->record_height;
                u16 x;
                u16 y;

                for (y = node->y; y < bottom; y += height)
                    for (x = node->x; x < right; x += width)
                        DrawLayerPicture(layout, node, x, y, flip);
            }
        } else {
            if (node->flags | 0x200) {
                if (flip_x)
                    g_records_02009000[node->index].scroll_x =
                        width * 8 - origin_x;
                else
                    g_records_02009000[node->index].scroll_x = origin_x;
                if (flip_y)
                    g_records_02009000[node->index].scroll_y =
                        height * 8 - origin_y;
                else
                    g_records_02009000[node->index].scroll_y = origin_y;
            }
            if (record->flags & 0x10)
                DrawLayerPicture(layout, node, node->x, node->y, flip);
        }
    } else {
        if (node->flags | 0x200) {
            g_records_02009000[node->index].scroll_x = origin_x;
            g_records_02009000[node->index].scroll_y = origin_y;
        }
        if (record->flags & 0x10)
            DrawRotatedLayerPicture(node->frames + offset, node, node->x, node->y);
    }
    record->flags &= 0xFFEF;
    if (AdvanceLayerStep(node, delay))
        record->flags |= 0x10;
}

void func_0800B568(void)
{
    u16 i;

    for (i = 0; i < 2; i++) {
        Record02009000 *record = &g_records_02009000[i];
        Node *node = record->head;
        s32 redraw;
        u16 count;
        u16 j;

        if (node == 0)
            continue;
        redraw = 1;
        if (!(record->flags & 8))
            record->flags |= 0x10;
        if ((record->flags & 1) && !(record->flags & 2))
            redraw = 0;
        else if (!(record->flags & 0x10))
            redraw = 0;
        if (redraw) {
            /* The SDK's CpuFastFill(record->fill, record->buffer,
             * record->byte_count) with its volatile temporary
             * (fftadecomp-kit#164): the word sits at sp+0x0C, below the
             * inlined functions' frames, and a plain u32 gets its slot after
             * them (sp+0x1C). */
            {
                volatile u32 tmp = record->fill;
                CpuFastSet((void *)&tmp, record->buffer,
                              (record->byte_count / 4 & 0x1FFFFF) | 0x01000000);
            }
            record->flags &= 0xFFFD;
        }
        while (node != 0) {
            Node *next = node->next;

            if (node->status != 1) {
                if (node->flags & 8)
                    update_offset(node);
                else
                    update_plain(node);
                if (node->status == 1) {
                    if (node->flags & 0x80)
                        free_node(node);
                }
            }
            node = next;
        }
        count = 0;
        if (record->format == 0) {
            if (record->size == 0x4000)
                count = 2;
            else if (record->size == 0xC000)
                count = 4;
        }
        if (count == 0) {
            QueueDmaCopy32(next_transfer(), record->buffer, record->destination,
                          record->byte_count >> 2);
        } else {
            /* A map two screens wide is stored 64 tiles to the row: each of
             * its 32x32 screens goes out as 32 rows of 0x40 bytes. */
            for (j = 0; j < count; j++) {
                u16 offset = (j >> 1) << 12;
                u8 *source;
                u8 *destination;

                offset += (j & 1) << 6;
                source = record->buffer + offset;
                destination = record->destination + (u16)(j << 11);
                QueueDmaCopyRows32(next_transfer(), source, destination, 0x10, 0x20,
                              0x80, 0x40);
            }
        }
        func_0800B0AC(i);
    }
}
