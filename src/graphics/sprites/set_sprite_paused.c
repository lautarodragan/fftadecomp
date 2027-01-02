/* 0x080112A4 SetSpritePaused */
typedef unsigned char u8;
typedef unsigned short u16;
struct Resource {u8 before[20];u16 flags;};
void SetSpritePaused(struct Resource *resource,u8 enabled)
{
 if(enabled) resource->flags |= 0x1000;
 else resource->flags &= 0xefff;
}
