/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0811E8E0.c
 * Original SHA-256: 84e14a466c0179283de25320aa8818b159f35f1a4b5c32f7e77612d9e52abeac
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

struct Descriptor0811E8E0 {
    u16 phase;
};

struct Payload0811E8E0 {
    void *handle;
};

extern void *func_080D3508(u16 id, u8 mode, u8 flag);
extern void func_080D35D8(void);
extern void *func_080D3888(void *handle);

/* Target: [0x0811E8E0, 0x0811E932), 82 bytes.
 */
u32 func_0811E8E0(void *task, struct Descriptor0811E8E0 *descriptor,
                  struct Payload0811E8E0 *payload)
{
    switch (descriptor->phase) {
    case 0:
        payload->handle = func_080D3508(0x157, 0, 1);
        break;
    case 1:
        func_080D35D8();
        break;
    case 0x100:
        payload->handle = func_080D3888(payload->handle);
        if (payload->handle == 0)
            descriptor->phase = 2;
        break;
    }
    return 0;
}
