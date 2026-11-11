BITS 16
ORG 0x8000

start:

    cli

    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x9000


; --------------------------
; Get mode information
; --------------------------

    mov ax, 0x4F01
    mov cx, 0x115              ; 800x600x24
    mov di, mode_info
    int 0x10

    cmp ax, 0x004F
    jne error


    mov eax, [mode_info+40]
    mov [boot_info+0], eax

    mov ax, [mode_info+18]
    mov [boot_info+4], ax

    mov ax, [mode_info+20]
    mov [boot_info+6], ax

    mov al, [mode_info+25]
    mov [boot_info+8], al

    mov ax, [mode_info+16]
    mov [boot_info+9], ax


; --------------------------
; Set graphics mode
; --------------------------

    mov ax, 0x4F02
    mov bx, 0x4115
    int 0x10

    cmp ax,0x004F
    jne error


; --------------------------
; Load kernel
; --------------------------

    mov si, kernel_dap

    mov ah, 0x42
    mov dl, [0x7DFE]
    int 0x13
    jc disk_error


; --------------------------
; Enter protected mode
; --------------------------

    cli
    lgdt [gdt_descriptor]

    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp 0x08:protected_mode



BITS 32

protected_mode:

    mov ax,0x10
    mov ds,ax
    mov es,ax
    mov fs,ax
    mov gs,ax
    mov ss,ax

    mov esp,0x90000

    ; pass BootInfo*
    mov ebx, boot_info

    jmp 0x08:0x10000



BITS 16

error:
    jmp $

disk_error:
    jmp $


boot_info:
    dd 0
    dw 0
    dw 0
    db 0
    dw 0


mode_info:
times 256 db 0


kernel_dap:
    db 0x10
    db 0
    dw 80
    dw 0x0000
    dw 0x1000
    dq 2


gdt_start:
dq 0

gdt_code:
    dw 0xFFFF
    dw 0
    db 0
    db 10011010b
    db 11001111b
    db 0

gdt_data:
    dw 0xFFFF
    dw 0
    db 0
    db 10010010b
    db 11001111b
    db 0

gdt_end:

gdt_descriptor:
    dw gdt_end-gdt_start-1
    dd gdt_start

times 512-($-$$) db 0		; pad boot2 to exactly one sector
