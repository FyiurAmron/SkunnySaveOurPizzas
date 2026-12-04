/*
 * PIZZA.EXE main module (_TEXT1) - reconstructed from the reference executable.
 *
 * The reference module was compiled with Borland C++ 3.00:
 *
 *     bcc -ml -f- -G -r- -k- -a -zC_TEXT1 -c
 *
 * (-a aligns switch jump tables with a 00 pad byte, -G produces the duplicated
 * function epilogue, -k- omits the frame in functions without locals; no -O is
 * used.  BCC names a C module's code segment <module>_TEXT by default; -zC
 * sets the code segment name, which is how the reference gets _TEXT1 instead
 * of TEXT1_TEXT.)  The object was linked with TLINK 5.0 /v /c and contributes
 * the _TEXT1 code, the 0x94..0x920 part of DGROUP and the _BSS segment.
 *
 * The heap frees use free() rather than farfree().  In the large model both
 * names resolve to the same FARHEAP entry point, so the code is identical, but
 * the original EXTDEF order interns _free before _farfree in the TLINK debug
 * name pool.
 *
 * The functions below reproduce the reference instruction bytes exactly.
 * Globals are declared in the original order because the compiler allocates
 * them from the end of the segment backwards.
 *
 * Several routines use inline assembly.  Borland C++ 3.00 does not accept
 * labels inside an asm block, but it does let an asm jump target a C label;
 * the original source uses that form (see paws below).
 */

#include <stdio.h>
#include <string.h>
#include <alloc.h>
#include <dos.h>
#include <stdlib.h>

struct score {
    char name[0x16];
    long score;
};

struct level {
    char pad0[0x26];
    long f26;
    int f2a;
    char pad2c[6];
    int f32;
    char pad34[0x14];
};

struct smvoice {
    int f0;
    int len;
    int f4;
    int f6;
    char far *ptr;
};

struct smu {
    int f0;
    char pad2[6];
    char far *ptr;
    int f_c;
};

struct chan {
    int state;
    unsigned char chan;
    unsigned char pad;
    int dur;
    int unk;
    char far *seq;
    int pos;
};

struct game {
    char pad0[0x2c];
    int game_num;
    char pad2e[4];
    int music_on;
    char pad34[2];
    int joy_type;
    int demo_level;
    char pad3a[0xa];
    int calx[2];
    int caly[2];
    int beeper_on;
    int blaster_on;
    char pad50[4];
    long score;
    char pad58[8];
    int snd_blast;
    int snd_adlib;
    char pad64[2];
    int difficulty;
    int snd_reset;
    int calcx;
    int calcy;
    char intr_num_file;
    char pad6f;
    unsigned int io_addx_file;
    int level;
    char pad74[0xa8];
};

/* DGROUP BSS, in the original declaration order (the compiler allocates
   globals from the end of the segment backwards). */
char far *stars[10];
char cline[10][0x52];
char pcxfile[0x14];
int numarg;
int l_x;
int l_y;
int MAXLEV;
int ENDLEV;
int tardx;
int tardy;
int chefx;
int chefy;
int windx;
int windy;
int wid1;
int dep1;
int wframe;
int cframe;
int rec_num;
int sx;
int sy;
int rx;
int ry;
int nutx;
int nuty;
int origx;
int origy;
int opt;
int c;
int wlev;
int nostick;
int rcmac;
int is_adlib;
int is_blast;
int data_add;
int snd;
int nutframe;
char far *sptr;
char far *heroptr[40];
long logdat[2];
char opal[0x300];
char numstr[0x50];
char mystr[0x50];
char fil[0x50];
char ptback[0xa0];
long tick2;
int lp;
int bbx;
int bby;
int pitchRange;
int last_voice;
char intr_num;
unsigned int io_addx;
char current_vol[12];
char save_vol[12];
char far *inst;
int finlev;
char messages[20][0x3C];
char promptstr[0x28];
struct score stab[16];
struct game game;
struct level game_level[22];
struct smvoice smvoice[16];
struct smu smu[10];
struct chan adbeep;
char far *smp;
int intimer;
int elapmov;
int elapgame;
int fsw;
int numlib;
int shareware;
unsigned oldseg1;
unsigned oldoff1;
unsigned oldseg2;
unsigned oldoff2;
unsigned long ticker;
unsigned long my_clock;
unsigned long nutclock;
char pal1[0x300];
char palst[0x300];
char palstory[0x300];
char far *bufpage;
char far *picbuf;
char far *vidram;
int up;
int down;
int left;
int right;
char far *picbufs[40];
char far *bigfontdata;
char far *bfontptr[50];
char far *nut[4];
char far *nutdata;
char savnut[8];
static unsigned char op_tab[9] = {0, 1, 2, 8, 9, 10, 16, 17, 18};

extern int datax;
extern int datay;
extern int button1;
extern int button2;
extern int noj;

int force_config(void)
{
    int result = 0;

    asm {
        push ax
        push bx
        mov ah, 2
        mov al, intr_num
        mov bx, io_addx
        int 63h
        mov result, ax
        pop bx
        pop ax
    }

    if (result == 0)
        result = 1;
    else
        result = 0;
    return result;
}

int scan_for_blast(void)
{
    int result;

    result = force_config();
    return result;
}

void clearkb(void);

void no_mem(void)
{
    asm mov ax, 3
    asm int 10h
    putchar(7);
    printf("This program requires (approx) 480k of conventional memory\n");
    printf("This amount is not available. You can try the following to\n");
    printf("Remedy this situation.\n");
    printf("1. Load DOS high\n");
    printf("2. Remove TSR's or DEVICE DRIVERS from your CONFIG.SYS or AUTOEXEC.BAT\n");
    printf("3. Make a bootable floppy disk with the CONFIG.SYS reading\n");
    printf("   FILES=10\n");
    printf("   BUFFERS=30\n");
    printf("4. Give up and miss the best graphics you have ever seen!\n");
    clearkb();
    getch();
}

int getmem(void)
{
    long shifted;
    long bytes;
    int paragraphs;

    asm mov ah, 0x48
    asm mov bx, 0xffff
    asm int 0x21
    asm mov paragraphs, bx
    bytes = (long)paragraphs;
    if (bytes < 0)
        bytes += 0xFFFF;
    shifted = bytes << 4;
    if (shifted - 0x5FEF0L < 0)
        return -1;
    return 0;
}

void stmode(unsigned char mode)
{
    asm mov al, 1
    asm mov ah, 0x12
    asm mov bl, 0x31
    asm int 0x10
    asm xor ah, ah
    asm mov al, mode
    asm int 0x10
    asm mov al, 0
    asm mov ah, 0x12
    asm mov bl, 0x31
    asm int 0x10
    asm xor ah, ah
    asm mov al, mode
    asm int 0x10
}

void paws(int ticks)
{
    unsigned long end;

wait1:
    asm mov ax, intimer
    asm cmp ax, 0
    asm jne wait1

    asm cli
    ticker = 0;
    asm sti

    end = ticker + ticks;
    while (ticker < end)
        ;
}

int eschit(void)
{
    int key;

    if (kbhit())
    {
        key = getch();
        if (key == 27)
            return 1;
        else
            return 0;
    }
}

void getjoy(void);

int waitbutton(void)
{
    if (nostick)
        return 0;
    for (;;)
    {
        getjoy();
        if (button1 || button2)
            return 0;
        if (eschit())
            return 1;
    }
}

int clearbutton(void)
{
    if (nostick)
        return 0;
    for (;;)
    {
        getjoy();
        if (!button1 && !button2)
            return 0;
        if (eschit())
            return 1;
    }
}

void copypage(char far *src, char far *dst);
void drawbox(int x1, int y1, int x2, int y2, int color);
void centx(int *x, int width);
void centy(int *y, int height);
void pufont(int x, int y, char far *s, int color);
void near plotsprite(int x, int y, int w, int h, char far *sprite, int frame,
                     int color);
void drawtext(int x, int y, int count, int color);

void drawtop(void)
{
    int x;
    int y;
    char buf[0x64];

    strcpy(buf, messages[0]);
    drawbox(0, 0, 320, 200, 0);
    strcpy(messages[0], "JOYSTICK CALIBRATION");
    x = 0x28;
    centx(&x, strlen(messages[0]) * 10);
    y = 0xC;
    drawtext(x, y, 1, 0);
    strcpy(messages[0], buf);
}

int calibok(void)
{
    int step;
    int button;
    int x;
    int y;

    copypage(vidram, bufpage);
    strcpy(messages[0], "");
    x = 0;
    y = 0;
    datax = 0;
    datay = 0;
    drawtop();
    clearkb();
    getjoy();
    if (noj || nostick)
    {
        strcpy(messages[0], "CANNOT FIND JOYSTICK!");
        drawtext(x, y, 1, 2);
        putchar(7);
        getch();
        copypage(bufpage, vidram);
        return 0;
    }
    strcpy(messages[0], "IF YOUR JOYSTICK HAS");
    strcpy(messages[1], "AUTO FIRE CAPABILITY");
    strcpy(messages[2], "PLEASE ENSURE THAT IT");
    strcpy(messages[3], "IS SWITCHED OFF.");
    strcpy(messages[4], "PRESS A KEY WHEN READY.");
    clearkb();
    drawtext(x, y, 5, 2);
    getch();
    step = 1;
    button = 0;
    clearkb();
loop:
    switch (step)
    {
    case 1:
        strcpy(messages[0], "CENTER JOYSTICK");
        break;
    case 2:
        strcpy(messages[0], "MOVE JOYSTICK TO TOP LEFT");
        break;
    case 3:
        strcpy(messages[0], "MOVE JOYSTICK TO BOTTOM RIGHT");
        break;
    }
    strcpy(messages[1], "AND PRESS BUTTON");
    button = clearbutton();
    drawtop();
    drawtext(x, y, 2, 2);
    if (button)
        goto done;
    button = waitbutton();
    if (button)
        goto done;
    switch (step)
    {
    case 1:
        game.calcx = datax * 2;
        game.calcy = datay * 2;
        step = 2;
        break;
    case 2:
        game.calx[0] = datax * 2;
        game.caly[0] = datay * 2;
        step = 3;
        break;
    case 3:
        game.calx[1] = datax * 2;
        game.caly[1] = datay * 2;
        step = 4;
        break;
    }
    if (step == 4)
        goto done;
    goto loop;
done:
    copypage(bufpage, vidram);
    if (button == 0)
        return 1;
    else
        return 0;
}

void centx(int *x, int width)
{
    *x = (320 - width) / 2;
}

void centy(int *y, int height)
{
    *y = (200 - height) / 2;
}

void pufont(int x, int y, char far *s, int color)
{
    int i;
    int code;
    int ok;

    i = 0;
    for (;;)
    {
        if (!s[i])
            break;
        if (s[i] != ' ')
        {
            ok = 0;
            if (s[i] >= 'A' && s[i] <= 'Z')
            {
                ok = 1;
                code = s[i] - 'A';
            }
            else if (s[i] >= '0' && s[i] <= '9')
            {
                ok = 1;
                code = s[i] - 0x16;
            }
            else
            {
                ok = 1;
                switch (s[i])
                {
                case '(': code = 0x24; break;
                case ')': code = 0x25; break;
                case '.': code = 0x26; break;
                case ',': code = 0x27; break;
                case '?': code = 0x28; break;
                case '/': code = 0x29; break;
                case '&': code = 0x2b; break;
                case '*': code = 0x2c; break;
                case '!': code = 0x2d; break;
                default: ok = 0; break;
                }
            }
            if (ok)
                plotsprite(x, y, 12, 9, bfontptr[code], 0, color);
        }
        x += 10;
        i++;
    }
}

void drawtext(int x, int y, int count, int color)
{
    int i;
    int flag;
    int dy;

    if (color == 2)
    {
        flag = 1;
        dy = count * 12;
        centy(&y, dy);
        color = 0;
    }
    else
        flag = 0;
    i = 1;
    for (; i <= count; i++)
    {
        if (flag)
            centx(&x, strlen(messages[i-1]) * 10);
        pufont(x, y, messages[i-1], color);
        y += 12;
    }
}

void drawline(int x, int y, int count, char far *src, char height, int page)
{
    asm {
        mov ax, page
        cmp ax, 1
        je isbuf
        mov ax, 0xa000
        mov es, ax
        xor di, di
        jmp have_dst
    }
isbuf:
    asm les di, bufpage
have_dst:
    asm {
        mov ax, 0x140
        mul y
        add di, ax
        add di, x
        mov dl, byte ptr height
        mov dh, dl
        mov cx, count
        push ds
        lds si, src
    }
outer:
    asm xor bx, bx
    asm lodsb
    asm mov dl, dh
inner:
    asm {
        mov es:[bx+di], al
        add bx, 0x140
        dec dl
        jne inner
        inc di
        loop outer
        pop ds
    }
}

void drawbox(int x, int y, int w, int h, int page)
{
    int i;
    int j;
    int c;
    char buf[0x142];

    c = 0;
    if (!shareware)
        c = 0xe;

    for (i = 1; i <= w; i++)
        buf[i-1] = c + 0x25;
    drawline(x, y, w, buf, 1, page);
    y++;

    j = 0;
    buf[j++] = c + 0x2e;
    for (i = 1; i <= w - 2; i++)
        buf[j++] = c + 0x28;
    buf[j++] = c + 0x25;
    drawline(x, y, w, buf, 1, page);
    y++;

    j = 0;
    buf[j++] = c + 0x2e;
    for (i = 1; i <= w - 3; i++)
        buf[j++] = c + 0x2c;
    buf[j++] = c + 0x28;
    buf[j++] = c + 0x25;
    drawline(x, y, w, buf, 3, page);
    y += 3;

    j = 0;
    buf[j++] = c + 0x2e;
    for (i = 1; i <= 3; i++)
        buf[j++] = c + 0x2c;
    buf[j++] = c + 0x28;
    for (i = 1; i <= w - 10; i++)
        buf[j++] = c + 0x2e;
    for (i = 1; i <= 3; i++)
        buf[j++] = c + 0x2c;
    buf[j++] = c + 0x28;
    buf[j++] = c + 0x25;
    drawline(x, y, w, buf, 1, page);
    y++;

    j = 0;
    buf[j++] = c + 0x2e;
    for (i = 1; i <= 3; i++)
        buf[j++] = c + 0x2c;
    buf[j++] = c + 0x28;
    buf[j++] = c + 0x25;
    for (i = 1; i <= w - 12; i++)
        buf[j++] = c + 0x28;
    buf[j++] = c + 0x2e;
    for (i = 1; i <= 3; i++)
        buf[j++] = c + 0x2c;
    buf[j++] = c + 0x28;
    buf[j++] = c + 0x25;
    drawline(x, y, w, buf, h - 12, page);
    y += h - 12;

    j = 0;
    buf[j++] = c + 0x2e;
    for (i = 1; i <= 3; i++)
        buf[j++] = c + 0x2c;
    buf[j++] = c + 0x28;
    for (i = 1; i <= w - 11; i++)
        buf[j++] = c + 0x25;
    buf[j++] = c + 0x2e;
    for (i = 1; i <= 3; i++)
        buf[j++] = c + 0x2c;
    buf[j++] = c + 0x28;
    buf[j++] = c + 0x25;
    drawline(x, y, w, buf, 1, page);
    y++;

    j = 0;
    buf[j++] = c + 0x2e;
    for (i = 1; i <= 3; i++)
        buf[j++] = c + 0x2c;
    for (i = 1; i <= w - 9; i++)
        buf[j++] = c + 0x28;
    for (i = 1; i <= 3; i++)
        buf[j++] = c + 0x2c;
    buf[j++] = c + 0x28;
    buf[j++] = c + 0x25;
    drawline(x, y, w, buf, 1, page);
    y++;

    j = 0;
    buf[j++] = c + 0x2e;
    for (i = 1; i <= w - 3; i++)
        buf[j++] = c + 0x2c;
    buf[j++] = c + 0x28;
    buf[j++] = c + 0x25;
    drawline(x, y, w, buf, 3, page);
    y += 3;

    for (i = 1; i <= w; i++)
        buf[i-1] = c + 0x2e;
    drawline(x, y, w, buf, 1, page);
}

int lib_find(char far *name);
void lib_read(char far *buf, unsigned long size);

void getfont(void)
{
    char far *p;

    bigfontdata = malloc(0x13d4);
    nutdata = malloc(0x1e0);
    lib_find("SFONT.SP");
    lib_read(bigfontdata, 0x13d4L);
    lib_read(nutdata, 0x1e0L);

    p = bigfontdata;
    c = 0x6c;
    for (lp = 0; lp <= 0x2e; lp++)
    {
        bfontptr[lp] = p;
        p += c;
    }
    p = nutdata;
    c = 0x78;
    for (lp = 0; lp <= 3; lp++)
    {
        nut[lp] = p;
        p += c;
    }
}

int getakey(void)
{
    int key;

    right = 0;
    left = 0;
    up = 0;
    down = 0;
    key = getch();
    if (key == 0)
    {
        key = getch();
        if (key == 'M')
            right = 1;
        if (key == 'K')
            left = 1;
        if (key == 'H')
            up = 1;
        if (key == 'P')
            down = 1;
        return 0;
    }
    clearkb();
    return key;
}

void read_head(char far *name)
{
    FILE *fp;
    int i;

    fp = fopen(name, "rb");
    fread(&game, 0x11c, 1, fp);
    for (i = 0; i <= game.game_num - 1; i++)
        fread(&game_level[i], 0x48, 1, fp);
    fclose(fp);
    MAXLEV = game.game_num;
}

void write_head(char far *name)
{
    FILE *fp;
    int i;

    fp = fopen(name, "rb+");
    fwrite(&game, 0x11c, 1, fp);
    for (i = 0; i <= game.game_num - 1; i++)
        fwrite(&game_level[i], 0x48, 1, fp);
    fclose(fp);
}

int isvga(void)
{
    unsigned char r = 0;

    asm mov ah, 0x1a
    asm xor al, al
    asm int 0x10
    asm mov r, al
    if (r == 0x1a)
        r = 1;
    return r;
}

void getinst(void)
{
    FILE *fp;

    if (inst == 0)
        inst = malloc(0x804);
    if (inst == 0)
    {
        putchar(7);
        return;
    }
    fp = fopen("AUDIO.INS", "rb");
    fread(inst, 0x800, 1, fp);
    fclose(fp);
}

void SndOutput(char reg, char val);
void SetFreq(unsigned char chan, char a, char b, int vol);

void init_card(void)
{
    int i;

    for (i = 1; i <= 0xf5; i++)
        SndOutput(i, 0);
    SndOutput(4, 6);
}

int adlibhere(void)
{
    int a;
    int b;
    unsigned i;

    SndOutput(4, 0x60);
    SndOutput(4, 0x80);
    a = inp(0x388);
    SndOutput(2, 0xff);
    SndOutput(4, 0x21);
    for (i = 0; i < 0xc8; i++)
        inp(0x388);
    b = inp(0x388);
    SndOutput(4, 0x60);
    SndOutput(4, 0x80);
    return (a & 0xe0) == 0 && (b & 0xe0) == 0xc0;
}

void near copyblock(int x, int y, int w, int h, char far *src, char far *dst)
{
    if (h <= 0)
        return;
    asm {
        push ds
        les di, dst
        lds si, src
        mov ax, 0x140
        mul y
        mov bx, ax
        add bx, x
        add di, bx
        add si, bx
        mov bx, w
        mov dx, 0x140
        sub dx, bx
        mov ah, byte ptr h
    }
loop:
    asm {
        mov cx, bx
        rep movsb
        add di, dx
        add si, dx
        dec ah
        jne loop
        pop ds
    }
}

void near plotsprite(int x, int y, int w, int h, char far *sprite, int mode,
                     int page)
{
    if (h <= 0)
        return;
    asm {
        push ds
        cmp page, 1
        je isbuf
        mov ax, 0xa000
        mov es, ax
        xor di, di
        jmp have_dst
    }
isbuf:
    asm les di, bufpage
have_dst:
    asm {
        mov ax, 0x140
        mul y
        add di, ax
        add di, x
        mov bx, w
        mov dx, 0x140
        sub dx, bx
        mov ah, byte ptr h
        lds si, sprite
        cmp mode, 1
        je opaque
    }
transparent:
    asm mov cx, bx
trans_loop:
    asm lodsb
    asm cmp al, 0
    asm jne store
    asm inc di
    asm jmp next
store:
    asm stosb
next:
    asm loop trans_loop
    asm {
        add di, dx
        dec ah
        jne transparent
        jmp done
    }
opaque:
    asm mov cx, bx
    asm {
        rep movsb
        add di, dx
        dec ah
        jne opaque
    }
done:
    asm pop ds
}

int checkjoy(void)
{
    if (nostick)
        return 0;
    if (game.joy_type == 2)
    {
        getjoy();
        if (button1 || button2)
            return 0xd;
    }
    return 0;
}

unsigned tdif(unsigned long start);

int swait(unsigned ticks, int esc)
{
    int result;
    long start;

    clearkb();
    if (game.joy_type == 2)
        clearbutton();
    while (intimer)
        ;
    result = 0;
    start = ticker;
    for (;;)
    {
        if (tdif(start) >= ticks)
        {
            result = 0;
            break;
        }
        if (esc)
        {
            if (checkjoy())
            {
                clearbutton();
                result = 0xd;
                break;
            }
            if (kbhit())
            {
                result = getakey();
                break;
            }
        }
    }
    return result;
}

unsigned tdif(unsigned long start)
{
    return ticker - start;
}

void set8(void)
{
    asm {
        cli
        in al, 0x21
        or al, 1
        out 0x21, al
        sti
        mov al, 0x36
        out 0x43, al
        mov ax, 0x1b58
        out 0x40, al
        mov al, ah
        out 0x40, al
        in al, 0x21
        and al, 0xfe
        out 0x21, al
    }
}

void restore8(void)
{
    asm {
        mov al, 0x36
        out 0x43, al
        mov al, 0xff
        out 0x40, al
        mov al, 0xff
        out 0x40, al
    }
}

void gvec(void)
{
    asm mov ah, 0x35
    asm mov al, 8
    asm int 0x21
    asm mov oldseg1, es
    asm mov oldoff1, bx
    asm mov al, 9
    asm int 0x21
    asm mov oldseg2, es
    asm mov oldoff2, bx
}

void svec(unsigned char vec, unsigned segment, unsigned off)
{
    asm {
        push ds
        mov ah, 0x25
        mov al, vec
        mov dx, off
        mov ds, segment
        int 0x21
        pop ds
    }
}

void sint(void far *handler, unsigned char vec)
{
    asm {
        push ds
        mov al, vec
        lds dx, handler
        mov ah, 0x25
        int 0x21
        pop ds
    }
}

void conpal(char far *pal)
{
    asm {
        cld
        les di, pal
        mov cx, 0x300
    }
loop:
    asm {
        mov al, es:[di]
        shr al, 1
        shr al, 1
        mov es:[di], al
        inc di
        loop loop
    }
}

int lib_find(char far *name);
long lib_pos(void);
long lib_file_len(void);
void lib_seek(long pos);
void lib_open(char far *name);
int lib_next(char far *name);
void lib_close(void);
void putstory(void);
void music_off(int fade);
void StartWorx(void);
void DSPClose(void);
void CloseWorx(void);
void delay(unsigned ms);
void getsound(int verbose);
void readpal(char far *pal);
void hi_score(int mode);
void putins(void);
void showorder(void);

void getpal(char far *name, char far *pal)
{
    long len;
    long pos;

    lib_find(name);
    pos = lib_pos();
    len = lib_file_len();
    pos += len;
    lib_seek(pos - 0x300);
    lib_read(pal, 0x300L);
    conpal(pal);
}

void near setpal(char far *pal, int start, int count)
{
    asm {
        push ds
        mov cx, count
        mov bx, start
        mov dx, bx
        mov ax, 3
        imul dx
        lds si, pal
        add si, ax
    }
loop:
    asm {
        mov dx, 0x3c8
        mov al, bl
        out dx, al
        inc bl
        lodsb
        mov ah, al
        mov dx, 0x3da
    }
wait1:
    asm {
        in al, dx
        test al, 1
        je wait1
    }
    asm {
        mov al, ah
        mov dx, 0x3c9
        out dx, al
        lodsb
        mov ah, al
        mov dx, 0x3da
    }
wait2:
    asm {
        in al, dx
        test al, 1
        je wait2
    }
    asm {
        mov al, ah
        mov dx, 0x3c9
        out dx, al
        lodsb
        mov ah, al
        mov dx, 0x3da
    }
wait3:
    asm {
        in al, dx
        test al, 1
        je wait3
    }
    asm {
        mov al, ah
        mov dx, 0x3c9
        out dx, al
        loop loop
        pop ds
    }
}

void fadeout(char far *pal, int start, int end, int delay)
{
    int found;
    int i;
    int lo;
    int hi;
    int count;

    lo = start * 3;
    hi = end * 3;
    if (hi > 0x2ff)
        hi = 0x2ff;
    count = end - start;
    for (i = 0; i <= 0x2ff; i++)
        opal[i] = pal[i];
    for (;;)
    {
        found = -1;
        for (i = lo; i <= hi; i++)
        {
            if (opal[i])
            {
                found = 0;
                opal[i] = opal[i] - 1;
            }
        }
        setpal(opal, start, count);
        if (delay)
            paws(delay);
        if (found)
            break;
    }
}

void fadein(int start, int end, int delay)
{
    int i;
    int found;
    int lo;
    int hi;
    int count;

    lo = start * 3;
    hi = end * 3;
    if (hi > 0x2ff)
        hi = 0x2ff;
    count = end - start;
    for (i = lo; i <= hi; i++)
        opal[i] = 0;
    for (;;)
    {
        found = -1;
        for (i = lo; i <= hi; i++)
        {
            if (opal[i] != pal1[i])
            {
                opal[i] = opal[i] + 1;
                found = 0;
            }
        }
        setpal(opal, start, count);
        if (delay)
            paws(delay);
        if (found)
            break;
    }
}

void loadpic(char far *name, int num)
{
    long len;
    long pos;
    char buf[0x84];

    lib_find(name);
    pos = lib_pos();
    len = lib_file_len();
    len -= 0x300;
    lib_seek(pos);
    lib_read(buf, 0x80);
    len -= 0x80;
    picbufs[num] = malloc(len);
    if (!picbufs[num])
    {
        putchar(7);
        picbufs[num] = 0;
        return;
    }
    lib_read(picbufs[num], len);
}

void decomp(int num, char far *dst)
{
    char far *src;
    int y;

    src = picbufs[num];
    y = 0;
    asm {
        push ds
        les di, dst
        lds si, src
    }
newrow:
    asm mov bx, 0
top:
    asm {
        mov al, [si]
        inc si
        push ax
        mov ah, 0
        and ax, 0xc0
        cmp ax, 0xc0
        je run
        pop ax
        mov es:[di], al
        inc di
        inc bx
        cmp bx, 0x13f
        jle top
        inc y
        cmp y, 0xc8
        jl newrow
        jmp done
    }
run:
    asm {
        pop ax
        and al, 0x3f
        mov cl, al
        mov al, [si]
        inc si
        xor ch, ch
    }
runloop:
    asm {
        mov es:[di], al
        inc di
        inc bx
        cmp bx, 0x13f
        jle next
        inc y
        cmp y, 0xc8
        je done
        mov bx, 0
    }
next:
    asm loop runloop
    asm jmp top
done:
    asm pop ds
}

void process_channels(void)
{
    char a;
    char b;
    char note;

    asm {
        push ds
        lds bx, smp
        mov cx, 9
    }
loop:
    asm {
        push bx
        push cx
        mov ax, [bx]
        cmp ax, 0
        jne check2
        jmp next
    }
check2:
    asm {
        cmp ax, 2
        jne decdur
        mov ax, 1
        mov [bx], ax
        jmp reset
    }
decdur:
    asm {
        mov ax, [bx+4]
        dec ax
        mov [bx+4], ax
        cmp ax, 0
        jg next
        mov al, [bx+2]
        add al, 0xb0
        mov note, al
        mov al, 0
        push ax
        mov al, note
        push ax
        call far ptr SndOutput
        add sp, 4
    }
load:
    asm add word ptr [bx+0xc], 6
load2:
    asm {
        les di, [bx+8]
        add di, [bx+0xc]
        mov al, es:[di]
        cmp al, 0xff
        jne gotnote
    }
reset:
    asm {
        xor ax, ax
        mov [bx+0xc], ax
        jmp load2
    }
gotnote:
    asm {
        mov note, al
        mov [bx+2], al
        mov ax, es:[di+2]
        mov [bx+4], ax
        mov al, es:[di+4]
        mov a, al
        mov al, es:[di+5]
        mov b, al
        mov al, es:[di+1]
        cmp al, 0x50
        je next
        push ds
        mov ax, 0x20
        push ax
        mov al, b
        cbw
        push ax
        mov al, a
        cbw
        push ax
        mov al, note
        mov ah, 0
        push ax
        call far ptr SetFreq
        add sp, 8
        pop ds
    }
next:
    asm {
        pop cx
        pop bx
        add bx, 0xe
    }
    asm loop loopnext
    asm jmp done
loopnext:
    asm jmp loop
done:
    asm pop ds
}

void int8(void)
{
    asm {
        mov di, di
        mov si, si
        push ds
        push bp
        mov bp, seg intimer
        mov ds, bp
    }
    if (intimer == 1)
        goto out;
    intimer = 1;
    ticker++;
    elapmov++;
    tick2++;
    asm {
        push ax
        push bx
        push cx
        push dx
        push es
        push ds
        push bp
    }
    asm {
        mov ax, snd
        cmp ax, 0
        je skip
    }
    process_channels();
skip:
    asm {
        pop bp
        pop ds
        pop es
        pop dx
        pop cx
        pop bx
        pop ax
    }
    intimer = 0;
out:
    asm {
        push ax
        mov al, 0x20
        out 0x20, al
        pop ax
        pop bp
        pop ds
        pop di
        pop si
        sti
        iret
    }
}

void setio(void)
{
    gvec();
    sint(int8, 8);
    set8();
}

void clearkb(void)
{
    while (kbhit())
        getch();
}

void resio(void)
{
    svec(8, oldseg1, oldoff1);
    restore8();
}

void wait_vert(void)
{
    asm {
        mov dx, 0x3da
    }
loop1:
    asm {
        in al, dx
        test al, 8
        jne loop1
    }
loop2:
    asm {
        in al, dx
        test al, 8
        je loop2
    }
}

void drawsc(char far *src)
{
    wait_vert();
    asm {
        cld
        push ds
        lds si, src
        mov ax, 0xa000
        mov es, ax
        xor di, di
        mov cx, 0x7d00
        rep movsw
        pop ds
    }
}

void draw_splash(void)
{
    unsigned long start;
    int w;
    int h;
    int count;
    int i;
    int j;
    int x;
    int y;
    int size;

    x = 0x121;
    y = 0x2d;
    x = 0x116;
    y = 0x1b;
    count = 6;
    w = 0x14;
    h = 0x13;
    size = w * h;
    lib_find("STAR.SP");
    for (i = 0; i <= count - 1; i++)
    {
        stars[i] = malloc(size);
        lib_read(stars[i], size);
    }
    readpal(pal1);
    fadeout(pal1, 0, 0x100, 0);
    getpal("DREAM.PCX", pal1);
    loadpic("DREAM.PCX", 0);
    decomp(0, bufpage);
    free(picbufs[0]);
    drawsc(bufpage);
    copypage(bufpage, picbuf);
    if (is_adlib)
    {
        process_channels();
        snd = 1;
    }
    fadein(0, 0x100, 4);
    swait(0x64, 0);
    ticker = 0;
    start = ticker;
    i = 0;
    j = 0;
    for (;;)
    {
        plotsprite(x, y, w, h, stars[i], 0, 1);
        wait_vert();
        copyblock(x, y, w, h, bufpage, vidram);
        swait(2, 0);
        copyblock(x, y, w, h, picbuf, bufpage);
        if (tdif(start) >= 0x18)
        {
            i++;
            if (i > count - 1)
                break;
            start = ticker;
        }
    }
    swait(0x3c, 1);
    for (i = 0; i <= count - 1; i++)
        free(stars[i]);
}

void copypage(char far *src, char far *dst)
{
    asm {
        cld
        push ds
        mov cx, 0x7d00
        les di, dst
        lds si, src
        rep movsw
        pop ds
    }
}

void clrit(int page)
{
    asm {
        cld
        mov ax, page
    }
    if (page == 1)
        asm les di, bufpage
    else
    {
        asm mov ax, 0xa000
        asm mov es, ax
        asm xor di, di
    }
    asm {
        mov cx, 0x7d00
        xor ax, ax
        rep stosw
    }
}

void draw_end(void)
{
    int page;
    int x;
    int y;
    int key;
    int i;

    readpal(pal1);
    fadeout(pal1, 0, 0x100, 0);
    clrit(0);
    if (!shareware)
    {
        strcpy(messages[0], "YOUR MISSION IS OVER!");
        strcpy(messages[1], "YOU HAVE DEFEATED");
        strcpy(messages[2], "THE EVIL CHEF.");
        strcpy(messages[3], "AND NOW TREAT");
        strcpy(messages[4], "YOURSELF TO A LARGE PIZZA!");
        strcpy(messages[5], "WELL DONE!");
    }
    else
    {
        strcpy(messages[0], "YOU HAVE COMPLETED");
        strcpy(messages[1], "THIS UNREGISTERED");
        strcpy(messages[2], "VERSION.");
        strcpy(messages[3], "IF YOU WANT MORE FUN");
        strcpy(messages[4], "AND ACTION THEN");
        strcpy(messages[5], "REGISTER TODAY!");
    }
    drawtext(x, y, 6, 2);
    fadein(0, 0x100, 0);
    clearkb();
    swait(0x320, 1);
    if (shareware)
        return;
    fadeout(pal1, 0, 0x100, 0);
    strcpy(messages[0], "THE CAST");
    strcpy(messages[1], "SKUNNY... SKUNNY SPECIAL AGENT");
    strcpy(messages[2], "CENTURION... BIGUS NOSEUS");
    strcpy(messages[3], "GLADIATORS ... HARDUS BUTICUS");
    strcpy(messages[4], "EMPEROR... BIGUS TITUS");
    strcpy(messages[5], "CROW... A CROW");
    strcpy(messages[6], "MUSICIAN.. NONUS SOULUS");
    strcpy(messages[7], "BEARER...PERSONA NON GRATA");
    strcpy(messages[8], "LIONS... PROVIDED BY ZEBRA INC");
    strcpy(messages[9], "GENERAL.... HIGHUS OPINIONUS");
    strcpy(messages[10], "PLAYER.... YOUR GOOD SELF!");
    strcpy(messages[11], "A COPYSOFT PRODUCTION");
    strcpy(messages[12], "COPYRIGHT 1993.");
    page = 0;
    clearkb();
    i = 0;
    while (i <= 0xc)
    {
        clrit(0);
        centx(&x, strlen(messages[page]) * 10);
        if (page == 0xb)
            centy(&y, 0x14);
        else
            centy(&y, 0xa);
        pufont(x, y, messages[page], 0);
        if (page == 0xb)
        {
            centx(&x, strlen(messages[12]) * 10);
            pufont(x, y + 0xc, messages[12], 0);
        }
        fadein(0, 0x100, 0);
        key = swait(0x140, 1);
        if (key != 0 || page == 0xb)
            break;
        fadeout(pal1, 0, 0x100, 0);
        page++;
        i++;
    }
}

void draw_help(void)
{
    readpal(pal1);
    fadeout(pal1, 0, 0x100, 0);
    getpal("HELP.PCX", pal1);
    loadpic("HELP.PCX", 0);
    decomp(0, bufpage);
    free(picbufs[0]);
    drawsc(bufpage);
    copypage(bufpage, picbuf);
    fadein(0, 0x100, 0);
    clearkb();
    swait(0xfa0, 1);
}

void draw_intro(void)
{
    int i;
    int x;
    int y;
    int mode;
    int speed;
    int m;
    int h1;
    int h2;
    int h3;
    int timer;
    char pal[0x300];

    getpal("intro.PCX", pal1);
    loadpic("intro.PCX", 0);
    decomp(0, bufpage);
    free(picbufs[0]);
    readpal(pal);
    fadeout(pal, 0, 0x100, 0);
    drawsc(bufpage);
    copypage(bufpage, picbuf);
    chefx = 0x1c;
    chefy = 0x50;
    tardx = 0x19;
    tardy = 0x35;
    windx = tardx + 7;
    windy = tardy + 0x30;
    sx = 0x118;
    sy = 0x5d;
    i = 0;
    wframe = 2;
    mode = 1;
    speed = 0xc;
    cframe = 8;
    plotsprite(chefx, chefy, 0x23, 0x30, heroptr[cframe], 0, 1);
    copyblock(chefx, chefy, 0x23, 0x30, bufpage, vidram);
    fadein(0, 0x100, 0);
    swait(0xc8, 0);
    nutclock = ticker;
    tardx = 0x19;
    tardy = 0x35;
    windx = tardx + 7;
    windy = tardy + 0x30;
    h2 = 0x1b;
    m = 1;
    h1 = 0x30;
    h3 = 0xc;
    tardy += 0x4c;
    timer = 0;
    for (;;)
    {
    wait:
        asm mov ax, intimer
        asm cmp ax, 0
        asm jne wait
        elapmov = 0;
        switch (mode)
        {
        case 1:
            plotsprite(chefx, chefy, 0x23, h1, heroptr[cframe], 0, 1);
            break;
        case 2:
            plotsprite(chefx, chefy, 0x23, h1, heroptr[cframe], 0, 1);
            plotsprite(tardx, tardy, 0x2b, m, heroptr[0], 0, 1);
            break;
        case 3:
            plotsprite(chefx, chefy, 0x23, h1, heroptr[cframe], 0, 1);
            plotsprite(tardx, tardy, 0x2b, m, heroptr[0], 0, 1);
            break;
        case 4:
            plotsprite(x, y, 0x13, h3, heroptr[10], 0, 1);
            break;
        case 5:
            plotsprite(sx, sy, 0x1c, 0x20, heroptr[wframe], 0, 1);
            plotsprite(x, y, 0x13, h3, heroptr[10], 0, 1);
            break;
        case 6:
            plotsprite(sx + 2, sy + 4, 0x19, h2, heroptr[1], 0, 1);
            plotsprite(x, y, 0x13, h3, heroptr[10], 0, 1);
            break;
        case 7:
            plotsprite(sx + 2, sy + 4, 0x19, h2, heroptr[1], 0, 1);
            plotsprite(x, y, 0x13, h3, heroptr[10], 0, 1);
            plotsprite(tardx, tardy, 0x2b, m, heroptr[0], 0, 1);
            break;
        case 8:
            plotsprite(sx + 2, sy + 4, 0x19, h2, heroptr[1], 0, 1);
            plotsprite(x, y, 0x13, h3, heroptr[10], 0, 1);
            plotsprite(tardx, tardy, 0x2b, m, heroptr[0], 0, 1);
            break;
        case 9:
            break;
        }
        wait_vert();
        switch (mode)
        {
        case 1:
            copyblock(chefx, chefy - 1, 0x23, h1 + 1, bufpage, vidram);
            break;
        case 2:
            copyblock(chefx, chefy - 1, 0x23, h1 + 1, bufpage, vidram);
            copyblock(tardx, tardy - 1, 0x2b, m + 1, bufpage, vidram);
            break;
        case 3:
            copyblock(chefx, chefy - 1, 0x23, h1 + 1, bufpage, vidram);
            copyblock(tardx, tardy - 1, 0x2b, m + 1, bufpage, vidram);
            break;
        case 4:
            copyblock(x, y, 0x13, h3, bufpage, vidram);
            break;
        case 5:
            copyblock(sx - 2, sy, 0x22, 0x20, bufpage, vidram);
            copyblock(x, y, 0x13, h3, bufpage, vidram);
            break;
        case 6:
            copyblock(sx - 2, sy, 0x22, 0x20, bufpage, vidram);
            copyblock(x, y, 0x13, h3, bufpage, vidram);
            break;
        case 7:
            copyblock(sx - 2, sy, 0x22, 0x20, bufpage, vidram);
            copyblock(x, y, 0x13, h3, bufpage, vidram);
            copyblock(tardx, tardy - 1, 0x2b, m + 1, bufpage, vidram);
            break;
        case 8:
            copyblock(sx - 2, sy, 0x22, 0x20, bufpage, vidram);
            copyblock(x, y, 0x13, h3, bufpage, vidram);
            copyblock(tardx, tardy - 1, 0x2b, m + 1, bufpage, vidram);
            break;
        case 9:
            break;
        default:
            break;
        }
        switch (mode)
        {
        case 1:
            copyblock(chefx, chefy - 1, 0x23, h1 + 1, picbuf, bufpage);
            break;
        case 2:
            copyblock(chefx, chefy - 1, 0x23, h1 + 1, picbuf, bufpage);
            copyblock(tardx, tardy - 1, 0x2b, m + 1, picbuf, bufpage);
            break;
        case 3:
            copyblock(chefx, chefy - 1, 0x23, h1 + 1, picbuf, bufpage);
            copyblock(tardx, tardy - 1, 0x2b, m + 1, picbuf, bufpage);
            break;
        case 4:
            copyblock(x, y, 0x13, h3, picbuf, bufpage);
            break;
        case 5:
            copyblock(sx - 2, sy, 0x22, 0x20, picbuf, bufpage);
            copyblock(x, y, 0x13, h3, picbuf, bufpage);
            break;
        case 6:
            copyblock(sx - 2, sy, 0x22, 0x20, picbuf, bufpage);
            copyblock(x, y, 0x13, h3, picbuf, bufpage);
            break;
        case 7:
            copyblock(sx - 2, sy, 0x22, 0x20, picbuf, bufpage);
            copyblock(x, y, 0x13, h3, picbuf, bufpage);
            copyblock(tardx, tardy - 1, 0x2b, m + 1, picbuf, bufpage);
            break;
        case 8:
            copyblock(sx - 2, sy, 0x22, 0x20, picbuf, bufpage);
            copyblock(x, y, 0x13, h3, picbuf, bufpage);
            copyblock(tardx, tardy - 1, 0x2b, m + 1, picbuf, bufpage);
            break;
        case 9:
            break;
        default:
            break;
        }
        switch (mode)
        {
        case 1:
            if (tdif(nutclock) >= speed)
            {
                nutclock = ticker;
                cframe++;
                if (cframe > 9)
                    cframe = 8;
                timer++;
                if (timer > 0x14)
                {
                    timer = 0;
                    mode = 2;
                }
            }
            break;
        case 2:
            if (m == 0x4d)
                mode = 3;
            else
            {
                m++;
                tardy--;
            }
            break;
        case 3:
            if (m != 0)
            {
                m--;
                tardy++;
            }
            if (h1 != 0)
            {
                h1--;
                chefy++;
            }
            if (m == 0 && h1 == 0)
            {
                mode = 4;
                x = chefx + 4;
                y = chefy - 0xa;
                copyblock(tardx, tardy - 1, 0x2b, 1, picbuf, vidram);
                timer = 0;
            }
            break;
        case 4:
            timer++;
            if (timer > 2)
            {
                mode = 5;
                nutclock = ticker;
            }
            break;
        case 5:
            if (tdif(nutclock) >= speed)
            {
                nutclock = ticker;
                wframe++;
                if (wframe > 7)
                    wframe = 2;
            }
            if (chefx + 4 != sx)
                sx--;
            else
            {
                mode = 6;
                timer = 0;
            }
            break;
        case 6:
            timer++;
            if (timer > 0x3c)
            {
                mode = 7;
                timer = 0;
            }
            break;
        case 7:
            if (m == 0x4d)
                mode = 8;
            else
            {
                m++;
                tardy--;
            }
            break;
        case 8:
            if (m != 0)
            {
                m--;
                tardy++;
            }
            if (h2 != 0)
            {
                h2--;
                sy++;
            }
            if (h3 != 0)
            {
                y++;
                h3--;
            }
            if (m == 0 && h2 == 0 && h3 == 0)
            {
                mode = 9;
                copyblock(tardx, tardy - 1, 0x2b, 1, picbuf, vidram);
                timer = 0;
            }
            break;
        case 9:
            timer++;
            if (timer > 0x32)
                mode = 0xa;
            break;
        default:
            break;
        }
        if (mode == 0xa)
            break;
        if (game.joy_type == 2)
        {
            getjoy();
            if (button1 || button2)
            {
                clearbutton();
                break;
            }
        }
        if (kbhit())
            break;
    wait2:
        asm mov ax, intimer
        asm cmp ax, 0
        asm jne wait2
        asm mov bx, elapmov
        asm cmp bx, 2
        asm jl wait2
    }
    if (is_adlib)
        music_off(1);
    clearkb();
}

void cleartick(void)
{
wait:
    asm mov ax, intimer
    asm cmp ax, 0
    asm jne wait
    ticker = 0;
    nutclock = ticker;
}

void nut_frame(void)
{
    if (tdif(nutclock) >= 0x10)
    {
        nutframe++;
        if (nutframe > 3)
            nutframe = 0;
        cleartick();
    }
}

void initnut(void)
{
    nutframe = 0;
    cleartick();
}

void drawstate(int x, int y, int frame, int page, int which)
{
    char far *sprite;
    int x2;
    int y2;

    x2 = x + 0xdc;
    y2 = frame * 0xc + y - 0xc;
    if (which)
        sprite = bfontptr[0x2e];
    else
        sprite = ptback;
    plotsprite(x2, y2, 0xc, 9, sprite, 1, page);
}

void get_setup(void)
{
    int x, y;
    int nx, ny;
    int origy;
    int i;
    int joy;

    strcpy(messages[0], "JOYSTICK");
    strcpy(messages[1], "KEYBOARD");
    strcpy(messages[2], "MUSIC");
    strcpy(messages[3], "BEEPER EFFECTS");
    strcpy(messages[4], "SOUND BLASTER EFFECTS");
    strcpy(messages[5], "EASY");
    strcpy(messages[6], "NORMAL");
    strcpy(messages[7], "HARD");
    centx(&bbx, 0x10e);
    centy(&bby, 0x90);
    drawbox(bbx, bby, 0x10e, 0x7e, 1);
    drawtext(bbx + 0x1a, bby + 0xe, 8, 1);
    x = bbx + 0x1a;
    y = bby + 0xe;
    nx = bbx + 0xa;
    ny = bby + 0xd;
    origy = ny;
    if (game.joy_type == 2)
        drawstate(x, y, 1, 1, 1);
    else
        drawstate(x, y, 2, 1, 1);
    if (game.music_on)
        drawstate(x, y, 3, 1, 1);
    if (game.beeper_on)
        drawstate(x, y, 4, 1, 1);
    if (game.blaster_on)
        drawstate(x, y, 5, 1, 1);
    drawstate(x, y, 6 + game.difficulty, 1, 1);
    copypage(bufpage, vidram);
    initnut();
    i = 1;
    while (1)
    {
        plotsprite(nx, ny, 0xc, 0xa, nut[nutframe], 1, 0);
        nut_frame();
        joy = checkjoy();
        if (!kbhit() && !joy)
            continue;
        if (!joy)
            c = getakey();
        else
        {
            clearbutton();
            c = 13;
            up = 0;
            down = 0;
        }
        if (down || up)
            plotsprite(nx, ny, 0xc, 0xa, ptback, 1, 0);
        if (c != 13 && c != 32)
            goto after_switch;
        switch (i)
        {
        case 1:
            if (calibok())
            {
                drawstate(x, y, 2, 0, 0);
                drawstate(x, y, 1, 0, 1);
                game.joy_type = 2;
            }
            else
            {
                game.joy_type = 1;
                drawstate(x, y, 1, 0, 0);
                drawstate(x, y, 2, 0, 1);
            }
            if (game.joy_type == 2)
                clearbutton();
            break;
        case 2:
            drawstate(x, y, 1, 0, 0);
            drawstate(x, y, 2, 0, 1);
            game.joy_type = 1;
            break;
        case 3:
            if (game.music_on)
            {
                drawstate(x, y, 3, 0, 0);
                game.music_on = 0;
            }
            else
            {
                drawstate(x, y, 3, 0, 1);
                game.music_on = 1;
            }
            break;
        case 4:
            if (game.beeper_on)
            {
                drawstate(x, y, 4, 0, 0);
                game.beeper_on = 0;
            }
            else
            {
                drawstate(x, y, 4, 0, 1);
                drawstate(x, y, 5, 0, 0);
                game.beeper_on = 1;
                game.blaster_on = 0;
            }
            break;
        case 5:
            if (game.blaster_on)
            {
                drawstate(x, y, 5, 0, 0);
                game.blaster_on = 0;
            }
            else
            {
                drawstate(x, y, 4, 0, 0);
                drawstate(x, y, 5, 0, 1);
                game.beeper_on = 0;
                game.blaster_on = 1;
            }
            break;
        case 6:
            game.difficulty = 0;
            drawstate(x, y, 6, 0, 1);
            drawstate(x, y, 7, 0, 0);
            drawstate(x, y, 8, 0, 0);
            break;
        case 7:
            game.difficulty = 1;
            drawstate(x, y, 6, 0, 0);
            drawstate(x, y, 7, 0, 1);
            drawstate(x, y, 8, 0, 0);
            break;
        case 8:
            game.difficulty = 2;
            drawstate(x, y, 6, 0, 0);
            drawstate(x, y, 7, 0, 0);
            drawstate(x, y, 8, 0, 1);
            break;
        }
after_switch:
        if (down)
        {
            if (i < 8)
            {
                ny += 0xc;
                i++;
            }
            else
            {
                i = 1;
                ny = origy;
            }
        }
        if (up)
        {
            if (i > 1)
            {
                ny -= 0xc;
                i--;
            }
            else
            {
                i = 8;
                ny = i * 0xc + origy - 0xc;
            }
        }
        if (c == 27)
            break;
    }
    up = 0;
    down = 0;
    right = 0;
    left = 0;
    copypage(picbuf, vidram);
}

void play_game(int demo)
{
    char temp[0x14];

    if (demo)
        strcpy(messages[0], " LOADING DEMO  ");
    else
        strcpy(messages[0], "..PLEASE WAIT..");
    centx(&bbx, 0xae);
    centy(&bby, 0x30);
    drawbox(bbx, bby, 0xae, 0x30, 0);
    drawtext(bbx + 0xe, bby + 0x14, 1, 0);
    resio();
    restore8();
    strcpy(numstr, "DREAM ");
    if (rcmac)
        wlev = rec_num;
    itoa(wlev, fil, 10);
    strcat(numstr, fil);
    if (demo)
    {
        game.demo_level++;
        if (shareware)
        {
            if (game.demo_level > 2)
                game.demo_level = 1;
        }
        else
        {
            if (game.demo_level == 7)
                game.demo_level++;
            if (game.demo_level > MAXLEV)
                game.demo_level = 1;
        }
        wlev = game.demo_level;
        strcpy(numstr, "DREAM ");
        itoa(wlev, fil, 10);
        strcat(numstr, fil);
        itoa(wlev, temp, 10);
        strcat(numstr, " PIZZA");
        strcat(numstr, temp);
        strcat(numstr, ".MKB");
    }
    write_head("PIZZA.GAM");
    lib_close();
    if (!demo && rcmac)
        strcat(numstr, " -R");
    execl("GAME.EXE", "GAME.EXE", numstr, NULL);
}

void w_story(void)
{
    int i;

    i = 1;
    lp = 1;
    while (lp <= 5)
    {
        strcpy(pcxfile, "STORY");
        itoa(lp, numstr, 10);
        strcat(pcxfile, numstr);
        strcat(pcxfile, ".PCX");
        loadpic(pcxfile, i + 0xa);
        i++;
        lp++;
    }
    lp = 1;
    while (lp <= 3)
    {
        strcpy(pcxfile, "ST");
        itoa(lp, numstr, 10);
        strcat(pcxfile, numstr);
        strcat(pcxfile, ".PCX");
        loadpic(pcxfile, i + 0xa);
        i++;
        lp++;
    }
    putstory();
    for (lp = 0xb; lp <= 0x12; lp++)
        free(picbufs[lp]);
}

void draw_menu(void)
{
    int joy;
    char pal[0x300];

    getpal("middle.PCX", pal1);
    loadpic("middle.PCX", 0);
    decomp(0, bufpage);
    free(picbufs[0]);
    readpal(pal);
    fadeout(pal, 0, 0x100, 0);
    drawsc(bufpage);
    copypage(bufpage, picbuf);
    fadein(0, 0x100, 0);
    nutx = 0x53;
    nuty = 0xa;
    origx = nutx;
    origy = nuty;
    initnut();
    opt = 1;
    tick2 = 0;
    while (1)
    {
        plotsprite(nutx, nuty, 0xc, 0xa, nut[nutframe], 1, 0);
        nut_frame();
        joy = checkjoy();
        if (tick2 > 0x898)
            play_game(1);
        if (!kbhit() && !joy)
            continue;
        if (!joy)
            c = getakey();
        else
        {
            clearbutton();
            c = 13;
            up = 0;
            down = 0;
        }
        if (c == 27)
            break;
        if (down || up)
            copyblock(nutx, nuty, 0xc, 0xa, picbuf, vidram);
        if (down)
        {
            if (opt < 8)
            {
                nuty += 0xc;
                opt++;
            }
            else
            {
                opt = 1;
                nuty = origy;
            }
        }
        if (up)
        {
            if (opt > 1)
            {
                nuty -= 0xc;
                opt--;
            }
            else
            {
                opt = 8;
                nuty = opt * 0xc + origy - 0xc;
            }
        }
        if (c != 32 && c != 13)
            goto next;
        if (opt == 8)
            break;
        switch (opt)
        {
        case 1:
            if (game.level > 1)
                finlev = 0;
            else
                finlev = 1;
            if (finlev)
            {
                game.level = 1;
                game.score = 0;
            }
            if (finlev)
                goto write;
            strcpy(messages[0], "PRESS (R) TO RESUME");
            strcpy(messages[1], "PRESS (N) FOR NEW GAME");
            strcpy(messages[2], "PLEASE SELECT..");
            centx(&bbx, 0x122);
            centy(&bby, 0x3e);
            drawbox(bbx, bby, 0x122, 0x3e, 0);
            drawtext(bbx + 0x1a, bby + 0xe, 3, 0);
            l_x = bbx + 0x1a + strlen(messages[2]) * 10;
            l_y = bby + 0x26;
            initnut();
            clearkb();
            while (1)
            {
                plotsprite(l_x, l_y, 0xc, 0xa, nut[nutframe], 1, 0);
                nut_frame();
                if (!kbhit())
                    continue;
                finlev = getakey();
                plotsprite(l_x, l_y, 0xc, 0xa, ptback, 1, 0);
                numstr[0] = finlev;
                numstr[1] = 0;
                strupr(numstr);
                pufont(l_x, l_y, numstr, 0);
                l_x += 0xa;
                plotsprite(l_x, l_y, 0xc, 0xa, nut[nutframe], 1, 0);
                swait(0x14, 0);
                if (finlev == 0x6e)
                    finlev = 0x4e;
                if (finlev == 0x4e || finlev == 0x52 || finlev == 0x72)
                    break;
                clearkb();
                plotsprite(l_x, l_y, 0xc, 0xa, ptback, 1, 0);
                l_x -= 0xa;
                plotsprite(l_x, l_y, 0xc, 0xa, ptback, 1, 0);
            }
            if (finlev == 0x4e)
            {
                game.score = 0;
                game.level = 1;
                for (lp = 0; lp <= MAXLEV - 1; lp++)
                {
                    game_level[lp].f32 = 0;
                    game_level[lp].f2a = 3;
                    game_level[lp].f26 = 0;
                }
            }
        write:
            write_head("PIZZA.GAM");
            wlev = game.level;
            play_game(0);
            break;
        case 2:
            w_story();
            copypage(picbuf, vidram);
            copypage(picbuf, bufpage);
            setpal(pal1, 0, 0x100);
            break;
        case 3:
            putins();
            copypage(picbuf, vidram);
            copypage(picbuf, bufpage);
            fadein(0, 0x100, 0);
            clearkb();
            break;
        case 4:
            get_setup();
            copypage(picbuf, vidram);
            copypage(picbuf, bufpage);
            break;
        case 5:
            readpal(pal1);
            fadeout(pal1, 0, 0x100, 0);
            hi_score(1);
            fadeout(pal1, 0, 0x100, 0);
            copypage(picbuf, vidram);
            fadein(0, 0x100, 0);
            break;
        case 6:
            play_game(1);
            break;
        case 7:
            showorder();
            copypage(picbuf, vidram);
            fadein(0, 0x100, 0);
            copypage(picbuf, bufpage);
            clearkb();
            break;
        }
        initnut();
        cleartick();
    next:
        tick2 = 0;
    }
}

void loadef(void)
{
    long len;
    int i;
    char name[0xe];

    for (i = 0; i <= 9; i++)
        smvoice[i].ptr = NULL;
    lib_open("VOC.LID");
    strcpy(name, "*");
    lib_find(name);
    for (i = 0; i <= 9; i++)
    {
        len = lib_file_len();
        lib_read(&smvoice[i].f4, 2L);
        lib_read(&smvoice[i].f6, 2L);
        len -= 4;
        smvoice[i].len = len;
        smvoice[i].ptr = malloc(len);
        lib_read(smvoice[i].ptr, len);
        if (!lib_next(name))
            break;
    }
    lib_close();
}

void loadmus(void)
{
    unsigned len;
    int i;
    char name[0x14];

    for (i = 0; i <= 9; i++)
        smu[i].f0 = 0;
    lib_open("MUS.LID");
    strcpy(name, "*");
    lib_find(name);
    for (i = 0; i <= 4; i++)
    {
        lib_read(&len, 2L);
        smu[i].ptr = malloc(len);
        lib_read(smu[i].ptr, len);
        smu[i].f0 = 2;
        smu[i].f_c = 0;
    }
    lib_close();
}

void near sb_program_change(char op, unsigned char chan, unsigned char inum)
{
    char v1, v2, v3;
    char far *p;

    asm {
        push ax
        push bx
        push cx
        push dx
        push ds
    }
    p = inst + (inum << 4);
    asm {
        mov bl, op
        mov bh, chan
        lds si, p
        mov ah, 0x20
        add ah, bl
        lodsb
        mov v1, ah
        mov v2, al
        mov al, v2
        push ax
        mov al, v1
        push ax
        call far ptr SndOutput
        add sp, 4
        add ah, 3
        lodsb
        mov v1, ah
        mov v2, al
        mov al, v2
        push ax
        mov al, v1
        push ax
        call far ptr SndOutput
        add sp, 4
        mov ah, 0x40
        add ah, bl
        lodsb
        mov v1, ah
        mov v2, al
        mov al, v2
        push ax
        mov al, v1
        push ax
        call far ptr SndOutput
        add sp, 4
        add ah, 3
        lodsb
        mov v3, al
        mov v1, ah
        mov v2, al
        mov al, v2
        push ax
        mov al, v1
        push ax
        call far ptr SndOutput
        add sp, 4
        mov ah, 0x60
        add ah, bl
        lodsb
        mov v1, ah
        mov v2, al
        mov al, v2
        push ax
        mov al, v1
        push ax
        call far ptr SndOutput
        add sp, 4
        add ah, 3
        lodsb
        mov v1, ah
        mov v2, al
        mov al, v2
        push ax
        mov al, v1
        push ax
        call far ptr SndOutput
        add sp, 4
        mov ah, 0x80
        add ah, bl
        lodsb
        mov v1, ah
        mov v2, al
        mov al, v2
        push ax
        mov al, v1
        push ax
        call far ptr SndOutput
        add sp, 4
        add ah, 3
        lodsb
        mov v1, ah
        mov v2, al
        mov al, v2
        push ax
        mov al, v1
        push ax
        call far ptr SndOutput
        add sp, 4
        mov ah, 0xe0
        add ah, bl
        lodsb
        mov v1, ah
        mov v2, al
        mov al, v2
        push ax
        mov al, v1
        push ax
        call far ptr SndOutput
        add sp, 4
        add ah, 3
        lodsb
        mov v1, ah
        mov v2, al
        mov al, v2
        push ax
        mov al, v1
        push ax
        call far ptr SndOutput
        add sp, 4
        mov ah, 0xc0
        add ah, bh
        lodsb
        mov v1, ah
        mov v2, al
        mov al, v2
        push ax
        mov al, v1
        push ax
        call far ptr SndOutput
        add sp, 4
        pop ds
        pop dx
        pop cx
        pop bx
        pop ax
    }
    current_vol[chan] = v3;
    save_vol[chan] = v3;
}

void near sb_chan_off(char chan)
{
    chan += 0xb0;
    SndOutput(chan, 0);
}

void setvolume(char op, char vol)
{
    char reg;

    asm mov ah, 0x40
    asm add ah, op
    asm add ah, 3
    asm mov reg, ah
    SndOutput(reg, vol);
}

void music_off(int fade)
{
    char i;
    unsigned char hi, lo;
    int done;

    if (fade)
    {
        for (;;)
        {
            done = 1;
            for (i = 0; i <= 8; i++)
            {
                hi = current_vol[i] & 0xc0;
                lo = current_vol[i] & 0x3f;
                if (lo < 0x3f)
                {
                    lo++;
                    current_vol[i] = hi + lo;
                    done = 0;
                }
                setvolume(op_tab[i], current_vol[i]);
            }
            elapmov = 0;
            while (elapmov < 6)
                ;
            if (done)
                break;
        }
    }
wait:
    asm mov ax, intimer
    asm cmp ax, 1
    asm je wait
    snd = 0;
    for (i = 0; i <= 5; i++)
        sb_chan_off(i);
}

void getsound(int verbose)
{
    int tab[20];
    int i;

    game.snd_blast = 0;
    game.snd_adlib = 0;
    tab[0] = 0;
    tab[1] = 2;
    tab[2] = 0x20;
    tab[3] = 0xd;
    tab[4] = 0xb;
    tab[5] = 0xd;
    tab[6] = 7;
    tab[7] = 8;
    tab[8] = 9;
    snd = 0;
    StartWorx();
    is_blast = scan_for_blast();
    if (is_blast)
    {
        game.snd_blast = 1;
        if (game.snd_reset)
        {
            game.blaster_on = 1;
            game.beeper_on = 0;
        }
        if (verbose)
        {
            printf("Digital Sound Capability Found....\n");
            printf("IRQ at %d\n", intr_num);
            printf("BASE Address at %X\n", io_addx);
        }
    }
    if (is_blast)
        DSPClose();
    CloseWorx();
    is_adlib = adlibhere();
    if (is_adlib)
    {
        init_card();
        game.snd_adlib = 1;
        if (game.snd_reset)
            game.music_on = 1;
        if (verbose)
            printf("FM Chips Found....\n");
        inst = NULL;
        getinst();
        for (i = 0; i <= 8; i++)
        {
            current_vol[i] = 0;
            save_vol[i] = 0;
            sb_program_change(op_tab[i], i, tab[i]);
        }
        loadmus();
    }
    loadef();
    last_voice = -1;
    if (game.snd_reset)
        game.snd_reset = 0;
    if (game.blaster_on)
    {
        if (!is_blast)
        {
            game.blaster_on = 0;
            game.beeper_on = 1;
        }
    }
    if (game.music_on)
    {
        if (!is_adlib)
            game.music_on = 0;
    }
    write_head("PIZZA.GAM");
    if (verbose)
    {
        if (is_adlib || is_blast)
            delay(0x3e8);
    }
}

char far *mid(char far *s, int start, int count)
{
    char buf[0x100];
    int j;
    int i;

    strcpy(buf, "");
    if (strlen(s) < start || count <= 0 || start < 1)
        return buf;
    count += start - 1;
    if (strlen(s) < count)
        count = strlen(s);
    i = 0;
    j = start;
    for (; j <= count; j++)
    {
        buf[i] = s[j - 1];
        i++;
    }
    buf[i] = 0;
    return buf;
}

char far *just(int i)
{
    char num[0x3c];
    char buf[0x3c];

    ltoa(stab[i].score, num, 10);
    strcpy(buf, mid("0000000", 1, 7 - strlen(num)));
    strcat(buf, num);
    return buf;
}

void paintsc(void)
{
    char name[0x52];
    char score[0x52];
    int j;
    int x;
    int y;
    int i;

    x = 0xa;
    y = 0x1e;
    i = 0;
    for (; i <= 5; i++)
    {
        for (j = 0; j <= 0x13; j++)
            name[j] = stab[i].name[j];
        name[0x14] = 0;
        if (stab[i].score)
            strcpy(score, just(i));
        else
            score[0] = 0;
        strcat(name, "  ");
        strcat(name, score);
        pufont(x, y, name, 0);
        y += 0x16;
    }
}

void hi_score(int mode)
{
    char name[0x52];
    char buf[0x52];
    FILE *fp;
    int x;
    int y;
    int i;
    int j;
    int flag;
    int x2;
    int joy;
    char key;

    x = 0xa;
    y = 0x1e;
    drawbox(0, 0, 0x140, 0xc8, 0);
    pufont(0x58, 0xa, "HIGHEST SCORES", 0);
    fp = fopen("hi.tbl", "rb");
    if (fp == NULL)
    {
        for (lp = 0; lp <= 5; lp++)
        {
            for (i = 0; i <= 0x13; i++)
                stab[lp].name[i] = ' ';
            stab[lp].name[0x14] = 0;
            stab[lp].score = 0;
        }
        fp = fopen("hi.tbl", "wb");
        for (lp = 0; lp <= 5; lp++)
            fwrite(&stab[lp], 0x1a, 1, fp);
    }
    else
    {
        for (lp = 0; lp <= 5; lp++)
            fread(&stab[lp], 0x1a, 1, fp);
    }
    fclose(fp);
    if (mode == 0)
    {
        flag = 1;
        for (lp = 0; lp <= 5; lp++)
        {
            if (stab[lp].score <= game.score && game.score != 0)
                flag = 0;
        }
        if (flag)
            mode = 1;
    }
    if (mode == 0)
    {
        for (lp = 0; lp <= 5; lp++)
        {
            if (stab[lp].score <= game.score && game.score != 0)
            {
                if (lp != 5)
                {
                    for (i = 5; lp + 1 <= i; i--)
                    {
                        for (j = 0; j <= 0x13; j++)
                            stab[i].name[j] = stab[i - 1].name[j];
                        stab[i].score = stab[i - 1].score;
                    }
                }
                for (i = 0; i <= 0x13; i++)
                    stab[lp].name[i] = ' ';
                stab[lp].score = game.score;
                for (i = 0; i <= 0x13; i++)
                    name[i] = stab[lp].name[i];
                name[0x14] = 0;
                paintsc();
                fadein(0, 0x100, 0);
                strcpy(buf, just(lp));
                strcat(name, "  ");
                strcat(name, buf);
                y = lp * 0x16;
                y += 0x1e;
                x = 0xa;
                pufont(x, y, name, 0);
                x2 = x;
                for (i = 0; i <= 0x13; i++)
                    buf[i] = ' ';
                buf[0x14] = 0;
                i = 0;
                x2 = x;
                clearkb();
                for (;;)
                {
                    plotsprite(x2, y, 0xc, 0xa, nut[0], 1, 0);
                    do
                    {
                        key = getakey();
                    } while (key == 8 && i == 0 && 1);
                    plotsprite(x2, y, 0xc, 0xa, ptback, 1, 0);
                    joy = checkjoy();
                    if (joy)
                    {
                        clearbutton();
                        key = 13;
                    }
                    if (key == 13)
                        break;
                    if (key > 0x5a)
                        key += 0xe0;
                    if (key == 8 && i > 0)
                    {
                        i--;
                        buf[i] = ' ';
                        x2 -= 0xa;
                        plotsprite(x2, y, 0xc, 0xa, ptback, 1, 0);
                        pufont(x, y, buf, 0);
                    }
                    if (key == 0x20)
                        key = 0x20;
                    if ((key >= 'A' && key <= 'Z') || key == ' ' ||
                        (key >= '0' && key <= '9'))
                    {
                        buf[i] = key;
                        pufont(x, y, buf, 0);
                        i++;
                        x2 += 0xa;
                        if (i > 0x13)
                            break;
                    }
                }
                for (i = 0; i <= 0x13; i++)
                    stab[lp].name[i] = ' ';
                for (i = 0; i <= 0x13; i++)
                {
                    if (!buf[i])
                        break;
                    stab[lp].name[i] = buf[i];
                }
                break;
            }
        }
    }
    if (mode)
    {
        paintsc();
        fadein(0, 0x100, 0);
        clearkb();
        for (;;)
        {
            if (kbhit())
            {
                getch();
                break;
            }
            if (checkjoy())
            {
                clearbutton();
                break;
            }
        }
    }
    else
    {
        paintsc();
        clearkb();
        swait(0x64, 1);
    }
    fp = fopen("hi.tbl", "wb");
    for (lp = 0; lp <= 5; lp++)
        fwrite(&stab[lp], 0x1a, 1, fp);
    fclose(fp);
}

void putstory(void)
{
    int key;
    int first;
    int i;
    int last;
    char buf[0x300];

    for (i = 0; i <= 0x2ff; i++)
        buf[i] = pal1[i];
    fadeout(pal1, 0, 0x100, 0);
    for (i = 0; i <= 0x2ff; i++)
        pal1[i] = palst[i];
    last = 8;
    i = 1;
    first = 1;
    while (1)
    {
        decomp(i + 0xa, bufpage);
        drawsc(bufpage);
        if (first)
        {
            setpal(pal1, 0, 0x100);
            first = 0;
        }
        while (1)
        {
            key = getakey();
            if (key == 27)
                goto out;
            if ((down || key == 0x20 || key == 13) && i < last)
            {
                i++;
                break;
            }
            if (up && i > 1)
            {
                i--;
                break;
            }
        }
    }
out:
    fadeout(pal1, 0, 0x100, 0);
    for (i = 0; i <= 0x2ff; i++)
        pal1[i] = buf[i];
    down = 0;
    left = 0;
    right = 0;
    up = 0;
}

void showorder(void)
{
    int key;
    int i;
    int n;
    char buf[0x300];
    char names[40][0xe];
    char fil[0x14];

    for (i = 0; i <= 0x2ff; i++)
        buf[i] = pal1[i];
    lib_close();
    lib_open("ORDER.LID");
    strcpy(fil, "*");
    lib_find(fil);
    n = 1;
    strcpy(names[n], fil);
    for (;;)
    {
        if (!lib_next(fil))
            break;
        n++;
        strcpy(names[n], fil);
    }
    i = 1;
    while (1)
    {
        loadpic(names[i], 0xa);
        readpal(pal1);
        fadeout(pal1, 0, 0x100, 0);
        getpal(names[i], pal1);
        decomp(0xa, bufpage);
        free(picbufs[10]);
        drawsc(bufpage);
        fadein(0, 0x100, 0);
        clearkb();
        while (1)
        {
            key = getakey();
            if (key == 27)
                goto out;
            if ((down || key == 0x20 || key == 13) && i < n)
            {
                i++;
                break;
            }
            if (up && i > 1)
            {
                i--;
                break;
            }
        }
    }
out:
    fadeout(pal1, 0, 0x100, 0);
    for (i = 0; i <= 0x2ff; i++)
        pal1[i] = buf[i];
    down = 0;
    left = 0;
    right = 0;
    up = 0;
    lib_close();
    lib_open("GAME.LID");
}

void endscreen(void)
{
    int key;

    getpal("ENDSCR.PCX", pal1);
    loadpic("ENDSCR.PCX", 0xa);
    decomp(0xa, bufpage);
    drawsc(bufpage);
    fadein(0, 0x100, 0);
    clearkb();
    for (;;)
    {
        key = getakey();
        if (key == 27)
            break;
    }
    free(picbufs[10]);
    fadeout(pal1, 0, 0x100, 0);
}

void putins(void)
{
    int i;
    char buf[0x300];

    for (i = 0; i <= 0x2ff; i++)
        buf[i] = pal1[i];
    fadeout(pal1, 0, 0x100, 0);
    for (i = 0; i <= 0x2ff; i++)
        pal1[i] = palstory[i];
    decomp(0x13, bufpage);
    drawsc(bufpage);
    fadein(0, 0x100, 0);
    clearkb();
    getch();
    fadeout(pal1, 0, 0x100, 0);
    for (i = 0; i <= 0x2ff; i++)
        pal1[i] = buf[i];
}

int main(int argc, char **argv)
{
    FILE *fp;
    char far *p;
    int i;
    int j;
    int n;
    int size;
    int demo;
    char buf[0x14];

    demo = 0;
    if (getmem())
    {
        no_mem();
        exit(0);
    }
    fp = fopen("ORDER.LID", "rt");
    if (fp == NULL)
    {
        putchar(7);
        printf("Game library corrupted !!!\n");
        exit(0);
    }
    fclose(fp);
    for (rcmac = 0; rcmac <= 0x13; rcmac++)
        picbufs[rcmac] = NULL;
    rcmac = 0;
    is_adlib = 0;
    is_blast = 0;
    shareware = 0;
    nostick = 0;
    tick2 = 0;
    read_head("PIZZA.GAM");
    intr_num = game.intr_num_file;
    io_addx = game.io_addx_file;
    noj = 0;
    getjoy();
    if (noj)
        nostick = 1;
    if (noj && game.joy_type == 2)
    {
        game.joy_type = 1;
        write_head("PIZZA.GAM");
    }
    if (shareware)
    {
        for (i = 1; i <= 0x78; i++)
            ptback[i - 1] = 0x28;
    }
    else
    {
        for (i = 1; i <= 0x78; i++)
            ptback[i - 1] = 0x36;
    }
    numarg = argc - 1;
    for (c = 1; c < argc; c++)
    {
        strcpy(cline[c - 1], argv[c]);
        strupr(cline[c - 1]);
    }
    if (numarg)
    {
        if (cline[0][0] == '-' && cline[0][1] == 'R')
        {
            if (!shareware)
            {
                rcmac = 1;
                rec_num = cline[0][2] - '0';
                if (rec_num == 0x11)
                    rec_num = 10;
            }
            numarg = 0;
        }
    }
    if (numarg == 0)
    {
        strcpy(cline[0], "");
        game.demo_level = 0;
    }
    else
    {
        if (strcmp(cline[0], "R") != 0)
            game.demo_level = 0;
    }
    lib_open("GAME.LID");
    if (shareware)
        strcpy(buf, "SHARE.TXT");
    else
        strcpy(buf, "REGIS.TXT");
    if (!lib_find(buf))
    {
        clrscr();
        putchar(7);
        printf("These game files have been modified\n");
        printf("from the original and therefore the\n");
        printf("program will not run correctly.\n");
        printf("Contact your nearest COPYSOFT dealer\n");
        printf("to rectify this situation\n");
        getch();
        exit(0);
    }
    getpal("INSTR1.PCX", palstory);
    loadpic("INSTR1.PCX", 0x13);
    getpal("STORY1.PCX", palst);
    getfont();
    sptr = malloc(0x3296);
    lib_find("INTRO.SP");
    lib_read(sptr, 0x3296L);
    lib_close();
    p = sptr;
    n = 0;
    size = 0xcef;
    heroptr[n] = p;
    p += size;
    n++;
    size = 0x2a3;
    heroptr[n] = p;
    p += size;
    n++;
    for (j = 1; j <= 6; j++)
    {
        size = 0x380;
        heroptr[n] = p;
        p += size;
        n++;
    }
    for (j = 1; j <= 2; j++)
    {
        size = 0x690;
        heroptr[n] = p;
        p += size;
        n++;
    }
    size = 0xe4;
    heroptr[n] = p;
    p += size;
    vidram = MK_FP(0xa000, 0);
    ticker = 0;
    intimer = 0;
    snd = 0;
    pitchRange = 1;
    smp = (struct chan far *)smu;
    bufpage = malloc(0xfa00);
    picbuf = malloc(0xfa00);
    if (strcmp(cline[0], "0") == 0 ||
        strcmp(cline[0], "H") == 0 ||
        strcmp(cline[0], "Z") == 0 ||
        strcmp(cline[0], "X") == 0 ||
        strcmp(cline[0], "R") == 0)
    {
        snd = 0;
        setio();
        if (strcmp(cline[0], "R") == 0)
        {
            demo = 1;
            goto demo_start;
        }
        goto after_vga;
    }
    stmode(3);
    asm mov ax, 3
    asm int 0x10
    lp = isvga();
    if (lp == 0)
    {
        printf("Sorry! This Program Requires a VGA card and monitor.\n");
        exit(0);
    }
    getsound(1);
    for (lp = 0; lp <= 0x2ff; lp++)
        pal1[lp] = 0;
    setpal(pal1, 0, 0x100);
    stmode(0x13);
    asm mov ax, 0x13
    asm int 0x10
    setio();
    lib_open("GAME.LID");
    draw_help();
    lib_close();
demo_start:
    lib_open("GAME.LID");
    draw_splash();
    if (!demo)
        draw_intro();
    lib_close();
after_vga:
    lib_open("GAME.LID");
    free(sptr);
    if (strcmp(cline[0], "H") == 0 ||
        strcmp(cline[0], "Z") == 0 ||
        strcmp(cline[0], "X") == 0)
    {
        readpal(pal1);
        fadeout(pal1, 0, 0x100, 0);
        getpal("middle.PCX", pal1);
        hi_score(0);
        if (strcmp(cline[0], "Z") == 0)
        {
            game.score = 0;
            write_head("PIZZA.GAM");
        }
        if (strcmp(cline[0], "X") == 0)
        {
            game.score = 0;
            game.level = 1;
            for (lp = 0; lp <= MAXLEV - 1; lp++)
            {
                game_level[lp].f32 = 0;
                game_level[lp].f2a = 3;
                game_level[lp].f26 = 0;
            }
            write_head("PIZZA.GAM");
            draw_end();
        }
    }
    draw_menu();
    resio();
    write_head("PIZZA.GAM");
    readpal(pal1);
    fadeout(pal1, 0, 0x100, 0);
    endscreen();
    stmode(3);
    asm mov ax, 3
    asm int 0x10
    lib_close();
    return 0;
}
