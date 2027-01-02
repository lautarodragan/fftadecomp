/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08089660.c
 * Original SHA-256: 63d82751bd2c28cb81d7113ecb337eee03fa0c137adc2082f3631400ca9d420b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_0000[0x2fc2];
    u8 selection : 2;
    u8 unknown_2fc2 : 6;
} Global08089660;

extern Global08089660 g_state_02000000;
extern u8 *data_03002818;
extern const void *data_08393E78[];
extern void func_0814186C(const void *, void *, u32);

/* Complete [0x08089660, 0x080896C0): 96 bytes, 38 instructions.
 */
void func_08089660(void)
{
    func_0814186C(data_08393E78[g_state_02000000.selection * 2],
                  data_03002818 + 0x28, 0x100);
    func_0814186C(data_08393E78[g_state_02000000.selection * 2 + 1],
                  data_03002818 + 0x228, 0x100);
}
