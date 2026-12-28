A small update to the release rules: a program that can't run without an Ultimate may ship only its Software IEC zip. Programs that also run on a plain C64 still ship all five packages. Nothing else changed since v1.1.

**What's in the zip**

| File or folder | What it's for |
|---|---|
| `STANDARD.pdf`, `STANDARD.md` | The standard itself, to read or print. |
| `font/` | ck.fnt, the shared character set (version 1), and a chart of it. |
| `demo/` | GUI Demo v0.1, build 88: a C64 program that shows every part of the standard. |
| `guidemo/` | GUI Demo's source code. |
| `tests/` | Small test programs for border bars and turbo timing. |

**Which GUI Demo do you need?** They all hold the same build.

| Your setup | File in `demo/` |
|---|---|
| C64 Ultimate, Ultimate 64 or Ultimate II+, from USB, SD or a network folder | `gui-demo-v0.1-softiec.zip` |
| VICE with a folder as a drive, SD2IEC, Pi1541 | `gui-demo-v0.1-iec.zip` |
| A 1581 or a `.d81` | `gui-demo-v0.1.d81` |
| A 1541, or anything else that takes a disk image | `gui-demo-v0.1.d64` |

There's no GUI Demo cartridge yet: it still has to be built.
