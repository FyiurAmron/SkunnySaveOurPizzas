/* GAME uninitialised DGROUP fragment GAMEBSS (DGROUP 0AD0h-D3F0h).
 *
 * Game state, sprite tables, level data and the WORX/C runtime variables.
 * BCC lays _BSS out in reverse declaration order, so the definitions are
 * listed from the end of the fragment; each initialiser-less declaration
 * keeps its reference offset.  messages, numptr and levtab are file-local
 * storage; TEXT1.C addresses their bytes through adjacent public blocks.
 */

unsigned long RSC_AREA;  /* 0xd3ec, dword */
unsigned WORX_ES;  /* 0xd3ea, word */
unsigned WORX_DI;  /* 0xd3e8, word */
unsigned WORX_DX;  /* 0xd3e6, word */
unsigned WORX_BX;  /* 0xd3e4, word */
unsigned WORX_AX;  /* 0xd3e2, word */
unsigned button1;  /* 0xd3e0, word */
unsigned button2;  /* 0xd3de, word */
unsigned noj;  /* 0xd3dc, word */
unsigned j_centx;  /* 0xd3da, word */
unsigned j_centy;  /* 0xd3d8, word */
unsigned datax;  /* 0xd3d6, word */
unsigned datay;  /* 0xd3d4, word */
unsigned leftx;  /* 0xd3d2, word */
unsigned rightx;  /* 0xd3d0, word */
unsigned upy;  /* 0xd3ce, word */
unsigned downy;  /* 0xd3cc, word */
char jup;  /* 0xd3cb, byte */
char jdown;  /* 0xd3ca, byte */
char jleft;  /* 0xd3c9, byte */
char jright;  /* 0xd3c8, byte */
unsigned long libfp;  /* 0xd3c4, dword */
char reshead[22];  /* 0xd3ae, 22 bytes */
unsigned long libseek;  /* 0xd3aa, dword */
unsigned long ticker;  /* 0xd3a6, dword */
char game[284];  /* 0xd28a, 284 bytes */
char game_level[1584];  /* 0xcc5a, 1584 bytes */
static char levtab[72];  /* 0xcc12, 72 bytes; C alias, tail of the library header buffer */
char libhead[1272];  /* 0xc71a, 1272 bytes */
unsigned long splot;  /* 0xc716, dword */
unsigned long sav0;  /* 0xc712, dword */
unsigned long sav1;  /* 0xc70e, dword */
char hero[56];  /* 0xc6d6, 56 bytes */
char enemy[2800];  /* 0xbbe6, 2800 bytes */
char pickup[3920];  /* 0xac96, 3920 bytes */
char weapon[896];  /* 0xa916, 896 bytes */
char effect[1120];  /* 0xa4b6, 1120 bytes */
char herowep[896];  /* 0xa136, 896 bytes */
char util[1120];  /* 0x9cd6, 1120 bytes */
char wblock[1160];  /* 0x984e, 1160 bytes */
char enemyat[2000];  /* 0x907e, 2000 bytes */
char wepat[1120];  /* 0x8c1e, 1120 bytes */
char effectat[400];  /* 0x8a8e, 400 bytes */
char pickupat[960];  /* 0x86ce, 960 bytes */
char utilat[640];  /* 0x844e, 640 bytes */
char heroat[1360];  /* 0x7efe, 1360 bytes */
unsigned num0;  /* 0x7efc, word */
unsigned num1;  /* 0x7efa, word */
char librec[120];  /* 0x7e82, 120 bytes */
char sp_info_hero[3600];  /* 0x7072, 3600 bytes */
char sp_info_weapon[3600];  /* 0x6262, 3600 bytes */
char sp_info_effect[3600];  /* 0x5452, 3600 bytes */
char sp_info_enemy[3600];  /* 0x4642, 3600 bytes */
char sp_info_pickup[3600];  /* 0x3832, 3600 bytes */
char sp_info_util[3600];  /* 0x2a22, 3600 bytes */
unsigned long sp_ptr;  /* 0x2a1e, dword */
unsigned long sp_plot;  /* 0x2a1a, dword */
unsigned long sp_ene_attr;  /* 0x2a16, dword */
unsigned long sp_pic_attr;  /* 0x2a12, dword */
unsigned long sp_world;  /* 0x2a0e, dword */
unsigned long spc_world;  /* 0x2a0a, dword */
unsigned long spa_world;  /* 0x2a06, dword */
unsigned long sp_insert;  /* 0x2a02, dword */
unsigned long sp_efe_attr;  /* 0x29fe, dword */
unsigned long sp_wep_attr;  /* 0x29fa, dword */
unsigned long sp_hero_attr;  /* 0x29f6, dword */
unsigned long sp_util_attr;  /* 0x29f2, dword */
unsigned long w_ptr;  /* 0x29ee, dword */
unsigned numinlis;  /* 0x29ec, word */
unsigned numsprites;  /* 0x29ea, word */
unsigned endgame;  /* 0x29e8, word */
unsigned endlev;  /* 0x29e6, word */
unsigned startgame;  /* 0x29e4, word */
unsigned whichlev;  /* 0x29e2, word */
unsigned quitgame;  /* 0x29e0, word */
unsigned virtx;  /* 0x29de, word */
unsigned mapx;  /* 0x29dc, word */
unsigned mapy;  /* 0x29da, word */
unsigned scrollx;  /* 0x29d8, word */
unsigned scrolly;  /* 0x29d6, word */
unsigned mapwid;  /* 0x29d4, word */
unsigned mapdep;  /* 0x29d2, word */
unsigned mapchkx;  /* 0x29d0, word */
unsigned c_offs;  /* 0x29ce, word */
unsigned c_offend;  /* 0x29cc, word */
unsigned offs;  /* 0x29ca, word */
unsigned pelpan;  /* 0x29c8, word */
unsigned mapendx;  /* 0x29c6, word */
unsigned offend;  /* 0x29c4, word */
unsigned mapix;  /* 0x29c2, word */
unsigned omapx;  /* 0x29c0, word */
unsigned mapstartx;  /* 0x29be, word */
unsigned mapendx0;  /* 0x29bc, word */
unsigned mapendx1;  /* 0x29ba, word */
unsigned mapix0;  /* 0x29b8, word */
unsigned mapix1;  /* 0x29b6, word */
unsigned long blockp0;  /* 0x29b2, dword */
unsigned long blockp1;  /* 0x29ae, dword */
unsigned pageno;  /* 0x29ac, word */
char pal1[768];  /* 0x26ac, 768 bytes */
unsigned long map_block;  /* 0x26a8, dword */
unsigned long map_edge;  /* 0x26a4, dword */
unsigned long map_restrict;  /* 0x26a0, dword */
unsigned long map_data_block;  /* 0x269c, dword */
unsigned long hero_data;  /* 0x2698, dword */
unsigned long pickup_data;  /* 0x2694, dword */
unsigned long enemy_data;  /* 0x2690, dword */
unsigned long util_data;  /* 0x268c, dword */
unsigned long effect_data;  /* 0x2688, dword */
unsigned long weapon_data;  /* 0x2684, dword */
unsigned long font1_data;  /* 0x2680, dword */
unsigned long font2_data;  /* 0x267c, dword */
unsigned long font3_data;  /* 0x2678, dword */
unsigned long beeper_sounds;  /* 0x2674, dword */
unsigned long adlib_sounds;  /* 0x2670, dword */
unsigned long sb_effects;  /* 0x266c, dword */
unsigned long adlib_music;  /* 0x2668, dword */
unsigned long spriteptr;  /* 0x2664, dword */
unsigned beeper_sounds_seg;  /* 0x2662, word */
unsigned beeper_sounds_off;  /* 0x2660, word */
unsigned adlib_sounds_seg;  /* 0x265e, word */
unsigned adlib_sounds_off;  /* 0x265c, word */
unsigned sb_effects_seg;  /* 0x265a, word */
unsigned sb_effects_off;  /* 0x2658, word */
unsigned adlib_music_seg;  /* 0x2656, word */
unsigned adlib_music_off;  /* 0x2654, word */
unsigned map_block_seg;  /* 0x2652, word */
unsigned map_block_off;  /* 0x2650, word */
unsigned map_edge_seg;  /* 0x264e, word */
unsigned map_edge_off;  /* 0x264c, word */
unsigned map_restrict_seg;  /* 0x264a, word */
unsigned map_restrict_off;  /* 0x2648, word */
unsigned map_data_block_seg;  /* 0x2646, word */
unsigned map_data_block_off;  /* 0x2644, word */
unsigned hero_data_seg;  /* 0x2642, word */
unsigned hero_data_off;  /* 0x2640, word */
unsigned pickup_data_seg;  /* 0x263e, word */
unsigned pickup_data_off;  /* 0x263c, word */
unsigned enemy_data_seg;  /* 0x263a, word */
unsigned enemy_data_off;  /* 0x2638, word */
unsigned effect_data_seg;  /* 0x2636, word */
unsigned effect_data_off;  /* 0x2634, word */
unsigned weapon_data_seg;  /* 0x2632, word */
unsigned weapon_data_off;  /* 0x2630, word */
unsigned util_data_seg;  /* 0x262e, word */
unsigned util_data_off;  /* 0x262c, word */
unsigned font1_data_seg;  /* 0x262a, word */
unsigned font1_data_off;  /* 0x2628, word */
unsigned font2_data_seg;  /* 0x2626, word */
unsigned font2_data_off;  /* 0x2624, word */
unsigned font3_data_seg;  /* 0x2622, word */
unsigned font3_data_off;  /* 0x2620, word */
unsigned segv;  /* 0x261e, word */
unsigned long blockp;  /* 0x261a, dword */
unsigned long c_blockp;  /* 0x2616, dword */
unsigned long screenpoint;  /* 0x2612, dword */
unsigned map_row_size;  /* 0x2610, word */
unsigned librec_numdef;  /* 0x260e, word */
unsigned hero_numdef;  /* 0x260c, word */
unsigned effect_numdef;  /* 0x260a, word */
unsigned weapon_numdef;  /* 0x2608, word */
unsigned enemy_numdef;  /* 0x2606, word */
unsigned pickup_numdef;  /* 0x2604, word */
unsigned util_numdef;  /* 0x2602, word */
unsigned num_index_hero;  /* 0x2600, word */
unsigned num_index_weapon;  /* 0x25fe, word */
unsigned num_index_pickup;  /* 0x25fc, word */
unsigned num_index_enemy;  /* 0x25fa, word */
unsigned num_index_effect;  /* 0x25f8, word */
unsigned num_index_block;  /* 0x25f6, word */
unsigned num_index_util;  /* 0x25f4, word */
unsigned pg;  /* 0x25f2, word */
unsigned intimer;  /* 0x25f0, word */
unsigned elapmov;  /* 0x25ee, word */
unsigned elapgame;  /* 0x25ec, word */
unsigned fsw;  /* 0x25ea, word */
unsigned numlib;  /* 0x25e8, word */
unsigned inkeyb;  /* 0x25e6, word */
unsigned oldseg1;  /* 0x25e4, word */
unsigned oldoff1;  /* 0x25e2, word */
unsigned oldseg2;  /* 0x25e0, word */
unsigned oldoff2;  /* 0x25de, word */
unsigned widmap;  /* 0x25dc, word */
unsigned depmap;  /* 0x25da, word */
unsigned hitq;  /* 0x25d8, word */
unsigned checkx;  /* 0x25d6, word */
unsigned checky;  /* 0x25d4, word */
unsigned spwid;  /* 0x25d2, word */
unsigned spwid4;  /* 0x25d0, word */
unsigned spdep;  /* 0x25ce, word */
unsigned mx;  /* 0x25cc, word */
unsigned my;  /* 0x25ca, word */
unsigned mwid;  /* 0x25c8, word */
unsigned mdep;  /* 0x25c6, word */
unsigned checkwid;  /* 0x25c4, word */
unsigned checkdep;  /* 0x25c2, word */
unsigned ela;  /* 0x25c0, word */
unsigned edgewid;  /* 0x25be, word */
unsigned edgedep;  /* 0x25bc, word */
unsigned iter;  /* 0x25ba, word */
unsigned stpval;  /* 0x25b8, word */
unsigned stloop;  /* 0x25b6, word */
unsigned etloop;  /* 0x25b4, word */
unsigned curlev;  /* 0x25b2, word */
unsigned roady;  /* 0x25b0, word */
char stp2;  /* 0x25af, byte */
char wepnum;  /* 0x25ae, byte */
char cmval;  /* 0x25ad, byte */
char loopnum;  /* 0x25ac, byte */
char movement[160];  /* 0x250c, 160 bytes */
char key;  /* 0x250b, byte */
char left;  /* 0x250a, byte */
char right;  /* 0x2509, byte */
char up;  /* 0x2508, byte */
char down;  /* 0x2507, byte */
char fire1;  /* 0x2506, byte */
char fire2;  /* 0x2505, byte */
char jump;  /* 0x2504, byte */
unsigned minval;  /* 0x2502, word */
unsigned maxval;  /* 0x2500, word */
unsigned clockr;  /* 0x24fe, word */
unsigned bonusr;  /* 0x24fc, word */
unsigned noproc;  /* 0x24fa, word */
unsigned b_picx;  /* 0x24f8, word */
unsigned b_picy;  /* 0x24f6, word */
unsigned infli;  /* 0x24f4, word */
unsigned firstgo;  /* 0x24f2, word */
unsigned shareware;  /* 0x24f0, word */
unsigned MAXLEV;  /* 0x24ee, word */
unsigned howdie;  /* 0x24ec, word */
unsigned reloop;  /* 0x24ea, word */
unsigned is_voice;  /* 0x24e8, word */
unsigned timewait;  /* 0x24e6, word */
unsigned m_origy;  /* 0x24e4, word */
unsigned m_pictrav;  /* 0x24e2, word */
unsigned specam;  /* 0x24e0, word */
unsigned lastpos;  /* 0x24de, word */
char numerals[40];  /* 0x24b6, 40 bytes */
char current_vol[12];  /* 0x24aa, 12 bytes */
char save_vol[12];  /* 0x249e, 12 bytes */
unsigned adscr;  /* 0x249c, word */
unsigned reload;  /* 0x249a, word */
unsigned rolon;  /* 0x2498, word */
unsigned firstright;  /* 0x2496, word */
unsigned firstleft;  /* 0x2494, word */
unsigned ishurt;  /* 0x2492, word */
unsigned hurtdir;  /* 0x2490, word */
unsigned hurtvel;  /* 0x248e, word */
unsigned trigdoor;  /* 0x248c, word */
unsigned chef_eng;  /* 0x248a, word */
unsigned long oscore;  /* 0x2486, dword */
unsigned long tickb;  /* 0x2482, dword */
unsigned long macptr;  /* 0x247e, dword */
unsigned long macp;  /* 0x247a, dword */
unsigned long strip;  /* 0x2476, dword */
unsigned maxeng;  /* 0x2474, word */
unsigned maxlives;  /* 0x2472, word */
unsigned itercom;  /* 0x2470, word */
unsigned recmac;  /* 0x246e, word */
unsigned playmac;  /* 0x246c, word */
unsigned maclen;  /* 0x246a, word */
unsigned maco;  /* 0x2468, word */
unsigned savdie;  /* 0x2466, word */
unsigned m_orig;  /* 0x2464, word */
unsigned bval;  /* 0x2462, word */
unsigned boldval;  /* 0x2460, word */
unsigned gotitem;  /* 0x245e, word */
unsigned origx;  /* 0x245c, word */
unsigned teetfoot;  /* 0x245a, word */
unsigned bubsw;  /* 0x2458, word */
unsigned wdoor;  /* 0x2456, word */
unsigned bubnum;  /* 0x2454, word */
unsigned ampic;  /* 0x2452, word */
unsigned wpic;  /* 0x2450, word */
unsigned pictype;  /* 0x244e, word */
unsigned icon_idx;  /* 0x244c, word */
unsigned bubwid;  /* 0x244a, word */
unsigned bubdep;  /* 0x2448, word */
char digbin[11];  /* 0x243d, 11 bytes */
char zpal[3];  /* 0x243a, 3 bytes */
unsigned long digptr;  /* 0x2436, dword */
unsigned long digttr;  /* 0x2432, dword */
unsigned long numera;  /* 0x242e, dword */
unsigned addrblock;  /* 0x242c, word */
unsigned oldaddrblock;  /* 0x242a, word */
char macname[14];  /* 0x241c, 14 bytes */
static char numptr[38];  /* 0x23f6, 38 bytes; C alias */
char bonusam[2];  /* 0x23f4, 2 bytes */
unsigned is_adbeep;  /* 0x23f2, word */
unsigned b_pic;  /* 0x23f0, word */
unsigned long genclock;  /* 0x23ec, dword */
unsigned lrow;  /* 0x23ea, word */
unsigned origtrav;  /* 0x23e8, word */
unsigned sfreqs;  /* 0x23e6, word */
unsigned skx;  /* 0x23e4, word */
unsigned sky;  /* 0x23e2, word */
unsigned norm;  /* 0x23e0, word */
unsigned holdit;  /* 0x23de, word */
unsigned sfl;  /* 0x23dc, word */
unsigned sfy;  /* 0x23da, word */
char widff[80];  /* 0x238a, 80 bytes */
unsigned killman;  /* 0x2388, word */
unsigned volume_flag;  /* 0x2386, word */
unsigned picsw;  /* 0x2384, word */
unsigned picnum;  /* 0x2382, word */
unsigned picam;  /* 0x2380, word */
char mess[336];  /* 0x2230, 336 bytes */
static char messages[28];  /* 0x2214, 28 bytes; C alias, tail of _levorder */
char levorder[12];  /* 0x2208, 12 bytes */
char levnames[800];  /* 0x1ee8, 800 bytes */
unsigned long inst;  /* 0x1ee4, dword */
unsigned long skhead;  /* 0x1ee0, dword */
unsigned which;  /* 0x1ede, word */
char picbufs[16];  /* 0x1ece, 16 bytes */
unsigned long spt;  /* 0x1eca, dword */
unsigned long tickmus;  /* 0x1ec6, dword */
unsigned long tickvel;  /* 0x1ec2, dword */
unsigned long chan1;  /* 0x1ebe, dword */
unsigned long chan2;  /* 0x1eba, dword */
unsigned long chan3;  /* 0x1eb6, dword */
unsigned long chan4;  /* 0x1eb2, dword */
unsigned hitleft;  /* 0x1eb0, word */
unsigned hitright;  /* 0x1eae, word */
unsigned hitdown;  /* 0x1eac, word */
unsigned hitup;  /* 0x1eaa, word */
unsigned isfire;  /* 0x1ea8, word */
unsigned isjump;  /* 0x1ea6, word */
unsigned efy;  /* 0x1ea4, word */
unsigned efvel;  /* 0x1ea2, word */
unsigned efnum;  /* 0x1ea0, word */
unsigned savrow;  /* 0x1e9e, word */
unsigned savidx;  /* 0x1e9c, word */
unsigned savdir;  /* 0x1e9a, word */
unsigned rgsw;  /* 0x1e98, word */
unsigned numt;  /* 0x1e96, word */
unsigned hitdoor;  /* 0x1e94, word */
unsigned wutil;  /* 0x1e92, word */
unsigned cur_util;  /* 0x1e90, word */
unsigned xmov;  /* 0x1e8e, word */
unsigned ymov;  /* 0x1e8c, word */
unsigned xdir;  /* 0x1e8a, word */
unsigned ydir;  /* 0x1e88, word */
unsigned am;  /* 0x1e86, word */
unsigned onplat;  /* 0x1e84, word */
unsigned samp;  /* 0x1e82, word */
unsigned acti;  /* 0x1e80, word */
unsigned upush;  /* 0x1e7e, word */
unsigned utx;  /* 0x1e7c, word */
unsigned uty;  /* 0x1e7a, word */
unsigned uwid;  /* 0x1e78, word */
unsigned udep;  /* 0x1e76, word */
unsigned utype;  /* 0x1e74, word */
unsigned utofx;  /* 0x1e72, word */
unsigned utofy;  /* 0x1e70, word */
unsigned utwid;  /* 0x1e6e, word */
unsigned umov;  /* 0x1e6c, word */
unsigned widrow;  /* 0x1e6a, word */
unsigned adcol;  /* 0x1e68, word */
unsigned adpic;  /* 0x1e66, word */
unsigned efaddr;  /* 0x1e64, word */
unsigned parax;  /* 0x1e62, word */
unsigned scroller;  /* 0x1e60, word */
unsigned scrollerx;  /* 0x1e5e, word */
unsigned scrollery;  /* 0x1e5c, word */
unsigned edge_row_size;  /* 0x1e5a, word */
unsigned teetering;  /* 0x1e58, word */
unsigned velx;  /* 0x1e56, word */
unsigned slody;  /* 0x1e54, word */
unsigned dkey;  /* 0x1e52, word */
unsigned vely;  /* 0x1e50, word */
unsigned lkey;  /* 0x1e4e, word */
unsigned velfal;  /* 0x1e4c, word */
unsigned veljump;  /* 0x1e4a, word */
unsigned itery;  /* 0x1e48, word */
unsigned itern;  /* 0x1e46, word */
unsigned mdir;  /* 0x1e44, word */
unsigned velmanx;  /* 0x1e42, word */
unsigned velmus;  /* 0x1e40, word */
unsigned musrate;  /* 0x1e3e, word */
unsigned snd;  /* 0x1e3c, word */
unsigned last_voice;  /* 0x1e3a, word */
unsigned myhitx;  /* 0x1e38, word */
unsigned myhity;  /* 0x1e36, word */
unsigned inmovx;  /* 0x1e34, word */
unsigned incrx;  /* 0x1e32, word */
unsigned incry;  /* 0x1e30, word */
unsigned inmovy;  /* 0x1e2e, word */
unsigned pictrav;  /* 0x1e2c, word */
unsigned intr_num;  /* 0x1e2a, word */
unsigned voice_status;  /* 0x1e28, word */
unsigned io_addx;  /* 0x1e26, word */
unsigned pitchRange;  /* 0x1e24, word */
unsigned note;  /* 0x1e22, word */
unsigned long dazeclock;  /* 0x1e1e, dword */
char smvoice[192];  /* 0x1d5e, 192 bytes */
char smu[140];  /* 0x1cd2, 140 bytes */
char adbeep[14];  /* 0x1cc4, 14 bytes */
unsigned long smp;  /* 0x1cc0, dword */
unsigned long sms;  /* 0x1cbc, dword */
char tablerow[256];  /* 0x1bbc, 256 bytes */
char ptype;  /* 0x1bbb, byte */
char filename[16];  /* 0x1bab, 16 bytes */
char game_name[16];  /* 0x1b9b, 16 bytes */
char mapfile[16];  /* 0x1b8b, 16 bytes */
char compon[16];  /* 0x1b7b, 16 bytes */
char numstr[81];  /* 0x1b2a, 81 bytes */
char mystr[81];  /* 0x1ad9, 81 bytes */
char transtr[20];  /* 0x1ac5, 20 bytes */
char scorestr[20];  /* 0x1ab1, 20 bytes */
char scoretmp[20];  /* 0x1a9d, 20 bytes */
char stomp;  /* 0x1a9c, byte */
unsigned long myp;  /* 0x1a98, dword */
unsigned long bigfontdata;  /* 0x1a94, dword */
char bfontptr[200];  /* 0x19cc, 200 bytes */
unsigned long buf;  /* 0x19c8, dword */
unsigned long bufpage;  /* 0x19c4, dword */
unsigned long picbuf;  /* 0x19c0, dword */
unsigned fsa;  /* 0x19be, word */
unsigned sizbuf;  /* 0x19bc, word */
unsigned segbuf;  /* 0x19ba, word */
unsigned worldoff;  /* 0x19b8, word */
unsigned attroff;  /* 0x19b6, word */
unsigned taboff;  /* 0x19b4, word */
unsigned efin;  /* 0x19b2, word */
unsigned allowjump;  /* 0x19b0, word */
unsigned difx;  /* 0x19ae, word */
unsigned mylen;  /* 0x19ac, word */
unsigned finlev;  /* 0x19aa, word */
unsigned adx;  /* 0x19a8, word */
unsigned infin_energy;  /* 0x19a6, word */
unsigned infin_ammo;  /* 0x19a4, word */
unsigned infin_lives;  /* 0x19a2, word */
unsigned fkey;  /* 0x19a0, word */
unsigned lp;  /* 0x199e, word */
unsigned manrow;  /* 0x199c, word */
unsigned moldx;  /* 0x199a, word */
unsigned moldy;  /* 0x1998, word */
unsigned newid;  /* 0x1996, word */
unsigned fadesw;  /* 0x1994, word */
unsigned topy;  /* 0x1992, word */
unsigned travel;  /* 0x1990, word */
unsigned bouncing;  /* 0x198e, word */
unsigned freeze;  /* 0x198c, word */
unsigned hold;  /* 0x198a, word */
unsigned topx;  /* 0x1988, word */
unsigned long tim;  /* 0x1984, dword */
unsigned long seq;  /* 0x1980, dword */
unsigned rate;  /* 0x197e, word */
unsigned hertz;  /* 0x197c, word */
unsigned am_enemy;  /* 0x197a, word */
unsigned am_hero;  /* 0x1978, word */
unsigned am_weapon;  /* 0x1976, word */
unsigned am_hero_weapon;  /* 0x1974, word */
unsigned am_pickup;  /* 0x1972, word */
unsigned am_util;  /* 0x1970, word */
unsigned start_util;  /* 0x196e, word */
unsigned start_pickup;  /* 0x196c, word */
unsigned start_enemy;  /* 0x196a, word */
unsigned start_hero;  /* 0x1968, word */
unsigned start_hero_weapon;  /* 0x1966, word */
unsigned start_weapon;  /* 0x1964, word */
unsigned long l_ptr;  /* 0x1960, dword */
unsigned long l_ptrm;  /* 0x195c, dword */
unsigned killsw;  /* 0x195a, word */
unsigned idlesw;  /* 0x1958, word */
unsigned hurt;  /* 0x1956, word */
unsigned hurtsw;  /* 0x1954, word */
unsigned velad;  /* 0x1952, word */
unsigned idleclock;  /* 0x1950, word */
unsigned minx;  /* 0x194e, word */
unsigned maxx;  /* 0x194c, word */
unsigned skundep;  /* 0x194a, word */
unsigned skunwid;  /* 0x1948, word */
unsigned maxmanx;  /* 0x1946, word */
unsigned plt;  /* 0x1944, word */
unsigned mv;  /* 0x1942, word */
unsigned c_off;  /* 0x1940, word */
unsigned vel;  /* 0x193e, word */
unsigned frate;  /* 0x193c, word */
unsigned widx;  /* 0x193a, word */
unsigned mantrav;  /* 0x1938, word */
unsigned omanx;  /* 0x1936, word */
unsigned jumping;  /* 0x1934, word */
unsigned bjump;  /* 0x1932, word */
unsigned mantravy;  /* 0x1930, word */
unsigned noframe;  /* 0x192e, word */
unsigned falling;  /* 0x192c, word */
unsigned pause;  /* 0x192a, word */
unsigned fi1;  /* 0x1928, word */
unsigned fi2;  /* 0x1926, word */
unsigned blks;  /* 0x1924, word */
unsigned maxmapx;  /* 0x1922, word */
unsigned pgx;  /* 0x1920, word */
unsigned sx;  /* 0x191e, word */
unsigned sy;  /* 0x191c, word */
unsigned totb;  /* 0x191a, word */
unsigned nomov;  /* 0x1918, word */
unsigned sty;  /* 0x1916, word */
unsigned maxmapy;  /* 0x1914, word */
unsigned plis;  /* 0x1912, word */
unsigned psav;  /* 0x1910, word */
unsigned sl_seg;  /* 0x190e, word */
unsigned sl0_off;  /* 0x190c, word */
unsigned spriteseg;  /* 0x190a, word */
unsigned spriteoff;  /* 0x1908, word */
unsigned segmap;  /* 0x1906, word */
unsigned long num;  /* 0x1902, dword */
unsigned long smap;  /* 0x18fe, dword */
unsigned long baddr;  /* 0x18fa, dword */
unsigned long savbad;  /* 0x18f6, dword */
char cline[820];  /* 0x15c2, 820 bytes */
unsigned numarg;  /* 0x15c0, word */
char plotlis0[2800];  /* 0x0ad0, 2800 bytes */

