typedef unsigned char u8;typedef unsigned short u16;typedef short s16;
#define H(p,n) (*(u16 *)((p)+(n)))
extern u8 gTextContext[];
extern void DrawCursorSprite(void*);
void RemainingCore48_00066BC4(u8 *p){if(p[9] && gTextContext[18]!=3){unsigned value=H(p,26)+1;unsigned zero=0;H(p,26)=value;if((s16)value>5){H(p,26)=zero;value=H(p,20)+1;H(p,20)=value;if((s16)value>2)H(p,20)=zero;value=H(p,36)-1;H(p,36)=value;if((s16)value<=-3)H(p,36)=zero;}DrawCursorSprite(p+12);DrawCursorSprite(p+28);}}
