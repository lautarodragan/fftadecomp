/* 0x0812BD0C StartLostUnits */
typedef unsigned char u8;typedef unsigned int u32;
typedef struct {u32 event;u8 *owner;u32 untouched[5];} Template;
extern void *AddSceneTask(void*,unsigned short,Template*,void*);extern u8 UpdateLostUnits[];
void StartLostUnits(u8 *owner){Template data;owner[6]=0;data.owner=owner;AddSceneTask(UpdateLostUnits,8,&data,0);}
