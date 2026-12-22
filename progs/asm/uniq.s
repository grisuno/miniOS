    .section .text
    .globl uniq_emit
uniq_emit:
    pushq %rbp
    movq %rsp, %rbp
    subq $80, %rsp
    movq %rdi, -16(%rbp)
    movq %rsi, -32(%rbp)
    movq %rdx, -48(%rbp)
    movq %rcx, -64(%rbp)
    movq -64(%rbp), %rax
    testq %rax, %rax
    je .L6
    movq -32(%rbp), %rax
    pushq %rax
    movq $2, %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L6
    movl $1, %eax
    jmp .L7
.L6:
    xorl %eax, %eax
.L7:
    cmpq $0, %rax
    je .L8
    leave
    ret
.L8:
    movq -48(%rbp), %rax
    cmpq $0, %rax
    je .L10
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq .Lstr2(%rip), %rax
    pushq %rax
    movq -32(%rbp), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call printf
    movq %r12, %rsp
    popq %r12
.L10:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq .Lstr3(%rip), %rax
    pushq %rax
    movq -16(%rbp), %rax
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
    subq $6400, %rsp
    movq %rdi, -16(%rbp)
    movq %rsi, -32(%rbp)
    movq $0, %rax
    movq %rax, -48(%rbp)
    movq $0, %rax
    movq %rax, -64(%rbp)
    movq $1, %rax
    movq %rax, -80(%rbp)
    movq $0, %rax
    movq %rax, -112(%rbp)
    movq $0, %rax
    movq %rax, -6304(%rbp)
    movq $0, %rax
    movq %rax, -6320(%rbp)
.L66:
    movq -80(%rbp), %rax
    pushq %rax
    movq -16(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L68
    movq -32(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $45, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L68
    movl $1, %eax
    jmp .L69
.L68:
    xorl %eax, %eax
.L69:
    testq %rax, %rax
    je .L70
    movq -32(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setne %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L70
    movl $1, %eax
    jmp .L71
.L70:
    xorl %eax, %eax
.L71:
    cmpq $0, %rax
    je .L67
    movq $1, %rax
    movq %rax, -6384(%rbp)
.L72:
    movq -32(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq -6384(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setne %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L73
    movq -32(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq -6384(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $99, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L74
    leaq -48(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L75
.L74:
    movq -32(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq -6384(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $100, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L76
    leaq -64(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L77
.L76:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    leaq .Lstr7(%rip), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call printf
    movq %r12, %rsp
    popq %r12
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
    movq -6384(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call putchar
    movq %r12, %rsp
    popq %r12
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq $10, %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call putchar
    movq %r12, %rsp
    popq %r12
    movq $1, %rax
    leave
    ret
.L77:
.L75:
    leaq -6384(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L72
.L73:
    leaq -80(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L66
.L67:
    leaq -96(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    pushq %rax
    movq -16(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setge %al
    movzbq %al, %rax
    popq %rcx
    movq %rax, (%rcx)
    movq -96(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L78
    leaq -112(%rbp), %rax
    pushq %rax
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
    leaq .Lstr8(%rip), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call fopen
    movq %r12, %rsp
    popq %r12
    popq %rcx
    movq %rax, (%rcx)
    movq -112(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L80
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq .Lstr9(%rip), %rax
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
    movq $1, %rax
    leave
    ret
.L80:
.L78:
    leaq -6288(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    addq %rcx, %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movb %al, (%rcx)
.L82:
    leaq -6336(%rbp), %rax
    pushq %rax
    movq -96(%rbp), %rax
    testq %rax, %rax
    je .L84
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq $0, %rax
    pushq %rax
    leaq -4208(%rbp), %rax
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
    jmp .L85
.L84:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq -4208(%rbp), %rax
    pushq %rax
    movq $1, %rax
    pushq %rax
    movq $4096, %rax
    pushq %rax
    movq -112(%rbp), %rax
    pushq %rax
    movq 24(%rsp), %rdi
    movq 16(%rsp), %rsi
    movq 8(%rsp), %rdx
    movq 0(%rsp), %rcx
    xorl %eax, %eax
    call fread
    movq %r12, %rsp
    popq %r12
.L85:
    popq %rcx
    movq %rax, (%rcx)
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L83
    leaq -6352(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L88
.L86:
    leaq -4208(%rbp), %rax
    pushq %rax
    movq -6352(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $10, %rax
    popq %rcx
    cmpq %rax, %rcx
    setne %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L90
    movq -6304(%rbp), %rax
    pushq %rax
    movq $1024, %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L92
    leaq -5248(%rbp), %rax
    pushq %rax
    movq -6304(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    pushq %rax
    leaq -4208(%rbp), %rax
    pushq %rax
    movq -6352(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    popq %rcx
    movb %al, (%rcx)
    leaq -6304(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
.L92:
    jmp .L87
.L90:
    leaq -5248(%rbp), %rax
    pushq %rax
    movq -6304(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movb %al, (%rcx)
    movq -6320(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L94
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq -5248(%rbp), %rax
    pushq %rax
    leaq -6288(%rbp), %rax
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
    testq %rax, %rax
    je .L94
    movl $1, %eax
    jmp .L95
.L94:
    xorl %eax, %eax
.L95:
    cmpq $0, %rax
    je .L96
    leaq -6320(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L97
.L96:
    movq -6320(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L98
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq -6288(%rbp), %rax
    pushq %rax
    movq -6320(%rbp), %rax
    pushq %rax
    movq -48(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    pushq %rax
    movq 24(%rsp), %rdi
    movq 16(%rsp), %rsi
    movq 8(%rsp), %rdx
    movq 0(%rsp), %rcx
    xorl %eax, %eax
    call uniq_emit
    movq %r12, %rsp
    popq %r12
.L98:
    leaq -6368(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L102
.L100:
    leaq -6288(%rbp), %rax
    pushq %rax
    movq -6368(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    pushq %rax
    leaq -5248(%rbp), %rax
    pushq %rax
    movq -6368(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    popq %rcx
    movb %al, (%rcx)
.L101:
    leaq -6368(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L102
.L102:
    movq -6368(%rbp), %rax
    pushq %rax
    movq -6304(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setle %al
    movzbq %al, %rax
    cmpq $0, %rax
    jne .L100
.L103:
    leaq -6320(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
.L97:
    leaq -6304(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movq %rax, (%rcx)
.L87:
    leaq -6352(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L88
.L88:
    movq -6352(%rbp), %rax
    pushq %rax
    movq -6336(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    cmpq $0, %rax
    jne .L86
.L89:
    jmp .L82
.L83:
    movq -6304(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L104
    leaq -5248(%rbp), %rax
    pushq %rax
    movq -6304(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movb %al, (%rcx)
    movq -6320(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L106
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq -5248(%rbp), %rax
    pushq %rax
    leaq -6288(%rbp), %rax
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
    testq %rax, %rax
    je .L106
    movl $1, %eax
    jmp .L107
.L106:
    xorl %eax, %eax
.L107:
    cmpq $0, %rax
    je .L108
    leaq -6320(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L109
.L108:
    movq -6320(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L110
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq -6288(%rbp), %rax
    pushq %rax
    movq -6320(%rbp), %rax
    pushq %rax
    movq -48(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    pushq %rax
    movq 24(%rsp), %rdi
    movq 16(%rsp), %rsi
    movq 8(%rsp), %rdx
    movq 0(%rsp), %rcx
    xorl %eax, %eax
    call uniq_emit
    movq %r12, %rsp
    popq %r12
.L110:
    leaq -6368(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L114
.L112:
    leaq -6288(%rbp), %rax
    pushq %rax
    movq -6368(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    pushq %rax
    leaq -5248(%rbp), %rax
    pushq %rax
    movq -6368(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    popq %rcx
    movb %al, (%rcx)
.L113:
    leaq -6368(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L114
.L114:
    movq -6368(%rbp), %rax
    pushq %rax
    movq -6304(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setle %al
    movzbq %al, %rax
    cmpq $0, %rax
    jne .L112
.L115:
    leaq -6320(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
.L109:
.L104:
    movq -6320(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L116
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq -6288(%rbp), %rax
    pushq %rax
    movq -6320(%rbp), %rax
    pushq %rax
    movq -48(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    pushq %rax
    movq 24(%rsp), %rdi
    movq 16(%rsp), %rsi
    movq 8(%rsp), %rdx
    movq 0(%rsp), %rcx
    xorl %eax, %eax
    call uniq_emit
    movq %r12, %rsp
    popq %r12
.L116:
    movq -96(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L118
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -112(%rbp), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call fclose
    movq %r12, %rsp
    popq %r12
.L118:
    movq $0, %rax
    leave
    ret
    leave
    ret
    .section .rodata
.Lstr0:
    .asciz "%7d "
.Lstr1:
    .asciz "%s\n"
.Lstr2:
    .asciz "%7d "
.Lstr3:
    .asciz "%s\n"
.Lstr4:
    .asciz "uniq: unknown option -"
.Lstr5:
    .asciz "r"
.Lstr6:
    .asciz "uniq: cannot open %s\n"
.Lstr7:
    .asciz "uniq: unknown option -"
.Lstr8:
    .asciz "r"
.Lstr9:
    .asciz "uniq: cannot open %s\n"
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
