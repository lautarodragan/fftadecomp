#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08004E10.c; SHA256 dd876c8a342d3c5fb615cf02e62b7a97a355e427d3500d44351a069c6a8266a0; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
#include "link/packet_send.h"

/* Complete target [0x08004E10, 0x08004EC8): 184 bytes, 71 instructions.
 */

typedef struct {
    u8 flags;
    u8 stage;
    u8 connected_flags;
    u8 recv_success_flags;
    u8 unknown_04[7];
    u8 send_frame_counter;
    u8 unknown_0C[8];
    s32 field_14;
} SerialState08004E10;

typedef struct {
    u8 unknown_00[6];
    u16 interrupt_mask;
} InterruptState08004E10;

/* SIOCNT (0x04000128) in multi-player mode, laid out as the hardware defines
 * it (the same fields as the SDK's SioMultiCnt).  Each single-bit store is a
 * read-modify-write of one byte with a sign-extended byte mask: irq_enable at
 * 0x08004E64..0x08004E6C is ldrb [r3, #1]; movs #0x41; rsbs; ands; strb, the
 * code agbcc emits for a byte-sized bit-field store, where a u8 pointer and
 * `&= ~0x40` give movs #0xBF instead.  start (0x08004E7E..0x08004E82) reuses
 * the byte read for the sd_terminal test at 0x08004E2A. */
typedef struct {
    u16 baud_rate : 2;
    u16 si_terminal : 1;
    u16 sd_terminal : 1;
    u16 id : 2;
    u16 error : 1;
    u16 start : 1;
    u16 unknown_08 : 4;
    u16 mode : 2;
    u16 irq_enable : 1;
    u16 unknown_0F : 1;
} SioControl08004E10;

extern SerialState08004E10 gLink;
extern InterruptState08004E10 gInterrupts;
extern u8 ReadPackets(void *destination);

u32 ExchangePackets(const void *send, void *receive)
{
    switch (gLink.stage) {
    case 0:
        {
            SioControl08004E10 *serial = (SioControl08004E10 *)0x04000128;

            if (serial->sd_terminal) {
                u8 input = *(u16 *)0x04000134;

                if (!(input & 2))
                    break;
                if ((input & 5) == 1 && gLink.field_14 == -1) {
                    gInterrupts.interrupt_mask =
                        (gInterrupts.interrupt_mask & 0xFF7F) | 0x40;
                    *(u16 *)0x04000200 = gInterrupts.interrupt_mask;
                    serial->irq_enable = 0;
                    *(u16 *)0x04000202 = 0xC0;
                    *(u32 *)0x0400010C = 0x00C0B1FC;
                    gLink.flags = 8;
                    serial->start = 1;
                }
            }
        }
        /* fall through */
    case 1:
        ReadPackets(receive);
        PreparePacket(send);
        gLink.stage = 1;
        break;
    }
    gLink.send_frame_counter++;
    return gLink.recv_success_flags;
}
