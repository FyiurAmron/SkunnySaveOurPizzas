.286

EXTRN _SndOutput:FAR

_TEXT3 SEGMENT WORD PUBLIC 'CODE'
    ASSUME CS:_TEXT3
    ORG 0
PUBLIC _SetFreq
_SetFreq:
    push bp
    mov bp, sp
    mov ax, [bp+0Ah]
    sub ax, 2000h
    je setfreq_3c
    sar ax, 1
    sar ax, 1
    sar ax, 1
    sar ax, 1
    sar ax, 1
    mov cx, ax
    mov bx, ds:[1E24h]
    shl bx, 1
    neg bx
    db 81h, 0C3h, 44h, 00h    ; add bx, 42h (force 81 /r encoding)
    jmp bx
    nop
    REPT 11
    db 03h, 0C1h
    ENDM
setfreq_3c:
    add ah, [bp+8]
    add ax, 8
    sar ax, 1
    sar ax, 1
    sar ax, 1
    sar ax, 1
    jge setfreq_51
    xor ax, ax
    jmp setfreq_59
    nop
setfreq_51:
    cmp ax, 5FFh
    jl setfreq_59
    mov ax, 5FFh
setfreq_59:
    mov di, ax
    shr di, 1
    shr di, 1
    shr di, 1
    shr di, 1
    mov dx, di
    mov bl, [di+0634h]
    xor bh, bh
    mov di, bx
    shl di, 1
    shl di, 1
    shl di, 1
    shl di, 1
    shl di, 1
    shl ax, 1
    and ax, 1Fh
    add di, ax
    mov ax, [di+0454h]
    mov di, dx
    mov bl, [di+05D4h]
    dec bl
    or ax, ax
    jge setfreq_90
    inc bl
setfreq_90:
    or bl, bl
    jge setfreq_98
    inc bl
    sar ax, 1
setfreq_98:
    push bx
    push ax
    xor ah, ah
    push ax
    mov al, 0A0h
    add al, [bp+6]
    push ax
    call far ptr _SndOutput
    add sp, 4
    pop ax
    pop bx
    mov al, ah
    and al, 3
    shl bl, 1
    shl bl, 1
    add al, bl
    add al, [bp+0Ch]
    xor ah, ah
    push ax
    push ax
    mov ax, 0B0h
    add ax, [bp+6]
    push ax
    call far ptr _SndOutput
    add sp, 4
    pop ax
    pop bp
    retf
_TEXT3 ENDS

    END
