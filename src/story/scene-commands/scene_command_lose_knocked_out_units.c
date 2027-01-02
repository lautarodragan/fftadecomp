/* 0x08123A1C SceneCommandLoseKnockedOutUnits */
typedef unsigned char u8;
typedef unsigned int u32;

extern void StartLostUnits(void *scene_context);

/* Opcode 0x60 queues scene action 0x08 for the current context. */
u32 SceneCommandLoseKnockedOutUnits(void *scene_context, const u8 *command)
{
    (void)command;
    StartLostUnits(scene_context);
    return 0x115;
}
