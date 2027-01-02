#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0813B698.c; SHA256 7b9ec2f085aa10791a6dd1a3932b078ad84a49c26235e0bddd9d88266d656df4; original notices retained. Local adaptation: hex dump removed from a comment. */

extern u8 gLastSaveSlot;

/* Complete [0x0813B698, 0x0813B6A4): 12 bytes, 3 instructions.
 */
u8 GetLastSaveSlot(void)
{
    return gLastSaveSlot;
}
