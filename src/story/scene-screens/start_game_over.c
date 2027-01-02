/* 0x0812640C StartGameOver */
typedef unsigned char u8;
typedef unsigned int u32;
extern u32 AddSceneTask(void (*callback)(void), u32 bytes, void *event, void *parent);
extern void UpdateGameOver(void);
void StartGameOver(u8 *context, const u8 *command);
void StartGameOver(u8 *context, const u8 *command)
{
    u32 event[7];
    context[6] = 0;
    event[1] = (u32)context;
    AddSceneTask(UpdateGameOver, 180, event, *(void **)(context + 8));
}
