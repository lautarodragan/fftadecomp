#include "ffta/unsigned_types.h"
extern u8 *volatile gEquipmentMenuOwner;

void AdvanceEquipmentPreviewTransitions(void) __asm__("CoreScene34_00073254");
void AdvanceEquipmentPreviewTransitions(void)
{
 u8 *context;
 u8 *initial_context;
 u8 *final_context;
 u8 *first_counter;
 u8 *later_counter;
 register u32 initial_offset __asm__("r2");
 register u32 later_offset __asm__("r3");
 u32 remaining;
 register u8 *volatile *first_slot __asm__("r1")=&gEquipmentMenuOwner;
 register u8 *volatile *owner_slot __asm__("r2");
 initial_context=*first_slot;
 initial_offset=0x984;
 first_counter=initial_context+initial_offset;
 remaining=*first_counter;
 owner_slot=first_slot;
 if(remaining!=0) {
  *first_counter=remaining-1;
  context=*owner_slot;
  {
   u32 field_offset=0x984;
   u32 fresh_counter;
   fresh_counter=*(u8*)(context+field_offset);
   if(fresh_counter!=0) {
    u32 destination_offset=0x978;
    u16 *destination;
    register u32 delta_address __asm__("r0");
    u32 delta_value;
    u32 current_value;
    destination=(u16*)(context+destination_offset);
    field_offset-=8;
    delta_address=(u32)context+field_offset;
    delta_value=*(u16*)delta_address;
    /* The root's last address consumer precedes this destructive H read. */
    current_value=*destination;
    delta_value+=current_value;
    *destination=delta_value;
   } else {
    u32 source_address;
    u32 snapshot_value;
    u32 destination_address;
    field_offset=0x980;
    source_address=(u32)context+field_offset;
    snapshot_value=*(u16*)source_address;
    field_offset-=8;
    destination_address=(u32)context+field_offset;
    *(u16*)destination_address=snapshot_value;
   }
  }
 }
 initial_context=*owner_slot;
 later_offset=0x985;
 later_counter=initial_context+later_offset;
 remaining=*later_counter;
 if(remaining!=0) {
  *later_counter=remaining-1;
  context=*owner_slot;
  {
   u32 field_offset=0x985;
   u32 fresh_counter;
   fresh_counter=*(u8*)(context+field_offset);
   if(fresh_counter!=0) {
    u32 destination_offset=0x97a;
    u16 *destination;
    register u32 delta_address __asm__("r0");
    u32 delta_value;
    u32 current_value;
    destination=(u16*)(context+destination_offset);
    field_offset-=7;
    delta_address=(u32)context+field_offset;
    delta_value=*(u16*)delta_address;
    /* The root's last address consumer precedes this destructive H read. */
    current_value=*destination;
    delta_value+=current_value;
    *destination=delta_value;
   } else {
    u32 source_address;
    u32 snapshot_value;
    u32 destination_address;
    field_offset=0x982;
    source_address=(u32)context+field_offset;
    snapshot_value=*(u16*)source_address;
    field_offset-=8;
    destination_address=(u32)context+field_offset;
    *(u16*)destination_address=snapshot_value;
   }
  }
 }
 initial_context=*owner_slot;
 later_offset=0x98c;
 later_counter=initial_context+later_offset;
 remaining=*later_counter;
 if(remaining!=0) {
  *later_counter=remaining-1;
  context=*owner_slot;
  {
   u32 field_offset=0x98c;
   u32 fresh_counter;
   fresh_counter=*(u8*)(context+field_offset);
   if(fresh_counter!=0) {
    u32 destination_offset=0x994;
    u16 *destination;
    register u32 delta_address __asm__("r0");
    u32 delta_value;
    u32 current_value;
    destination=(u16*)(context+destination_offset);
    field_offset+=6;
    delta_address=(u32)context+field_offset;
    delta_value=*(u16*)delta_address;
    /* The root's last address consumer precedes this destructive H read. */
    current_value=*destination;
    delta_value+=current_value;
    *destination=delta_value;
   } else {
    u32 source_address;
    u32 snapshot_value;
    u32 destination_address;
    field_offset=0x990;
    source_address=(u32)context+field_offset;
    snapshot_value=*(u16*)source_address;
    field_offset+=4;
    destination_address=(u32)context+field_offset;
    *(u16*)destination_address=snapshot_value;
   }
  }
 }
 final_context=*owner_slot;
 {
  u32 source_offset=0x994;
  u32 source_address;
  u32 copied_value;
  u32 destination_offset;
  u32 destination_address;
  u32 third_counter_offset;
  register u32 second_counter_offset __asm__("r1");
  u32 counter_address;
  /* Guard scalar is a distinct C value from its short address working. */
  u32 counter_value;
  source_address=(u32)final_context+source_offset;
  copied_value=*(u16*)source_address;
  destination_offset=0x998;
  destination_address=(u32)final_context+destination_offset;
  *(u16*)destination_address=copied_value;
  third_counter_offset=0x98c;
  counter_address=(u32)final_context+third_counter_offset;
  counter_value=*(u8*)counter_address;
  if(counter_value==0) {
   second_counter_offset=0x985;
   __asm__("" : "+r"(second_counter_offset));
   counter_address=(u32)final_context+second_counter_offset;
   counter_value=*(u8*)counter_address;
   if(counter_value==0) {
    destination_offset-=20;
    counter_address=(u32)final_context+destination_offset;
    counter_value=*(u8*)counter_address;
    if(counter_value==0) {
     third_counter_offset-=28;
     final_context+=third_counter_offset;
     {
      u32 old_flags=*final_context;
      int negative_mask;
      negative_mask=-3;
      /* Actual full signed word is consumed before LOW8 store. */
      negative_mask&=old_flags;
      *final_context=(u8)negative_mask;
     }
    }
   }
  }
 }
}
