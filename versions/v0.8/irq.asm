BITS 32
GLOBAL irq1_stub
GLOBAL irq0_stub
EXTERN keyboard_handler
EXTERN timer_handler

irq1_stub:
    pusha
	
    call keyboard_handler

    mov al, 0x20
    out 0x20, al

    popa
    iretd

irq0_stub:
    pusha

    call timer_handler

    mov al, 0x20
    out 0x20, al

    popa
    iretd
