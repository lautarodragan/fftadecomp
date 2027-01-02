#ifndef FFTA_GAME_STATE_H
#define FFTA_GAME_STATE_H

/* The two big objects in EWRAM. gGame is the block at 0x02000000 that is written to
 * the cartridge when the game is saved. gBattle is its last part, at 0x02002FC4; the
 * original code reaches it both ways, as gGame.battle and as gBattle, and the choice
 * is visible in the compiled code: use the one that the function at hand uses.
 * Only reviewed fields have names; see docs/naming.md before adding one. */

#include "game/settings.h"
#include "game/unit.h"
#include "laws/law.h"
#include "saves/save.h"

typedef struct Battle {
    Unit units[12];                         /* 0x0000: the other side */
    u32 flags;                              /* 0x0C60 */
    u16 mission;                            /* 0x0C64: mission of this battle, 0: none */
    u8 region;                              /* 0x0C66 */
    u8 unknown_c67[7];
    u8 law_slots;                           /* 0x0C6E: rows of the law window */
    u8 law_count;                           /* 0x0C6F: laws in force */
    u16 laws[ACTIVE_LAWS_MAX];              /* 0x0C70: law numbers, 0: free slot */
    LawViolation violations[VIOLATIONS_MAX]; /* 0x0C78: this battle's cards */
} Battle;

typedef struct Game {
    SaveHeader save_header;                 /* 0x0000 */
    Unit units[24];                         /* 0x0080: the clan */
    u8 unknown_1940[0x1F1C - 0x1940];
    u8 player_name[20];                     /* 0x1F1C */
    u8 unknown_1f30[0x1F3C - 0x1F30];
    u16 law_cards[CARRIED_LAW_CARDS_MAX];   /* 0x1F3C: cards carried, 0: free */
    u32 gil;                                /* 0x1F64 */
    u8 unknown_1f68[2];
    u8 law_set;                             /* 0x1F6A: row of gDayLaws, from the story */
    u8 law_day;                             /* 0x1F6B: column of gDayLaws, day % 20 */
    u8 unknown_1f6c[4];
    u8 flags[0x2030 - 0x1F70];              /* 0x1F70: GetGameFlag bits */
    u8 scene_values[0x2182 - 0x2030];       /* 0x2030: numbers of the scripts */
    u8 unknown_2182[3];
    u8 unknown_2185;                        /* 1 in a new game */
    u8 unknown_2186[0x2190 - 0x2186];
    u8 story_phase;                         /* 0x2190 */
    u8 story_step;                          /* 0x2191: chooses the battle script */
    u16 story_scene;                        /* 0x2192: the one that runs or ran last */
    u16 queued_scenes[4];                   /* 0x2194 */
    u8 queue_position;                      /* 0x219C */
    u8 unknown_219d[3];
    u8 clan_name[20];                       /* 0x21A0 */
    u8 clan_levels[9][2];                   /* 0x21B4: level, and points to the next: the
                                             * clan, then its eight skills */
    u8 clan_title;                          /* 0x21C6: 0: none yet */
    u8 unknown_21c7[0x2E5E - 0x21C7];
    u8 card_trader_likes[2];                /* 0x2E5E: Law.trade_category */
    u8 card_trader_likes_next[2];           /* 0x2E60 */
    u8 unknown_2e62[2];
    u8 card_trader_stock[20];               /* 0x2E64: card numbers */
    u8 unknown_2e78[0x2FBB - 0x2E78];
    u8 day;                                 /* 0x2FBB */
    u16 play_hours;                         /* 0x2FBC: play time, stops at 999:59:59 */
    u8 play_minutes;
    u8 play_seconds;
    Settings settings;                      /* 0x2FC0 */
    Battle battle;                          /* 0x2FC4 */
} Game;

#define GAME_OFFSET(field) ((u32)&((Game *)0)->field)
typedef char GameLawCardsCheck[GAME_OFFSET(law_cards) == 0x1F3C ? 1 : -1];
typedef char GameLawSetCheck[GAME_OFFSET(law_set) == 0x1F6A ? 1 : -1];
typedef char GameStoryPhaseCheck[GAME_OFFSET(story_phase) == 0x2190 ? 1 : -1];
typedef char GameTraderStockCheck[GAME_OFFSET(card_trader_stock) == 0x2E64 ? 1 : -1];
typedef char GameClanNameCheck[GAME_OFFSET(clan_name) == 0x21A0 ? 1 : -1];
typedef char GameClanTitleCheck[GAME_OFFSET(clan_title) == 0x21C6 ? 1 : -1];
typedef char GamePlayTimeCheck[GAME_OFFSET(play_hours) == 0x2FBC ? 1 : -1];
typedef char GameSettingsCheck[GAME_OFFSET(settings) == 0x2FC0 ? 1 : -1];
typedef char GameBattleCheck[GAME_OFFSET(battle) == 0x2FC4 ? 1 : -1];
typedef char GameMissionCheck[GAME_OFFSET(battle.mission) == 0x3C28 ? 1 : -1];
typedef char GameLawsCheck[GAME_OFFSET(battle.laws) == 0x3C34 ? 1 : -1];
typedef char GameViolationsCheck[GAME_OFFSET(battle.violations) == 0x3C3C ? 1 : -1];

extern Game gGame __asm__("g_state_02000000");
extern Battle gBattle __asm__("g_state_02002FC4");
/* Members that some functions load by their own address. */
extern u16 gLawCards[CARRIED_LAW_CARDS_MAX];
extern u8 gCardTraderStock[20];

#endif
