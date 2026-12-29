@ ply_note, [0x08144E08, 0x08145008).
@
@ Original assembly of the MusicPlayer2000 (m4a) sound driver library: the
@ routines were hand-written assembly in the SDK object (m4a_1.s), not C.
@ Adapted from pret/pokeruby 5784633ce4ef7ade1a7f2d2d0c288e3d5e6cdd7f src/libs/m4a_1.s; that repository has no
@ license file: authorship retained, no license grant inferred.
@ FFTA links an older revision of the library; the differences from the
@ reference are listed below and were established against the ROM.
@ * the else branch does not copy the track pseudo-echo word
@   (MusicPlayerTrack +0x3C) into the channel.

	.include "libraries/m4a/m4a_1.inc"

	.syntax unified
	.text

	thumb_func_start ply_note
ply_note:
	push {r4-r7,lr}
	mov r4, r8
	mov r5, r9
	mov r6, r10
	mov r7, r11
	push {r4-r7}
	sub sp, 0x18
	str r1, [sp]
	adds r5, r2, 0
	ldr r1, =SOUND_INFO_PTR
	ldr r1, [r1]
	str r1, [sp, 0x4]
	ldr r1, =gClockTable
	adds r0, r1
	ldrb r0, [r0]
	strb r0, [r5, o_MusicPlayerTrack_gateTime]
	ldr r3, [r5, o_MusicPlayerTrack_cmdPtr]
	ldrb r0, [r3]
	cmp r0, 0x80
	bhs .L_081DDB46
	strb r0, [r5, o_MusicPlayerTrack_key]
	adds r3, 0x1
	ldrb r0, [r3]
	cmp r0, 0x80
	bhs .L_081DDB44
	strb r0, [r5, o_MusicPlayerTrack_velocity]
	adds r3, 0x1
	ldrb r0, [r3]
	cmp r0, 0x80
	bhs .L_081DDB44
	ldrb r1, [r5, o_MusicPlayerTrack_gateTime]
	adds r1, r0
	strb r1, [r5, o_MusicPlayerTrack_gateTime]
	adds r3, 0x1
.L_081DDB44:
	str r3, [r5, o_MusicPlayerTrack_cmdPtr]
.L_081DDB46:
	movs r0, 0
	str r0, [sp, 0x14]
	adds r4, r5, 0
	adds r4, o_MusicPlayerTrack_ToneData_type
	ldrb r2, [r4]
	movs r0, TONEDATA_TYPE_RHY | TONEDATA_TYPE_SPL
	tst r0, r2
	beq .L_081DDB98
	ldrb r3, [r5, o_MusicPlayerTrack_key]
	movs r0, TONEDATA_TYPE_SPL
	tst r0, r2
	beq .L_081DDB66
	ldr r1, [r5, o_MusicPlayerTrack_ToneData_keySplitTable]
	adds r1, r3
	ldrb r0, [r1]
	b .L_081DDB68
.L_081DDB66:
	adds r0, r3, 0
.L_081DDB68:
	lsls r1, r0, 1
	adds r1, r0
	lsls r1, 2
	ldr r0, [r5, o_MusicPlayerTrack_ToneData_wav]
	adds r1, r0
	mov r9, r1
	mov r6, r9
	ldrb r1, [r6]
	movs r0, 0xC0
	tst r0, r1
	beq .L_081DDB80
	b .L_081DDCEA
.L_081DDB80:
	movs r0, 0x80
	tst r0, r2
	beq .L_081DDB9C
	ldrb r1, [r6, 0x3]
	movs r0, 0x80
	tst r0, r1
	beq .L_081DDB94
	subs r1, 0xC0
	lsls r1, 1
	str r1, [sp, 0x14]
.L_081DDB94:
	ldrb r3, [r6, 0x1]
	b .L_081DDB9C
.L_081DDB98:
	mov r9, r4
	ldrb r3, [r5, 0x5]
.L_081DDB9C:
	str r3, [sp, 0x8]
	ldr r6, [sp]
	ldrb r1, [r6, 0x9]
	ldrb r0, [r5, 0x1D]
	adds r0, r1
	cmp r0, 0xFF
	bls .L_081DDBAC
	movs r0, 0xFF
.L_081DDBAC:
	str r0, [sp, 0x10]
	mov r6, r9
	ldrb r0, [r6]
	movs r6, 0x7
	ands r6, r0
	str r6, [sp, 0xC]
	beq .L_081DDBEC
	ldr r0, [sp, 0x4]
	ldr r4, [r0, 0x1C]
	cmp r4, 0
	bne .L_081DDBC4
	b .L_081DDCEA
.L_081DDBC4:
	subs r6, 0x1
	lsls r0, r6, 6
	adds r4, r0
	ldrb r1, [r4]
	movs r0, 0xC7
	tst r0, r1
	beq .L_081DDC40
	movs r0, 0x40
	tst r0, r1
	bne .L_081DDC40
	ldrb r1, [r4, 0x13]
	ldr r0, [sp, 0x10]
	cmp r1, r0
	bcc .L_081DDC40
	beq .L_081DDBE4
	b .L_081DDCEA
.L_081DDBE4:
	ldr r0, [r4, 0x2C]
	cmp r0, r5
	bcs .L_081DDC40
	b .L_081DDCEA
.L_081DDBEC:
	ldr r6, [sp, 0x10]
	adds r7, r5, 0
	movs r2, 0
	mov r8, r2
	ldr r4, [sp, 0x4]
	ldrb r3, [r4, 0x6]
	adds r4, 0x50
.L_081DDBFA:
	ldrb r1, [r4]
	movs r0, 0xC7
	tst r0, r1
	beq .L_081DDC40
	movs r0, 0x40
	tst r0, r1
	beq .L_081DDC14
	cmp r2, 0
	bne .L_081DDC18
	adds r2, 0x1
	ldrb r6, [r4, 0x13]
	ldr r7, [r4, 0x2C]
	b .L_081DDC32
.L_081DDC14:
	cmp r2, 0
	bne .L_081DDC34
.L_081DDC18:
	ldrb r0, [r4, 0x13]
	cmp r0, r6
	bcs .L_081DDC24
	adds r6, r0, 0
	ldr r7, [r4, 0x2C]
	b .L_081DDC32
.L_081DDC24:
	bhi .L_081DDC34
	ldr r0, [r4, 0x2C]
	cmp r0, r7
	bls .L_081DDC30
	adds r7, r0, 0
	b .L_081DDC32
.L_081DDC30:
	bcc .L_081DDC34
.L_081DDC32:
	mov r8, r4
.L_081DDC34:
	adds r4, 0x40
	subs r3, 0x1
	bgt .L_081DDBFA
	mov r4, r8
	cmp r4, 0
	beq .L_081DDCEA
.L_081DDC40:
	adds r0, r4, 0
	bl ClearChain
	movs r1, 0
	str r1, [r4, 0x30]
	ldr r3, [r5, 0x20]
	str r3, [r4, 0x34]
	cmp r3, 0
	beq .L_081DDC54
	str r4, [r3, 0x30]
.L_081DDC54:
	str r4, [r5, 0x20]
	str r5, [r4, 0x2C]
	ldrb r0, [r5, 0x1B]
	strb r0, [r5, 0x1C]
	cmp r0, r1
	beq .L_081DDC66
	adds r1, r5, 0
	bl clear_modM
.L_081DDC66:
	ldr r0, [sp]
	adds r1, r5, 0
	bl TrkVolPitSet
	ldr r0, [r5, 0x4]
	str r0, [r4, 0x10]
	ldr r0, [sp, 0x10]
	strb r0, [r4, 0x13]
	ldr r0, [sp, 0x8]
	strb r0, [r4, 0x8]
	ldr r0, [sp, 0x14]
	strb r0, [r4, 0x14]
	mov r6, r9
	ldrb r0, [r6]
	strb r0, [r4, 0x1]
	ldr r7, [r6, 0x4]
	str r7, [r4, 0x24]
	ldr r0, [r6, 0x8]
	str r0, [r4, 0x4]
	ldrh r0, [r5, 0x1E]
	strh r0, [r4, 0xC]
	bl ChnVolSetAsm
	ldrb r1, [r4, 0x8]
	movs r0, 0x8
	ldrsb r0, [r5, r0]
	adds r3, r1, r0
	bpl .L_081DDCA0
	movs r3, 0
.L_081DDCA0:
	ldr r6, [sp, 0xC]
	cmp r6, 0
	beq .L_081DDCCE
	mov r6, r9
	ldrb r0, [r6, 0x2]
	strb r0, [r4, 0x1E]
	ldrb r1, [r6, 0x3]
	movs r0, 0x80
	tst r0, r1
	bne .L_081DDCBA
	movs r0, 0x70
	tst r0, r1
	bne .L_081DDCBC
.L_081DDCBA:
	movs r1, 0x8
.L_081DDCBC:
	strb r1, [r4, 0x1F]
	ldrb r2, [r5, 0x9]
	adds r1, r3, 0
	ldr r0, [sp, 0xC]
	ldr r3, [sp, 0x4]
	ldr r3, [r3, 0x30]
	bl call_r3
	b .L_081DDCDC
.L_081DDCCE:
	ldrb r2, [r5, 0x9]
	adds r1, r3, 0
	adds r0, r7, 0
	bl MidiKeyToFreq
.L_081DDCDC:
	str r0, [r4, 0x20]
	movs r0, 0x80
	strb r0, [r4]
	ldrb r1, [r5]
	movs r0, 0xF0
	ands r0, r1
	strb r0, [r5]
.L_081DDCEA:
	add sp, 0x18
	pop {r0-r7}
	mov r8, r0
	mov r9, r1
	mov r10, r2
	mov r11, r3
	pop {r0}
	bx r0
	.pool
	thumb_func_end ply_note

