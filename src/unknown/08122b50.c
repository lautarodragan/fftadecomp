#include "ffta/unsigned_types.h"

/* Six-byte rows and byte-packed commands: every halfword is read bytewise. */
struct SceneCommandDefinition {
    u16 base_value __attribute__((packed));
    u8 unknown02[4];
} __attribute__((packed));


extern const u8 gSceneCommandDefinitionTable[];
extern u32 CreateSceneContextEntry(u32 *scene_context, u32 value, u32 kind);

/* Opcode 0x01 adds a definition-table base to its command operand. */
u32 CreateSceneEntryFromCommand(u32 *scene_context, const u8 *command)
{
    const struct SceneCommandDefinition *definitions =
        (const struct SceneCommandDefinition *)gSceneCommandDefinitionTable;
    u16 value = definitions[command[0]].base_value + (command[1] | command[2] << 8);

    CreateSceneContextEntry(scene_context, value, 0x80);
    return 0x110;
}
