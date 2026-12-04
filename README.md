```
sudo apt install nasm gcc-multilib qemu-system-x86
```

```
nasm -f elf32 kernel.asm -o kasm.o
gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -nostdlib -c kernel.c -o kc.o
ld -m elf_i386 -T link.ld -o kernel kasm.o kc.o
qemu-system-i386 -kernel kernel
rm kasm.o kc.o kernel
```

lub po prostu:

```
make
```
