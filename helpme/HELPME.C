/*
 * HELPME.C - Sound Blaster setup helper (reconstructed source)
 *
 * Shows HELPME.TXT in a cursor-key scrolling viewer written straight to
 * text-mode video memory, then optionally lets the user change the Sound
 * Blaster interrupt and I/O address stored in the game's *.GAM file.
 *
 * Reproduces HELPME.EXE byte-for-byte with Borland C++ 3.00 / TLINK 5.0:
 *
 *     bcc -ml -f- -G -r- -k- helpme.c
 *
 * Notes on odd-looking constructs (all needed for an exact match):
 *   - Uninitialised globals are laid out by BC in REVERSE declaration
 *     order, so they are declared back to front here.
 *   - unused_a / unused_b take up space in the original image.
 *   - (atoi)(...) bypasses the atoi->atol macro in BC's stdlib.h.
 *   - printf (not puts) is used for message output.
 *   - read_game_cfg(game_file) is called once before game_file is set;
 *     that is what the original binary does.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <dos.h>
#include <dir.h>

int text_attr = 0x1e;
int status_attr = 0x70;

char game_file[100];
struct {
    char pad1[0x68];
    int modified;
    char pad2[4];
    int irq;
    int io;
    char pad3[0x11c - 0x72];
} game_cfg;
FILE *text_fp;
char status_line[100];
char *text_lines[1000];
char far *video_mem;
int key_right, key_left, key_up, key_down, key_pgup, key_pgdn, key_home, key_end;
int max_top_line;
int unused_b;
int line_count;
int top_line;
int prompt_y;
int prompt_x;
int unused_a;
int entered_value;

void read_game_cfg(char *name)
{
    FILE *f;
    f = fopen(name, "rb");
    fread(&game_cfg, 0x11c, 1, f);
    fclose(f);
}

void write_game_cfg(char *name)
{
    FILE *f;
    f = fopen(name, "rb+");
    fwrite(&game_cfg, 0x11c, 1, f);
    fclose(f);
}

char *ltrim(char *s)
{
    char *p;
    p = s;
    if (*p != ' ')
        return p;
    while (*++p == ' ')
        ;
    return p;
}

char *rtrim(char *s)
{
    int i, len;
    char buf[256];
    strcpy(buf, s);
    len = strlen(buf);
    i = len;
    for (; i >= 1; i--) {
        if (buf[i - 1] == ' ')
            buf[i - 1] = 0;
        else
            break;
    }
    return buf;
}

void flush_keyboard(void)
{
    for (;;) {
        if (!kbhit())
            break;
        getch();
    }
}

void put_text_at(int row, int col, int attr, char *str)
{
    int i, len;
    char far *vp;
    char *orig;
    orig = str;
    vp = video_mem;
    i = row * 160 - 160;
    i += col * 2 - 2;
    vp += i;
    len = strlen(str);
    for (i = 1; i <= len; i++) {
        *vp++ = *str++;
        *vp++ = attr;
    }
    str = orig;
}

int file_exists(char *name)
{
    FILE *f;
    f = fopen(name, "rb");
    if (f == NULL)
        return 0;
    else
        fclose(f);
    return -1;
}

void read_line(char *buf, FILE *f)
{
    int len;
    fgets(buf, 254, f);
    len = strlen(buf);
    buf[len - 1] = 0;
}

void load_text_file(char *name)
{
    char buf[256];
    text_fp = fopen(name, "rt");
    text_lines[0] = malloc(2);
    line_count = 0;
    for (;;) {
        read_line(buf, text_fp);
        if (feof(text_fp))
            break;
        if (buf[0] == 0) {
            buf[0] = ' ';
            buf[1] = 0;
        }
        line_count++;
        text_lines[line_count] = malloc(strlen(buf) + 1);
        strcpy(text_lines[line_count], buf);
    }
    fclose(text_fp);
}

void draw_screen(void)
{
    int i, ln, row, col;
    char buf[90];
    ln = top_line;
    row = 1;
    col = 1;
    for (i = 1; i <= 0x17; i++) {
        if (ln <= line_count)
            strcpy(buf, text_lines[ln]);
        else
            strcpy(buf, " ");
        while (strlen(buf) < 0x50)
            strcat(buf, " ");
        put_text_at(row, col, text_attr, buf);
        row++;
        ln++;
    }
    put_text_at(0x18, 1, status_attr, status_line);
}

int read_key(void)
{
    int key;
    key_home = 0;
    key_end = 0;
    key_pgup = 0;
    key_pgdn = 0;
    key_right = 0;
    key_left = 0;
    key_up = 0;
    key_down = 0;
    key = getch();
    if (key == 0) {
        key = getch();
        if (key == 0x4d) key_right = 1;
        if (key == 0x4b) key_left = 1;
        if (key == 0x48) key_up = 1;
        if (key == 0x50) key_down = 1;
        if (key == 0x49) key_pgup = 1;
        if (key == 0x51) key_pgdn = 1;
        if (key == 0x47) key_home = 1;
        if (key == 0x4f) key_end = 1;
        return 0;
    }
    return key;
}

void clear_screen(void)
{
    char buf[0x54];
    strcpy(buf, "");
    while (strlen(buf) < 0x50)
        strcat(buf, " ");
    for (top_line = 1; top_line <= 0x18; top_line++)
        put_text_at(top_line, 1, text_attr, buf);
}

void input_number(int row, int col, char *prompt, int maxlen, int attr)
{
    int i, key, x, a, c2;
    char buf[0x52];
    a = attr;
    put_text_at(row, col, a, prompt);
    x = strlen(prompt) + col;
    c2 = x;
    i = 1;
    strcpy(buf, "");
    while (strlen(buf) < maxlen)
        strcat(buf, " ");
    for (;;) {
        put_text_at(row, c2, a, buf);
        gotoxy(x, row);
        key = getch();
        if (key == 13) {
            strcpy(buf, ltrim(buf));
            strcpy(buf, rtrim(buf));
            entered_value = (atoi)(buf);
            return;
        }
        if (key == 8 && i > 1) {
            i--;
            buf[i - 1] = ' ';
            x--;
        }
        if (i <= maxlen && key >= 0x30 && key <= 0x39) {
            buf[i - 1] = key;
            i++;
            x++;
        }
    }
}

void main(void)
{
    int key, res, yn, row, col;
    char buf[20];
    struct find_t ff;

    _AX = 3;
    geninterrupt(0x10);
    video_mem = MK_FP(0xb800, 0);
    if (!file_exists("HELPME.TXT")) {
        putchar(7);
        printf("The file HELPME.TXT is missing!\n");
        delay(1000);
        exit(0);
    }
    load_text_file("HELPME.TXT");
    top_line = 1;
    max_top_line = line_count - 22;
    strcpy(status_line, "              Use Cursor Keys to move through this file,Esc-Leave               ");
    prompt_y = 1;
    prompt_x = 1;
    gotoxy(0x50, 0x18);
    for (;;) {
        draw_screen();
        key = read_key();
        if (key == 0x1b)
            break;
        if (key_up && top_line > 1)
            top_line--;
        if (key_down) {
            top_line++;
            if (top_line > max_top_line)
                top_line = max_top_line;
        }
        if (key_home)
            top_line = 1;
        if (key_end)
            top_line = max_top_line;
        if (key_pgup) {
            top_line -= 0x17;
            if (top_line < 1)
                top_line = 1;
        }
        if (key_pgdn) {
            top_line += 0x17;
            if (top_line > max_top_line)
                top_line = max_top_line;
        }
    }
    read_game_cfg(game_file);
    clear_screen();
    strcpy(status_line, "Would you like to setup your SOUND BLASTER ? Y/N :");
    prompt_x = strlen(status_line) + 1;
    put_text_at(1, 1, text_attr, status_line);
    for (;;) {
        gotoxy(prompt_x, 1);
        key = getch();
        if (key == 0x79 || key == 0x59) {
            yn = 1;
            break;
        }
        if (key == 0x6e || key == 0x4e) {
            yn = 0;
            break;
        }
        putchar(7);
    }
    clear_screen();
    if (yn) {
        res = _dos_findfirst("*.GAM", 0, &ff);
        if (res != 0) {
            clrscr();
            putchar(7);
            printf("Cannot find valid game file!!\n");
            getch();
        } else {
            strcpy(game_file, ff.name);
            res = _dos_findnext(&ff);
            if (res == 0) {
                clrscr();
                putchar(7);
                printf("You should only have one GAME file. Your directory reports\n");
                printf("Other Game files. These files end in .GAM\n");
                printf("You must remedy this situation before setting the Sound Blaster");
                getch();
            } else {
                read_game_cfg(game_file);
                row = 1;
                col = 1;
                strcpy(status_line, "Current Sound Blaster INTERRUPT is ");
                itoa(game_cfg.irq, buf, 10);
                strcat(status_line, buf);
                put_text_at(row, col, text_attr, status_line);
                strcpy(status_line, "Current Sound Blaster I/O ADDRESS is ");
                sprintf(buf, "%X", game_cfg.io);
                strcat(status_line, buf);
                row++;
                put_text_at(row, col, text_attr, status_line);
                row += 2;
                input_number(row, col, "Enter INTERRUPT number or press ENTER for no change :", 3, text_attr);
                if (entered_value == 0)
                    entered_value = game_cfg.irq;
                game_cfg.irq = entered_value;
                row++;
                input_number(row, col, "Enter I/O ADDRESS or press ENTER for no change      :", 4, text_attr);
                if (entered_value == 0) {
                    entered_value = game_cfg.io;
                } else {
                    itoa(entered_value, buf, 10);
                    sscanf(buf, "%X", &entered_value);
                }
                game_cfg.io = entered_value;
                game_cfg.modified = 1;
                write_game_cfg(game_file);
            }
        }
    }
    _AX = 3;
    geninterrupt(0x10);
}
