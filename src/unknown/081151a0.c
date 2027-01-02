/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/081151A0.c
 * Original SHA-256: 8376065f82b874e79b160ba3e605df1df06908bf6b7e30ea648a6c43d7d1f4dd
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/control_flags.h"
typedef struct { s16 current, remaining, error, step, period, distance; } Motion;
typedef struct { u16 delay; s16 x, y; u16 unknown_06; Motion first, second; void *child, *window, *effect, *other; } Payload;
extern const u8 data_0894DC38[], data_088F46CC[], data_083A3980[], data_083A39CE[];
extern struct { u8 unknown_00[0xE2]; u16 color; } data_03003860;
extern void *func_080D3E9C(const void *, void *);
extern void *func_080D3F08(void *);
extern void func_080D3F84(void *, int, int);
extern void func_080D7220(const void *, int, int, int, int, int);
extern void *func_080DAB84(int, s16, s16, void *);
extern u32 func_080035D0(int);
extern void func_080E0608(Motion *, s16, s16, s16);
extern void func_080E064C(Motion *);
extern u8 func_080E0690(Motion *);
extern void func_080DAC40(void *, s16, s16, u16);
extern void func_080DABC4(void *, s16, s16, s16, s16, int);
extern void func_080D9B98(void *);
extern void func_080DADFC(void *);
extern void *func_08147A7C(int, int, int);
extern void *func_081484CC(void *);
extern void *func_080DFD8C(const void *, int, int, int, void *);
extern void func_080DAC80(void *, s16, s16, u16, u16);
extern void *func_080D9B64(void *);
u32 func_081151A0(void *task, u16 *phase, Payload *p)
{
 switch (*phase) {
 case 0: p->delay=10; break;
 case 1: break;
 case 0x100:
  if (--p->delay == 0) {
   p->child=func_080D3E9C(data_0894DC38,task);
   func_080D3F84(p->child,24,255);
   func_080D7220(data_088F46CC,1,3,0,0,0);
   p->window=func_080DAB84(0,0,0,task);
   g_control_flags_03000940.winin_lo=63;
   g_control_flags_03000940.winout_lo=63 & ~func_080035D0(3);
   g_control_flags_03000940.win0h_hi=0;
   g_control_flags_03000940.win0h_lo=0;
   g_control_flags_03000940.win0v_hi=0;
   g_control_flags_03000940.win0v_lo=255;
   g_control_flags_03000940.display |= 0x2000;
   p->x=120; p->y=96;
   func_080E0608(&p->first,8,0,4);
   func_080E0608(&p->second,0,96,16);
   func_080DAC40(p->window,120,96,p->first.current);
   func_080DABC4(p->window,(u16)p->x-(u16)p->first.current,p->y,(u16)p->x-(u16)p->first.current+96,0,0);
   func_080DABC4(p->window,(u16)p->x+(u16)p->first.current,p->y,(u16)p->x+(u16)p->first.current+96,0,1);
   func_080D9B98(p->window);
   data_03003860.color=0x7FFF;
   p->effect=func_08147A7C(0x71,1,8);
   p->other=func_080DFD8C(data_083A3980,1,4,0,task);
   ++*phase;
  }
  break;
 case 0x101:
  func_080E064C(&p->first);
  func_080E064C(&p->second);
  func_080DADFC(p->window);
  func_080DAC40(p->window,120,96,p->first.current);
  func_080DAC40(p->window,p->second.current+120,96-p->second.current,p->first.current);
  func_080DABC4(p->window,(u16)p->x-(u16)p->first.current,p->y,(u16)p->x-(u16)p->first.current-((u16)p->second.current-96),p->second.current,0);
  func_080DABC4(p->window,(u16)p->x+(u16)p->first.current,p->y,(u16)p->x+(u16)p->first.current-((u16)p->second.current-96),p->second.current,1);
  func_080D9B98(p->window);
  if (!func_080E0690(&p->first)) break;
  p->effect=func_081484CC(p->effect);
  if (p->effect) break;
  p->child=func_080D3F08(p->child);
  if (p->child) break;
  ++*phase;
 case 0x102:
  data_03003860.color=0x7FFF;
  func_080E0608(&p->first,0,200,60);
  func_080DADFC(p->window);
  p->child=func_080D3E9C(data_083A39CE,task);
  ++*phase;
  break;
 case 0x103:
  func_080E064C(&p->first);
  func_080DAC80(p->window,120,96,p->first.current,(u16)(p->first.current>>1));
  func_080D9B98(p->window);
  if (func_080E0690(&p->first)) {
   g_control_flags_03000940.display &= 0xDFFF;
   ++*phase;
  }
  break;
 case 0x104:
  p->child=func_080D3F08(p->child);
  if (p->child) break;
  p->window=func_080D9B64(p->window);
  if (!p->window) {
   g_control_flags_03000940.bldcnt_lo=0;
   *phase=2;
  }
  break;
 }
 return 0;
}
