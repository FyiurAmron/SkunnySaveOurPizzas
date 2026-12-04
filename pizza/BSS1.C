/* PIZZA uninitialised DGROUP fragment BSS1 (DGROUP 31B8h-31FEh).
 *
 * TEXT3's resource-library state, the joystick variables used by TEXT5, and
 * the WORX register-save area.  BCC lays _BSS out in reverse declaration
 * order, so the definitions run from the end of the fragment; every object
 * keeps its reference offset.  reshead includes the local header length and
 * position fields that the original assembler source labelled separately.
 */

#include <stdio.h>

struct resource_header {
    char name[14];
    long len;
    long pos;
};

char RSC_AREA[4];
unsigned WORX_ES;
unsigned WORX_DI;
unsigned WORX_DX;
unsigned WORX_BX;
unsigned WORX_AX;
unsigned button1;
unsigned button2;
unsigned noj;
unsigned j_centx;
unsigned j_centy;
unsigned datax;
unsigned datay;
unsigned leftx;
unsigned rightx;
unsigned upy;
unsigned downy;
char jup;
char jdown;
char jleft;
char jright;
FILE *libfp;
struct resource_header reshead;
long libseek;
