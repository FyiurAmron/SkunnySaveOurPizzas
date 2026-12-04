/*
 * TEXT4.C -- OPL register write with the delay loop used by the game.
 *
 * GAME uses the same _SndOutput code as PIZZA but places it in _TEXT4.
 * The reference segment name (from -zC_TEXT4), far-function prologue and
 * explicit AX save identify a BC++ C translation unit; the fixed-length OPL
 * delay is inline assembly.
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
