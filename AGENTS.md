# Working rules

Read STYLE.md first, Principles included, and follow it for every file you touch.

- Never guess. Addresses, struct offsets, Apple behaviour and RAM figures come from the symbols file, Ghidra, the emulator or hardware. If you cannot find it, say so.
- Name new Apple functions, data, sites, offsets and constants in Ghidra and add them to `symbols/osos-2.0.5/`. Regenerate the header and linker script with `tools/symbols.py`. Never edit generated files by hand. Run `check` and `verify` as described in `docs/symbols.md`.
- `tools/names.py` reads only the generated header and the Python 3.11 standard library. The SDKs copy it unchanged.
- Before naming anything Apple, search Ghidra and the symbols file. Keep a name that already exists instead of adding a second one, and name new things in line with their neighbours (same prefix and wording).
- Verify in the emulator before saying a change works. Use `ipodvm` from the emulator repository for disks, launching, input, screen reading and profiling. Quit only VMs you launched.
- Report measurements, progress and open problems in the conversation or in the workspace `notes/` folder. Never in committed files.
- Never commit Apple firmware bytes, decrypted images, disk images, Ghidra project files or anything derived from them except names, comments, types and addresses.
- Keep the change to what was asked. Put unrelated findings in the conversation.
- Commit and push only when asked. No generated-by trailers in commit messages.
