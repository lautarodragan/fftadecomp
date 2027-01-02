/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08006FCC.c
 * Original SHA-256: 583fc6f9031738c12f82ec65ae09713e459cae9c2887384b46a0bb9826cc0816
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

enum { POOL_HEADER_WORDS = 3, POOL_FREE_TAG = 0x7370,
       POOL_ALLOCATED_TAG = 0x616C };

typedef struct {
    u16 previous_index, next_index, state_tag, size_words;
    u16 free_previous_index, free_next_index;
} __attribute__((packed)) Block08006FCC;

extern void DetachFreePoolBlock_08006DA0(void *owner, void *block)
    __asm__("func_08006DA0");
extern void InsertFreePoolBlock_08006E28(void *owner, void *block)
    __asm__("func_08006E28");

static inline Block08006FCC *decode_offset08006FCC(u8 *owner, u16 value)
{
    return value ? (Block08006FCC *)(owner + value * 4) : 0;
}

/* Complete target [0x08006FCC, 0x080070C8): 252 bytes, 118 instructions.
 */
void CoalesceReleasedPoolBlock_08006FCC(u8 *owner, Block08006FCC *block) __asm__("func_08006FCC");

void CoalesceReleasedPoolBlock_08006FCC(u8 *owner, Block08006FCC *block)
{
    Block08006FCC *original = block;
    Block08006FCC *neighbor;

    block->size_words -= POOL_HEADER_WORDS;
    block->state_tag = POOL_FREE_TAG;
    for (;;) {
        neighbor = decode_offset08006FCC(owner, block->previous_index);
        if (neighbor == 0 || neighbor->state_tag != POOL_FREE_TAG)
            break;
        block = neighbor;
    }
    if (block != original)
        DetachFreePoolBlock_08006DA0(owner, block);
    for (;;) {
        neighbor = decode_offset08006FCC(owner, block->next_index);
        if (neighbor == 0 || neighbor->state_tag != POOL_FREE_TAG)
            break;
        if (neighbor != original)
            DetachFreePoolBlock_08006DA0(owner, neighbor);
        block->size_words += POOL_HEADER_WORDS + neighbor->size_words;
        block->next_index = neighbor->next_index;
    }
    if (neighbor) {
        u16 offset = block ? (u16)((u32)((u8 *)block - owner) >> 2) : 0;
        ((u8 *)neighbor)[0] = offset;
        ((u8 *)neighbor)[1] = offset >> 8;
    }
    InsertFreePoolBlock_08006E28(owner, block);
}
