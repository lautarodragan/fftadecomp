/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0800058C.c
 * Original SHA-256: 33d10c528987a6260feba6e4efc17bf3454620a18b052c2cb3e7082b064f6a06
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

extern unsigned char data_03000EE0[];
extern const unsigned char data_080000FC[];
extern const unsigned char data_0800023C[];
extern void func_080027E4(void *entries);
extern void *func_080023EC(void *buffer, u32 index, const void *source, u16 size);

/* 0800058C..080005CC: 64 bytes including the literal pool. */
void func_0800058C(void)
{
    func_080027E4(data_03000EE0);
    func_080023EC(data_03000EE0, 0, data_080000FC,
                 (u16)((u32)data_0800023C - (u32)data_080000FC + 32));
}
