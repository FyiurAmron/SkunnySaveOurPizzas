*Dedicated to my children, today's and future; let The Sun always shine in your eyes.*

# Skunny: Save Our Pizzas - source code reconstruction

A complete reconstruction of the source code of the game's binaries.

No game data files nor final binaries are provided.

If you want to test the executables, compile them and use original game's data
\- only full release is supported, so you need to own the original game for the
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

## The runtime library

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

## Output

With the original tools the builds are byte-identical to the references:

| Project | Size | MD5 |
|---|---:|---|
| `pizza/PIZZA.EXE` | 92,351 | `bd57146ec7b459386bbb847cda017ae1` |
| `game/GAME.EXE` | 164,201 | `7fbaf63ee7880950959e4eecc1ce73d6` |
| `helpme/HELPME.EXE` | 20,468 | `c454f0c767fa78889fae72f789fdd6b4` |
