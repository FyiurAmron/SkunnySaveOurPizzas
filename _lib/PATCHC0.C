/*
 * PATCHC0.C -- build the reference 100-byte-stack startup source.
 *
 * The reference PIZZA/GAME executables use the normal Borland C++ 3.0
 * large-model startup code with a 100-byte _STACK segment.  The stock
 * BC++ 3.0 C0.ASM has 128 bytes; no shipped C0L.OBJ has 100.
 *
 * This program reads the official STARTUP\C0.ASM from the compiler
 * installation, checks that it is the stock 1991 source, changes only the
 * stack literal, and writes the result as a local C0.ASM.  TASM then
 * assembles that with the installation's RULES.ASI.  The compiler's stock
 * startup source is not copied into this source tree.
 *
 * Usage: PATCHC0 <stock C0.ASM> <output C0.ASM>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_C0_SIZE 60000L

static char *read_text(const char *name, long *size_out)
{
    FILE *fp;
    char *buf;
    long size;

    fp = fopen(name, "rb");
    if (fp == NULL) {
        fprintf(stderr, "PATCHC0: cannot open %s\n", name);
        return NULL;
    }
    if (fseek(fp, 0L, SEEK_END) != 0) {
        fprintf(stderr, "PATCHC0: cannot seek in %s\n", name);
        fclose(fp);
        return NULL;
    }
    size = ftell(fp);
    if (size <= 0L || size > MAX_C0_SIZE) {
        fprintf(stderr, "PATCHC0: %s is not a supported C0.ASM\n", name);
        fclose(fp);
        return NULL;
    }
    if (fseek(fp, 0L, SEEK_SET) != 0) {
        fprintf(stderr, "PATCHC0: cannot rewind %s\n", name);
        fclose(fp);
        return NULL;
    }
    buf = (char *)malloc((size_t)size + 1);
    if (buf == NULL) {
        fprintf(stderr, "PATCHC0: out of memory\n");
        fclose(fp);
        return NULL;
    }
    if (fread(buf, 1, (size_t)size, fp) != (size_t)size) {
        fprintf(stderr, "PATCHC0: cannot read %s\n", name);
        free(buf);
        fclose(fp);
        return NULL;
    }
    fclose(fp);
    buf[size] = '\0';
    *size_out = size;
    return buf;
}

static int write_text(const char *name, const char *buf, long size)
{
    FILE *fp;

    fp = fopen(name, "wb");
    if (fp == NULL) {
        fprintf(stderr, "PATCHC0: cannot write %s\n", name);
        return 0;
    }
    if (fwrite(buf, 1, (size_t)size, fp) != (size_t)size) {
        fprintf(stderr, "PATCHC0: cannot write %s\n", name);
        fclose(fp);
        return 0;
    }
    if (fclose(fp) != 0) {
        fprintf(stderr, "PATCHC0: cannot close %s\n", name);
        return 0;
    }
    return 1;
}

int main(int argc, char **argv)
{
    char *buf;
    char *stack;
    char *comment;
    long size;

    if (argc != 3) {
        fprintf(stderr, "Usage: PATCHC0 <stock C0.ASM> <output C0.ASM>\n");
        return 1;
    }

    buf = read_text(argv[1], &size);
    if (buf == NULL)
        return 1;

    stack = strstr(buf, "db      128 dup(?)");
    if (stack == NULL) {
        fprintf(stderr, "PATCHC0: stock stack definition not found in %s\n",
                argv[1]);
        free(buf);
        return 1;
    }
    if (strstr(stack + 1, "db      128 dup(?)") != NULL) {
        fprintf(stderr, "PATCHC0: multiple stack definitions in %s\n",
                argv[1]);
        free(buf);
        return 1;
    }
    comment = strstr(stack, ";minimum stack size");
    if (comment == NULL || comment - stack > 80) {
        fprintf(stderr, "PATCHC0: unexpected stack definition in %s\n",
                argv[1]);
        free(buf);
        return 1;
    }

    stack[8] = '1';
    stack[9] = '0';
    stack[10] = '0';

    if (!write_text(argv[2], buf, size)) {
        free(buf);
        return 1;
    }
    free(buf);
    printf("PATCHC0: wrote 100-byte stack startup to %s\n", argv[2]);
    return 0;
}
