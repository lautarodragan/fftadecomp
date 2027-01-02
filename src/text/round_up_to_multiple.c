/* 0x08013BC0 RoundUpToMultiple */
typedef unsigned short u16;
typedef unsigned int u32;
extern u32 CompilerUnsignedRemainder(u32 value,u32 multiple);

u32 RoundUpToMultiple(u16 value,u16 multiple)
{
 u32 remainder=(u16)CompilerUnsignedRemainder(value,multiple);
 u32 result;
 if (remainder) result=(u16)(value+multiple-remainder);
 else result=value;
 return result;
}
