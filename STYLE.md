# Style

## Principles

Keep firmware research reproducible. Verify addresses, types and behaviour against Ghidra, the firmware, the emulator or hardware. Use existing symbol names and keep the exported analysis and generated files consistent.

## Documentation

- Write for a person who knows the domain but has not read the code. Plain sentences, one idea each.
- Use a table when it is shorter than the prose would be.
- Describe current behaviour, interfaces, constraints and the reasoning needed to maintain the code. Nothing else.
- Say what is missing with a one-line TODO that names the missing piece.
- No filler, no restating what the code already says, no marketing.

The README links to the workflow pages and the documentation index for each firmware version.

Never committed, in docs or code:

| Not allowed | Where it goes instead |
|---|---|
| Development history ("changed to", "previously", "now uses") | commit message |
| Change logs | release page |
| Session logs, handoff notes, dated progress, status reports | conversation or local ignored notes |
| Notes addressed to LLMs, echoed prompts | nowhere |
| Measurements and benchmark results | pull request description |

## Code comments

Comment only what the code cannot say: hardware facts, Apple struct layouts, why this hook site and not another, invariants, units. No comments that narrate the code.

## Code

Use Python 3.11 or later and Ruff with the repository configuration. Generate the C header and linker script from the symbol definitions.

## Reversing documentation

One file per Apple subsystem per firmware version. Addresses live in the symbols file; prose uses symbol names.

## Credits

Preserve upstream copyright, licence and attribution lines. For adapted third-party files, record the upstream project, path, commit and authors under the SPDX line. List third-party work in NOTICE. Credit project contributors in the README and cite research sources in commit messages.

## Commits

Use `type(scope): summary` in lower case with an imperative verb, no final period and at most 72 characters. Explain why in the body. Keep history in commit messages. No generated-by trailers.

| Type | Use |
|---|---|
| feat | new behaviour |
| fix | corrected behaviour |
| perf | less RAM or time, same behaviour |
| refactor | same behaviour, different code |
| style | formatting only, such as include order |
| docs | documentation only |
| test | tests only |
| build | build scripts, toolchain, dependencies |
| ci | workflows |
| chore | everything else, such as repository setup |

Scope is the directory or component touched, for example `ghidra`, `tools`, `symbols`, `workflows`, `repo`.

This repository ships `.githooks/commit-msg` and a workflow that rejects other subjects. Enable the hook once per clone:

```sh
git config core.hooksPath .githooks
```
