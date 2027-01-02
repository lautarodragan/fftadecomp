#ifndef FFTA_STORY_SCENE_H
#define FFTA_STORY_SCENE_H

/* Scenes: scripts that move units over a map, let them talk, and start battles.
 * docs/scenes.md has the format and all commands. */

#include "ffta/unsigned_types.h"
#include "game/unit.h"

struct TaskNode;
struct TaskGroup;
struct Actor;

/* One thread of a script; gScenes and gSceneScripts say where the first one starts. */
typedef struct SceneThread {
    u16 position;           /* of the command; its length is added after it ran */
    u16 number;             /* 0xFF: the first thread, 0x80: nobody waits for it */
    u16 wait;               /* frames */
    u8 state;               /* of the operation a command started, 1: done; or the step of a screen */
    u8 awaited;             /* number of the thread that it waits for, 0xFF: all */
    struct TaskNode *task;
    const u8 *script;
} SceneThread;

/* What a command returns: how the thread goes on. */
enum SceneWait {
    SCENE_NEXT_FRAME = 0x100,
    SCENE_CONTINUE = 0x110,         /* next command at once */
    SCENE_WAIT_MAP = 0x112,
    SCENE_WAIT_THREAD = 0x113,
    SCENE_WAIT_FRAMES = 0x114,
    SCENE_WAIT_OPERATION = 0x115,   /* until SceneThread.state is 1 */
    SCENE_WAIT_EFFECTS_OPEN = 0x116,
    SCENE_WAIT_EFFECTS_CLOSED = 0x117,
    SCENE_WAIT_EFFECT = 0x118,
    SCENE_WAIT_LINK_BATTLE = 0x119,
    SCENE_WAIT_LINK_UNITS = 0x11A,
    SCENE_WAIT_LINK_END = 0x11B,
    SCENE_WAIT_SCREEN = 0x11C,
    SCENE_ENDED = 0x11D,
    SCENE_THREAD_ENDED = 0x11E
};

/* Operand of SceneCommandEndScene. */
enum SceneEnd {
    SCENE_END_NONE = 0,
    SCENE_END_PLACE = 1,            /* shop, pub and the like go on */
    SCENE_END_NEXT = 2,             /* the next scene of the queue */
    SCENE_END_BATTLE = 4,
    SCENE_END_WORLD_MAP = 5,
    SCENE_END_LOST = 7,             /* to the world map, too */
    SCENE_END_RESUME_BATTLE = 8,
    SCENE_END_PUB = 12,             /* goes on with scene 162 */
    SCENE_END_PROLOGUE = 13         /* after the snowball fight: game flag 0x44 */
};

/* Operand of SceneCommandRunScreen. */
enum SceneScreen {
    SCENE_SCREEN_PLACE_UNITS = 3,
    SCENE_SCREEN_VICTORY = 6,
    SCENE_SCREEN_DEFEAT = 7,
    SCENE_SCREEN_SENTENCES = 9,
    SCENE_SCREEN_PLAYER_NAME = 10,
    SCENE_SCREEN_CLAN_NAME = 11,
    SCENE_SCREEN_END_OF_GAME = 14
};

/* Operand of SceneCommandSetMapMode. */
enum SceneMapMode {
    SCENE_MAP_STORY = 0,
    SCENE_MAP_BATTLE = 1,
    SCENE_MAP_PUB = 2,
    SCENE_MAP_MONSTER_BANK = 3,
    SCENE_MAP_SHOP = 4,
    SCENE_MAP_PRISON = 5,
    SCENE_MAP_CARD_TRADER = 6,
    SCENE_MAP_SAVED_BATTLE = 7,     /* units and turns as they were */
    SCENE_MAP_LINK_BATTLE = 8
};

/* How a script names a unit. Below 0x80 it is a character (enum CharacterId). */
enum SceneUnit {
    SCENE_UNIT_NUMBERED = 0x80,     /* to 0x8F: SceneActorSlot; the other side gets them in order */
    SCENE_UNIT_SPEAKER = 0xFF       /* who speaks for the clan: UNIT_FLAG_SPEAKER */
};

enum {
    SCENE_THREADS_MAX = 16,
    SCENE_THREAD_ANONYMOUS = 0x80,
    SCENE_PATHS_MAX = 16,
    SCENE_PATH_TILES_MAX = 32,
    SCENE_ACTOR_SLOTS = 16,
    SCENE_QUEUE_MAX = 4
};

typedef struct ScenePath {
    struct {
        u8 x, y, height;
        u8 unknown_03;
    } tiles[SCENE_PATH_TILES_MAX];
    int count;
} ScenePath;

/* Two lists in one: numbered units, and sprite palettes lent for changed colors. */
typedef struct SceneActorSlot {
    u8 unknown_00;
    u8 palette;                     /* 12 down to 6, 0: free */
    u8 unknown_02[2];
    Unit *unit;
} SceneActorSlot;

/* gStoryScene, which exists while a scene runs. */
typedef struct Scene {
    struct TaskGroup *tasks;
    void *task_memory;
    struct TaskNode *first_thread;
    u8 end_action;                  /* 0x0C: enum SceneEnd */
    u8 unknown_0d;
    u8 brightness;                  /* per cent */
    u8 music;
    u32 volume;                     /* 0x10: per cent in each byte: music, two sound channels */
    struct TaskNode *threads[SCENE_THREADS_MAX];
    void *walkers;                  /* 0x54 */
    ScenePath paths[SCENE_PATHS_MAX];
    struct TaskNode *effect;        /* 0x898 */
    struct Actor *effect_actor;
    struct Actor *effect_actors[13];   /* 0x8A0 */
    void *link_work;
    SceneActorSlot slots[SCENE_ACTOR_SLOTS];    /* 0x8D8 */
} Scene;

/* A row of gScenes: where the script and the texts of a scene are. */
typedef struct SceneInfo {
    u8 bank;                        /* of gSceneScripts, from 1 */
    u8 script;
    u8 texts;                       /* bank of its texts */
    u8 unknown_03;
} SceneInfo;

#define SCENE_OFFSET(field) ((u32)&((Scene *)0)->field)
typedef char SceneSizeCheck[sizeof(Scene) == 0x958 ? 1 : -1];
typedef char SceneWalkersCheck[SCENE_OFFSET(walkers) == 0x54 ? 1 : -1];
typedef char SceneEffectCheck[SCENE_OFFSET(effect) == 0x898 ? 1 : -1];
typedef char SceneSlotsCheck[SCENE_OFFSET(slots) == 0x8D8 ? 1 : -1];
typedef char SceneThreadSizeCheck[sizeof(SceneThread) == 0x10 ? 1 : -1];

/* What a task of a scene gets. `phase` is 0 when it begins, 1 when it is removed, 3 when it is
 * over, and from 0x100 on what the task likes. */
typedef struct SceneTask {
    u16 phase;
    u16 unknown_02;
    union {
        SceneThread *thread;        /* that waits for it */
        const u8 *script;           /* only for a thread */
    } source;
    const u8 *command;
    u32 unknown_0c[2];
    u16 operands[3];                /* 0x14 */
    u16 unknown_1a;
} SceneTask;

typedef u32 (*SceneRoutine)();      /* node, SceneTask, work area */

typedef char SceneTaskSizeCheck[sizeof(SceneTask) == 0x1C ? 1 : -1];

/* A row of gSceneCommands. */
typedef struct SceneCommand {
    u16 length;                     /* of the command with its operands */
    u32 (*run)(SceneThread *thread, const u8 *command);     /* enum SceneWait */
} __attribute__((packed)) SceneCommand;

/* 16-bit operand at byte n of a command; it may be at an odd address. */
#define COMMAND_WORD(n) (command[n] | command[(n) + 1] << 8)

extern Scene *gStoryScene;
extern const SceneCommand gSceneCommands[];

#endif
