*Dedicated to my children, today's and future; let The Sun always shine in your eyes.*

# Skunny: Save Our Pizzas - source code reconstruction

A complete reconstruction of the source code of the game's binaries.
No game data files nor final binaries are provided.
If you want to test the executables, compile them and use original game's data
- only full release is supported, so you need to own the original game for the
process to be viable.
Fair use: non-profit and educational/research project (namely old compiler and
application reverse-engineering research), and archival old application source
code preservation effort.

Current reconstruction is complete and byte-perfect.

Three self-contained DOS projects that rebuild the reference executables with
the original Borland tools:

```
final/
├── _lib/       shared tools etc.
├── pizza/      PIZZA.EXE
├── game/       GAME.EXE
└── helpme/     HELPME.EXE
```

## Requirements

- Borland C++ 3.0, including the large-model `CL.LIB`, `MATHL.LIB`, `EMU.LIB`
  and `FP87.LIB` in `C:\BCPP30\LIB`, and the startup sources `C0.ASM`/`RULES.ASI`
  in `C:\BCPP30\STARTUP`
- Turbo C++ 1.01 at `C:\TCPP1`
- Turbo Make 3.6 (`MAKE.EXE`), TASM 3.0, TLIB 3.02 and TLINK 5.0
- DOS environment (created and tested on DOSBox-X)

`C:\BCPP30\STARTUP` is the official `STARTUP.ZIP` from BC++ 3.0 disk 1: extract
 it if your installer did not create the directory.

## Building

In each project directory run:

```dos
MAKE
```

The makefiles are ordinary Turbo Make 3.6 files.

`pizza` and `game` compile their C modules with BCC 3.0, compile `WRX_SHEL.C`
with Turbo C++ 1.01 `-B`, assemble the hand-written modules with TASM 3.0,
build `WORX.LIB` with TLIB, and link with TLINK 5.0.  `helpme` is the original
one-command BCC build.

## Shared project tools

### WORX modules

`WRX_CORE.ASM` and `WRX_SHEL.C` are the reconstructed WORX 2.01(A) sound library
used by both games. `WRX_CORE.ASM` is assembled with TASM 3.0; `WRX_SHEL.C` is
compiled with Turbo C++ 1.01 (`-ml -B`) and TASM 3.0. TLIB stores the resulting
objects as `WRX_CORE` and `WRX_SHEL`, matching the module names in TLINK's
debug block.

### `TOOLS.MAK`

`TOOLS.MAK` is included by all three project makefiles. It holds the original
tool locations (`BCC`, `TASM`, `TCC`, `TLIB`, `TLINK`), the compiler
library/include paths, and the common flag sets:

- `CFLAGS` for BCC 3.0 compilation
- `LIBFLAGS` for BCC's linker library path
- `ASMFLAGS` for the TASM modules
- `C0FLAGS` for the generated startup source
- `TCCFLAGS` for the Turbo C++ 1.01 WORX shell

### `PATCHC0.C`

The reference executables use the normal Borland C++ 3.0 large-model startup
code with a 100-byte `_STACK` segment; the stock `C0L.OBJ` has 128 bytes.
`PATCHC0.C` reads the official `STARTUP\C0.ASM` from the compiler installation,
verifies the stock stack definition, and writes `C0.ASM` in the project
directory with the literal changed to 100. TASM 3.0 then assembles that with
the installation's `RULES.ASI`.

`PATCHC0.C` is built by both game projects. It accepts only the stock 1991
source: it requires exactly one `db   128 dup(?)` stack definition followed by
the `;minimum stack size` comment, then replaces the digit sequence.

### `PATCHCL.C`

The reference PIZZA/GAME executables were linked against the BC++ 3.0
large-model library, except for the `EXEC` module: the reference uses the later
952-byte revision, while the stock BC++ 3.0 module is 950 bytes. The difference
is the `push dx` / `pop dx` pair around the far call to `__cexit` in `__exec`.

Each game project therefore has a normal `clp.lib` target which does:

1. copy the installation's stock `C:\BCPP30\LIB\CL.LIB`;
2. extract its `EXEC` module with TLIB;
3. run `PATCHCL.EXE`, which applies the two-instruction runtime fix and adjusts
   the resulting OMF records;
4. replace `EXEC` in the copy with the patched module.

The patched object is byte-identical to the official `EXEC` module in the later
Turbo C++ 3.0 / BC++ 3.1 large-model library (MD5 `925801cc0093cb50d7ef391becd16ace`).

The program checks the exact 950-byte BC++ 3.0 module (including its record
layout and code bytes) before changing anything, inserts `push dx` and `pop dx`
around the `__cexit` call in `__exec`, fixes the two near branches that span the
insertion, shifts the following FIXUP offsets, and emits valid OMF checksums.

The result is byte-identical to the official later `EXEC` module:

| File | Size | MD5 |
|---|---:|---|
| patched `EXEC.OBJ` | 952 | `925801cc0093cb50d7ef391becd16ace` |

## Output

With the original tools the builds are byte-identical to the references:

| Project | Size | MD5 |
|---|---:|---|
| `pizza/PIZZA.EXE` | 92,351 | `bd57146ec7b459386bbb847cda017ae1` |
| `game/GAME.EXE` | 164,201 | `7fbaf63ee7880950959e4eecc1ce73d6` |
| `helpme/HELPME.EXE` | 20,468 | `c454f0c767fa78889fae72f789fdd6b4` |
