/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0803155C.c
 * Original SHA-256: d0c9f94f279f49abe7e81f70da7aeb1efdb80d0866068146c9b89d62805f0752
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* Complete [0x0803155C, 0x08031624): 200 bytes.
 */
typedef struct {
    u8 unknown_00[8];
    u16 control;
} Display3155C;

extern u8 data_030027A4;
extern u16 data_030027F0;
extern u16 data_04000050;
extern Display3155C data_03000EA0;

void func_0803155C(void)
{
    u8 *mode = &data_030027A4;
    if (*mode == 0xff)
        return;
    if (*mode == 0xfe) {
        g_control_flags_03000940.bldcnt_lo = 0x46;
        g_control_flags_03000940.bldcnt_hi = 0x13;
        data_030027F0 = 0x1346;
        data_04000050 = 0x1346;
        data_03000EA0.control &= 0xff;
    } else if (*mode == 0xfd) {
        g_control_flags_03000940.bldcnt_lo = 0x42;
        g_control_flags_03000940.bldcnt_hi = 1;
        data_030027F0 = 0x142;
        data_04000050 = 0x142;
        data_03000EA0.control &= 0xff;
    } else {
        g_control_flags_03000940.bldcnt_lo = 0x42;
        g_control_flags_03000940.bldcnt_hi = 1;
        data_04000050 = 0x142;
        data_030027F0 = 0x1346;
        data_03000EA0.control = (data_03000EA0.control & 0xff) | ((*mode << 8) | 0x20);
    }
}
