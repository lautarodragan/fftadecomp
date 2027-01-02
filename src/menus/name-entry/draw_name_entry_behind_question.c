/* 0x0812A52C DrawNameEntryBehindQuestion */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
extern const u8 SceneBackground[];
extern const u8 SceneMarker[];
extern const u8 SceneMarkerPositions[];
extern void DrawSprite(const void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void DrawFrontSprite(const void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void DrawName(u8 *,u32,u32);
void DrawNameEntryBehindQuestion(u8 *context);
void DrawNameEntryBehindQuestion(u8 *context)
{
    DrawSprite(SceneBackground,80,128,0,0,0,0,0,0,0,0);
    DrawName(context,92,136);
    DrawFrontSprite(*(void **)(context+664),240,154,0,0,1,0,0,576,0,0);
    DrawSprite(SceneMarker,SceneMarkerPositions[*(s8 *)(context+758)],8,0,0,0,0,0,0,0,0);
}
