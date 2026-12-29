New rules for favorites, for turning pages and for what goes on the key bar.

- **Favorites** has its own section. `*` on a favorite asks before it removes it, in every list, and a setting, Ask to Remove, turns the question off. Adding never asks. The favorites view is titled "<list>: Favorites" and has no hearts.
- **Screens with pages** (Help, About, Thanks, Testers) show `-` Prev and `+` Next on the key bar, gray when there is nowhere to go.
- **Back** is on the key bar once.
- **About and Quit** are only on main screens, not in Config. F7 in Config opens Help at the Config page.
- **GUI Demo** (still v0.1) is now build 89 and shows all of it. Its favorites work now.

**What's in the zip**

| File or folder | What it's for |
|---|---|
| `STANDARD.pdf`, `STANDARD.md` | The standard itself, to read or print. |
| `font/` | ck.fnt, the shared character set (version 1), and a chart of it. |
| `demo/` | GUI Demo v0.1, build 89: a C64 program that shows every part of the standard. |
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
