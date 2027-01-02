/* 0x08011138 SetSpriteOamPriority */
typedef unsigned char u8;
typedef unsigned int u32;
struct ResourceOption { u8 unknown0[42]; u8 option; };
void SetSpriteOamPriority(struct ResourceOption *resource,u32 option)
{
    resource->option=option;
}
