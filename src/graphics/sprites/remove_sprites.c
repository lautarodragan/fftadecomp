/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08010F30.c
 * Original SHA-256: f213dbfece7f0111c8bfd57cc52bced5ff2efcbbceb9cbaa68b1a71f04dc8049
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x08010F30..0x08010FD0: 160 bytes. */
typedef struct Node {
    u8 state;
    u8 unknown_01[0x1B];
    u8 list;
    u8 unknown_1D[0x1B];
    struct Node *previous;
    struct Node *next;
} Node;

extern Node *gDrawnSprites[4];

static inline void remove_node(Node *node)
{
    Node **head = 0;
    Node *previous;
    Node *next;

    switch (node->list) {
    case 0:
        head = &gDrawnSprites[1];
        break;
    case 1:
        head = &gDrawnSprites[2];
        break;
    case 2:
        head = &gDrawnSprites[0];
        break;
    case 3:
        head = &gDrawnSprites[3];
        break;
    }
    previous = node->previous;
    next = node->next;
    if (previous)
        previous->next = next;
    else
        *head = next;
    if (next)
        next->previous = previous;
    node->state = 0;
}

void RemoveSprites(Node **nodes, u16 count)
{
    s16 index = 0;

    for (; index < count; index++) {
        if (nodes[index]) {
            remove_node(nodes[index]);
            nodes[index] = 0;
        }
    }
}
