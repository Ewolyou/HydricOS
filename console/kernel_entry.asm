BITS 32
GLOBAL _start
GLOBAL keyboard_isr_stub
EXTERN kernel_main
EXTERN keyboard_handler

_start:
    mov byte [0xB8002], 'X'
    mov byte [0xB8003], 0x0F
    
    mov esp, 0x90000            
    mov ebp, esp
    
    call kernel_main

.hang:
    jmp .hang

keyboard_isr_stub:
    pusha
    push ds
    push es
    push fs
    push gs

    mov ax, 0x10
    mov ds, ax
    mov es, ax

    call keyboard_handler
    
    mov al, 0x20
    out 0x20, al

    pop gs
    pop fs
    pop es
    pop ds
    popa
    
    iret
