/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08009AFC.c
 * Original SHA-256: 8dc5cc5020009be74c757a17be51db87d630d0dfeabf4c4df6fc4f5de9472a2a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

/* Part of gGame: queued_scenes and queue_position. */
typedef struct {
    u16 scenes[4];
    u8 count;
} SceneQueue;

/* gGame.story_step, three bytes before the queue. */
#define STORY_STEP(queue) (((u8 *)(queue))[-3])

enum StoryScene { SCENE_GAME_OVER = 0xAA };
enum { FLAG_1 = 1, VALUE_8 = 8 };       /* not understood: how the scene ends? */

typedef void (*ClearCallback)(void *destination, u32 size);

extern const ClearCallback gClearBytes[];
extern SceneQueue gSceneQueue __asm__("data_02002194");
extern u8 g_state_02000000[];

u8 func_080C9540(u16 bit_index);
void func_080C9574(u16 bit_index, u16 enabled);
void func_080C95C0(u16 index, u32 value);

void QueueStoryScene(u16 scene)
{
    if (scene != 0) {
        const ClearCallback *callbacks = gClearBytes;
        SceneQueue *queue = &gSceneQueue;

        callbacks[0](queue->scenes, sizeof(queue->scenes));
        queue->count = 1;
        queue->scenes[0] = scene;

        if (scene == SCENE_GAME_OVER || scene == 0xAB)
            STORY_STEP(queue) = 60;

        switch (scene) {
        case 0xA2:
        case 0xA3:
        case 0xA4:
        case 0xA5:
            STORY_STEP(queue) = 60;
            func_080C95C0(8, 1);
            func_080C9574(1, 0);
            break;
        case 0xA6:
            if (!func_080C9540(0x265) &&
                func_080C9540(0x371) &&
                func_080C9540(0x33A)) {
                func_080C9574(0x265, 1);
                callbacks[0](queue->scenes, sizeof(queue->scenes));
                queue->count = 1;
                queue->scenes[0] = 0x96;
                func_080C9574(0x48C, 1);
                STORY_STEP(queue) = 55;
                func_080C9574(1, 1);
                func_080C95C0(8, 0);
            } else {
                g_state_02000000[0x2191] = 60;
                func_080C95C0(8, 1);
                func_080C9574(1, 0);
            }
            break;
        default:
            func_080C9574(1, 1);
            func_080C95C0(8, 0);
            break;
        }
    }
}
