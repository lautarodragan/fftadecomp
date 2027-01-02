typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef struct Node Node;
typedef struct Init {void *actor;unsigned fields[4];} Init;
typedef struct Event {u16 state,unknown2;const Init *data;unsigned unknown8[3];u16 mode,layer;} Event;
typedef struct Work {s16 x,y;u8 layer,mode;u16 unknown6;Node *child,*script,*scripts[2];Init data;} Work;
extern void (*const gCopyBytes)(void *,const void *,unsigned);
extern Node *CreateTask(void *,unsigned,const void *,void *);
extern void ChildCallback(void);
extern Node *PollTask(Node *);
extern void *memcpy(void *,const void *,unsigned);
extern unsigned GetMapBaseBits(unsigned),GetTileBaseBits(const void *);
extern void SetBackgroundControl(u16,u8);
extern unsigned GetBackgroundDisplayBit(u8);
extern u16 gDisplayRegisters;
extern void ProjectActor(void *,s16 *,s16 *);
extern void ResolveOffsets(void *,s16,s16,s16 *,s16 *);
extern void SetBackgroundScrollX(s16,u8),SetBackgroundScrollY(s16,u8);
extern Node *CreateScript(const void *,void *);
extern Node *CreateChildScript(const void *,void *);
extern void ConfigureScript(Node *,u8,u8);
extern unsigned PollScripts(Node **,unsigned);
extern Node *PollScript(Node *);
extern void SetActorMode(void *,u8);
extern const u8 LayerModes[4],ScriptResource[],ScriptA[],ScriptB[];
extern const u16 ModeControl[4];
unsigned ProcessActorEffectDisplay(void *parent,Event *event,Work *work)
{
    unsigned init[7];
    u8 layer_modes[4];
    u16 mode_control[4];
    s16 x,y;
    switch(event->state) {
    case 0:
        gCopyBytes(&work->data,event->data,20);
        work->mode=event->mode;
        work->layer=event->layer;
        break;
    case 256:
        init[1]=(unsigned)&work->data;
        work->child=CreateTask(ChildCallback,4376,init,parent);
        event->state++;
        break;
    case 257:
        {
            u16 control;
            unsigned mask;
            Node *script;
            memcpy(layer_modes,LayerModes,4);
            memcpy(mode_control,ModeControl,8);
            work->child=PollTask(work->child);
            if(work->child!=0) break;
            control=GetMapBaseBits(work->data.fields[3])|GetTileBaseBits((void *)0x06008000)|mode_control[work->mode];
            SetBackgroundControl(control,work->layer);
            mask=GetBackgroundDisplayBit(work->layer);
            {
                unsigned shadow=gDisplayRegisters|mask;
                gDisplayRegisters=shadow;
            }
            ProjectActor(work->data.actor,&work->x,&work->y);
            ResolveOffsets(work->data.actor,work->x,work->y,&x,&y);
            SetBackgroundScrollX(x,work->layer);
            SetBackgroundScrollY(y,work->layer);
            script=CreateScript(ScriptResource,parent);
            work->script=script;
            ConfigureScript(script,layer_modes[work->layer],63);
            work->scripts[0]=CreateChildScript(ScriptA,parent);
            work->scripts[1]=CreateChildScript(ScriptB,parent);
            event->state++;
        }
        break;
    case 258:
        if((u8)PollScripts(work->scripts,2)!=0) {
            work->script=PollScript(work->script);
            if(work->script==0) {
                SetActorMode(work->data.actor,0);
                event->state=2;
            }
        }
        break;
    case 1:
    default:break;
    }
    return 0;
}
