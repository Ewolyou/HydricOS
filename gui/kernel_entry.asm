BITS 32
GLOBAL _start
EXTERN kernel_main	; kernel_main lives in kernel.c

_start:
	push ebx	; boot_info ptr passed by boot2, arg for kernel_main
	call kernel_main
.hang:
	cli
	hlt
	jmp .hang
