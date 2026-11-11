BITS 16
ORG 0x7C00

start:
    cli

    mov [BOOT_DRIVE], dl

    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00


    mov ah, 0x0E
    mov al, 'A'
    int 0x10


    ; Load boot2
    mov si, boot2_dap
    mov ah, 0x42
    mov dl, [BOOT_DRIVE]
    int 0x13

    jc disk_error


    mov ah,0x0E
    mov al,'B'
    int 0x10


    ; Save boot drive
    mov al,[BOOT_DRIVE]
    mov [0x7DFE],al


    jmp 0x0000:0x8000



disk_error:
    mov ah,0x0E
    mov al,'E'
    int 0x10
    jmp $



BOOT_DRIVE db 0


boot2_dap:
    db 0x10
    db 0
    dw 1          ; boot2 size
    dw 0x8000
    dw 0
    dq 1



times 510-($-$$) db 0
dw 0xAA55
