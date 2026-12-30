#ifndef ITEMS_INTERFACES_08046A4C_BINDINGS_H
#define ITEMS_INTERFACES_08046A4C_BINDINGS_H
/* Context for the WIP draft undone/08046A4C.c (AdvanceProgressionController).
 * Recreated 2026-12-30: the callee names are the ones asm/external_thumb_symbols.s
 * already binds (address in the comment); the declarations are unprototyped
 * so the draft keeps its own argument conversions. Return types are u32
 * except where the draft dereferences the result. Diagnostic context only. */
#include "ffta/types.h"

extern u32 CountStatusRecordsWithBits0And1(); /* 0x080CECF4 */
extern u32 GetGameFlag(); /* 0x080C9540 */
extern u32 IP03_ActivateProgressionRules(); /* 0x080CE93C */
extern u32 IP03_AdjustSelectionAmounts(); /* 0x080469F8 */
extern u32 IP03_AdvanceEmptyRecord(); /* 0x080D0F74 */
extern u32 IP03_AdvanceRecordGroup(); /* 0x08036034 */
extern u32 IP03_ApplyAuxiliaryRecord(); /* 0x080D2EB4 */
extern u32 IP03_ApplyLiveRecord(); /* 0x080D1E70 */
extern u32 IP03_ApplyMissionFailure(); /* 0x080D2FD8 */
extern u32 IP03_ApplyMissionProgress(); /* 0x080CFA48 */
extern u32 IP03_ApplyProgressionThreshold(); /* 0x08046854 */
extern u32 IP03_ApplyRecordOutcome(); /* 0x08045DF4 */
extern u32 IP03_BuildAlternateList(); /* 0x08045D90 */
extern u32 IP03_BuildCandidateList(); /* 0x08045CF8 */
extern u32 IP03_ClearBuffer(); /* 0x08144460 */
extern u32 IP03_ClearCollectionFlag(); /* 0x080362DC */
extern u32 IP03_ConfigureProgressionPanel(); /* 0x0804A15C */
extern u32 IP03_CountUnitSlots(); /* 0x0803600C */
extern u32 IP03_DrawIndicator(); /* 0x08001F34 */
extern u32 IP03_FindRecordPosition(); /* 0x08049ED0 */
extern u32 IP03_FormatFourStrings(); /* 0x08038D40 */
extern u32 IP03_FormatThreeStrings(); /* 0x08038D10 */
extern u32 IP03_FormatTwoStrings(); /* 0x08038CF0 */
extern const u8 *IP03_GetUnitName(); /* 0x080C7EA4 */
extern u32 IP03_InitializeResultText(); /* 0x0801174C */
extern u32 IP03_PrepareSelectionDisplay(); /* 0x080454A8 */
extern u32 IP03_RandomWord(); /* 0x08002804 */
extern u32 IP03_ReadProgressionField(); /* 0x080C95A8 */
extern u32 IP03_ReadRecordProperty(); /* 0x08045484 */
extern u32 IP03_ReadStageAmount(); /* 0x080D2EE8 */
extern u32 IP03_ReadStageCount(); /* 0x080D2F08 */
extern u32 IP03_ReadStagePrimary(); /* 0x080D2114 */
extern u32 IP03_ReadStageSecondary(); /* 0x080D21A8 */
extern u32 IP03_RefreshProgressionPanel(); /* 0x0804A2E4 */
extern u32 IP03_RefreshProgressionRules(); /* 0x080CBBC4 */
extern u32 IP03_RefreshSelectionRecord(); /* 0x08045668 */
extern u32 IP03_RefreshUnitAbility(); /* 0x080CD620 */
extern u32 IP03_ResetInterface(); /* 0x08031714 */
extern const u8 *IP03_ResolveRecord(); /* 0x080D2DE0 */
extern u32 IP03_ResolveThresholdReward(); /* 0x08046910 */
extern const u8 *IP03_ResolveUnitAbilityRow(); /* 0x080CD480 */
extern u32 IP03_SelectMissionReward(); /* 0x080D241C */
extern u32 IP03_SetProgressionPanelRecord(); /* 0x0804A3CC */
extern u32 IP03_ShowLearnedUnit(); /* 0x08045BFC */
extern u32 IP03_ShowProgressionIncrease(); /* 0x080457B0 */
extern u32 IP03_ShowProgressionRecord(); /* 0x080461D4 */
extern u32 IP03_ShowThresholdIncrease(); /* 0x08045B04 */
extern u32 IP03_ShowThresholdReward(); /* 0x080458A4 */
extern u32 IP03_SignedDivide(); /* 0x081426B8 */
extern u32 IP03_StopSound(); /* 0x08141520 */
extern u32 IP03_TestCollectionFlag(); /* 0x08036330 */
extern u32 IP03_TestMissionProgressRoute(); /* 0x080D2FB8 */
extern u32 IP03_TestUnitCondition(); /* 0x080C8194 */
extern u32 IP03_UnsignedRemainder(); /* 0x08142B28 */
extern u32 IT01_ChangePanel(); /* 0x0808A604 */
extern u32 IT01_ClearPendingRows(); /* 0x08038820 */
extern u32 IT01_ClearText(); /* 0x08013364 */
extern u32 IT01_CommitPending(); /* 0x0803890C */
extern u32 IT01_PlaySound(); /* 0x08141540 */
extern u32 IT01_PollText(); /* 0x08011860 */
extern u32 IT01_RenderText(); /* 0x08015110 */
extern u32 IT01_ServiceText(); /* 0x08011C60 */
extern u32 IT01_SetSlotMode(); /* 0x080359E4 */
extern u32 IT01_WaitForVBlank(); /* 0x08003398 */
extern u32 IT02_CpuSet(); /* 0x0814186C */
extern u32 IT02_SelectionSound(); /* 0x081416DC */
extern u32 IT03_EmitInterfaceEvent(); /* 0x08031708 */
extern u32 IT03_RefreshCurrency(); /* 0x08035C48 */
extern u32 IT03_SetAudioParameter(); /* 0x08141570 */
extern u32 IT03_SetInterfaceParameter(); /* 0x080354AC */
extern u32 IT03_SignedRemainder(); /* 0x08142950 */
extern u32 SceneHelper_080C9574(); /* 0x080C9574 */

#endif
