/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813D6A0.c
 * Original SHA-256: 72ef33b056dc05b0c75cfe69e1e22058f581a91edc3125316b100034b6d275bd
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/control_flags.h"
typedef struct { unsigned char unknown_0[0x8fd8]; unsigned phase; unsigned char unknown_8fdc[0x94bc-0x8fdc]; unsigned short position; unsigned int a:1,b:1,c:1,d:1,e:1,f:1,unknown:2; } State;
extern State *data_0200F3B0;
extern unsigned char data_083A8F60[],data_083A8F7A[],data_083A8F9A[];
extern void func_0813EDA0(int,void *,int,int,int);
extern void func_0813DE38(int,void *,int,int,int,int,int,int);
extern void func_08000D90(int);
extern void func_0813ED14(int,int,int,int,int,int);
extern void func_08001F34(void *,int,int,int,int,int,int,int,int,int,int);
#define FLAGS (*data_0200F3B0)
#define POSITION (data_0200F3B0->position)
int func_0813D6A0(unsigned char *state, int unused, unsigned *elapsed, unsigned *timer)
{
 switch (*state) {
 case 0:
  *elapsed=0; *timer=0;
  POSITION=0x3600;
  FLAGS.a=FLAGS.b=0;
  FLAGS.d=FLAGS.e=0;
  FLAGS.c=0; FLAGS.f=0;
  *state=1; break;
 case 1:
  FLAGS.a=1; FLAGS.d=1;
  func_0813EDA0(3,(unsigned char *)data_0200F3B0+0x937c,POSITION>>8,g_control_flags_03000940.display|0x400,g_control_flags_03000940.display);
  func_0813DE38(0,(unsigned char *)data_0200F3B0+0x923c,POSITION>>8,(unsigned char)((POSITION+0xa00)>>8),13,10,0,16);
  if (POSITION>0x5000) {
   if (++*timer>0) { *timer=0; POSITION=0x5000; *state=2; }
  } else POSITION+=0x80;
  break;
 case 2:
  FLAGS.b=1; FLAGS.e=1;
  func_0813EDA0(3,(unsigned char *)data_0200F3B0+0x937c,POSITION>>8,g_control_flags_03000940.display|0x400,g_control_flags_03000940.display);
  func_0813DE38(0,(unsigned char *)data_0200F3B0+0x923c,POSITION>>8,(unsigned char)((POSITION+0xa00)>>8),13,10,0,16);
  if (POSITION>0x6800) {
   if (++*timer>0) { *timer=0; POSITION=0x6800; func_08000D90(0); g_control_flags_03000940.bldalpha_lo=13; g_control_flags_03000940.bldalpha_hi=10; *state=4; }
  } else POSITION+=0x80;
  break;
 case 4:
  if (++*timer>80) { *state=5; *timer=0; func_08000D90(3); } break;
 case 5:
  func_0813ED14(30,(unsigned short)*timer,13,10,0,16);
  if (++*timer>30) { FLAGS.a=FLAGS.b=0; FLAGS.d=FLAGS.e=0; *state=6; *timer=0; } break;
 case 6:
  if (data_0200F3B0->phase==420) { *state=7; FLAGS.c=1; FLAGS.f=1; } break;
 case 7:
  func_0813ED14(30,(unsigned short)*timer,0,16,13,10);
  if (++*timer>30) { g_control_flags_03000940.display|=0x400; g_control_flags_03000940.bldcnt_lo|=4; *state=8; *timer=0; } break;
 case 8:
  if (++*timer>140) { g_control_flags_03000940.display&=0xfbff; *timer=0; *state=9; } break;
 case 9:
  func_0813ED14(30,(unsigned short)*timer,13,10,0,16);
  if (++*timer>30) { *state=255; *timer=0; } break;
 case 255: return 0;
 }
 if (FLAGS.a == 1) func_08001F34(data_083A8F60,32,64,FLAGS.d,0,0,0,0,0,0,0);
 if (FLAGS.b == 1) func_08001F34(data_083A8F7A,64,88,FLAGS.e,0,0,0,0,0,0,0);
 if (FLAGS.c == 1) func_08001F34(data_083A8F9A,40,64,FLAGS.f,0,0,0,0,0,0,0);
 ++*elapsed;
 return 1;
}
