#include "ffta/unsigned_types.h"
struct Task;
struct Request {void *actor;u8 mode,selector;u16 value,extra,delay;};
struct Event {u16 state;u8 unused2[2];struct Request *request;u8 unused8[20];};
extern struct Task *CreateTask(const void*,u32,struct Event*,struct Task*);
extern const u8 gActorRequestEntry[];
struct Task *CreateActorRequest(void*,u8,u16,u16,struct Task*) __asm__("RemainingBand43_000DE074");
static inline struct Task* CreateActorRequestBody(void * actor, u8 mode, u16 value, u16 delay, struct Task * parent)
{
    struct Startup {struct Request request;struct Event event;} startup;
    startup.request.actor=actor;
    startup.request.mode=mode;
    startup.request.selector=255;
    startup.request.value=value;
    startup.request.extra=0;
    startup.request.delay=delay;
    startup.event.request=&startup.request;
    {
        const void *callback=gActorRequestEntry;
        u32 payload_size=12;
        struct Event *event=&startup.event;
        return CreateTask(callback,payload_size,event,parent);
    }
}

struct Task *CreateActorRequest(void *actor,u8 mode,u16 value,u16 delay,struct Task *parent)
{
    return CreateActorRequestBody(actor, mode, value, delay, parent);
}
