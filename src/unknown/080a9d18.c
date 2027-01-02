#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
extern void ProjectRecord(s32,s32,s32,s16*,s16*) __asm__("ProjectRecord");
extern void SubmitRecord(void*,s32,s32,u32,u32,u32,u32,u32,u32,u32,u32) __asm__("SubmitRecord");
extern void SubmitAffineRecord(void*,s32,s32,u32,u32,u32,s32,u32,s32,u32,u32,u32,u32) __asm__("SubmitAffineRecord");
extern void UpdateRecord(void*) __asm__("UpdateRecord");
extern void ContinueRecord(void*) __asm__("ContinueRecord");
struct RecordObject { void *object; u8 unknown_04[40]; u16 flags; s16 x, height, y; s16 screen_x, screen_y; u16 palette; s16 scale_x, scale_y; u8 unknown_3e[26]; };
struct RecordView { u8 unknown_000[64]; u8 flags; u8 unknown_041[3]; struct RecordObject objects[2]; u8 unknown_0f4[152]; };
struct RecordRoot { struct RecordView records[13]; u8 unknown_141c[288]; u16 flags; };
void UpdateBattleRecordViews(struct RecordRoot *root)
{
    s32 index, view;

    for (index = 0; index <= 12; index++) {
        struct RecordView *record = (struct RecordView *)(index * sizeof(struct RecordView) + (u32)root);

        if (record->flags & 1) {
            for (view = 0; view <= 1; view++) {
                if ((record->flags & 4) && record->objects[view].object != 0) {
                    ProjectRecord(record->objects[view].x, record->objects[view].height, record->objects[view].y, &record->objects[view].screen_x, &record->objects[view].screen_y);
                    if (!(record->objects[view].flags & 1))
                        SubmitRecord(record->objects[view].object, record->objects[view].screen_x, record->objects[view].screen_y, 0, 0, 0, 0, 0, 0, 0, 0);
                    else
                        SubmitAffineRecord(record->objects[view].object, record->objects[view].screen_x, record->objects[view].screen_y, 0, 0, 0,
                                           record->objects[view].scale_x, 0, record->objects[view].scale_y, 256, 256, record->objects[view].palette, 1);
                }
            }
        }
    }
    if (!(root->flags & 2)) {
        for (index = 0; index <= 12; index++) {
            UpdateRecord((u8 *)&root->records[index]);
            ContinueRecord((u8 *)&root->records[index]);
        }
    }
}
