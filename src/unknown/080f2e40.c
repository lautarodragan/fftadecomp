/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080F2E40.c
 * Original SHA-256: 11ac6b1742266554a70960fe47d63177b8888c1fe28b368d94ce5a653a815a79
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
/* 0x080F2E40: complete 56-byte caller, including both table literals.
 * 00b587b0131c0006000e6a4690820191074a810089180a680649400040180188101c6a46
 * 12f782fe07b002bc08470000e8a8390810a93908
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct SchedulerDescriptor080F2E40 {
    u8 unknown_00[4];
    void *value;
    u8 unknown_08[12];
    u16 kind;
    u8 unknown_16[6];
} SchedulerDescriptor080F2E40;

typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);

extern TaskCallback const data_0839A8E8[];
extern const u16 data_0839A910[];

void *func_08005B6C(TaskCallback callback, u16 payload_size,
                  void *descriptor, void *parent);

void *func_080F2E40(u8 kind, void *value, void *parent)
{
    SchedulerDescriptor080F2E40 descriptor;

    descriptor.kind = kind;
    descriptor.value = value;
    return func_08005B6C(data_0839A8E8[kind], data_0839A910[kind],
                         &descriptor, parent);
}
