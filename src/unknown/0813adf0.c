/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0813ADF0.c
 * Original SHA-256: da1976171726632d3f7fe56a89f680270dcf3765483827fe810bd5cb487a3bb0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

extern const u32 g_table_08393318[256];

/* Complete [0x0813ADF0, 0x0813AE30): 64 bytes, 28 instructions. */
u32 func_0813ADF0(const u8 *bytes, u32 length, u32 crc)
{
    u16 index;

    crc = ~crc;
    for (index = 0; index < length; index++) {
        u8 table_index = bytes[index];

        table_index ^= crc;

        crc = ((crc >> 8) & 0x00FFFFFF) ^ g_table_08393318[table_index];
    }
    crc = ~crc;
    return crc;
}
