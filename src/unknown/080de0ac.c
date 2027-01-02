/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DE0AC.c
 * Original SHA-256: eba01d333bc093859f38ed7973c90fc770ef029b83ff98082bfbb5224f85c7c2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x080DE0AC: 52 target bytes, including the callback literal.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct Parameters080DE0AC {
    void *object;
    u8 kind;
    u8 value;
    u16 action;
    u16 option;
    u16 delay;
} Parameters080DE0AC;

typedef struct SchedulerDescriptor080DE0AC {
    u16 state;
    u16 unknown_02;
    const Parameters080DE0AC *parameters;
    u8 unknown_08[0x14];
} SchedulerDescriptor080DE0AC;

typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);

u32 func_080DD900(void *task, void *descriptor, void *payload);
void *func_08005B6C(TaskCallback callback, u16 payload_size,
                  void *descriptor, void *parent);

static inline void *start_task(const Parameters080DE0AC *parameters,
                               void *parent)
{
    SchedulerDescriptor080DE0AC descriptor;

    descriptor.parameters = parameters;
    return func_08005B6C(func_080DD900, 0xC, &descriptor, parent);
}

void *func_080DE0AC(void *object, u32 value, u32 kind, u32 action, u32 delay,
                    u32 option, void *parent)
{
    Parameters080DE0AC parameters;

    parameters.object = object;
    parameters.kind = kind;
    parameters.value = value;
    parameters.action = action;
    parameters.option = option;
    parameters.delay = delay;
    return start_task(&parameters, parent);
}
