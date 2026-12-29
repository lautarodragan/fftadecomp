/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08138354.c
 * Original SHA-256: 2743f11d6f37c7234169c6f1d4d56a09d59e6341f18107ec9a324d050037b61e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

extern u8 *data_030027D8;
extern u16 data_0600BAE0[];

extern void func_0814186C(const void *source, void *destination, u32 control);
extern u16 func_08015110(void *context, void *destination, const u8 *text,
                         u32 mode, u32 enabled);

/* Complete target [0x08138354, 0x0813839C), 72 bytes. */
void func_08138354(const u8 *text)
{
    u16 fill_value;
    u16 *source = &fill_value;

    *source = 0;
    func_0814186C(source, data_0600BAE0, 0x01000320);
    func_08015110(data_030027D8 + 0xF9C, data_0600BAE0, text, 5, 1);
}
