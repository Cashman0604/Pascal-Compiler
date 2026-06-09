	.file	"graph1.c"
	.text
	.section	.rodata
.LC5:
	.string	" "
.LC6:
	.string	"*"
	.text
	.globl	graph1
	.type	graph1, @function
graph1:
.LFB0:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$48, %rsp
	movl	$0, -24(%rbp)
	jmp	.L2
.L4:
	cvtsi2sdl	-24(%rbp), %xmm1
	movsd	.LC0(%rip), %xmm0
	mulsd	%xmm1, %xmm0
	movsd	%xmm0, -16(%rbp)
	movsd	-16(%rbp), %xmm0
	movq	.LC1(%rip), %xmm1
	xorpd	%xmm1, %xmm0
	call	exp@PLT
	movsd	%xmm0, -40(%rbp)
	movsd	-16(%rbp), %xmm1
	movsd	.LC2(%rip), %xmm0
	mulsd	%xmm1, %xmm0
	call	sin@PLT
	mulsd	-40(%rbp), %xmm0
	movsd	%xmm0, -8(%rbp)
	movsd	-8(%rbp), %xmm1
	movsd	.LC3(%rip), %xmm0
	mulsd	%xmm1, %xmm0
	call	round@PLT
	movsd	.LC4(%rip), %xmm1
	addsd	%xmm1, %xmm0
	cvttsd2sil	%xmm0, %eax
	movl	%eax, -20(%rbp)
.L3:
	leaq	.LC5(%rip), %rdi
	call	write@PLT
	subl	$1, -20(%rbp)
	cmpl	$0, -20(%rbp)
	jg	.L3
	leaq	.LC6(%rip), %rdi
	call	writeln@PLT
	addl	$1, -24(%rbp)
.L2:
	cmpl	$32, -24(%rbp)
	jle	.L4
	nop
	nop
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE0:
	.size	graph1, .-graph1
	.section	.rodata
	.align 8
.LC0:
	.long	0
	.long	1068498944
	.align 16
.LC1:
	.long	0
	.long	-2147483648
	.long	0
	.long	0
	.align 8
.LC2:
	.long	4028335726
	.long	1075388921
	.align 8
.LC3:
	.long	0
	.long	1077936128
	.align 8
.LC4:
	.long	0
	.long	1078001664
	.ident	"GCC: (Ubuntu 9.4.0-1ubuntu1~20.04.2) 9.4.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	 1f - 0f
	.long	 4f - 1f
	.long	 5
0:
	.string	 "GNU"
1:
	.align 8
	.long	 0xc0000002
	.long	 3f - 2f
2:
	.long	 0x3
3:
	.align 8
4:
