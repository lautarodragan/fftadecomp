/* 0x081380A8 DrawSaveScreenBackground */
typedef unsigned int u32;
extern void FillSaveScreenPattern(u32,u32,u32);
void DrawSaveScreenBackground(void);
void DrawSaveScreenBackground(void)
{
    FillSaveScreenPattern(0,0,2);
}
