# The law system

What the code in [`src/laws/`](../src/laws/) does. Types and constants are in
[`include/laws/`](../include/laws/). Every name has its evidence in
[`config/names/laws.csv`](../config/names/laws.csv).

## Laws of a battle

A law is a number from 1 to 0x55, a row of `gLaws`: its grade (R1 to R6), what it
forbids, the action it recommends, when it is a red card at once, the sentence, and
which cards exist for it.

`InitializeBattleLaws` runs at the start of a battle and calls `SetLawsOfTheDay`:

| Battle | Laws |
| --- | --- |
| Before Ivalice (story phase 1) | none |
| First fight in Ivalice (phase 2) | Items |
| Battle Tourney, Clan League | Law Cards |
| Mage Tourney | Law Cards, and every skill set except Color Magic |
| Swimming Meet | Law Cards, Target All |
| All others | one to three laws from `gDayLaws`: the row is `gGame.law_set`, the columns are the day and the next two |
| Link battle | none |

`UpdateLawSetAndDay` chooses the set from seven story flags, and the day is the
calendar day modulo 20. Flag 0x206 brings the second law, 0x211 the third.

`gBattle.law_count` is the number of laws. `gBattle.law_slots` is **one more**: the
free slot where a law card can add a law. Both law windows show the slots. The one
before the battle hides the free slot, because cards cannot be used there, and
`CanOpenLawWindow` refuses when there is only the free slot.

## Judging

After each action, `JudgeAction` asks `ActionMatchesLaw` about every target and every
law and keeps the worst result. `GiveCard` then gives the card:

- a law with `RED_CARD_ON_KO` is a red card when the target is knocked out, otherwise
  a yellow one; a second yellow card in one battle is red;
- all judge points of the unit are lost;
- yellow: `UNIT_FLAG_YELLOW_CARD`, and one more in `Unit.yellow_cards`;
- red: also `UNIT_FLAG_RED_CARD` and `UNIT_FLAG_IN_PRISON`, one more in
  `Unit.red_cards`, and `Unit.sentence_battles` = (red × 2 + yellow) / 2 + 1;
- a leader is never sent off: yellow at most;
- `RecordLawViolation` notes unit, law and sentence in `gBattle.violations`, at most
  two for each unit.

`CollectJudgePointAwards` gives points for knock-outs, and for an action that
`gLaws[law].recommended` describes.

Laws about the HP at the end of a turn exist in the table, but they are in no day set,
and the function that would punish them passes law slot 0, which does nothing.

The computer's units use `PredictBrokenLaw` while they compare actions.

## After the battle

`UpdateSentenceScreen` shows one page for each violation of a clan unit, and
`CarryOutSentence` takes what the law says: a stat, a captured monster, an item, law
cards, ability points, equipment, or gil. Seven is a service for the clan. How much
depends on all cards the unit ever got (`GetSentenceSeverity`).

A unit with a red card is in prison for `sentence_battles` battles. Bail costs
(level / 10 × 2 + 1) × battles × 1000 gil. A pardon clears the unit's record for gil,
and a prison term. Both prices stop at 99,999.

## Cards

20 cards fit in `gGame.law_cards`.

| Card | Effect |
| --- | --- |
| 1 to 0x55 | Adds this law in the free slot |
| 0x56 to 0xAA | Antilaw: removes law (card - 0x55) |
| 0xAB to 0xB0 | Removes all laws of grade (card - 0xAA) |
| 0xB1 | Removes all laws |

They need flag 0x207, and cannot be used while the law Law Cards holds.
`BuildLawCardList` greys out a card that would do nothing.

The card trader has 10 to 20 cards from the pool of the current law set and gets new
ones when the set changes. He counts a card at twice its grade, at four times the
grade in the category he likes most, and at the grade in the second.

## Change it

| To | Change |
| --- | --- |
| Have no laws | store `LAW_NONE` in `SetLawsOfTheDay`, where it copies `day_laws` |
| Set your own laws | the same place, or `gDayLaws` |
| Never go to prison | `GiveCard`: treat the card as `CARD_YELLOW` |
| Make a law stricter | `Law.red_card_rule` of its row in `gLaws` |
| Carry other cards | `gGame.law_cards`; `TakeLawCard` adds one |

The first row is what *Anarchy* does, a hack published on
[romhacking.net](https://www.romhacking.net/hacks/941/), which was traced back to
three of these functions. It also sets `law_slots` to 4, so the windows always have
four rows. A C version was in this repository until commit 84cc9198.

## What was checked

In the emulator, with the scripts `breaking-a-law`, `red-card` and `law-cards` of
[the comparison tool](../tools/emulator/README.md): the laws of the day and both
windows, a yellow card and a red card with flags, counts, judge points and the entry in
`gBattle.violations`, and a law removed and a law added with a card.

Read in the code only: the sentence screen, the prison, the card trader, the laws of
the tourneys and the effects that change laws or cards. The names of the sentences,
and of bail and pardon, agree with texts of the game.

## Open

- `Law.card_sources` has more bits than the two that are named.
- The units that get a random card after a battle, and where cards are won.
- `UpdateRosterProgressFlags` and `ClearFlaggedRosterStatuses`, which clear the card
  marks between battles, still have names from the shape of their code.
- Which characters the five "in prison" story flags are about.
