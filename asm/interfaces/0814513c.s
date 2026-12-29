.syntax unified
.thumb
.global AudioCodeRam
.set AudioCodeRam, 0x030034dc
.global AudioCodeThumbStart
.set AudioCodeThumbStart, 0x08144595
.global AudioDriverBuffer
.set AudioDriverBuffer, 0x02008ef0
.global AudioMixBuffer
.set AudioMixBuffer, 0x0200f360
.global AudioSchedulerBuffer
.set AudioSchedulerBuffer, 0x020084e0
.global CopyAudioBlock
.thumb_set CopyAudioBlock, 0x0814186d
.global DefaultAudioPlayerLimit
.set DefaultAudioPlayerLimit, 0x00000003
.global DefaultAudioPlayers
.set DefaultAudioPlayers, 0x0814bb24
.global InitializeAudioDriver
.thumb_set InitializeAudioDriver, 0x081453f9
.global InitializeAudioPlayer
.thumb_set InitializeAudioPlayer, 0x08145835
.global InitializeAudioScheduler
.thumb_set InitializeAudioScheduler, 0x0814553d
.global SetAudioMode
.thumb_set SetAudioMode, 0x081456ad
