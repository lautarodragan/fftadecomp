/* 0x0812B504 DrawNameCaret */
typedef unsigned short u16;
typedef unsigned int u32;
extern const unsigned char SceneSpriteTemplate[];
extern u32 MeasureName(void *);
extern void DrawFrontSprite(const void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
void DrawNameCaret(void *context);
void DrawNameCaret(void *context)
{
    u32 x = (u16)MeasureName(context);
    DrawFrontSprite(SceneSpriteTemplate,x+92,149,0,0,0,0,0,0,0,0);
}
