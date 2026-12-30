#include "story/source_record.h"

/* Read the Y byte from the same scene source record in pixel units. */
u32 GetSceneRecordPixelY(u32 index)
{
    u32 normalized_index = (u8)index;
    SceneSourceRecord *records;

    records = (*SCENE_STATE_SOURCE_POINTER)->source_records;
    return (u32)records[normalized_index].y << 3;
}
