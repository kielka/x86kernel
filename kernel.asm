;;kernel.asm
bits 32 ; nasm directive - 32 bit
section .text

global start
extern kmain; defined in c

start:
    cli
    mov esp, stack_space; set stack pointer
    call kmain
    hlt; halt cpu

section .bss
resb 8192; 8KB for stack
stack_space