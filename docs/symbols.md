# Symbols

`symbols/osos-2.0.5/` holds the known firmware addresses, one TOML file per subsystem (`audio.toml`, `artwork.toml`, ...); the large subsystems are folders with one file per area (`media/player.toml`, `ui/menus.toml`, `games/metadata.toml`, ...). `firmware.toml` carries the image identity and memory map. Any file can use any table below. Names are unique across the directory. Prose in `docs/` refers to entries by name.

## Tables

| Table | Entry | Generated as |
|---|---|---|
| `[functions]` | `Name = { at, c, thumb }` | linker symbol (bit 0 set for Thumb), the prototype `c`, and `#define ADDR_Name` for patch declarations |
| `[data]` | `Name = { at, c }` | linker symbol, `extern c` and `#define ADDR_Name` |
| `[sites]` | `Name = { at, kind, in, to }` | `#define SITE_Name` |
| `[offsets.Struct]` | `field = value` | `#define Struct_field` |
| `[constants]`, `[resources]` | `Name = value` | `#define Name`, `#define RES_Name` |

| Site kind | What is at the address |
|---|---|
| `call` | a `BL`, or a `BLX` through a register, to redirect |
| `slot` | a pointer in a vtable or table |
| `word` | a constant |
| `entry` | a function start for a jump hook |
| `branch` | a one-word `B` thunk that tail-calls a function, redirected like a `call` |
| `literal` | an address held in a literal pool |
| `label` | an instruction a patched branch jumps to |

`in` names the containing function and offset. `to` names the function a call or branch site reaches: the target of its `BL` or `B` (a thunk's target for a call to a thunk), or the method a `BLX` through a register reaches. `verify` checks `in`, checks that `to` is in `[functions]`, and with `--image <osos.bin>` decodes the `BL` or `B` at the address and compares its target with `to`.

## Commands

```sh
python tools/symbols.py generate symbols/osos-2.0.5
python tools/symbols.py check symbols/osos-2.0.5
python tools/symbols.py verify symbols/osos-2.0.5 [--image <osos.bin>]
```

| Command | Does |
|---|---|
| `generate` | writes `osos-2.0.5.ld` and `osos-2.0.5.h` next to the directory; both are committed |
| `check` | fails when they are stale |
| `verify` | compares every function and site with `ghidra/analysis/2.0.5/osos` (or `--analysis <dir>`); fails when a function is missing there; `push` and `ghidra.py export` add it; with `--image` it also compares each call and branch target with `to` |
| `push`, `refresh` | move names between the files and a Ghidra project, see [Ghidra](ghidra.md) |

CI runs `check` and `verify`.

## Using the output

Code links with `-Wl,--just-symbols=osos-2.0.5.ld` and includes the header. A function without `c` gets only its linker symbol and `ADDR_` define; add a prototype before calling it from C. The [RVX SDK](https://github.com/RepriseOS/repriseos) copies both files into `rvx-sdk/`. The [eApp SDK](https://github.com/RepriseOS/eapp-sdk) copies the header into `firmware/`. Each pins the copied commit in `reversing.lock`. A workflow in each SDK opens a PR for every commit here that changes one of the copied files.

## Checking code

`tools/names.py` lists Apple values that code writes as numbers. The SDKs copy it next to the header from the pinned commit.

```sh
python3 names.py --header osos-2.0.5.h [--allow names.allow] [--warn] <paths>
```

| Finding | Fix |
|---|---|
| a literal whose value a header name carries | use the name |
| an unnamed hex literal in the OSOS image, IRAM, MMIO or the `RES_` range | add the name here |
| a number as the offset of `RV_FIELD`, `RV_METHOD`, `osos_method` or `vtable[n / 4]`, or a hex number added to a byte pointer | use the `[offsets.Struct]` name, or add one here |

Values of 0x1000000 and up count as named. A single bit counts only for a `_BASE` name, since most single bits are flags. The range check skips decimal literals and table rows of three or more hex literals. The offset checks apply to C, assembly and `.inc` files, calls across lines included.

The allow file lists path globs, relative to its own directory, and values, one per line. A `*` in a glob also matches `/`. Use it for vendored code, file formats and values of your own. A comment with `raw:` and a reason exempts one line. TOML lines with an `expected =` key are exempt. Files named `osos-*`, such as the generated header, and the `build`, `target` and `node_modules` directories are skipped. `--warn` lists the findings and exits 0, for third-party code.
