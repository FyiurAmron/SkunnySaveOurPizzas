# Shared project sources

`final/_lib` contains only source files and the shared make include used
by more than one project.  No compiled libraries live here.

## PIZZA and GAME startup

The reference executables use the normal Borland C++ 3.0 large-model
startup code with a 100-byte `_STACK` segment; the stock `C0L.OBJ` has 128
bytes.  `PATCHC0.C` reads the official `STARTUP\C0.ASM` from the compiler
installation, verifies the stock stack definition, and writes `C0.ASM` in
the project directory with the literal changed to 100.  TASM 3.0 then
assembles that with the installation's `RULES.ASI`.

The stock startup source and `RULES.ASI` are not copied into `final/`.
`C:\BCPP30\STARTUP` comes from the official `STARTUP.ZIP` on BC++ 3.0
disk 1.

## WORX modules

`WRX_CORE.ASM` and `WRX_SHEL.C` are the reconstructed WORX 2.01(A) sound
library used by both games.  `WRX_CORE.ASM` is assembled with TASM 3.0;
`WRX_SHEL.C` is compiled with Turbo C++ 1.01 (`-ml -B`) and TASM 3.0.  TLIB
stores the resulting objects as `WRX_CORE` and `WRX_SHEL`, matching the
module names in TLINK's debug block.

## `TOOLS.MAK`

`TOOLS.MAK` is included by all three project makefiles.  It holds the
original tool locations (`BCC`, `TASM`, `TCC`, `TLIB`, `TLINK`), the
compiler library/include paths, and the common flag sets:

- `CFLAGS` for BCC 3.0 compilation
- `LIBFLAGS` for BCC's linker library path
- `ASMFLAGS` for the TASM modules
- `C0FLAGS` for the generated startup source
- `TCCFLAGS` for the Turbo C++ 1.01 WORX shell

The per-file flags that select segment names, alignment or the GAME
`/dWORX_GAME` switch stay in the project makefiles, where they are easy to
compare with the original compile commands.

## `PATCHC0.C`

`PATCHC0.C` is built by both game projects and run by the `c0.asm` rule:

```text
PATCHC0 C:\BCPP30\STARTUP\C0.ASM C0.ASM
```

It accepts only the stock 1991 source: it requires exactly one
`db      128 dup(?)` stack definition followed by the
`;minimum stack size` comment, then replaces the digit sequence.  The
generated `c0.asm` has the same base name as the compiler's startup
source, so its OMF `THEADR` matches the reference build.

## `PATCHCL.C`

`PATCHCL.C` patches the stock BC++ 3.0 `EXEC.OBJ` to the later reference
revision.  It is built by each game project with BCC 3.0 and run by the
`clp.lib` rule in the project makefile:

```text
TLIB CL.LIB *EXEC
PATCHCL EXEC.OBJ
TLIB CL.LIB -EXEC
TLIB CL.LIB +EXEC.OBJ
```

The program checks the exact 950-byte BC++ 3.0 module (including its record
layout and code bytes) before changing anything, inserts `push dx` and
`pop dx` around the `__cexit` call in `__exec`, fixes the two near branches
that span the insertion, shifts the following FIXUP offsets, and emits valid
OMF checksums.

The result is byte-identical to the official later `EXEC` module:

| File | Size | MD5 |
|---|---:|---|
| patched `EXEC.OBJ` | 952 | `925801cc0093cb50d7ef391becd16ace` |
