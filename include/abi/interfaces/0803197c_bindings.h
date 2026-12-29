#ifndef ABI_INTERFACES_0803197C_BINDINGS_H
#define ABI_INTERFACES_0803197C_BINDINGS_H
#include "ffta/types.h"

/* Views used by undone/0803197C.c: byte/halfword/word fields at numeric
 * offsets of the scene context (*0x03002810) and its node (*(context + 4)). */
#define EventByte(base, offset) (*(u8 *)((u32)(base) + (offset)))
#define EventHalf(base, offset) (*(u16 *)((u32)(base) + (offset)))
#define EventWord(base, offset) (*(u32 *)((u32)(base) + (offset)))
#define EventContext() (*(u8 **)0x03002810)
#define EventNode() (*(u8 **)(EventContext() + 4))

extern u8 EventContinuation;    /* 0x0201F460 */
extern u8 EventResumeState;     /* 0x0201F461 */
extern u8 EventRequestedState;  /* 0x0201F462 */
extern u8 EventCounter;         /* 0x0201F464 */

extern u32 EventCall_08003398();
extern u32 EventCall_0800543C();
extern u32 EventCall_08006ADC();
extern u32 EventCall_08008818();
extern u32 EventCall_08008880();
extern u32 EventCall_08009920();
extern u32 EventCall_0800A040();
extern u32 EventCall_0801174C();
extern u32 EventCall_08011860();
extern u32 EventCall_08013364();
extern u32 EventCall_08013380();
extern u32 EventCall_0801339C();
extern u32 EventCall_08013404();
extern u32 EventCall_08013428();
extern u32 EventCall_08019A8C();
extern u32 EventCall_08030044();
extern u32 EventCall_080314C8();
extern u32 EventCall_08031658();
extern u32 EventCall_08031674();
extern u32 EventCall_08031708();
extern u32 EventCall_08031714();
extern u32 EventCall_080318E8();
extern u32 EventCall_08031978();
extern u32 EventCall_08035844();
extern u32 EventCall_080358B0();
extern u32 EventCall_0803591C();
extern u32 EventCall_080359E4();
extern u32 EventCall_08035A20();
extern u32 EventCall_08035A44();
extern u32 EventCall_08035C48();
extern u32 EventCall_08035D00();
extern u32 EventCall_08035E04();
extern u32 EventCall_08036330();
extern u32 EventCall_080365B8();
extern u32 EventCall_08036CA8();
extern u32 EventCall_08036D44();
extern u32 EventCall_0803701C();
extern u32 EventCall_08037428();
extern u32 EventCall_080376AC();
extern u32 EventCall_080376F4();
extern u32 EventCall_08038324();
extern u32 EventCall_08038B00();
extern u32 EventCall_08038B2C();
extern u32 EventCall_08038B58();
extern u32 EventCall_0803A958();
extern u32 EventCall_08044038();
extern u32 EventCall_0804409C();
extern u32 EventCall_0804413C();
extern u32 EventCall_08044158();
extern u32 EventCall_08045390();
extern u32 EventCall_0804BDDC();
extern u32 EventCall_0804C4D4();
extern u32 EventCall_0804C7A0();
extern u32 EventCall_0804C834();
extern u32 EventCall_080C9540();
extern u32 EventCall_080C9574();
extern u32 EventCall_080D0F74();
extern u32 EventCall_080D1A18();
extern u32 EventCall_080D1E70();
extern u32 EventCall_080D2DE0();
extern u32 EventCall_080D2E6C();
extern u32 EventCall_080D2EB4();
extern u32 EventCall_08141520();
extern u32 EventCall_08141540();
extern u32 EventCall_08141570();
extern u32 EventCall_081416DC();
extern u32 EventCall_08141748();
extern u32 EventCall_081417E8();
extern u32 EventCall_0814186C();
extern u32 EventCall_08142B28();
extern u32 EventCall_081443FC();

#endif
