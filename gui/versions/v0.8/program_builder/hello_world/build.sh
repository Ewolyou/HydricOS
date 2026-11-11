#!/bin/bash
set -e

i686-elf-gcc -ffreestanding -m32 -c hello_world.c -o hello_world.o  # compile the program with -ffreestanding and -m32
i686-elf-ld -T ../program.ld -o hello_world.elf hello_world.o # link program.ld
i686-elf-objcopy -O binary hello_world.elf hello_world.bin # turn the ELF into raw binary
echo "Done: hello_world.bin ($(stat -c%s hello_world.bin) bytes)"
