typedef unsigned char u8;
typedef unsigned short u16;
struct PanelDescriptor {u8 a,b,c,capacity;u16 count,value6;u8 value8;u8 observed9[7];};
typedef void (*CopyFunction)(void *,const void *,unsigned);
extern CopyFunction gDescriptorCopy;
extern struct PanelDescriptor gPanelTemplates[];
extern u8 gPanelDimensions[];
extern u8 *gPanelRoot;
extern void InvokeDescriptorCopy(void *,const void *,unsigned,CopyFunction);
extern unsigned QueryPanelStorage(void *);
extern void *AllocatePanelStorage(unsigned);
extern void CreateDescriptorPanel(void *,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
extern void PopulateDescriptorPanel(void *,void *,void *);
extern void SetDescriptorPanelMode(void *,unsigned);
extern unsigned RegisterDescriptorCallback(void (*)(void),void *);
extern void DescriptorPanelCallback(void);

void InitializeMenuPanelDescriptor(u8 *context) {
 CopyFunction *copy=&gDescriptorCopy;
 struct PanelDescriptor *target=(struct PanelDescriptor *)(context+132);
 struct PanelDescriptor *descriptor;

 InvokeDescriptorCopy(target,&gPanelTemplates[context[0]],16,*copy);
 descriptor=target;
 switch(context[0]) {
 case 3:case 7: {
  descriptor->count=gPanelRoot[27];
  if(descriptor->count<descriptor->capacity) descriptor->capacity=descriptor->count;
  if(descriptor->count<=6) descriptor->b=gPanelDimensions[descriptor->count];
  break;
 }
 case 2: {
  descriptor->count=gPanelRoot[27];
  if(descriptor->count<descriptor->capacity) descriptor->capacity=descriptor->count;
  if(descriptor->count<=8) descriptor->b=gPanelDimensions[descriptor->count-1];
  break;
 }
 case 4: {
  descriptor->count=gPanelRoot[27];
  if(descriptor->count<descriptor->capacity) descriptor->capacity=descriptor->count;
  break;
 }
 case 6: {
  descriptor->count=gPanelRoot[27]-2;
  if(descriptor->count<descriptor->capacity) descriptor->capacity=descriptor->count;
  if(descriptor->count<=6) descriptor->b=gPanelDimensions[descriptor->count+1]*2+4;
  break;
 }
 case 5:break;
 }
 *(void **)(context+148)=AllocatePanelStorage((u16)QueryPanelStorage(descriptor));
 CreateDescriptorPanel(context+16,descriptor->a,descriptor->b,descriptor->c,descriptor->capacity,descriptor->value6,5,1,12);
 PopulateDescriptorPanel(descriptor,context+16,gPanelRoot+984);
 SetDescriptorPanelMode(context+16,descriptor->value8);
 context[7]=RegisterDescriptorCallback(DescriptorPanelCallback,context);
}
