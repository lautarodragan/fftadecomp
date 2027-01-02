/* 0x08123814 SceneCommandSetTeamReady */
typedef unsigned char u8;
typedef unsigned int u32;

extern void SetTeamStance(u32 selector);
extern void EndTeamStance(u32 selector);

/* Opcode 0x4f chooses an existing live-entity transition policy.
 * Read the mode before the per-arm selector, as in the original command. */
u32 SceneCommandSetTeamReady(void *scene_context, const u8 *command)
{
    if (command[2] != 0)
        SetTeamStance(command[1]);
    else
        EndTeamStance(command[1]);
    return 0x110;
}
