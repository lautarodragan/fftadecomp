typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
struct EntryView {u8 observed_prefix[0x424];void *entries[0];};
struct MenuMessage {u16 code;u8 uninitialized_payload[26];};
extern u8 *GetTaskData(void *);
extern unsigned GetListIndex(void *,int);
extern void UpdateModeFourChild(void *);
extern void SendTaskEvent(void *,struct MenuMessage *);

void UpdateMenuChildSelection(u8 *context) {
 struct MenuMessage message;
 if(context[8]==4) {
  u8 *child=GetTaskData(*(void **)(context+16));
  if(child[9]&1) UpdateModeFourChild(child);
 } else {
  struct EntryView *owner=*(struct EntryView **)context;
  unsigned index=(u16)GetListIndex(context+80,(s8)context[129]);
  void *entry=owner->entries[index];
  u8 *child=GetTaskData(*(void **)(context+16));
  *(void **)(child+0x108c)=entry;
  message.code=258;
  SendTaskEvent(*(void **)(context+16),&message);
 }
}
