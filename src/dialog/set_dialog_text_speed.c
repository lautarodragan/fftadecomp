/* 0x080133B0 SetDialogTextSpeed */
typedef unsigned char u8;
typedef unsigned short u16;
struct ProgressState {u8 observed0[22];u16 limit;u16 value;u8 observed26[14];u8 complete;};
extern struct ProgressState *gDialog;
extern u8 gSaveData[];

void SetDialogTextSpeed(u16 limit) {
 struct ProgressState *state=gDialog;
 state->limit=limit?limit:1;
 if((gSaveData[0x2fc0]&24)==8) state->limit=4096;
 state=gDialog;
 if(state->limit==4096) {state->value=32768;state->complete=1;}
}
