/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08004C40.c
 * Original SHA-256: 8d04cd1e1803fbacbb37112d598502bb7a00a3a1c8848b9a784569b644cd5dda
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 flags;
    u8 unknown_01[8];
    u8 field_09;
} SerialState08004C40;

typedef struct {
    u8 unknown_00[6];
    u16 interrupt_mask;
} InterruptState08004C40;

extern SerialState08004C40 gLink;
extern InterruptState08004C40 gInterrupts;
extern u16 gInterruptEnable;
extern u32 gLinkPacketOut;
extern u32 gLinkPacketsIn;
extern void CpuSet(const void *source, void *destination, u32 control);

/* Complete target [0x08004C40, 0x08004CD4), 148 bytes.
 */
void StopLink(void)
{
    u16 mask;
    u32 fill_first;
    u32 fill_second;
    u32 fill_state;

    gLink.field_09 = 0;
    *(u32 *)0x0400010C = 0;
    mask = gInterrupts.interrupt_mask & 0xFF3F;
    gInterrupts.interrupt_mask = mask;
    gInterruptEnable = mask;
    *(u16 *)0x04000200 = mask;
    *(u16 *)0x04000134 = 0;
    *(u16 *)0x04000128 = 0x3033;
    *(u16 *)0x0400012A = 0;

    fill_first = 0;
    CpuSet(&fill_first, &gLinkPacketOut, 0x05000001);
    fill_second = 0;
    CpuSet(&fill_second, &gLinkPacketsIn, 0x05000001);
    fill_state = 0;
    CpuSet(&fill_state, &gLink, 0x05000056);
}
