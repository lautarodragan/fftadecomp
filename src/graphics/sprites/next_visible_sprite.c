#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08011690.c; SHA256 9fce2acb001e3542c172c2e7121eeac3429799235cb5e62352f0550aa4c379cc; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* 08011690..080116DC: complete 76-byte target, 38 instructions.
 */
typedef struct ListNode {
    u8 active;
    u8 unknown_01[0x13];
    u16 flags;
    u8 unknown_16[0x26];
    struct ListNode *next;
} ListNode;

typedef struct ListIterator {
    u8 unknown_00[4];
    ListNode *current;
} ListIterator;

static inline s32 is_available(ListNode *node)
{
    if ((node->flags & 0x18) && (node->flags & 0x20))
        return 0;
    return 1;
}

ListNode *NextVisibleSprite(ListIterator *iterator)
{
    while (iterator->current) {
        ListNode *node = iterator->current;

        if (node->active && !(node->flags & 1) && is_available(node)) {
            iterator->current = node->next;
            return node;
        }
        iterator->current = node->next;
    }
    return 0;
}
