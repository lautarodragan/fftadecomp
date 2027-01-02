/* 0x08144D94 TrackStop */
@ MPlayMain and TrackStop, [0x08144B2C, 0x08144DD8).
@
@ Original assembly of the MusicPlayer2000 (m4a) sound driver library: the
@ routines were hand-written assembly in the SDK object (m4a_1.s), not C.
@ Adapted from pret/pokeruby 5784633ce4ef7ade1a7f2d2d0c288e3d5e6cdd7f src/libs/m4a_1.s; that repository has no
@ license file: authorship retained, no license grant inferred.
@ FFTA links an older revision of the library; the differences from the
@ reference are listed below and were established against the ROM.
@ * identical to the reference.

	.include "libraries/m4a/m4a_1.inc"

	.syntax unified
	.text

	thumb_func_start MPlayMain
MPlayMain:
	ldr r2, .Llt2_ID_NUMBER
	ldr r3, [r0, o_MusicPlayerInfo_ident]
	cmp r2, r3
	beq .L_081DD82E
	bx lr
.L_081DD82E:
	adds r3, 0x1
	str r3, [r0, o_MusicPlayerInfo_ident]
	push {r0,lr}
	ldr r3, [r0, o_MusicPlayerInfo_func]
	cmp r3, 0
	beq .L_081DD840
	ldr r0, [r0, o_MusicPlayerInfo_intp]
	bl .Lcall_r3
.L_081DD840:
	pop {r0}
	push {r4-r7}
	mov r4, r8
	mov r5, r9
	mov r6, r10
	mov r7, r11
	push {r4-r7}
	adds r7, r0, 0
	ldr r0, [r7, o_MusicPlayerInfo_status]
	cmp r0, 0
	bge .L_081DD858
	b .L_081DDA6C
.L_081DD858:
	ldr r0, .Llt2_SOUND_INFO_PTR
	ldr r0, [r0]
	mov r8, r0
	adds r0, r7, 0
	bl FadeOutBody
	ldr r0, [r7, o_MusicPlayerInfo_status]
	cmp r0, 0
	bge .L_081DD86C
	b .L_081DDA6C
.L_081DD86C:
	ldrh r0, [r7, o_MusicPlayerInfo_tempoC]
	ldrh r1, [r7, o_MusicPlayerInfo_tempoI]
	adds r0, r1
	b .L_081DD9BC
.L_081DD874:
	ldrb r6, [r7, o_MusicPlayerInfo_trackCount]
	ldr r5, [r7, o_MusicPlayerInfo_tracks]
	movs r3, 0x1
	movs r4, 0
.L_081DD87C:
	ldrb r0, [r5]
	movs r1, 0x80
	tst r1, r0
	bne .L_081DD886
	b .L_081DD998
.L_081DD886:
	mov r10, r3
	orrs r4, r3
	mov r11, r4
	ldr r4, [r5, o_MusicPlayerTrack_chan]
	cmp r4, 0
	beq .L_081DD8BA
.L_081DD892:
	ldrb r1, [r4]
	movs r0, 0xC7
	tst r0, r1
	beq .L_081DD8AE
	ldrb r0, [r4, 0x10]
	cmp r0, 0
	beq .L_081DD8B4
	subs r0, 0x1
	strb r0, [r4, 0x10]
	bne .L_081DD8B4
	movs r0, 0x40
	orrs r1, r0
	strb r1, [r4]
	b .L_081DD8B4
.L_081DD8AE:
	adds r0, r4, 0
	bl ClearChain
.L_081DD8B4:
	ldr r4, [r4, 0x34]
	cmp r4, 0
	bne .L_081DD892
.L_081DD8BA:
	ldrb r3, [r5, o_MusicPlayerTrack_flags]
	movs r0, 0x40
	tst r0, r3
	beq .L_081DD938
	adds r0, r5, 0
	bl Clear64byte
	movs r0, 0x80
	strb r0, [r5]
	movs r0, 0x2
	strb r0, [r5, o_MusicPlayerTrack_bendRange]
	movs r0, 0x40
	strb r0, [r5, o_MusicPlayerTrack_volX]
	movs r0, 0x16
	strb r0, [r5, o_MusicPlayerTrack_lfoSpeed]
	movs r0, 0x1
	adds r1, r5, 0x6
	strb r0, [r1, o_MusicPlayerTrack_ToneData_type - 0x6]
	b .L_081DD938
.L_081DD8E0:
	ldr r2, [r5, o_MusicPlayerTrack_cmdPtr]
	ldrb r1, [r2]
	cmp r1, 0x80
	bhs .L_081DD8EC
	ldrb r1, [r5, o_MusicPlayerTrack_runningStatus]
	b .L_081DD8F6
.L_081DD8EC:
	adds r2, 0x1
	str r2, [r5, o_MusicPlayerTrack_cmdPtr]
	cmp r1, 0xBD
	bcc .L_081DD8F6
	strb r1, [r5, o_MusicPlayerTrack_runningStatus]
.L_081DD8F6:
	cmp r1, 0xCF
	bcc .L_081DD90C
	mov r0, r8
	ldr r3, [r0, o_SoundInfo_plynote]
	adds r0, r1, 0
	subs r0, 0xCF
	adds r1, r7, 0
	adds r2, r5, 0
	bl .Lcall_r3
	b .L_081DD938
.L_081DD90C:
	cmp r1, 0xB0
	bls .L_081DD92E
	adds r0, r1, 0
	subs r0, 0xB1
	strb r0, [r7, o_MusicPlayerInfo_cmd]
	mov r3, r8
	ldr r3, [r3, o_SoundInfo_MPlayJumpTable]
	lsls r0, 2
	ldr r3, [r3, r0]
	adds r0, r7, 0
	adds r1, r5, 0
	bl .Lcall_r3
	ldrb r0, [r5, o_MusicPlayerTrack_flags]
	cmp r0, 0
	beq .L_081DD994
	b .L_081DD938
.L_081DD92E:
	ldr r0, .Llt_gClockTable
	subs r1, 0x80
	adds r1, r0
	ldrb r0, [r1]
	strb r0, [r5, o_MusicPlayerTrack_wait]
.L_081DD938:
	ldrb r0, [r5, o_MusicPlayerTrack_wait]
	cmp r0, 0
	beq .L_081DD8E0
	subs r0, 0x1
	strb r0, [r5, o_MusicPlayerTrack_wait]
	ldrb r1, [r5, o_MusicPlayerTrack_lfoSpeed]
	cmp r1, 0
	beq .L_081DD994
	ldrb r0, [r5, o_MusicPlayerTrack_mod]
	cmp r0, 0
	beq .L_081DD994
	ldrb r0, [r5, o_MusicPlayerTrack_lfoDelayC]
	cmp r0, 0
	beq .L_081DD95A
	subs r0, 0x1
	strb r0, [r5, o_MusicPlayerTrack_lfoDelayC]
	b .L_081DD994
.L_081DD95A:
	ldrb r0, [r5, o_MusicPlayerTrack_lfoSpeedC]
	adds r0, r1
	strb r0, [r5, o_MusicPlayerTrack_lfoSpeedC]
	adds r1, r0, 0
	subs r0, 0x40
	lsls r0, 24
	bpl .L_081DD96E
	lsls r2, r1, 24
	asrs r2, 24
	b .L_081DD972
.L_081DD96E:
	movs r0, 0x80
	subs r2, r0, r1
.L_081DD972:
	ldrb r0, [r5, o_MusicPlayerTrack_mod]
	muls r0, r2
	asrs r2, r0, 6
	ldrb r0, [r5, o_MusicPlayerTrack_modM]
	eors r0, r2
	lsls r0, 24
	beq .L_081DD994
	strb r2, [r5, o_MusicPlayerTrack_modM]
	ldrb r0, [r5]
	ldrb r1, [r5, o_MusicPlayerTrack_modT]
	cmp r1, 0
	bne .L_081DD98E
	movs r1, 0xC
	b .L_081DD990
.L_081DD98E:
	movs r1, 0x3
.L_081DD990:
	orrs r0, r1
	strb r0, [r5, o_MusicPlayerTrack_flags]
.L_081DD994:
	mov r3, r10
	mov r4, r11
.L_081DD998:
	subs r6, 0x1
	ble .L_081DD9A4
	movs r0, 0x50
	adds r5, r0
	lsls r3, 1
	b .L_081DD87C
.L_081DD9A4:
	ldr r0, [r7, o_MusicPlayerInfo_clock]
	adds r0, 0x1
	str r0, [r7, o_MusicPlayerInfo_clock]
	cmp r4, 0
	bne .L_081DD9B6
	movs r0, 0x80
	lsls r0, 24
	str r0, [r7, o_MusicPlayerInfo_status]
	b .L_081DDA6C
.L_081DD9B6:
	str r4, [r7, o_MusicPlayerInfo_status]
	ldrh r0, [r7, o_MusicPlayerInfo_tempoC]
	subs r0, 0x96
.L_081DD9BC:
	strh r0, [r7, o_MusicPlayerInfo_tempoC]
	cmp r0, 0x96
	bcc .L_081DD9C4
	b .L_081DD874
.L_081DD9C4:
	ldrb r2, [r7, o_MusicPlayerInfo_trackCount]
	ldr r5, [r7, o_MusicPlayerInfo_tracks]
.L_081DD9C8:
	ldrb r0, [r5, o_MusicPlayerTrack_flags]
	movs r1, 0x80
	tst r1, r0
	beq .L_081DDA62
	movs r1, 0xF
	tst r1, r0
	beq .L_081DDA62
	mov r9, r2
	adds r0, r7, 0
	adds r1, r5, 0
	bl TrkVolPitSet
	ldr r4, [r5, o_MusicPlayerTrack_chan]
	cmp r4, 0
	beq .L_081DDA58
.L_081DD9E6:
	ldrb r1, [r4, o_SoundChannel_status]
	movs r0, 0xC7
	tst r0, r1
	bne .L_081DD9F6
	adds r0, r4, 0
	bl ClearChain
	b .L_081DDA52
.L_081DD9F6:
	ldrb r0, [r4, o_SoundChannel_type]
	movs r6, 0x7
	ands r6, r0
	ldrb r3, [r5, o_MusicPlayerTrack_flags]
	movs r0, 0x3
	tst r0, r3
	beq .L_081DDA14
	bl ChnVolSetAsm
	cmp r6, 0
	beq .L_081DDA14
	ldrb r0, [r4, o_CgbChannel_mo]
	movs r1, 0x1
	orrs r0, r1
	strb r0, [r4, o_CgbChannel_mo]
.L_081DDA14:
	ldrb r3, [r5, o_MusicPlayerTrack_flags]
	movs r0, 0xC
	tst r0, r3
	beq .L_081DDA52
	ldrb r1, [r4, o_SoundChannel_ky]
	movs r0, 0x8
	ldrsb r0, [r5, r0]
	adds r2, r1, r0
	bpl .L_081DDA28
	movs r2, 0
.L_081DDA28:
	cmp r6, 0
	beq .L_081DDA46
	mov r0, r8
	ldr r3, [r0, o_SoundInfo_MidiKeyToCgbFreq]
	adds r1, r2, 0
	ldrb r2, [r5, o_MusicPlayerTrack_pitM]
	adds r0, r6, 0
	bl .Lcall_r3
	str r0, [r4, o_CgbChannel_fr]
	ldrb r0, [r4, o_CgbChannel_mo]
	movs r1, 0x2
	orrs r0, r1
	strb r0, [r4, o_CgbChannel_mo]
	b .L_081DDA52
.L_081DDA46:
	adds r1, r2, 0
	ldrb r2, [r5, o_MusicPlayerTrack_pitM]
	ldr r0, [r4, o_SoundChannel_wav]
	bl MidiKeyToFreq
	str r0, [r4, o_SoundChannel_freq]
.L_081DDA52:
	ldr r4, [r4, o_SoundChannel_np]
	cmp r4, 0
	bne .L_081DD9E6
.L_081DDA58:
	ldrb r0, [r5, o_MusicPlayerTrack_flags]
	movs r1, 0xF0
	ands r0, r1
	strb r0, [r5, o_MusicPlayerTrack_flags]
	mov r2, r9
.L_081DDA62:
	subs r2, 0x1
	ble .L_081DDA6C
	movs r0, 0x50
	adds r5, r0
	bgt .L_081DD9C8
.L_081DDA6C:
	ldr r0, .Llt2_ID_NUMBER
	str r0, [r7, o_MusicPlayerInfo_ident]
	pop {r0-r7}
	mov r8, r0
	mov r9, r1
	mov r10, r2
	mov r11, r3
	pop {r3}

.Lcall_r3:
	bx r3

	.align 2, 0
.Llt_gClockTable:     .word gClockTable
.Llt2_SOUND_INFO_PTR: .word SOUND_INFO_PTR
.Llt2_ID_NUMBER:      .word ID_NUMBER
	thumb_func_end MPlayMain

	thumb_func_start TrackStop
TrackStop:
	push {r4-r6,lr}
	adds r5, r1, 0
	ldrb r1, [r5, o_MusicPlayerTrack_flags]
	movs r0, 0x80
	tst r0, r1
	beq .LTrackStop_Done
	ldr r4, [r5, o_MusicPlayerTrack_chan]
	cmp r4, 0
	beq .LTrackStop_3
	movs r6, 0
.LTrackStop_Loop:
	ldrb r0, [r4, o_SoundChannel_status]
	cmp r0, 0
	beq .LTrackStop_2
	ldrb r0, [r4, o_SoundChannel_type]
	movs r3, 0x7
	ands r0, r3
	beq .LTrackStop_1
	ldr r3, =SOUND_INFO_PTR
	ldr r3, [r3]
	ldr r3, [r3, o_SoundInfo_CgbOscOff]
	bl .Lcall_r3
.LTrackStop_1:
	strb r6, [r4, o_SoundChannel_status]
.LTrackStop_2:
	str r6, [r4, o_SoundChannel_track]
	ldr r4, [r4, o_SoundChannel_np]
	cmp r4, 0
	bne .LTrackStop_Loop
.LTrackStop_3:
	str r4, [r5, o_MusicPlayerTrack_chan]
.LTrackStop_Done:
	pop {r4-r6}
	pop {r0}
	bx r0
	.pool
	thumb_func_end TrackStop

