typedef unsigned char u8;
extern unsigned IsVBlankJobDone(unsigned);
extern void FreeTaskMemory(void *);

unsigned TryReleaseMenuChildren(u8 *context) {
 if((u8)IsVBlankJobDone(context[9])) {
  void **second=(void **)(context+156);
  if(*second) {FreeTaskMemory(*second);*second=0;}
  {
   void **first=(void **)(context+152);
   if(*first) {FreeTaskMemory(*first);*first=0;}
  }
  return 1;
 }
 return 0;
}
