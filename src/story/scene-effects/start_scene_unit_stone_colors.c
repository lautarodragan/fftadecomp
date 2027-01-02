/* 0x08126B3C StartSceneUnitStoneColors */
typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
typedef struct {u32 untouched[5];u16 a,b,c,reserved;} Template;
extern void *AddSceneTask(void*,u16,Template*,void*);extern u8 UpdateStoneColors[];
void StartSceneUnitStoneColors(u8 a,u8 b,u8 c){Template data;data.a=a;data.b=b;data.c=c;AddSceneTask(UpdateStoneColors,72,&data,0);}
