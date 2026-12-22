    .section .text
    .globl sort_num
sort_num:
    pushq %rbp
    movq %rsp, %rbp
    subq $80, %rsp
    movq %rdi, -16(%rbp)
    movq $0, %rax
    movq %rax, -32(%rbp)
    movq $0, %rax
    movq %rax, -48(%rbp)
    movq $0, %rax
    movq %rax, -64(%rbp)
.L10:
    movq -16(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $32, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L11
    leaq -64(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L10
.L11:
    movq -16(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $45, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L12
    leaq -48(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
    leaq -64(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
.L12:
.L14:
    movq -16(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $48, %rax
    popq %rcx
    cmpq %rax, %rcx
    setge %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L16
    movq -16(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $57, %rax
    popq %rcx
    cmpq %rax, %rcx
    setle %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L16
    movl $1, %eax
    jmp .L17
.L16:
    xorl %eax, %eax
.L17:
    cmpq $0, %rax
    je .L15
    leaq -32(%rbp), %rax
    pushq %rax
    movq -32(%rbp), %rax
    pushq %rax
    movq $10, %rax
    popq %rcx
    imulq %rcx, %rax
    pushq %rax
    movq -16(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $48, %rax
    popq %rcx
    subq %rax, %rcx
    movq %rcx, %rax
    popq %rcx
    addq %rcx, %rax
    popq %rcx
    movq %rax, (%rcx)
    leaq -64(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L14
.L15:
    movq -48(%rbp), %rax
    testq %rax, %rax
    je .L18
    movq -32(%rbp), %rax
    negq %rax
    jmp .L19
.L18:
    movq -32(%rbp), %rax
.L19:
    leave
    ret
    leave
    ret
    .globl sort_cmp
sort_cmp:
    pushq %rbp
    movq %rsp, %rbp
    subq $96, %rsp
    movq %rdi, -16(%rbp)
    movq %rsi, -32(%rbp)
    movq %rdx, -48(%rbp)
    movq -48(%rbp), %rax
    cmpq $0, %rax
    je .L26
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -16(%rbp), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call sort_num
    movq %r12, %rsp
    popq %r12
    movq %rax, -64(%rbp)
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -32(%rbp), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call sort_num
    movq %r12, %rsp
    popq %r12
    movq %rax, -80(%rbp)
    movq -64(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setne %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L28
    movq -64(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L30
    movq $1, %rax
    negq %rax
    jmp .L31
.L30:
    movq $1, %rax
.L31:
    leave
    ret
.L28:
.L26:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    movq -16(%rbp), %rax
    pushq %rax
    movq -32(%rbp), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call strcmp
    movq %r12, %rsp
    popq %r12
    leave
    ret
    leave
    ret
    .globl sort_load
sort_load:
    pushq %rbp
    movq %rsp, %rbp
    subq $112, %rsp
    movq %rdi, -16(%rbp)
    movq %rsi, -32(%rbp)
    movq %rdx, -48(%rbp)
    movq %rcx, -64(%rbp)
    movq -32(%rbp), %rax
    testq %rax, %rax
    je .L48
    movq $0, %rax
    jmp .L49
.L48:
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
    call fopen
    movq %r12, %rsp
    popq %r12
.L49:
    movq %rax, -80(%rbp)
    movq -80(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L50
    movq -32(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L50
    movl $1, %eax
    jmp .L51
.L50:
    xorl %eax, %eax
.L51:
    cmpq $0, %rax
    je .L52
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq .Lstr4(%rip), %rax
    pushq %rax
    movq -16(%rbp), %rax
    pushq %rax
    movq 8(%rsp), %rdi
    movq 0(%rsp), %rsi
    xorl %eax, %eax
    call printf
    movq %r12, %rsp
    popq %r12
    movq $1, %rax
    negq %rax
    leave
    ret
.L52:
.L54:
    leaq -96(%rbp), %rax
    pushq %rax
    movq -32(%rbp), %rax
    testq %rax, %rax
    je .L56
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq $0, %rax
    pushq %rax
    movq -48(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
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
    jmp .L57
.L56:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    movq -48(%rbp), %rax
    pushq %rax
    movq -64(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    pushq %rax
    movq $1, %rax
    pushq %rax
    movq $4096, %rax
    pushq %rax
    movq -80(%rbp), %rax
    pushq %rax
    movq 24(%rsp), %rdi
    movq 16(%rsp), %rsi
    movq 8(%rsp), %rdx
    movq 0(%rsp), %rcx
    xorl %eax, %eax
    call fread
    movq %r12, %rsp
    popq %r12
.L57:
    popq %rcx
    movq %rax, (%rcx)
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L55
    leaq -64(%rbp), %rax
    pushq %rax
    movq (%rax), %rax
    pushq %rax
    movq -96(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    popq %rcx
    movq %rax, (%rcx)
    movq -64(%rbp), %rax
    pushq %rax
    movq $4096, %rax
    popq %rcx
    addq %rcx, %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    addq %rcx, %rax
    pushq %rax
    movq $8388608, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L58
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    leaq .Lstr5(%rip), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call printf
    movq %r12, %rsp
    popq %r12
    movq -32(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L60
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -80(%rbp), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call fclose
    movq %r12, %rsp
    popq %r12
.L60:
    movq $1, %rax
    negq %rax
    leave
    ret
.L58:
    jmp .L54
.L55:
    movq -32(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L62
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -80(%rbp), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call fclose
    movq %r12, %rsp
    popq %r12
.L62:
    movq -64(%rbp), %rax
    leave
    ret
    leave
    ret
    .globl main
main:
    pushq %rbp
    movq %rsp, %rbp
    subq $256, %rsp
    movq %rdi, -16(%rbp)
    movq %rsi, -32(%rbp)
    movq $0, %rax
    movq %rax, -48(%rbp)
    movq $0, %rax
    movq %rax, -64(%rbp)
    movq $0, %rax
    movq %rax, -80(%rbp)
    movq $1, %rax
    movq %rax, -96(%rbp)
    movq $0, %rax
    movq %rax, -112(%rbp)
    movq $0, %rax
    movq %rax, -128(%rbp)
.L126:
    movq -96(%rbp), %rax
    pushq %rax
    movq -16(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L128
    movq -32(%rbp), %rax
    pushq %rax
    movq -96(%rbp), %rax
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
    je .L128
    movl $1, %eax
    jmp .L129
.L128:
    xorl %eax, %eax
.L129:
    testq %rax, %rax
    je .L130
    movq -32(%rbp), %rax
    pushq %rax
    movq -96(%rbp), %rax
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
    je .L130
    movl $1, %eax
    jmp .L131
.L130:
    xorl %eax, %eax
.L131:
    cmpq $0, %rax
    je .L127
    movq $1, %rax
    movq %rax, -208(%rbp)
.L132:
    movq -32(%rbp), %rax
    pushq %rax
    movq -96(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq -208(%rbp), %rax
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
    je .L133
    movq -32(%rbp), %rax
    pushq %rax
    movq -96(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq -208(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $114, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L134
    leaq -48(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L135
.L134:
    movq -32(%rbp), %rax
    pushq %rax
    movq -96(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq -208(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $117, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L136
    leaq -64(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L137
.L136:
    movq -32(%rbp), %rax
    pushq %rax
    movq -96(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq -208(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $110, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L138
    leaq -80(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L139
.L138:
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    leaq .Lstr10(%rip), %rax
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
    movq -96(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq -208(%rbp), %rax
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
    movq $2, %rax
    leave
    ret
.L139:
.L137:
.L135:
    leaq -208(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L132
.L133:
    leaq -96(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L126
.L127:
    leaq -176(%rbp), %rax
    pushq %rax
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq $8388608, %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call malloc
    movq %r12, %rsp
    popq %r12
    popq %rcx
    movq %rax, (%rcx)
    leaq -192(%rbp), %rax
    pushq %rax
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq $262144, %rax
    pushq %rax
    movq $8, %rax
    popq %rcx
    imulq %rcx, %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call malloc
    movq %r12, %rsp
    popq %r12
    popq %rcx
    movq %rax, (%rcx)
    movq -176(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    jne .L140
    movq -192(%rbp), %rax
    testq %rax, %rax
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    jne .L140
    xorl %eax, %eax
    jmp .L141
.L140:
    movl $1, %eax
.L141:
    cmpq $0, %rax
    je .L142
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    leaq .Lstr11(%rip), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call printf
    movq %r12, %rsp
    popq %r12
    movq $2, %rax
    leave
    ret
.L142:
    movq -96(%rbp), %rax
    pushq %rax
    movq -16(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setge %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L144
    leaq -112(%rbp), %rax
    pushq %rax
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    leaq .Lstr12(%rip), %rax
    pushq %rax
    movq $1, %rax
    pushq %rax
    movq -176(%rbp), %rax
    pushq %rax
    movq -112(%rbp), %rax
    pushq %rax
    movq 24(%rsp), %rdi
    movq 16(%rsp), %rsi
    movq 8(%rsp), %rdx
    movq 0(%rsp), %rcx
    xorl %eax, %eax
    call sort_load
    movq %r12, %rsp
    popq %r12
    popq %rcx
    movq %rax, (%rcx)
    movq -112(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L146
    movq $2, %rax
    leave
    ret
.L146:
.L144:
    leaq -144(%rbp), %rax
    pushq %rax
    movq -96(%rbp), %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L150
.L148:
    leaq -112(%rbp), %rax
    pushq %rax
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    movq -32(%rbp), %rax
    pushq %rax
    movq -144(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq $0, %rax
    pushq %rax
    movq -176(%rbp), %rax
    pushq %rax
    movq -112(%rbp), %rax
    pushq %rax
    movq 24(%rsp), %rdi
    movq 16(%rsp), %rsi
    movq 8(%rsp), %rdx
    movq 0(%rsp), %rcx
    xorl %eax, %eax
    call sort_load
    movq %r12, %rsp
    popq %r12
    popq %rcx
    movq %rax, (%rcx)
    movq -112(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L152
    movq $2, %rax
    leave
    ret
.L152:
.L149:
    leaq -144(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L150
.L150:
    movq -144(%rbp), %rax
    pushq %rax
    movq -16(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    cmpq $0, %rax
    jne .L148
.L151:
    movq -176(%rbp), %rax
    pushq %rax
    movq -112(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movb %al, (%rcx)
    leaq -144(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movq %rax, (%rcx)
.L154:
    movq -144(%rbp), %rax
    pushq %rax
    movq -112(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L155
    movq -128(%rbp), %rax
    pushq %rax
    movq $262144, %rax
    popq %rcx
    cmpq %rax, %rcx
    setge %al
    movzbq %al, %rax
    cmpq $0, %rax
    je .L156
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    leaq .Lstr13(%rip), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call printf
    movq %r12, %rsp
    popq %r12
    movq $2, %rax
    leave
    ret
.L156:
    movq -192(%rbp), %rax
    pushq %rax
    movq -128(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    pushq %rax
    movq -176(%rbp), %rax
    pushq %rax
    movq -144(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    popq %rcx
    movq %rax, (%rcx)
    leaq -128(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
.L158:
    movq -144(%rbp), %rax
    pushq %rax
    movq -112(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L160
    movq -176(%rbp), %rax
    pushq %rax
    movq -144(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    movsbq (%rax), %rax
    pushq %rax
    movq $10, %rax
    popq %rcx
    cmpq %rax, %rcx
    setne %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L160
    movl $1, %eax
    jmp .L161
.L160:
    xorl %eax, %eax
.L161:
    cmpq $0, %rax
    je .L159
    leaq -144(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L158
.L159:
    movq -176(%rbp), %rax
    pushq %rax
    movq -144(%rbp), %rax
    popq %rcx
    addq %rcx, %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movb %al, (%rcx)
    leaq -144(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L154
.L155:
    leaq -144(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L164
.L162:
    movq -192(%rbp), %rax
    pushq %rax
    movq -144(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    movq %rax, -208(%rbp)
    leaq -160(%rbp), %rax
    pushq %rax
    movq -144(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    subq %rax, %rcx
    movq %rcx, %rax
    popq %rcx
    movq %rax, (%rcx)
.L166:
    movq -160(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setge %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L168
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -192(%rbp), %rax
    pushq %rax
    movq -160(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq -208(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    pushq %rax
    movq 16(%rsp), %rdi
    movq 8(%rsp), %rsi
    movq 0(%rsp), %rdx
    xorl %eax, %eax
    call sort_cmp
    movq %r12, %rsp
    popq %r12
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L168
    movl $1, %eax
    jmp .L169
.L168:
    xorl %eax, %eax
.L169:
    cmpq $0, %rax
    je .L167
    movq -192(%rbp), %rax
    pushq %rax
    movq -160(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    addq %rcx, %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    pushq %rax
    movq -192(%rbp), %rax
    pushq %rax
    movq -160(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    popq %rcx
    movq %rax, (%rcx)
    leaq -160(%rbp), %rax
    movq (%rax), %rcx
    subq $1, (%rax)
    movq %rcx, %rax
    jmp .L166
.L167:
    movq -192(%rbp), %rax
    pushq %rax
    movq -160(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    addq %rcx, %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    pushq %rax
    movq -208(%rbp), %rax
    popq %rcx
    movq %rax, (%rcx)
.L163:
    leaq -144(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L164
.L164:
    movq -144(%rbp), %rax
    pushq %rax
    movq -128(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    cmpq $0, %rax
    jne .L162
.L165:
    leaq -144(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    movq %rax, (%rcx)
    jmp .L172
.L170:
    movq -48(%rbp), %rax
    testq %rax, %rax
    je .L174
    movq -128(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    subq %rax, %rcx
    movq %rcx, %rax
    pushq %rax
    movq -144(%rbp), %rax
    popq %rcx
    subq %rax, %rcx
    movq %rcx, %rax
    jmp .L175
.L174:
    movq -144(%rbp), %rax
.L175:
    movq %rax, -208(%rbp)
    movq -48(%rbp), %rax
    testq %rax, %rax
    je .L176
    movq -208(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    addq %rcx, %rax
    jmp .L177
.L176:
    movq -208(%rbp), %rax
    pushq %rax
    movq $1, %rax
    popq %rcx
    subq %rax, %rcx
    movq %rcx, %rax
.L177:
    movq %rax, -224(%rbp)
    movq -192(%rbp), %rax
    pushq %rax
    movq -208(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    movq %rax, -240(%rbp)
    movq -64(%rbp), %rax
    testq %rax, %rax
    je .L178
    movq -144(%rbp), %rax
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    setg %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L178
    movl $1, %eax
    jmp .L179
.L178:
    xorl %eax, %eax
.L179:
    testq %rax, %rax
    je .L180
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -192(%rbp), %rax
    pushq %rax
    movq -224(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq -240(%rbp), %rax
    pushq %rax
    movq -80(%rbp), %rax
    pushq %rax
    movq 16(%rsp), %rdi
    movq 8(%rsp), %rsi
    movq 0(%rsp), %rdx
    xorl %eax, %eax
    call sort_cmp
    movq %r12, %rsp
    popq %r12
    pushq %rax
    movq $0, %rax
    popq %rcx
    cmpq %rax, %rcx
    sete %al
    movzbq %al, %rax
    testq %rax, %rax
    je .L180
    movl $1, %eax
    jmp .L181
.L180:
    xorl %eax, %eax
.L181:
    testq %rax, %rax
    je .L182
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    movq -192(%rbp), %rax
    pushq %rax
    movq -224(%rbp), %rax
    popq %rcx
    imulq $8, %rax
    addq %rcx, %rax
    movq (%rax), %rax
    pushq %rax
    movq -240(%rbp), %rax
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
    je .L182
    movl $1, %eax
    jmp .L183
.L182:
    xorl %eax, %eax
.L183:
    cmpq $0, %rax
    je .L184
    jmp .L171
.L184:
.L186:
    movq -240(%rbp), %rax
    movsbq (%rax), %rax
    cmpq $0, %rax
    je .L187
    pushq %r12
    movq %rsp, %r12
    andq $-16, %rsp
    subq $8, %rsp
    movq -240(%rbp), %rax
    movsbq (%rax), %rax
    pushq %rax
    movq 0(%rsp), %rdi
    xorl %eax, %eax
    call putchar
    movq %r12, %rsp
    popq %r12
    leaq -240(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L186
.L187:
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
.L171:
    leaq -144(%rbp), %rax
    movq (%rax), %rcx
    addq $1, (%rax)
    movq %rcx, %rax
    jmp .L172
.L172:
    movq -144(%rbp), %rax
    pushq %rax
    movq -128(%rbp), %rax
    popq %rcx
    cmpq %rax, %rcx
    setl %al
    movzbq %al, %rax
    cmpq $0, %rax
    jne .L170
.L173:
    movq $0, %rax
    leave
    ret
    leave
    ret
    .section .rodata
.Lstr0:
    .asciz "r"
.Lstr1:
    .asciz "sort: cannot open %s\n"
.Lstr2:
    .asciz "sort: input too large\n"
.Lstr3:
    .asciz "r"
.Lstr4:
    .asciz "sort: cannot open %s\n"
.Lstr5:
    .asciz "sort: input too large\n"
.Lstr6:
    .asciz "sort: unknown option -"
.Lstr7:
    .asciz "sort: out of memory\n"
.Lstr8:
    .asciz ""
.Lstr9:
    .asciz "sort: too many lines\n"
.Lstr10:
    .asciz "sort: unknown option -"
.Lstr11:
    .asciz "sort: out of memory\n"
.Lstr12:
    .asciz ""
.Lstr13:
    .asciz "sort: too many lines\n"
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
