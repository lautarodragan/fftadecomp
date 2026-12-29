@ crt0.s of the AGB SDK as linked into FFTA: the ARM start-up code and the
@ interrupt dispatcher, [0x080000C0, 0x08000254).
@
@ Original assembly: crt0.s is hand-written assembly in Nintendo's AGB SDK
@ (start-up and intr_main), the same object pret/pokeruby keeps as
@ src/crt0.s (5784633ce4ef7ade1a7f2d2d0c288e3d5e6cdd7f) and SAT-R/sa2 as chao_garden/asm/crt0.s; those
@ repositories have no license file: authorship retained, no license grant
@ inferred. Written against the ROM; cross-checked with the step-1 crt0.s of
@ the ffta-decomp attempt. FFTA uses the start-up as is (IRQ stack
@ 0x03007FA0, System stack 0x03007EC0) and the SDK's two-path intr_main
@ variant with its own priority order: timer 0, V-blank, timer 1 and
@ timer 2 run with the interrupt mask from gInterruptEnable (nesting
@ allowed); timer 3/serial, H-blank and V-count run with REG_IE = 0; a Game
@ Pak interrupt silences sound and halts.

	.syntax unified
	.text
	.arm

	.global start
	.type start, function
start:						@ 0x080000C0
	mov	r0, #0x12			@ IRQ mode
	msr	cpsr_fc, r0
	ldr	sp, .Lsp_irq
	mov	r0, #0x1F			@ System mode
	msr	cpsr_fc, r0
	ldr	sp, .Lsp_sys
	ldr	r1, .Lintr_vector
	adr	r0, intr_main
	str	r0, [r1]
	ldr	r1, .LAgbMain
	mov	lr, pc
	bx	r1
	b	start

.Lsp_sys:
	.4byte	0x03007EC0
.Lsp_irq:
	.4byte	0x03007FA0

	.global intr_main
	.type intr_main, function
intr_main:					@ 0x080000FC
	mov	r3, #0x04000000
	add	r3, r3, #0x200
	ldr	r2, [r3]
	lsl	r1, r2, #16
	lsr	r1, r1, #16			@ r1 = REG_IE
	mrs	r0, spsr
	stmfd	sp!, {r0, r1, r3, lr}
	and	r1, r2, r2, lsr #16		@ r1 = REG_IE & REG_IF
	mov	r2, #0
	ands	r0, r1, #0x0008			@ timer 0
	bne	.Lintr_ram_mask
	add	r2, r2, #4
	ands	r0, r1, #0x00C0			@ timer 3, serial
	bne	.Lintr_no_nest
	add	r2, r2, #4
	ands	r0, r1, #0x0001			@ V-blank
	bne	.Lintr_ram_mask
	add	r2, r2, #4
	ands	r0, r1, #0x0002			@ H-blank
	bne	.Lintr_no_nest
	add	r2, r2, #4
	ands	r0, r1, #0x0004			@ V-count
	bne	.Lintr_no_nest
	add	r2, r2, #4
	ands	r0, r1, #0x0010			@ timer 1
	bne	.Lintr_ram_mask
	add	r2, r2, #4
	ands	r0, r1, #0x0020			@ timer 2
	bne	.Lintr_ram_mask
	ands	r0, r1, #0x2000			@ Game Pak
	beq	.Lintr_ram_mask
	mov	r2, #0
	strbne	r2, [r3, #-0x17C]		@ 0x04000084 = 0
	ldr	r1, .Lintr_mask_a
	ldr	r2, [r1]
1:	bl	1b

.Lintr_ram_mask:				@ 0x0800018C
	strh	r0, [r3, #2]			@ acknowledge in REG_IF
	ldr	r0, .Lintr_mask_b
	ldr	r1, [r0]
	strh	r1, [r3]			@ REG_IE = mask from IWRAM
	mrs	r3, cpsr
	bic	r3, r3, #0xDF
	orr	r3, r3, #0x1F			@ System mode, IRQs enabled
	msr	cpsr_fc, r3
	ldr	r1, .Lintr_table_a
	add	r1, r1, r2
	ldr	r0, [r1]
	stmfd	sp!, {lr}
	adr	lr, .Lintr_ram_mask_ret
	bx	r0
.Lintr_ram_mask_ret:
	ldmfd	sp!, {lr}
	mrs	r3, cpsr
	bic	r3, r3, #0xDF
	orr	r3, r3, #0x92			@ IRQ mode, IRQs disabled
	msr	cpsr_fc, r3
	ldmfd	sp!, {r0, r1, r3, lr}
	msr	spsr_fc, r0
	bx	lr

.Lintr_no_nest:					@ 0x080001E4
	strh	r0, [r3, #2]			@ acknowledge in REG_IF
	mov	r1, #0
	strh	r1, [r3]			@ REG_IE = 0
	mrs	r3, cpsr
	bic	r3, r3, #0xDF
	orr	r3, r3, #0x1F			@ System mode, IRQs enabled
	msr	cpsr_fc, r3
	ldr	r1, .Lintr_table_b
	add	r1, r1, r2
	ldr	r0, [r1]
	stmfd	sp!, {lr}
	adr	lr, .Lintr_no_nest_ret
	bx	r0
.Lintr_no_nest_ret:
	ldmfd	sp!, {lr}
	mrs	r3, cpsr
	bic	r3, r3, #0xDF
	orr	r3, r3, #0x92			@ IRQ mode, IRQs disabled
	msr	cpsr_fc, r3
	ldmfd	sp!, {r0, r1, r3, lr}
	strh	r1, [r3]			@ restore REG_IE
	msr	spsr_fc, r0
	bx	lr

.Lintr_vector:
	.4byte	0x03007FFC			@ BIOS IRQ handler pointer
.LAgbMain:
	.4byte	AgbMain				@ Thumb entry (0x08000255)
.Lintr_mask_a:
	.4byte	gInterruptEnable
.Lintr_mask_b:
	.4byte	gInterruptEnable
.Lintr_table_a:
	.4byte	gIntrTable
.Lintr_table_b:
	.4byte	gIntrTable
