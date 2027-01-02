/* 0x081369EC SlowTitleFade */
typedef unsigned char u8;
extern void SetPaletteFadeHalfSpeed(void *transition,u8 enabled,u8 secondary);
extern void FreePaletteEffectWhenDone(void *transition);
void ActivateMenuPaletteTransition(void *transition)
{
 SetPaletteFadeHalfSpeed(transition,1,0);
 SetPaletteFadeHalfSpeed(transition,1,1);
 FreePaletteEffectWhenDone(transition);
}
asm(".global SlowTitleFade\n.thumb_set SlowTitleFade,ActivateMenuPaletteTransition\n\n");
