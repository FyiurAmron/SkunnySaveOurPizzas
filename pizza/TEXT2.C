/*
 * TEXT2.C -- screen capture, palette and vertical-retrace helpers (PIZZA).
 *
 * The reference module was compiled with Borland C++ 3.00:
 *
 *     bcc -ml -f- -G -r- -k- -zC_TEXT2 -c
 *
 * _sync and _readpal are hardware helpers written as inline assembly.  The
 * bulk of _savepcx is C; its memory clear, palette scaling and screen-copy
 * loops are inline assembly because they touch VGA memory and ports directly.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>

void sync(void)
{
    asm push dx
    asm mov dx, 3dah
wait:
    asm in al, dx
    asm test al, 1
    asm jz wait
    asm pop dx
}

void readpal(char far *pal)
{
    asm mov cx, 100h
    asm les di, [bp+6]
    asm mov bl, 0
readpal_loop:
    asm mov dx, 3c7h
    asm mov al, bl
    asm out dx, al
    asm inc bl
    asm mov dx, 3c9h
    sync();
    asm in al, dx
    asm stosb
    sync();
    asm in al, dx
    asm stosb
    sync();
    asm in al, dx
    asm stosb
    asm loop readpal_loop
}

void savepcx(int width, int x, int split, int page2, int modex)
{
    /* The extra bytes reproduce the reference stack frame; BC++ keeps
       unused local arrays out of the frame, so the padding is part of the
       declared array sizes instead. */
    char header[0x80];
    char palette[0x302];
    char pcxfile[0x14];
    char row[0x142];
    char num[0x10];
    FILE *fp;
    char far *hdr;
    char far *pal;
    char far *rowp;
    int run;
    int bytes;
    int i;
    int rowlen;
    int srcrow;
    int y;
    int w;
    int srcpage;
    int xoff;

    hdr = header;
    pal = palette;
    rowp = row;

    sound(0x28);
    run = 1;
retry:
    strcpy(pcxfile, "COPY");
    itoa(run, row, 10);
    strcpy(num, "");
    strcpy(num, "000");
    i = 2;
    bytes = strlen(row);
    while (bytes >= 1) {
        num[i] = row[bytes - 1];
        i--;
        bytes--;
    }
    strcat(pcxfile, num);
    strcat(pcxfile, ".PCX");
    fp = fopen(pcxfile, "rb");
    if (!fp)
        goto name_ok;
    fclose(fp);
    run++;
    goto retry;

name_ok:
    asm push es
    asm push di
    asm mov cx, 40h
    asm les di, hdr
    asm xor ax, ax
    asm rep stosw
    asm pop di
    asm pop es

    readpal(pal);
    asm cld
    asm les di, pal
    asm mov cx, 300h
palette_loop:
    asm mov al, es:[di]
    asm shl al, 1
    asm shl al, 1
    asm mov es:[di], al
    asm inc di
    asm loop palette_loop

    header[0x00] = 0x0a;
    header[0x01] = 0x05;
    header[0x02] = 0x01;
    header[0x03] = 0x08;
    *(int *)(header + 0x04) = 0;
    *(int *)(header + 0x06) = 0;
    *(int *)(header + 0x08) = 0x13f;
    *(int *)(header + 0x0a) = 0xc7;
    *(int *)(header + 0x0c) = 0x140;
    *(int *)(header + 0x0e) = 0xc8;
    header[0x41] = 1;
    *(int *)(header + 0x42) = 0x140;
    *(int *)(header + 0x44) = 0;

    fp = fopen(pcxfile, "wb");
    fwrite(header, 0x80, 1, fp);

    split--;
    srcpage = 0;
    w = width;
    xoff = x;
    for (y = 0; y <= 199; y++) {
        srcrow = y;
        if (page2 != -1) {
            if (y > split) {
                srcrow = srcpage;
                srcpage++;
                xoff = 0;
            }
        }
        if (!modex)
            goto linear;
        asm push ds
        asm mov ax, w
        asm mul word ptr srcrow
        asm xor si, si
        asm mov cx, si
        asm shr si, 1
        asm shr si, 1
        asm add si, ax
        asm add si, xoff
        asm and cl, 3
        asm mov ah, cl
        asm mov cx, 140h
        asm les di, rowp
        asm mov bx, 0a000h
        asm mov ds, bx
        asm mov dx, 3ceh
    plane:
        asm mov al, 4
        asm out dx, ax
        asm mov al, [si]
        asm stosb
        asm inc ah
        asm cmp ah, 3
        asm jle plane_next
        asm inc si
        asm xor ah, ah
    plane_next:
        asm loop plane
        asm pop ds
        goto row_done;

linear:
        asm push ds
        asm mov ax, 140h
        asm mul word ptr srcrow
        asm mov si, ax
        asm mov cx, 0a0h
        asm les di, rowp
        asm mov bx, 0a000h
        asm mov ds, bx
        asm rep movsw
        asm pop ds

row_done:

        run = 0;
        i = 0;
        bytes = 0;
        rowlen = 0x140;
        do {
            run = 0;
            while (row[i + run] == row[i + run + 1] &&
                   i + run < rowlen &&
                   run < 0x3f)
                run++;
            if (run > 0) {
                fputc(run | 0xc0, fp);
                fputc(row[i], fp);
                i += run;
                bytes += 2;
            } else {
                if ((row[i] & 0xc0) == 0xc0) {
                    fputc(0xc1, fp);
                    bytes++;
                }
                fputc(row[i++], fp);
                bytes++;
            }
        } while (i < rowlen);
    }

    fputc(0x0c, fp);
    fwrite(palette, 0x300, 1, fp);
    fclose(fp);
    nosound();
}
