@ SoundMain and SoundMainRAM, [0x08144510, 0x081448C4).
@
@ Original assembly of the MusicPlayer2000 (m4a) sound driver library: the
@ routines were hand-written assembly in the SDK object (m4a_1.s), not C.
@ Adapted from pret/pokeruby 5784633ce4ef7ade1a7f2d2d0c288e3d5e6cdd7f src/libs/m4a_1.s; that repository has no
@ license file: authorship retained, no license grant inferred.
@ FFTA links an older revision of the library; the differences from the
@ reference are listed below and were established against the ROM.
@ * mono mixer: one PCM buffer (DMA1/FIFO A); the reverb pass mixes one
@   sample stream at >> 8, the clear loop and the envelope volume (er only,
@   (right + left) >> 9) are single-channel;
@ * no channel start offset (cp/ct taken from the wave header as is);
@ * the inner mixing loops (fixed-frequency and interpolated) predate the
@   compressed-sample and fine-pitch variants of the reference, so they are
@   written out here from the ROM (labels .LMix*).
@ SoundMainRAM runs from the IWRAM copy at 0x030034DC (m4aSoundInit).

	.include "libraries/m4a/m4a_1.inc"

	.syntax unified
	.text

	thumb_func_start SoundMain
SoundMain:
	ldr r0, .Llt_SOUND_INFO_PTR
	ldr r0, [r0]
	ldr r2, .Llt_ID_NUMBER
	ldr r3, [r0, o_SoundInfo_ident]
	cmp r2, r3
	beq .LSoundMain_1
	bx lr @ Exit the function if ident doesn't match ID_NUMBER.
.LSoundMain_1:
	adds r3, 1
	str r3, [r0, o_SoundInfo_ident]
	push {r4-r7,lr}
	mov r1, r8
	mov r2, r9
	mov r3, r10
	mov r4, r11
	push {r0-r4}
	sub sp, 0x18
	ldrb r1, [r0, o_SoundInfo_maxLines]
	cmp r1, 0 @ if maxLines is 0, there is no maximum
	beq .LSoundMain_3
	ldr r2, .Llt_REG_VCOUNT
	ldrb r2, [r2]
	cmp r2, VCOUNT_VBLANK
	bhs .LSoundMain_2
	adds r2, TOTAL_SCANLINES
.LSoundMain_2:
	adds r1, r2
.LSoundMain_3:
	str r1, [sp, 0x14]
	ldr r3, [r0, o_SoundInfo_func]
	cmp r3, 0
	beq .LSoundMain_4
	ldr r0, [r0, o_SoundInfo_intp]
	bl .L_081DD25E
	ldr r0, [sp, 0x18]
.LSoundMain_4:
	ldr r3, [r0, o_SoundInfo_CgbSound]
	bl .L_081DD25E
	ldr r0, [sp, 0x18]
	ldr r3, [r0, o_SoundInfo_pcmSamplesPerVBlank]
	mov r8, r3
	ldr r5, .Llt_o_SoundInfo_pcmBuffer
	adds r5, r0
	ldrb r4, [r0, o_SoundInfo_pcmDmaCounter]
	subs r7, r4, 1
	bls .LSoundMain_5
	ldrb r1, [r0, o_SoundInfo_pcmDmaPeriod]
	subs r1, r7
	mov r2, r8
	muls r2, r1
	adds r5, r2
.LSoundMain_5:
	str r5, [sp, 0x8]
	ldr r6, .Llt_PCM_DMA_BUF_SIZE
	ldr r3, .Llt_SoundMainRAM_Buffer
	bx r3

	.align 2, 0
.Llt_SOUND_INFO_PTR:        .word SOUND_INFO_PTR
.Llt_ID_NUMBER:             .word ID_NUMBER
.Llt_SoundMainRAM_Buffer:   .word SoundMainRAM_Buffer + 1
.Llt_REG_VCOUNT:            .word REG_VCOUNT
.Llt_o_SoundInfo_pcmBuffer: .word o_SoundInfo_pcmBuffer
.Llt_PCM_DMA_BUF_SIZE:      .word PCM_DMA_BUF_SIZE
	thumb_func_end SoundMain

	thumb_func_start SoundMainRAM
SoundMainRAM:
	ldrb r3, [r0, o_SoundInfo_reverb]
	cmp r3, 0
	beq .LSoundMainRAM_NoReverb
	adr r1, .LSoundMainRAM_Reverb
	bx r1
	.arm
.LSoundMainRAM_Reverb:
	cmp r4, 0x2
	addeq r7, r0, o_SoundInfo_pcmBuffer
	addne r7, r5, r8
	mov r4, r8
.L_081DCEC4:
	ldrsb r0, [r5]
	ldrsb r1, [r7], 0x1
	add r0, r0, r1
	mul r1, r0, r3
	mov r0, r1, asr 8
	tst r0, 0x80
	addne r0, r0, 0x1
	strb r0, [r5], 0x1
	subs r4, r4, 0x1
	bgt .L_081DCEC4
	adr r0, .L_081DCF36 + 1 @ plus 1 because THUMB
	bx r0
	.thumb
.LSoundMainRAM_NoReverb:
	movs r0, 0
	mov r1, r8
	lsrs r1, 3
	bcc .LSoundMainRAM_NoReverb_Ok
	stm r5!, {r0}
.LSoundMainRAM_NoReverb_Ok:
	lsrs r1, 1
	bcc .LSoundMainRAM_NoReverb_Loop
	stm r5!, {r0}
	stm r5!, {r0}
.LSoundMainRAM_NoReverb_Loop:
	stm r5!, {r0}
	stm r5!, {r0}
	stm r5!, {r0}
	stm r5!, {r0}
	subs r1, 1
	bgt .LSoundMainRAM_NoReverb_Loop
.L_081DCF36:
	ldr r4, [sp, 0x18]
	ldr r0, [r4, o_SoundInfo_divFreq]
	mov r12, r0
	ldrb r0, [r4, o_SoundInfo_maxChans]
	adds r4, o_SoundInfo_chans

.LSoundMainRAM_ChanLoop:
	str r0, [sp, 0x4]
	ldr r3, [r4, o_SoundChannel_wav]
	ldr r0, [sp, 0x14]
	cmp r0, 0
	beq .L_081DCF60
	ldr r1, =REG_VCOUNT
	ldrb r1, [r1]
	cmp r1, VCOUNT_VBLANK
	bhs .L_081DCF54
	adds r1, TOTAL_SCANLINES
.L_081DCF54:
	cmp r1, r0
	blo .L_081DCF60
	b .L_081DD24A

	.pool

.L_081DCF60:
	ldrb r6, [r4, o_SoundChannel_status]
	movs r0, 0xC7
	tst r0, r6
	bne .L_081DCF6A
	b .L_081DD240
.L_081DCF6A:
	movs r0, 0x80
	tst r0, r6
	beq .L_081DCFA0
	movs r0, 0x40
	tst r0, r6
	bne .L_081DCFB0
	movs r6, 0x3
	strb r6, [r4, o_SoundChannel_status]
	adds r0, r3, 0
	adds r0, 0x10
	str r0, [r4, o_SoundChannel_cp]
	ldr r0, [r3, 0xC]
	str r0, [r4, o_SoundChannel_ct]
	movs r5, 0
	strb r5, [r4, o_SoundChannel_ev]
	str r5, [r4, o_SoundChannel_fw]
	ldrb r2, [r3, 0x3]
	movs r0, 0xC0
	tst r0, r2
	beq .L_081DCFF8
	movs r0, 0x10
	orrs r6, r0
	strb r6, [r4, o_SoundChannel_status]
	b .L_081DCFF8
.L_081DCFA0:
	ldrb r5, [r4, o_SoundChannel_ev]
	movs r0, 0x4
	tst r0, r6
	beq .L_081DCFB6
	ldrb r0, [r4, o_SoundChannel_iel]
	subs r0, 1
	strb r0, [r4, o_SoundChannel_iel]
	bhi .L_081DD006
.L_081DCFB0:
	movs r0, 0
	strb r0, [r4, o_SoundChannel_status]
	b .L_081DD240
.L_081DCFB6:
	movs r0, 0x40
	tst r0, r6
	beq .L_081DCFD6
	ldrb r0, [r4, o_SoundChannel_release]
	muls r5, r0
	lsrs r5, 8
	ldrb r0, [r4, o_SoundChannel_iev]
	cmp r5, r0
	bhi .L_081DD006
.L_081DCFC8:
	ldrb r5, [r4, o_SoundChannel_iev]
	cmp r5, 0
	beq .L_081DCFB0
	movs r0, 0x4
	orrs r6, r0
	strb r6, [r4, o_SoundChannel_status]
	b .L_081DD006
.L_081DCFD6:
	movs r2, 0x3
	ands r2, r6
	cmp r2, 0x2
	bne .L_081DCFF4
	ldrb r0, [r4, o_SoundChannel_decay]
	muls r5, r0
	lsrs r5, 8
	ldrb r0, [r4, o_SoundChannel_sustain]
	cmp r5, r0
	bhi .L_081DD006
	adds r5, r0, 0
	beq .L_081DCFC8
	subs r6, 0x1
	strb r6, [r4, o_SoundChannel_status]
	b .L_081DD006
.L_081DCFF4:
	cmp r2, 0x3
	bne .L_081DD006
.L_081DCFF8:
	ldrb r0, [r4, o_SoundChannel_attack]
	adds r5, r0
	cmp r5, 0xFF
	bcc .L_081DD006
	movs r5, 0xFF
	subs r6, 0x1
	strb r6, [r4, o_SoundChannel_status]
.L_081DD006:
	strb r5, [r4, o_SoundChannel_ev]
	ldr r0, [sp, 0x18]
	ldrb r0, [r0, o_SoundChannel_release]
	adds r0, 0x1
	muls r0, r5
	lsrs r5, r0, 4
	ldrb r0, [r4, o_SoundChannel_rightVolume]
	ldrb r1, [r4, o_SoundChannel_leftVolume]
	adds r0, r1
	muls r0, r5
	lsrs r0, 9
	strb r0, [r4, o_SoundChannel_er]
	movs r0, 0x10
	ands r0, r6
	str r0, [sp, 0x10]
	beq .L_081DD03A
	adds r0, r3, 0
	adds r0, 0x10
	ldr r1, [r3, 0x8]
	adds r0, r1
	str r0, [sp, 0xC]
	ldr r0, [r3, 0xC]
	subs r0, r1
	str r0, [sp, 0x10]
.L_081DD03A:
	ldr r5, [sp, 0x8]
	ldr r2, [r4, o_SoundChannel_ct]
	ldr r3, [r4, o_SoundChannel_cp]
	adr r0, .L_081DD044
	bx r0
	.arm
.L_081DD044:
	str r8, [sp]
	ldrb r10, [r4, o_SoundChannel_er]
	lsl r10, r10, 16
	ldrb r0, [r4, o_SoundChannel_type]
	tst r0, 0x8
	beq .LMixInterpolated
.LMixFixedOuter:
	cmp r2, 0x4
	ble .LMixFixedTail
	subs r2, r2, r8
	movgt lr, 0
	bgt .LMixFixedBlock
	mov lr, r8
	add r2, r2, r8
	sub r8, r2, 0x4
	sub lr, lr, r8
	ands r2, r2, 0x3
	moveq r2, 0x4
.LMixFixedBlock:
	ldr r6, [r5]
.LMixFixedSample:
	ldrsb r0, [r3], 0x1
	mul r1, r10, r0
	bic r1, r1, 0xFF0000
	add r6, r1, r6, ror 8
	adds r5, r5, 0x40000000
	bcc .LMixFixedSample
	str r6, [r5], 0x4
	subs r8, r8, 0x4
	bgt .LMixFixedBlock
	adds r8, r8, lr
	beq .LMixStoreChannel
.LMixFixedTail:
	ldr r6, [r5]
.LMixFixedTailSample:
	ldrsb r0, [r3], 0x1
	mul r1, r10, r0
	bic r1, r1, 0xFF0000
	add r6, r1, r6, ror 8
	subs r2, r2, 0x1
	beq .LMixFixedEnd
.LMixFixedTailNext:
	adds r5, r5, 0x40000000
	bcc .LMixFixedTailSample
	str r6, [r5], 0x4
	subs r8, r8, 0x4
	bgt .LMixFixedOuter
	b .LMixStoreChannel
.LMixInterpolatedEnd:
	ldr r0, [sp, 0x18]
	cmp r0, 0
	beq .LMixInterpolatedStop
	ldr r3, [sp, 0x14]
	rsb r9, r2, 0
.LMixInterpolatedLoop:
	adds r2, r0, r2
	bgt .LMixInterpolatedReload
	sub r9, r9, r0
	b .LMixInterpolatedLoop
.LMixInterpolatedStop:
	ldmia sp!, {r4, r12}
	mov r2, 0
	b .LMixChannelStopped
.LMixFixedEnd:
	ldr r2, [sp, 0x10]
	cmp r2, 0
	ldrne r3, [sp, 0xC]
	bne .LMixFixedTailNext
.LMixChannelStopped:
	strb r2, [r4, o_SoundChannel_status]
	mov r0, r5, lsr 30
	bic r5, r5, 0xC0000000
	rsb r0, r0, 0x3
	mov r0, r0, lsl 3
	mov r6, r6, ror r0
	str r6, [r5], 0x4
	b .LMixDone
.LMixInterpolated:
	stmdb sp!, {r4, r12}
	ldr lr, [r4, o_SoundChannel_fw]
	ldr r1, [r4, o_SoundChannel_freq]
	mul r4, r12, r1
	ldrsb r0, [r3]
	ldrsb r1, [r3, 0x1]!
	sub r1, r1, r0
.LMixInterpolatedBlock:
	ldr r6, [r5]
.LMixInterpolatedSample:
	mul r9, lr, r1
	add r9, r0, r9, asr 23
	mul r12, r10, r9
	bic r12, r12, 0xFF0000
	add r6, r12, r6, ror 8
	add lr, lr, r4
	movs r9, lr, lsr 23
	beq .LMixInterpolatedNext
	bic lr, lr, 0x3F800000
	subs r2, r2, r9
	ble .LMixInterpolatedEnd
	subs r9, r9, 0x1
	addeq r0, r0, r1
.LMixInterpolatedReload:
	ldrsbne r0, [r3, r9]!
	ldrsb r1, [r3, 0x1]!
	sub r1, r1, r0
.LMixInterpolatedNext:
	adds r5, r5, 0x40000000
	bcc .LMixInterpolatedSample
	str r6, [r5], 0x4
	subs r8, r8, 0x4
	bgt .LMixInterpolatedBlock
	sub r3, r3, 0x1
	ldmia sp!, {r4, r12}
	str lr, [r4, o_SoundChannel_fw]
.LMixStoreChannel:
	str r2, [r4, o_SoundChannel_ct]
	str r3, [r4, o_SoundChannel_cp]
.LMixDone:
	ldr r8, [sp]
	add r0, pc, 0x1
	bx r0
	.thumb
.L_081DD240:
	ldr r0, [sp, 0x4]
	subs r0, 1
	ble .L_081DD24A
	adds r4, SoundChannel_size
	b .LSoundMainRAM_ChanLoop
.L_081DD24A:
	ldr r0, [sp, 0x18]
	ldr r3, =ID_NUMBER
	str r3, [r0]
	add sp, 0x1C
	pop {r0-r7}
	mov r8, r0
	mov r9, r1
	mov r10, r2
	mov r11, r3
	pop {r3}
.L_081DD25E:
	bx r3
	.pool
	thumb_func_end SoundMainRAM

