.syntax unified
.thumb
.global SoundMain
.thumb_set SoundMain, 0x08144511
.global SoundMainRAM
.thumb_set SoundMainRAM, 0x08144595
.global SoundMainRAM_Buffer
.set SoundMainRAM_Buffer, 0x030034dc
.global __divsi3
.thumb_set __divsi3, 0x081426b9
.global _call_via_r1
.thumb_set _call_via_r1, 0x08142249
.global _call_via_r2
.thumb_set _call_via_r2, 0x0814224d
.global gCgb3Vol
.set gCgb3Vol, 0x0836d2fc
.global gCgbChans
.set gCgbChans, 0x02008ef0
.global gCgbFreqTable
.set gCgbFreqTable, 0x0836d2a8
.global gCgbScaleTable
.set gCgbScaleTable, 0x0836d224
.global gFreqTable
.set gFreqTable, 0x0836d1dc
.global gMPlayJumpTable
.set gMPlayJumpTable, 0x02008e60
.global gMPlayMemAccArea
.set gMPlayMemAccArea, 0x0200f360
.global gMPlayTable
.set gMPlayTable, 0x0814bb24
.global gMaxLines
.set gMaxLines, 0x00000050
.global gNoiseTable
.set gNoiseTable, 0x0836d2c0
.global gNumMusicPlayers
.set gNumMusicPlayers, 0x00000003
.global gPcmSamplesPerVBlankTable
.set gPcmSamplesPerVBlankTable, 0x0836d20c
.global gScaleTable
.set gScaleTable, 0x0836d128
.global gSoundInfo
.set gSoundInfo, 0x020084e0
.global gXcmdTable
.set gXcmdTable, 0x0836d340
