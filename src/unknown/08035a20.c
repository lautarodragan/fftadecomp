#include "story/source_record.h"

/* Read the X byte from a 20-byte scene source record in pixel units. */
u32 GetSceneRecordPixelX(u32 index)
{
    u32 normalized_index = (u8)index;
    SceneSourceRecord *records;

    /* Keep index truncation before the pointer chain, as in retail. */
    records = (*SCENE_STATE_SOURCE_POINTER)->source_records;
    return (u32)records[normalized_index].x << 3;
}
