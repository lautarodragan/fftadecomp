/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08003F10.c
 * Original SHA-256: cad123cf1d33ea3e25e26b6e7a0c0b5ff1a53b88ac66ae7ed3a10a741ae5c2e8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "ffta/types.h"
#include "link/link.h"

/* Complete target [0x08003F10, 0x08004AC0): 2992 bytes, 1211 instructions,
 * with two jump tables (0x08004058: commands 3-22, 0x080044C8: phases 1-24).
 *
 * The per-frame step of the multi-player link: it exchanges one packet through
 * ExchangePackets, reads the other side's packet (gLinkPacketsIn[peer]), acts on its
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
} SioControl;

extern LinkState gLink;
extern u32 gLinkReceivedBefore;
extern u32 gLinkReceived;
extern LinkPacket gLinkPacketOut;
extern u16 gLinkPacketsIn[4][8];
extern LinkMessage gLinkMessageIn;
extern u16 data_03002B40;
extern LinkMessage gLinkMessageOut;
extern u16 data_03002B64;
extern u32 ExchangePackets(const void *send, void *receive);
extern void StopLink(void);
extern u16 SumBytes(const u8 *data, u16 count);
extern void CpuSet(const void *source, void *destination, u32 control);

u32 UpdateLink(void)
{
    s32 peer;
    u8 command;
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
    if (!(gLink.flags & LINK_PARENT) && ((SioControl *)0x04000128)->id != 1) {
        if (gLink.silent_frames > 70) {
            StopLink();
            gLink.errors++;
            gLink.silent_frames = 0;
        } else
            gLink.silent_frames++;
        return 1;
    }
    if (gLinkReceived != LINK_BOTH_ANSWERED) {
        if (gLink.silent_frames > 70) {
            gLink.errors++;
            gLink.silent_frames = 0;
        } else
            gLink.silent_frames++;
        return 1;
    }

    peer = (gLink.flags >> 3) & 1;
    gLink.silent_frames = 0;
    command = gLinkPacketsIn[peer][0] & LINK_COMMAND_MASK;
    gLink.other_id = (u8)gLinkPacketsIn[peer][0] >> 5;
    check = gLinkPacketsIn[peer][0] >> 8;
    seq = gLinkPacketsIn[peer][1];
    gLink.other_step = command;
    fill = 0;
    CpuSet(&fill, &gLinkPacketOut, 0x01000008);

    switch (command) {
    case LINK_SEND:
        gLink.step = LINK_RECEIVE;
        gLink.received_pieces = 0;
        gLink.receive_position = 0;
        gLink.receive_count = gLinkPacketsIn[peer][1];
        gLink.receive_pieces = (gLink.receive_count + 5) / 6;
        gLink.destination =
            (u16 *)(gLinkPacketsIn[peer][2] | (gLinkPacketsIn[peer][3] << 16));
        break;
    case LINK_AGAIN:
        gLink.sent_pieces = gLinkPacketsIn[peer][1];
        gLink.send_position = gLink.sent_pieces * 6;
        gLink.step = LINK_SEND;
        break;
    case LINK_SWAP_RESTART:
        gLink.send_position = 0;
        gLink.sent_pieces = 0;
        gLink.step = LINK_SWAP_RESTART;
        break;
    case LINK_MESSAGE_3:
    case LINK_MESSAGE_4:
    case LINK_MESSAGE_10:
    case LINK_MESSAGE_22:
        gLinkMessageIn.argument = gLinkPacketsIn[peer][1];
        for (i = 0; i < 6; i++)
            gLinkMessageIn.data[i] = gLinkPacketsIn[peer][2 + i];
        break;
    case LINK_SEND_DATA:
        if (gLink.step != LINK_RECEIVE) {
            if (gLink.step == LINK_RECEIVED || gLink.step == LINK_IDLE) {
                gLink.received_pieces = 0;
                gLink.receive_position = 0;
                gLinkPacketOut.header = LINK_AGAIN;
                gLinkPacketOut.argument = gLink.received_pieces;
            } else {
                StopLink();
                gLink.errors = 10;
            }
            break;
        }
        if (seq == gLink.received_pieces) {
            gLink.received_pieces++;
            if (gLink.receive_count - gLink.receive_position > 6)
                n = 6;
            else {
                n = gLink.receive_count - gLink.receive_position;
                gLink.repeat = 4;
                gLink.step = LINK_RECEIVED;
            }
            for (i = 0; i < n; i++)
                gLink.destination[gLink.receive_position++] =
                    gLinkPacketsIn[peer][2 + i];
        } else if (seq > gLink.received_pieces) {
            gLinkPacketOut.header = LINK_AGAIN;
            gLinkPacketOut.argument = gLink.received_pieces;
        }
        break;
    case LINK_RECEIVED:
        gLink.repeat = 3;
        break;
    case LINK_SENT:
        if (gLink.step == LINK_RECEIVE) {
            gLinkPacketOut.header = ((gLink.id & 7) << 5) | LINK_AGAIN;
            gLinkPacketOut.argument = gLink.received_pieces;
            return 1;
        }
        break;
    case LINK_SWAP:
        gLink.step = LINK_SWAP_DATA;
        gLink.received_pieces = 0;
        gLink.sent_pieces = 0;
        gLink.receive_position = 0;
        gLink.send_position = 0;
        gLink.receive_count = gLinkPacketsIn[peer][1];
        gLink.send_count = gLinkPacketsIn[peer][2];
        gLink.send_pieces = (gLink.send_count + 5) / 6;
        gLink.receive_pieces = (gLink.receive_count + 5) / 6;
        gLink.receive =
            (u16 *)(gLinkPacketsIn[peer][3] | (gLinkPacketsIn[peer][4] << 16));
        gLink.source =
            (u16 *)(gLinkPacketsIn[peer][5] | (gLinkPacketsIn[peer][6] << 16));
        data_03002B40 = 0;
        gLink.send_checksum =
            ~SumBytes((u8 *)gLink.source, gLink.send_count);
        break;
    case LINK_SWAP_DATA:
        if (gLink.step != LINK_SWAP_DATA && gLink.step != LINK_SWAP
            && gLink.step != LINK_SWAP_SENT)
            return 1;
        if (seq == gLink.received_pieces) {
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
                if (gLink.step == LINK_SWAP_SENT)
                    gLink.step = LINK_SWAP_CLOSE;
                else
                    gLink.step = LINK_SWAP_RECEIVED;
            }
            for (i = 0; i < n; i++)
                gLink.receive[gLink.receive_position++] =
                    gLinkPacketsIn[peer][2 + i];
            gLink.received_pieces++;
        } else if (seq > gLink.received_pieces) {
            gLink.receive_position = 0;
            gLink.received_pieces = 0;
            gLinkPacketOut.header = ((gLink.id & 7) << 5) | LINK_SWAP_RESTART;
            return 1;
        }
        break;
    }

    switch (gLink.step) {
    case LINK_BECOME_IDLE:
        gLinkPacketOut.header = LINK_READY;
        gLink.step = LINK_IDLE;
        break;
    case LINK_IDLE:
        gLinkPacketOut.header = LINK_IDLE;
        break;
    case LINK_BECOME_IDLE_LATER:
        if (gLink.repeat != 0) {
            gLinkPacketOut.header = LINK_READY;
            gLink.repeat--;
        } else
            gLink.step = LINK_IDLE;
        break;
    case LINK_READY:
        gLinkPacketOut.header = LINK_READY;
        break;
    case LINK_RECEIVED:
        if (gLink.repeat != 0) {
            gLinkPacketOut.header = LINK_RECEIVED;
            gLink.repeat--;
        } else
            gLink.step = LINK_IDLE;
        break;
    case LINK_SENT:
        if (command == LINK_RECEIVED || command == LINK_IDLE) {
            gLink.repeat = 3;
            gLink.step = LINK_CLOSE;
        } else if (command == LINK_AGAIN) {
            gLink.sent_pieces = gLinkPacketsIn[peer][1];
            gLink.send_position = gLink.sent_pieces * 6;
            gLink.step = LINK_SEND;
        } else
            gLinkPacketOut.header = LINK_SENT;
        break;
    case LINK_CLOSE:
        if (gLink.repeat == 0 || command == LINK_IDLE)
            gLink.step = LINK_IDLE;
        else {
            gLinkPacketOut.header = LINK_SENT;
            gLink.repeat--;
        }
        break;
    case LINK_SWAP_CLOSE:
        if (command == LINK_IDLE)
            gLink.step = LINK_IDLE;
        else if (command == LINK_SWAP_SENT) {
            gLinkPacketOut.header = LINK_SWAP_SENT;
            gLink.step = LINK_BECOME_IDLE;
        } else
            gLinkPacketOut.header = LINK_SWAP_SENT;
        break;
    case LINK_SWAP_SENT:
        gLinkPacketOut.header = LINK_SWAP_SENT;
        if (gLink.receive_count == gLink.receive_position) {
            if (command == LINK_SWAP_SENT || command == LINK_IDLE)
                gLink.step = LINK_BECOME_IDLE;
        } else if (gLink.repeat == 0) {
            gLink.received_pieces = 0;
            gLink.receive_position = 0;
            gLink.repeat = gLink.receive_pieces * 2;
            gLinkPacketOut.header = ((gLink.id & 7) << 5) | LINK_SWAP_RESTART;
            return 1;
        } else
            gLink.repeat--;
        break;
    case LINK_MESSAGE_22:
        gLinkPacketOut.header = LINK_MESSAGE_22;
        gLinkPacketOut.argument = 0;
        for (i = 0; i < 6; i++)
            gLinkPacketOut.data[i] = gLinkMessageOut.data[i];
        gLink.step = LINK_IDLE;
        break;
    case LINK_MESSAGE_3:
        gLinkPacketOut.header = LINK_MESSAGE_3;
        gLinkPacketOut.argument = gLinkMessageOut.argument;
        for (i = 0; i < 6; i++)
            gLinkPacketOut.data[i] = gLinkMessageOut.data[i];
        gLink.step = LINK_IDLE;
        break;
    case LINK_MESSAGE_4:
        gLinkPacketOut.header = LINK_MESSAGE_4;
        gLinkPacketOut.argument = 0;
        gLinkPacketOut.data[0] = gLinkMessageOut.data[0];
        gLink.step = LINK_IDLE;
        break;
    case LINK_MESSAGE_10:
        gLinkPacketOut.header = LINK_MESSAGE_10;
        gLinkPacketOut.argument = gLinkMessageOut.argument;
        for (i = 0; i < 6; i++)
            gLinkPacketOut.data[i] = gLinkMessageOut.data[i];
        gLink.step = LINK_IDLE;
        break;
    case LINK_SEND:
        if (command == LINK_NEXT) {
            gLinkPacketOut.header = LINK_SEND_DATA;
            gLinkPacketOut.argument = gLink.sent_pieces++;
            if (gLink.send_count - gLink.send_position > 6)
                n = 6;
            else {
                n = gLink.send_count - gLink.send_position;
                gLink.step = LINK_SENT;
            }
            for (i = 0; i < n; i++)
                gLinkPacketOut.data[i] = gLink.source[gLink.send_position++];
        } else if (gLink.sent_pieces == 0) {
            gLinkPacketOut.data[1] = (u32)gLink.destination >> 16;
            gLinkPacketOut.data[0] = (u32)gLink.destination;
            gLinkPacketOut.argument = gLink.send_count;
            gLinkPacketOut.header = LINK_SEND;
        }
        break;
    case LINK_RECEIVE:
        gLinkPacketOut.argument = gLink.received_pieces;
        gLinkPacketOut.header = LINK_NEXT;
        break;
    case LINK_SWAP:
        data_03002B40 = 0;
        if (command != LINK_SWAP_WAIT && command != LINK_SWAP_DATA) {
            if (gLink.sent_pieces == 0) {
                gLinkPacketOut.header = LINK_SWAP;
                gLinkPacketOut.argument = gLink.send_count;
                gLinkPacketOut.data[0] = gLink.receive_count;
                gLinkPacketOut.data[1] = (u32)gLink.destination;
                gLinkPacketOut.data[2] = (u32)gLink.destination >> 16;
                gLinkPacketOut.data[3] = (u32)gLink.other_source;
                gLinkPacketOut.data[4] = (u32)gLink.other_source >> 16;
            }
            break;
        }
        /* The partner answered the header (0x08004864: bls 0x080048B4 into
         * the next case): start sending as in phases 14 and 16. */
        /* fall through */
    case LINK_SWAP_DATA:
    case LINK_SWAP_RECEIVED:
        if (command == LINK_SWAP_DATA || command == LINK_SWAP_SENT || command == LINK_SWAP || command == LINK_SWAP_WAIT) {
            data_03002B40 = 0;
            gLinkPacketOut.argument = gLink.sent_pieces++;
            if (gLink.send_count - gLink.send_position > 6)
                n = 6;
            else {
                n = gLink.send_count - gLink.send_position;
                gLink.repeat =
                    gLink.receive_pieces + 2 - gLink.received_pieces;
                gLink.step = LINK_SWAP_SENT;
            }
            for (i = 0; i < n; i++)
                gLinkPacketOut.data[i] = gLink.source[gLink.send_position++];
            sum = 0;
            for (i = 0; i < 6; i++) {
                sum += gLinkPacketOut.data[i];
                sum += gLinkPacketOut.data[i] >> 8;
            }
            gLinkPacketOut.header = (sum << 8) | LINK_SWAP_DATA;
        } else if (data_03002B40++ > 70) {
            data_03002B40 = 0;
            data_03002B64++;
            gLink.received_pieces = 0;
            gLink.receive_position = 0;
            gLink.repeat = 0;
            gLinkPacketOut.header = ((gLink.id & 7) << 5) | LINK_SWAP_RESTART;
            return 1;
        } else
            gLinkPacketOut.header = LINK_SWAP_WAIT;
        break;
    case LINK_SWAP_RESTART:
        data_03002B40 = 0;
        gLinkPacketOut.argument = gLink.sent_pieces++;
        if (gLink.send_count - gLink.send_position > 6)
            n = 6;
        else {
            n = gLink.send_count - gLink.send_position;
            /* Overwritten below, and the ROM keeps both stores (movs #0x14;
             * strb at 0x08004A2E-0x08004A30, strb #0x0E at 0x08004A8C): the
             * send step of phases 14 and 16 without the command test and
             * the repeat count, ending in phase 14.  Harmless: phase 14 sends
             * an empty last chunk in a later frame and then moves to 20. */
            gLink.step = LINK_SWAP_SENT;
        }
        for (i = 0; i < n; i++)
            gLinkPacketOut.data[i] = gLink.source[gLink.send_position++];
        sum = 0;
        for (i = 0; i < 6; i++) {
            sum += gLinkPacketOut.data[i];
            sum += gLinkPacketOut.data[i] >> 8;
        }
        gLinkPacketOut.header = (sum << 8) | LINK_SWAP_DATA;
        gLink.step = LINK_SWAP_DATA;
        break;
    }
    gLinkPacketOut.header |= (gLink.id & 7) << 5;
    return 1;
}
