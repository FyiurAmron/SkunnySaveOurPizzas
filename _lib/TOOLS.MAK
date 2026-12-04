# Shared tool locations and compiler flags for the final projects.
#
# Borland Make expands macros when they are used, so keep the directory
# macros above the flag macros that refer to them.

CC      = c:\bcpp30\bin\bcc.exe
ASM     = c:\bcpp30\bin\tasm.exe
TCC     = c:\tcpp1\tcc.exe
TLIB    = c:\bcpp30\bin\tlib.exe
TLINK   = c:\bcpp30\bin\tlink.exe

BCLIB     = c:\bcpp30\lib
BCINC     = c:\bcpp30\include
BCSTARTUP = c:\bcpp30\startup
TCINC     = c:\tcpp1\include

CFLAGS     = -ml -f- -G -r- -k- -I$(BCINC)
LIBFLAGS   = -L$(BCLIB)
ASMFLAGS   = /m2 /q /mx
C0FLAGS    = /m /mx /q /t /i$(BCSTARTUP) /D__LARGE__
TCCFLAGS   = -ml -B -E$(ASM) -c -zC_TEXT8 -I$(TCINC)
