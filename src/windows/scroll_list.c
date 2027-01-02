/* 0x08017884 ScrollList */
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
extern u32 StepList(void *context,u16 key);
extern void DrawList(void *context,u16 index);

void ScrollList(void *context,u16 key)
{
    u32 result=StepList(context,key);
    if ((s16)result >= 0)
        DrawList(context,(u16)result);
}
