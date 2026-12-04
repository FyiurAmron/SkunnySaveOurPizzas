/*********************************************
 *   WORX Sound Blaster Developers Toolkit   *
 *   Version 2.01(L) 05/27/93                *
 *   (c) 1993 by Mystic Software             *
 *   All rights reserved.                    *
 *********************************************/

/*
 * Reconstructed C source of the WORX shell module shipped in Skunny:
 * Save Our Pizzas! and Xargon.  The code is byte-identical to the
 * reference WRX_SHEL code segment when compiled with Turbo C++ 1.01:
 *
 *     tcc -ml -B -c -zC_TEXT8 -Ic:\tcpp1\include wrx_shel.c
 *
 * The object's _TEXT8 segment ends after the last instruction.  The
 * reference segment is longer only because TLINK starts _DATA at the next
 * paragraph boundary; no pad object or segment patching is needed.
 *
 * Notes on the original build:
 *   - Large model, no -G (the compiler then discards call arguments with
 *     pop cx instead of add sp,n, exactly as in the reference).
 *   - -B sends the assembly through TASM.  TASM turns far calls to
 *     earlier functions in the same segment into push cs / call near;
 *     the remaining far calls are rewritten by TLINK the same way, with
 *     a nop keeping the instruction length.
 *   - The WORX_* globals are deliberately unsigned: WORX_DX must not be
 *     sign-extended in OpenElement.
 *   - In the Skunny build the globals are defined by the game's BSS segment,
 *     so they are declared extern here; this keeps the original DGROUP
 *     layout while the code references the same offsets.
 *   - GetSequence/LoadOneShot/LoadSBIFile use the original nested
 *     if/else form; it decides where the compiler places the return
 *     blocks and therefore the exact byte layout.
 *   - StartResource returns the value of WORX_AX rather than the value
 *     returned by WORX_CALL (the two happen to be equal, but the
 *     reference reloads the global).
 */

#include <stdlib.h>
#include <alloc.h>
#include <mem.h>
#include <dos.h>

extern unsigned WORX_AX, WORX_BX, WORX_DX, WORX_DI, WORX_ES;
extern char RSC_AREA[4];

extern void CORE_CLOSEWORX(void);
extern void CORE_STARTWORX(void);

int WORX_CALL(unsigned char fn, unsigned char ax, int bx, int es, int di);
void CloseWorx(void);
void ContinueSequence(void);
void SetAudioMode(unsigned char mode);
void SetMIDISpeaker(unsigned char channel);
int SetMasterVolume(unsigned char left, unsigned char right);
int GetLastVOCMarker(void);
void SetVOCIndex(unsigned x);
int SetVOCVolume(unsigned char left, unsigned char right);
int SetFMVolume(unsigned char left, unsigned char right);
int AdlibDetect(void);
void DSPClose(void);
int DSPReset(void);
char *ElementGets(char *data, unsigned char maxlen);
unsigned ElementRead(void far *buffer, unsigned int length);
int ForceConfig(int port, unsigned char arg);
long OpenElement(char *f_name);
char far *GetSequence(char *f_name);
void GoNote(unsigned char midi_channel, unsigned char note, unsigned char velo);
char far *LoadOneShot(char *f_name);
int LoadSBIFile(char *f_name, char pnum);
int PlayPWMBlock(char far *pwm);
int PlayVOCBlock(char far *voc, int volume);
void PlayCMFBlock(char far *seq);
void PlayMIDBlock(char far *seq);
int PlayVOCFile(char *f_name, int volume);
void ProgramChange(int midi_channel, int program);
void ResetRealTime(void);
int SequencePlaying(void);
void SetLoopMode(int m);
int SetRealTime(int count);
int StartResource(char *f_name);
void StartWorx(void);
void StopNote(unsigned char midi_channel, unsigned char note);
void StopSequence(void);
void StopVOC(void);
void StopPWM(void);
int TimerDone(void);
int VOCPlaying(void);
int PWMPlaying(void);

int WORX_CALL(unsigned char fn, unsigned char ax, int bx, int es, int di)
{
    union REGS regs;
    struct SREGS segregs;

    segregs.es = es;
    regs.h.al = ax;
    regs.h.ah = fn;
    regs.x.bx = bx;
    regs.x.di = di;
    int86x(0x63, &regs, &regs, &segregs);
    WORX_AX = regs.x.ax;
    WORX_ES = segregs.es;
    WORX_BX = regs.x.bx;
    WORX_DX = regs.x.dx;
    WORX_DI = regs.x.di;
    return WORX_AX;
}

void CloseWorx(void)
{
    CORE_CLOSEWORX();
}

void ContinueSequence(void)
{
    WORX_CALL(0x1f, 0, 0, 0, 0);
}

void SetAudioMode(unsigned char mode)
{
    WORX_CALL(0x13, mode, 0, 0, 0);
}

void SetMIDISpeaker(unsigned char channel)
{
    WORX_CALL(0x16, channel, 0, 0, 0);
}

int SetMasterVolume(unsigned char left, unsigned char right)
{
    return WORX_CALL(0x20, 0, (left << 4) | right, 0, 0);
}

int GetLastVOCMarker(void)
{
    return WORX_CALL(0x27, 0, 0, 0, 0);
}

void SetVOCIndex(unsigned x)
{
    WORX_CALL(0x28, 0, x, 0, 0);
}

int SetVOCVolume(unsigned char left, unsigned char right)
{
    return WORX_CALL(0x21, 0, (left << 4) | right, 0, 0);
}

int SetFMVolume(unsigned char left, unsigned char right)
{
    return WORX_CALL(0x22, 0, (left << 4) | right, 0, 0);
}

int AdlibDetect(void)
{
    return WORX_CALL(0x23, 0, 0, 0, 0);
}

void DSPClose(void)
{
    WORX_CALL(0x04, 0, 0, 0, 0);
}

int DSPReset(void)
{
    return WORX_CALL(0x01, 0, 0, 0, 0);
}

char *ElementGets(char *data, unsigned char maxlen)
{
    WORX_CALL(0x1a, maxlen, 0, FP_SEG(data), FP_OFF(data));
    if (*data == 0)
        return 0;
    else
        return data;
}

unsigned ElementRead(void far *buffer, unsigned int length)
{
    register int result = WORX_CALL(0x18, 0, length, FP_SEG(buffer), FP_OFF(buffer));
    if (result == -1)
        return 0;
    else
        return WORX_AX;
}

int ForceConfig(int port, unsigned char arg)
{
    return WORX_CALL(0x02, arg, port, 0, 0);
}

char far *GetSequence(char *f_name)
{
    char far *p = 0;
    long size;

    size = OpenElement(f_name);
    if (size > 0) {
        p = farmalloc((unsigned)size);
        if (p == 0)
            return 0;
        size = ElementRead(p, (unsigned)size);
    } else
        return 0;
    return p;
}

void GoNote(unsigned char midi_channel, unsigned char note, unsigned char velo)
{
    WORX_CALL(0x10, midi_channel, (note << 8) | velo, 0, 0);
}

char far *LoadOneShot(char *f_name)
{
    char far *p = 0;
    long size;

    size = OpenElement(f_name);
    if (size > 0) {
        p = farmalloc((unsigned)size);
        if (p == 0)
            return 0;
        ElementRead(p, (unsigned)size);
    } else
        return 0;
    return p;
}

int LoadSBIFile(char *f_name, char pnum)
{
    long size;
    char buffer[0x80];

    size = OpenElement(f_name);
    if (size > 0) {
        ElementRead(buffer, (unsigned)size);
        WORX_CALL(0x0f, 0, pnum, FP_SEG(buffer), FP_OFF(buffer));
    } else
        return -1;
    return 0;
}

long OpenElement(char *f_name)
{
    WORX_CALL(0x17, 0, 0, FP_SEG(f_name), FP_OFF(f_name));
    return ((long)WORX_DX << 16) + (unsigned)WORX_AX;
}

int PlayPWMBlock(char far *pwm)
{
    if (pwm == 0)
        return -1;
    return WORX_CALL(0x1b, 0, 0, FP_SEG(pwm), FP_OFF(pwm));
}

int PlayVOCBlock(char far *voc, int volume)
{
    if (voc == 0)
        return -1;
    return WORX_CALL(0x06, 0, volume, FP_SEG(voc), FP_OFF(voc));
}

void PlayCMFBlock(char far *seq)
{
    if (!seq)
        return;
    WORX_CALL(0x1e, 0, 0, FP_SEG(seq), FP_OFF(seq));
}

void PlayMIDBlock(char far *seq)
{
    if (!seq)
        return;
    WORX_CALL(0x0c, 0, 0, FP_SEG(seq), FP_OFF(seq));
}

int PlayVOCFile(char *f_name, int volume)
{
    return WORX_CALL(0x05, 0, volume, FP_SEG(f_name), FP_OFF(f_name));
}

void ProgramChange(int midi_channel, int program)
{
    WORX_CALL(0x12, midi_channel, (program & 0xff) << 8, 0, 0);
}

void ResetRealTime(void)
{
    WORX_CALL(0x0a, 0, 0, 0, 0);
}

int SequencePlaying(void)
{
    return WORX_CALL(0x0e, 0, 0, 0, 0);
}

void SetLoopMode(int m)
{
    WORX_CALL(0x1d, 0, m, 0, 0);
}

int SetRealTime(int count)
{
    return WORX_CALL(0x09, 0, count, 0, 0);
}

int StartResource(char *f_name)
{
    WORX_CALL(0x14, 0, 0, FP_SEG(f_name), FP_OFF(f_name));
    return WORX_AX;
}

void StartWorx(void)
{
    CORE_STARTWORX();
}

void StopNote(unsigned char midi_channel, unsigned char note)
{
    WORX_CALL(0x11, midi_channel, (note & 0xff) << 8, 0, 0);
}

void StopSequence(void)
{
    WORX_CALL(0x0d, 0, 0, 0, 0);
}

void StopVOC(void)
{
    WORX_CALL(0x07, 0, 0, 0, 0);
}

void StopPWM(void)
{
    WORX_CALL(0x15, 0, 0, 0, 0);
}

int TimerDone(void)
{
    return WORX_CALL(0x0b, 0, 0, 0, 0);
}

int VOCPlaying(void)
{
    return WORX_CALL(0x08, 0, 0, 0, 0);
}

int PWMPlaying(void)
{
    return WORX_CALL(0x1c, 0, 0, 0, 0);
}
