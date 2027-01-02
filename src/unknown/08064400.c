typedef unsigned char u8;
typedef unsigned short u16;
struct ChoiceState { u16 state, count, stack[0]; };
extern struct ChoiceState *gChoiceContext;
extern unsigned int UpdateDialog(void);
extern void ReleaseChoiceResource(void *);

void WaitMultiplayerChoiceMessage(void)
{
    void *resource;
    struct ChoiceState *state;
    if ((u16)UpdateDialog()==0) return;
    resource=*(void **)((u8 *)gChoiceContext+2180);
    if (resource) {
        ReleaseChoiceResource(resource);
        *(void **)((u8 *)gChoiceContext+2180)=0;
    }
    state=gChoiceContext;
    state->state=state->stack[--state->count];
}
