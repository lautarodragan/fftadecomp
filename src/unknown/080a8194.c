#include "abi/interfaces/080a8194_bindings.h"
BattleRecord *BattleCallbackProducer_000A8194(void *actor,u16 first,u16 second,u32 x,u32 y,u32 mode,u32 extra)
{
 BattleRecord *record;
 u8 *cursor,*last;
 register u8 *marker __asm__("r5");
 u32 clear_size;
 u32 captured_x;
 u32 captured_y;
 u32 captured_extra;
 /* Actual native LOW8 definitions: x, then y, then extra. */
 captured_x=(u8)x;
 captured_y=(u8)y;
 captured_extra=(u8)extra;
 record=AllocateRecord(0x3498);
 ClearBytesCell(record,0x3498);
 /* Original A81DA..DE defines call size R8 after full-block clear. */
 clear_size=708;
 marker=record->bytes+28;
 /* Original independent moving sentinel address A81E0..E2, not record base. */
 cursor=record->bytes;
 last=record->bytes+0x23f4;
 do {
  ClearBytesCell(cursor,clear_size);
  *marker=255;
  {
   /* Original loop defines this R0 step only after the byte sentinel store. */
   register u32 pointer_step __asm__("r0") = 708;
   __asm__("" : "+r"(pointer_step));
   marker+=pointer_step;
   cursor+=pointer_step;
  }
 } while ((s32)(u32)cursor <= (s32)(u32)last);
 {
  /* Original postloop ABI producers: R9 -> R1 -> signed R2, R10 -> R0 -> signed R3. */
  register u32 x_input __asm__("r1");
  u32 y_input;
  s32 signed_x;
  s32 signed_y;
  x_input=captured_x;
  __asm__("" : "+r"(x_input));
  signed_x=(s32)(x_input<<24);
  signed_x>>=24;
  y_input=captured_y;
  signed_y=(s32)(y_input<<24);
  signed_y>>=24;
  /* Each real outgoing input is defined at its actual store consumer. */
  ProcessRecords(record,actor,signed_x,signed_y,
    ({ u32 outgoing_first = first;
 outgoing_first; }),
    ({ u32 outgoing_second = second;
 outgoing_second; }),
    (u8)mode,
    ({ u32 outgoing_extra = captured_extra;
 outgoing_extra; }));
 }
 if (record->bytes[0x26bd]==0) {
  FreeRecord(record);
  record=0;
 }
 return record;
}
