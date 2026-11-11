#!/bin/bash
set -e

i686-elf-gcc -ffreestanding -m32 -c input.c -o input.o  # compile the program with -ffreestanding and -m32
i686-elf-ld -T ../program.ld -o input.elf input.o # link program.ld
i686-elf-objcopy -O binary input.elf input.bin # turn the ELF into raw binary
echo "Done: input.bin ($(stat -c%s input.bin) bytes)"
