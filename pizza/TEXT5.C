/*
 * TEXT5.C -- OPL register write with the delay loop used by the game.
 *
 * Reconstructed as a C translation unit: the reference segment is named
 * _TEXT5 (the name produced by -zC_TEXT5), and the far-function prologue and
 * the explicit AX save are BC++ code-generation patterns.  The OPL delay is
 * written as inline assembly because the original performs a fixed number of
 * port reads rather than a loop.
 */

void SndOutput(int reg, int val)
{
    (void)reg;
    (void)val;

    asm {
        push    ax
        mov     dx, 388h
        mov     ax, [bp+6]
        out     dx, al

        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx

        inc     dx
        mov     ax, [bp+8]
        out     dx, al
        dec     dx

        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx

        pop     ax
    }
}
