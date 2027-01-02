/* 0x081231FC SceneCommandResetUnitColors */
typedef unsigned char u8;
typedef unsigned short u16;
struct SceneActor {void *unit;u8 unknown4[26];u8 unit_slot;};
extern struct SceneActor *FindSceneActor(unsigned);
extern u16 ReadUnitPropertyAndSlot(const void *,u8 *);
unsigned SceneCommandResetUnitColors(void *ignored,const u8 *command) {
 u8 slot;
 struct SceneActor *actor=FindSceneActor(command[1]);
 ReadUnitPropertyAndSlot(actor->unit,&slot);
 actor->unit_slot=slot;
 return 272;
}
