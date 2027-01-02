/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08125938.c
 * Original SHA-256: 33cab8c751371eb87daa95d82fbbcac5c5287407b0847779b74d1df92061d994
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 width;
    u8 height;
    u8 *tiles;
    void *destination;
} DisplayRecord;

typedef struct RequestNode {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    u32 first;
    u32 second;
    u32 control;
    u8 unknown_10[8];
    struct RequestNode *next;
} RequestNode;

extern DisplayRecord gBackground1;
typedef struct {
    u16 unknown_00;
    u16 field_02;
} DisplayControl;

extern DisplayControl data_03003920;
extern RequestNode gMapDmaRequests;
extern void CpuSet(const void *source, void *destination, u32 control);
extern void QueueDmaFill16(RequestNode *entry, u16 first, u32 second, u16 count);

/* Complete target [0x08125938, 0x08125994), 92 bytes. */
void ClearSceneLayer(void)
{
    u16 fill_value;
    u16 zero;
    u16 *source;

    *gBackground1.horizontal_offset = zero = 0;
    *gBackground1.vertical_offset = zero;
    data_03003920.field_02 = zero;
    source = &fill_value;
    *source = 0x1111;
    CpuSet(source, gBackground1.tiles + 0x7FE0, 0x01000010);
    QueueDmaFill16(&gMapDmaRequests, 0x63FF,
                  (u32)gBackground1.destination, 0x400);
}
