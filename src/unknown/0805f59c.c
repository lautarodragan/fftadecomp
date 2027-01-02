typedef unsigned char u8;
typedef unsigned short u16;
struct MenuPanelContext {void *parent;void *opaque4;void *panels[2];};
extern struct MenuPanelContext *gMenuContext;
extern u8 *GetTaskData(void *);
extern unsigned GetTaskState(void *);
extern void SetTaskState(void *,unsigned);

void SetMenuPanelContinuation(u8 selector,u16 value) {
 u8 *child=0;
 void *handle=0;
 int i;
 for(i=0;i<2;++i) {
  handle=gMenuContext->panels[i];
  if(handle) {child=GetTaskData(handle);if(child[0]==selector) break;}
 }
 if(i!=2) {
  *(u16 *)(child+8)=GetTaskState(handle);
  *(u16 *)(child+10)=value;
  SetTaskState(handle,267);
 }
}
