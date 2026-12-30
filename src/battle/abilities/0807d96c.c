/* Original category-specific unit ability row and ID mapping producer. */
typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
struct Unit {u8 pad0[6],kind,pad7[46],assigned53;};
struct Context {u8 pad0[0x1131],category,count,pad1133,mapping[0x1BE4-0x1134],snapshot[264],pad1cec[32];struct Unit *unit;};
struct Row {u16 index,status,pad4[2];const void *name;u16 description;u8 ability,pad15[5];};
struct List {u32 count;const void *layout;u8 pad8[4],left,top,width,height;u16 tile;u8 zero18,pad19;u16 zero20;u8 spacing,zero23;struct Row *rows;u8 pad28[532];struct Row storage[256];};
struct PackedAbility {u8 name_low,name_high,description_low,description_high;};
struct Ability {u16 name,description;u8 tail[4];};
extern struct Context *gContext;extern const void *gTexts[];extern const struct PackedAbility gPacked[];extern const struct Ability *gAbilityBanks[];
extern void *CopySnapshot(void*,const void*,u32);extern u8 CollectPrimary(struct Unit*,u8*),CollectCategory(struct Unit*,u8*,u8);extern u32 AbilityStatus(u32,u8);









extern const u8 gLayout[];


u32 CoreScene34_0007D96C(int category_input,u8 unused,struct List *list)
{
 int category=category_input;
 register struct List *saved_list __asm__("r9")=list;
 struct Context **initial_cell;
 u8 choices[256];struct Row *initial_rows;int count,index;u8 ability;int length;const struct Ability *bank;const struct PackedAbility *packed;u8 low;
 __asm__("" : "+r"(category) : "r"(saved_list));
 list->layout=gLayout;list->left=0;list->top=0;list->width=14;list->height=13;
 {
 register u32 header_zero __asm__("r2")=0;
 u32 header_tile=553;
 register struct List *header __asm__("r3");
 header=saved_list;
 header->tile=(u16)header_tile;header->zero18=(u8)header_zero;
 header->zero20=0;header->spacing=16;header->zero23=(u8)header_zero;
 initial_rows=saved_list->storage;header->rows=initial_rows;
 }
 initial_cell=&gContext;
 (*initial_cell)->category=category;count=0;
 {struct Row *first_row=saved_list->storage;
 first_row->description=0;}
 {struct Context *snapshot_context=*initial_cell;
 register u32 snapshot_offset __asm__("r3")=0x1BE4;
 /* D9C2's R3 displacement feeds the actual snapshot destination before
  * R2 is defined as the copy's byte count. It does not cross the call. */
 __asm__("" : "+r"(snapshot_offset));
 CopySnapshot((u8 *)snapshot_context+snapshot_offset,snapshot_context->unit,264);}
 if(category==1) {
  length=CollectPrimary((*initial_cell)->unit,choices);
  index=0;
  if(count<length) {
   struct Row *rows=initial_rows;
   do {
   u32 status;
   ability=choices[index];
   {struct Context **unit_cell=&gContext;
   if((*unit_cell)->unit->assigned53==ability) status=0;
   else {u32 selected=ability;
   __asm__("" : "+r"(selected));
   {register u32 category_work __asm__("r3")=(u32)category;
   /* Original DA2E defines the full-word category in R3 before its LOW8
    * conversion into argument R1; selected already holds the R0 input. */
   __asm__("" : "+r"(category_work));
   status=AbilityStatus(selected,(u8)category_work);}}}
   rows->status=status;
   rows->index=count;
   {const struct PackedAbility *packed_base=gPacked;
   /* DA3C loads the real table base before DA3E scales this ability. */
   /* GBA ROM row address: scaled byte offset first, then actual base. */
   packed=(const struct PackedAbility *)
       ((u32)ability*sizeof(struct PackedAbility)+(u32)packed_base);
   low=packed->name_low;
   rows->name=gTexts[(packed->name_high<<8)|low];
   low=packed->description_low;rows->description=(packed->description_high<<8)|low;}
   rows->ability=ability;{struct Context **mapping_cell=&gContext;
   struct Context *mapping_context;
   register u32 mapping_offset __asm__("r3");
   mapping_context=*mapping_cell;
   mapping_offset=0x1134;
   /* DA64's displacement is live only until the actual mapping address. */
   __asm__("" : "+r"(mapping_offset));
   ((u8 *)mapping_context+mapping_offset)[count]=ability;}
   ++rows;++count;++index;
   } while(index<length);
  }
 }
 else if(({
  int category_test=category;
  /* DA88's initialized full-word copy dies at the following CMP 2. */
  category_test;
 })==2) {
  const struct Ability **bank_table=gAbilityBanks;
  struct Unit *unit;
  /* Original D A8E / D B0E / D B8A materialize the real bank table
   * before loading the selected live unit and its kind. */
  unit=(*initial_cell)->unit;
  bank=bank_table[unit->kind];
  length=CollectCategory(unit,choices,2);
  index=0;
  if(count<length) {
   register const void **text_input __asm__("r1")=gTexts;
   const void **texts;
   struct Row *rows;
   /* Guard-owned literal producer hands the same real base to SL. */
   __asm__("" : "+r"(text_input));
   texts=text_input;
   rows=saved_list->storage;
   do {
   {register u8 *choice_base __asm__("r2")=choices;
   register u8 *choice_slot __asm__("r0");
   /* The base dies at ADD; the real R0 byte address dies at LDRB. */
   __asm__("" : "+r"(choice_base));
   choice_slot=choice_base+index;
   ability=*choice_slot;}
   {const struct Ability *entry=(const struct Ability *)
       ((u32)ability*sizeof(struct Ability)+(u32)bank);
   const void *name=texts[entry->name];
   rows->index=count;rows->status=1;rows->name=name;
   rows->description=entry->description;rows->ability=ability;}
   {register struct Context **mapping_cell __asm__("r0")=&gContext;
   (*mapping_cell)->mapping[count]=ability;}++rows;++count;++index;
   } while(index<length);
  }
 }
 else if(category==3) {
  const struct Ability **bank_table=gAbilityBanks;
  struct Unit *unit;
  /* Original D A8E / D B0E / D B8A materialize the real bank table
   * before loading the selected live unit and its kind. */
  unit=(*initial_cell)->unit;
  bank=bank_table[unit->kind];
  length=CollectCategory(unit,choices,3);
  index=0;
  if(count<length) {
   register const void **text_input __asm__("r3")=gTexts;
   const void **texts;
   struct Row *rows;
   /* Guard-owned literal producer hands the same real base to SL. */
   __asm__("" : "+r"(text_input));
   texts=text_input;
   rows=saved_list->storage;
   do {
   ability=choices[index];
   {const struct Ability *entry=(const struct Ability *)
       ((u32)ability*sizeof(struct Ability)+(u32)bank);
   const void *name=texts[entry->name];
   rows->index=count;rows->status=1;rows->name=name;
   rows->description=entry->description;rows->ability=ability;}
   {register struct Context **mapping_cell __asm__("r0")=&gContext;
   __asm__("" : "+r"(mapping_cell));
   (*mapping_cell)->mapping[count]=ability;}++rows;++count;++index;
   } while(index<length);
  }
 }
 else if(({
  register int category_test __asm__("r3")=category;
  /* DB84's real full-word copy is consumed immediately by CMP 5. */
  __asm__("" : "+r"(category_test));
  category_test;
 })==5) {
  const struct Ability **bank_table=gAbilityBanks;
  struct Unit *unit;
  /* Original D A8E / D B0E / D B8A materialize the real bank table
   * before loading the selected live unit and its kind. */
  unit=(*initial_cell)->unit;
  bank=bank_table[unit->kind];
  length=CollectCategory(unit,choices,5);
  index=0;
  if(count<length) {
   const void **texts=gTexts;
   register struct Context **retained_cell __asm__("r10");
   struct Row *rows;
   retained_cell=initial_cell;
   rows=saved_list->storage;
   do {
   {register u8 *choice_base __asm__("r1")=choices;
   register u8 *choice_slot __asm__("r0");
   /* The base dies at ADD; the real R0 byte address dies at LDRB. */
   __asm__("" : "+r"(choice_base));
   choice_slot=choice_base+index;
   ability=*choice_slot;}
   {const struct Ability *entry=(const struct Ability *)
       ((u32)ability*sizeof(struct Ability)+(u32)bank);
   const void *name=texts[entry->name];
   rows->index=count;
   {u32 status=1;
   rows->status=status;}
   rows->name=name;
   rows->description=entry->description;rows->ability=ability;}
   {register struct Context **mapping_cell __asm__("r2")=retained_cell;
   (*mapping_cell)->mapping[count]=ability;}++rows;++count;++index;
   } while(index<length);
  }
 }
 {register struct List *writeback_list __asm__("r2")=saved_list;
 /* DBF0 hands the retained list to the actual count-store pointer. */
 writeback_list->count=count;}
 {struct Context *published_context=gContext;
 register u32 count_offset __asm__("r3")=0x1132;
 /* DBF8's real displacement feeds the final byte count publication. */
 __asm__("" : "+r"(count_offset));
 *((u8 *)published_context+count_offset)=(u8)count;}
 return count;
}
