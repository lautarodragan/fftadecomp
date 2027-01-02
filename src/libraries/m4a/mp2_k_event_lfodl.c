/* 0x08144AA0 MP2K_event_lfodl */
#include "ffta/types.h"

typedef struct {
    u8 unknown_00[27];
    u8 field_1B;
    u8 unknown_1C[36];
    const u8 *command;
} AudioTrack;

/* Actual44960 ABI: R1track input/preserved; advances command and returns
 * sanitized parameter in R3. R0/IP preserved, R2 scratch. */
extern void ldrb_r3_r2(void);

/* Native10B: the real field store is C;8B preserve/call/return boundaries. */
__attribute__((naked))
void MP2K_event_lfodl(void *unused, AudioTrack *incoming)
{
    register AudioTrack *track asm("r1") = incoming;
    register u32 value asm("r3");
    register u32 return_address asm("r12");

    asm volatile ("mov %0, lr\n\tbl ldrb_r3_r2"
                  : "=&r" (return_address), "=r" (value), "+r" (track)
                  : : "r2", "lr", "cc", "memory");
    track->field_1B = value;
    asm volatile ("bx %0" : : "r" (return_address) : "memory");
}
