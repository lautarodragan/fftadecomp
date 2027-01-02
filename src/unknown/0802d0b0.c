#define ADDRESS_03003B20 0x03003b20

#include "ffta/unsigned_types.h"
typedef signed short s16;
struct UnitRecord;
struct PrimaryUnitPayload {
    u16 operation;
    u16 unknown2;
    s16 x;
    s16 y;
    s16 secondary_x;
    u16 height;
    struct UnitRecord *unit;
    u16 flags;
    u8 status;
    u8 unknown19;
    u8 kind;
    u8 unknown21[3];
    u8 transfer_count;
    u8 transfer_index;
    u16 transfer_bytes;
    u8 *destination;
    u8 *source;
    u32 field36;
};
struct UnitTaskRequest { u16 operation; u16 unknown2; struct UnitRecord *unit;
    u8 unknown8[12]; u16 flags; u8 unknown22[6]; };
struct TaskSlots { u8 unknown0[8]; void *primary; };
struct LayerBindings { u16 *unknown0; u16 *horizontal; };
struct DisplayShadow { u16 control; };
struct TaskVisualRecord;
typedef void (*MemoryCopy)(void *, const void *, u32);
extern struct TaskSlots *gUnitTaskContext;
extern struct LayerBindings gBackground2;
extern struct LayerBindings gBackground3;
extern struct DisplayShadow gDisplayRegisters;
extern MemoryCopy gCopyBytes;
extern void SetUpBackground(u32, u32, u32, u32, u32, void *, void *);
extern void PreparePrimaryContents(struct PrimaryUnitPayload *, u8);
extern void UpdatePrimaryContents(struct PrimaryUnitPayload *, u8);
extern void ClearPrimaryContents(struct PrimaryUnitPayload *);
extern void RestorePrimaryContents(struct PrimaryUnitPayload *);
extern void PreparePrimaryTransfer(struct PrimaryUnitPayload *);
extern void DrawPrimaryContents(struct PrimaryUnitPayload *);
extern struct TaskVisualRecord *TakeUnitTaskRingRecord(void);
extern void QueueDmaCopy32(struct TaskVisualRecord *, void *, const void *, u32);

typedef char transfer_offset_check[(u32)&((struct PrimaryUnitPayload *)0)->destination==28?1:-1];
/* Original request continuations remain separate; helpers may change payload fields. */
static inline void SetLayerOrigins(struct PrimaryUnitPayload *payload)
{
    *gBackground2.horizontal = 512 - (u16)payload->x;
    *gBackground3.horizontal = 512 - (u16)payload->x;
}

u32 RunPrimaryUnitTask(void *ignored_task, struct UnitTaskRequest *request,
                       struct PrimaryUnitPayload *payload)
{
    u32 flags;

    switch (request->operation) {
    case 1:
        if (gUnitTaskContext != 0)
            gUnitTaskContext->primary = 0;
        break;
    case 0:
        SetUpBackground(2, 1, 0, 0, 0, (void *)0x06008000, (void *)0x0600e000);
        SetUpBackground(3, 1, 1, 0, 0, (void *)0x06008000, (void *)0x06005000);
        gDisplayRegisters.control |= 0xc00;
        payload->status = 1;
        payload->unit = request->unit;
        payload->flags = request->flags;
        payload->x = -136;
        payload->y = 13;
        payload->secondary_x = -136;
        payload->height = 152;
        SetLayerOrigins(payload);
        break;
    case 261:
        if (payload->status & 16)
            DrawPrimaryContents(payload);
        break;
    case 269:
        request->operation = 256;
        break;
    case 256:
        payload->kind = 7;
        PreparePrimaryContents(payload, 7);
        payload->operation = 257;
        request->operation = 267;
        SetLayerOrigins(payload);
        break;
    case 266:
        payload->unit = request->unit;
        payload->flags = request->flags;
        payload->kind = (payload->flags >> 4) & 1;
        PreparePrimaryContents(payload, payload->kind);
        flags = (u16)(payload->flags & 16);
        payload->operation = flags != 0 ? 268 : 258;
        if (flags != 0)
            payload->secondary_x = -136;
        request->operation = 267;
        break;
    case 267:
        UpdatePrimaryContents(payload, payload->kind);
        DrawPrimaryContents(payload);
        request->operation = payload->operation;
        break;
    case 257:
        payload->x += 18;
        if (payload->transfer_index < payload->transfer_count) {
            QueueDmaCopy32(TakeUnitTaskRingRecord(), payload->destination,
                                 payload->source, payload->transfer_bytes >> 2);
            payload->source += payload->transfer_bytes;
            payload->destination += payload->transfer_bytes;
            if (++payload->transfer_index == payload->transfer_count)
                gCopyBytes((void *)ADDRESS_03003B20, (u8 *)gUnitTaskContext + 0x1f9c, 96);
        }
        if (payload->x >= 0 && payload->transfer_index == payload->transfer_count) {
            payload->x = 0;
            payload->status = 2;
            request->operation = 258;
        }
        payload->secondary_x = payload->x;
        DrawPrimaryContents(payload);
        SetLayerOrigins(payload);
        break;
    case 268:
        payload->secondary_x += 18;
        if (payload->transfer_index < payload->transfer_count) {
            QueueDmaCopy32(TakeUnitTaskRingRecord(), payload->destination,
                                 payload->source, payload->transfer_bytes >> 2);
            payload->source += payload->transfer_bytes;
            payload->destination += payload->transfer_bytes;
            if (++payload->transfer_index == payload->transfer_count)
                gCopyBytes((void *)ADDRESS_03003B20, (u8 *)gUnitTaskContext + 0x1f9c, 96);
        }
        if (payload->secondary_x >= 0 && payload->transfer_index == payload->transfer_count) {
            payload->secondary_x = payload->x;
            payload->status = 2;
            request->operation = 258;
        }
        DrawPrimaryContents(payload);
        break;
    case 259:
        request->operation = 261;
        if (payload->status != 3) {
            request->operation = 262;
            SetLayerOrigins(payload);
        }
        DrawPrimaryContents(payload);
        break;
    case 258:
        DrawPrimaryContents(payload);
        break;
    case 262:
        payload->x -= 18;
        if (payload->x <= -136) {
            payload->x = -136;
            PreparePrimaryTransfer(payload);
            request->operation = 263;
        }
        payload->secondary_x = payload->x;
        SetLayerOrigins(payload);
        break;
    case 263:
        *gBackground2.horizontal = 0;
        *gBackground3.horizontal = 0;
        request->operation = 261;
        payload->status = 3;
        break;
    case 260:
        payload->unit = request->unit;
        payload->flags = request->flags;
        payload->x = -136;
        payload->y = 13;
        payload->secondary_x = -136;
        payload->height = 152;
        payload->field36 = 0;
        SetUpBackground(2, 1, 0, 0, 0, (void *)0x06008000, (void *)0x0600e000);
        SetUpBackground(3, 1, 1, 0, 0, (void *)0x06008000, (void *)0x06005000);
        gDisplayRegisters.control |= 0xc00;
        SetLayerOrigins(payload);
        payload->status = 1;
        break;
    case 264:
        if (!(payload->status & 16)) {
            ClearPrimaryContents(payload);
            payload->status |= 16;
        }
        DrawPrimaryContents(payload);
        request->operation = 261;
        break;
    case 265:
        if (payload->status != 2) {
            RestorePrimaryContents(payload);
            payload->status = 2;
        }
        DrawPrimaryContents(payload);
        request->operation = 258;
        break;
    }
    return 0;
}
