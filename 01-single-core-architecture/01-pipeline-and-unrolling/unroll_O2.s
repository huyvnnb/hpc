	.file	"unroll_test.c"
 # GNU C17 (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) version 14.2.0 (x86_64-w64-mingw32)
 #	compiled by GNU C version 14.2.0, GMP version 6.3.0, MPFR version 4.2.1, MPC version 1.3.1, isl version isl-0.27-GMP

 # GGC heuristics: --param ggc-min-expand=100 --param ggc-min-heapsize=131072
 # options passed: -mtune=generic -march=x86-64 -O2
	.text
	.p2align 4
	.globl	dot_unroll1
	.def	dot_unroll1;	.scl	2;	.type	32;	.endef
	.seh_proc	dot_unroll1
dot_unroll1:
	.seh_endprologue
 # unroll_test.c:41:     for (int i = 0; i < n; i++) {
	testl	%r8d, %r8d	 # n
	jle	.L4	 #,
	movslq	%r8d, %r8	 # n, _23
	xorl	%eax, %eax	 # ivtmp.18
 # unroll_test.c:40:     double s = 0.0;
	pxor	%xmm1, %xmm1	 # <retval>
	salq	$3, %r8	 #, _22
	.p2align 5
	.p2align 4
	.p2align 3
.L3:
 # unroll_test.c:42:         s += a[i] * b[i];
	movsd	(%rcx,%rax), %xmm0	 # MEM[(const double *)a_12(D) + ivtmp.18_24 * 1], MEM[(const double *)a_12(D) + ivtmp.18_24 * 1]
	mulsd	(%rdx,%rax), %xmm0	 # MEM[(const double *)b_13(D) + ivtmp.18_24 * 1], _7
 # unroll_test.c:41:     for (int i = 0; i < n; i++) {
	addq	$8, %rax	 #, ivtmp.18
 # unroll_test.c:42:         s += a[i] * b[i];
	addsd	%xmm0, %xmm1	 # _7, <retval>
 # unroll_test.c:41:     for (int i = 0; i < n; i++) {
	cmpq	%rax, %r8	 # ivtmp.18, _22
	jne	.L3	 #,
 # unroll_test.c:45: }
	movapd	%xmm1, %xmm0	 # <retval>,
	ret	
	.p2align 4,,10
	.p2align 3
.L4:
 # unroll_test.c:40:     double s = 0.0;
	pxor	%xmm1, %xmm1	 # <retval>
 # unroll_test.c:45: }
	movapd	%xmm1, %xmm0	 # <retval>,
	ret	
	.seh_endproc
	.p2align 4
	.globl	dot_unroll2
	.def	dot_unroll2;	.scl	2;	.type	32;	.endef
	.seh_proc	dot_unroll2
dot_unroll2:
	.seh_endprologue
 # unroll_test.c:50:     for (; i <= n - 2; i += 2) {
	cmpl	$1, %r8d	 #, n
	jle	.L11	 #,
	movl	%r8d, %r10d	 # n, _57
	leal	-2(%r8), %r11d	 #, _27
	xorl	%eax, %eax	 # ivtmp.40
	xorl	%r9d, %r9d	 # ivtmp.37
	shrl	%r10d	 # _57
	pxor	%xmm0, %xmm0	 # vect_s2_36.34
	.p2align 5
	.p2align 4
	.p2align 3
.L9:
 # unroll_test.c:52:         s2 += a[i + 1] * b[i + 1];
	movupd	(%rcx,%rax), %xmm1	 # MEM <const vector(2) double> [(const double *)a_31(D) + ivtmp.40_39 * 1], vect__14.32_62
	movupd	(%rdx,%rax), %xmm3	 # MEM <const vector(2) double> [(const double *)b_32(D) + ivtmp.40_39 * 1], tmp137
	addl	$1, %r9d	 #, ivtmp.37
	addq	$16, %rax	 #, ivtmp.40
	mulpd	%xmm3, %xmm1	 # tmp137, vect__14.32_62
 # unroll_test.c:52:         s2 += a[i + 1] * b[i + 1];
	addpd	%xmm1, %xmm0	 # vect__14.32_62, vect_s2_36.34
	cmpl	%r10d, %r9d	 # _57, ivtmp.37
	jb	.L9	 #,
	movl	%r11d, %eax	 # _27, _27
	movapd	%xmm0, %xmm1	 # vect_s2_36.34, s1
	unpckhpd	%xmm0, %xmm0	 # s2
	andl	$-2, %eax	 #, _27
	addl	$2, %eax	 #, i
.L8:
 # unroll_test.c:54:     for (; i < n; i++) s1 += a[i] * b[i]; // cleanup code
	cmpl	%r8d, %eax	 # n, i
	jge	.L10	 #,
 # unroll_test.c:54:     for (; i < n; i++) s1 += a[i] * b[i]; // cleanup code
	cltq
 # unroll_test.c:54:     for (; i < n; i++) s1 += a[i] * b[i]; // cleanup code
	movsd	(%rcx,%rax,8), %xmm2	 # *_42, *_42
	mulsd	(%rdx,%rax,8), %xmm2	 # *_44, _46
 # unroll_test.c:54:     for (; i < n; i++) s1 += a[i] * b[i]; // cleanup code
	addsd	%xmm2, %xmm1	 # _46, s1
.L10:
 # unroll_test.c:55:     return s1 + s2;
	addsd	%xmm1, %xmm0	 # s1, _29
 # unroll_test.c:56: }
	ret	
	.p2align 4,,10
	.p2align 3
.L11:
 # unroll_test.c:48:     double s1 = 0.0, s2 = 0.0;
	pxor	%xmm0, %xmm0	 # s2
 # unroll_test.c:49:     int i = 0;
	xorl	%eax, %eax	 # i
 # unroll_test.c:48:     double s1 = 0.0, s2 = 0.0;
	movapd	%xmm0, %xmm1	 #, s1
	jmp	.L8	 #
	.seh_endproc
	.p2align 4
	.globl	dot_unroll4
	.def	dot_unroll4;	.scl	2;	.type	32;	.endef
	.seh_proc	dot_unroll4
dot_unroll4:
	.seh_endprologue
 # unroll_test.c:61:     for (; i <= n - 4; i += 4) {
	cmpl	$3, %r8d	 #, n
	jle	.L18	 #,
	movl	%r8d, %r11d	 # n, _129
	pxor	%xmm3, %xmm3	 # vect_s4_74.61
	leal	-4(%r8), %r10d	 #, _115
	xorl	%eax, %eax	 # ivtmp.79
	shrl	$2, %r11d	 #, _129
	xorl	%r9d, %r9d	 # ivtmp.75
	movapd	%xmm3, %xmm2	 #, vect_s4_56.62
	.p2align 6
	.p2align 4
	.p2align 3
.L15:
 # unroll_test.c:65:         s4 += a[i + 3] * b[i + 3];
	movupd	(%rdx,%rax), %xmm1	 # MEM <const vector(2) double> [(const double *)b_50(D) + ivtmp.79_74 * 1], vect__28.60_103
	movupd	(%rcx,%rax), %xmm4	 # MEM <const vector(2) double> [(const double *)a_49(D) + ivtmp.79_74 * 1], tmp148
	addl	$1, %r9d	 #, ivtmp.75
	movupd	16(%rcx,%rax), %xmm5	 # MEM <const vector(2) double> [(const double *)a_49(D) + 16B + ivtmp.79_74 * 1], tmp150
	mulpd	%xmm4, %xmm1	 # tmp148, vect__28.60_103
 # unroll_test.c:65:         s4 += a[i + 3] * b[i + 3];
	addpd	%xmm1, %xmm2	 # vect__28.60_103, vect_s4_56.62
 # unroll_test.c:65:         s4 += a[i + 3] * b[i + 3];
	movupd	16(%rdx,%rax), %xmm1	 # MEM <const vector(2) double> [(const double *)b_50(D) + 16B + ivtmp.79_74 * 1], vect__28.60_102
	addq	$32, %rax	 #, ivtmp.79
	mulpd	%xmm5, %xmm1	 # tmp150, vect__28.60_102
 # unroll_test.c:65:         s4 += a[i + 3] * b[i + 3];
	addpd	%xmm1, %xmm3	 # vect__28.60_102, vect_s4_74.61
	cmpl	%r11d, %r9d	 # _129, ivtmp.75
	jb	.L15	 #,
 # unroll_test.c:68:     return (s1 + s2) + (s3 + s4);
	movapd	%xmm3, %xmm4	 # vect_s4_74.61, vect_s4_74.61
	movl	%r10d, %eax	 # _115, _115
	movapd	%xmm2, %xmm0	 # vect_s4_56.62, s1
	unpckhpd	%xmm4, %xmm4	 # vect_s4_74.61
	andl	$-4, %eax	 #, _115
	unpckhpd	%xmm2, %xmm2	 # s2
	addsd	%xmm4, %xmm3	 # _92, _134
	addl	$4, %eax	 #, i
.L14:
 # unroll_test.c:67:     for (; i < n; i++) s1 += a[i] * b[i]; // cleanup code
	cmpl	%eax, %r8d	 # i, n
	jle	.L16	 #,
	cltq
.L17:
 # unroll_test.c:67:     for (; i < n; i++) s1 += a[i] * b[i]; // cleanup code
	movsd	(%rcx,%rax,8), %xmm1	 # MEM[(const double *)a_49(D) + ivtmp.68_65 * 8], MEM[(const double *)a_49(D) + ivtmp.68_65 * 8]
	mulsd	(%rdx,%rax,8), %xmm1	 # MEM[(const double *)b_50(D) + ivtmp.68_65 * 8], _36
 # unroll_test.c:67:     for (; i < n; i++) s1 += a[i] * b[i]; // cleanup code
	addq	$1, %rax	 #, ivtmp.68
 # unroll_test.c:67:     for (; i < n; i++) s1 += a[i] * b[i]; // cleanup code
	addsd	%xmm1, %xmm0	 # _36, s1
 # unroll_test.c:67:     for (; i < n; i++) s1 += a[i] * b[i]; // cleanup code
	cmpl	%eax, %r8d	 # ivtmp.68, n
	jg	.L17	 #,
.L16:
 # unroll_test.c:68:     return (s1 + s2) + (s3 + s4);
	addsd	%xmm2, %xmm0	 # s2, _37
 # unroll_test.c:68:     return (s1 + s2) + (s3 + s4);
	addsd	%xmm3, %xmm0	 # _134, _47
 # unroll_test.c:69: }
	ret	
	.p2align 4,,10
	.p2align 3
.L18:
 # unroll_test.c:61:     for (; i <= n - 4; i += 4) {
	pxor	%xmm3, %xmm3	 # _134
 # unroll_test.c:60:     int i = 0;
	xorl	%eax, %eax	 # i
 # unroll_test.c:59:     double s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
	movapd	%xmm3, %xmm2	 #, s2
 # unroll_test.c:59:     double s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
	movapd	%xmm3, %xmm0	 # tmp22, s1
	jmp	.L14	 #
	.seh_endproc
	.section .rdata,"dr"
.LC2:
	.ascii "Memory allocation failed\12\0"
	.align 8
.LC12:
	.ascii "Unroll 1: %8llu cycles/run | result = %.17g\12\0"
	.align 8
.LC13:
	.ascii "Unroll 2: %8llu cycles/run | result = %.17g\12\0"
	.align 8
.LC14:
	.ascii "Unroll 4: %8llu cycles/run | result = %.17g\12\0"
	.section	.text.startup,"x"
	.p2align 4
	.globl	main
	.def	main;	.scl	2;	.type	32;	.endef
	.seh_proc	main
main:
	pushq	%rbp	 #
	.seh_pushreg	%rbp
	pushq	%rdi	 #
	.seh_pushreg	%rdi
	pushq	%rsi	 #
	.seh_pushreg	%rsi
	pushq	%rbx	 #
	.seh_pushreg	%rbx
	subq	$248, %rsp	 #,
	.seh_stackalloc	248
	movaps	%xmm6, 80(%rsp)	 #,
	.seh_savexmm	%xmm6, 80
	movaps	%xmm7, 96(%rsp)	 #,
	.seh_savexmm	%xmm7, 96
	movaps	%xmm8, 112(%rsp)	 #,
	.seh_savexmm	%xmm8, 112
	movaps	%xmm9, 128(%rsp)	 #,
	.seh_savexmm	%xmm9, 128
	movaps	%xmm10, 144(%rsp)	 #,
	.seh_savexmm	%xmm10, 144
	movaps	%xmm11, 160(%rsp)	 #,
	.seh_savexmm	%xmm11, 160
	movaps	%xmm12, 176(%rsp)	 #,
	.seh_savexmm	%xmm12, 176
	movaps	%xmm13, 192(%rsp)	 #,
	.seh_savexmm	%xmm13, 192
	movaps	%xmm14, 208(%rsp)	 #,
	.seh_savexmm	%xmm14, 208
	movaps	%xmm15, 224(%rsp)	 #,
	.seh_savexmm	%xmm15, 224
	.seh_endprologue
 # unroll_test.c:73: int main(void) {
	call	__main	 #
 # unroll_test.c:77:     double *a = (double *)malloc((size_t)N * sizeof(double));
	movl	$80000, %ecx	 #,
	call	malloc	 #
 # unroll_test.c:78:     double *b = (double *)malloc((size_t)N * sizeof(double));
	movl	$80000, %ecx	 #,
 # unroll_test.c:77:     double *a = (double *)malloc((size_t)N * sizeof(double));
	movq	%rax, %rsi	 # tmp361, a
 # unroll_test.c:78:     double *b = (double *)malloc((size_t)N * sizeof(double));
	call	malloc	 #
	movq	%rax, %rbx	 # tmp362, b
 # unroll_test.c:79:     if (!a || !b) {
	testq	%rsi, %rsi	 # a
	je	.L30	 #,
	testq	%rax, %rax	 # b
	je	.L30	 #,
	movl	$4, %edx	 #, tmp197
	movl	$-1840700269, %edi	 #, tmp201
	pxor	%xmm10, %xmm10	 # tmp203
	xorl	%eax, %eax	 # ivtmp.138
	movd	%edx, %xmm7	 # tmp197, tmp197
	movdqa	%xmm10, %xmm3	 # tmp203, tmp258
	movdqa	%xmm10, %xmm11	 # tmp203, tmp207
	movsd	.LC6(%rip), %xmm8	 #, tmp359
	movsd	.LC8(%rip), %xmm13	 #, tmp360
	pshufd	$0, %xmm7, %xmm6	 # tmp197, tmp196
	movd	%edi, %xmm7	 # tmp201, tmp201
	movl	$1717986919, %edi	 #, tmp252
	movaps	%xmm6, 32(%rsp)	 # tmp196, %sfp
	movd	%edi, %xmm6	 # tmp252, tmp252
	movsd	.LC11(%rip), %xmm12	 #, tmp358
	pshufd	$0, %xmm7, %xmm7	 # tmp201, tmp200
	pshufd	$0, %xmm6, %xmm6	 # tmp252, tmp251
	pcmpgtd	%xmm6, %xmm3	 # tmp251, tmp258
	pcmpgtd	%xmm7, %xmm11	 # tmp200, tmp207
	movdqa	.LC1(%rip), %xmm9	 #, vect_vec_iv_.94
	unpcklpd	%xmm8, %xmm8	 # tmp359
	unpcklpd	%xmm13, %xmm13	 # tmp360
	unpcklpd	%xmm12, %xmm12	 # tmp358
	movaps	%xmm3, 48(%rsp)	 # tmp258, %sfp
	.p2align 4
	.p2align 3
.L22:
	movdqa	%xmm9, %xmm0	 # vect_vec_iv_.94, vect_vec_iv_.94
	movdqa	%xmm10, %xmm4	 # tmp203, tmp204
	movdqa	%xmm11, %xmm3	 # tmp207, tmp209
	pcmpgtd	%xmm0, %xmm4	 # vect_vec_iv_.94, tmp204
	pmuludq	%xmm0, %xmm3	 # vect_vec_iv_.94, tmp209
	movdqa	%xmm0, %xmm1	 # vect_vec_iv_.94, tmp210
	pmuludq	%xmm7, %xmm1	 # tmp200, tmp210
	movdqa	%xmm11, %xmm15	 # tmp207, tmp223
	paddd	32(%rsp), %xmm9	 # %sfp, vect_vec_iv_.94
	movdqa	%xmm4, %xmm2	 # tmp204, tmp208
	pmuludq	%xmm7, %xmm2	 # tmp200, tmp208
	paddq	%xmm3, %xmm2	 # tmp209, tmp208
	movdqa	%xmm10, %xmm3	 # tmp203, tmp218
	psllq	$32, %xmm2	 #, tmp208
	paddq	%xmm2, %xmm1	 # tmp208, tmp198
	movdqa	%xmm0, %xmm2	 # vect_vec_iv_.94, tmp215
	psrlq	$32, %xmm2	 #, tmp215
	pcmpgtd	%xmm2, %xmm3	 # tmp215, tmp218
	pmuludq	%xmm2, %xmm15	 # tmp215, tmp223
	movdqa	%xmm2, %xmm14	 # tmp215, tmp224
	pmuludq	%xmm7, %xmm14	 # tmp200, tmp224
	movdqa	%xmm3, %xmm5	 # tmp218, tmp222
	pmuludq	%xmm6, %xmm3	 # tmp251, tmp273
	pmuludq	%xmm7, %xmm5	 # tmp200, tmp222
	paddq	%xmm15, %xmm5	 # tmp223, tmp222
	movdqa	48(%rsp), %xmm15	 # %sfp, tmp258
	psllq	$32, %xmm5	 #, tmp222
	paddq	%xmm5, %xmm14	 # tmp222, tmp211
	shufps	$221, %xmm14, %xmm1	 #, tmp211, tmp228
	pshufd	$216, %xmm1, %xmm1	 #, tmp228, vect_patt_36.95_115
	paddd	%xmm0, %xmm1	 # vect_vec_iv_.94, vect_patt_33.96_143
	psrad	$2, %xmm1	 #, vect_patt_120.97_144
	movdqa	%xmm1, %xmm5	 # vect_patt_120.97_144, tmp232
	pslld	$3, %xmm5	 #, tmp232
	psubd	%xmm1, %xmm5	 # vect_patt_120.97_144, vect_patt_41.98_146
	movdqa	%xmm0, %xmm1	 # vect_vec_iv_.94, vect_patt_32.99
	psubd	%xmm5, %xmm1	 # vect_patt_41.98_146, vect_patt_32.99
 # unroll_test.c:87:         a[i] = 1.0001 + (i % 7) * 1e-5;
	cvtdq2pd	%xmm1, %xmm5	 # vect_patt_32.99, vect__6.100_148
	mulpd	%xmm8, %xmm5	 # tmp359, vect__7.101_151
	pshufd	$238, %xmm1, %xmm1	 #, vect_patt_32.99, tmp242
	cvtdq2pd	%xmm1, %xmm1	 # tmp242, vect__6.100_149
	mulpd	%xmm8, %xmm1	 # tmp359, vect__7.101_152
 # unroll_test.c:87:         a[i] = 1.0001 + (i % 7) * 1e-5;
	addpd	%xmm13, %xmm5	 # tmp360, vect__11.102_154
	addpd	%xmm13, %xmm1	 # tmp360, vect__11.102_155
 # unroll_test.c:87:         a[i] = 1.0001 + (i % 7) * 1e-5;
	movups	%xmm5, (%rsi,%rax)	 # vect__11.102_154, MEM <vector(2) double> [(double *)a_48 + ivtmp.138_114 * 1]
	movdqa	%xmm15, %xmm5	 # tmp258, tmp260
	movups	%xmm1, 16(%rsi,%rax)	 # vect__11.102_155, MEM <vector(2) double> [(double *)a_48 + 16B + ivtmp.138_114 * 1]
	movdqa	%xmm4, %xmm1	 # tmp204, tmp259
	pmuludq	%xmm0, %xmm5	 # vect_vec_iv_.94, tmp260
	movdqa	%xmm0, %xmm4	 # vect_vec_iv_.94, tmp261
	pmuludq	%xmm6, %xmm1	 # tmp251, tmp259
	pmuludq	%xmm6, %xmm4	 # tmp251, tmp261
	paddq	%xmm5, %xmm1	 # tmp260, tmp259
	psllq	$32, %xmm1	 #, tmp259
	paddq	%xmm1, %xmm4	 # tmp259, tmp249
	movdqa	%xmm15, %xmm1	 # tmp258, tmp274
	pmuludq	%xmm2, %xmm1	 # tmp215, tmp274
	pmuludq	%xmm6, %xmm2	 # tmp251, tmp275
	paddq	%xmm1, %xmm3	 # tmp274, tmp273
	psllq	$32, %xmm3	 #, tmp273
	paddq	%xmm3, %xmm2	 # tmp273, tmp262
	shufps	$221, %xmm2, %xmm4	 #, tmp262, tmp279
	pshufd	$216, %xmm4, %xmm4	 #, tmp279, vect_patt_31.105_162
 # unroll_test.c:88:         b[i] = 0.9999 - (i % 5) * 1e-5;
	movapd	%xmm12, %xmm2	 # tmp358, vect__16.111_173
	psrad	$1, %xmm4	 #, vect_patt_123.106_163
	movdqa	%xmm4, %xmm1	 # vect_patt_123.106_163, tmp282
	pslld	$2, %xmm1	 #, tmp282
	paddd	%xmm4, %xmm1	 # vect_patt_123.106_163, vect_patt_121.107_165
	psubd	%xmm1, %xmm0	 # vect_patt_121.107_165, vect_patt_112.108
 # unroll_test.c:88:         b[i] = 0.9999 - (i % 5) * 1e-5;
	cvtdq2pd	%xmm0, %xmm1	 # vect_patt_112.108, vect__13.109_167
	mulpd	%xmm8, %xmm1	 # tmp359, vect__14.110_170
	pshufd	$238, %xmm0, %xmm0	 #, vect_patt_112.108, tmp292
	cvtdq2pd	%xmm0, %xmm0	 # tmp292, vect__13.109_168
	mulpd	%xmm8, %xmm0	 # tmp359, vect__14.110_171
 # unroll_test.c:88:         b[i] = 0.9999 - (i % 5) * 1e-5;
	subpd	%xmm1, %xmm2	 # vect__14.110_170, vect__16.111_173
	movapd	%xmm12, %xmm1	 # tmp358, vect__16.111_174
	subpd	%xmm0, %xmm1	 # vect__14.110_171, vect__16.111_174
 # unroll_test.c:88:         b[i] = 0.9999 - (i % 5) * 1e-5;
	movups	%xmm2, (%rbx,%rax)	 # vect__16.111_173, MEM <vector(2) double> [(double *)b_50 + ivtmp.138_114 * 1]
	movups	%xmm1, 16(%rbx,%rax)	 # vect__16.111_174, MEM <vector(2) double> [(double *)b_50 + 16B + ivtmp.138_114 * 1]
	addq	$32, %rax	 #, ivtmp.138
	cmpq	$80000, %rax	 #, ivtmp.138
	jne	.L22	 #,
 # unroll_test.c:92:     volatile double sink = 0.0;
	movq	$0x000000000, 72(%rsp)	 #, sink
	movl	$200, %r9d	 #, ivtmp_34
	.p2align 4
	.p2align 3
.L25:
 # unroll_test.c:93:     for (int r = 0; r < 200; r++) sink += dot_unroll1(a, b, N);
	movl	$10000, %r8d	 #,
	movq	%rbx, %rdx	 # b,
	movq	%rsi, %rcx	 # a,
	call	dot_unroll1	 #
 # unroll_test.c:93:     for (int r = 0; r < 200; r++) sink += dot_unroll1(a, b, N);
	movsd	72(%rsp), %xmm1	 # sink, sink.0_17
	addsd	%xmm1, %xmm0	 # sink.0_17, _18
	movsd	%xmm0, 72(%rsp)	 # _18, sink
 # unroll_test.c:93:     for (int r = 0; r < 200; r++) sink += dot_unroll1(a, b, N);
	subl	$1, %r9d	 #, ivtmp_34
	jne	.L25	 #,
 # unroll_test.c:14:     __asm__ __volatile__ (
/APP
 # 14 "unroll_test.c" 1
	rdtsc	
 # 0 "" 2
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
/NO_APP
	salq	$32, %rdx	 #, _69
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
	movl	%eax, %eax	 # lo, _80
	movl	$5000, %r9d	 #, ivtmp_35
	orq	%rax, %rdx	 # _80, _69
	movq	%rdx, %r10	 # _69, _81
	.p2align 4
	.p2align 3
.L26:
 # unroll_test.c:100:         res1 = dot_unroll1(a, b, N);
	movl	$10000, %r8d	 #,
	movq	%rbx, %rdx	 # b,
	movq	%rsi, %rcx	 # a,
	call	dot_unroll1	 #
	movapd	%xmm0, %xmm2	 # tmp365, res1
 # unroll_test.c:101:         sink += res1;
	movsd	72(%rsp), %xmm0	 # sink, sink.1_19
	addsd	%xmm2, %xmm0	 # res1, _20
	movsd	%xmm0, 72(%rsp)	 # _20, sink
 # unroll_test.c:99:     for (int r = 0; r < REPS; r++) {
	subl	$1, %r9d	 #, ivtmp_35
	jne	.L26	 #,
 # unroll_test.c:14:     __asm__ __volatile__ (
/APP
 # 14 "unroll_test.c" 1
	rdtsc	
 # 0 "" 2
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
/NO_APP
	salq	$32, %rdx	 #, _91
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
	movl	%eax, %eax	 # lo, _92
 # unroll_test.c:104:     printf("Unroll 1: %8llu cycles/run | result = %.17g\n",
	movq	%xmm2, %r8	 # res1,
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
	orq	%rax, %rdx	 # _92, _93
 # unroll_test.c:104:     printf("Unroll 1: %8llu cycles/run | result = %.17g\n",
	leaq	.LC12(%rip), %rcx	 #, tmp318
 # unroll_test.c:105:            (unsigned long long)((t1 - t0) / REPS), res1);
	movabsq	$3777893186295716171, %rax	 #, _21
 # unroll_test.c:105:            (unsigned long long)((t1 - t0) / REPS), res1);
	subq	%r10, %rdx	 # _81, _21
 # unroll_test.c:105:            (unsigned long long)((t1 - t0) / REPS), res1);
	mulq	%rdx	 # _21
	shrq	$10, %rdx	 #, _22
 # unroll_test.c:104:     printf("Unroll 1: %8llu cycles/run | result = %.17g\n",
	call	printf	 #
 # unroll_test.c:14:     __asm__ __volatile__ (
/APP
 # 14 "unroll_test.c" 1
	rdtsc	
 # 0 "" 2
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
/NO_APP
	salq	$32, %rdx	 #, _85
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
	movl	%eax, %eax	 # lo, _86
	movl	$5000, %edi	 #, ivtmp_43
	orq	%rax, %rdx	 # _86, _85
	movq	%rdx, %rbp	 # _85, _87
	.p2align 4
	.p2align 3
.L27:
 # unroll_test.c:109:         res2 = dot_unroll2(a, b, N);
	movl	$10000, %r8d	 #,
	movq	%rbx, %rdx	 # b,
	movq	%rsi, %rcx	 # a,
	call	dot_unroll2	 #
	movapd	%xmm0, %xmm2	 # tmp366, res2
 # unroll_test.c:110:         sink += res2;
	movsd	72(%rsp), %xmm0	 # sink, sink.2_23
	addsd	%xmm2, %xmm0	 # res2, _24
	movsd	%xmm0, 72(%rsp)	 # _24, sink
 # unroll_test.c:108:     for (int r = 0; r < REPS; r++) {
	subl	$1, %edi	 #, ivtmp_43
	jne	.L27	 #,
 # unroll_test.c:14:     __asm__ __volatile__ (
/APP
 # 14 "unroll_test.c" 1
	rdtsc	
 # 0 "" 2
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
/NO_APP
	salq	$32, %rdx	 #, _103
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
	movl	%eax, %eax	 # lo, _104
 # unroll_test.c:113:     printf("Unroll 2: %8llu cycles/run | result = %.17g\n",
	movq	%xmm2, %r8	 # res2,
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
	orq	%rax, %rdx	 # _104, _105
 # unroll_test.c:113:     printf("Unroll 2: %8llu cycles/run | result = %.17g\n",
	leaq	.LC13(%rip), %rcx	 #, tmp337
 # unroll_test.c:114:            (unsigned long long)((t1 - t0) / REPS), res2);
	movabsq	$3777893186295716171, %rax	 #, _25
 # unroll_test.c:114:            (unsigned long long)((t1 - t0) / REPS), res2);
	subq	%rbp, %rdx	 # _87, _25
 # unroll_test.c:114:            (unsigned long long)((t1 - t0) / REPS), res2);
	mulq	%rdx	 # _25
	shrq	$10, %rdx	 #, _26
 # unroll_test.c:113:     printf("Unroll 2: %8llu cycles/run | result = %.17g\n",
	call	printf	 #
 # unroll_test.c:14:     __asm__ __volatile__ (
/APP
 # 14 "unroll_test.c" 1
	rdtsc	
 # 0 "" 2
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
/NO_APP
	salq	$32, %rdx	 #, _97
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
	movl	%eax, %eax	 # lo, _98
	movl	$5000, %edi	 #, ivtmp_113
	orq	%rax, %rdx	 # _98, _97
	movq	%rdx, %rbp	 # _97, _99
	.p2align 4
	.p2align 3
.L28:
 # unroll_test.c:118:         res4 = dot_unroll4(a, b, N);
	movl	$10000, %r8d	 #,
	movq	%rbx, %rdx	 # b,
	movq	%rsi, %rcx	 # a,
	call	dot_unroll4	 #
	movapd	%xmm0, %xmm2	 # tmp367, res4
 # unroll_test.c:119:         sink += res4;
	movsd	72(%rsp), %xmm0	 # sink, sink.3_27
	addsd	%xmm2, %xmm0	 # res4, _28
	movsd	%xmm0, 72(%rsp)	 # _28, sink
 # unroll_test.c:117:     for (int r = 0; r < REPS; r++) {
	subl	$1, %edi	 #, ivtmp_113
	jne	.L28	 #,
 # unroll_test.c:14:     __asm__ __volatile__ (
/APP
 # 14 "unroll_test.c" 1
	rdtsc	
 # 0 "" 2
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
/NO_APP
	movl	%eax, %eax	 # lo, _110
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
	salq	$32, %rdx	 #, _109
 # unroll_test.c:122:     printf("Unroll 4: %8llu cycles/run | result = %.17g\n",
	movq	%xmm2, %r8	 # res4,
	leaq	.LC14(%rip), %rcx	 #, tmp356
 # unroll_test.c:18:     return ((uint64_t)hi << 32) | lo;
	orq	%rax, %rdx	 # _110, _111
 # unroll_test.c:123:            (unsigned long long)((t1 - t0) / REPS), res4);
	movabsq	$3777893186295716171, %rax	 #, _29
 # unroll_test.c:123:            (unsigned long long)((t1 - t0) / REPS), res4);
	subq	%rbp, %rdx	 # _99, _29
 # unroll_test.c:123:            (unsigned long long)((t1 - t0) / REPS), res4);
	mulq	%rdx	 # _29
	shrq	$10, %rdx	 #, _30
 # unroll_test.c:122:     printf("Unroll 4: %8llu cycles/run | result = %.17g\n",
	call	printf	 #
 # unroll_test.c:125:     free(a);
	movq	%rsi, %rcx	 # a,
	call	free	 #
 # unroll_test.c:126:     free(b);
	movq	%rbx, %rcx	 # b,
	call	free	 #
 # unroll_test.c:127:     return 0;
	xorl	%eax, %eax	 # <retval>
.L21:
 # unroll_test.c:128: }
	movaps	80(%rsp), %xmm6	 #,
	movaps	96(%rsp), %xmm7	 #,
	movaps	128(%rsp), %xmm9	 #,
	movaps	112(%rsp), %xmm8	 #,
	movaps	144(%rsp), %xmm10	 #,
	movaps	160(%rsp), %xmm11	 #,
	movaps	176(%rsp), %xmm12	 #,
	movaps	192(%rsp), %xmm13	 #,
	movaps	208(%rsp), %xmm14	 #,
	movaps	224(%rsp), %xmm15	 #,
	addq	$248, %rsp	 #,
	popq	%rbx	 #
	popq	%rsi	 #
	popq	%rdi	 #
	popq	%rbp	 #
	ret	
.L30:
 # unroll_test.c:80:         fprintf(stderr, "Memory allocation failed\n");
	movl	$2, %ecx	 #,
	call	*__imp___acrt_iob_func(%rip)	 #
 # unroll_test.c:80:         fprintf(stderr, "Memory allocation failed\n");
	movl	$25, %r8d	 #,
	movl	$1, %edx	 #,
	leaq	.LC2(%rip), %rcx	 #, tmp194
 # unroll_test.c:80:         fprintf(stderr, "Memory allocation failed\n");
	movq	%rax, %r9	 #, tmp363
 # unroll_test.c:80:         fprintf(stderr, "Memory allocation failed\n");
	call	fwrite	 #
 # unroll_test.c:81:         free(a);
	movq	%rsi, %rcx	 # a,
	call	free	 #
 # unroll_test.c:82:         free(b);
	movq	%rbx, %rcx	 # b,
	call	free	 #
 # unroll_test.c:83:         return 1;
	movl	$1, %eax	 #, <retval>
	jmp	.L21	 #
	.seh_endproc
	.section .rdata,"dr"
	.align 16
.LC1:
	.long	0
	.long	1
	.long	2
	.long	3
	.align 8
.LC6:
	.long	-1998362383
	.long	1055193269
	.align 8
.LC8:
	.long	-611603343
	.long	1072693352
	.align 8
.LC11:
	.long	1223206686
	.long	1072693038
	.def	__main;	.scl	2;	.type	32;	.endef
	.ident	"GCC: (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 14.2.0"
	.def	malloc;	.scl	2;	.type	32;	.endef
	.def	printf;	.scl	2;	.type	32;	.endef
	.def	free;	.scl	2;	.type	32;	.endef
	.def	fwrite;	.scl	2;	.type	32;	.endef
