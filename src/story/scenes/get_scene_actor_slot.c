/* 0x08121C70 GetSceneActorSlot */
extern unsigned char *gStoryScene;

unsigned char *GetSceneActorSlot(unsigned char index)
{
    unsigned char *base=gStoryScene;
    unsigned char *result;
    if (base)
        result=base+1240+((unsigned)index<<3);
    else
        result=0;
    return result;
}
