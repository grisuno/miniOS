/** Docstring: void invokeNative(func, argv, stack_args): call a C function on
 * behalf of a WebAssembly module, AAPCS64.
 *
 * The WebAssembly runtime in FreeDom calls this with argv holding eight
 * floating-point arguments, eight integer arguments and then stack_args more,
 * 8 bytes each. FreeDom carries the x86-64 version only.
 */
#define INT_ARGS 64
#define STACK_ARGS 128

    .text
    .global invokeNative
    .type   invokeNative, %function
invokeNative:
    stp     x29, x30, [sp, #-16]!
    mov     x29, sp
    mov     x9, x0
    mov     x10, x1
    add     x11, x2, #1
    and     x11, x11, #~1
    sub     sp, sp, x11, lsl #3
    add     x12, x10, #STACK_ARGS
    mov     x13, sp
1:  cbz     x2, 2f
    ldr     x14, [x12], #8
    str     x14, [x13], #8
    sub     x2, x2, #1
    b       1b
2:  ldp     d0, d1, [x10, #0]
    ldp     d2, d3, [x10, #16]
    ldp     d4, d5, [x10, #32]
    ldp     d6, d7, [x10, #48]
    ldp     x0, x1, [x10, #(INT_ARGS + 0)]
    ldp     x2, x3, [x10, #(INT_ARGS + 16)]
    ldp     x4, x5, [x10, #(INT_ARGS + 32)]
    ldp     x6, x7, [x10, #(INT_ARGS + 48)]
    blr     x9
    mov     sp, x29
    ldp     x29, x30, [sp], #16
    ret
    .size   invokeNative, . - invokeNative
    .section .note.GNU-stack, "", %progbits
