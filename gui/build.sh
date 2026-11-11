#!/bin/bash
set -e

nasm -f bin boot.asm -o boot.bin
nasm -f bin boot2.asm -o boot2.bin
nasm -f elf32 irq.asm -o irq.o
nasm -f elf32 kernel_entry.asm -o entry.o

i686-elf-gcc -ffreestanding -m32 -c lib/gui.c -o gui.o
i686-elf-gcc -ffreestanding -m32 -c lib/system.c -o system.o
i686-elf-gcc -ffreestanding -m32 -c lib/idt.c -o idt.o
i686-elf-gcc -ffreestanding -m32 -c lib/pic.c -o pic.o
#i686-elf-gcc -ffreestanding -m32 -c lib/irq.c -o irq.o
i686-elf-gcc -ffreestanding -m32 -c lib/console.c -o console.o
i686-elf-gcc -ffreestanding -m32 -c kernel.c -o kernel.o
i686-elf-gcc -ffreestanding -m32 -c shell.c -o shell.o
i686-elf-gcc -ffreestanding -m32 -c lib/mouse.c -o mouse.o

i686-elf-ar rcs libsystem.a gui.o system.o mouse.o
i686-elf-ar rcs libconsole.a console.o idt.o pic.o irq.o

i686-elf-ld -T linker.ld -o kernel.elf entry.o kernel.o shell.o -L. \
-lconsole -lsystem

i686-elf-objcopy -O binary kernel.elf kernel.bin

# force kernel.bin to be 80 sectors
truncate -s 40960 kernel.bin

cat boot.bin boot2.bin kernel.bin > hydric-os.bin
# force hydric-os.bin to be 32127 sectors
truncate -s 16449024 hydric-os.bin
echo "Done: hydric-os.bin ($(stat -c%s hydric-os.bin) bytes)"
