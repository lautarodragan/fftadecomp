/* 0x08122F58 SceneCommandCreateUnit */
typedef unsigned char u8;
typedef unsigned int u32;

extern void CreateSceneUnit(u32 action_code, u32 middle_low,
                                   u32 middle_high, u32 middle_value,
                                   u32 trailing_low, u32 trailing_value,
                                   u32 trailing_high);

/* Opcode 0x1f unpacks two nibble pairs and forwards all command fields. */
u32 SceneCommandCreateUnit(u32 *scene_context, const u8 *command)
{
    const volatile u8 *command_pointer = command;
    u32 action_code = command_pointer[1];
    u32 packed_middle = command_pointer[2];
    u32 nibble_mask = 0x0f;
    u32 middle_low = nibble_mask & packed_middle;
    u32 middle_high = packed_middle >> 4;
    u32 middle_value = command_pointer[3];
    u32 packed_trailing = command_pointer[4];
    u32 trailing_low = packed_trailing & nibble_mask;
    u32 trailing_value = command_pointer[5];
    u32 trailing_high = packed_trailing >> 4;

    (void)scene_context;
    CreateSceneUnit(action_code, middle_low, middle_high,
                           middle_value, trailing_low, trailing_value,
                           trailing_high);
    return 0x110;
}

/* The retail function ends with a zero alignment halfword. */
__asm__(".short 0");
