#define ADDRESS_03000880 0x03000880
#define ADDRESS_03000E40 0x03000e40
#define ADDRESS_03002710 0x03002710
#define ADDRESS_03002820 0x03002820
#define ADDRESS_03003860 0x03003860
#define ADDRESS_0804CAE5 0x0804cae5
#define ADDRESS_0804D86D 0x0804d86d
#define ADDRESS_0804E05D 0x0804e05d

typedef unsigned short u16;
extern void RemoveRoutine(void *,unsigned);
extern void InitializeMenuPool(void);
extern void *AllocateMenuState(unsigned);
extern void *gMenuState;
extern void (*const gClearBytes)(void *,unsigned);
extern void CpuSet(const void *,void *,unsigned);
extern void InitializeRoutines(void *,void *,void *,unsigned);
extern void SetRoutine(void *,unsigned,void *);
void InitializeMenuTaskgroups(void) {
 u16 zero_sources[2];
 u16 *second_source;
 void *previous=(void *)ADDRESS_03000880;
 void *buffer;
 void *group;
 void **state_cell;
 void *state;
 RemoveRoutine(previous,0);
 RemoveRoutine(previous,1);
 InitializeMenuPool();
 state_cell=&gMenuState;
 state=AllocateMenuState(916);
 *state_cell=state;
 gClearBytes(state,916);
 zero_sources[0]=0;
 buffer=(void *)ADDRESS_03003860;
 CpuSet(&zero_sources[0],buffer,0x01000100);
 second_source=&zero_sources[1];
 *second_source=0;
 buffer=(char *)buffer+512;
 CpuSet(second_source,buffer,0x01000100);
 group=(void *)ADDRESS_03002710;
 InitializeRoutines(group,(void *)ADDRESS_03002820,(void *)ADDRESS_03000E40,5);
 SetRoutine(group,0,(void *)ADDRESS_0804D86D);
 SetRoutine(group,1,(void *)ADDRESS_0804CAE5);
 SetRoutine(group,2,(void *)ADDRESS_0804E05D);
}
