/* 0x0812C510 StartEndOfGame */
typedef unsigned char u8;
typedef unsigned int u32;
extern u32 AddSceneTask(void (*callback)(void), u32 bytes, void *event, void *parent);
extern void UpdateEndOfGame(void);
void StartEndOfGame(u8 *context);
void StartEndOfGame(u8 *context)
{
    u32 event[7];
    context[6] = 0;
    event[1] = (u32)context;
    AddSceneTask(UpdateEndOfGame, 92, event, 0);
}
