/* GAME library-extension data (DGROUP 0094h-00F0h).
 *
 * The library loader appends these suffixes to the game name.  Each string
 * carries its trailing NUL plus one pad byte so the next entry keeps the
 * reference offset.  op_tab and vochdr are aliases addressed directly by the
 * build, so they stay file-local and add no public symbols.
 */

unsigned int data_add = 0;
char BADLIB[6] = ".LEN";
char EFLIB[6] = ".LEF";
char HEROLIB[6] = ".LHE";
char BLOCKLIB[6] = ".LBL";
char PICLIB[6] = ".LPI";
char PICKUPLIB[6] = ".LPP";
char UTIL[6] = ".LSO";
char WEPLIB[6] = ".LWE";

static unsigned char op_tab[9] = {0, 1, 2, 8, 9, 10, 16, 17, 18};
static unsigned char op_tab_pad = 0;

unsigned int swid1 = 0x12;
unsigned int swid2 = 0x26;
unsigned int swid3 = 0x22;

static unsigned char vochdr[26] = {
    'C', 'r', 'e', 'a', 't', 'i', 'v', 'e', ' ', 'V', 'o', 'i', 'c',
    'e', ' ', 'F', 'i', 'l', 'e', 0x1A,
    0x1A, 0x00, 0x0A, 0x01, 0x29, 0x11,
};
