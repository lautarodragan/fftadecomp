/* 0x081239F8 SceneCommandSummonJudge */
typedef unsigned char u8;
typedef unsigned int u32;

extern void StartJudgeArrival(void *scene_context);

/* Opcode 0x5e queues scene action 0x44 for the current context. */
u32 SceneCommandSummonJudge(void *scene_context, const u8 *command)
{
    (void)command;
    StartJudgeArrival(scene_context);
    return 0x115;
}
