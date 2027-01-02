/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0800A1A8.c
 * Original SHA-256: 7d41fbe2328d77dbc95b76a5cd8d64c6cff08f263c1fe46daface8feed216462
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* Complete [0x0800A1A8, 0x0800A1AA), 2 bytes: 70 47 (bx lr).
 * The handler of script opcode 0 in gBattleEventCommands (the word at 0x0836D5A6).
 * RunBattleEventCommands returns before it dispatches opcode 0. */
void BattleEventEnd(void)
{
}
