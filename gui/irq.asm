BITS 32

GLOBAL irq1_stub
GLOBAL irq12_stub

EXTERN keyboard_handler
EXTERN mouse_handler

irq1_stub:
	pusha

	call keyboard_handler

	mov al, 0x20
	out 0x20, al

	popa
	iretd


irq12_stub:
	pusha

	call mouse_handler

	; EOI to slave PIC
	mov al, 0x20
	out 0xA0, al

	; EOI to master PIC
	mov al, 0x20
	out 0x20, al

	popa
	iretd
