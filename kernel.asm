;;kernel.asm
bits 32 ; nasm directive - 32 bit
section .text
    ;multiboot spec
    ;https://www.gnu.org/software/grub/manual/multiboot/multiboot.html
    align 4
    dd 0x1BADB002; magic
    dd 0x00; flags
    dd - (0x1BADB002 + 0x00) ;checksum. m+f+c should be zero

global start
extern kmain; defined in c

read_port:
    mov edx, [esp + 4]; argument -> gets pushed into stack so just read from stack
    in al, dx; IN io port
    ret

load_idt:
    mov edx, [esp + 4]
    lidt [edx]
    sti
    ret

keyboard_handler:
    call keyboard_handler_main
    iretd

write_port:
    mov edx, [esp + 4]; (1/2) arguments
    mov al, [esp + 4 + 4]; (2/2) arguments
    out dx, al; OUT io port
    ret

start:
    cli; = clear-interrupts
    mov esp, stack_space; set stack pointer
    call kmain
    hlt; halt cpu

section .bss
resb 8192; REserved Space in Bytes => 8KB for stack
stack_space: