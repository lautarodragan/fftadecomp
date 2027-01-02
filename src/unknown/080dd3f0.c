typedef unsigned char u8;
typedef unsigned int u32;
extern u32 *AllocateForAnimation(unsigned);
extern void FreeForAnimation(void *);
extern void *GetActorRecordRegistry(void);
extern unsigned CaptureActorRecordAddresses(void *,u32 *);
unsigned CopyBattleRegistryRecords(u32 *output) {
 u32 *temporary=AllocateForAnimation(96);
 u8 count=CaptureActorRecordAddresses(GetActorRecordRegistry(),temporary);
 u8 index;
 for(index=0;index<count;index++) output[index]=temporary[index];
 FreeForAnimation(temporary);
 return count;
}
