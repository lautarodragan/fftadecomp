/* 0x0812A060 StartSentenceScreen */
typedef unsigned char u8;
typedef unsigned int u32;
extern u32 CreateSceneGroup(void (*callback)(void), u32 bytes, void *event, void *parent);
extern void UpdateSentenceScreen(void);
void StartSentenceScreen(u8 *context);
void StartSentenceScreen(u8 *context)
{
    u32 event[7];
    context[6] = 0;
    event[1] = (u32)context;
    CreateSceneGroup(UpdateSentenceScreen, 984, event, 0);
}
