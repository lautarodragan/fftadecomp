/* 0x080161D4 DrawText */
typedef unsigned char u8;
typedef unsigned int u32;
extern void DrawTextBlock(u32,u32,u32,u8,u8,u8,u8,const void *,u32);
extern const u8 NativeTextFontPreset[];
void DrawText(u32,u32,u32,u8,u8,u8,u8);
void DrawText(u32 argument0, u32 argument1, u32 argument2,
                                   u8 argument3, u8 argument4, u8 argument5, u8 argument6)
{
    DrawTextBlock(argument0, argument1, argument2,
                             argument3, argument4, argument5, argument6,
                             NativeTextFontPreset, 2048);
}
