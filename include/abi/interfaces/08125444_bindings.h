#include "abi/interfaces/scene_entity_restore.h"
struct SpawnDescriptor {u8 type,reference;u8 x[4],y[4];};
extern struct Entity *RetailCall_08099644(void *,signed char,signed char);
extern u32 GetFacingTo(u8,u8,u8,u8);
extern struct Entity *CreateSceneUnit(u8,u8,u8,u8,u8,u8,u8);
