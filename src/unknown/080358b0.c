#define ADDRESS_03000E30 0x03000E30
#define ADDRESS_03002810 0x03002810
#define ADDRESS_08950258 0x08950258
#define ADDRESS_089511A4 0x089511A4

typedef unsigned char u8;typedef unsigned int u32;
typedef struct { unsigned char visible:1;unsigned char other:7;u8 bytes[5];u8 style; } SceneChild;
extern void ConfigureSceneDisplay(void*,u32,u32,u32,u32,u32,u32,void*,void*,u32);

void CoreRegion_000358B0(u32 visible) { u8 **root_cell=(u8**)ADDRESS_03002810; u32 zero; u8 *panel_state; u8 *display_base; SceneChild *child;
 child=*(SceneChild**)(*root_cell+4); child->visible=visible; panel_state=*root_cell+0xF3E; zero=0;
 *panel_state=6; display_base=(u8*)ADDRESS_03000E30;
 /* The original loads word4 from the display-context base, not an absolute field address. */
 ConfigureSceneDisplay(*(void**)(display_base+4),0,zero,(*(SceneChild**)(*root_cell+4))->style,240,1,zero,(void*)ADDRESS_08950258,(void*)ADDRESS_089511A4,0xFFA6); }
