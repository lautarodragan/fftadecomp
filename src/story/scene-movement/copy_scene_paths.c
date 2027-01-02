/* 0x08126ED8 CopyScenePaths */
#define ADDRESS_0836D4BC 0x0836d4bc

typedef unsigned char u8; typedef unsigned int u32;
struct Block { u32 words[32]; u32 count; };
typedef void (*CopyFunction)(void *,const void *,u32);
extern struct Block *GetScenePath(u32);
void CopyScenePaths(void*,u8,u8,u8);
void CopyScenePaths(void *output,u8 first,u8 count,u8 reverse)
{
    struct Block *block; u8 *out=output; int i,j,n;
    if (!reverse) {
        block=GetScenePath(first);
        for(i=0;i<count;) {
            if (i>=count-1)
                (*(CopyFunction*)ADDRESS_0836D4BC)(out,block,block->count*4);
            else
                (*(CopyFunction*)ADDRESS_0836D4BC)(out,block,(block->count-1)*4);
            out+=block->count*4-4;
            i++;
            block++;
        }
    } else {
        for(i=0;i<count;) {
            block=GetScenePath((u8)(first+count-1-i));
            if(i>=count-1) n=block->count;
            else n=block->count-1;
            j=0;
            i++;
            while(j<n) {
                j++;
                (*(CopyFunction*)ADDRESS_0836D4BC)(out,&block->words[block->count-j],4);
                out+=4;
            }
        }
    }
}
/* Original function/callback identities; no instructions emitted. */
