/* 0x0812C4E4 StartScenePicture */
typedef unsigned char u8;
typedef unsigned int u32;
extern u32 AddSceneTask(void (*callback)(void), u32 bytes, void *event, void *parent);
extern void UpdateScenePicture(void);
void StartScenePicture(u8 *context, const u8 *command);
void StartScenePicture(u8 *context, const u8 *command)
{
    u32 event[7];
    if (command[8])
        context[6] = 0;
    event[1] = (u32)context;
    event[2] = (u32)command;
    AddSceneTask(UpdateScenePicture, 264, event, 0);
}
