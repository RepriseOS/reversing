# RepriseOS Reversing

Firmware research, Ghidra analysis and symbol definitions for Apple's iPod Classic firmware 2.0.5. The symbol generator produces a C header and a linker script for use with [RepriseOS](https://github.com/RepriseOS/repriseos).

| Path | Contents |
|---|---|
| `symbols/` | One directory per firmware version plus its generated linker script and C header |
| `docs/` | Workflow pages and one directory per firmware version, one file per subsystem |
| `ghidra/` | Headless scripts, the program manifest and the exported analysis: names, prototypes, comments, types |
| `tools/` | `symbols.py` (symbols), `ghidra.py` (Ghidra project), `names.py` (Apple values written as numbers in code) |

## Workflow

Names and addresses start in Ghidra and end in `symbols/osos-2.0.5/`, which generates the linker script and header. Needs Python 3.11+, Ghidra 12.1.4, JDK 21 and the [`reprise` CLI](https://github.com/RepriseOS/repriseos/tree/main/host/crates/reprise-cli).

```sh
python tools/ghidra.py import --inputs /path/to/inputs
python tools/symbols.py refresh symbols/osos-2.0.5 --ghidra build/ghidra
python tools/symbols.py push symbols/osos-2.0.5 --ghidra build/ghidra
python tools/symbols.py generate symbols/osos-2.0.5
python tools/symbols.py check symbols/osos-2.0.5
python tools/symbols.py verify symbols/osos-2.0.5
```

The Ghidra project is not in the repository. You rebuild it from your own [decrypted inputs](docs/ghidra.md#decrypted-inputs). Never commit Apple firmware bytes.

## Documentation

| Page | Contents |
|---|---|
| [Symbols](docs/symbols.md) | The symbols files and what is generated from them |
| [Ghidra](docs/ghidra.md) | Project, push and refresh, exported analysis |
| [Apple firmware 2.0.5](docs/2.0.5/README.md) | One page per subsystem |
| [STYLE.md](STYLE.md) | Principles and rules for every file |

## Credits

- [lgreitis](https://github.com/lgreitis) authored the original RepriseOS firmware research, Ghidra analysis and tooling. [Support lgreitis on Ko-fi](https://ko-fi.com/lgreitis).
- [RaduTek](https://github.com/RaduTek) documented iAP accessory authentication and its signature verifier.
- [Matteo Sandrin](https://github.com/matteosandrin) identified [headphone remote click sites](https://github.com/RepriseOS/repriseos/pull/196).
- [zandercodes](https://github.com/zandercodes) shared [research on language settings](https://github.com/RepriseOS/repriseos/pull/28).
- [Rockbox](https://www.rockbox.org) (GPL-2.0-or-later) documents S5L8702 registers, the USB controller, the power chip and the audio codec. Comments that use a fact from it name it.
- [Linux](https://www.kernel.org) (GPL-2.0) documents Samsung's TV output registers, the NXP power chip family and the USB controller. Comments that use a fact from it name it.
- [Arm](https://github.com/ARM-software/abi-aa) (CC-BY-SA-4.0) specifies the semihosting operation numbers.

## License

GPL-3.0-only. See [COPYING](COPYING) and [NOTICE](NOTICE).
