/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D35D8.c
 * Original SHA-256: 0d1b6a92be78307a5179824f854b5b8aafd1f23e5c21aac202aea7310eb1085d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u16 unknown_00;
    u16 flags;
    u8 unknown_04[0xADA];
    u16 bg2cnt;
    u16 bg3cnt;
    u8 unknown_AE2[8];
    u16 bg2hofs;
    u16 bg2vofs;
    u16 bg3hofs;
    u16 bg3vofs;
} DisplayState080D35D8;
extern void *data_020159C0;
extern u8 data_06005800[], data_06005000[];
extern void *func_08005BFC(void *task);
extern void func_08003620(u8 value);
extern u16 func_080035A8(u8 index);
extern void *func_080D3AF8(void);
extern void func_08000B20(void *, int, void *, unsigned);

void func_080D35D8(void)
{
    DisplayState080D35D8 *state = func_08005BFC(data_020159C0);
    func_08003620(0);
    g_control_flags_03000940.display &= ~func_080035A8(2);
    g_control_flags_03000940.display &= ~func_080035A8(3);
    g_control_flags_03000940.display &= 0x9FFF;
    g_control_flags_03000940.display &= 0x7FFF;
    g_control_flags_03000940.bg2cnt = state->bg2cnt;
    g_control_flags_03000940.bg2hofs = state->bg2hofs;
    g_control_flags_03000940.bg2vofs = state->bg2vofs;
    g_control_flags_03000940.bg3cnt = state->bg3cnt;
    g_control_flags_03000940.bg3hofs = state->bg3hofs;
    g_control_flags_03000940.bg3vofs = state->bg3vofs;
    if ((state->flags & 16) == 0)
        g_control_flags_03000940.bldcnt_lo = 0;
    func_08000B20(func_080D3AF8(), 0, data_06005800, 0x400);
    func_08000B20(func_080D3AF8(), 0, data_06005000, 0x400);
}
