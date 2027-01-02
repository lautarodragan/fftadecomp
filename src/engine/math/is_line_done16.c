/* 0x08007894 IsLineDone16 */
typedef signed short s16;
typedef unsigned int u32;
struct Step {s16 fields[12];};
u32 IsLineDone16(const struct Step *state)
{
 u32 result=0;
 if(state->fields[10] <= 0) result=1;
 return result;
}
