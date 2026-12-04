/*
 * TEXT3.C -- resource-library access (PIZZA).
 *
 * The module keeps a FILE * for the open library, the 32-bit offset of the
 * next resource header, and a 22-byte copy of the current header:
 *
 *     struct { char name[14]; long len; long pos; } reshead;
 *
 * Every routine is an ordinary C function; the far pointers and FILE *
 * arguments use the large-model defaults.  The reference segment name is
 * _TEXT3 (from -zC_TEXT3).
 */

#include <stdio.h>
#include <string.h>

extern long libseek;
extern struct resource_header {
    char name[14];
    long len;
    long pos;
} reshead;
extern FILE *libfp;

long lib_open(char *name)
{
    libfp = fopen(name, "rb+");
    if (!libfp)
        return -1L;
    return reshead.pos;
}

int lib_next(char *name)
{
    fseek(libfp, libseek, SEEK_SET);
    fread(&reshead, sizeof(reshead), 1, libfp);
    strcpy(name, reshead.name);
    if (name[0] == 0)
        return 0;
    libseek += sizeof(reshead);
    fseek(libfp, reshead.pos, SEEK_SET);
    return 1;
}

int lib_find(char *name)
{
    int found = 0;

    strupr(name);
    rewind(libfp);
    if (*name == '*') {
        fread(&reshead, sizeof(reshead), 1, libfp);
        strcpy(name, reshead.name);
        rewind(libfp);
        libseek = sizeof(reshead);
    }
    for (;;) {
        fread(&reshead, sizeof(reshead), 1, libfp);
        if (reshead.name[0] == 0) {
            found = 0;
            break;
        }
        if (!strcmp(name, reshead.name)) {
            found = 1;
            break;
        }
    }
    if (!found)
        return found;
    fseek(libfp, reshead.pos, SEEK_SET);
    return found;
}

void lib_close(void)
{
    if (libfp)
        fclose(libfp);
}

void lib_seek(long pos)
{
    fseek(libfp, pos, SEEK_SET);
}

long lib_pos(void)
{
    long pos;

    pos = ftell(libfp);
    return pos;
}

long lib_file_len(void)
{
    return reshead.len;
}

void lib_read(char *buf, unsigned len)
{
    fread(buf, len, 1, libfp);
}

void lib_write(char *buf, unsigned len)
{
    fwrite(buf, len, 1, libfp);
}
