typedef unsigned int u32;
typedef int s32;
typedef signed short s16;
struct EffectRuleContext;
s32 CalculateEffectBase(struct EffectRuleContext *) __asm__("RetailCall_0813189c");
u32 NextRandom(void);
s32 DivideEffectSigned(s32 dividend, s32 divisor) __asm__("RetailCall_081426b8");
s32 __modsi3(s32 dividend, s32 divisor);
