#define ADDRESS_080D5129 0x080d5129
#define ADDRESS_080D5595 0x080d5595
#define ADDRESS_080D5A61 0x080d5a61

typedef unsigned int u32; typedef unsigned short u16; typedef short s16;
struct Task; typedef void (*Callback)(void);
extern Callback GetTaskCallback(struct Task *);
extern void *GetTaskData(struct Task *);
extern u32 GetTaskState(struct Task *);
u32 IsDefinitionTransitionReady(struct Task *task) __asm__("RemainingBand43_000D63C8");
u32 IsDefinitionTransitionReady(struct Task *task)
{
    Callback callback=GetTaskCallback(task);
    if(callback==(Callback)ADDRESS_080D5129 || callback==(Callback)ADDRESS_080D5595) {
        if(*(s16*)GetTaskData(task)==1) return 1;
    } else if(callback==(Callback)ADDRESS_080D5A61) {
        if((u16)GetTaskState(task)==258) return 1;
    }
    return 0;
}
