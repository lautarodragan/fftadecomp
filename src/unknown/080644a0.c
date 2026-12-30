typedef unsigned char u8;
typedef unsigned short u16;
struct State { u16 stage,count,queue[0]; };
extern struct State *gState __asm__("gState");
void RemainingCore48_000644A0(void) {
 struct State **cell = &gState;
 struct State *first;
 struct State *state;
 u8 *timer;
 first = *cell;
 timer = (u8 *)first + 81;
 if (*timer != 0) --*timer;
 state = *cell;
 if (((u8 *)state)[81] == 0) state->stage = state->queue[--state->count];
}
