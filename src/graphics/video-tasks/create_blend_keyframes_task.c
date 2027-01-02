/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08006920.c
 * Original SHA-256: 305ec2d7fb6b1183e62b692198efd5f5b1a12054ee8905d34331fbdc8ed99033
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);

typedef struct InterpolationDescriptor {
    u16 state;
    u8 unknown_02[2];
    const void *records;
    u8 unknown_08[0xC];
    u16 count;
    u8 unknown_16[6];
} InterpolationDescriptor;

u32 UpdateBlendKeyframesTask(void *task, void *descriptor, void *payload);
void *CreateTask(TaskCallback callback, u16 payload_size,
                  void *descriptor, void *parent);

void *CreateBlendKeyframesTask(const void *records, u16 count, void *parent)
{
    InterpolationDescriptor descriptor;

    descriptor.records = records;
    descriptor.count = count;
    return CreateTask(UpdateBlendKeyframesTask, 0xC, &descriptor, parent);
}
