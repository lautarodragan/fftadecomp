typedef unsigned char u8;
typedef unsigned int u32;
extern volatile u8 gSaveData[];

/* Read the selector byte at a one-based, 12-byte-spaced record index. */
u32 GetSceneSelectorValueByIndex(u32 one_based_index)
{
    u32 index = (u32)(u8)one_based_index;
    volatile u8 *record_base = gSaveData;
    u32 record_offset;
    u32 field_offset;

    /* Materialize the two retail address terms in their observed order. */
    index -= 1;
    record_offset = index * 12;
    record_offset += (u32)record_base;
    field_offset = 0x2cc3;

    return *(volatile u8 *)(record_offset + field_offset);
}
