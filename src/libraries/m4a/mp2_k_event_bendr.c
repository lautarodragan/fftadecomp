/* 0x08144A8C MP2K_event_bendr */
#include "ffta/types.h"

typedef struct {
    u8 flags;
    u8 unknown01[14];
    u8 command_value;
    u8 unknown10[48];
    const u8 *stream;
} AudioCommandChannel;

void MP2K_event_bendr(void *, AudioCommandChannel *);

__attribute__((naked))
void MP2K_event_bendr(void *incoming_context, AudioCommandChannel *incoming_channel)
{
    register void *context asm("r0") = incoming_context;
    register AudioCommandChannel *channel asm("r1") = incoming_channel;
    register const u8 *old_cursor asm("r2");
    register u32 value asm("r3");
    register u32 mask asm("r2");
    register void *return_address asm("ip");

    /* Native dispatch ABI uses IP rather than a stack return slot. */
    asm volatile ("mov %0, lr" : "=r" (return_address));
    /* BL itself defines both output operands, updates stream and preserves IP. */
    asm volatile ("bl ldrb_r3_r2" : "+r" (context), "+r" (channel), "=r" (old_cursor), "=r" (value), "+r" (return_address) : : "lr", "cc", "memory");
    channel->command_value = value;
    value = channel->flags;
    mask = 12;
    value |= mask;
    channel->flags = value;
    asm volatile ("bx %0" : : "r" (return_address), "r" (context), "r" (channel), "r" (mask), "r" (value) : "memory");
}
