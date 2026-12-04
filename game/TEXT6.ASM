.286

_TEXT6 SEGMENT BYTE PUBLIC 'CODE'
    ASSUME CS:_TEXT6
    ORG 0
PUBLIC _getjoy
_getjoy:
    push si
    mov word ptr ds:[0D3E0h], 0
    mov word ptr ds:[0D3DEh], 0
    db 31h, 0DBh ; xor bx,bx
    mov word ptr ds:[0D3D6h], bx
    mov word ptr ds:[0D3D4h], bx
    db 31h, 0F6h ; xor si,si
    mov al, 0
    mov dx, 201h
    cli
    out dx, al
getjoy_20:
    mov dx, 201h
    in al, dx
    test al, 10h
    jne getjoy_2e
    mov word ptr ds:[0D3E0h], 1
getjoy_2e:
    test al, 20h
    jne getjoy_38
    mov word ptr ds:[0D3DEh], 1
getjoy_38:
    mov ah, 0
    and ax, 1
    add word ptr ds:[0D3D6h], ax
    mov dx, 201h
    in al, dx
    mov ah, 0
    and ax, 2
    add word ptr ds:[0D3D4h], ax
    inc si
    mov dx, 201h
    in al, dx
    test al, 3
    jne getjoy_5c
    mov ax, 1
    jmp getjoy_5e
getjoy_5c:
    db 31h, 0C0h ; xor ax,ax
getjoy_5e:
    push ax
    db 09h, 0F6h ; or si,si
    jge getjoy_68
    mov ax, 1
    jmp getjoy_6a
getjoy_68:
    db 31h, 0C0h ; xor ax,ax
getjoy_6a:
    pop dx
    db 09h, 0C2h ; or dx,ax
    je getjoy_20
    sti
    mov ax, word ptr ds:[0D3D4h]
    mov bx, 2
    cwd
    idiv bx
    mov word ptr ds:[0D3D4h], ax
    db 09h, 0F6h ; or si,si
    jge getjoy_88
    mov word ptr ds:[0D3DCh], 1
    jmp getjoy_fa
getjoy_88:
    db 30h, 0C0h ; xor al,al
    mov byte ptr ds:[0D3C9h], al
    mov byte ptr ds:[0D3C8h], al
    mov byte ptr ds:[0D3CBh], al
    mov byte ptr ds:[0D3CAh], al
    mov cl, 1
    mov bx, word ptr ds:[0D3DAh]
    mov ax, word ptr ds:[0D3D6h]
    shl ax, 1
    db 39h, 0D8h ; cmp ax,bx
    jge getjoy_b6
    db 89h, 0DAh ; mov dx,bx
    db 29h, 0C2h ; sub dx,ax
    inc dx
    cmp dx, word ptr ds:[0D3D2h]
    jl getjoy_b4
    mov byte ptr ds:[0D3C9h], cl
getjoy_b4:
    jmp getjoy_c9
getjoy_b6:
    db 39h, 0D8h ; cmp ax,bx
    jl getjoy_c9
    db 89h, 0C2h ; mov dx,ax
    db 29h, 0DAh ; sub dx,bx
    inc dx
    cmp dx, word ptr ds:[0D3D0h]
    jl getjoy_c9
    mov byte ptr ds:[0D3C8h], cl
getjoy_c9:
    mov bx, word ptr ds:[0D3D8h]
    mov ax, word ptr ds:[0D3D4h]
    shl ax, 1
    db 39h, 0D8h ; cmp ax,bx
    jge getjoy_e7
    db 89h, 0DAh ; mov dx,bx
    db 29h, 0C2h ; sub dx,ax
    inc dx
    cmp dx, word ptr ds:[0D3CEh]
    jl getjoy_e5
    mov byte ptr ds:[0D3CBh], cl
getjoy_e5:
    jmp getjoy_fa
getjoy_e7:
    db 39h, 0D8h ; cmp ax,bx
    jle getjoy_fa
    db 89h, 0C2h ; mov dx,ax
    db 29h, 0DAh ; sub dx,bx
    inc dx
    cmp dx, word ptr ds:[0D3CCh]
    jl getjoy_fa
    mov byte ptr ds:[0D3CAh], cl
getjoy_fa:
    pop si
    retf
    pop si
    retf
    db 0
    db 0                ; GAME has one more pad byte
_TEXT6 ENDS

    END
