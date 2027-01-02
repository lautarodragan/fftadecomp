typedef unsigned char u8;
typedef unsigned int u32;
extern u32 IsVBlankJobDone(u32);
extern void FreeTaskMemory(void *);
u32 ReleaseFinishedMenuResources(u8 *menu)
{
 if((u8)IsVBlankJobDone(menu[9])!=0){
  void **resource=(void **)(menu+148);
  if(*resource!=0){
   FreeTaskMemory(*resource);
   *resource=0;
  }
  menu+=144;
  if(*(void **)menu!=0){
   FreeTaskMemory(*(void **)menu);
   *(void **)menu=0;
  }
  return 1;
 }
 return 0;
}
