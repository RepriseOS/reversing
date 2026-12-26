# Ghidra

The Ghidra project is not in the repository because it contains Apple's firmware. You rebuild it from your own decrypted inputs plus the committed analysis.

## Requirements

| | |
|---|---|
| Ghidra 12.1.4 | |
| JDK 21 | |
| [`reprise` CLI](https://github.com/RepriseOS/repriseos/tree/main/host/crates/reprise-cli) | Runs `firmware extract-efi`. Put it on `PATH` or provide its path with `--cli` |
| Decrypted 2.0.5 inputs | `osos.bin` and `apple-loader.bin`, checked against `ghidra/profiles/firmware-2.0.5.json` |

## Decrypted inputs

You need Apple's `iPod_38.2.0.5.ipsw` and a supported iPod Classic in BootROM DFU (blank screen). The iPod decrypts the images.

```sh
reprise firmware unpack --ipsw iPod_38.2.0.5.ipsw --out ipsw
reprise decrypt --input ipsw/osos.bin --output osos-body.bin
reprise decrypt --input ipsw/aupd.bin --output aupd-body.bin
reprise firmware prepare --ipsw iPod_38.2.0.5.ipsw --osos osos-body.bin --aupd aupd-body.bin --out inputs
```

`inputs/` then holds `osos.bin` and `apple-loader.bin`. Pass it to `import`. Keep these files outside the repository. The [host tools README](https://github.com/RepriseOS/repriseos/blob/main/host/README.md) covers DFU on macOS.

## Commands

```sh
python tools/ghidra.py import --inputs /path/to/inputs   # builds build/ghidra
python tools/symbols.py push symbols/osos-2.0.5 --ghidra build/ghidra
python tools/symbols.py refresh symbols/osos-2.0.5 --ghidra build/ghidra
python tools/ghidra.py export                                      # writes ghidra/analysis
```

| Command | Does |
|---|---|
| `import` | builds ELF images of OSOS and every NOR module, checks them against `ghidra/programs.json`, runs auto-analysis, applies the saved analysis and verifies the result. Fails if any saved function, symbol, comment, bookmark or data type does not apply |
| `push` | makes the project match the symbols file: functions get name and prototype, data a label, sites a Note bookmark in category `site`. Splits out, at the symbols-file address, a function that auto-analysis merged into a tail-jumping caller |
| `refresh` | the other way, for entries that already exist: updates `at`, `thumb` and `c` from the project and moves sites with their function |
| `export` | writes what auto-analysis cannot reproduce to `ghidra/analysis` |

Run `refresh` before `push` so edits made in Ghidra are kept. Close the project in Ghidra before running either.

The PE and TE headers of the NOR modules name machine 0x14c (x86). The code is ARM and Thumb. `import` sets the language itself; choose `ARM:LE:32:v5t` when you open a module by hand.

## Exported analysis

Per program, `ghidra/analysis/2.0.5/<program>/` holds:

| File | Records | Use |
|---|---|---|
| `program.json` | SARIF header | language, image base, Ghidra version |
| `memory_map.jsonl` | every block | layout and permissions of the prepared image |
| `entry_points.jsonl` | every entry | analysis seeds |
| `functions.jsonl` | named, typed, thunk or custom-storage functions | names, prototypes and bodies; input to `verify` |
| `symbols.jsonl` | user-defined and imported labels | data and code labels |
| `comments.jsonl` | every comment | analyst notes |
| `datatype.jsonl` | every data type | structures, unions, enums |
| `bookmarks.jsonl` | Note and Info bookmarks | core sites and analyst notes |
| `defined_data.jsonl` | data with a type auto-analysis does not apply | types of globals |

Register values, references, code ranges, other defined data and analysis bookmarks come back from auto-analysis and are not kept. Files over 4 MiB are split into `<name>.NN.jsonl`.

## Other firmware versions

The profiles, manifest entries and import code for 2.0.1 and 2.0.4 are in [RepriseOS/repriseos at 5066a9a](https://github.com/RepriseOS/repriseos/tree/5066a9a631230a92ba210e4fe4b505bc86a2bbfe): `ghidra/profiles`, `ghidra/programs.json` and `tools/ghidra*.py`.
