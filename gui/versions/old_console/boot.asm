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

    ; LBA read packet on stack
    mov si, dap
    mov ah, 0x42
    mov dl, [BOOT_DRIVE]
    int 0x13
    jc disk_error

    mov ah, 0x0E
    mov al, 'B'
    int 0x10

    cli
    lgdt [gdt_descriptor]

    mov ah, 0x0E
    mov al, 'C'
    int 0x10

    mov eax, cr0
    or eax, 1
    mov cr0, eax
    jmp 0x08:protected_mode

BITS 32
protected_mode:
    mov byte [0xB8000], 'P'
    mov byte [0xB8001], 0x0F

    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov fs, ax
    mov gs, ax
    mov esp, 0x7000

    mov byte [0xB8002], 'Q'
    mov byte [0xB8003], 0x0F

    db 0xEA
    dd 0x10000
    dw 0x08

BITS 16
hang:
    jmp hang

disk_error:
    mov ah, 0x0E
    mov al, 'E'
    int 0x10
    jmp $

BOOT_DRIVE: db 0

; LBA disk address packet
dap:
    db 0x10         ; packet size
    db 0            ; reserved
    dw 80           ; sectors to read
    dw 0x0000       ; buffer offset
    dw 0x1000       ; buffer segment = 0x1000:0000 = 0x10000
    dq 1            ; start LBA sector 1 (sector after boot)

gdt_start:
    dq 0
gdt_code:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10011010b
    db 11001111b
    db 0x00
gdt_data:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10010010b
    db 11001111b
    db 0x00
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

times 510-($-$$) db 0
dw 0xAA55
