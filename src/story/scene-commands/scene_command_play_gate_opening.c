/* 0x081239C4 SceneCommandPlayGateOpening */
typedef unsigned char u8;
typedef unsigned int u32;

extern void StartGateOpening(void *scene_context, u32 value);

/* Opcode 0x5c forwards its little-endian 16-bit operand. */
u32 SceneCommandPlayGateOpening(void *scene_context, const u8 *command)
{
    u32 value = command[1] | (command[2] << 8);
    StartGateOpening(scene_context, value);
    return 0x110;
}
