#ifndef FFTA_LAWS_FUNCTIONS_H
#define FFTA_LAWS_FUNCTIONS_H

#include "game/state.h"

/* Every function of src/laws that has the shared types, as it is defined. */

/* Laws of a battle */
extern void SetLawsOfTheDay(u8 first_day);
extern void InitializeBattleLaws(void);
extern void UpdateLawSetAndDay(void);
extern u8 CountActiveLaws(void);
extern void CompactActiveLaws(void);

/* Judging. Actors and targets are units; a law slot is counted from 1, 0 is none. */
extern u8 ActionMatchesLaw(const u8 *actor, const u8 *target, u16 ability, u8 reaction,
                           u8 at_turn_end, short amount, const u8 *statuses, const Law *law);
extern u32 GiveCard(Unit *unit, u32 target, u32 ability, u32 reaction, u32 amount, u32 statuses,
                    u8 card, u32 unused, u8 law_slot);
extern u8 GiveCardAtTurnEnd(Unit *unit);
extern int BreaksTurnEndLaw(const void *unit);
extern void RecordLawViolation(u8 unit_id, u8 law, u8 red_card);
extern LawViolation *NewLawViolation(void);
extern u8 CountUnitViolations(u8 unit_id);

/* After the battle, and prison */
extern u8 GetSentenceSeverity(const Unit *unit);
extern u32 CountSentences(void);
extern LawViolation *GetSentence(int ordinal);
extern Unit *FindSentencedUnit(const LawViolation *violation);
extern u16 GetSentenceBattles(const Unit *unit);
extern void GetPardonTerms(const Unit *unit, u32 *price_out, u8 *battles_out);
extern u32 GetBailPrice(const Unit *unit);
extern void StartPardon(Unit *unit, u8 battles);
extern void ReleaseFromPrison(Unit *unit);
extern void ReleaseServedPrisoners(void);

/* Cards */
extern int TakeLawCard(u16 card);
extern void AddLawCard(u16 card);
extern u32 ReplaceLawCardAt(u32 card, u16 place);
extern void RemoveLawCardAt(u16 place);
extern int RemoveLawCard(u16 card);
extern int RemoveLawCards(u16 card, int limit);
extern u8 CountLawCards(void);
extern int CountLawCardsOfKind(u16 card);
extern void CompactLawCards(void);
extern u8 GetLawCardGrade(u16 card);
extern u16 PickRandomLawCard(void);
extern u32 CountUsableLawCards(void);
extern void MarkLawsRemovedByCard(u8 card);
extern void UseLawCard(void);
extern void RestockCardTrader(void);
extern void CompactCardTraderStock(void);
extern u8 CountCardTraderStock(void);
extern u8 GetLawCardTradeValue(u16 card);

/* The law window */
extern int CanOpenLawWindow(void);
extern void OpenLawWindowBeforeBattle(void);
extern void OpenBattleLawWindow(u32 allocation_bytes);
extern void CloseLawWindow(void);
extern void *NextLawWindowTransfer(void);
extern void StartLawWindowOpening(void);
extern void StartLawWindowClosing(void);
extern void SetLawRowIcon(u32 row, u32 in_force);
extern void DrawLawRowIcons(void);

#endif
