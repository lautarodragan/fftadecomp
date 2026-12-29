#include "abi/upstream/shubshub/control_flags.h"

extern u8 data_02000000[];

/* Sets the blend coefficients (EVA 7, EVB 12).  The setting byte at
 * 0x02002FC2 (low two bits) selects between two branches whose bodies are
 * identical; agbcc merges them but keeps the test. */
void Registered39_00135D38(void)
{
    if ((data_02000000[0x2FC2] & 3) == 0) {
        g_control_flags_03000940.bldalpha_lo = 7;
        g_control_flags_03000940.bldalpha_hi = 12;
    } else {
        g_control_flags_03000940.bldalpha_lo = 7;
        g_control_flags_03000940.bldalpha_hi = 12;
    }
}
