#ifndef FFTA_LINK_LINK_H
#define FFTA_LINK_LINK_H

#include "ffta/unsigned_types.h"

/* Two consoles exchange 16 bytes in every frame (ExchangePackets). On top of that,
 * UpdateLink sends short messages, and blocks of memory in pieces of six halfwords.
 *
 * The same numbers are used for the command in a packet and for gLink.step. Addresses
 * go over the cable as they are, so both sides must have the same game. */
enum LinkStep {
    LINK_IDLE = 1,
    LINK_READY = 2,
    LINK_MESSAGE_3 = 3,         /* four kinds of message, treated alike */
    LINK_MESSAGE_4 = 4,
    LINK_SEND = 5,              /* one-way block: its size and address, then the data */
    LINK_SEND_DATA = 6,
    LINK_NEXT = 7,              /* the receiver asks for a piece */
    LINK_RECEIVE = 8,
    LINK_AGAIN = 9,             /* piece missing: continue from this number */
    LINK_MESSAGE_10 = 10,
    LINK_SWAP = 12,             /* both ways at once: sizes and addresses */
    LINK_SWAP_WAIT = 13,
    LINK_SWAP_DATA = 14,
    LINK_SWAP_RESTART = 15,
    LINK_SWAP_RECEIVED = 16,
    LINK_SENT = 17,
    LINK_RECEIVED = 18,
    LINK_SWAP_CLOSE = 19,
    LINK_SWAP_SENT = 20,
    LINK_CLOSE = 21,
    LINK_MESSAGE_22 = 22,
    LINK_BECOME_IDLE = 23,
    LINK_BECOME_IDLE_LATER = 24
};
enum { LINK_COMMAND_MASK = 0x1F, LINK_PARENT = 8, LINK_BOTH_ANSWERED = 3 };

/* The first 0x120 bytes belong to the two-player protocol of the SDK. */
typedef struct LinkState {
    u8 flags;                   /* LINK_PARENT: this console gives the clock */
    u8 protocol_stage;
    u8 connected;               /* LINK_BOTH_ANSWERED: both sides since the start */
    u8 received;                /* and in the last frame */
    u8 unknown_004[5];
    u8 active;                  /* AgbMain calls UpdateLink */
    u8 unknown_00a[0x116];
    u16 errors;                 /* 0x120 */
    u16 silent_frames;          /* since the last good pair of packets */
    u8 step;                    /* 0x124: enum LinkStep */
    u8 other_step;              /* what the other side sent */
    u8 unknown_126[2];
    u16 repeat;
    u8 unknown_12a[2];
    u16 sent_pieces;            /* 0x12C */
    u16 received_pieces;
    u16 send_pieces;
    u16 receive_pieces;
    u16 send_position;
    u16 receive_position;
    u16 send_count;             /* halfwords */
    u16 receive_count;
    u16 send_checksum;
    u16 receive_checksum;
    u8 id;                      /* 0x140 */
    u8 other_id;
    u8 unknown_142[2];
    u16 *source;
    u16 *destination;           /* on the other side */
    u16 *other_source;
    u16 *receive;
} LinkState;

/* step and other_step together */
#define LINK_STEPS(link) (*(u16 *)&(link)->step)
enum { LINK_BOTH_IDLE = 0x101 };

/* Packet: command, number of the sender, and a checksum in the high byte. */
typedef struct LinkPacket {
    u16 header;
    u16 argument;
    u16 data[6];
} LinkPacket;

typedef struct LinkMessage {
    u16 argument;               /* length */
    u16 data[6];
} LinkMessage;

#endif
