#ifndef ABI_INTERFACES_0809B88C_BINDINGS_H
#define ABI_INTERFACES_0809B88C_BINDINGS_H
/* Context for src/unknown/0809b88c.c (AdvanceBattleSceneRecordProgression).
 * Recreated 2026-12-30 from the function's uses and the retail instructions;
 * the record is the battle route record of 0x0809B470/0x0809B544
 * (node at +0, route points at +4, facing at +39). The globals are bound in
 * asm/interfaces/0809b88c.s, the callees by address in
 * asm/external_thumb_symbols.s. */
typedef unsigned char record_u8;
typedef unsigned short record_u16;
typedef unsigned int record_u32;
typedef signed char record_s8;
typedef signed short record_s16;
typedef signed int record_s32;

#define RecordAt(base, offset) ((record_u8 *)(base) + (offset))
#define RecordByte(base, offset) (*(record_u8 *)RecordAt(base, offset))
#define RecordHalf(base, offset) (*(record_u16 *)RecordAt(base, offset))
#define RecordSignedHalf(base, offset) (*(record_s16 *)RecordAt(base, offset))
#define RecordWord(base, offset) (*(record_u32 *)RecordAt(base, offset))
#define RecordSignedWord(base, offset) (*(record_s32 *)RecordAt(base, offset))
#define RecordNode(record) (*(void **)(record))
#define RecordRoute(record) (*(record_u8 **)RecordAt(record, 4))

/* 0x0200F738: the route workspace (0x1494 bytes) allocated by state 1. */
extern void *g_RecordWorkspace_0200F738;
#define RecordWorkspace g_RecordWorkspace_0200F738

typedef void (*RecordClearFunction)(void *, record_u32);

/* Callees: unprototyped, so the arguments are passed as the draft casts them. */
extern record_u32 RetailCall_08007c84();
extern void *RetailCall_08022840();
extern record_u32 RetailCall_08022854();
extern record_u32 RetailCall_08096f3c();
extern record_u32 RetailCall_08096f7c();
extern record_u32 RetailCall_0809836c();
extern record_u32 RetailCall_0809a398();
extern record_u32 RetailCall_0809a530();
extern record_u32 RetailCall_0809a53c();
extern record_u32 RetailCall_0809a570();
extern record_u32 RetailCall_0809adec();
extern record_s32 RetailCall_0809ae84();
extern record_u32 RetailCall_0809aef8();
extern record_u32 RetailCall_0809b120();
extern record_u32 RetailCall_0809b218();
extern record_u32 RetailCall_0809b470();
extern record_u32 RetailCall_0809b6d0();
extern record_u32 RetailCall_0809b7c0();
extern record_u32 RetailCall_080d3508();
extern record_u32 RetailCall_080d376c();
extern record_u32 RetailCall_080d37ac();
extern record_u32 RetailCall_080d37c4();
extern record_u32 RetailCall_080d37f8();
extern record_u32 RetailCall_080d3864();
extern record_u32 RetailCall_080d3878();
extern record_u32 RetailCall_080d39b0();
extern record_u32 RetailCall_08141520();
extern record_s32 RetailCall_081426b8();
extern record_s32 RetailCall_081438bc();
#endif
