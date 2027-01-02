/* 0x0812A440 DrawNameEntry */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
extern const u8 SceneBackground[];
extern const u8 SceneOverlayA[];
extern const u8 SceneOverlayB[];
extern const u8 SceneOverlayC[];
extern const u8 SceneMarker[];
extern const u8 SceneMarkerPositions[];
extern void DrawSprite(const void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void DrawFrontSprite(const void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void DrawName(u8 *,u32,u32);
void DrawNameEntry(u8 *context);
void DrawNameEntry(u8 *context)
{
    DrawSprite(SceneBackground,80,128,0,0,0,0,0,0,0,0);
    DrawName(context,92,136);
    DrawSprite(*(void **)(context+664),240,154,0,0,1,0,0,576,0,0);
    DrawSprite(SceneOverlayA,192,16,0,0,0,0,0,0,0,0);
    DrawSprite(SceneOverlayB,192,32,0,0,0,0,0,0,0,0);
    DrawFrontSprite(SceneOverlayC,192,48,0,0,0,0,0,0,0,0);
    DrawSprite(SceneMarker,SceneMarkerPositions[*(s8 *)(context+758)],8,0,0,0,0,0,0,0,0);
}
