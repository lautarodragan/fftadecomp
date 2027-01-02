/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0811EC30.c
 * Original SHA-256: 564ee094edfaf0c2f8e35a82c7d74f04588f01a0f51849f4a9dd18a110060b12
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
// 0x0811EC30: complete 160-byte function, including the literal pool.
#include "abi/upstream/shubshub/control_flags.h"

extern void GetMapBackgrounds(u8 *first, u8 *second);
extern void *func_080DAB84(int, int, int, void *);
extern void func_080D9BA8(void *, int);
extern int func_080035D0(int);

void *func_0811EC30(void *owner)
{
    u8 first;
    u8 second;
    void *sprite;

    GetMapBackgrounds(&first, &second);
    sprite = func_080DAB84(0, 0, 0, owner);
    g_control_flags_03000940.win0h_hi = 0;
    g_control_flags_03000940.win0h_lo = 0;
    g_control_flags_03000940.win0v_hi = 0;
    g_control_flags_03000940.win0v_lo = 0xa0;
    g_control_flags_03000940.winin_lo =
        0x3f & ~(func_080035D0(first) | func_080035D0(second));
    g_control_flags_03000940.winout_lo =
        0x3f & ~(func_080035D0(2) | func_080035D0(3));
    g_control_flags_03000940.display |= 0x2000;
    func_080D9BA8(sprite, 1);
    return sprite;
}
