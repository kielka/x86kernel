main: link.ld kernel.asm kernel.c
	nasm -f elf32 kernel.asm -o kasm.o
	gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -nostdlib -c kernel.c -o kc.o
	ld -m elf_i386 -T link.ld -o kernel kasm.o kc.o
	qemu-system-i386 -kernel kernel
	rm kasm.o kc.o kernel