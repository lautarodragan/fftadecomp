/* Pure-C candidate, 2 of 1,168 bytes differ: at 0x0804C3B2 the original
 * forms "flags & 8" as MOVS r0,#8 / ANDS r0,r1 (destination tied to the
 * constant, so flags stays live); this source ties it to flags (ANDS r1,r0).
 * Everything else, including the loop/switch half shared with 0813B6A4, is
 * exact. Bindings: undone/0804C044.bindings.s.
 * What closed the earlier register differences: the bob branch assigns x/y
 * locals before its call; the modulo stores go through a block-local root
 * pointer; the post-call flag tests read gMarkerRoot directly.
 * Tried for the last AND: (u8)/(u32)/(s32) casts, 8 & flags, != 0, ternary,
 * marker->flags, u16/s16 flags, dropping the u8 hidden temporary. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct RestoreFrame { u16 resource_index, duration; } RestoreFrame;
typedef struct RestoreDisplayRecord {
    RestoreFrame *frames;
    const u8 *direct_list;
    u16 frame_index, mode_counter;
    u8 format, active, frame_count, tick;
    u8 x, y, palette, priority, attributes, opaque21;
    u16 tile_offset;
    const u8 *resource_bank;
} RestoreDisplayRecord;
typedef struct RestoreDisplayRegistry {
    u16 count;
    u16 opaque02;
    RestoreDisplayRecord *records;
} RestoreDisplayRegistry;
typedef struct RestoreCursorState {
    u8 opaque00[0x2159];
    u8 motion_flags;
    u8 opaque215A[0x2260-0x215A];
    s16 origin_x, origin_y;
    u8 motion_index, record_index;
    u8 opaque2266[2];
    u8 x_offset, y_offset;
} RestoreCursorState;
typedef struct OneSpriteList { u16 count, attr0, attr1, attr2; } OneSpriteList;
typedef char RestoreRecordSizeCheck[sizeof(RestoreDisplayRecord)==28 ? 1 : -1];
typedef char RestoreFrameSizeCheck[sizeof(RestoreFrame)==4 ? 1 : -1];
typedef char OneSpriteSizeCheck[sizeof(OneSpriteList)==8 ? 1 : -1];
extern RestoreDisplayRegistry NativeRestoreDisplayRegistry;
extern RestoreCursorState *NativeRestoreCursorRoot;
extern const s8 NativeRestoreCursorMotion[];
extern void AppendRestoreBank48(const void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32) asm("RetailCall_08001cf0");
extern void AppendRestoreActiveBank(const void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32) asm("RetailCall_08001f34");
extern s32 RestoreSignedModulo(s32,s32) asm("RetailCall_08142950");
typedef struct MarkerView {
    u8 flags;
    u8 opaque01[23];
    u8 target;
    u8 slide;
} MarkerView;
typedef struct MarkerSlot { u8 x, y, opaque02[2]; } MarkerSlot;
typedef struct MarkerState {
    u8 opaque000[4];
    MarkerView *view;
    u8 opaque008[0xEDC-0x008];
    MarkerSlot slots[16];
    u8 opaque_f1c;
    u8 phase;
    u8 opaque_f1e;
    u8 selection;
    u8 opaque_f20;
    u8 flags;
} MarkerState;
extern MarkerState *gMarkerRoot;
extern s8 data_030009E0[];
extern const s8 gMarkerSwingOffsets[];
extern const s8 gMarkerBobOffsets[];
extern const u8 gMarkerBank_083919B0[];
extern const u8 gMarkerBank_083919BE[];
extern const u8 gMarkerBank_083919C6[];
extern const u8 gMarkerBank_083919CE[];
extern u32 MarkerUnsignedModulo(u32,u32) asm("__umodsi3");
extern void SetRestoreRecordCoordinates(RestoreDisplayRecord *,u32,u32,u32) asm("RetailCall_0804c788");
void CoreRegion_0004C044(u32 unused, const u8 *task)
{
    RestoreDisplayRecord *record = NativeRestoreDisplayRegistry.records;
    u16 ordinal = 0;
    u16 single_sprite[4];
    MarkerState *marker;
    u8 flags;
    u8 *phase;
    s32 swing;
    s32 x;
    u32 y;
    while (ordinal < NativeRestoreDisplayRegistry.count) {
        if (record->active != 0) {
            switch (record->format) {
            case 0:
            case 1:
            {
                u32 resource = record->frames[record->frame_index].resource_index;
                u32 resource_offset = resource * 4;
                const u8 *bank;
                const u8 *list;
                u32 tick, frame_index;
                RestoreFrame *duration_frame;
                register RestoreFrame *duration_frames asm("r2");
                register s32 loop_frame_index asm("r2");
                /* Original scales the actual table-byte offset before bank. */
                asm("" : : "r"(resource_offset));
                bank = record->resource_bank;
                list = bank + *(const u32 *)(bank + resource_offset);
                if (record->format == 1)
                    AppendRestoreBank48(list,record->x,record->y,0,
                        0,0,0,0,record->tile_offset,record->priority,0);
                else
                    AppendRestoreActiveBank(list,record->x,record->y,0,
                        0,0,0,0,record->tile_offset,record->priority,record->palette);
                tick = record->tick + 1;
                record->tick = tick;
                /* Actual low-byte truncation starts before frame metadata. */
                tick = tick << 24;
                asm("" : "+r"(tick));
                frame_index = record->frame_index;
                /* Original retains a distinct full-word copy for modulo mode. */
                /* Native loads this real frames base into R2 before scaling the
                 * index; it dies when the duration-row address is formed,
                 * before the separate R2 modulo snapshot is initialized. */
                duration_frames = record->frames;
                asm("" : "+r"(duration_frames));
                duration_frame = (RestoreFrame *)(4 * frame_index + (u32)duration_frames);
                asm("" : : "r"(duration_frame));
                /* The native low-byte value is complete before R2 becomes
                 * the independent modulo snapshot. */
                tick >>= 24;
                asm("" : "+r"(tick));
                loop_frame_index = frame_index;
                asm("" : "+r"(loop_frame_index));
                if (tick >= duration_frame->duration) {
                    record->tick = 0;
                    if (record->mode_counter == 1)
                        record->frame_index = RestoreSignedModulo(loop_frame_index+1,record->frame_count);
                    else if ((s32)(frame_index+1) < record->frame_count)
                        record->frame_index = frame_index+1;
                }
                break;
            }
            case 2:
                single_sprite[0] = 1;
                single_sprite[1] = 0;
                single_sprite[2] = 0;
                single_sprite[3] = record->frame_index;
                AppendRestoreActiveBank(single_sprite,record->x,record->y,record->attributes,
                    0,0,0,0,0,record->priority,record->palette);
                break;
            case 3:
                AppendRestoreActiveBank(record->direct_list,record->x,record->y,0,
                    0,0,0,0,0,record->priority,record->palette);
                break;
            case 4:
                AppendRestoreBank48(record->direct_list,record->x,record->y,0,
                    0,0,0,0,0,record->priority,record->palette);
                break;
            case 6:
            {
                u32 resource = record->frames[record->frame_index].resource_index;
                u32 resource_offset = resource * 4;
                register const u8 *bank asm("r1");
                register u32 list_offset asm("r0");
                register const u8 *list asm("r4");
                asm("" : : "r"(resource_offset));
                bank = record->resource_bank;
                /* The loaded relative offset is an actual R0 value before
                 * the independent R6 list-address producer. */
                list_offset = *(const u32 *)(bank + resource_offset);
                list = bank + list_offset;
                /* Original0813B814 keeps the computed list in R6 until
                 * its actual R0 argument copy after all seven stack stores. */
                asm("" : "+r"(list) : "r"(bank), "r"(list_offset));
                AppendRestoreActiveBank(list,record->x,record->y,0,
                    0,0,0,0,record->tile_offset,record->priority,0);
                break;
            }
            case 5:
            {
                u32 counter, tick;
                AppendRestoreActiveBank(record->direct_list+8*record->tick,
                    record->x,record->y,0,0,0,0,0,0,record->priority,record->palette);
                counter = record->mode_counter+1;
                record->mode_counter = counter;
                if ((u16)counter >= record->frame_index) {
                    record->mode_counter = 0;
                    tick = record->tick+1;
                    record->tick = tick;
                    if ((u8)tick >= record->frame_count)
                        record->tick = 0;
                }
                break;
            }
            }
        }
        ordinal++;
        record++;
    }
    if (*task == 0) {
        SetRestoreRecordCoordinates(NativeRestoreDisplayRegistry.records,2,212,
            gMarkerRoot->view->target);
        {
            MarkerView *view = gMarkerRoot->view;
            if (view->flags & 0x40) {
                if ((s8)view->slide <= 23)
                    view->slide += 2;
            } else {
                if ((s8)view->slide > 0)
                    view->slide -= 2;
            }
        }
        SetRestoreRecordCoordinates(NativeRestoreDisplayRegistry.records,1,4,
            gMarkerRoot->view->slide);
        AppendRestoreBank48(gMarkerBank_083919B0,156,data_030009E0[0x119]*8+1,0,
            0,0,0,0,0,0,0);
        AppendRestoreBank48(gMarkerBank_083919BE,224,data_030009E0[0x119]*8+1,0,
            0,0,0,0,0,0,0);
    }
    marker = gMarkerRoot;
    flags = marker->flags;
    if (flags & 1) {
        if (!(flags & 0x10)) {
            if (!(flags & 0x80)) {
                if (flags & 8) {
                    x = marker->slots[marker->selection].x + gMarkerSwingOffsets[marker->phase];
                } else {
                    s32 left = marker->slots[marker->selection].x;
                    swing = gMarkerSwingOffsets[marker->phase] - 8;
                    x = left - swing;
                }
                y = gMarkerRoot->slots[gMarkerRoot->selection].y;
                AppendRestoreBank48(gMarkerBank_083919C6,x,y,0,0,0,!(gMarkerRoot->flags & 8),0,0,0,0);
                if (gMarkerRoot->flags & 2) {
                    gMarkerRoot->phase++;
                    { MarkerState *m = gMarkerRoot; m->phase = MarkerUnsignedModulo(m->phase,48); }
                } else if (gMarkerRoot->flags & 8) {
                    gMarkerRoot->phase = 24;
                } else {
                    gMarkerRoot->phase = 24;
                }
            } else {
                u8 animate;
                x = marker->slots[marker->selection].x;
                y = marker->slots[marker->selection].y;
                AppendRestoreActiveBank(gMarkerBank_083919CE,x,y,0,0,0,0,0,
                    gMarkerBobOffsets[marker->phase],0,0);
                animate = gMarkerRoot->flags & 2;
                if (animate) {
                    gMarkerRoot->phase++;
                    { MarkerState *m = gMarkerRoot; m->phase = MarkerUnsignedModulo(m->phase,40); }
                } else {
                    gMarkerRoot->phase = animate;
                }
            }
        }
    }
}
