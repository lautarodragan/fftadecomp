/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018D4C.c
 * Original SHA-256: da475c8b8498147bf8b78c4fcec6de2ff8532cbda8b229d95867699aae0e7dee
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08018D4C WriteTradeGoodName */
#include "text/text_variables.h"

typedef struct TradeGood {
    u8 icon;
    u8 name;
    u8 unknown_02[2];
} TradeGood;

extern const TradeGood gTradeGoods[] __asm__("data_08528968");

u32 WriteTradeGoodName(u8 *output)
{
    const TradeGood *good = gTradeGoods + gTextContext.number_0e;

    CopyText(output, gWords[good->name + WORD_FIRST_TRADE_GOOD]);
    return 0;
}
