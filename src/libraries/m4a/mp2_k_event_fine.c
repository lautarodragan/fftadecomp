/* Upstream reuse/adaptation: shubshub/fftadecomp contributors; aac1e1343862fc1cfc96148120ca2c6e1336334b; Parked/081448FC/081448FC.c.
 * Actual channel-flag TST/update isolated as 10B mixed; list traversal and calls remain C. */
#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h"

struct AudioChannelLink;

struct AudioTrackChannelList {
    u8 flags;
    u8 unknown[0x1F];
    struct AudioChannelLink *head;
};

struct AudioChannelLink {
    u8 flags;
    u8 unknown[0x2B];
    struct AudioTrackChannelList *owner;
    struct AudioChannelLink *previous;
    struct AudioChannelLink *next;
};

/* This caller ignores the unlink helper result; retain its void view. */
extern void RealClearChain(struct AudioChannelLink *node);

void MP2K_event_fine(void *unused, struct AudioTrackChannelList *list);

void MP2K_event_fine(void *unused, struct AudioTrackChannelList *list)
{
    struct AudioChannelLink *node = list->head;

    while (node != 0) {
        /* The real channel flag test/update.  Pinned agbcc has no Thumb
         * TST lowering.  This 10-byte operation is tracked as mixed, not C exact. */
        register u32 flags asm("r1") = node->flags;
        register u32 mask asm("r0") = 0xC7;

        __asm__ __volatile__("tst %1, %0\n\t"
                "beq 1f\n\t"
                "mov %1, #64\n\t"
                "orr %0, %1\n\t"
                "strb %0, [%2]\n"
                "1:"
                : "+r" (flags), "+r" (mask)
                : "r" (node)
                : "cc", "memory");
        RealClearChain(node);
        node = node->next;
    }
    list->flags = 0;
}
