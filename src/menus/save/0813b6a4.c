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
extern void SetRestoreRecordCoordinates(RestoreDisplayRecord *,u32,u32,u32) asm("RetailCall_0804c788");
void UpdateNativeRestoreDisplaySequence(void) asm("Remaining38_0013B6A4");
/* The frame's list, by its relative offset in the resource bank. */
static inline const u8 *FrameList(const RestoreDisplayRecord *record)
{
    u32 offset = record->frames[record->frame_index].resource_index * 4;
    const u8 *bank = record->resource_bank;

    return bank + *(const u32 *)(bank + offset);
}

void UpdateNativeRestoreDisplaySequence(void)
{
    RestoreDisplayRecord *record = NativeRestoreDisplayRegistry.records;
    u16 ordinal = 0;
    u16 single_sprite[4];
    const u8 *list;
    RestoreCursorState *cursor;
    s32 cursor_x;
    s32 cursor_y;
    RestoreDisplayRecord *records;
    u32 cursor_index, relative_x, relative_y;
    while (ordinal < NativeRestoreDisplayRegistry.count) {
        if (record->active != 0) {
            switch (record->format) {
            case 0:
            case 1:
            {
                list = FrameList(record);

                if (record->format == 1)
                    AppendRestoreBank48(list,record->x,record->y,record->attributes,
                        0,0,0,0,record->tile_offset,record->priority,0);
                else
                    AppendRestoreActiveBank(list,record->x,record->y,record->attributes,
                        0,0,0,0,record->tile_offset,record->priority,record->palette);
                if (++record->tick >= record->frames[record->frame_index].duration) {
                    record->tick = 0;
                    if (record->mode_counter == 1)
                        record->frame_index = RestoreSignedModulo(record->frame_index+1,record->frame_count);
                    else if (record->frame_index+1 < record->frame_count)
                        record->frame_index++;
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
                list = FrameList(record);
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
    cursor = NativeRestoreCursorRoot;
    if (cursor->record_index != 0) {
        if (((u32)cursor->motion_flags << 27 >> 30) != 0) {
            u32 phase;
            u32 next_phase;
            cursor_x = (cursor->x_offset + cursor->origin_x) + NativeRestoreCursorMotion[phase = cursor->motion_index];
            /* Capture the one phase byte inside the table subscript: the
             * native table base is formed before the phase-field address. */
            next_phase = phase+1;
            cursor->motion_index = next_phase;
            if ((u8)next_phase > 47)
                NativeRestoreCursorRoot->motion_index = 0;
        } else {
            u8 *offset_field = &cursor->x_offset;
            s32 origin_x;
            u32 x_offset;
            origin_x = cursor->origin_x;
            x_offset = *offset_field;
            cursor_x = origin_x + x_offset;
        }
        {
        RestoreCursorState *coordinate_cursor = NativeRestoreCursorRoot;
        cursor_y = coordinate_cursor->y_offset + coordinate_cursor->origin_y;
        if ((u32)(cursor_x-1) <= 238 && cursor_y > 0 && cursor_y <= 179)
            SetRestoreRecordCoordinates(NativeRestoreDisplayRegistry.records,
                ({
                    const u8 *index_field = &coordinate_cursor->record_index;
                    *index_field;
                }),(u8)cursor_x,(u8)cursor_y);
        else
            SetRestoreRecordCoordinates(NativeRestoreDisplayRegistry.records,
                NativeRestoreCursorRoot->record_index,(u8)cursor_x,200);
        }
    }
    records = NativeRestoreDisplayRegistry.records;
    cursor = NativeRestoreCursorRoot;
    cursor_index = cursor->record_index;
    relative_x = cursor->x_offset;
    relative_y = cursor->y_offset;
    SetRestoreRecordCoordinates(records,cursor_index,relative_x,relative_y);
}
