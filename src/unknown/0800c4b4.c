typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct BufferRecord {
    void (*update)(void *parameter, u8 *buffer);
    u32 destination;
    u32 control;
    u16 flags;
    u16 buffer_index;
    u16 parameter_enabled;
    u16 byte_count;
    void *parameter;
    u8 *buffers[2];
} BufferRecord;
typedef struct BufferState {
    BufferRecord *records[4];
    s16 channels[4];
} BufferState;
extern BufferState data_02009148;
extern u16 gDisplayRegisters[];
extern u16 data_03000942[];
extern u16 gPaletteBuffer[];
extern void CpuSet(const void *, void *, u32);
extern void StopHBlankDma(u32);
extern int StartHBlankDmaOnFreeChannel(u32, u32, u32);
static inline u8 *IdleBuffer(const BufferRecord *record)
{
    u8 *buffer;

    if (record->buffer_index == 0)
        buffer = record->buffers[1];
    else
        buffer = record->buffers[0];
    return buffer;
}

void CoreFrontier_0000C4B4(void)
{
    BufferRecord *record;
    u8 *buffer;
    int i;
    u32 destination;

    for (i = 0; i < 4; i++) {
        record = data_02009148.records[i];
        if (!record || (record->flags & 2) || !record->update || !(record->flags & 5))
            continue;
        record->flags &= 0xfffe;
        buffer = IdleBuffer(record);
        record->update(record->parameter_enabled ? record->parameter : 0, buffer);
        CpuSet(buffer, buffer + record->byte_count * 128 + record->byte_count * 32, record->byte_count >> 1);
        record->buffer_index = record->buffer_index == 0;
    }
    for (i = 0; i < 4; i++) {
        if (data_02009148.channels[i] != -1)
            StopHBlankDma(data_02009148.channels[i]);
        record = data_02009148.records[i];
        if (!record || (record->flags & 2))
            continue;
        buffer = record->buffers[record->buffer_index];
        data_02009148.channels[i] = StartHBlankDmaOnFreeChannel((u32)(buffer + record->byte_count), record->destination, record->control);
        if (data_02009148.channels[i] == -1)
            continue;
        destination = record->destination;
        if (destination == 0x04000000)
            gDisplayRegisters[0] = *(u16 *)buffer;
        else if (destination - 0x04000008 <= 75) {
            /* The destination is an I/O register: write its shadow copy. */
            u32 shadow = (u32)data_03000942;
            u32 bias = shadow - 0x04000008;

            shadow = destination + bias;
            CpuSet(buffer, (void *)shadow, record->byte_count >> 1);
        }
        else if (destination - 0x05000000 <= 0x3ff)
            gPaletteBuffer[0] = *(u16 *)buffer;
    }
}
