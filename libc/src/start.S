.global _start
.type _start, @function
_start:
    xorl %ebp, %ebp
    movq (%rsp), %rdi
    leaq 8(%rsp), %rsi
    leaq 16(%rsp,%rdi,8), %rdx
    andq $-16, %rsp
    call main
    movl %eax, %edi
    movl $231, %eax
    syscall
    hlt
.size _start, .-_start

.section .note.GNU-stack,"",@progbits
