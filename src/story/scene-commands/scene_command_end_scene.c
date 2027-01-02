/* 0x08122E50 SceneCommandEndScene */
typedef unsigned char u8;
typedef unsigned int u32;

extern void SetSceneEnd(u32 value);
extern void PrepareClanForBattle(void);
extern void HandleSceneRuntimeModeEight(void);

/* The two mode-specific helper effects still need a wider call-site survey. */
u32 SceneCommandEndScene(u32 *scene_context, const u8 *command)
{
    (void)scene_context;
    SetSceneEnd(command[1]);
    if (command[1] == 4)
        goto handle_mode_four;
    if (command[1] == 8)
        HandleSceneRuntimeModeEight();
    goto finish;

handle_mode_four:
    PrepareClanForBattle();
finish:
    return 0x11d;
}
