typedef unsigned short u16;
struct State { u16 stage; u16 count; u16 queue[0]; };
extern struct State *gState __asm__("gState");
extern void ContinueDialog(void);
void RemainingCore48_0006447C(void) {
 struct State *state;
 ContinueDialog();
 state = gState;
 state->stage = state->queue[--state->count];
}
