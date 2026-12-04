/*
 * GAME.EXE main module (_TEXT1) - reconstructed from the reference executable.
 *
 * The reference module was compiled with Borland C++ 3.00:
 *
 *     bcc -ml -f- -G -r- -k- -a -2 -zC_TEXT1 -c
 *
 * Note the -2 (80286 code generation): unlike the other GAME modules, TEXT1
 * uses LEAVE for its frame epilogues and multi-bit immediate shifts.
 *
 * The source is reconstructed function by function.  Globals are declared
 * extern because the DGROUP image is reconstructed separately in GAMDATA1,
 * GAMDATA2 and GAMEBSS; this module contributes the code and its string
 * literals only.
 *
 * The heap calls use free(), not farfree().  The two share an entry point in
 * the large-model library, but the reference object referenced free() itself,
 * which is visible in the alias order of TLINK's debug table.
 *
 * Five data objects in the reference build had no public symbol: op_tab,
 * vochdr, messages, numptr and levtab.  They occupy storage at the end of or
 * next to public blocks, so they are aliased through those blocks below.
 * This keeps both the generated code and TLINK's debug name table identical
 * to the reference.
 */

#include <stdio.h>
#include <string.h>
#include <alloc.h>
#include <stdlib.h>
#include <dos.h>

struct hero {
    int f0;
    int f2;
    long f4;
    char pad8[4];
    char f_c;
    char pad_d;
    int f_e;
    char pad10[2];
    int f12;
    char pad14[6];
    int f1a;
    int f1c;
    int f1e;
    int f20;
    char pad22[8];
    char f2a;
    char f2b;
    char pad2c[6];
    int f32;
    int f34;
};

struct sprite {
    int active;
    int f2;
    long f4;
    unsigned long f8;
    char f12;
    char f13;
    int f14;
    int f16;
    int f18;
    char pad20[2];
    int f22;
    int f24;
    int f26;
    int f28;
    int f30;
    int f32;
    int f34;
    int f36;
    int f38;
    int f40;
    char f42;
    char f43;
    char f44;
    char f45;
    int f46;
    int f48;
    int f50;
    int f52;
    int f54;
};

struct game {
    char pad0[0x2C];
    int game_num;
    char pad2e[4];
    int music_on;
    char pad34[2];
    int joy_type;
    char pad38[0xC];
    unsigned int calx[2];
    unsigned int caly[2];
    int beeper_on;
    int blaster_on;
    char pad50[4];
    long score;
    int f58;
    int f5a;
    int f5c;
    int f5e;
    char pad60[6];
    int difficulty;
    char pad68[2];
    unsigned int calcx;
    unsigned int calcy;
    char intr_num_file;
    char pad6f;
    unsigned int io_addx_file;
    int level;
};

extern char intr_num;
extern unsigned int io_addx;
extern int ishurt;
extern int manrow;
extern int frate;
extern int is_adbeep;
extern struct hero hero;
extern struct game game;

void reset_frame(void);
void do_frame(void);
void getjoy(void);
void readpal(char *p);
void near drawmap(void);
void process_channels(void);
void setpg(int v);
void drawsc(void);
void clrit(void);
int getslot(void);
int inlist(int x);
void list_util(void);
void list_pickup(void);
void list_hero(void);
void list_hero_weapon(void);
void list_enemy(void);
void list_weapon(void);
void list_effect(void);
void savepcx(int a, int b, int c, int d, int e);
extern struct smu far *smp;
void SndOutput(char reg, char val);
void SetFreq(int chan, int a, int b, int vol);

int force_config(void)
{
    int result;

    asm {
        mov ah, 2
        mov al, intr_num
        mov bx, io_addx
        int 63h
        mov result, ax
    }
    return result;
}

void Stopit(void)
{
    asm {
        mov ah, 7
        int 63h
    }
}

int is_playing(void)
{
    int result;

    asm {
        mov ah, 8
        int 63h
        mov result, ax
    }
    return result;
}

void PlayVOC(char far *p)
{
    asm {
        mov ah, 6
        mov bl, 50h
        les di, p
        int 63h
    }
}

void reshurt(void)
{
    if (ishurt != 0 && manrow == 6) {
        manrow = 0;
        frate = 0x12;
        reset_frame();
    }
    hero.f_c = 0;
    if (hero.f0 == 2)
        hero.f0 = 1;
    ishurt = 0;
}

void halt_voice(void)
{
    if (game.blaster_on == 0 && game.beeper_on == 0)
        return;
    if (game.beeper_on != 0) {
        is_adbeep = 0;
        asm {
            in al, 61h
            and al, -4
            out 61h, al
        }
    } else {
        if (is_playing() != 0)
            Stopit();
    }
}

struct macrec {
    unsigned char bits;
    char pad;
    int count;
};

extern struct macrec far *macp;
extern int maco;
extern int maclen;
extern int playmac;
extern int itercom;
extern struct macrec far *macptr;
extern int recmac;
extern char macname[];
extern unsigned sfreqs;
extern char current_vol[12];
#define op_tab ((unsigned char *)(WEPLIB + 6))
extern int elapmov;
extern int intimer;
extern int snd;

void SndOutput(char reg, char val);
void near sb_chan_off(char chan);
void near plotsprite(int x, int y, int w, int h, char far *sprite,
                     int mode, int page, int color);
extern char far *bufpage;
extern int hitq;
extern unsigned char zpal[3];
extern char pal1[0x300];
extern int pictrav;
extern int adpic;
extern char far *picbuf;
extern int map_row_size;
extern int parax;
extern int mapchkx;
extern int mapx;
extern int mapy;
extern int widmap;
extern long far *smap;
extern int map_data_block_seg;
extern struct sprite far *sp_world;
extern struct sprite far *spa_world;
extern struct sprite far *spc_world;
extern struct sprite effect[20];
extern struct sprite weapon[16];
extern struct sprite herowep[16];
extern int mwid;
extern int mdep;
extern int mx;
extern int my;
void near gencolis(void);
extern struct sprite far *sp_insert;
int request(int d, struct plotrow far *p);

struct smvoice {
    int f0;
    int len;
    int f4;
    int f6;
    char far *ptr;
};
extern struct smvoice smvoice[16];
extern unsigned swid3;
#define vochdr ((char *)((char *)&swid3 + 2))
struct smu {
    int f0;
    char pad2[6];
    char far *ptr;
    int f_c;
};
extern struct smu smu[10];
long lib_open(char *name);
int lib_next(char *name);
void lib_close(void);
extern int maxmanx;
extern int topx;
extern int edge_row_size;
extern int maxmapy;
extern char far *baddr;
extern char ptype;
extern int inkeyb;
extern unsigned char key;
extern unsigned char jump;
extern unsigned char fire1;
extern unsigned char right;
extern unsigned char left;
extern unsigned char up;
extern unsigned char down;
extern unsigned char cmval;
extern int iter;
extern int stloop;
extern int etloop;
extern unsigned char loopnum;
extern char wepnum;
extern int stpval;
extern char stp2;
extern int samp;
extern int xdir;
extern int xmov;
extern int ydir;
extern int ymov;
extern int rgsw;
extern int myhitx;
extern int myhity;
extern int travel;
extern int umov;
extern int infli;
extern int topy;
extern int uty;
extern int utofy;
extern int onplat;
extern int acti;
extern int wutil;
extern int utype;
extern int adx;
extern int skundep;
extern int skunwid;
extern int upush;
extern int uwid;
extern int udep;
extern int checkx;
extern int checky;
extern int checkwid;
extern int checkdep;
extern int jumping;
extern int falling;
extern int adscr;
extern int picsw;
extern int picam;
extern int picnum;
extern int difx;
extern int hitright;
extern int hitleft;
extern int velmanx;
extern int mdir;
extern int lkey;
extern int bouncing;
extern char far *savbad;
extern int b_picx;
extern int b_picy;
extern int addrblock;
extern unsigned char b_pic;
extern int bval;
extern int edge_row_size;
extern int oldaddrblock;
extern int boldval;
extern int itern;
extern int itery;
extern int veljump;
extern int velfal;
extern int pictrav;
extern int velx;
extern int utx;
extern int utofx;
extern int utwid;
extern int idlesw;
extern int teetfoot;
extern int teetering;
extern int noproc;
extern int norm;
extern int chef_eng;
extern int rolon;
extern int minval;
extern int maxval;
extern int howdie;
extern int infin_lives;
extern int lastpos;
extern int num0;
extern int num1;
extern int velmus;
extern int vel;
extern int allowjump;
extern int fi1;
extern int fi2;
extern int idleclock;
extern int hurt;
extern int hurtsw;
extern int minx;
extern int maxx;
extern int velad;
extern int killman;
extern int specam;
extern int mylen;
extern int efin;
extern int vely;
extern int slody;
extern int dkey;
extern int am;
extern int bubsw;
extern int wdoor;
extern int trigdoor;
extern int holdit;
extern char mystr[];
extern char far *myp;
extern char levnames[][40];
extern int far *sp_hero_attr;
extern long oscore;
extern int hurtdir;
extern int hurtvel;
extern long tickvel;
extern int m_origy;
extern int m_pictrav;
extern int pictype;
extern int fkey;
extern int infin_ammo;
extern int infin_energy;
extern char tablerow[];
extern char transtr[];
extern int shareware;
extern int MAXLEV;
extern int levorder[];
extern int savdir;
extern int savrow;
extern int savidx;
extern long dazeclock;
extern int far *num;
extern int psav;
extern int segbuf;
extern int sl_seg;
extern struct colrec far *l_ptr;
extern struct wepat far *sp_wep_attr;
extern struct effectat far *sp_efe_attr;
extern struct enemyat far *sp_ene_attr;
extern struct wrec far *w_ptr;
extern int am_pickup;
extern int am_enemy;
extern int am_hero_weapon;
extern int am_util;
extern int am_weapon;
extern int start_pickup;
extern int start_enemy;
extern int start_hero_weapon;
extern int start_util;
extern int start_weapon;
extern int m_orig;
extern int origx;
extern int plis;
extern int origtrav;
extern int bonusam[];
extern int worldoff;
extern int attroff;
extern int sy;
extern int spriteoff;
extern int spriteseg;
extern int adcol;
extern int spwid4;
extern int am_hero;
extern int start_hero;
extern int sl0_off;
extern int isjump;
extern int hitdown;
extern int hitup;
extern int firstright;
extern int firstleft;
extern int lrow;
extern int moldx;
extern int moldy;
extern int widx;
extern int oldseg1;
extern int oldoff1;
extern int oldseg2;
extern int oldoff2;
extern int reloop;
extern char far *movement[];
void near intelcolis(int x1, int y1, int x2, int y2);
extern char far *map_data_block;
extern int map_data_block_off;
extern int depmap;
extern int maxmapx;
extern int sx;
extern int segmap;
extern int segv;
extern char far *spriteptr;
struct librec {
    int w;
    int h;
    int d;
    char f6;
    char pad[5];
};
extern struct librec librec[10];
struct spdesc {
    char f0;
    char f1;
    char f2;
    char f3;
    char f4;
    char f5;
    int f6;
    int f8;
};
extern struct spdesc far *sp_ptr;
struct libhead {
    char hdr[18];
    char name[10];
    int size;
    int count;
};
extern struct libhead libhead[];
extern int librec_numdef;
extern char sp_info_hero[][90];
extern char sp_info_enemy[][90];
extern char sp_info_pickup[][90];
extern char sp_info_effect[][90];
extern char sp_info_weapon[][90];
extern char sp_info_util[][90];
extern int effect_numdef;
extern int weapon_numdef;
extern int enemy_numdef;
extern int pickup_numdef;
extern int hero_numdef;
extern int util_numdef;
extern int hero_data_seg;
extern int hero_data_off;
extern int enemy_data_seg;
extern int enemy_data_off;
extern int pickup_data_seg;
extern int pickup_data_off;
extern int effect_data_seg;
extern int effect_data_off;
extern int weapon_data_seg;
extern int weapon_data_off;
extern int util_data_seg;
extern int util_data_off;
extern char BADLIB[];
extern char EFLIB[];
extern char HEROLIB[];
extern char PICKUPLIB[];
extern char UTIL[];
extern char WEPLIB[];
extern char PICLIB[];
extern char BLOCKLIB[];
#define levtab ((char *)((char *)libhead + 1272))
#define LEVOFF(n) (_DX = (unsigned)levtab, _DX += (n), _DX)
struct levpos {
    char pad[2];
    short f2;
    char pad4[16];
    short f20;
};
#define LEVPOS(m) ((struct levpos near *)(_AX = curlev * 72, _BX = (unsigned)levtab, _BX += _AX, _BX += virtx * 2, _BX))->m
#define LEVPOS_AT(v, m) ((struct levpos near *)(_AX = curlev * 72, _BX = (unsigned)levtab, _BX += _AX, _BX += (v) * 2, _BX))->m
extern char mapfile[16];
extern int finlev;
extern int blks;
extern int curlev;
extern int firstgo;
extern int reload;
void play_game(void);
extern int hitdoor;
extern char scorestr[];
extern char scoretmp[];
extern char far *skhead;
extern char far *strip;
extern char far *numerals[];
#define numptr ((char far **)((char *)bonusam + 2))
extern char numstr[];
extern char compon[];
extern int virtx;
extern char far *pickup_data;
extern char far *enemy_data;
extern char far *effect_data;
extern char far *weapon_data;
extern char far *hero_data;
extern char far *util_data;
extern char game_name[16];
extern char filename[16];
extern int savdie;
extern char game_level[][0x48];
extern int leftx;
extern int rightx;
extern int upy;
extern int downy;
extern int j_centx;
extern int j_centy;
extern int maxeng;
extern int maxlives;
struct effectat { int f0; int f2; int f4; int f6; int f8; };
struct wrec {
    int f0;
    long f2;
    int f6;
    int f8;
    int f10;
    int f12;
    int f14;
    int f16;
    int f18;
    int f20;
    int f22;
    int f24;
    int f26;
    char pad28[8];
    int f36;
    int f38;
    int f40;
    int f42;
    int f44;
    int f46;
    int f48;
    int f50;
    int f52;
    int f54;
    int f56;
};
struct colrec {
    char pad0[14];
    unsigned char f14;
    unsigned char f15;
    int f16;
    int f18;
    int f20;
    int f22;
    char pad24[3];
    unsigned char f27;
};
struct plotrow {
    char f0;
    char f1;
    char pad[8];
};
struct wepat {
    int f0;
    char pad2[2];
    int f4;
    int f6;
    int f8;
    int f10;
    int f12;
    int f14;
    char pad16[6];
    int f22;
    int f24;
    int f26;
};
struct enemyat {
    int f0;
    char f2;
    unsigned char f3;
    int f4;
    int f6;
    int f8;
    int f10;
    int f12;
    int f14;
    int f16;
    int f18;
    int f20;
    int f22;
    int f24;
    int f26;
    int f28;
    int f30;
    int f32;
    int f34;
    int f36;
    int f38;
    int f40;
    int f42;
    int f44;
    int f46;
    int f48;
};
struct pickupat {
    int f0;
    char pad2[2];
    int f4;
    unsigned int f6;
    int f8;
    int f10;
    int f12;
    int f14;
    int f16;
    char f18;
    char f19;
    int f20;
    int f22;
};
struct heroat { int f0; char pad[32]; };
struct utilat {
    int f0;
    int f2;
    int f4;
    int f6;
    int f8;
    int f10;
    char f12;
    char f13;
    char f14;
    char f15;
};
extern struct utilat far *sp_util_attr;
extern struct effectat effectat[40];
extern struct colrec plotlis0[];
extern struct wepat wepat[40];
extern struct enemyat enemyat[40];
extern struct pickupat pickupat[40];
extern struct heroat heroat[40];
extern struct utilat utilat[40];
extern int effect_numdef;
extern int weapon_numdef;
extern int enemy_numdef;
extern int pickup_numdef;
extern int hero_numdef;
extern int util_numdef;
void StartWorx(void);
extern struct sprite pickup[];
extern struct sprite enemy[];
extern char wblock[][58];
extern struct sprite util[];
extern int num_index_weapon;
extern int num_index_pickup;
extern int num_index_effect;
extern int num_index_enemy;
extern int num_index_block;
extern int num_index_util;
extern int num_index_hero;
extern int ampic;
extern int bubwid;
extern int bubdep;
extern int bubnum;
extern int wpic;
extern struct pickupat far *sp_pic_attr;
extern int totb;
extern int spwid;
extern int spdep;
extern int icon_idx;
extern long genclock;
extern long ticker;
union splot_u {
    char far *p;
    struct {
        int off;
        int seg;
    } w;
};
extern union splot_u splot;
unsigned tdif(unsigned long t);
struct spplot {
    char f0;
    char f1;
    unsigned char f2;
    unsigned char f3;
    unsigned char f4;
    unsigned char f5;
    int f6;
    int f8;
};
extern struct spplot far *sp_plot;
struct sms {
    int f0;
    char pad2[6];
    char far *f8;
};
extern struct sms far *sms;
extern int last_voice;
extern int is_adbeep;

extern char far *bfontptr[];
extern int widff[];
#define messages ((char (*)[28])((char *)levorder + 12))

int lib_find(char *name);
void lib_seek(long pos);
long lib_pos(void);
long lib_file_len(void);
void lib_read(char *buf, long len);
extern char far *picbufs[];
extern char save_vol[12];
extern char far *inst;
extern char far *bigfontdata;
extern int lp;

void insmac(struct macrec far *p, int b);
extern unsigned char jup;
extern unsigned char jdown;
extern unsigned char jleft;
extern unsigned char jright;
extern int button1;
extern int button2;

void remac(void)
{
    unsigned char b;

    asm {
        les bx, macp
        mov al, es:[bx]
        mov b, al
        mov ax, es:[bx+2]
        cmp ax, 0
        je cont
        dec ax
        mov es:[bx+2], ax
        cmp ax, 0
        jg done
    }
cont:
    macp++;
    maco += 4;
    if (maco == maclen)
        playmac = 2;
    b = macp->bits;
done:
    jup = b & 4;
    jdown = b & 8;
    jleft = b & 1;
    jright = b & 2;
    button1 = b & 0x10;
    button2 = b & 0x20;
}

void calmac(void)
{
    unsigned char b;
    unsigned char nb;

    b = macp->bits;
    nb = 0;
    if (button1 != 0)
        nb += 16;
    if (button2 != 0)
        nb += 32;
    if (jup != 0)
        nb += 4;
    if (jdown != 0)
        nb += 8;
    if (jleft != 0)
        nb += 1;
    if (jright != 0)
        nb += 2;
    if (nb != b) {
        maclen += 4;
        if (maclen > 0x7D0)
            return;
        macp++;
        itercom = 1;
        insmac(macp, nb);
    } else {
        itercom++;
        macp->count = itercom;
    }
}

void insmac(struct macrec far *p, int b)
{
    asm {
        push es
        push bx
        les bx, p
        mov al, byte ptr b
        mov es:[bx], al
        mov ax, itercom
        mov es:[bx+2], ax
        pop bx
        pop es
    }
}

void save_mac(void)
{
    FILE *f;
    char num[20];
    char name[20];

    macp++;
    maclen += 4;
    itercom = 4;
    insmac(macp, 0);
    itoa(game.level, num, 10);
    strcpy(name, "PIZZA");
    strcat(name, num);
    strcat(name, ".MKB");
    f = fopen(name, "wb");
    fwrite(&maclen, 2, 1, f);
    fwrite(macptr, maclen, 1, f);
    fclose(f);
    free(macptr);
    recmac = 0;
}

void load_mac(void)
{
    FILE *f;

    f = fopen(macname, "rb");
    fread(&maclen, 2, 1, f);
    macptr = malloc(maclen);
    fread(macptr, maclen, 1, f);
    fclose(f);
    macp = macptr;
    maco = 4;
}

void confreq(void)
{
    unsigned far *p;
    int lo;
    int hi;

    p = &sfreqs;
    lo = sfreqs & 0xFF;
    hi = ((sfreqs - lo) >> 8) + 0x30;
    asm {
        mov al, byte ptr lo
        mov ah, byte ptr hi
        les bx, p
        mov es:[bx], al
        mov es:[bx+1], ah
    }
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

int getfidx(char c, int far *o)
{
    int idx;

    idx = -1;
    *o = 0;
    if (c != ' ')
    {
        *o = 0;
        if (c >= 'A' && c <= 'Z')
        {
            *o = 1;
            idx = c - 'A';
        }
        else if (c >= '0' && c <= '9')
        {
            *o = 1;
            idx = c - '0' + 30;
        }
        else
        {
            *o = 1;
            switch (c)
            {
            case '.':
                idx = 0x1A;
                break;
            case ',':
                idx = 0x1B;
                break;
            case '?':
                idx = 0x1C;
                break;
            case '!':
                idx = 0x1D;
                break;
            default:
                *o = 0;
                break;
            }
        }
    }
    return idx;
}

void pufont(int x, int y, char far *s, int color)
{
    int i;
    int code;
    int ok;
    int mode;

    i = 0;
    ok = 0;
    mode = 0;
    if (color == 2)
    {
        mode = 1;
        color = 0;
    }
    for (;;)
    {
        if (!s[i])
            break;
        code = getfidx(s[i], &ok);
        if (ok)
        {
            plotsprite(x, y, widff[code], 16, bfontptr[code], mode, color, 0);
            if (s[i] >= '0' && s[i] <= '9')
                x += 20;
            else
                x += widff[code] + 4;
        }
        else
            x += 12;
        i++;
    }
}

void showmess(int n, int mode)
{
    int y;
    int line;
    int w;
    int yp;
    int x;
    int lh;
    int total;
    int k;
    int fidx;
    int flag;
    char c;

    lh = 0x12;
    total = n * lh;
    if (mode == 0)
    {
        y = (0x9C - total) / 2;
        yp = y;
    }
    else
    {
        y = (0xC8 - total) / 2;
        yp = y;
        if (mode == 3)
        {
            mode = 1;
            yp = 4;
        }
    }
    flag = 0;
    for (line = 1; line <= n; line++)
    {
        w = 0;
        flag = 0;
        if (messages[line][0] != 0)
        {
            for (k = 1; k <= strlen(messages[line]); k++)
            {
                c = messages[line][k-1];
                fidx = getfidx(c, &flag);
                if (flag)
                {
                    if (c >= '0' && c <= '9')
                        w += 20;
                    else
                        w += widff[fidx] + 4;
                }
                else
                    w += 12;
            }
            if (mode == 0)
                x = (0x140 - w) / 2;
            else
                x = (0x140 - w) / 2;
            pufont(x, yp, messages[line], mode);
        }
        yp += lh;
    }
}

void loadpic(char far *name, int idx)
{
    long len;
    long pos;
    char buf[132];

    lib_find(name);
    pos = lib_pos();
    len = lib_file_len();
    len -= 0x300;
    lib_seek(pos);
    lib_read(buf, 0x80L);
    len -= 0x80;
    picbufs[idx] = malloc(len);
    if (picbufs[idx] == NULL)
    {
        putchar(7);
        picbufs[idx] = NULL;
        return;
    }
    lib_read(picbufs[idx], len);
}

void decomp(int idx, char far *dst)
{
    char far *src;
    int row;

    src = picbufs[idx];
    row = 0;
    asm push ds
    if (idx != 1)
        asm les di, dst
    else
    {
        asm mov ax, 0xA000
        asm mov es, ax
        asm xor di, di
    }
    asm lds si, src
rowloop:
    asm mov bx, 0
colloop:
    asm mov al, [si]
    asm inc si
    asm push ax
    asm mov ah, 0
    asm and ax, 0xC0
    asm cmp ax, 0xC0
    asm je rle
    asm pop ax
    asm mov es:[di], al
    asm inc di
    asm inc bx
    asm cmp bx, 0x13F
    asm jle colloop
    row++;
    asm cmp row, 0xC8
    asm jl rowloop
    goto done;
rle:
    asm pop ax
    asm and al, 63
    asm mov cl, al
    asm mov al, [si]
    asm inc si
    asm xor ch, ch
rleloop:
    asm mov es:[di], al
    asm inc di
    asm inc bx
    asm cmp bx, 0x13F
    asm jle rlecont
    row++;
    asm cmp row, 0xC8
    asm je done
    asm mov bx, 0
rlecont:
    asm loop rleloop
    goto colloop;
done:
    asm pop ds
}

void init_card(void)
{
    int i;

    for (i = 1; i <= 0xf5; i++)
        SndOutput(i, 0);
    SndOutput(4, 6);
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

void readfont(void)
{
    char far *p;
    int x;

    lib_find("FONT1.INF");
    lib_read(&x, 2L);
    lib_read(widff, 80L);
    bigfontdata = malloc(x);
    lib_read(bigfontdata, x);
    p = bigfontdata;
    for (lp = 0; lp <= 39; lp++)
    {
        x = widff[lp] * 16;
        bfontptr[lp] = p;
        p += x;
    }
}

void near plotsprite(int x, int y, int w, int h, char far *sprite,
                     int mode, int page, int color)
{
    asm push ds
    if (page != 1)
    {
        asm mov ax, 0xA000
        asm mov es, ax
        asm xor di, di
    }
    else
        asm les di, bufpage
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
    }
    if (mode != 1)
    {
        asm mov bh, byte ptr color
transparent:
        asm xor ch, ch
        asm mov cl, bl
trans_loop:
        asm lodsb
        asm cmp al, bh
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
        }
    }
    else
    {
opaque:
        asm mov cx, bx
        asm {
            rep movsb
            add di, dx
            dec ah
            jne opaque
        }
    }
    asm pop ds
}

void near boxcolis(int x1, int w1, int x2, int w2)
{
    asm mov ax, x2
    asm mov bx, x1
    asm cmp ax, bx
    asm jge second
    asm mov dx, ax
    asm mov cx, w2
    asm dec cx
    asm add dx, cx
    asm cmp dx, bx
    asm jge ishit1
    hitq = 0;
    return;
ishit1:
    hitq = 1;
    return;
second:
    asm mov dx, bx
    asm mov cx, w1
    asm dec cx
    asm add dx, cx
    asm cmp ax, dx
    asm jle ishit2
    hitq = 0;
    return;
ishit2:
    hitq = 1;
    return;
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

void fadeout(char far *pal, int start, int end)
{
    int found;
    int i;
    int k;
    int lo;
    int hi;
    int count;
    char buf[768];

    for (; intimer != 0;)
        ;
    lo = start * 3;
    hi = end * 3;
    if (hi > 0x2FF)
        hi = 0x2FF;
    count = end - start;
    for (i = lo; i <= hi; i++)
        buf[i] = pal[i];
    for (;;)
    {
        found = -1;
        k = 0;
        for (i = lo; i <= hi; i++)
        {
            if (buf[i] > zpal[k])
            {
                found = 0;
                --buf[i];
            }
            else if (buf[i] < zpal[k])
            {
                found = 0;
                ++buf[i];
            }
            k++;
            if (k > 2)
                k = 0;
        }
        setpal(buf, start, count);
        if (found)
            break;
    }
}

void fadein(int start, int end)
{
    int i;
    int found;
    int lo;
    int hi;
    int count;
    int k;
    char buf[768];

    for (; intimer != 0;)
        ;
    lo = start * 3;
    hi = end * 3;
    if (hi > 0x2FF)
        hi = 0x2FF;
    count = end - start;
    k = 0;
    for (i = lo; i <= hi; i++)
    {
        buf[i] = zpal[k];
        k++;
        if (k > 2)
            k = 0;
    }
    for (;;)
    {
        found = -1;
        for (i = lo; i <= hi; i++)
        {
            if (buf[i] < pal1[i])
            {
                buf[i] += 1;
                found = 0;
            }
            else if (buf[i] > pal1[i])
            {
                buf[i] -= 1;
                found = 0;
            }
        }
        setpal(buf, start, count);
        if (found)
            break;
    }
}

void near drawback(void)
{
    long far *mp;
    char far *pp;
    int mx;
    int my;
    int mrs;
    unsigned po;

    adpic = pictrav * 0x140;
    pp = picbuf + adpic;
    mrs = map_row_size;
    mapchkx = 0x20 - parax % 0x20;
    po = parax / 0x20;
    po = po % 10;
    asm push ds
    asm les di, bufpage
    asm add di, mapchkx
    asm mov ax, 0x20
    asm mov dx, po
    asm push dx
    asm mul dx
    asm lds si, pp
    asm mov bx, si
    asm add si, ax
    asm pop dx
    asm xor ch, ch
    asm mov al, 9
parrow:
    asm mov ah, 0x9C
    asm push di
    asm push si
parcol:
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm add si, 0x120
    asm dec ah
    asm jne parcol
    asm pop si
    asm pop di
    asm add di, 32
    asm add si, 32
    asm inc dx
    asm cmp dx, 10
    asm jne parnext
    asm mov dx, 0
    asm mov si, bx
parnext:
    asm dec al
    asm jne parrow
    asm pop ds
    mapchkx = 0x20 - mapx % 0x20;
    mx = mapx / 0x20;
    my = mapy / 12;
    mp = &smap[my * widmap + mx];
    asm push ds
    asm mov bx, map_data_block_seg
    asm les di, bufpage
    asm add di, mapchkx
    asm add di, adpic
    asm lds si, mp
    asm mov al, 0x0D
    asm xor ch, ch
tilerow:
    asm mov ah, 9
tilecol:
    asm push ds
    asm push si
    asm mov dl, [si+2]
    asm test dl, 1
    asm jne hastile
    asm add di, 32
    goto nexttile;
hastile:
    asm test dl, 2
    asm je opqtile
    asm mov si, [si]
    asm mov ds, bx
    asm mov dh, al
    asm mov dl, 0x0C
trow:
    asm mov cl, 0x20
tpix:
    asm lodsb
    asm cmp al, 0
    asm jne tput
    asm inc di
    asm jmp tcont
tput:
    asm stosb
tcont:
    asm loop tpix
    asm add di, 0x120
    asm dec dl
    asm cmp dl, 0
    asm jne trow
    asm mov al, dh
    asm sub di, 0x120
    asm jmp tileend
opqtile:
    asm mov si, [si]
    asm mov ds, bx
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
tileend:
    asm sub di, 0xDC0
nexttile:
    asm pop si
    asm pop ds
    asm add si, 4
    asm dec ah
    asm je tilerowend
    goto tilecol;
tilerowend:
    asm dec al
    asm je tileend2
    asm add di, 0xDE0
    asm add si, mrs
    goto tilerow;
tileend2:
    asm pop ds
}

void near drawfore(void)
{
    long far *mp;
    int mx;
    int my;
    int mrs;

    mrs = map_row_size;
    mx = mapx / 0x20;
    my = mapy / 12;
    mp = &smap[my * widmap + mx];
    asm push ds
    asm mov bx, map_data_block_seg
    asm les di, bufpage
    asm add di, mapchkx
    asm add di, adpic
    asm lds si, mp
    asm mov al, 0x0D
    asm xor ch, ch
tilerow:
    asm mov ah, 9
tilecol:
    asm push ds
    asm push si
    asm mov dl, [si+2]
    asm test dl, 4
    asm jne hastile
    asm add di, 32
    goto nexttile;
hastile:
    asm test dl, 2
    asm je opqtile
    asm mov si, [si]
    asm mov ds, bx
    asm mov dh, al
    asm mov dl, 0x0C
trow:
    asm mov cl, 0x20
tpix:
    asm lodsb
    asm cmp al, 0
    asm jne tput
    asm inc di
    asm jmp tcont
tput:
    asm stosb
tcont:
    asm loop tpix
    asm add di, 0x120
    asm dec dl
    asm cmp dl, 0
    asm jne trow
    asm mov al, dh
    asm sub di, 0x120
    asm jmp tileend
opqtile:
    asm mov si, [si]
    asm mov ds, bx
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
    asm add di, 0x120
    asm mov cl, 0x10
    asm rep movsw
tileend:
    asm sub di, 0xDC0
nexttile:
    asm pop si
    asm pop ds
    asm add si, 4
    asm dec ah
    asm je tilerowend
    goto tilecol;
tilerowend:
    asm dec al
    asm je tileend2
    asm add di, 0xDE0
    asm add si, mrs
    goto tilerow;
tileend2:
    asm pop ds
}

void init_list(void)
{
    int i;

    sp_world = effect;
    for (i = 0; i <= 19; i++)
    {
        sp_world->active = 0;
        sp_world++;
    }
    sp_world = weapon;
    for (i = 0; i <= 15; i++)
    {
        sp_world->active = 0;
        sp_world++;
    }
    sp_world = herowep;
    for (i = 0; i <= 15; i++)
    {
        sp_world->active = 0;
        sp_world++;
    }
}

void near mancolis(void)
{
    hitq = 0;
    if (manrow != 3)
    {
        mwid = 0x14;
        mdep = 0x21;
        mx = hero.f1a + 5;
        my = hero.f1c + 1;
    }
    else
    {
        mx = hero.f1a;
        my = hero.f1c + 1;
        mdep = 0x1A;
        mwid = 0x18;
    }
    gencolis();
}

int getmem(void)
{
    FILE *f;
    long total;
    int maxpara;

    asm {
        mov ah, 0x48
        mov bx, 0xFFFF
        int 0x21
        mov maxpara, bx
    }
    total = (long)maxpara << 4;
    f = fopen("mem", "wb");
    fwrite(&total, 4, 1, f);
    fclose(f);
    return 0;
}

void pinsert(int a, int b, int c, int far *countp)
{
    struct sprite far *saved;
    int i;
    int found;

    saved = sp_insert;
retry:
    found = 0;
    for (i = 0; i <= *countp - 1; i++)
    {
        if (sp_insert->active == 0)
        {
            sp_insert->active = 1;
            sp_insert->f14 = a;
            sp_insert->f26 = b;
            sp_insert->f28 = c;
            sp_insert->f12 = 0;
            sp_insert->f13 = 0;
            sp_insert->f2 = 0;
            sp_insert->f32 = 0;
            sp_insert->f30 = 0;
            sp_insert->f18 = 0;
            sp_insert->f34 = 0;
            sp_insert->f36 = 0;
            sp_insert->f38 = sp_insert->f40;
            sp_insert->f52 = 0;
            sp_insert->f42 = 2;
            sp_insert->f50 = 6;
            sp_insert->f43 = 0xFF;
            found = 1;
            break;
        }
        sp_insert++;
    }
    if (found == 0)
    {
        sp_insert->active = 0;
        sp_insert = saved;
        (*countp)++;
        goto retry;
    }
}

void loadef(void)
{
    char far *p;
    long len;
    int i;
    int k;
    char name[14];

    for (i = 0; i <= 12; i++)
        smvoice[i].ptr = NULL;
    if (game.blaster_on == 0 && game.beeper_on == 0)
        return;
    if (game.blaster_on != 0)
        lib_open("VOC.LID");
    else
        lib_open("BEEP.LID");
    strcpy(name, "*");
    lib_find(name);
    for (i = 0; i <= 15;)
    {
        len = lib_file_len();
        lib_read(&smvoice[i].f4, 2L);
        lib_read(&smvoice[i].f6, 2L);
        len -= 4;
        if (game.blaster_on != 0)
        {
            smvoice[i].len = (int)len + 26;
            smvoice[i].ptr = malloc((int)len + 26);
            p = smvoice[i].ptr;
            for (k = 0; k <= 25; k++)
                p[k] = vochdr[k];
            p += 26;
        }
        else
        {
            smvoice[i].len = (int)len;
            smvoice[i].ptr = malloc((int)len);
            p = smvoice[i].ptr;
        }
        lib_read(p, len);
        if (!lib_next(name))
            break;
        i++;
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

int mapcolis(int x, int y, int w, int h)
{
    char far *mp;
    int nx;
    int tx;
    int ty;
    int py;
    int t;
    int ny;
    int px;
    int retval;

    if (y > 0x9B || h + y - 1 > 0x9B || x <= 0 || x >= maxmanx)
        return 0;
    if (y < 0)
        y = 0;
    topx = -1;
    tx = x / 32;
    ty = y / 12;
    py = ty * 12;
    px = tx * 32;
    mp = (char far *)smap + ty * edge_row_size;
    mp += tx * 4;
    t = (w + x - 1) / 32;
    nx = t - (tx - 1);
    t = (h + y - 1) / 12;
    ny = t - (ty - 1);
    retval = 0;
    asm mov ah, byte ptr ny
    asm mov dx, py
    asm les di, mp
rowloop:
    asm push px
    asm push di
    asm mov cx, nx
cellloop:
    asm mov al, es:[di+2]
    asm test al, 8
    asm jne hit
    asm test al, 16
    asm je miss
hit:
    asm push ax
    asm mov word ptr baddr, di
    asm mov word ptr baddr+2, es
    asm mov ptype, al
    asm mov ax, dx
    asm mov bx, px
    asm mov topx, bx
    asm mov retval, ax
    asm pop ax
miss:
    asm add px, 32
    asm add di, 4
    asm loop cellloop
    asm pop di
    asm pop px
    asm add di, edge_row_size
    asm add dx, 12
    asm cmp dx, maxmapy
    asm jg endloop
    asm dec ah
    asm jne rowloop
endloop:
    return retval;
}

void int9(void)
{
    asm push ax
    asm push bx
    asm push ds
    asm push bp
    asm mov bp, seg inkeyb
    asm mov ds, bp
    if (inkeyb == 1)
        goto eoi;
    asm in al, 0x60
    asm push ax
    asm in al, 0x61
    asm or al, 0x80
    asm out 0x61, al
    asm and al, 127
    asm out 0x61, al
    asm pop ax
    asm cmp al, 0xE0
    asm jne not_ext
    asm mov al, key
not_ext:
    asm mov ah, al
    asm mov bl, 1
    asm cmp al, 82
    asm jbe not_rel
    asm xor bl, bl
    asm sub al, 0x80
not_rel:
    asm cmp al, 57
    asm jne not_jump
    asm cmp bl, 0
    asm je jump_off
    asm mov bh, jump
    asm cmp bh, 0
    asm je jump_off
    asm mov bl, 0xFF
jump_off:
    asm mov jump, bl
    asm jmp keydone
not_jump:
    asm cmp al, 56
    asm jne not_fire
    asm cmp bl, 0
    asm je fire_off
    asm mov bh, fire1
    asm cmp bh, 0
    asm je fire_off
    asm mov bl, 0xFF
fire_off:
    asm mov fire1, bl
    asm jmp keydone
not_fire:
    asm cmp al, 77
    asm jne not_right
    asm mov right, bl
    asm jmp keydone
not_right:
    asm cmp al, 75
    asm jne not_left
    asm mov left, bl
    asm jmp keydone
not_left:
    asm cmp al, 72
    asm jne not_up
    asm mov up, bl
    asm jmp keydone
not_up:
    asm cmp al, 80
    asm jne keydone
    asm mov down, bl
keydone:
    asm mov key, ah
    asm mov inkeyb, 0
eoi:
    asm mov al, 0x61
    asm out 0x20, al
    asm pop bp
    asm pop ds
    asm pop bx
    asm pop ax
    asm iret
}

void getcommand(char far *cmd, int i)
{
    asm les bx, cmd
    asm add bx, i
    asm mov al, es:[bx]
    asm mov cmval, al
    asm inc bx
    asm mov cx, es:[bx]
    asm mov iter, cx
    asm add bx, 2
    asm cmp al, 69
    asm je done
    asm cmp al, 73
    asm jne notloop
    asm mov ax, iter
    asm mov stloop, ax
    asm mov cx, es:[bx]
    asm mov etloop, cx
    asm add bx, 2
    asm mov cl, es:[bx]
    asm mov loopnum, cl
    asm jmp done
notloop:
    asm cmp al, 83
    asm jne notwep
    asm mov cl, es:[bx]
    asm mov wepnum, cl
    asm jmp done
notwep:
    asm mov cx, es:[bx]
    asm mov stpval, cx
    asm add bx, 2
    asm mov cl, es:[bx]
    asm mov stp2, cl
done:
    return;
}

void requestright(void)
{
    int r;

    r = request(1, sp_plot);
    if (r != -1)
    {
        sp_world->f30 = r;
        sp_world->f38 = 1;
    }
}

void requestleft(void)
{
    int r;

    r = request(2, sp_plot);
    if (r != -1)
    {
        sp_world->f30 = r;
        sp_world->f38 = 2;
    }
}

void near move_sprite(int mode)
{
    if (mode == -3)
    {
        if (sp_world->f45 == 1)
        {
            if (sp_world->f54 == 1)
            {
                sp_world->f26 += sp_world->f44;
                if (samp != 0)
                {
                    xdir = 1;
                    xmov = sp_world->f44;
                }
                rgsw = 1;
                if (sp_world->f26 >= sp_world->f50)
                {
                    sp_world->f26 = sp_world->f50;
                    sp_world->f54 = 0;
                    if (samp != 0)
                        xmov = sp_world->f26 - sp_world->f50 + 1;
                }
            }
            else
            {
                sp_world->f26 -= sp_world->f44;
                if (samp != 0)
                {
                    xdir = 2;
                    xmov = sp_world->f44;
                }
                rgsw = 2;
                if (sp_world->f26 <= sp_world->f48)
                {
                    sp_world->f26 = sp_world->f48;
                    sp_world->f54 = 1;
                    if (samp != 0)
                        xmov = sp_world->f48 - sp_world->f26 + 1;
                }
            }
        }
        else
        {
            if (sp_world->f54 == 1)
            {
                sp_world->f28 += sp_world->f44;
                if (samp != 0)
                {
                    ydir = 1;
                    ymov = sp_world->f44;
                }
                if (sp_world->f28 >= sp_world->f50)
                {
                    sp_world->f28 = sp_world->f50;
                    sp_world->f54 = 0;
                    if (samp != 0)
                        ymov = sp_world->f28 - sp_world->f50 + 1;
                }
            }
            else
            {
                sp_world->f28 -= sp_world->f44;
                if (samp != 0)
                {
                    ydir = 2;
                    ymov = sp_world->f44;
                }
                if (sp_world->f28 <= sp_world->f48)
                {
                    sp_world->f28 = sp_world->f48;
                    sp_world->f54 = 1;
                    if (samp != 0)
                        ymov = sp_world->f48 - sp_world->f28 + 1;
                }
            }
        }
        return;
    }
    if (sp_world->f43 == 0 || mode == -2)
        return;
    getcommand(movement[mode], sp_world->f52);
    if (cmval == 69)
    {
        if (infli != 0 && mode == umov)
            infli = 0;
        if (reloop != 0)
        {
            sp_world->f43 = 0xFF;
            sp_world->f52 = 0;
            sp_world->f42 = 2;
            sp_world->f50 = 6;
        }
        else
            sp_world->f43 = 0;
        return;
    }
    if (sp_world->f42 != 0)
    {
        if (sp_world->f42 == 2)
            sp_world->f54 = loopnum;
        getcommand(movement[mode], sp_world->f50);
        sp_world->f42 = 0;
        sp_world->f46 = iter;
        sp_world->f44 = stpval;
        sp_world->f45 = stp2;
        sp_world->f48 = cmval;
    }
    switch (sp_world->f48)
    {
    case 'A':
        if (hero.f0 != 0)
        {
            if (sp_world->f26 != hero.f1a)
            {
                intelcolis(sp_world->f26, sp_world->f28, hero.f1a, hero.f1c);
                if (myhitx == 1)
                {
                    sp_world->f26 += sp_world->f44;
                    if (samp != 0)
                    {
                        xdir = 1;
                        xmov = sp_world->f44;
                    }
                    rgsw = 1;
                }
                else if (myhitx == 2)
                {
                    sp_world->f26 -= sp_world->f44;
                    if (samp != 0)
                    {
                        xdir = 2;
                        xmov = sp_world->f44;
                    }
                    rgsw = 2;
                }
            }
        }
        break;
    case 'B':
        if (hero.f0 != 0)
        {
            if (sp_world->f28 != hero.f1c)
            {
                intelcolis(sp_world->f26, sp_world->f28, hero.f1a, hero.f1c);
                if (myhity == 1)
                {
                    sp_world->f28 += sp_world->f44;
                    if (samp != 0)
                    {
                        ydir = 1;
                        ymov = sp_world->f44;
                    }
                }
                else if (myhity == 2)
                {
                    sp_world->f28 -= sp_world->f44;
                    if (samp != 0)
                    {
                        ydir = 2;
                        ymov = sp_world->f44;
                    }
                }
            }
        }
        break;
    case 'C':
        if (hero.f0 != 0)
        {
            intelcolis(sp_world->f26, sp_world->f28, hero.f1a, hero.f1c);
            if (sp_world->f26 != hero.f1a)
            {
                if (myhitx == 1)
                {
                    sp_world->f26 += sp_world->f45;
                    if (samp != 0)
                    {
                        xdir = 1;
                        xmov = sp_world->f45;
                    }
                    rgsw = 1;
                }
                else if (myhitx == 2)
                {
                    sp_world->f26 -= sp_world->f45;
                    if (samp != 0)
                    {
                        xdir = 2;
                        xmov = sp_world->f45;
                    }
                    rgsw = 2;
                }
            }
            if (sp_world->f28 != hero.f1c)
            {
                if (myhity == 1)
                {
                    sp_world->f28 += sp_world->f44;
                    if (samp != 0)
                    {
                        ydir = 1;
                        ymov = sp_world->f44;
                    }
                }
                else if (myhity == 2)
                {
                    sp_world->f28 -= sp_world->f44;
                    if (samp != 0)
                    {
                        ydir = 2;
                        ymov = sp_world->f44;
                    }
                }
            }
        }
        break;
    case 'L':
        if (travel == 1)
        {
            sp_world->f26 += sp_world->f44;
            if (samp != 0)
            {
                xdir = 1;
                xmov = sp_world->f44;
            }
            rgsw = 1;
        }
        else if (travel != 0xFF)
        {
            sp_world->f26 -= sp_world->f44;
            if (samp != 0)
            {
                xdir = 2;
                xmov = sp_world->f44;
            }
            rgsw = 2;
        }
        break;
    case 'R':
        if (travel == 2)
        {
            sp_world->f26 -= sp_world->f44;
            if (samp != 0)
            {
                xdir = 2;
                xmov = sp_world->f44;
            }
            rgsw = 2;
        }
        else if (travel != 0xFF)
        {
            sp_world->f26 += sp_world->f44;
            if (samp != 0)
            {
                xdir = 1;
                xmov = sp_world->f44;
            }
            rgsw = 1;
        }
        break;
    case 'U':
        sp_world->f28 -= sp_world->f44;
        if (samp != 0)
        {
            ydir = 2;
            ymov = sp_world->f44;
        }
        break;
    case 'D':
        sp_world->f28 += sp_world->f44;
        if (samp != 0)
        {
            ydir = 1;
            ymov = sp_world->f44;
        }
        break;
    case 'W':
        if (travel == 1)
        {
            sp_world->f26 += sp_world->f45;
            if (samp != 0)
            {
                xdir = 1;
                xmov = sp_world->f45;
            }
            rgsw = 1;
        }
        else if (travel != 0xFF)
        {
            sp_world->f26 -= sp_world->f45;
            if (samp != 0)
            {
                xdir = 2;
                xmov = sp_world->f45;
            }
            rgsw = 2;
        }
        sp_world->f28 -= sp_world->f44;
        if (samp != 0)
        {
            ydir = 2;
            ymov = sp_world->f44;
        }
        break;
    case 'X':
        if (travel == 2)
        {
            sp_world->f26 -= sp_world->f45;
            if (samp != 0)
            {
                xdir = 2;
                xmov = sp_world->f45;
            }
            rgsw = 2;
        }
        else if (travel != 0xFF)
        {
            sp_world->f26 += sp_world->f45;
            if (samp != 0)
            {
                xdir = 1;
                xmov = sp_world->f45;
            }
            rgsw = 1;
        }
        sp_world->f28 -= sp_world->f44;
        if (samp != 0)
        {
            ydir = 2;
            ymov = sp_world->f44;
        }
        break;
    case 'Y':
        if (travel == 1)
        {
            sp_world->f26 += sp_world->f45;
            if (samp != 0)
            {
                xdir = 1;
                xmov = sp_world->f45;
            }
            rgsw = 1;
        }
        else if (travel != 0xFF)
        {
            sp_world->f26 -= sp_world->f45;
            if (samp != 0)
            {
                xdir = 2;
                xmov = sp_world->f45;
            }
            rgsw = 2;
        }
        sp_world->f28 += sp_world->f44;
        if (samp != 0)
        {
            ydir = 1;
            ymov = sp_world->f44;
        }
        break;
    case 'Z':
        if (travel == 2)
        {
            sp_world->f26 -= sp_world->f45;
            if (samp != 0)
            {
                xdir = 2;
                xmov = sp_world->f45;
            }
            rgsw = 2;
        }
        else if (travel != 0xFF)
        {
            sp_world->f26 += sp_world->f45;
            if (samp != 0)
            {
                xdir = 1;
                xmov = sp_world->f45;
            }
            rgsw = 1;
        }
        sp_world->f28 += sp_world->f44;
        if (samp != 0)
        {
            ydir = 1;
            ymov = sp_world->f44;
        }
        break;
    default:
        break;
    }
    sp_world->f46--;
    if (sp_world->f46 == 0)
    {
        sp_world->f42 = 1;
        sp_world->f50 += 6;
        if (sp_world->f50 > etloop)
        {
            sp_world->f54--;
            if (sp_world->f54 == 0)
            {
                sp_world->f42 = 2;
                sp_world->f52 = etloop + 6;
            }
            sp_world->f50 = sp_world->f52 + 6;
        }
    }
}

void setlen(char x)
{
    asm mov dx, 0x3D4
    asm mov al, 0x13
    asm mov ah, x
    asm out dx, ax
}

void drawpanel(void)
{
    loadpic("PANEL1.PCX", 0);
    decomp(0, bufpage);
    free(picbufs[0]);
}

void getblk(char far *name)
{
    map_data_block = malloc(0xBD00);
    map_data_block_seg = FP_SEG(map_data_block);
    map_data_block_off = FP_OFF(map_data_block);
    lib_find(name);
    lib_read(librec, 12L);
    lib_read(map_data_block, 0xBD00L);
}

void getmap(char far *name, int flag)
{
    char far *mp;
    int x;
    int off;
    char far *tp;
    int j;
    int i;
    int k;
    int flags;
    int py;
    unsigned char buf[1600];

    if (flag != 0)
        goto noinit;
    edge_row_size = widmap * 4;
    map_row_size = widmap * 4 - 36;
    maxmanx = widmap * 32;
    maxmapx = widmap * 32 - 256;
    maxmapy = depmap * 12;
    smap = malloc(widmap * depmap * 4);
noinit:
    segmap = FP_SEG(smap);
    mp = smap;
    lib_find(name);
    py = 0;
    for (j = 1; j <= depmap; j++)
    {
        lib_read(buf, (long)(widmap * 3));
        k = 0;
        sx = 0;
        for (i = 1; i <= widmap; i++)
        {
            x = buf[k];
            tp = map_data_block + x * 0x180;
            off = (int)tp;
            asm push ax
            asm push bx
            asm push es
            asm mov ax, off
            asm les bx, mp
            asm mov es:[bx], ax
            asm pop es
            asm pop bx
            asm pop ax
            mp += 2;
            flags = buf[k+1];
            if ((flags & 1) && (flags & 4))
                flags--;
            *mp++ = flags;
            *mp++ = buf[k+2];
            k += 3;
            sx += 32;
        }
        py += 12;
    }
}

int s_off_seg(char far *p)
{
    int off;

    asm push es
    asm push bx
    asm les bx, p
    asm mov off, bx
    asm mov segv, es
    asm pop bx
    asm pop es
    return off;
}

void read_spdat(int idx)
{
    struct spdesc far *sp;
    int i;
    int w;
    int h;
    int d;
    unsigned size;

    sp = sp_ptr;
    strcpy(numstr, libhead[idx].name);
    strcat(numstr, compon);
    lib_find(numstr);
    for (i = 0; i <= libhead[idx].count - 1; i++)
    {
        lib_read(&librec[i], 12L);
        w = librec[i].w;
        h = librec[i].h;
        d = librec[i].d;
        size = w * h * d;
        lib_read(spriteptr, size);
        sp->f8 = s_off_seg(spriteptr);
        spriteptr += size;
        sp->f6 = w * h;
        sp->f2 = d;
        sp->f4 = w;
        sp->f5 = h;
        sp->f1 = librec[i].f6;
        sp->f0 = 0;
        w /= 4;
        sp->f3 = w;
        sp++;
    }
}

void initvars(void)
{
    inkeyb = 0;
    intimer = 0;
    virtx = 0;
    mapy = 0;
}

void initsps(void)
{
    pickup_data = NULL;
    enemy_data = NULL;
    effect_data = NULL;
    weapon_data = NULL;
    hero_data = NULL;
    util_data = NULL;
}

void freesps(void)
{
    if (pickup_data != NULL)
        free(pickup_data);
    if (enemy_data != NULL)
        free(enemy_data);
    if (effect_data != NULL)
        free(effect_data);
    if (weapon_data != NULL)
        free(weapon_data);
    if (hero_data != NULL)
        free(hero_data);
    if (util_data != NULL)
        free(util_data);
    initsps();
}

void gcat(char far *s)
{
    strcpy(filename, game_name);
    strcat(filename, s);
}

void save_game(void)
{
    FILE *f;
    int i;
    char name[82];

    if (playmac != 0)
        game.difficulty = savdie;
    strcpy(name, game_name);
    strcat(name, ".GAM");
    f = fopen(name, "rb+");
    fwrite(&game, 0x11C, 1, f);
    for (i = 0; i <= game.game_num - 1; i++)
        fwrite(&game_level[i], 0x48, 1, f);
    fclose(f);
}

void load_game(void)
{
    FILE *f;
    int i;
    int j;
    int tab[20];
    char name[82];

    strcpy(name, game_name);
    strcat(name, ".GAM");
    f = fopen(name, "rb");
    fread(&game, 0x11C, 1, f);
    for (i = 0; i <= game.game_num - 1; i++)
        fread(&game_level[i], 0x48, 1, f);
    fclose(f);
    if (game.joy_type == 2)
    {
        leftx = (game.calcx - game.calx[0]) / 2;
        rightx = (game.calx[1] - game.calcx) / 2;
        upy = (game.calcy - game.caly[0]) / 2;
        downy = (game.caly[1] - game.calcy) / 2;
        j_centx = game.calcx;
        j_centy = game.calcy;
    }
    if (playmac != 0)
    {
        savdie = game.difficulty;
        game.difficulty = 1;
    }
    switch (game.difficulty)
    {
    case 0:
        maxeng = 0x14;
        maxlives = 4;
        break;
    case 1:
        maxeng = 0xA;
        maxlives = 3;
        break;
    case 2:
        maxeng = 5;
        maxlives = 3;
        break;
    }
    for (i = 0; i <= 39; i++)
    {
        enemyat[i].f0 = -1;
        wepat[i].f0 = -1;
        effectat[i].f0 = -1;
        pickupat[i].f0 = -1;
    }
    gcat(".DEF");
    lib_find(filename);
    lib_read(&effect_numdef, 2L);
    lib_read(&weapon_numdef, 2L);
    lib_read(&enemy_numdef, 2L);
    lib_read(&pickup_numdef, 2L);
    lib_read(&hero_numdef, 2L);
    lib_read(&util_numdef, 2L);
    for (i = 0; i <= effect_numdef - 1; i++)
        lib_read(&effectat[i], 10L);
    for (i = 0; i <= weapon_numdef - 1; i++)
        lib_read(&wepat[i], 28L);
    for (i = 0; i <= enemy_numdef - 1; i++)
        lib_read(&enemyat[i], 50L);
    for (i = 0; i <= pickup_numdef - 1; i++)
        lib_read(&pickupat[i], 24L);
    for (i = 0; i <= hero_numdef - 1; i++)
        lib_read(&heroat[i], 34L);
    for (i = 0; i <= util_numdef - 1; i++)
        lib_read(&utilat[i], 16L);
    tab[0] = 0;
    tab[1] = 2;
    tab[2] = 0x20;
    tab[3] = 0x0D;
    tab[4] = 0x0B;
    tab[5] = 0x0D;
    tab[6] = 7;
    tab[7] = 8;
    tab[8] = 9;
    if (game.blaster_on != 0)
    {
        StartWorx();
        force_config();
    }
    if (game.music_on != 0)
    {
        init_card();
        for (j = 0; j <= 8; j++)
        {
            current_vol[j] = 0;
            save_vol[j] = 0;
            sb_program_change(op_tab[j], j, tab[j]);
        }
    }
}

int readlib(char far *name)
{
    int i;

    if (!lib_find(name))
        return 0;
    lib_read(&librec_numdef, 2L);
    for (i = 0; i <= librec_numdef - 1; i++)
        lib_read(&libhead[i], 32L);
    return -1;
}

void compdata(char far *p)
{
    int i;

    for (i = 0; i <= 39; i++)
    {
        if (p[1] != -1)
        {
            sp_ptr = p;
            read_spdat(i);
        }
        p += 90;
    }
}

void complis(void)
{
    int total;
    int j;
    int i;

    freesps();
    total = 0;
    gcat(HEROLIB);
    strcpy(compon, ".SHE");
    if (!readlib(filename))
        goto next_hero;
    i = 0;
    for (j = 0; j <= 39; j++)
        sp_info_hero[j][1] = -1;
    for (j = 1; j <= 9; j++)
    {
        total += libhead[i].size;
        sp_info_hero[i][1] = 1;
        i++;
    }
    if (total != 0)
    {
        hero_data = malloc(total);
        hero_data_seg = FP_SEG(hero_data);
        hero_data_off = FP_OFF(hero_data);
        spriteptr = hero_data;
        compdata(sp_info_hero);
    }
next_hero:
    total = 0;
    gcat(BADLIB);
    strcpy(compon, ".SBA");
    if (!readlib(filename))
        goto next_enemy;
    for (j = 0; j <= 39; j++)
        if (sp_info_enemy[j][1] != -1)
            total += libhead[j].size;
    if (total != 0)
    {
        enemy_data = malloc(total);
        enemy_data_seg = FP_SEG(enemy_data);
        enemy_data_off = FP_OFF(enemy_data);
        if (enemy_data == NULL)
        {
            putchar(7);
            exit(0);
            return;
        }
        spriteptr = enemy_data;
        compdata(sp_info_enemy);
        enemy_data_seg = FP_SEG(enemy_data);
        enemy_data_off = FP_OFF(enemy_data);
    }
next_enemy:
    total = 0;
    gcat(PICKUPLIB);
    strcpy(compon, ".SPI");
    if (!readlib(filename))
        goto next_pickup;
    for (j = 0; j <= 39; j++)
        if (sp_info_pickup[j][1] != -1)
            total += libhead[j].size;
    if (total != 0)
    {
        pickup_data = malloc(total);
        pickup_data_seg = FP_SEG(pickup_data);
        pickup_data_off = FP_OFF(pickup_data);
        if (pickup_data == NULL)
        {
            putchar(7);
            exit(0);
            return;
        }
        spriteptr = pickup_data;
        compdata(sp_info_pickup);
    }
next_pickup:
    total = 0;
    gcat(EFLIB);
    strcpy(compon, ".SEF");
    if (!readlib(filename))
        goto next_effect;
    for (j = 0; j <= 39; j++)
        if (sp_info_effect[j][1] != -1)
            total += libhead[j].size;
    if (total != 0)
    {
        effect_data = malloc(total);
        effect_data_seg = FP_SEG(effect_data);
        effect_data_off = FP_OFF(effect_data);
        if (effect_data == NULL)
        {
            putchar(7);
            exit(0);
            return;
        }
        spriteptr = effect_data;
        compdata(sp_info_effect);
    }
next_effect:
    total = 0;
    gcat(WEPLIB);
    strcpy(compon, ".SWE");
    if (!readlib(filename))
        goto next_weapon;
    for (j = 0; j <= 39; j++)
        if (sp_info_weapon[j][1] != -1)
            total += libhead[j].size;
    if (total != 0)
    {
        weapon_data = malloc(total);
        weapon_data_seg = FP_SEG(weapon_data);
        weapon_data_off = FP_OFF(weapon_data);
        if (weapon_data == NULL)
        {
            putchar(7);
            exit(0);
            return;
        }
        spriteptr = weapon_data;
        compdata(sp_info_weapon);
    }
next_weapon:
    total = 0;
    gcat(UTIL);
    strcpy(compon, ".SSO");
    if (!readlib(filename))
        goto next_util;
    for (j = 0; j <= 39; j++)
        if (sp_info_util[j][1] != -1)
            total += libhead[j].size;
    if (total != 0)
    {
        util_data = malloc(total);
        util_data_seg = FP_SEG(util_data);
        util_data_off = FP_OFF(util_data);
        if (util_data == NULL)
        {
            putchar(7);
            exit(0);
            return;
        }
        spriteptr = util_data;
        compdata(sp_info_util);
    }
next_util:;
}

void load_world(int idx)
{
    int i;

    strcpy(filename, game_name);
    strcat(filename, ".");
    itoa(idx, numstr, 10);
    strcat(filename, numstr);
    strcat(filename, "W");
    lib_find(filename);
    lib_read(&num_index_weapon, 2L);
    lib_read(&num_index_pickup, 2L);
    lib_read(&num_index_effect, 2L);
    lib_read(&num_index_enemy, 2L);
    lib_read(&num_index_block, 2L);
    lib_read(&num_index_util, 2L);
    for (i = 0; i <= num_index_weapon - 1; i++)
    {
        lib_read(&weapon[i], 56L);
        weapon[i].f12 = 0;
    }
    for (i = 0; i <= num_index_pickup - 1; i++)
    {
        lib_read(&pickup[i], 56L);
        pickup[i].f12 = 0;
    }
    for (i = 0; i <= num_index_effect - 1; i++)
    {
        lib_read(&effect[i], 56L);
        effect[i].f12 = 0;
    }
    for (i = 0; i <= num_index_enemy - 1; i++)
    {
        lib_read(&enemy[i], 56L);
        enemy[i].f12 = 0;
        enemy[i].f22 = enemy[i].f26;
        enemy[i].f24 = enemy[i].f28;
    }
    for (i = 0; i <= num_index_block - 1; i++)
        lib_read(&wblock[i], 58L);
    for (i = 0; i <= num_index_util - 1; i++)
    {
        lib_read(&util[i], 56L);
        util[i].f12 = 0;
        util[i].f18 = 0;
        util[i].f13 = 0;
    }
    for (i = 0; i <= 39; i++)
    {
        lib_read(&sp_info_hero[i], 90L);
        lib_read(&sp_info_weapon[i], 90L);
        lib_read(&sp_info_pickup[i], 90L);
        lib_read(&sp_info_effect[i], 90L);
        lib_read(&sp_info_enemy[i], 90L);
        lib_read(&sp_info_util[i], 90L);
    }
    num_index_hero = 1;
    lib_read(&hero, 56L);
    hero.f_c = 0;
}

void draw_sc(char far *src, int count)
{
    asm push ds
    asm cld
    asm lds si, src
    asm mov ax, 0xA000
    asm mov es, ax
    asm xor di, di
    asm mov cx, count
    asm mov dx, 0x3DA
wait1:
    asm in al, dx
    asm test al, 8
    asm jne wait1
wait2:
    asm in al, dx
    asm test al, 8
    asm je wait2
    asm rep movsw
    asm pop ds
}

void draw_bk(char far *src, char far *dst)
{
    asm push ds
    asm les di, dst
    asm lds si, src
    asm mov cx, 0x7080
    asm rep movsw
    asm pop ds
}

void load_level(void)
{
    int i;
    char name[16];

retry:
    strcpy(name, MK_FP(_DS, curlev * 72 + LEVOFF(58)));
    strcat(name, ".PAL");
    lib_find(name);
    lib_read(pal1, 0x300L);
    blks = *(int near *)(curlev * 72 + LEVOFF(56));
    gcat(PICLIB);
    lib_find(filename);
    lib_read(&librec_numdef, 2L);
    for (i = 0; i <= librec_numdef - 1; i++)
        lib_read(&libhead[i], 32L);
    strcpy(numstr, libhead[blks].name);
    strcat(numstr, ".PCX");
    loadpic(numstr, 0);
    decomp(0, picbuf);
    if (finlev != 0)
    {
        decomp(0, picbuf);
        reload = 1;
    }
    free(picbufs[0]);
    blks = *(int near *)(curlev * 72 + LEVOFF(68));
    gcat(BLOCKLIB);
    strcpy(compon, ".SBL");
    lib_find(filename);
    lib_read(&librec_numdef, 2L);
    for (i = 0; i <= librec_numdef - 1; i++)
        lib_read(&libhead[i], 32L);
    strcpy(numstr, libhead[blks].name);
    strcat(numstr, compon);
    getblk(numstr);
    strcpy(name, game_name);
    strcat(name, ".");
    itoa(curlev, numstr, 10);
    strcat(name, numstr);
    strcat(name, "M");
    widmap = *(int near *)(curlev * 72 + LEVOFF(52));
    depmap = *(int near *)(curlev * 72 + LEVOFF(54));
    strcpy(mapfile, name);
    getmap(name, 0);
    load_world(curlev);
    if (reload != 0)
        drawpanel();
    complis();
    firstgo = 1;
    play_game();
    freesps();
    free(map_data_block);
    free(smap);
    if (playmac != 0)
        goto no_retry;
    if (hitdoor != 0)
        goto retry;
no_retry:
    halt_voice();
}

void putscore(void)
{
    char far *dst;
    char far *src;
    int i;
    int x;
    int y;

    ltoa(game.score, scorestr, 10);
    src = scorestr;
    dst = scoretmp;
    asm cld
    asm push ds
    asm les di, dst
    asm lds si, src
    asm push si
    asm mov cx, 0
lenloop:
    asm mov al, [si]
    asm cmp al, 0
    asm je lendone
    asm inc si
    asm inc cx
    asm jmp lenloop
lendone:
    asm pop si
    asm push cx
    asm mov dx, 6
    asm sub dx, cx
    asm mov cx, dx
    asm mov al, 0x30
    asm rep stosb
    asm pop cx
    asm rep movsb
    asm pop ds
    x = 0x84;
    y = 0xBB;
    for (i = 1; i <= 6; i++)
    {
        plotsprite(x, y, 9, 7, numptr[dst[0]], 1, 0, 0);
        x += 11;
        dst++;
    }
}

void putlives(void)
{
    int x;
    int y;
    int i;
    char far *sp;
    char buf[416];

    for (i = 0; i <= 0x19D; i++)
        buf[i] = 0x5A;
    x = 12;
    y = 0xAD;
    for (i = 1; i <= 4; i++)
    {
        if (i <= game.f58)
            sp = skhead;
        else
            sp = buf;
        plotsprite(x, y, 23, 18, sp, 1, 0, 0);
        x += 24;
    }
}

void putenergy(void)
{
    int x;
    int y;
    int n;

    n = game.f5a;
    x = 0x7D;
    y = 0xAA;
    asm les di, strip
    asm mov bx, di
    asm mov cx, 0x28
    asm mov ax, 0x5A5A
    asm rep stosw
    asm mov di, bx
    asm mov bx, n
    asm cmp bx, 10
    asm jle noclamp
    asm mov bx, 10
noclamp:
    asm cmp bx, 0
    asm je done
    asm mov ax, 0x404
fill:
    asm mov cx, 4
    asm rep stosw
    asm inc al
    asm inc ah
    asm dec bx
    asm jne fill
done:
    asm push ds
    asm mov ax, 0xA000
    asm mov es, ax
    asm mov ax, 0x140
    asm mul y
    asm add ax, x
    asm mov di, ax
    asm lds si, strip
    asm mov bx, si
    asm mov ah, 9
rowloop:
    asm mov cx, 0x28
    asm mov si, bx
    asm rep movsw
    asm add di, 0xF0
    asm dec ah
    asm jne rowloop
    asm pop ds
}

void makebeep(void)
{
    char reg;
    char lo;
    char hi;

    if (game.blaster_on == 0)
        return;
    reg = 0xB4;
    SndOutput(reg, 0);
    reg = 4;
    asm mov ax, sfreqs
    asm cmp ax, 0
    asm je skip
    asm mov lo, al
    asm mov hi, ah
    asm add reg, -96
    SndOutput(reg, lo);
    asm add reg, 16
    SndOutput(reg, hi);
skip:;
}

void puticon(void)
{
    int x;
    int y;
    int k;
    int len;
    char num[10];

    itoa(ampic, num, 10);
    len = strlen(num);
    x = (bubwid - len * 9) / 2;
    x += effect[bubnum].f26 + 0x20;
    x = (x - mapx) % 0x100;
    sp_pic_attr = &pickupat[wpic];
    sp_plot = &sp_info_pickup[sp_pic_attr->f0];
    totb = sp_plot->f6;
    spwid = sp_plot->f4;
    spdep = sp_plot->f5;
    y = (bubdep - (spdep + 10)) / 2;
    y += effect[bubnum].f28;
    for (k = 0; k <= len - 1; k++)
    {
        num[k] -= 48;
        plotsprite(x, y, 9, 7, numerals[num[k]], 0, 1, 90);
        x += 9;
    }
    if (tdif(genclock) >= sp_pic_attr->f6)
    {
        icon_idx++;
        if (sp_plot->f2 <= icon_idx)
            icon_idx = 0;
        genclock = ticker;
    }
    splot.w.seg = FP_SEG(pickup_data);
    _AX = icon_idx * totb;
    _DX = sp_plot->f8;
    _DX += _AX;
    splot.w.off = _DX;
    x = (bubwid - spwid) / 2;
    x += effect[bubnum].f26 + 0x20;
    x = (x - mapx) % 0x100;
    plotsprite(x, y + 10, spwid, spdep, splot.p, 0, 1, 0);
}

void putammo(int flag)
{
    int x;
    int y;
    int k;
    char num[10];

    if (flag != 0)
    {
        x = 0x122;
        itoa(game.f5c, num, 10);
    }
    else
    {
        x = 0xF0;
        itoa(game.f5e, num, 10);
    }
    y = 0xB3;
    if (num[1] == 0)
    {
        num[1] = num[0];
        num[0] = 0x30;
        num[2] = 0;
    }
    for (k = 0; k <= 1; k++)
    {
        num[k] -= 48;
        plotsprite(x, y, 9, 7, numerals[num[k]], 1, 0, 0);
        x += 10;
    }
}

void process_voice(int v)
{
    int playing;

    if (game.blaster_on == 0 && game.beeper_on == 0)
        return;
    if (game.blaster_on != 0)
        playing = is_playing();
    else
        playing = is_adbeep;
    if (playing != 0)
    {
        if (last_voice == -1)
            halt_voice();
        else
        {
            if (v == 2 && last_voice != 0)
                return;
            halt_voice();
        }
    }
    if (game.beeper_on != 0)
    {
        sms->f0 = 2;
        sms->f8 = smvoice[v].ptr;
wait_intimer:
        asm mov ax, intimer
        asm cmp ax, 0
        asm jne wait_intimer
        is_adbeep = 1;
    }
    else
        PlayVOC(smvoice[v].ptr);
    last_voice = v;
}

void proc_util(void)
{
    topy = uty + utofy;
    onplat = 1;
    if (acti == 1 && manrow == 3)
    {
        if (util[wutil].f18 == 0)
            util[wutil].f18 = 1;
    }
    else if (acti != 1 && acti != 0)
    {
        if (util[wutil].f18 == 0)
            util[wutil].f18 = 1;
    }
    if (utype == 1)
    {
        if (infli == 0)
        {
            reshurt();
            infli = 1;
            process_voice(1);
            hero.f12 = 1;
            hero.f34 = 0;
            hero.f2a = 2;
            hero.f32 = 6;
            hero.f2b = 0xff;
        }
    }
    else
    {
        reshurt();
        infli = 0;
    }
}

int proc_right(int *p)
{
    if (*p == 0)
        return 1;
    adx = hero.f1a + *p;
    topy = mapcolis(adx + 25, hero.f1c + 2, 1, skundep - 4);
    if (topy != 0 && (ptype & 32) == 0)
        topy = 0;
    if (topy == 0)
    {
        if (*p > 0)
        {
            if (wutil != -1 && upush != 0 && onplat == 0)
            {
                checkx = util[wutil].f26;
                checky = util[wutil].f28;
                checkwid = uwid;
                checkdep = udep;
                mx = skunwid + hero.f1a - 2;
                my = hero.f1c + 2;
                mwid = 2;
                mdep = skundep - 2;
                gencolis();
                if (hitq != 0)
                {
                    checkx += *p;
                    checkx += uwid;
                    topy = mapcolis(checkx, checky, 1, udep - 2);
                    if (topy != 0)
                    {
                        adx = topx - (uwid - 2);
                        util[wutil].f26 = adx;
                    }
                    else
                        util[wutil].f26 += *p;
                }
            }
            hero.f1a += *p;
            if (skunwid + hero.f1a - 1 > maxmanx)
                hero.f1a = maxmanx - (skunwid - 1);
            sx = (hero.f1a - mapx) % 256;
            if (sx >= 100)
            {
                mapx += *p;
                if (mapx > maxmapx)
                    mapx = maxmapx;
                else
                    parax++;
            }
        }
        return 1;
    }
    else
    {
        infli = 0;
        if (manrow != 6)
            reset_frame();
        if (*p >= 12 && manrow != 6 && jumping == 0 && falling == 0)
        {
            process_voice(3);
            manrow = 6;
            reshurt();
            adscr = 0;
            picsw = 1;
            picam = 0;
            picnum = 0;
            frate = 14;
            hero.f1e = 0;
        }
        adx = topx - (skunwid - 3);
        difx = abs(adx - hero.f1a);
        if (hero.f1a != adx)
        {
            hero.f1a = adx;
            if (skunwid + hero.f1a - 1 > maxmanx)
            {
                reshurt();
                hero.f1a = maxmanx - (skunwid - 1);
            }
            sx = (hero.f1a - mapx) % 256;
            if (sx >= 100)
            {
                mapx += difx;
                if (mapx > maxmapx)
                    mapx = maxmapx;
                else
                    parax++;
            }
        }
        *p = 0;
        return 0;
    }
}

int proc_left(int *p)
{
    adx = hero.f1a - *p;
    topy = mapcolis(adx + 3, hero.f1c + 2, 1, skundep - 4);
    if (topy != 0 && (ptype & 32) == 0)
        topy = 0;
    if (topy == 0)
    {
        if (wutil != -1 && upush != 0 && onplat == 0)
        {
            checkx = util[wutil].f26;
            checky = util[wutil].f28;
            checkwid = uwid;
            checkdep = udep;
            mx = hero.f1a - 2;
            my = hero.f1c + 2;
            mwid = 2;
            mdep = skundep - 2;
            gencolis();
            if (hitq != 0)
            {
                topy = mapcolis(checkx - *p, checky, 1, udep - 2);
                if (topy != 0)
                {
                    adx = topx + 32;
                    util[wutil].f26 = adx;
                    if (util[wutil].f26 < 0)
                        util[wutil].f26 = 0;
                }
                else
                    util[wutil].f26 -= *p;
            }
        }
        hero.f1a -= *p;
        if (hero.f1a <= 0)
        {
            hero.f1a = 0;
            reshurt();
        }
        sx = (hero.f1a - mapx) % 256;
        if (sx <= 100)
        {
            mapx -= *p;
            if (mapx <= 0)
                mapx = 0;
            else if (*p > 0)
                parax--;
            if (parax < 0)
                parax = 0;
        }
        return 1;
    }
    else
    {
        infli = 0;
        if (manrow != 6)
            reset_frame();
        if (*p >= 12 && manrow != 6 && jumping == 0 && falling == 0)
        {
            process_voice(3);
            reshurt();
            manrow = 6;
            frate = 14;
            adscr = 0;
            picsw = 1;
            picnum = 0;
            picam = 0;
            hero.f1e = 0;
        }
        adx = topx + 29;
        difx = abs(adx - hero.f1a);
        if (hero.f1a != adx)
        {
            hero.f1a = adx;
            if (hero.f1a < 0)
                hero.f1a = 0;
            sx = (hero.f1a - mapx) % 256;
            if (sx <= 100)
            {
                mapx -= difx;
                if (mapx <= 0)
                    mapx = 0;
                else
                    parax--;
                if (parax < 0)
                    parax = 0;
            }
        }
        *p = 0;
        return 0;
    }
}

void getadjust(void)
{
    int adj;

    if (falling != 0 || jumping != 0)
    {
        if (hitright != 0)
        {
            if (velmanx < 4)
                adj = 4;
            else
                adj = 2;
            mdir = 0;
            lkey = 1;
            proc_right(&adj);
        }
        if (hitleft != 0)
        {
            if (velmanx < 4)
                adj = 4;
            else
                adj = 2;
            mdir = 1;
            lkey = 2;
            proc_left(&adj);
        }
    }
}

void proc_bounce(void)
{
    if ((ptype & 0x80) != 0)
    {
        if (bouncing == 0)
        {
            bouncing = 1;
            savbad = baddr;
            b_picx = topx;
            b_picy = topy;
            addrblock = *(int far *)baddr;
            asm mov ax, es:[bx+2]
            asm mov b_pic, ah
            asm cmp ah, 0
            asm je bskip
            asm mov dl, al
            asm mov al, ah
            asm mov cl, 4
            asm ror al, cl
            asm and al, 0x0f
            asm mov b_pic, al
            asm mov ch, al
            asm xchg al, ah
            asm and al, 0x0f
            asm dec al
            asm mov ah, al
            asm mov al, ch
            asm rol al, cl
            asm cmp ah, 0
            asm jne badd
            asm xor ax, ax
badd:
            asm add ah, al
            asm mov al, dl
bskip:
            asm mov bval, ax
            asm xor ax, ax
            asm mov es:[bx+2], ax
            asm sub bx, edge_row_size
            asm mov ax, es:[bx]
            asm mov oldaddrblock, ax
            asm mov ax, addrblock
            asm mov es:[bx], ax
            asm mov ax, es:[bx+2]
            asm mov boldval, ax
            asm mov ax, bval
            asm test al, 8
            asm jne bclear8
            asm test al, 16
            asm je bstored
            asm sub al, 16
            asm jmp bstored
bclear8:
            asm sub al, 8
bstored:
            asm mov es:[bx+2], ax
            if (b_pic != 0)
            {
                b_pic--;
                sp_insert = pickup;
                pinsert(b_pic, topx + 12, topy - 12, &num_index_pickup);
                process_voice(6);
            }
        }
    }
}

int proc_top(void)
{
    int x;
    int y;
    int hit;

    hit = 0;
    if (mdir == 0)
    {
        x = hero.f1a + 13;
        y = hero.f1c + 2;
    }
    else
    {
        x = hero.f1a + 9;
        y = hero.f1c + 2;
    }
    topy = mapcolis(x, y, 6, 1);
    if (topy != 0 && (ptype & 32) == 0)
        topy = 0;
    if (topy != 0)
    {
        hit = 1;
        hero.f1c = topy + 10;
        infli = 0;
        reshurt();
        proc_bounce();
    }
    return hit;
}

void proc_jump(void)
{
    int x;
    int y;

    itern++;
    if (itern >= itery || jumping == 0)
    {
        jumping = 0;
        falling = 1;
        velfal = veljump;
    }
    pictrav++;
    if (pictrav > 11)
        pictrav = 11;
    if (itery - 4 >= itern)
    {
        hero.f1c -= veljump;
        veljump--;
        if (veljump < 6)
            veljump = 6;
    }
    if (mdir == 0)
    {
        x = hero.f1a + 13;
        y = hero.f1c + 2;
    }
    else
    {
        x = hero.f1a + 9;
        y = hero.f1c + 2;
    }
    topy = mapcolis(x, y, 6, 1);
    if (topy != 0 && (ptype & 32) == 0)
        topy = 0;
    if (topy != 0)
    {
        proc_bounce();
        hero.f1c = topy + 10;
        jumping = 0;
        falling = 1;
        velx = 0;
        velmanx = 0;
        return;
    }
    if (mdir == 0)
        proc_right(&velmanx);
    else
        proc_left(&velmanx);
    if (jumping == 0)
    {
        falling = 1;
        velfal = veljump;
    }
    else
    {
        manrow = 1;
        hero.f20 = 0;
    }
}

void proc_fall(void)
{
    int x;
    int y;

    hero.f20 = 1;
    manrow = 1;
    pictrav--;
    if (pictrav < 0)
        pictrav = 0;
    y = hero.f1c + velfal;
    if (mdir == 0)
        x = hero.f1a + 10;
    else
        x = hero.f1a + 7;
    topy = mapcolis(x, y + skundep, 11, 1);
    if (topy != 0 && (ptype & 16) != 0)
        topy = 0;
    if (topy != 0)
        infli = 0;
    if (infli != 0)
        return;
    if (wutil != -1 && topy == 0)
    {
        checkx = utx + utofx;
        checky = uty;
        checkwid = utwid;
        checkdep = udep;
        mx = x;
        my = hero.f1c + skundep;
        mwid = 11;
        mdep = 2;
        gencolis();
        if (hitq != 0)
            proc_util();
        else
            onplat = 0;
    }
    if (topy != 0)
    {
        if (wutil == -1)
            process_voice(2);
        hero.f1c = topy - skundep;
        falling = 0;
        reset_frame();
        manrow = 0;
        return;
    }
    if (mdir == 0)
        proc_right(&velmanx);
    else
        proc_left(&velmanx);
    hero.f1c += velfal;
    velfal++;
    if (velfal > 6)
        velfal = 6;
}

void checkteet(void)
{
    int savman;
    int off;

    if (idlesw != 0)
        return;
    savman = manrow;
    if (mdir == 0)
        off = 16;
    else
        off = 8;
    topy = mapcolis(hero.f1a + off, hero.f1c + skundep, 6, 1);
    if (topy == 0)
        teetfoot = 1;
    if (topy == 0 && wutil != -1)
    {
        checkx = utx + utofx;
        checky = uty;
        checkwid = utwid;
        checkdep = udep;
        mx = hero.f1a + off;
        my = hero.f1c + skundep;
        mwid = 6;
        mdep = 2;
        gencolis();
        if (hitq != 0)
            proc_util();
    }
    if (topy != 0)
    {
        if (mdir == 0)
            off = 4;
        else
            off = 14;
        topy = mapcolis(hero.f1a + off, hero.f1c + skundep, 6, 1);
        if (topy == 0)
            teetfoot = 2;
        if (topy == 0 && wutil != -1)
        {
            checkx = utx + utofx;
            checky = uty;
            checkwid = utwid;
            checkdep = udep;
            mx = hero.f1a + off;
            my = hero.f1c + skundep;
            mwid = 6;
            mdep = 2;
            gencolis();
            if (hitq != 0)
                proc_util();
        }
    }
    if (topy == 0)
    {
        manrow = 2;
        frate = 10;
        if (teetering == 0)
        {
            process_voice(0);
            teetering = 1;
            reset_frame();
        }
        else
            do_frame();
    }
    else
    {
        frate = 18;
        manrow = savman;
        teetering = 0;
    }
}

int swait(unsigned ticks, int esc)
{
    int result;
    long start;

    if (game.joy_type == 2)
    {
        for (;;)
        {
            getjoy();
            if (button1 == 0 && button2 == 0)
                break;
        }
    }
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
        if (game.joy_type == 2)
        {
            getjoy();
            if (button1 != 0 || button2 != 0)
            {
                for (;;)
                {
                    getjoy();
                    if (button1 == 0 && button2 == 0)
                        break;
                }
                result = 1;
                break;
            }
        }
        if (esc != 0)
        {
            if (left != 0 || right != 0 || jump != 0)
            {
                result = 1;
                break;
            }
        }
        if (jump != 0 || key == 1)
        {
            result = 1;
            break;
        }
    }
    if (key == 1)
        key = 0;
    return result;
}

void music_on(void)
{
    char i;

    save_vol[4] = 0;
    for (i = 0; i <= 8; i++)
    {
        current_vol[i] = save_vol[i];
        setvolume(op_tab[i], current_vol[i]);
    }
}

void init_lev(void)
{
    int i;
    int j;
    char buf[768];

    init_list();
    noproc = 0;
    norm = 1;
    chef_eng = 14;
    game.f5a = maxeng;
    finlev = 0;
    ishurt = 0;
    rolon = 0;
    minval = 0;
    maxval = 99;
    howdie = 0;
    infli = 0;
    hero.f0 = 1;
    hero.f_c = 0;
    if (infin_lives != 0)
        game.f58 = maxlives;
    reset_frame();
    for (i = 0; i <= 0x2FF; i++)
        buf[i] = pal1[i];
    readpal(pal1);
    fadeout(pal1, 0, 0x100);
    for (i = 0; i <= 0x2FF; i++)
        pal1[i] = buf[i];
    j = 0;
    for (i = 0; i <= 0x2FF; i++)
    {
        buf[i] = zpal[j];
        j++;
        if (j > 2)
            j = 0;
    }
    setpal(buf, 0, 0x100);
    if (reload != 0)
    {
        draw_sc(bufpage, 0x7D00);
        reload = 0;
    }
    virtx = lastpos;
    if (playmac != 0)
        virtx = 0;
    hero.f1a = LEVPOS(f2);
    hero.f1c = LEVPOS(f20);
    if (virtx == 0)
        hero.f1c = -34;
    mapx = hero.f1a - 128;
    if (mapx > maxmapx)
        mapx = maxmapx;
    if (mapx < 0)
        mapx = 0;
    parax = mapx;
    ticker = 0;
    num0 = 0;
    num1 = 0;
    velmus = 0;
    hero.f2 = 0;
    vel = 0;
    frate = 18;
    jumping = 0;
    falling = 0;
    bouncing = 0;
    allowjump = 0;
    teetering = 0;
    manrow = 0;
    hitdoor = 0;
    picsw = 0;
    fi1 = 0;
    fi2 = 0;
    idleclock = 0;
    idlesw = 0;
    bouncing = 0;
    hurt = 0;
    hurtsw = 0;
    minx = 4;
    maxx = 0x118 - minx;
    hero.f2 = 0;
    velad = 2;
    sp_world = (struct sprite far *)&hero;
    sp_hero_attr = (int far *)MK_FP(_DS, sp_world->f14 * 34 + 0x7EFE);
    sp_plot = (struct spplot far *)MK_FP(_DS, *sp_hero_attr * 90 + sp_world->f30 * 10 + 0x7072);
    skundep = sp_plot->f5;
    skunwid = sp_plot->f4;
    killman = 0;
    specam = 0;
    game.f5c = 0;
    game.f5e = 0;
    strcpy(mystr, "");
    myp = mystr;
    mylen = 0;
    efin = 0;
    if (game.music_on != 0 && snd == 0)
    {
        music_on();
        for (lp = 0; lp <= 4; lp++)
        {
            smu[lp].f0 = 2;
            smu[lp].f_c = 0;
        }
        process_channels();
        snd = 1;
    }
    velfal = 6;
    veljump = 8;
    itern = 0;
    itery = 0;
    pictrav = 0;
    vely = 2;
    velx = 0;
    velmanx = 0;
    lkey = 0;
    am = 1;
    slody = 0;
    dkey = 0;
    wutil = -1;
    bubsw = 0;
    wdoor = 0;
    trigdoor = 0;
    fire1 = 0;
    onplat = 0;
    xmov = 0;
    ymov = 0;
    mdir = 0;
    holdit = 1;
    drawmap();
    if (playmac == 3)
    {
        strcpy(messages[1], "A PREVIEW OF");
        strcpy(messages[2], levnames[curlev]);
        showmess(2, 0);
    }
    else if (firstgo != 0)
    {
        strcpy(messages[1], levnames[curlev]);
        showmess(1, 0);
    }
    else
    {
        switch (game.f58)
        {
        case 1:
            strcpy(messages[1], "THIS IS");
            strcpy(messages[2], "YOUR LAST");
            strcpy(messages[3], "CHANCE TO");
            strcpy(messages[4], "MAKE HISTORY");
            firstgo = 4;
            break;
        case 2:
            strcpy(messages[1], "HANG");
            strcpy(messages[2], "IN THERE!");
            firstgo = 2;
            break;
        case 3:
            strcpy(messages[1], "COME ON");
            strcpy(messages[2], "YOU ARE OUR");
            strcpy(messages[3], "ONLY HOPE!");
            firstgo = 3;
            break;
        case 4:
            strcpy(messages[1], "YOU HAVE");
            strcpy(messages[2], "COME A LONG");
            strcpy(messages[3], "WAY.");
            strcpy(messages[4], "GO GET THEM!");
            firstgo = 4;
            break;
        }
        showmess(firstgo, 0);
    }
    firstgo = 0;
    putlives();
    putenergy();
    putammo(1);
    putammo(0);
    putscore();
    fadein(0, 0x100);
    setpal(pal1, 0, 0x100);
    swait(500, 1);
    while (intimer)
        ;
    holdit = 0;
}

void play_game(void)
{
    int dstate;
    int dcount;
    int doorpic;
    int freq;
    int finalf;
    long tick0;

    specam = 0;
    oscore = game.score;
    game.f58 = maxlives;
    game.f5c = 0;
    game.f5e = 0;
    game.f5a = maxeng;
    lastpos = 0;
    finlev = 0;
    init_lev();
    if (playmac == 3)
        playmac = 1;
    if (recmac != 0)
    {
        putchar(7);
        recmac = 1;
        macptr = malloc(0xFA0);
        macp = macptr;
        maclen = 4;
        itercom = 1;
        insmac(macp, 0);
    }
    for (;;)
    {
        drawmap();
        if (ishurt != 0 && hurtdir == 3)
        {
            if (picsw != 3)
            {
                if (picsw == 1)
                {
                    adscr += 80;
                    mapx++;
                    parax++;
                    if (mapx > maxmapx)
                        mapx = maxmapx;
                    pictrav--;
                    if (pictrav < 0)
                        pictrav = 0;
                    picnum++;
                    if (picnum > 2)
                    {
                        picam++;
                        picnum = 0;
                        picsw = 2;
                    }
                }
                else
                {
                    adscr -= 80;
                    mapx--;
                    parax--;
                    if (mapx < 0)
                        mapx = 0;
                    if (parax < 0)
                        parax = 0;
                    pictrav++;
                    if (pictrav > 11)
                        pictrav = 11;
                    picnum++;
                    if (picnum > 2)
                    {
                        picam++;
                        picnum = 0;
                        picsw = 1;
                    }
                }
                setpg(adscr);
                if (picam >= 12)
                {
                    adscr = 0;
                    setpg(adscr);
                    picsw = 3;
                }
            }
            if (tickvel == 0)
            {
                hero.f1c -= 14;
                hurtvel--;
                if (hurtvel <= 0)
                    tickvel = 1;
            }
            else
            {
                hero.f1c += 12;
                if (hero.f1c >= m_origy)
                {
                    hero.f_c = 0;
                    hero.f0 = 1;
                    process_voice(3);
                    tickvel = ticker;
                    for (;;)
                    {
                        drawmap();
                        if (tdif(tickvel) >= 200)
                            break;
                    }
                    reshurt();
                    ishurt = 0;
                    hero.f1c = m_origy;
                    pictrav = m_pictrav;
                }
            }
        }
        if (trigdoor != 0)
        {
            noproc = 1;
            reshurt();
            infli = 0;
            teetering = 0;
            util[wdoor].f18 = 0;
            while (jumping != 0 || falling != 0)
            {
                drawmap();
                if (jumping != 0)
                    proc_jump();
                if (falling != 0)
                {
                    jumping = 0;
                    proc_fall();
                }
            }
            if (hero.f0 != 0)
            {
                if (util[wdoor].f38 == 1)
                {
                    hero.f1a = uwid + util[wdoor].f26 + 2;
                    mdir = 1;
                }
                else
                {
                    hero.f1a = util[wdoor].f26 - (skunwid + 2);
                    mdir = 0;
                }
                manrow = 0;
                reset_frame();
                bubsw = 1;
                icon_idx = 0;
                bubnum = getslot();
                sp_world = &effect[bubnum];
                sp_world->active = 0;
                sp_world->f14 = 3;
                sp_world->f2 = 0;
                sp_world->f32 = 0;
                sp_world->f30 = 0;
                sp_world->f12 = 0;
                sp_world->f28 = util[wdoor].f28 - 28;
                sp_world->f26 = util[wdoor].f26 + (uwid - 20) / 2;
                bubwid = 20;
                bubdep = 28;
                dazeclock = ticker;
                genclock = ticker;
                doorpic = 0;
                if (pictype == 3 && game.f5e >= ampic)
                    doorpic = 1;
                if (pictype == 4 && specam >= ampic)
                    doorpic = 2;
                if (doorpic != 0)
                {
                    util[wdoor].f18 = 0;
                    util[wdoor].f13 = 1;
                    dazeclock = ticker;
                }
                else
                    util[wdoor].f18 = 1;
                for (;;)
                {
                    drawmap();
                    if (doorpic != 0)
                    {
                        freq = 800;
                        for (lp = 1; lp <= 8; lp++)
                        {
                            sfreqs = freq;
                            confreq();
                            makebeep();
                            swait(4, 0);
                            freq += 60;
                        }
                        ampic--;
                        if (doorpic == 1)
                        {
                            game.f5e--;
                            putammo(0);
                        }
                        else
                            specam--;
                        sfreqs = 0;
                        makebeep();
                        if (ampic == 0)
                            break;
                    }
                    if (doorpic == 0 && tdif(dazeclock) >= 300)
                        break;
                }
                util[wdoor].f18 = 0;
                util[wdoor].f2 = 0;
                effect[bubnum].active = 0;
            }
            bubsw = 0;
            trigdoor = 0;
            noproc = 0;
        }
        if (hero.f0 == 0 && rolon != 0)
        {
            rolon = 0;
            sfreqs = 0;
            makebeep();
        }
        if (hero.f0 != 0 && key >= 16 && key <= 50 && key != 29)
        {
            fkey = key;
            if (fkey == 28)
            {
                *myp = 0;
                if (strcmp(mystr, "SLING") == 0)
                {
                    if (infin_ammo != 0)
                        infin_ammo = 0;
                    else
                        infin_ammo = 1;
                    if (infin_ammo != 0)
                        putchar(7);
                }
                if (strcmp(mystr, "CHEESE") == 0)
                {
                    if (infin_energy != 0)
                        infin_energy = 0;
                    else
                        infin_energy = 1;
                    if (infin_energy != 0)
                        putchar(7);
                }
                if (strcmp(mystr, "TOGA") == 0)
                {
                    if (infin_lives != 0)
                        infin_lives = 0;
                    else
                        infin_lives = 1;
                    if (infin_lives != 0)
                        putchar(7);
                }
                strcpy(mystr, "");
                myp = mystr;
                mylen = 0;
            }
            else
            {
                *myp = tablerow[fkey];
                if (tablerow[fkey] != 0)
                    key = 0;
                myp++;
                mylen++;
                if (mylen > 20)
                {
                    mylen = 0;
                    strcpy(mystr, "");
                    myp = mystr;
                }
            }
        }
        if ((key == 1 && hero.f0 != 0 && finlev == 0) || playmac == 2)
        {
            halt_voice();
            if (recmac != 0)
                save_mac();
            if (playmac == 0)
                strcpy(messages[1], "PLEASE WAIT");
            else
                strcpy(messages[1], ".END OF DEMO.");
            showmess(1, 0);
            music_off(1);
            finlev = 0;
            hitdoor = 0;
            if (playmac != 0)
                strcpy(transtr, "R ");
            else if (transtr[0] == 0)
                strcpy(transtr, "0 ");
            goto endgame;
        }
        if (hero.f0 == 0 || finlev != 0)
        {
            if (finlev == 0)
            {
                killman = 1;
                manrow = 4;
                norm = 0;
                reset_frame();
                dcount = 4;
                dstate = 1;
                process_voice(7);
                tick0 = ticker;
                for (;;)
                {
                    drawmap();
                    if (hero.f1c > 156 && dstate != 1)
                        break;
                    if (tdif(tick0) >= 8)
                    {
                        switch (dstate)
                        {
                        case 1:
                            hero.f1c -= dcount;
                            dcount += 2;
                            if (hero.f1c <= 60)
                            {
                                dcount = 4;
                                dstate = 2;
                            }
                            break;
                        case 2:
                            killman++;
                            if (killman > 8)
                                dstate = 3;
                            break;
                        case 3:
                            hero.f1c += dcount;
                            dcount++;
                            break;
                        }
                        tick0 = ticker;
                    }
                }
                swait(40, 0);
                killman = 0;
                efin = 1;
                switch (howdie)
                {
                case 1:
                    if (game.f58 > 0)
                    {
                        strcpy(messages[1], "WHAT");
                        strcpy(messages[2], "A");
                        strcpy(messages[3], "NASTY FALL!");
                        strcpy(messages[4], "TRY AGAIN.");
                        efin = 4;
                    }
                    break;
                case 2:
                    if (game.f58 > 0)
                    {
                        strcpy(messages[1], "ROMANS");
                        strcpy(messages[2], "HAVE BAD");
                        strcpy(messages[3], "!ATTITUDES!");
                        efin = 3;
                    }
                    break;
                case 3:
                    if (game.f58 > 0)
                    {
                        strcpy(messages[1], "ARE YOU");
                        strcpy(messages[2], "SUICIDAL?");
                        efin = 2;
                    }
                    break;
                case 4:
                    if (game.f58 > 0)
                    {
                        strcpy(messages[1], "SPIKES HURT");
                        strcpy(messages[2], "REAL BAD!");
                        efin = 2;
                    }
                    break;
                case 5:
                    if (game.f58 > 0)
                    {
                        strcpy(messages[1], "WATCH");
                        strcpy(messages[2], "THOSE");
                        strcpy(messages[3], "WEAPONS!");
                        efin = 3;
                    }
                    break;
                case 6:
                    if (game.f58 > 0)
                    {
                        strcpy(messages[1], "THE CHEF");
                        strcpy(messages[2], "IS STRONG!");
                        strcpy(messages[3], "USE YOUR");
                        strcpy(messages[4], "BOMBS!");
                        efin = 4;
                    }
                    break;
                }
                if (game.f58 > 0)
                {
                    showmess(efin, 0);
                    swait(600, 0);
                }
                efin = 1;
            }
            if (efin != 0)
            {
                halt_voice();
                hero.f0 = 1;
                efin = 0;
                if (finlev != 0)
                {
                    music_off(1);
                    drawsc();
                    oscore = game.score;
                    finalf = 0;
                    if (game.level == 7)
                        finalf = 1;
                    if (shareware != 0 && game.level == 2)
                        finalf = 1;
                    if (finalf != 0)
                    {
                        fadeout(pal1, 0, 0x100);
                        clrit();
                        hitdoor = 0;
                        finlev = 0;
                        strcpy(transtr, "X ");
                        strcpy(messages[1], "PLEASE WAIT");
                        showmess(1, 0);
                        fadein(0, 0x100);
                        music_off(1);
                    }
                    else
                    {
                        hitdoor = 1;
                        game.level++;
                        if (game.level == 7 && MAXLEV > 7)
                            game.level = 8;
                        if (game.level > MAXLEV)
                            game.level = 7;
                        curlev = levorder[game.level];
                        firstgo = 1;
                        lastpos = 0;
                    }
                    return;
                }
                if (game.f58 <= 0)
                {
                    halt_voice();
                    oscore = game.score;
                    strcpy(messages[1], "!GAME OVER!");
                    strcpy(messages[2], "YOU SCORED");
                    ltoa(game.score, messages[3], 10);
                    strcpy(messages[4], "POINTS.");
                    showmess(4, 0);
                    swait(600, 0);
                    drawmap();
                    finlev = 0;
                    hitdoor = 0;
                    strcpy(transtr, "Z ");
                    strcpy(messages[1], "PLEASE WAIT");
                    showmess(1, 0);
                    music_off(1);
                    hitdoor = 0;
                    return;
                }
                sx = 8;
                while (sx >= 0)
                {
                    hitq = LEVPOS_AT(sx, f2);
                    if (hitq != -1 && hero.f1a >= hitq)
                    {
                        lastpos = sx;
                        break;
                    }
                    sx--;
                }
                load_world(curlev);
                init_lev();
                getmap(mapfile, 1);
            }
        }
        if (idlesw == 0)
        {
            idleclock++;
            if (idleclock > 100)
            {
                idlesw = 1;
                savdir = hero.f1e;
                savrow = manrow;
                savidx = hero.f20;
                manrow = 5;
                frate = 38;
                hero.f1e = 0;
                reset_frame();
            }
        }
    }
endgame:;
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
        cli
        in al, 0x21
        or al, 1
        out 0x21, al
        sti
        mov al, 0x36
        out 0x43, al
        mov al, 0xff
        out 0x40, al
        mov al, 0xff
        out 0x40, al
        in al, 0x21
        and al, 0xfe
        out 0x21, al
    }
}

void gvec(void)
{
    asm {
        mov ah, 0x35
        mov al, 8
        int 0x21
        mov oldseg1, es
        mov oldoff1, bx
        mov al, 9
        int 0x21
        mov oldseg2, es
        mov oldoff2, bx
    }
}

void svec(int vec, int seg, int off)
{
    asm {
        push ds
        mov ah, 0x25
        mov al, [bp+6]
        mov dx, [bp+10]
        mov ds, [bp+8]
        int 0x21
        pop ds
    }
}

void sint(void far *handler, int vec)
{
    asm {
        push ds
        mov al, [bp+10]
        lds dx, [bp+6]
        mov ah, 0x25
        int 0x21
        pop ds
    }
}

void process_channels(void)
{
    char c1;
    char c2;
    unsigned char c3;

    asm push ds
    asm lds bx, smp
    asm mov cx, 9
loop_top:
    asm push bx
    asm push cx
    asm mov ax, [bx]
    asm cmp ax, 0
    asm jne pc_nz
    goto loop_continue;
pc_nz:
    asm cmp ax, 2
    asm jne not_two
    asm mov ax, 1
    asm mov [bx], ax
    asm jmp refill
not_two:
    asm mov ax, [bx+4]
    asm dec ax
    asm mov [bx+4], ax
    asm cmp ax, 0
    asm jg loop_continue
    asm mov al, [bx+2]
    asm add al, -80
    asm mov [bp-3], al
    SndOutput(c3, 0);
    asm add word ptr [bx+12], 6
next_note:
    asm les di, [bx+8]
    asm add di, [bx+12]
    asm mov al, es:[di]
    asm cmp al, -1
    asm jne have_note
refill:
    asm xor ax, ax
    asm mov [bx+12], ax
    asm jmp next_note
have_note:
    asm mov [bp-3], al
    asm mov [bx+2], al
    asm mov ax, es:[di+2]
    asm mov [bx+4], ax
    asm mov al, es:[di+4]
    asm mov [bp-1], al
    asm mov al, es:[di+5]
    asm mov [bp-2], al
    asm mov al, es:[di+1]
    asm cmp al, 80
    asm je loop_continue
    asm push ds
    SetFreq(c3, c1, c2, 32);
    asm pop ds
loop_continue:
    asm pop cx
    asm pop bx
    asm add bx, 14
    asm loop loop_tramp
    goto loop_done;
loop_tramp:
    goto loop_top;
loop_done:
    asm pop ds;
}

void process_adbeep(void)
{
    char tmp;
    int frq;

    asm push ds
    asm lds bx, sms
    asm mov ax, [bx]
    asm cmp ax, 2
    asm jne pa_notwo
    asm mov ax, 1
    asm mov [bx], ax
    asm jmp pa_refill
pa_notwo:
    asm mov ax, [bx+4]
    asm dec ax
    asm mov [bx+4], ax
    asm cmp ax, 0
    asm jle pa_body
    goto pa_end;
pa_body:
    asm mov al, [bx+2]
    tmp = _AL;
    asm in al, 0x61
    asm and al, 0xfc
    asm out 0x61, al
    asm add word ptr [bx+12], 6
pa_next:
    asm les di, [bx+8]
    asm add di, [bx+12]
    asm mov al, es:[di]
    asm cmp al, -1
    asm jne pa_have
    asm xor ax, ax
    asm mov is_adbeep, ax
    asm in al, 0x61
    asm and al, 0xfc
    asm out 0x61, al
    asm jmp pa_end
pa_refill:
    asm xor ax, ax
    asm mov [bx+12], ax
    asm jmp pa_next
pa_have:
    asm mov [bx+2], al
    asm mov ax, es:[di+2]
    asm mov [bx+4], ax
    asm mov ax, es:[di+4]
    frq = _AX;
    asm mov al, es:[di+1]
    asm cmp al, 80
    asm je pa_end
    asm mov al, 0xb6
    asm out 0x43, al
    _AX = frq;
    asm out 0x42, al
    asm mov al, ah
    asm out 0x42, al
    asm in al, 0x61
    asm or al, 3
    asm out 0x61, al
pa_end:
    asm pop ds
}

void int8(void)
{
    asm mov di, di
    asm mov si, si
    asm push ds
    asm push bp
    asm mov bp, seg intimer
    asm mov ds, bp
    if (intimer == 1)
        goto i8_eoi;
    asm mov word ptr intimer, 1
    asm add word ptr ticker, 1
    asm adc word ptr ticker+2, 0
    asm inc word ptr elapmov
    asm push ax
    asm push bx
    asm push cx
    asm push dx
    asm push es
    asm push ds
    asm push bp
    asm mov ax, snd
    asm cmp ax, 0
    asm je i8_nosnd
    process_channels();
i8_nosnd:
    asm mov ax, is_adbeep
    asm cmp ax, 0
    asm je i8_nobeep
    process_adbeep();
i8_nobeep:
    asm pop bp
    asm pop ds
    asm pop es
    asm pop dx
    asm pop cx
    asm pop bx
    asm pop ax
    asm mov word ptr intimer, 0
i8_eoi:
    asm push ax
    asm mov al, 0x20
    asm out 0x20, al
    asm pop ax
    asm pop bp
    asm pop ds
    asm pop di
    asm pop si
    asm sti
    asm iret
}

void setio(void)
{
    gvec();
    sint(int9, 9);
    sint(int8, 8);
    set8();
}

void resio(void)
{
    svec(8, oldseg1, oldoff1);
    restore8();
    svec(9, oldseg2, oldoff2);
}

void plot_screen(void)
{
    int count;
    int stride;

    count = *num;
    if (count == 0)
        return;
    _CX = count;
    _SI = psav;
    asm mov ax, segbuf
    asm mov es, ax
    asm push ds
    asm mov ds, sl_seg
ps_loop:
    asm push cx
    asm push si
    asm push ds
    asm mov ax, [si+26]
    asm cmp ah, 1
    asm jne ps_next
    goto ps_continue;
ps_next:
    asm cmp al, 1
    asm jne ps_normal
    asm jmp ps_white
ps_normal:
    asm mov bl, [si+13]
    asm cmp bl, 0
    asm je ps_nplain
    asm mov bx, [si+24]
    stride = _BX;
    asm jmp ps_nclip
ps_nplain:
    asm mov di, [si]
    asm mov bx, [si+2]
    asm mov ah, bh
    asm xor bh, bh
    asm mov dx, 320
    asm sub dx, bx
    asm xor ch, ch
    asm lds si, [si+6]
ps_nrow:
    asm mov cl, bl
ps_npix:
    asm lodsb
    asm cmp al, 0
    asm jne ps_nstore
    asm inc di
    asm loop ps_npix
    asm jmp ps_nrowend
ps_nstore:
    asm stosb
    asm loop ps_npix
ps_nrowend:
    asm add di, dx
    asm dec ah
    asm jne ps_nrow
    goto ps_continue;
ps_nclip:
    asm mov di, [si]
    asm mov bx, [si+2]
    asm mov ah, bh
    asm xor bh, bh
    asm mov dx, 320
    asm sub dx, bx
    asm xor ch, ch
    asm lds si, [si+6]
ps_crow:
    asm mov cl, bl
ps_cpix:
    asm lodsb
    asm cmp al, 0
    asm jne ps_cstore
    asm inc di
    asm loop ps_cpix
    asm jmp ps_crowend
ps_cstore:
    asm stosb
    asm loop ps_cpix
ps_crowend:
    asm add di, dx
    asm add si, stride
    asm dec ah
    asm jne ps_crow
    asm jmp ps_continue
ps_white:
    asm mov bl, [si+13]
    asm cmp bl, 0
    asm je ps_wplain
    asm mov bx, [si+24]
    stride = _BX;
    asm jmp ps_wclip
ps_wplain:
    asm mov di, [si]
    asm mov bx, [si+2]
    asm mov ah, bh
    asm xor bh, bh
    asm mov dx, 320
    asm sub dx, bx
    asm xor ch, ch
    asm lds si, [si+6]
ps_wrow:
    asm mov cl, bl
ps_wpix:
    asm lodsb
    asm cmp al, 0
    asm jne ps_wstore
    asm inc di
    asm loop ps_wpix
    asm jmp ps_wrowend
ps_wstore:
    asm mov al, 3
    asm stosb
    asm loop ps_wpix
ps_wrowend:
    asm add di, dx
    asm dec ah
    asm jne ps_wrow
    asm jmp ps_continue
ps_wclip:
    asm mov di, [si]
    asm mov bx, [si+2]
    asm mov ah, bh
    asm xor bh, bh
    asm mov dx, 320
    asm sub dx, bx
    asm xor ch, ch
    asm lds si, [si+6]
ps_krow:
    asm mov cl, bl
ps_kpix:
    asm lodsb
    asm cmp al, 0
    asm jne ps_kstore
    asm inc di
    asm loop ps_kpix
    asm jmp ps_krowend
ps_kstore:
    asm mov al, 3
    asm stosb
    asm loop ps_kpix
ps_krowend:
    asm add di, dx
    asm add si, stride
    asm dec ah
    asm jne ps_krow
ps_continue:
    asm pop ds
    asm pop si
    asm pop cx
    asm add si, 28
    asm loop ps_tramp
    goto ps_done;
ps_tramp:
    goto ps_loop;
ps_done:
    asm pop ds;
}

void near proc_colis(void)
{
    struct colrec far *lp1;
    struct colrec far *lp2;
    int uhit;
    int bhit;
    int chef;
    int lives;
    int eng;
    int stomp;
    int score;
    int am1;
    int am0;
    int i;
    int slot;
    int j;
    int voice;
    int kill;
    int woff;
    int aoff;

    lives = 0;
    eng = 0;
    am1 = 0;
    am0 = 0;
    score = 0;
    lp1 = l_ptr;
    lp2 = l_ptr;
    if (hero.f0 == 0 || finlev != 0 || holdit != 0 || (ishurt != 0 && hurtdir == 3))
        return;
    efin = 0;
    if (hero.f1c > 155)
    {
        game.f58--;
        if (game.f58 < 0)
            game.f58 = 0;
        putlives();
        howdie = 1;
        hero.f0 = 0;
        return;
    }
    chef = 0;
    sp_hero_attr = (int far *)MK_FP(_DS, hero.f_e * 34 + 0x7EFE);
    plis = psav;
    if (am_pickup != 0 && hero.f0 != 0)
    {
        sp_world = pickup;
        sp_pic_attr = pickupat;
        FP_OFF(lp2) = start_pickup;
        i = 1;
        for (; i <= am_pickup; i++)
        {
            checky = lp2->f22;
            checkx = lp2->f20;
            checkwid = lp2->f14;
            checkdep = lp2->f15;
            mancolis();
            if (hitq == 0)
                goto pnext;
            woff = lp2->f16;
            aoff = lp2->f18;
            FP_OFF(sp_world) = woff;
            FP_OFF(sp_pic_attr) = aoff;
            voice = sp_pic_attr->f19;
            if (voice != -1)
                process_voice(voice);
            if (sp_pic_attr->f18 == -1)
                goto nosfx;
            slot = getslot();
            effect[slot].active = 1;
            effect[slot].f14 = sp_pic_attr->f18;
            effect[slot].f26 = sp_world->f26;
            effect[slot].f28 = sp_world->f28;
            effect[slot].f2 = 0;
            effect[slot].f32 = 0;
            effect[slot].f30 = 0;
            effect[slot].f12 = 0;
            effect[slot].f38 = sp_world->f38;
            effect[slot].f52 = 0;
            effect[slot].f42 = 2;
            effect[slot].f50 = 6;
            effect[slot].f43 = 0xff;
            if (voice == -1)
            {
                voice = effectat[sp_pic_attr->f18].f8;
                if (voice != -1)
                    process_voice(voice);
            }
nosfx:
            sp_world->active = 0;
            if (sp_pic_attr->f8 > 0)
            {
                score = 1;
                game.score += sp_pic_attr->f8;
            }
            if (sp_pic_attr->f4 != 0)
            {
                finlev = 1;
                return;
            }
            switch (sp_pic_attr->f10)
            {
            case 0:
                eng = 1;
                game.f5a += sp_pic_attr->f12;
                if (game.difficulty == 0)
                    game.f5a = maxeng;
                if (game.f5a > maxeng)
                    game.f5a = maxeng;
                break;
            case 1:
                game.f58++;
                if (game.f58 > 4)
                    game.f58 = 4;
                lives = 1;
                break;
            case 2:
                am1 = 1;
                game.f5c += sp_pic_attr->f12;
                if (game.difficulty == 0)
                    game.f5c += 2;
                if (game.f5c > 99)
                    game.f5c = 99;
                break;
            case 3:
                am0 = 1;
                game.f5e += sp_pic_attr->f12;
                if (game.difficulty == 0)
                    game.f5e += 2;
                if (game.f5e > 99)
                    game.f5e = 99;
                break;
            case 4:
                specam += sp_pic_attr->f12;
                break;
            case 5:
                break;
            }
pnext:
            FP_OFF(lp2) += 28;
        }
    }
    if (am_enemy != 0)
    {
        sp_wep_attr = wepat;
        sp_world = enemy;
        sp_ene_attr = enemyat;
        w_ptr = (struct wrec far *)wblock;
        sp_hero_attr = (int far *)MK_FP(_DS, hero.f_e * 34 + 0x7EFE);
        FP_OFF(lp1) = start_enemy;
        i = 1;
        for (; i <= am_enemy; i++)
        {
            checkdep = lp1->f15;
            checky = lp1->f22;
            checkx = lp1->f20;
            checkwid = lp1->f14;
            if (am_hero_weapon != 0)
            {
                FP_OFF(lp2) = start_hero_weapon;
                j = 1;
                for (; j <= am_hero_weapon; j++)
                {
                    woff = lp2->f16;
                    aoff = lp2->f18;
                    FP_OFF(sp_world) = woff;
                    FP_OFF(sp_wep_attr) = aoff;
                    if (sp_world->active != 0 && sp_world->f18 >= 3)
                    {
                        mwid = lp2->f14;
                        mdep = lp2->f15;
                        mx = lp2->f20;
                        my = lp2->f22;
                        gencolis();
                    }
                    else
                        hitq = 0;
                    if (hitq == 0)
                        goto hnext;
                    sp_world->active = 0;
                    woff = lp1->f16;
                    aoff = lp1->f18;
                    if ((_AX = lp1->f27) != 0)
                        goto hnext;
                    FP_OFF(sp_world) = woff;
                    FP_OFF(sp_ene_attr) = aoff;
                    if (sp_ene_attr->f8 == -2)
                    {
                        if (chef == 0)
                        {
                            chef_eng--;
                            chef = 1;
                            if (chef_eng > 0)
                            {
                                kill = 0;
                                if ((_AX = sp_world->f12) == 0)
                                {
                                    enemy[1].active = 2;
                                    enemy[1].f12 = 4;
                                    enemy[2].active = 2;
                                    enemy[2].f12 = 4;
                                    enemy[3].active = 2;
                                    enemy[3].f12 = 4;
                                }
                            }
                            else
                                kill = 1;
                        }
                    }
                    else
                        kill = 1;
                    if (sp_world->active == 0)
                        goto hnext;
                    if (sp_world->active == 255)
                        goto hnext;
                    if (kill == 0)
                        goto hnext;
                    score = 1;
                    game.score += sp_ene_attr->f6;
                    voice = sp_ene_attr->f34;
                    sp_world->active = 255;
                    sp_world->f46 = 8;
                    if (sp_ene_attr->f8 == -2)
                    {
                        enemy[1].active = 255;
                        enemy[1].f46 = 8;
                        enemy[2].f46 = 8;
                        enemy[2].active = 255;
                        enemy[3].active = 255;
                        enemy[3].f46 = 8;
                    }
                    if (sp_ene_attr->f22 != -1)
                    {
                        sp_insert = enemy;
                        pinsert(sp_ene_attr->f22, sp_world->f26, sp_world->f28, &num_index_enemy);
                    }
                    if (sp_ene_attr->f20 != -1)
                    {
                        sp_insert = pickup;
                        pinsert(sp_ene_attr->f20, sp_world->f26, sp_world->f28, &num_index_pickup);
                    }
hnext:
                    FP_OFF(lp2) += 28;
                }
            }
            checkdep = lp1->f15;
            checky = lp1->f22;
            mancolis();
            bhit = 0;
            if (bouncing != 0)
            {
                mx = b_picx;
                my = b_picy - 12;
                mwid = 32;
                mdep = 24;
                gencolis();
                if (hitq != 0)
                    bhit = 1;
            }
            if (hitq == 0)
                goto enext;
            woff = lp1->f16;
            aoff = lp1->f18;
            stomp = 0;
            if ((_AX = lp1->f27) == 0)
            {
                if (falling != 0)
                {
                    mx = hero.f1a + 8;
                    my = hero.f1c + 30;
                    mdep = 4;
                    mwid = 20;
                    gencolis();
                    if (ishurt != 0)
                        hitq = 0;
                    if (hitq != 0)
                    {
                        stomp = 1;
                        manrow = 3;
                        hero.f20 = 0;
                    }
                    else
                        stomp = 0;
                }
                FP_OFF(sp_world) = woff;
                FP_OFF(sp_ene_attr) = aoff;
                if (bhit != 0)
                    stomp = 1;
                if (sp_ene_attr->f8 == -1 || sp_ene_attr->f8 == -2)
                    stomp = 0;
                if (sp_world->active == 0)
                    goto nohit;
                if (stomp == 0)
                    goto nohit;
                if (manrow == 3)
                {
                    if (jumping == 0)
                        m_orig = mdir;
                    jumping = 2;
                    velfal = 6;
                    veljump = 10;
                    itery = 10;
                    itern = 0;
                }
                sp_world->f34++;
                if (bhit != 0)
                    sp_world->f34 = sp_ene_attr->f8;
                if (sp_world->f34 >= sp_ene_attr->f8)
                {
                    score = 1;
                    game.score += sp_ene_attr->f6;
                    if (bhit != 0)
                        process_voice(8);
                    if (bhit == 0)
                    {
                        voice = sp_ene_attr->f34;
                        if (voice != -1)
                            process_voice(voice);
                        slot = getslot();
                        effect[slot].active = 1;
                        effect[slot].f14 = sp_ene_attr->f18;
                        effect[slot].f26 = sp_world->f26 + sp_ene_attr->f38;
                        effect[slot].f28 = sp_world->f28 + sp_ene_attr->f40;
                        effect[slot].f2 = 0;
                        effect[slot].f32 = 0;
                        effect[slot].f30 = 0;
                        effect[slot].f12 = 0;
                        effect[slot].f38 = sp_world->f38;
                        effect[slot].f52 = 0;
                        effect[slot].f42 = 2;
                        effect[slot].f50 = 6;
                        effect[slot].f43 = 0xff;
                        if (voice == -1)
                        {
                            voice = effectat[sp_ene_attr->f18].f8;
                            if (voice != -1)
                                process_voice(voice);
                        }
                        sp_world->active = 0;
                    }
                    else
                    {
                        sp_world->active = 255;
                        sp_world->f46 = 8;
                    }
                    if (sp_ene_attr->f22 != -1)
                    {
                        sp_insert = enemy;
                        pinsert(sp_ene_attr->f22, sp_world->f26, sp_world->f28, &num_index_enemy);
                    }
                    if (sp_ene_attr->f20 != -1)
                    {
                        sp_insert = pickup;
                        pinsert(sp_ene_attr->f20, sp_world->f26, sp_world->f28, &num_index_pickup);
                    }
                }
                else
                {
                    if ((_AX = sp_world->f12) == 0)
                    {
                        sp_world->active = 2;
                        sp_world->f12 = 4;
                    }
                }
nohit:
                if (hero.f0 == 0)
                    goto nodmg;
                if (stomp != 0)
                    goto nodmg;
                if (ishurt != 0)
                    goto nodmg;
                eng = 1;
                if (sp_ene_attr->f8 == -1)
                    game.f5a -= 2;
                else if (sp_ene_attr->f8 == -2)
                    game.f5a = 0;
                else
                    game.f5a -= sp_ene_attr->f8;
                if (game.f5a < 0)
                    game.f5a = 0;
                if (infin_energy != 0)
                    game.f5a = maxeng;
                if (game.f5a == 0)
                {
                    lives = 1;
                    game.f58--;
                    if (infin_lives == 0)
                    {
                        if (sp_ene_attr->f8 == -2)
                            howdie = 6;
                        else
                            howdie = 2;
                        hero.f0 = 0;
                    }
                }
                else
                {
                    manrow = 6;
                    reset_frame();
                    frate = 14;
                    process_voice(5);
                    hero.f0 = 2;
                    hero.f_c = 8;
                    jumping = 0;
                    ishurt = 1;
                    infli = 0;
                    hurtvel = 10;
                    origx = hero.f1a;
                    if (sp_world->f26 > hero.f1a)
                        hurtdir = 2;
                    else
                        hurtdir = 1;
                }
nodmg:;
            }
            else
            {
                if (hero.f0 != 0)
                {
                    howdie = 4;
                    hero.f0 = 0;
                    game.f5a = 0;
                    eng = 1;
                    lives = 1;
                    game.f58--;
                }
            }
enext:
            FP_OFF(lp1) += 28;
            if (hero.f0 == 0)
                break;
        }
    }
    if (am_weapon != 0 && hero.f0 != 0)
    {
        sp_wep_attr = wepat;
        FP_OFF(lp2) = start_weapon;
        i = 1;
        for (; i <= am_weapon; i++)
        {
            checky = lp2->f22;
            checkx = lp2->f20;
            checkwid = lp2->f14;
            checkdep = lp2->f15;
            uhit = 0;
            if (am_util != 0)
            {
                FP_OFF(lp1) = start_util;
                j = 1;
                for (; j <= am_util; j++)
                {
                    mx = lp1->f20;
                    my = lp1->f22;
                    mwid = lp1->f14;
                    mdep = lp1->f15;
                    gencolis();
                    if (hitq != 0)
                    {
                        uhit = 1;
                        break;
                    }
                    FP_OFF(lp1) += 28;
                }
            }
            mancolis();
            if (hitq != 0 || uhit != 0)
            {
                woff = lp2->f16;
                aoff = lp2->f18;
                FP_OFF(sp_world) = woff;
                FP_OFF(sp_wep_attr) = aoff;
                if (uhit == 0)
                    goto wskip;
                slot = getslot();
                effect[slot].active = 1;
                effect[slot].f14 = sp_wep_attr->f12;
                effect[slot].f26 = sp_world->f26;
                effect[slot].f28 = sp_world->f28;
                effect[slot].f2 = 0;
                effect[slot].f32 = 0;
                effect[slot].f30 = 0;
                effect[slot].f12 = 0;
                effect[slot].f38 = sp_world->f38;
                effect[slot].f52 = 0;
                effect[slot].f42 = 2;
                effect[slot].f50 = 6;
                effect[slot].f43 = 0xff;
                voice = effectat[sp_wep_attr->f12].f8;
                if (voice != -1)
                    process_voice(voice);
wskip:
                sp_world->active = 0;
                if (uhit == 0 && hero.f0 != 0)
                {
                    eng = 1;
                    game.f5a -= sp_wep_attr->f14;
                    if (game.f5a < 0)
                        game.f5a = 0;
                    if (infin_energy != 0)
                        game.f5a = maxeng;
                    if (game.f5a == 0)
                    {
                        lives = 1;
                        if (infin_lives == 0)
                        {
                            howdie = 5;
                            game.f58--;
                            hero.f0 = 0;
                        }
                    }
                    else
                    {
                        hero.f0 = 2;
                        hero.f_c = 8;
                        process_voice(5);
                    }
                }
            }
            FP_OFF(lp2) += 28;
            if (hero.f0 == 0)
                break;
        }
    }
    if (am0 != 0)
        putammo(0);
    if (am1 != 0)
        putammo(1);
    if (lives != 0)
        putlives();
    if (eng != 0)
        putenergy();
    if (score != 0)
        putscore();
    return;
}

void setpg(int v)
{
    _BX = v;
    asm mov dx, 0x3d4
    asm mov al, 0x0c
    asm mov ah, bh
    asm out dx, ax
    asm mov ah, bl
    asm inc al
    asm out dx, ax
}

void restrav(void)
{
    if (pictrav == origtrav)
        return;
loop:
    if (pictrav < origtrav)
        pictrav++;
    else
        pictrav--;
    drawmap();
    if (origtrav == pictrav)
        goto end;
    goto loop;
end:;
}

void proc_hero(void)
{
    int x;
    int umove;
    int fire;
    int adx;

    onplat = 0;
    if (playmac == 0)
    {
        if (game.joy_type == 2)
        {
            getjoy();
            if (recmac != 0)
                calmac();
        }
        else
        {
            isjump = jump;
            hitleft = left;
            hitright = right;
            hitdown = down;
            hitup = up;
            fire = fire1;
        }
    }
    if (game.joy_type == 2 || playmac == 1)
    {
        if (playmac == 1)
            remac();
        if (button2 != 0)
        {
            if (fire1 == 0)
                fire1 = 1;
        }
        else
            fire1 = 0;
        if (button1 != 0)
        {
            if (jump == 0)
                jump = 1;
        }
        else
            jump = 0;
        isjump = jump;
        fire = fire1;
        hitleft = jleft;
        hitright = jright;
        hitdown = jdown;
        hitup = jup;
    }
    if (hero.f0 == 0)
        return;
    if ((hitup != 0 || hitdown != 0) && (hitleft != 0 || hitright != 0))
    {
        hitup = 0;
        hitdown = 0;
    }
    if (hitleft != 0 && hitright != 0)
    {
        hitleft = 0;
        hitright = 0;
    }
    if (manrow == 7 || manrow == 8)
    {
        hitleft = 0;
        hitright = 0;
    }
    if (hitleft != 0 || hitright != 0 || isjump != 0 || jumping != 0 || falling != 0 || hitdown != 0 || teetering != 0 || onplat != 0 || ishurt != 0 || hitup != 0 || manrow == 6 || fire != 0)
    {
        idleclock = 0;
        if (idlesw != 0)
        {
            idlesw = 0;
            frate = 18;
            hero.f1e = savdir;
            manrow = savrow;
            hero.f20 = savidx;
        }
    }
    if (manrow == 6 && ishurt == 0)
    {
        if (picsw == 1)
        {
            adscr += 80;
            mapx++;
            parax++;
            if (mapx > maxmapx)
                mapx = maxmapx;
            pictrav--;
            if (pictrav < 0)
                pictrav = 0;
            picnum++;
            if (picnum > 2)
            {
                picam++;
                picnum = 0;
                picsw = 2;
            }
        }
        else
        {
            adscr -= 80;
            mapx--;
            parax--;
            if (mapx < 0)
                mapx = 0;
            if (parax < 0)
                parax = 0;
            pictrav++;
            if (pictrav > 11)
                pictrav = 11;
            picnum++;
            if (picnum > 2)
            {
                picam++;
                picnum = 0;
                picsw = 1;
            }
        }
        setpg(adscr);
        if (picam >= 6)
        {
            adscr = 0;
            setpg(adscr);
            frate = 18;
            manrow = 0;
            reset_frame();
            picsw = 0;
        }
        goto ph_end;
    }
    if (ishurt == 0)
    {
        if (fire == 1)
        {
            fire1 = 0xff;
            if (game.f5c != 0 || infin_ammo != 0)
            {
                game.f5c--;
                if (game.f5c < 0)
                    game.f5c = 0;
                if (infin_ammo != 0 && game.f5c == 0)
                    game.f5c = sp_hero_attr[5];
                putammo(1);
                sp_world = herowep;
                widx = inlist(15);
                sp_hero_attr = (int far *)MK_FP(_DS, hero.f_e * 34 + 0x7EFE);
                sp_world = &herowep[widx];
                sp_world->f16 = 0;
                sp_world->f18 = 0;
                sp_world->f12 = 0;
                sp_world->active = 1;
                sp_world->f14 = sp_hero_attr[10];
                sp_world->f26 = hero.f1a + 4;
                sp_world->f28 = hero.f1c + 12;
                sp_world->f2 = 0;
                sp_world->f32 = 0;
                sp_world->f30 = 0;
                sp_world->f52 = 0;
                sp_world->f42 = 2;
                sp_world->f50 = 6;
                sp_world->f43 = 0xff;
                sp_world->f8 = ticker;
            }
        }
        if (manrow == 0 && hero.f20 == 0)
        {
            if (hitdown != 0)
            {
                if (manrow == 7)
                    restrav();
                origtrav = pictrav;
                lrow = hero.f1e;
                reset_frame();
                manrow = 8;
            }
            if (hitup != 0)
            {
                if (manrow == 8)
                    restrav();
                origtrav = pictrav;
                lrow = hero.f1e;
                reset_frame();
                manrow = 7;
            }
        }
        else if (manrow == 8)
        {
            if (hitdown != 0)
            {
                pictrav--;
                if (pictrav < 0)
                    pictrav = 0;
            }
            else
            {
                hero.f1e = lrow;
                reset_frame();
                manrow = 0;
                restrav();
            }
        }
        else if (manrow == 7)
        {
            if (hitup != 0)
            {
                pictrav++;
                if (pictrav > 11)
                    pictrav = 11;
            }
            else
            {
                hero.f1e = lrow;
                reset_frame();
                manrow = 0;
                restrav();
            }
        }
        if (jumping != 0)
            proc_jump();
    }
    if (ishurt != 0)
    {
        if (hurtdir == 3)
            return;
        if (hurtdir == 1)
        {
            velx = hurtvel;
            if (proc_right(&velx) == 0)
                reshurt();
        }
        if (hurtdir == 2)
        {
            velx = hurtvel;
            if (proc_left(&velx) == 0)
                reshurt();
        }
        adx = abs(origx - hero.f1a) + 1;
        if (adx >= 80)
            reshurt();
    }
    if (jumping == 0 && falling == 0)
    {
        if (mdir == 0)
            x = hero.f1a + 10;
        else
            x = hero.f1a + 7;
        topy = mapcolis(x, hero.f1c + skundep, 11, 1);
        if (wutil != -1 && topy == 0)
        {
            checkx = utx + utofx;
            checky = uty;
            checkwid = utwid;
            checkdep = udep;
            mx = x;
            my = hero.f1c + skundep;
            mwid = 11;
            mdep = 2;
            gencolis();
            if (hitq != 0)
                proc_util();
            else
                onplat = 0;
        }
        if (topy == 0)
        {
            manrow = 1;
            hero.f20 = 1;
            if (mdir == 0)
            {
                if (hitright == 0)
                    velmanx = 0;
                else
                    velmanx = 4;
            }
            if (mdir == 1)
            {
                if (hitleft == 0)
                    velmanx = 0;
                else
                    velmanx = 4;
            }
            falling = 1;
            velfal = 6;
        }
        else
            hero.f1c = topy - skundep;
    }
    if (falling != 0)
        proc_fall();
    if (isjump == 1 && jumping == 0 && falling == 0 && ishurt == 0 && bouncing == 0)
    {
        jump = 0xff;
        isjump = -1;
        jumping = 1;
        m_orig = mdir;
        hero.f20 = 0;
        teetering = 0;
        manrow = 1;
        process_voice(1);
        velfal = 6;
        veljump = 8;
        if (mdir == 0)
        {
            if (hitright == 0)
                velmanx = 0;
            else
                velmanx = 4;
        }
        if (mdir == 1)
        {
            if (hitleft == 0)
                velmanx = 0;
            else
                velmanx = 4;
        }
        itery = 14;
        itern = 0;
    }
    if (jumping == 0 && falling == 0 && ishurt == 0 && hitleft == 0 && hitright == 0)
    {
        checkteet();
        if (teetering == 0 && idlesw == 0 && manrow != 7 && manrow != 8 && manrow != 6)
        {
            reset_frame();
            manrow = 0;
        }
    }
    if (jumping != 0 || (falling != 0 && ishurt == 0 && infli == 0))
        getadjust();
    if (jumping == 0 && falling == 0 && ishurt == 0 && infli == 0)
    {
        if (hitright == 0)
            firstright = 1;
        if (hitleft == 0)
            firstleft = 1;
        if (hitright != 0)
        {
            if (mdir != 0 || manrow != 0)
            {
                frate = 18;
                reset_frame();
                manrow = 0;
            }
            if (firstright != 0)
            {
                if (hero.f20 == 0)
                    hero.f20 = 1;
                firstright = 0;
            }
            teetering = 0;
            do_frame();
            mdir = 0;
            if (onplat == 0)
                velx = 4;
            velmanx = 4;
            if (proc_right(&velmanx) != 0)
                lkey = 1;
        }
        if (hitleft != 0)
        {
            if (mdir != 1 || manrow != 0)
            {
                frate = 18;
                reset_frame();
                hero.f20 = 1;
                manrow = 0;
            }
            teetering = 0;
            if (firstleft != 0)
            {
                if (hero.f20 == 0)
                    hero.f20 = 1;
                firstleft = 0;
            }
            do_frame();
            mdir = 1;
            if (onplat == 0)
                velx = 4;
            velmanx = 4;
            if (proc_left(&velmanx) != 0)
                lkey = 2;
        }
    }
    if (wutil != -1 || infli != 0)
    {
        umove = 1;
        if (infli != 0)
        {
            xmov = 0;
            ymov = 0;
            xdir = 0;
            ydir = 0;
            sp_world = (struct sprite far *)&hero;
            moldx = sp_world->f26;
            moldy = sp_world->f28;
            samp = 1;
            move_sprite(umov);
            sp_world->f26 = moldx;
            sp_world->f28 = moldy;
            samp = 0;
        }
        if (ydir != 0)
        {
            umove = 1;
            if (utype == 0 && onplat == 0)
                umove = 0;
            if (ydir == 1)
            {
                if (umove != 0)
                {
                    hero.f1c += ymov;
                    pictrav--;
                    if (pictrav < 0)
                        pictrav = 0;
                }
            }
            else
            {
                if (umove != 0)
                {
                    hero.f1c -= ymov;
                    proc_top();
                    pictrav++;
                    if (pictrav > 11)
                        pictrav = 11;
                }
            }
        }
        if (xdir != 0)
        {
            umove = 1;
            if (utype == 0 && onplat == 0)
                umove = 0;
            if (umove != 0)
                velx = xmov;
            if (xdir == 1)
            {
                if (umove != 0)
                    proc_right(&velx);
            }
            else
            {
                if (umove != 0)
                    proc_left(&velx);
            }
        }
    }
ph_end:;
}

void clrit(void)
{
    asm cld
    asm mov ax, 0xa000
    asm mov es, ax
    asm xor di, di
    asm mov cx, 0x7d00
    asm xor ax, ax
    asm rep stosw
}

void pauseb(void)
{
    int freq;

    freq = 1200;
    for (lp = 1; lp <= 8; lp++)
    {
        sfreqs = freq;
        confreq();
        makebeep();
        swait(4, 0);
        freq += 60;
    }
    sfreqs = 0;
    makebeep();
    swait(200, 0);
}

void drawsc(void)
{
    long sc;
    long bonus;
    long bonus_max;
    int fade;
    int u16;
    int u18;

    bonus = 0;
    sc = game.score;
    bonus_max = bonusam[curlev];
    readpal(pal1);
    fadeout(pal1, 0, 0x100);
    clrit();
    adpic = 0;
    u16 = 1;
    fade = 1;
    u18 = 0;
    for (;;)
    {
        strcpy(messages[1], "LEVEL COMPLETED");
        strcpy(messages[2], "");
        strcpy(messages[3], "BONUS");
        strcpy(messages[4], "");
        ltoa(bonus, messages[5], 10);
        strcpy(messages[6], "");
        strcpy(messages[7], "SCORE");
        strcpy(messages[8], "");
        ltoa(sc, messages[9], 10);
        asm mov dx, 0x3da
vsync:
        asm in al, dx
        asm test al, 8
        asm je vsync
        showmess(9, 2);
        if (fade != 0)
        {
            fadein(0, 0x100);
            fade = 0;
        }
        bonus += 50;
        if (bonus > bonus_max)
            break;
        sc += 50;
    }
    game.score = sc;
    swait(600, 0);
}

void near initsc(void)
{
    num = &num0;
    plis = sl0_off;
    psav = plis;
    l_ptr = plotlis0;
    asm xor ax, ax
    am_enemy = _AX;
    am_hero = _AX;
    am_hero_weapon = _AX;
    am_weapon = _AX;
    am_pickup = _AX;
    am_util = _AX;
    samp = _AX;
    *num = 0;
}

void near drawmap(void)
{
dspin1:
    asm mov ax, intimer
    asm cmp ax, 0
    asm jne dspin1
    elapmov = 0;
    initsc();
    drawback();
    reloop = 0;
    list_util();
    list_pickup();
    if (norm != 0)
        list_hero();
    list_hero_weapon();
    reloop = 1;
    list_enemy();
    reloop = 0;
    list_weapon();
    list_effect();
    plot_screen();
    if (bubsw != 0)
        puticon();
    drawfore();
    proc_colis();
    if (norm == 0)
    {
        initsc();
        list_hero();
        plot_screen();
    }
    asm push ds
    asm lds si, bufpage
    asm add si, 32
    asm mov ax, 0xa000
    asm mov es, ax
    asm mov di, 0x20
    asm mov bl, 0x9c
    asm mov dx, 0x3da
vsync2:
    asm in al, dx
    asm test al, 8
    asm je vsync2
    asm mov ax, 0x80
    asm mov dx, 0x40
copyloop:
    asm mov cx, ax
    asm rep movsw
    asm add si, dx
    asm add di, dx
    asm dec bl
    asm jne copyloop
    asm pop ds
    if (key == 67)
    {
        savepcx(320, 0, 200, -1, 0);
        while (key == 67)
            ;
    }
    if (bouncing != 0)
    {
        bouncing++;
        if (bouncing >= 4)
        {
            bouncing = 0;
            asm les bx, savbad
            asm mov ax, addrblock
            asm mov es:[bx], ax
            asm mov ax, bval
            asm mov es:[bx+2], ax
            asm sub bx, edge_row_size
            asm mov ax, oldaddrblock
            asm mov es:[bx], ax
            asm mov ax, boldval
            asm mov es:[bx+2], ax
        }
    }
    asm mov bx, 8
spin2:
    asm mov ax, intimer
    asm cmp ax, 0
    asm jne spin2
    asm mov ax, elapmov
    asm cmp ax, bx
    asm jge spin2done
    asm jmp spin2
spin2done:
    if (noproc == 0)
        proc_hero();
    asm pop di
    asm pop si
    asm ret
}

void putlist2(void)
{
    asm mov si, plis
    asm mov al, byte ptr spwid
    asm mov ah, byte ptr spdep
    asm mov [si+14], ax
    asm mov ax, worldoff
    asm mov [si+16], ax
    asm mov ax, attroff
    asm mov [si+18], ax
    asm mov ax, checkx
    asm mov [si+20], ax
    asm mov ax, checky
    asm mov [si+22], ax
    asm mov al, 1
    asm mov ah, 1
    asm mov [si+26], ax
    asm add word ptr plis, 28
}

void near putlist(void)
{
    char vis;
    int xadj;
    int srcoff;
    int h;
    int w;
    int w0;
    char clip;

    if (sp_world->active == 1 || sp_world->active == 0xff)
        vis = 0;
    else
        vis = 1;
    if (sp_world->f12 != 0)
    {
        sp_world->f12--;
        if (sp_world->f12 <= 0)
        {
            sp_world->active = 1;
            sp_world->f12 = 0;
        }
        else
        {
            if (sp_world->active == 2)
                sp_world->active = 1;
            else
                sp_world->active = 2;
        }
    }
    (*num)++;
    sx = (checkx - mapx) % 256;
    sy = checky + pictrav;
    h = spdep;
    w = spwid;
    xadj = 0;
    w0 = w;
    srcoff = 0;
    clip = 1;
    asm xor bx, bx
    _DX = sy;
    _CX = sx;
    asm cmp cx, 0
    asm jge sx_ok
    clip = 1;
    asm xor ax, ax
    asm sub ax, cx
    srcoff = _AX;
    asm mov bx, ax
    asm sub w, ax
    xadj = w0 - w;
    asm mov cx, 0
sx_ok:
    asm cmp dx, 0
    asm jge sy_ok
    clip = 1;
    asm xor ax, ax
    asm sub ax, dx
    asm sub h, ax
    asm imul word ptr w0
    asm add ax, bx
    srcoff = _AX;
    asm mov dx, 0
sy_ok:
    asm mov ax, cx
    _AX += w;
    asm cmp ax, 255
    asm jle x_ok
    clip = 1;
    _AX = 256;
    asm sub ax, cx
    _BX = w0;
    asm sub bx, ax
    w = _AX;
    xadj = _BX;
x_ok:
    asm mov ax, dx
    _AX += h;
    asm cmp ax, 155
    asm jle y_ok
    clip = 1;
    _AX = 156;
    asm sub ax, dx
    h = _AX;
y_ok:
    _AX = 320;
    asm imul dx
    asm add ax, cx
    _AX += adcol;
    _SI = plis;
    asm mov [si], ax
    _DL = w;
    _DH = h;
    asm mov [si+2], dx
    _DX = spriteoff;
    _DX += srcoff;
    asm mov [si+6], dx
    _DX = spriteseg;
    asm mov [si+8], dx
    _AL = clip;
    asm mov [si+13], al
    _AL = spwid;
    _AH = spdep;
    asm mov [si+14], ax
    _AX = worldoff;
    asm mov [si+16], ax
    _AX = attroff;
    asm mov [si+18], ax
    _AX = checkx;
    asm mov [si+20], ax
    _AX = checky;
    asm mov [si+22], ax
    _AX = xadj;
    asm mov [si+24], ax
    _AL = vis;
    asm xor ah, ah
    asm mov [si+26], ax
    plis += 28;
}

void near gencolis(void)
{
    _AX = checkx;
    _BX = mx;
    asm cmp ax, bx
    asm jge x_else
    asm mov dx, ax
    _CX = checkwid;
    asm dec cx
    asm add dx, cx
    asm cmp dx, bx
    asm jge x_join
    hitq = 0;
    return;
x_join:
    goto x_end;
x_else:
    asm mov dx, bx
    _CX = mwid;
    asm dec cx
    asm add dx, cx
    asm cmp ax, dx
    asm jle x_end
    hitq = 0;
    return;
x_end:
    _AX = checky;
    _BX = my;
    asm cmp ax, bx
    asm jge y_else
    asm mov dx, ax
    _CX = checkdep;
    asm dec cx
    asm add dx, cx
    asm cmp dx, bx
    asm jge y_join
    hitq = 0;
    return;
y_join:
    goto y_end;
y_else:
    asm mov dx, bx
    _CX = mdep;
    asm dec cx
    asm add dx, cx
    asm cmp ax, dx
    asm jle y_end
    hitq = 0;
    return;
y_end:
    hitq = 1;
    return;
}

void near intelcolis(int x1, int y1, int x2, int y2)
{
    myhitx = 0;
    myhity = 0;
    _AX = x1;
    _BX = x2;
    asm cmp ax, bx
    asm jge x_else
    asm mov dx, ax
    _CX = spwid;
    asm dec cx
    asm add dx, cx
    asm cmp dx, bx
    asm jge x_join
    myhitx = 1;
x_join:
    goto x_end;
x_else:
    asm mov dx, bx
    _CX = spwid;
    asm dec cx
    asm add dx, cx
    asm cmp ax, dx
    asm jle x_end
    myhitx = 2;
x_end:
    _AX = y1;
    _BX = y2;
    asm cmp ax, bx
    asm jge y_else
    asm mov dx, ax
    _CX = spdep;
    asm dec cx
    asm add dx, cx
    asm cmp dx, bx
    asm jge y_join
    myhity = 1;
y_join:
    goto y_end;
y_else:
    asm mov dx, bx
    _CX = spdep;
    asm dec cx
    asm add dx, cx
    asm cmp ax, dx
    asm jle y_end
    myhity = 2;
y_end:
    return;
}

void near checkcolis(void)
{
    int y;

    y = checky;
    y += pictrav;
    _BX = mapx;
    _AX = checkx;
    asm cmp ax, bx
    asm jge x_else
    _DX = spwid;
    asm dec dx
    asm add ax, dx
    asm cmp ax, bx
    asm jl x_fail
    asm jmp x_join
x_else:
    asm add bx, 255
    asm cmp ax, bx
    asm jg x_fail
x_join:
    _BX = mapy;
    _AX = y;
    asm cmp ax, bx
    asm jge y_else
    _DX = spdep;
    asm dec dx
    asm add ax, dx
    asm cmp ax, bx
    asm jl x_fail
    asm jmp y_join
y_else:
    asm add bx, 155
    asm cmp ax, bx
    asm jg x_fail
y_join:
    hitq = 1;
    return;
x_fail:
    hitq = 0;
    return;
}

int getslotw(void)
{
    int i;

    for (i = 0; i <= 15; i++)
    {
        if (weapon[i].active == 0)
            return i;
    }
    return 0;
}

int getslot(void)
{
    int i;

    for (i = 0; i <= 19; i++)
    {
        if (effect[i].active == 0)
            return i;
    }
    return 0;
}

void reset_frame(void)
{
    hero.f20 = 0;
    hero.f4 = ticker;
}

void do_frame(void)
{
    sp_world = (struct sprite far *)&hero;
    sp_plot = (struct spplot far *)MK_FP(_DS, manrow * 90 + sp_world->f30 * 10 + 0x7072);
    if (tdif(sp_world->f4) >= frate)
    {
        sp_world->f32++;
        if (sp_plot->f2 <= sp_world->f32)
            sp_world->f32 = 0;
        sp_world->f4 = ticker;
    }
}

void list_hero(void)
{
    travel = 0;
    if (manrow == 0)
        frate = 18;
    if (killman == 0 && hero.f0 == 0)
        return;
    if (ishurt != 0)
    {
        frate = 14;
        manrow = 6;
        do_frame();
    }
    if (idlesw != 0)
        do_frame();
    if (jumping == 2)
    {
        manrow = 3;
        hero.f20 = 0;
    }
    hero.f1e = mdir;
    if (manrow == 3 || manrow == 5 || manrow == 6 || manrow == 4 || manrow == 8 || manrow == 7)
        hero.f1e = 0;
    start_hero = plis;
    spriteseg = hero_data_seg;
    sp_world = (struct sprite far *)&hero;
    checkx = sp_world->f26;
    checky = sp_world->f28;
    hitq = 0;
    sp_hero_attr = (int far *)MK_FP(_DS, sp_world->f14 * 34 + 0x7EFE);
    sp_plot = (struct spplot far *)MK_FP(_DS, manrow * 90 + sp_world->f30 * 10 + 0x7072);
    spwid = sp_plot->f4;
    spdep = sp_plot->f5;
    checkcolis();
    if (hitq != 0)
    {
        worldoff = FP_OFF(sp_world);
        attroff = FP_OFF(sp_hero_attr);
        totb = sp_plot->f6;
        _AX = sp_world->f32 * totb;
        _DX = sp_plot->f8;
        _DX += _AX;
        spriteoff = _DX;
        if (manrow == 2)
        {
            checky += 2;
            if (mdir == 0)
            {
                if (teetfoot == 2)
                    checkx += 6;
                else
                    checkx -= 6;
            }
            else
            {
                if (teetfoot == 2)
                    checkx -= 6;
                else
                    checkx += 6;
            }
        }
        if (manrow == 7)
            checky += 2;
        if (manrow == 5)
            checky++;
        if (manrow == 6)
            checky += 4;
        if (manrow == 8)
            checky += 6;
        if (killman != 0)
        {
            hero.f0 = 1;
            hero.f_c = 0;
        }
        putlist();
        if (killman != 0)
            hero.f0 = 0;
        am_hero++;
        hitq = 0;
    }
}

int request(int d, struct plotrow far *p)
{
    struct plotrow far *q;
    int i;
    int found;

    found = 0;
    q = p;
    for (i = 0; i <= 8; i++)
    {
        if (q->f1 == d)
        {
            found = 1;
            break;
        }
        FP_OFF(q) += 10;
    }
    if (found == 0)
        return -1;
    return i;
}

void list_weapon(void)
{
    int i;
    int keep;
    int ei;
    int slot;

    travel = 0;
    hitq = 0;
    keep = 0;
    spriteseg = weapon_data_seg;
    sp_world = weapon;
    start_weapon = plis;
    i = 0;
    for (; i <= 15; i++)
    {
        if (sp_world->active == 0)
            goto wcont;
        checkx = sp_world->f26;
        checky = sp_world->f28;
        sp_wep_attr = &wepat[sp_world->f14];
        sp_plot = (struct spplot far *)MK_FP(_DS, sp_wep_attr->f0 * 90 + sp_world->f30 * 10 + 0x6262);
        spwid = sp_plot->f4;
        spdep = sp_plot->f5;
        checkcolis();
        if (hitq != 0)
        {
            keep = 1;
            if (sp_wep_attr->f8 != 0)
            {
                topy = mapcolis(checkx, checky, spwid, spdep);
                if (topy != 0)
                {
                    keep = 0;
                    sp_world->f28 = topy - spdep;
                    checky = sp_world->f28;
                    if (sp_wep_attr->f10 != -1)
                    {
                        ei = sp_wep_attr->f10;
                        sp_efe_attr = &effectat[ei];
                        sy = checky - ((unsigned char)sp_info_effect[sp_efe_attr->f0][5] + 1);
                        slot = getslot();
                        effect[slot].active = 1;
                        effect[slot].f14 = ei;
                        effect[slot].f26 = sp_world->f26 + sp_wep_attr->f22;
                        effect[slot].f28 = sp_world->f28 + sp_wep_attr->f24;
                        effect[slot].f2 = 0;
                        effect[slot].f32 = 0;
                        effect[slot].f30 = 0;
                        effect[slot].f12 = 0;
                        effect[slot].f38 = sp_world->f38;
                        effect[slot].f52 = 0;
                        effect[slot].f42 = 2;
                        effect[slot].f50 = 6;
                        effect[slot].f43 = 0xff;
                        if (effectat[ei].f8 != -1)
                            process_voice(effectat[ei].f8);
                    }
                }
            }
            if (sp_world->f2 == 0)
            {
                sp_world->f2 = 1;
                sp_world->f4 = ticker;
                sp_world->f32 = 0;
            }
            else
            {
                if (tdif(sp_world->f4) >= sp_wep_attr->f4)
                {
                    sp_world->f32++;
                    if (sp_plot->f2 == sp_world->f32)
                        sp_world->f32 = 0;
                    sp_world->f4 = ticker;
                }
            }
            if (keep != 0)
            {
                travel = sp_world->f16;
                spwid4 = sp_plot->f3;
                totb = sp_plot->f6;
                _AX = sp_world->f32 * totb;
                _DX = sp_plot->f8;
                _DX += _AX;
                spriteoff = _DX;
                worldoff = FP_OFF(sp_world);
                attroff = FP_OFF(sp_wep_attr);
                putlist();
                am_weapon++;
                move_sprite(sp_wep_attr->f6 - 1);
                if (sp_world->f43 == 0)
                    keep = 0;
            }
            hitq = 0;
        }
        else
            keep = 0;
        if (keep == 0)
            sp_world->active = 0;
wcont:
        FP_OFF(sp_world) += 56;
    }
}

void list_enemy(void)
{
    int i;
    int keep;
    int req;
    int wait;

    rgsw = 0;
    travel = 0;
    hitq = 0;
    spriteseg = enemy_data_seg;
    sp_world = enemy;
    start_enemy = plis;
    i = 0;
    for (; i <= num_index_enemy - 1; i++)
    {
        if (sp_world->active == 0)
            goto enext;
        checkx = sp_world->f26;
        checky = sp_world->f28;
        sp_ene_attr = &enemyat[sp_world->f14];
        sp_plot = (struct spplot far *)MK_FP(_DS, sp_ene_attr->f0 * 90 + sp_world->f30 * 10 + 0x4642);
        spwid = sp_plot->f4;
        spdep = sp_plot->f5;
        checkcolis();
        if (sp_world->f13 != 0 && sp_world->f18 == 0)
        {
            keep = hitq;
            if (sp_world->f16 >= mapx + 0xFF)
                hitq = 1;
            else
                hitq = 0;
            if (hitq != 0)
                sp_world->f18 = 1;
            else if (sp_world->f13 == 1)
                keep = 0;
            hitq = keep;
        }
        if (sp_world->f18 != 0 && hitq == 0 && sp_world->active != 0xFF)
        {
            move_sprite(sp_ene_attr->f12 - 1);
            goto enext;
        }
        if (hitq == 0)
            goto enohit;
        if (sp_world->active == 0xFF)
            goto eput;
        if (sp_ene_attr->f14 != 0)
        {
            topy = mapcolis(checkx, checky, spwid, spdep);
            if (topy != 0)
            {
                sp_world->f43 = 0;
                sp_world->f28 = topy - spdep;
            }
        }
        travel = 0;
        if (sp_ene_attr->f10 != 0 && hero.f0 != 0)
        {
            req = sp_ene_attr->f10;
            sp_plot = (struct spplot far *)MK_FP(_DS, sp_ene_attr->f0 * 90 + 0x4642);
            if (checkx < hero.f1a)
            {
                keep = request(1, sp_plot);
                if (keep != -1)
                {
                    sp_world->f38 = 1;
                    sp_world->f30 = keep;
                    if (req == 2 && keep != 0)
                        travel = 1;
                }
            }
            else if (checkx > hero.f1a)
            {
                keep = request(2, sp_plot);
                if (keep != -1)
                {
                    sp_world->f38 = 2;
                    sp_world->f30 = keep;
                    if (req == 2 && keep != 0)
                        travel = 2;
                }
            }
            else
                travel = 0xFF;
            sp_plot = (struct spplot far *)MK_FP(_DS, sp_ene_attr->f0 * 90 + sp_world->f30 * 10 + 0x4642);
        }
        if (sp_world->f2 == 0)
        {
            sp_world->f2 = 1;
            sp_world->f4 = ticker;
            sp_world->f8 = ticker;
            sp_world->f32 = 0;
            sp_world->f36 = 0;
        }
        else
        {
            if (sp_ene_attr->f2 - 1 == sp_world->f32)
                wait = (unsigned char)sp_ene_attr->f3;
            else
                wait = sp_ene_attr->f4;
            if (tdif(sp_world->f4) >= wait)
            {
                sp_world->f32++;
                if (sp_plot->f2 <= sp_world->f32)
                    sp_world->f32 = 0;
                sp_world->f4 = ticker;
            }
        }
eput:
        spwid4 = sp_plot->f3;
        totb = sp_plot->f6;
        _AX = sp_world->f32 * totb;
        _DX = sp_plot->f8;
        _DX += _AX;
        spriteoff = _DX;
        worldoff = FP_OFF(sp_world);
        attroff = FP_OFF(sp_ene_attr);
        putlist();
        am_enemy++;
        if (sp_world->active == 0xFF)
        {
            sp_world->f28 -= sp_world->f46;
            sp_world->f46 += 4;
            if (sp_ene_attr->f8 != -1 && sp_world->f46 == 32)
                process_voice(8);
        }
        else
        {
            if (sp_ene_attr->f28 != -1)
            {
                switch (sp_world->f36)
                {
                case 0:
                    if (tdif(sp_world->f8) < sp_ene_attr->f32)
                        goto eai0;
                    sp_world->f36 = 1;
                    sp_world->f8 = ticker;
                    if (wepat[sp_ene_attr->f28].f26 != -1)
                        process_voice(wepat[sp_ene_attr->f28].f26);
                    spa_world = sp_world;
                    sp_world = weapon;
                    widx = inlist(15);
                    sp_world = &weapon[widx];
                    sp_world->f16 = 0;
                    sp_world->f12 = 0;
                    sp_world->active = 1;
                    sp_world->f14 = sp_ene_attr->f28;
                    sp_world->f26 = spa_world->f26 + sp_ene_attr->f42;
                    sp_world->f28 = spa_world->f28 + sp_ene_attr->f46;
                    sp_world->f2 = 0;
                    sp_world->f32 = 0;
                    sp_world->f30 = spa_world->f30;
                    if (sp_world->f30 != 0)
                    {
                        sp_wep_attr = &wepat[sp_world->f14];
                        sp_plot = (struct spplot far *)MK_FP(_DS, sp_wep_attr->f0 * 90 + sp_world->f30 * 10 + 0x6262);
                        sp_world->f16 = sp_plot->f1;
                        sp_world->f26 = spwid + spa_world->f26 - 1 - sp_ene_attr->f42;
                    }
                    sp_world->f52 = 0;
                    sp_world->f42 = 2;
                    sp_world->f50 = 6;
                    sp_world->f43 = 0xff;
                    if (sp_ene_attr->f30 != -1)
                    {
                        if (wepat[sp_ene_attr->f30].f26 != -1)
                            process_voice(wepat[sp_ene_attr->f30].f26);
                        sp_world = weapon;
                        widx = inlist(15);
                        sp_world = &weapon[widx];
                        sp_world->f16 = 0;
                        sp_world->f12 = 0;
                        sp_world->active = 1;
                        sp_world->f14 = sp_ene_attr->f30;
                        sp_world->f26 = spa_world->f26 + sp_ene_attr->f44;
                        sp_world->f28 = spa_world->f28 + sp_ene_attr->f48;
                        sp_world->f2 = 0;
                        sp_world->f32 = 0;
                        sp_world->f30 = spa_world->f30;
                        if (sp_world->f30 != 0)
                        {
                            sp_wep_attr = &wepat[sp_world->f14];
                            sp_plot = (struct spplot far *)MK_FP(_DS, sp_wep_attr->f0 * 90 + sp_world->f30 * 10 + 0x6262);
                            sp_world->f16 = sp_plot->f1;
                            sp_world->f26 = spwid + spa_world->f26 - 1 - sp_ene_attr->f44;
                        }
                        sp_world->f52 = 0;
                        sp_world->f42 = 2;
                        sp_world->f50 = 6;
                        sp_world->f43 = 0xff;
                    }
                    sp_world = spa_world;
eai0:
                    break;
                case 1:
                    if (tdif(sp_ene_attr->f36 <= sp_world->f8))
                    {
                        sp_world->f36 = 0;
                        sp_world->f8 = ticker;
                    }
                    break;
                }
            }
eai_done:
            if (sp_world->f13 == 2 && sp_world->f18 == 0)
                goto eafter_ai;
        if (sp_ene_attr->f2 - 1 == sp_world->f32)
            rgsw = 0;
        else
            move_sprite(sp_ene_attr->f12 - 1);
        if (rgsw != 0)
        {
            sp_plot = (struct spplot far *)MK_FP(_DS, sp_ene_attr->f0 * 90 + 0x4642);
            if (rgsw == 1)
                requestright();
            else
                requestleft();
            rgsw = 0;
        }
        }
eafter_ai:
        hitq = 0;
        goto enext;
enohit:
        if (sp_world->active == 0xFF)
            sp_world->active = 0;
        if (sp_world->f2 != 0)
        {
            sp_world->f2 = 0;
            if (sp_ene_attr->f12 == -2 && sp_world->f45 != 1)
            {
                sp_world->f54 = sp_world->f46;
                sp_world->f26 = sp_world->f22;
                sp_world->f28 = sp_world->f24;
            }
        }
enext:
        FP_OFF(sp_world) += 56;
    }
    hitq = 0;
    w_ptr = (struct wrec far *)wblock;
    travel = 0;
    i = 0;
    for (; i <= num_index_block - 1; i++)
    {
        if (w_ptr->f0 == 0)
            goto bnext;
        checkx = w_ptr->f6;
        checky = w_ptr->f8;
        spwid = w_ptr->f10;
        spdep = w_ptr->f12;
        checkcolis();
        if (hitq == 0)
            goto bnohit;
        if (w_ptr->f14 == 0)
        {
            w_ptr->f14 = 1;
            w_ptr->f2 = ticker;
            w_ptr->f26 = 0;
        }
        (*num)++;
        attroff = worldoff = FP_OFF(w_ptr);
        putlist2();
        am_enemy++;
        if (w_ptr->f16 == -1)
            goto bstate;
        if (w_ptr->f18 != 0)
            goto bstate;
        if (w_ptr->f16 == mapx + 0xFF)
            hitq = 1;
        else
            hitq = 0;
        if (hitq != 0)
        {
            w_ptr->f18 = 1;
            if (w_ptr->f36 != -1)
            {
                sp_world = weapon;
                widx = inlist(15);
                sp_world = &weapon[widx];
                sp_world->f12 = 0;
                sp_world->active = 1;
                sp_world->f14 = w_ptr->f36;
                sp_world->f16 = 0;
                sp_world->f26 = w_ptr->f6 + w_ptr->f50;
                sp_world->f28 = w_ptr->f8 + w_ptr->f54;
                sp_world->f2 = 0;
                sp_world->f32 = 0;
                sp_world->f30 = 0;
                sp_world->f52 = 0;
                sp_world->f42 = 2;
                sp_world->f50 = 6;
                sp_world->f43 = 0xff;
            }
        }
        else
            goto bnext;
        hitq = 0;
bstate:
        if (w_ptr->f36 == -1)
            goto bdone;
        switch (w_ptr->f26)
        {
        case 0:
            if (tdif(w_ptr->f2) < w_ptr->f40)
                goto b0end;
            w_ptr->f26 = 1;
            w_ptr->f2 = ticker;
            sp_world = weapon;
            widx = inlist(15);
            sp_world = &weapon[widx];
            sp_world->f16 = 0;
            sp_world->f12 = 0;
            sp_world->active = 1;
            sp_world->f14 = w_ptr->f36;
            sp_world->f26 = w_ptr->f6 + w_ptr->f50;
            sp_world->f28 = w_ptr->f8 + w_ptr->f54;
            sp_world->f2 = 0;
            sp_world->f32 = 0;
            sp_world->f30 = 0;
            sp_world->f52 = 0;
            sp_world->f42 = 2;
            sp_world->f50 = 6;
            sp_world->f43 = 0xff;
            if (w_ptr->f38 != -1)
            {
                sp_world = weapon;
                widx = inlist(15);
                sp_world = &weapon[widx];
                sp_world->f16 = 0;
                sp_world->f12 = 0;
                sp_world->active = 1;
                sp_world->f14 = w_ptr->f38;
                sp_world->f26 = w_ptr->f6 + w_ptr->f52;
                sp_world->f28 = w_ptr->f8 + w_ptr->f56;
                sp_world->f2 = 0;
                sp_world->f32 = 0;
                sp_world->f30 = 0;
                sp_world->f52 = 0;
                sp_world->f42 = 2;
                sp_world->f50 = 6;
                sp_world->f43 = 0xff;
            }
b0end:
            break;
        case 1:
            if (tdif(w_ptr->f44 <= w_ptr->f2))
            {
                w_ptr->f26 = 0;
                w_ptr->f2 = ticker;
            }
            break;
        }
bdone:
        hitq = 0;
        goto bnext;
bnohit:
        if (w_ptr->f14 != 0)
        {
            w_ptr->f26 = 0;
            w_ptr->f14 = 0;
        }
bnext:
        FP_OFF(w_ptr) += 58;
    }
}

void list_pickup(void)
{
    int i;

    travel = 0;
    hitq = 0;
    start_pickup = plis;
    spriteseg = pickup_data_seg;
    sp_world = (struct sprite far *)&pickup;
    i = 0;
    for (; i <= num_index_pickup - 1; i++)
    {
        if (sp_world->active == 0)
            goto pnext;
        checkx = sp_world->f26;
        checky = sp_world->f28;
        sp_pic_attr = (struct pickupat far *)MK_FP(_DS, sp_world->f14 * 24 + 0x86CE);
        sp_plot = (struct spplot far *)MK_FP(_DS, sp_pic_attr->f0 * 90 + sp_world->f30 * 10 + 0x3832);
        spwid = sp_plot->f4;
        spdep = sp_plot->f5;
        checkcolis();
        if (hitq == 0)
            goto pnohit;
        if (sp_world->f2 == 0)
        {
            sp_world->f2 = 1;
            sp_world->f4 = ticker;
            sp_world->f32 = 0;
            goto ppic;
        }
        if (tdif(sp_world->f4) >= sp_pic_attr->f6)
        {
            sp_world->f32++;
            if (sp_plot->f2 <= sp_world->f32)
                sp_world->f32 = 0;
            sp_world->f4 = ticker;
        }
ppic:
        if (bouncing != 0)
        {
            checkwid = spwid;
            checkdep = spdep;
            mx = b_picx;
            my = b_picy - 12;
            mwid = 0x20;
            mdep = 0x18;
            gencolis();
            if (hitq != 0)
                checky -= 12;
        }
        totb = sp_plot->f6;
        _AX = sp_world->f32 * totb;
        _DX = sp_plot->f8;
        _DX += _AX;
        spriteoff = _DX;
        worldoff = FP_OFF(sp_world);
        attroff = FP_OFF(sp_pic_attr);
        putlist();
        am_pickup++;
        move_sprite(sp_pic_attr->f14 - 1);
        if (sp_pic_attr->f16 != 0)
        {
            topy = mapcolis(checkx, checky, spwid, spdep);
            if (topy != 0)
            {
                sp_world->f43 = 0;
                sp_world->f28 = topy - spdep;
            }
        }
        hitq = 0;
        goto pnext;
pnohit:
        if (sp_world->f2 != 0)
            sp_world->f2 = 0;
        if (sp_world->f28 > 0x9B || sp_plot->f5 + sp_world->f28 - 1 < 0)
            sp_world->active = 0;
pnext:
        FP_OFF(sp_world) += 56;
    }
}

void list_util(void)
{
    int i;
    int xkeep;
    int ykeep;
    int req;

    travel = 0;
    hitq = 0;
    start_util = plis;
    spriteseg = util_data_seg;
    sp_world = (struct sprite far *)&util;
    xmov = 0;
    ymov = 0;
    xdir = 0;
    ydir = 0;
    wutil = -1;
    i = 0;
    for (; i <= num_index_util - 1; i++)
    {
        if (sp_world->active == 0)
            goto unext;
        checkx = sp_world->f26;
        checky = sp_world->f28;
        sp_util_attr = (struct utilat far *)MK_FP(_DS, sp_world->f14 * 16 + 0x844E);
        sp_plot = (struct spplot far *)MK_FP(_DS, sp_util_attr->f0 * 90 + sp_world->f30 * 10 + 0x2A22);
        spwid = sp_plot->f4;
        spdep = sp_plot->f5;
        checkcolis();
        if (sp_util_attr->f8 != 0xFF && hitq == 0 && sp_world->f13 != 0)
        {
            move_sprite(sp_util_attr->f4 - 1);
            hitq = 0;
        }
        if (hitq == 0)
            goto unohit;
        if (sp_util_attr->f8 == 0xFF)
        {
            sp_plot = (struct spplot far *)MK_FP(_DS, sp_util_attr->f0 * 90 + 0x2A22);
            if (checkx < hero.f1a)
            {
                req = request(1, sp_plot);
                if (req != -1)
                {
                    sp_world->f38 = 1;
                    sp_world->f30 = req;
                }
            }
            else if (checkx > hero.f1a)
            {
                req = request(2, sp_plot);
                if (req != -1)
                {
                    sp_world->f30 = req;
                    sp_world->f38 = 2;
                }
            }
            sp_plot = (struct spplot far *)MK_FP(_DS, sp_util_attr->f0 * 90 + sp_world->f30 * 10 + 0x2A22);
        }
        if (sp_world->f2 == 0)
        {
            sp_world->f2 = 1;
            sp_world->f4 = ticker;
            sp_world->f32 = 0;
            if (sp_util_attr->f8 == 1 && sp_world->f18 != 0)
                sp_world->f18 = 0;
        }
        else
        {
            if (tdif(sp_world->f4) >= sp_util_attr->f2)
            {
                if (sp_world->f18 != 0 || sp_util_attr->f10 == 3)
                {
                    sp_world->f32++;
                    if (sp_plot->f2 <= sp_world->f32)
                    {
                        if (sp_util_attr->f8 == 1)
                            sp_world->f32 = sp_plot->f2 - 1;
                        else
                            sp_world->f32 = 0;
                    }
                }
                sp_world->f4 = ticker;
            }
        }
        totb = sp_plot->f6;
        _AX = sp_world->f32 * totb;
        _DX = sp_plot->f8;
        _DX += _AX;
        spriteoff = _DX;
        worldoff = FP_OFF(sp_world);
        attroff = FP_OFF(sp_util_attr);
        samp = 0;
        checkwid = spwid;
        checkdep = spdep;
        mancolis();
        if (hitq == 0)
            goto uput;
        wutil = i;
        utx = checkx;
        uty = checky;
        uwid = checkwid;
        udep = checkdep;
        upush = sp_util_attr->f14;
        utype = sp_util_attr->f8;
        acti = sp_util_attr->f10;
        utofx = sp_util_attr->f12;
        utofy = sp_util_attr->f13;
        utwid = sp_util_attr->f15;
        umov = sp_util_attr->f6 - 1;
        xdir = 0;
        ydir = 0;
        if (utype == 0xFF)
        {
            if (hero.f0 != 0)
            {
                wdoor = wutil;
                wutil = -1;
                if (sp_world->f13 == 0)
                {
                    ampic = sp_util_attr->f14;
                    wpic = sp_util_attr->f6;
                    pictype = pickupat[wpic].f10;
                    trigdoor = 1;
                    noproc = 1;
                    sp_world->f18 = 1;
                }
            }
        }
        else if (utype != 1)
        {
            samp = 1;
        }
        else if (infli == 0)
        {
            sp_world->f18 = 0;
            sp_world->f32 = 0;
            sp_world->f4 = ticker;
        }
uput:
        putlist();
        am_util++;
        if (sp_util_attr->f8 == 0xFF)
            goto udone;
        if (sp_util_attr->f14 == 1)
        {
            topy = mapcolis(checkx, checky, spwid, spdep + 1);
            if (topy != 0)
            {
                sp_world->f28 = topy - spdep;
            }
            else
            {
                sp_world->f28 += 2;
            }
        }
        if (sp_world->f18 != 0 && sp_util_attr->f8 != 1)
        {
            if (sp_util_attr->f8 == 1)
            {
                xkeep = sp_world->f26;
                ykeep = sp_world->f28;
            }
            move_sprite(sp_util_attr->f6 - 1);
            if (sp_util_attr->f8 == 1)
            {
                sp_world->f26 = xkeep;
                sp_world->f28 = ykeep;
            }
            if (rgsw != 0)
            {
                sp_plot = (struct spplot far *)MK_FP(_DS, sp_util_attr->f0 * 90 + 0x2A22);
                if (rgsw == 1)
                    requestright();
                else
                    requestleft();
                rgsw = 0;
            }
        }
        else if (sp_util_attr->f10 == 3)
        {
            move_sprite(sp_util_attr->f4 - 1);
            if (rgsw != 0)
            {
                sp_plot = (struct spplot far *)MK_FP(_DS, sp_util_attr->f0 * 90 + 0x2A22);
                if (rgsw == 1)
                    requestright();
                else
                    requestleft();
                rgsw = 0;
            }
        }
udone:
        samp = 0;
        hitq = 0;
        goto unext;
unohit:
        if (sp_util_attr->f8 != 0xFF)
        {
            if (sp_world->f28 > 0x9B || sp_plot->f5 + sp_world->f28 - 1 < 0)
                sp_world->active = 0;
            if (sp_world->f2 != 0)
            {
                if (sp_util_attr->f10 == 3 || sp_world->f18 != 0)
                {
                    sp_world->f2 = 0;
                    sp_world->f13 = 1;
                }
            }
        }
        else
        {
            sp_world->f2 = 0;
            sp_world->f18 = 0;
        }
unext:
        FP_OFF(sp_world) += 56;
    }
}

int inlist(int x)
{
    int i;

    spc_world = sp_world;
    i = 0;
    while (i <= x)
    {
        if (spc_world->active == 0)
            return i;
        FP_OFF(spc_world) += 56;
        i++;
    }
    return 0;
}

void list_effect(void)
{
    int flag;
    int i;

    travel = 0;
    hitq = 0;
    flag = 0;
    spriteseg = effect_data_seg;
    sp_world = (struct sprite far *)&effect;
    efin = 1;
    i = 0;
    for (; i <= 19; i++)
    {
        if (sp_world->active == 0)
            goto enext2;
        checkx = sp_world->f26;
        checky = sp_world->f28;
        sp_efe_attr = (struct effectat far *)MK_FP(_DS, sp_world->f14 * 10 + 0x8A8E);
        sp_plot = (struct spplot far *)MK_FP(_DS, sp_efe_attr->f0 * 90 + sp_world->f30 * 10 + 0x5452);
        spwid = sp_plot->f4;
        spdep = sp_plot->f5;
        checkcolis();
        if (hitq == 0)
            goto enohit2;
        flag = 1;
        efin = 0;
        if (sp_world->f2 == 0)
        {
            sp_world->f2 = 1;
            sp_world->f4 = ticker;
            sp_world->f32 = 0;
        }
        else
        {
            if (tdif(sp_world->f4) >= sp_efe_attr->f4)
            {
                sp_world->f32++;
                if (sp_plot->f2 == sp_world->f32)
                {
                    flag = 0;
                    if (sp_efe_attr->f6 >= 0)
                    {
                        sp_world->f32--;
                        flag = 2;
                    }
                    if (sp_efe_attr->f2 != 0)
                    {
                        if (sp_efe_attr->f6 == -1)
                            efin = 1;
                        sp_world->f32 = 0;
                        flag = 3;
                    }
                }
                sp_world->f4 = ticker;
            }
        }
        if (flag != 0)
        {
            totb = sp_plot->f6;
            _AX = sp_world->f32 * totb;
            _DX = sp_plot->f8;
            _DX += _AX;
            spriteoff = _DX;
            putlist();
            if (sp_efe_attr->f6 >= 0)
            {
                move_sprite(sp_efe_attr->f6 - 1);
                if (sp_world->f43 == 0)
                    sp_world->active = 0;
            }
        }
        hitq = 0;
        goto echeck;
enohit2:
        flag = 0;
echeck:
        if (flag == 0)
            sp_world->active = 0;
enext2:
        FP_OFF(sp_world) += 56;
    }
}

/* The reference leaves this function's switch table at an odd address,
 * unlike the other four tables in the module; disable -a just here. */
#pragma option -a-
void list_hero_weapon(void)
{
    int i;
    int flag;
    int attr;
    int slot;

    hitq = 0;
    flag = 0;
    spriteseg = weapon_data_seg;
    sp_world = (struct sprite far *)&herowep;
    start_hero_weapon = plis;
    i = 0;
    for (; i <= 15; i++)
    {
        if (sp_world->active == 0)
            goto hwnext;
        checkx = sp_world->f26;
        checky = sp_world->f28;
        sp_wep_attr = (struct wepat far *)MK_FP(_DS, sp_world->f14 * 28 + 0x8C1E);
        sp_plot = (struct spplot far *)MK_FP(_DS, sp_wep_attr->f0 * 90 + sp_world->f30 * 10 + 0x6262);
        spwid = sp_plot->f4;
        spdep = sp_plot->f5;
        checkcolis();
        if (hitq == 0)
            goto hwnohit;
        flag = 1;
        if (sp_wep_attr->f8 != 0)
        {
            if (onplat != 0)
            {
                topy = uty + utofy;
            }
            else
            {
                topy = mapcolis(checkx, checky + 1, spwid, spdep);
            }
            if (topy != 0 && sp_world->f18 == 0)
            {
                sp_world->f28 = topy - spdep;
                checky = sp_world->f28;
                sp_world->f18 = 1;
                sp_world->f8 = 0;
            }
        }
        if (sp_world->f2 == 0)
        {
            sp_world->f2 = 1;
            sp_world->f4 = ticker;
            sp_world->f32 = 0;
        }
        else
        {
            if (tdif(sp_world->f4) >= sp_wep_attr->f4)
            {
                sp_world->f32++;
                if (sp_plot->f2 == sp_world->f32)
                    sp_world->f32 = 0;
                sp_world->f4 = ticker;
            }
        }
        if (sp_world->f18 != 0)
        {
            sp_world->f8 += 1;
            switch (sp_world->f18 - 1)
            {
            case 0:
                if (sp_world->f8 >= 12)
                {
                    sp_world->active = 2;
                    sp_world->f12 = 12;
                    sp_world->f18 = 2;
                }
                break;
            case 1:
                if (sp_world->f12 > 0)
                    goto hw2end;
                sp_world->active = 1;
                sp_world->f12 = 0;
                sp_world->f18 = 3;
                slot = getslot();
                attr = sp_wep_attr->f12;
                effect[slot].f16 = i;
                effect[slot].active = 1;
                effect[slot].f14 = attr;
                effect[slot].f26 = sp_world->f26 + sp_wep_attr->f22;
                effect[slot].f28 = sp_world->f28;
                effect[slot].f2 = 0;
                effect[slot].f32 = 0;
                effect[slot].f30 = 0;
                effect[slot].f12 = 0;
                effect[slot].f38 = sp_world->f38;
                effect[slot].f52 = 0;
                effect[slot].f42 = 2;
                effect[slot].f50 = 6;
                effect[slot].f43 = 0xff;
                process_voice(4);
hw2end:
                break;
            case 2:
                sp_world->f18 = 4;
                break;
            case 3:
                sp_world->active = 0;
                sp_world->f18 = 5;
                break;
            }
        }
        if (flag != 0)
        {
            if (sp_world->f18 == 5)
            {
                checkwid = spwid;
                checkdep = spdep;
                mancolis();
                if (hitq != 0 && hero.f0 != 0 && ishurt == 0)
                {
                    sp_world->active = 0;
                    game.f5a -= 2;
                    if (game.f5a < 0)
                        game.f5a = 0;
                    if (infin_energy != 0)
                        game.f5a = maxeng;
                    putenergy();
                    if (game.f5a == 0)
                    {
                        howdie = 3;
                        hero.f0 = 0;
                        game.f58--;
                        if (infin_lives != 0)
                            hero.f0 = 1;
                    }
                    else
                    {
                        manrow = 6;
                        reset_frame();
                        frate = 0xE;
                        hero.f0 = 2;
                        hero.f_c = 0x64;
                        jumping = 0;
                        ishurt = 1;
                        infli = 0;
                        hurtvel = 6;
                        tickvel = 0;
                        hurtdir = 3;
                        m_origy = hero.f1c;
                        m_pictrav = pictrav;
                        adscr = 0;
                        picsw = 1;
                        picam = 0;
                        picnum = 0;
                    }
                }
            }
            totb = sp_plot->f6;
            _AX = sp_world->f32 * totb;
            _DX = sp_plot->f8;
            _DX += _AX;
            spriteoff = _DX;
            worldoff = FP_OFF(sp_world);
            attroff = FP_OFF(sp_wep_attr);
            putlist();
            am_hero_weapon++;
            if (sp_world->f18 == 0)
                sp_world->f28 += 8;
        }
        hitq = 0;
        goto hwcheck;
hwnohit:
        flag = 0;
hwcheck:
        if (flag == 0 && (sp_world->f18 == 0 || sp_world->f28 > 0x9C))
            sp_world->active = 0;
hwnext:
        FP_OFF(sp_world) += 56;
    }
}

#pragma option -a

unsigned tdif(unsigned long start)
{
    return ticker - start;
}

unsigned filesize(FILE *f)
{
    long start;
    long size;

    start = ftell(f);
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, start, SEEK_SET);
    return size;
}

void fgetv(char *buf, FILE *f)
{
    int len;

    fgets(buf, 0xFE, f);
    len = strlen(buf);
    buf[len - 1] = 0;
}

extern int numarg;
extern char cline[10][0x52];
extern int pitchRange;
extern int which;
extern char far *numera;
extern int timewait;
extern struct sms adbeep;
void DSPClose(void);
void CloseWorx(void);

void main(int argc, char **argv)
{
    FILE *fp;
    char far *p;
    long size;
    int i;
    int j;
    int k;
    int flag;
    int n;
    char buf[0x52];

    fp = fopen("PIZZA.GAM", "rb");
    fread(&game, 0x11C, 1, fp);
    fclose(fp);
    MAXLEV = game.game_num;
    intr_num = game.intr_num_file;
    io_addx = game.io_addx_file;
    n = 1000;
    for (k = 1; k <= MAXLEV; k++)
    {
        bonusam[k] = n;
        n += 1000;
    }
    strcpy(levnames[1], "STRONGHOLD");
    strcpy(levnames[2], "THE ARENA");
    strcpy(levnames[3], "DUNGEONS");
    strcpy(levnames[4], "ROME 50BC");
    strcpy(levnames[5], "THE FORT");
    strcpy(levnames[6], "NIGHT GUARD");
    strcpy(levnames[7], "CHEF OF CADIZ");
    strcpy(levnames[8], "");
    strcpy(levnames[9], "THE CITY");
    strcpy(levnames[10], "");
    levorder[1] = 4;
    levorder[2] = 5;
    levorder[3] = 6;
    levorder[4] = 1;
    levorder[5] = 2;
    levorder[6] = 3;
    levorder[7] = 7;
    levorder[8] = 8;
    levorder[9] = 9;
    levorder[10] = 10;
    recmac = 0;
    playmac = 0;
    maclen = 0;
    timewait = 8;
    shareware = 0;
    strcpy(transtr, "");
    zpal[0] = 0;
    zpal[1] = 0;
    zpal[2] = 0;
    which = 0;
    infin_energy = 0;
    infin_lives = 0;
    infin_ammo = 0;
    is_adbeep = 0;
    loadef();
    loadmus();
    reload = 1;
    last_voice = -1;
    pitchRange = 1;
    smp = (struct smu far *)smu;
    sms = &adbeep;
    flag = 0;
    lib_open("GAME.LID");
    readfont();
    numarg = argc - 1;
    for (k = 1; k < argc; k++)
    {
        strcpy(cline[k - 1], argv[k]);
        strupr(cline[k - 1]);
    }
    if (numarg == 0)
        flag = 1;
    if (strcmp(cline[0], "DREAM") != 0)
        flag = 1;
    if (flag == 0)
    {
        strcpy(game_name, "PIZZA");
        curlev = atol(cline[1]);
    }
    if (numarg == 3)
    {
        strcpy(macname, cline[2]);
        if (curlev == 10)
        {
            printf("curlev : %d%s", curlev, macname);
            putchar(7);
            putchar(7);
        }
        if (strcmp(macname, "-R") == 0)
            recmac = 1;
        else
        {
            load_mac();
            playmac = 3;
        }
    }
    if (flag == 0)
        goto setup;
    if (flag == 2)
    {
        putchar(7);
        printf("Insufficient Memory!\n");
        getch();
        strcpy(mystr, "0 ");
        execl("PIZZA.EXE", "PIZZA.EXE", mystr, 0, 0);
    }
    else
    {
        putchar(7);
        printf("Please Execute PIZZA.EXE\n");
        exit(0);
    }
setup:
    for (i = 0; i <= 0xFF; i++)
        tablerow[i] = 0;
    tablerow[0x1E] = 'A';
    tablerow[0x30] = 'B';
    tablerow[0x2E] = 'C';
    tablerow[0x20] = 'D';
    tablerow[0x12] = 'E';
    tablerow[0x21] = 'F';
    tablerow[0x22] = 'G';
    tablerow[0x23] = 'H';
    tablerow[0x17] = 'I';
    tablerow[0x24] = 'J';
    tablerow[0x25] = 'K';
    tablerow[0x26] = 'L';
    tablerow[0x32] = 'M';
    tablerow[0x31] = 'N';
    tablerow[0x18] = 'O';
    tablerow[0x19] = 'P';
    tablerow[0x10] = 'Q';
    tablerow[0x13] = 'R';
    tablerow[0x1F] = 'S';
    tablerow[0x14] = 'T';
    tablerow[0x16] = 'U';
    tablerow[0x2F] = 'V';
    tablerow[0x11] = 'W';
    tablerow[0x2D] = 'X';
    tablerow[0x15] = 'Y';
    tablerow[0x2C] = 'Z';
    tablerow[0x1C] = '\r';
    initsps();
    initvars();
    for (j = 1; j <= 39; j++)
    {
        itoa(j, buf, 10);
        strcat(buf, ".MBI");
        if (!lib_find(buf))
            break;
        size = lib_file_len();
        movement[j - 1] = malloc(size);
        lib_read(movement[j - 1], size);
    }
    sl0_off = s_off_seg(MK_FP(_DS, 0xAD0));
    sl_seg = segv;
    bufpage = malloc(0xFA00);
    picbuf = malloc(0xFA00);
    segbuf = FP_SEG(bufpage);
    adcol = FP_OFF(bufpage);
    adcol += 32;
    key = 0;
    left = 0;
    right = 0;
    up = 0;
    down = 0;
    jump = 0;
    inst = 0;
    getinst();
    snd = 0;
    skhead = malloc(0x19E);
    numera = malloc(0x276);
    strip = malloc(84);
    p = numera;
    for (n = 0; n <= 9; n++)
    {
        numerals[n] = p;
        FP_OFF(p) += 63;
    }
    load_game();
    game.level = curlev;
    curlev = levorder[game.level];
    lib_find("PANEL.SP");
    lib_read(skhead, 0x19EL);
    lib_read(numera, 0x276L);
    setio();
    load_level();
    resio();
    if (game.blaster_on != 0)
    {
        DSPClose();
        CloseWorx();
    }
    if (playmac == 0)
    {
        game.score = oscore;
        save_game();
    }
    lib_close();
    execl("PIZZA.EXE", "PIZZA.EXE", transtr, 0, 0);
}

/* APPEND POINT: new functions go here, in reference order. */
