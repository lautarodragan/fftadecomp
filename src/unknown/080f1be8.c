/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080F1BE8.c
 * Original SHA-256: eecc11db731b45be6de53f7f98640b2483e24ed22b1f7b141fda5dcca4a787b3
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
/* Target (514 bytes). */
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

typedef struct { u16 phase; u16 unknown_02; void *payload; } Message;
typedef struct { u16 value; u8 unknown_02[10]; } Transition;
typedef struct {
 s16 x, y;
 u8 timer; u8 unknown_05[3];
 u32 unknown_08;
 void *main_object, *object, *first, *second;
 Transition transition;
 void *effect, *payload, *extra;
} State;
extern const u8 data_0839A544[], data_0894DB7C[], data_0894B268[], data_089492DC[], data_0839A594[];
extern void *func_080D6098(int,int,int,int,int,void*,const void*,void*);
extern void *func_080D3E9C(const void*,void*);
extern void *func_080DAB84(int,int,int,void*);
extern void func_080D9BA8(void *, u8);
extern void *func_080D4704(const void*,void*);
extern void *func_080DFD8C(const void*,int,int,int,void*);
extern void func_080E0608(Transition*,int,int,int);
extern void func_080E064C(Transition*);
extern void func_080DADFC(void*);
extern void func_080DAC40(void*,int,int,int);
extern u8 func_080E0690(Transition*);
extern void func_080D3F84(void*,int,int);
extern void *func_080D9B64(void*);
extern void *func_080D3F08(void*);
extern void *func_080D4774(void*);
extern void *func_080D6134(void*);
int func_080F1BE8(void *context, Message *message, State *state)
{
 switch(message->phase) {
 case 0:
  state->payload=message->payload;
  state->x=120; state->y=56;
  break;
 case 1: break;
 case 256:
  state->main_object=func_080D6098(state->x,state->y,0,1,1,&state->unknown_08,data_0839A544,context);
  state->object=func_080D3E9C(data_0894DB7C,context);
  state->effect=func_080DAB84(0,0,255,context);
  func_080D9BA8(state->effect,1);
  g_control_flags_03000940.bldy_lo=0;
  g_control_flags_03000940.winin_lo=63;
  g_control_flags_03000940.winout_lo=31;
  g_control_flags_03000940.win0h_hi=0;
  g_control_flags_03000940.win0h_lo=255;
  g_control_flags_03000940.win0v_hi=0;
  g_control_flags_03000940.win0v_lo=255;
  g_control_flags_03000940.display |= 0x2000;
  state->first=func_080D4704(data_0894B268,context);
  state->second=func_080D4704(data_089492DC,context);
  state->extra=func_080DFD8C(data_0839A594,1,4,0,context);
  state->timer=20;
  message->phase++;
  break;
 case 257:
  if (--state->timer==0) {
   func_080E0608(&state->transition,188,11,40);
   message->phase++;
  }
  break;
 case 258:
  func_080E064C(&state->transition);
  func_080DADFC(state->effect);
  func_080DAC40(state->effect,120,16,state->transition.value);
  if(func_080E0690(&state->transition)) {
   func_080D3F84(state->object,47,255);
   state->timer=40;
   message->phase++;
  }
  break;
 case 259:
  if(--state->timer==0) {
   g_control_flags_03000940.bldcnt_lo=0;
   g_control_flags_03000940.display &= 0xdfff;
   message->phase++;
  }
  break;
 case 260:
  if((state->effect=func_080D9B64(state->effect))) break;
  if((state->object=func_080D3F08(state->object))) break;
  if((state->first=func_080D4774(state->first))) break;
  if((state->second=func_080D4774(state->second))) break;
  if((state->main_object=func_080D6134(state->main_object))) break;
  message->phase=2;
  break;
 }
 return 0;
}
