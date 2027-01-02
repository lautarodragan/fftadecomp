/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813FAA0.c
 * Original SHA-256: d2f2deb7338fa68716036298c45cd057778a275ecf6ddb278fda5626da23f3d8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u8 unknown_00[0x14];
    u16 *tile_map;
} Display0813FAA0;

extern Display0813FAA0 data_030008B0;
extern u8 data_06004C20[];
extern void func_0813FB68(u16);
extern void func_0813FB7C(void *, u16);
extern void func_0813FBB0(void *, u16, u16);
extern void func_0813FBD4(u16 *, u8, u8, u8, u8);

/* Complete target [0x0813FAA0, 0x0813FB0C): 108 bytes.
 */
void func_0813FAA0(void)
{
    func_0813FB68(254);
    func_0813FB7C(data_06004C20, 14);
    g_control_flags_03000940.bg2hofs = 0;
    g_control_flags_03000940.bg2vofs = g_control_flags_03000940.bg2hofs;
    func_0813FBB0(data_030008B0.tile_map, 609, 15);
    func_0813FBD4(data_030008B0.tile_map, 8, 5, 14, 11);
    g_control_flags_03000940.display |= 0x400;
    g_control_flags_03000940.winin_lo |= 4;
}
