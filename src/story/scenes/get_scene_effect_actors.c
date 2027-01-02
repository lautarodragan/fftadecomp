/* 0x08121DF8 GetSceneEffectActors */
typedef unsigned char u8;
extern u8 *gStoryScene;
/* Actual scene task context: caller initializes52B at this address. */
void *GetSceneEffectActors(void)
{
 return gStoryScene+0x8A0;
}
