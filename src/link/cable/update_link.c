/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08003F10.c
 * Original SHA-256: cad123cf1d33ea3e25e26b6e7a0c0b5ff1a53b88ac66ae7ed3a10a741ae5c2e8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete target [0x08003F10, 0x08004AC0): 2992 bytes, 1211 instructions,
 * with two jump tables (0x08004058: commands 3-22, 0x080044C8: phases 1-24).
 *
 * The per-frame step of the multi-player link: it exchanges one packet through
 * ExchangePackets, reads the partner's packet (gLinkPacketsIn[peer]), acts on its
 * command, then builds the next packet for the current phase.  The transfer
 * fields at 0x12C-0x150 are the ones SendLinkData and SwapLinkData set up.
 */

/* SIOCNT (0x04000128) in multi-player mode, as src/08004E10.c declares it. */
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
} SioControl08003F10;

typedef struct {
    u8 flags; /* bit 3: this unit is the parent */
    u8 unknown_001[8];
    u8 active;
    u8 unknown_00A[0x116];
    u16 errors;
    u16 timer;
    u8 phase;
    u8 remote_phase;
    u8 unknown_126[2];
    u16 repeat;
    u8 unknown_12A[2];
    u16 send_counter;
    u16 receive_counter;
    u16 send_chunks;
    u16 receive_chunks;
    u16 send_position;
    u16 receive_position;
    u16 send_count;
    u16 receive_count;
    u16 send_checksum;
    u16 receive_checksum;
    u8 id;
    u8 remote_id;
    u8 unknown_142[2];
    u16 *source;        /* data this unit sends */
    u16 *destination;   /* where the one-way transfer lands */
    u16 *remote_source; /* the partner's source, sent in the 0x0C header */
    u16 *receive;       /* where the two-way transfer lands */
} LinkState08003F10;

/* One multi-player transfer: the header halfword carries the command in bits
 * 0-4, the sender's id in bits 5-7 and a checksum in the high byte. */
typedef struct {
    u16 header;
    u16 arg;
    u16 data[6];
} LinkPacket08003F10;

/* A short message: the argument and payload words of one packet. */
typedef struct {
    u16 arg;
    u16 data[6];
} LinkMessage08003F10;

extern LinkState08003F10 gLink;
extern u32 gLinkReceivedBefore;
extern u32 gLinkReceived;
extern LinkPacket08003F10 gLinkPacketOut;
extern u16 gLinkPacketsIn[4][8];
extern LinkMessage08003F10 gLinkMessageIn;
extern u16 data_03002B40;
extern LinkMessage08003F10 gLinkMessageOut;
extern u16 data_03002B64;
extern u32 ExchangePackets(const void *send, void *receive);
extern void StopLink(void);
extern u16 SumBytes(const u8 *data, u16 count);
extern void CpuSet(const void *source, void *destination, u32 control);

u32 UpdateLink(void)
{
    s32 peer;
    u8 cmd;
    u8 check;
    u16 seq;
    u16 fill;
    u16 n;
    u8 sum;
    s32 i;

    if (!gLink.active)
        return 1;
    gLinkReceivedBefore = gLinkReceived;
    gLinkReceived = ExchangePackets(&gLinkPacketOut, gLinkPacketsIn);
    if (!(gLink.flags & 8) && ((SioControl08003F10 *)0x04000128)->id != 1) {
        if (gLink.timer > 70) {
            StopLink();
            gLink.errors++;
            gLink.timer = 0;
        } else
            gLink.timer++;
        return 1;
    }
    if (gLinkReceived != 3) {
        if (gLink.timer > 70) {
            gLink.errors++;
            gLink.timer = 0;
        } else
            gLink.timer++;
        return 1;
    }

    peer = (gLink.flags >> 3) & 1;
    gLink.timer = 0;
    cmd = gLinkPacketsIn[peer][0] & 0x1F;
    gLink.remote_id = (u8)gLinkPacketsIn[peer][0] >> 5;
    check = gLinkPacketsIn[peer][0] >> 8;
    seq = gLinkPacketsIn[peer][1];
    gLink.remote_phase = cmd;
    fill = 0;
    CpuSet(&fill, &gLinkPacketOut, 0x01000008);

    switch (cmd) {
    case 5:
        gLink.phase = 8;
        gLink.receive_counter = 0;
        gLink.receive_position = 0;
        gLink.receive_count = gLinkPacketsIn[peer][1];
        gLink.receive_chunks = (gLink.receive_count + 5) / 6;
        gLink.destination =
            (u16 *)(gLinkPacketsIn[peer][2] | (gLinkPacketsIn[peer][3] << 16));
        break;
    case 9:
        gLink.send_counter = gLinkPacketsIn[peer][1];
        gLink.send_position = gLink.send_counter * 6;
        gLink.phase = 5;
        break;
    case 15:
        gLink.send_position = 0;
        gLink.send_counter = 0;
        gLink.phase = 15;
        break;
    case 3:
    case 4:
    case 10:
    case 22:
        gLinkMessageIn.arg = gLinkPacketsIn[peer][1];
        for (i = 0; i < 6; i++)
            gLinkMessageIn.data[i] = gLinkPacketsIn[peer][2 + i];
        break;
    case 6:
        if (gLink.phase != 8) {
            if (gLink.phase == 18 || gLink.phase == 1) {
                gLink.receive_counter = 0;
                gLink.receive_position = 0;
                gLinkPacketOut.header = 9;
                gLinkPacketOut.arg = gLink.receive_counter;
            } else {
                StopLink();
                gLink.errors = 10;
            }
            break;
        }
        if (seq == gLink.receive_counter) {
            gLink.receive_counter++;
            if (gLink.receive_count - gLink.receive_position > 6)
                n = 6;
            else {
                n = gLink.receive_count - gLink.receive_position;
                gLink.repeat = 4;
                gLink.phase = 18;
            }
            for (i = 0; i < n; i++)
                gLink.destination[gLink.receive_position++] =
                    gLinkPacketsIn[peer][2 + i];
        } else if (seq > gLink.receive_counter) {
            gLinkPacketOut.header = 9;
            gLinkPacketOut.arg = gLink.receive_counter;
        }
        break;
    case 18:
        gLink.repeat = 3;
        break;
    case 17:
        if (gLink.phase == 8) {
            gLinkPacketOut.header = ((gLink.id & 7) << 5) | 9;
            gLinkPacketOut.arg = gLink.receive_counter;
            return 1;
        }
        break;
    case 12:
        gLink.phase = 14;
        gLink.receive_counter = 0;
        gLink.send_counter = 0;
        gLink.receive_position = 0;
        gLink.send_position = 0;
        gLink.receive_count = gLinkPacketsIn[peer][1];
        gLink.send_count = gLinkPacketsIn[peer][2];
        gLink.send_chunks = (gLink.send_count + 5) / 6;
        gLink.receive_chunks = (gLink.receive_count + 5) / 6;
        gLink.receive =
            (u16 *)(gLinkPacketsIn[peer][3] | (gLinkPacketsIn[peer][4] << 16));
        gLink.source =
            (u16 *)(gLinkPacketsIn[peer][5] | (gLinkPacketsIn[peer][6] << 16));
        data_03002B40 = 0;
        gLink.send_checksum =
            ~SumBytes((u8 *)gLink.source, gLink.send_count);
        break;
    case 14:
        if (gLink.phase != 14 && gLink.phase != 12
            && gLink.phase != 20)
            return 1;
        if (seq == gLink.receive_counter) {
            sum = 0;
            for (i = 0; i < 6; i++) {
                sum += gLinkPacketsIn[peer][2 + i];
                sum += gLinkPacketsIn[peer][2 + i] >> 8;
            }
            if (sum != check)
                break;
            if (gLink.receive_count - gLink.receive_position > 6)
                n = 6;
            else {
                n = gLink.receive_count - gLink.receive_position;
                if (gLink.phase == 20)
                    gLink.phase = 19;
                else
                    gLink.phase = 16;
            }
            for (i = 0; i < n; i++)
                gLink.receive[gLink.receive_position++] =
                    gLinkPacketsIn[peer][2 + i];
            gLink.receive_counter++;
        } else if (seq > gLink.receive_counter) {
            gLink.receive_position = 0;
            gLink.receive_counter = 0;
            gLinkPacketOut.header = ((gLink.id & 7) << 5) | 15;
            return 1;
        }
        break;
    }

    switch (gLink.phase) {
    case 23:
        gLinkPacketOut.header = 2;
        gLink.phase = 1;
        break;
    case 1:
        gLinkPacketOut.header = 1;
        break;
    case 24:
        if (gLink.repeat != 0) {
            gLinkPacketOut.header = 2;
            gLink.repeat--;
        } else
            gLink.phase = 1;
        break;
    case 2:
        gLinkPacketOut.header = 2;
        break;
    case 18:
        if (gLink.repeat != 0) {
            gLinkPacketOut.header = 18;
            gLink.repeat--;
        } else
            gLink.phase = 1;
        break;
    case 17:
        if (cmd == 18 || cmd == 1) {
            gLink.repeat = 3;
            gLink.phase = 21;
        } else if (cmd == 9) {
            gLink.send_counter = gLinkPacketsIn[peer][1];
            gLink.send_position = gLink.send_counter * 6;
            gLink.phase = 5;
        } else
            gLinkPacketOut.header = 17;
        break;
    case 21:
        if (gLink.repeat == 0 || cmd == 1)
            gLink.phase = 1;
        else {
            gLinkPacketOut.header = 17;
            gLink.repeat--;
        }
        break;
    case 19:
        if (cmd == 1)
            gLink.phase = 1;
        else if (cmd == 20) {
            gLinkPacketOut.header = 20;
            gLink.phase = 23;
        } else
            gLinkPacketOut.header = 20;
        break;
    case 20:
        gLinkPacketOut.header = 20;
        if (gLink.receive_count == gLink.receive_position) {
            if (cmd == 20 || cmd == 1)
                gLink.phase = 23;
        } else if (gLink.repeat == 0) {
            gLink.receive_counter = 0;
            gLink.receive_position = 0;
            gLink.repeat = gLink.receive_chunks * 2;
            gLinkPacketOut.header = ((gLink.id & 7) << 5) | 15;
            return 1;
        } else
            gLink.repeat--;
        break;
    case 22:
        gLinkPacketOut.header = 22;
        gLinkPacketOut.arg = 0;
        for (i = 0; i < 6; i++)
            gLinkPacketOut.data[i] = gLinkMessageOut.data[i];
        gLink.phase = 1;
        break;
    case 3:
        gLinkPacketOut.header = 3;
        gLinkPacketOut.arg = gLinkMessageOut.arg;
        for (i = 0; i < 6; i++)
            gLinkPacketOut.data[i] = gLinkMessageOut.data[i];
        gLink.phase = 1;
        break;
    case 4:
        gLinkPacketOut.header = 4;
        gLinkPacketOut.arg = 0;
        gLinkPacketOut.data[0] = gLinkMessageOut.data[0];
        gLink.phase = 1;
        break;
    case 10:
        gLinkPacketOut.header = 10;
        gLinkPacketOut.arg = gLinkMessageOut.arg;
        for (i = 0; i < 6; i++)
            gLinkPacketOut.data[i] = gLinkMessageOut.data[i];
        gLink.phase = 1;
        break;
    case 5:
        if (cmd == 7) {
            gLinkPacketOut.header = 6;
            gLinkPacketOut.arg = gLink.send_counter++;
            if (gLink.send_count - gLink.send_position > 6)
                n = 6;
            else {
                n = gLink.send_count - gLink.send_position;
                gLink.phase = 17;
            }
            for (i = 0; i < n; i++)
                gLinkPacketOut.data[i] = gLink.source[gLink.send_position++];
        } else if (gLink.send_counter == 0) {
            gLinkPacketOut.data[1] = (u32)gLink.destination >> 16;
            gLinkPacketOut.data[0] = (u32)gLink.destination;
            gLinkPacketOut.arg = gLink.send_count;
            gLinkPacketOut.header = 5;
        }
        break;
    case 8:
        gLinkPacketOut.arg = gLink.receive_counter;
        gLinkPacketOut.header = 7;
        break;
    case 12:
        data_03002B40 = 0;
        if (cmd != 13 && cmd != 14) {
            if (gLink.send_counter == 0) {
                gLinkPacketOut.header = 12;
                gLinkPacketOut.arg = gLink.send_count;
                gLinkPacketOut.data[0] = gLink.receive_count;
                gLinkPacketOut.data[1] = (u32)gLink.destination;
                gLinkPacketOut.data[2] = (u32)gLink.destination >> 16;
                gLinkPacketOut.data[3] = (u32)gLink.remote_source;
                gLinkPacketOut.data[4] = (u32)gLink.remote_source >> 16;
            }
            break;
        }
        /* The partner answered the header (0x08004864: bls 0x080048B4 into
         * the next case): start sending as in phases 14 and 16. */
        /* fall through */
    case 14:
    case 16:
        if (cmd == 14 || cmd == 20 || cmd == 12 || cmd == 13) {
            data_03002B40 = 0;
            gLinkPacketOut.arg = gLink.send_counter++;
            if (gLink.send_count - gLink.send_position > 6)
                n = 6;
            else {
                n = gLink.send_count - gLink.send_position;
                gLink.repeat =
                    gLink.receive_chunks + 2 - gLink.receive_counter;
                gLink.phase = 20;
            }
            for (i = 0; i < n; i++)
                gLinkPacketOut.data[i] = gLink.source[gLink.send_position++];
            sum = 0;
            for (i = 0; i < 6; i++) {
                sum += gLinkPacketOut.data[i];
                sum += gLinkPacketOut.data[i] >> 8;
            }
            gLinkPacketOut.header = (sum << 8) | 14;
        } else if (data_03002B40++ > 70) {
            data_03002B40 = 0;
            data_03002B64++;
            gLink.receive_counter = 0;
            gLink.receive_position = 0;
            gLink.repeat = 0;
            gLinkPacketOut.header = ((gLink.id & 7) << 5) | 15;
            return 1;
        } else
            gLinkPacketOut.header = 13;
        break;
    case 15:
        data_03002B40 = 0;
        gLinkPacketOut.arg = gLink.send_counter++;
        if (gLink.send_count - gLink.send_position > 6)
            n = 6;
        else {
            n = gLink.send_count - gLink.send_position;
            /* Overwritten below, and the ROM keeps both stores (movs #0x14;
             * strb at 0x08004A2E-0x08004A30, strb #0x0E at 0x08004A8C): the
             * send step of phases 14 and 16 without the command test and
             * the repeat count, ending in phase 14.  Harmless: phase 14 sends
             * an empty last chunk in a later frame and then moves to 20. */
            gLink.phase = 20;
        }
        for (i = 0; i < n; i++)
            gLinkPacketOut.data[i] = gLink.source[gLink.send_position++];
        sum = 0;
        for (i = 0; i < 6; i++) {
            sum += gLinkPacketOut.data[i];
            sum += gLinkPacketOut.data[i] >> 8;
        }
        gLinkPacketOut.header = (sum << 8) | 14;
        gLink.phase = 14;
        break;
    }
    gLinkPacketOut.header |= (gLink.id & 7) << 5;
    return 1;
}
