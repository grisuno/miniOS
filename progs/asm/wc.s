    .section .text
    .globl wc_is_space
wc_is_space:
    pushq %rbp
    movq %rsp, %rbp
    subq $80, %rsp
    movq %rdi, -16(%rbp)
    movq -16(%rbp), %rax
    pushq %rax
    movq $32, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    jne .L6
    movq -16(%rbp), %rax
    pushq %rax
    movq $10, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    jne .L6
    xorl %eax, %eax
    jmp .L7
.L6:
    movl $1, %eax
.L7:
    testq %rax, %rax
    jne .L8
    movq -16(%rbp), %rax
    pushq %rax
    movq $9, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    jne .L8
    xorl %eax, %eax
    jmp .L9
.L8:
    movl $1, %eax
.L9:
    testq %rax, %rax
    jne .L10
    movq -16(%rbp), %rax
    pushq %rax
    movq $13, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    jne .L10
    xorl %eax, %eax
    jmp .L11
.L10:
    movl $1, %eax
.L11:
    leave
    ret
    leave
    ret
    .globl wc_flag
wc_flag:
    pushq %rbp
    movq %rsp, %rbp
    subq $80, %rsp
    movq %rdi, -16(%rbp)
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    movq -16(%rbp), %rax
    pushq %rax
    leaq .Lstr3(%rip), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call strcmp
    movq %r12, %rsp
    popq %r12
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L18
    movq $1, %rax
    leave
    ret
.L18:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    movq -16(%rbp), %rax
    pushq %rax
    leaq .Lstr4(%rip), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call strcmp
    movq %r12, %rsp
    popq %r12
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L20
    movq $2, %rax
    leave
    ret
.L20:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    movq -16(%rbp), %rax
    pushq %rax
    leaq .Lstr5(%rip), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call strcmp
    movq %r12, %rsp
    popq %r12
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L22
    movq $4, %rax
    leave
    ret
.L22:
    movq $0, %rax
    leave
    ret
    leave
    ret
    .globl wc_print
wc_print:
    pushq %rbp
    movq %rsp, %rbp
    subq $96, %rsp
    movq %rdi, -16(%rbp)
    movq %rsi, -32(%rbp)
    movq %rdx, -48(%rbp)
    movq %rcx, -64(%rbp)
    movq %r8, -80(%rbp)
    movq -16(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    andq %rcx, %rax
    cmpq $0, %rax
    je .L30
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq .Lstr10(%rip), %rax
    pushq %rax
    movq -32(%rbp), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call printf
    movq %r12, %rsp
    popq %r12
.L30:
    movq -16(%rbp), %rax
    pushq %rax
    movq $2, %rax
    popq %rcx
    andq %rcx, %rax
    cmpq $0, %rax
    je .L32
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq .Lstr11(%rip), %rax
    pushq %rax
    movq -48(%rbp), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call printf
    movq %r12, %rsp
    popq %r12
.L32:
    movq -16(%rbp), %rax
    pushq %rax
    movq $4, %rax
    popq %rcx
    andq %rcx, %rax
    cmpq $0, %rax
    je .L34
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq .Lstr12(%rip), %rax
    pushq %rax
    movq -64(%rbp), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call printf
    movq %r12, %rsp
    popq %r12
.L34:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq .Lstr13(%rip), %rax
    pushq %rax
    movq -80(%rbp), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call printf
    movq %r12, %rsp
    popq %r12
    leave
    ret
    .globl main
main:
    pushq %rbp
    movq %rsp, %rbp
    subq $4400, %rsp
    movq %rdi, -16(%rbp)
    movq %rsi, -32(%rbp)
    movq $0, %rax
    movq %rax, -48(%rbp)
    movq $1, %rax
    movq %rax, -64(%rbp)
    movq $0, %rax
    movq %rax, -96(%rbp)
    movq $0, %rax
    movq %rax, -112(%rbp)
    movq $0, %rax
    movq %rax, -144(%rbp)
    movq $0, %rax
    movq %rax, -160(%rbp)
    movq $0, %rax
    movq %rax, -176(%rbp)
    leaq -80(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L78
.L76:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -32(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call wc_flag
    movq %r12, %rsp
    popq %r12
    movq %rax, -4288(%rbp)
    movq -4288(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L80
    jmp .L79
.L80:
    leaq -48(%rbp), %rax
    pushq %rax
    movq -48(%rbp), %rax
    pushq %rax
    movq -4288(%rbp), %rax
    popq %rcx
    orq %rcx, %rax
    popq %rcx
    movq %rax, (%rcx)
    leaq -64(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    addq %rcx, %rax
    popq %rcx
    movq %rax, (%rcx)
.L77:
    leaq -80(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L78
.L78:
    movq -80(%rbp), %rax
    pushq %rax
    movq -16(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    cmpq $0, %rax
    jne .L76
.L79:
    movq -48(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L82
    leaq -48(%rbp), %rax
    pushq %rax
    movq $1, %rax
    pushq %rax
    movq $2, %rax
    popq %rcx
    orq %rcx, %rax
    pushq %rax
    movq $4, %rax
    popq %rcx
    orq %rcx, %rax
    popq %rcx
    movq %rax, (%rcx)
.L82:
    leaq -128(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    pushq %rax
    movq -16(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setge %al
    movzbq %al, %rax
    popq %rcx
    movq %rax, (%rcx)
    leaq -80(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L86
.L84:
    movq -128(%rbp), %rax
    testq %rax, %rax
    je .L88
    movq $0, %rax
    jmp .L89
.L88:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    movq -32(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    leaq .Lstr18(%rip), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call fopen
    movq %r12, %rsp
    popq %r12
.L89:
    movq %rax, -4288(%rbp)
    movq $0, %rax
    movq %rax, -4304(%rbp)
    movq $0, %rax
    movq %rax, -4320(%rbp)
    movq $0, %rax
    movq %rax, -4336(%rbp)
    movq $0, %rax
    movq %rax, -4352(%rbp)
    movq -4288(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L90
    movq -128(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L90
    movl $1, %eax
    jmp .L91
.L90:
    xorl %eax, %eax
.L91:
    cmpq $0, %rax
    je .L92
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq .Lstr19(%rip), %rax
    pushq %rax
    movq -32(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call printf
    movq %r12, %rsp
    popq %r12
    leaq -96(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L85
.L92:
.L94:
    leaq -4368(%rbp), %rax
    pushq %rax
    movq -128(%rbp), %rax
    testq %rax, %rax
    je .L96
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq $0, %rax
    pushq %rax
    leaq -4272(%rbp), %rax
    pushq %rax
    movq $4096, %rax
    pushq %rax
    movq 16(%rsp), %rdi
    movq 8(%rsp), %rsi
    movq 0(%rsp), %rdx
    xorl %eax, %eax
    call read
    movq %r12, %rsp
    popq %r12
    jmp .L97
.L96:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq -4272(%rbp), %rax
    pushq %rax
    movq $1, %rax
    pushq %rax
    movq $4096, %rax
    pushq %rax
    movq -4288(%rbp), %rax
    pushq %rax
    movq 24(%rsp), %rdi
    movq 16(%rsp), %rsi
    movq 8(%rsp), %rdx
    movq 0(%rsp), %rcx
    xorl %eax, %eax
    call fread
    movq %r12, %rsp
    popq %r12
.L97:
    popq %rcx
    movq %rax, (%rcx)
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L95
    leaq -4336(%rbp), %rax
    pushq %rax
    movq -4336(%rbp), %rax
    pushq %rax
    movq -4368(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    popq %rcx
    movq %rax, (%rcx)
    leaq -4384(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L100
.L98:
    leaq -4272(%rbp), %rax
    pushq %rax
    movq -4384(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $10, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L102
    leaq -4304(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
.L102:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    leaq -4272(%rbp), %rax
    pushq %rax
    movq -4384(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call wc_is_space
    movq %r12, %rsp
    popq %r12
    cmpq $0, %rax
    je .L104
    leaq -4352(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L105
.L104:
    movq -4352(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L106
    leaq -4352(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
    leaq -4320(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
.L106:
.L105:
.L99:
    leaq -4384(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L100
.L100:
    movq -4384(%rbp), %rax
    pushq %rax
    movq -4368(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    cmpq $0, %rax
    jne .L98
.L101:
    jmp .L94
.L95:
    movq -128(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L108
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -4288(%rbp), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call fclose
    movq %r12, %rsp
    popq %r12
.L108:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -48(%rbp), %rax
    pushq %rax
    movq -4304(%rbp), %rax
    pushq %rax
    movq -4320(%rbp), %rax
    pushq %rax
    movq -4336(%rbp), %rax
    pushq %rax
    movq -128(%rbp), %rax
    testq %rax, %rax
    je .L110
    leaq .Lstr20(%rip), %rax
    jmp .L111
.L110:
    movq -32(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
.L111:
    pushq %rax
    movq 32(%rsp), %rdi
    movq 24(%rsp), %rsi
    movq 16(%rsp), %rdx
    movq 8(%rsp), %rcx
    movq 0(%rsp), %r8
    xorl %eax, %eax
    call wc_print
    movq %r12, %rsp
    popq %r12
    leaq -144(%rbp), %rax
    pushq %rax
    movq -144(%rbp), %rax
    pushq %rax
    movq -4304(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    popq %rcx
    movq %rax, (%rcx)
    leaq -160(%rbp), %rax
    pushq %rax
    movq -160(%rbp), %rax
    pushq %rax
    movq -4320(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    popq %rcx
    movq %rax, (%rcx)
    leaq -176(%rbp), %rax
    pushq %rax
    movq -176(%rbp), %rax
    pushq %rax
    movq -4336(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    popq %rcx
    movq %rax, (%rcx)
    leaq -112(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
.L85:
    leaq -80(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L86
.L86:
    movq -128(%rbp), %rax
    testq %rax, %rax
    je .L112
    movq -80(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    jmp .L113
.L112:
    movq -80(%rbp), %rax
    pushq %rax
    movq -16(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
.L113:
    cmpq $0, %rax
    jne .L84
.L87:
    movq -112(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L114
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -48(%rbp), %rax
    pushq %rax
    movq -144(%rbp), %rax
    pushq %rax
    movq -160(%rbp), %rax
    pushq %rax
    movq -176(%rbp), %rax
    pushq %rax
    leaq .Lstr21(%rip), %rax
    pushq %rax
    movq 32(%rsp), %rdi
    movq 24(%rsp), %rsi
    movq 16(%rsp), %rdx
    movq 8(%rsp), %rcx
    movq 0(%rsp), %r8
    xorl %eax, %eax
    call wc_print
    movq %r12, %rsp
    popq %r12
.L114:
    movq -96(%rbp), %rax
    leave
    ret
    leave
    ret
    .section .rodata
.Lstr0:
    .asciz "-l"
.Lstr1:
    .asciz "-w"
.Lstr2:
    .asciz "-c"
.Lstr3:
    .asciz "-l"
.Lstr4:
    .asciz "-w"
.Lstr5:
    .asciz "-c"
.Lstr6:
    .asciz "%d "
.Lstr7:
    .asciz "%d "
.Lstr8:
    .asciz "%d "
.Lstr9:
    .asciz "%s\n"
.Lstr10:
    .asciz "%d "
.Lstr11:
    .asciz "%d "
.Lstr12:
    .asciz "%d "
.Lstr13:
    .asciz "%s\n"
.Lstr14:
    .asciz "r"
.Lstr15:
    .asciz "wc: cannot open %s\n"
.Lstr16:
    .asciz ""
.Lstr17:
    .asciz "total"
.Lstr18:
    .asciz "r"
.Lstr19:
    .asciz "wc: cannot open %s\n"
.Lstr20:
    .asciz ""
.Lstr21:
    .asciz "total"
    .section .text
    .weak _start
    .globl _start
_start:
    subq $8, %rsp
    movq 8(%rsp), %rdi
    leaq 16(%rsp), %rsi
    leaq 24(%rsp,%rdi,8), %rdx
    call main
    addq $8, %rsp
    movq %rax, %rdi
    movq $60, %rax
    syscall
