.syntax unified
.thumb
.global AudioCgbOscOff
.thumb_set AudioCgbOscOff, 0x08145bf5
.global AudioCgbSound
.thumb_set AudioCgbSound, 0x08145cad
.global AudioCommandHandlers
.set AudioCommandHandlers, 0x02008e60
.global AudioEndtie
.thumb_set AudioEndtie, 0x08145009
.global AudioFadeOutBody
.thumb_set AudioFadeOutBody, 0x081459d1
.global AudioLfos
.thumb_set AudioLfos, 0x08145071
.global AudioMaximumLines
.set AudioMaximumLines, 0x00000050
.global AudioMemacc
.thumb_set AudioMemacc, 0x0814636d
.global AudioMidiKeyToCgbFreq
.thumb_set AudioMidiKeyToCgbFreq, 0x08145b4d
.global AudioMod
.thumb_set AudioMod, 0x08145085
.global AudioSampleFreqSet
.thumb_set AudioSampleFreqSet, 0x08145609
.global AudioTrackStop
.thumb_set AudioTrackStop, 0x08144d95
.global AudioTrackVolPitchSet
.thumb_set AudioTrackVolPitchSet, 0x08145a99
.global AudioXcmd
.thumb_set AudioXcmd, 0x081464c5
.global CpuSetAudioInit
.thumb_set CpuSetAudioInit, 0x0814186d
