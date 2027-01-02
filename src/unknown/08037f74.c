typedef unsigned char u8;
typedef unsigned int u32;
extern void InitializeListCursor(void *,void *,void *,u8);
extern void InitializeScrollArrows(void *,void *,void *,u8);
void BindInputRequests(u8 *control,void *first,void *second,u8 firstFlags,u8 secondFlags) asm("CoreRegion_00037F74");
void BindInputRequests(u8 *control,void *first,void *second,u8 firstFlags,u8 secondFlags) {
 void *data=control+44;
 InitializeListCursor(control+76,data,first,(u8)firstFlags);
 InitializeScrollArrows(control+96,data,second,(u8)secondFlags);
}
