#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08004EC8.c; SHA256 20f1bc164fbe977559dd7d615561872f868897ed565b4b1a8850be2373ec863d; upstream contributors; original notices retained; no additional license grant inferred. */

/* Complete target [0x08004EC8, 0x08004F34): 108 bytes, 47 instructions.
 * Pool: 0x030028A0 0x04000004 0x0400010E
 */

/* The four header bytes come from the stores below and the sixteen payload
 * bytes from the copy count, which makes the ten halfwords the checksum loop
 * sums.  The buffers themselves are 0x18 bytes apart (InitializeLinkAtBoot).
 */
typedef struct {
    u8 frame_counter;
    u8 recv_error_flags;
    u16 checksum;
    u8 payload[16];
} SerialPacket;

/* ExchangePackets adds one to +0x0B on every call and returns +0x03;
 * ReadPackets clears +0x03, sets one bit of it for each buffer whose
 * checksum holds, and ORs the result into +0x02.
 */
typedef struct {
    u8 flags;
    u8 unknown_01;
    u8 connected_flags;
    u8 recv_success_flags;
    u8 unknown_04[6];
    s8 selected;
    u8 send_frame_counter;
    u8 unknown_0C[8];
    s32 field_14;
    u8 unknown_18[0x10];
    u16 *next_send;
} SerialState;

extern SerialState gLink;
extern void CpuSet(const void *source, void *destination, u32 control);

void PreparePacket(const void *source)
{
    s32 checksum = 0;
    s32 i;

    ((SerialPacket *)gLink.next_send)->frame_counter = gLink.send_frame_counter;
    ((SerialPacket *)gLink.next_send)->recv_error_flags =
        gLink.connected_flags ^ gLink.recv_success_flags;
    ((SerialPacket *)gLink.next_send)->checksum = 0;
    CpuSet(source, &gLink.next_send[2], 0x04000004);
    for (i = 0; i < sizeof(SerialPacket) / 2; i++)
        checksum += gLink.next_send[i];
    ((SerialPacket *)gLink.next_send)->checksum = ~checksum;
    if (gLink.flags)
        *(u16 *)0x0400010E = 0;
    gLink.field_14 = gLink.selected;
    if (gLink.flags)
        *(u16 *)0x0400010E = 0xC0;
}
