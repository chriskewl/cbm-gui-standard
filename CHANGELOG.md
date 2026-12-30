# Changelog

## After 1.2 (2026-12-29)

Small fixes to the text. The version stays 1.2.

- The build line: a public release, release candidates included, shows only the date and time on the boot screen and in the Logo screensaver. A test build has its build number in front. About always shows the number, on a row of its own. It's also at the end of every `.OBJ` file and in the crash report.
- The build number starts at 1 for each new version, so the next one begins at v1.3 Build 1. Every `.OBJ` file ends with its version and build number now.
- About lists Build Number, then Build Date.
- The top line is only the name and version. CPU and REU is a new setting in Look, off by default, that puts the CPU speed and REU size back on it.
- The crash screen no longer shows the build date and time, only what the report has, in the same rows as the form on the report page. Names are orange, values light red, and "Copy red lines to:" is now "Type details at:". The QR code and the report format are the same.
- A file that doesn't belong: a public release says DOESN'T MATCH THIS RELEASE. A test build gives both build numbers.
- The GUI Demo source here has the switch: `PUBLIC=1 sh build.sh` makes a public release, `sh build.sh` a test build. The v1.2 downloads are from before this, so they still show build 109.

## 1.2 (2026-12-29)

- The bottom of the screen has one order, built up from the last row: content, a blank row, the hint line, the status bar, then as many rows of keys as the screen needs.
- The hint line has its own colors (a name light gray, a fact or a hint mid gray) and two settings: Hint Position (Centered or Left) and Hint Style (Plain or Inverted).
- Config is one scrolling list, and `+` and `-` jump by group. Leaving it never asks: changes stay on, a yellow `*` shows beside Config on the key bar until they're saved, and only Quit asks.
- Typing in a field has one row of keys: F1 Done, F3 Undo (which is redo too), F5 Show for passwords, and the back arrow for Cancel.
- New section, The logo: up to 8 columns by 5 rows, with every word on the boot screen starting in column 9. The Logo screensaver moves the logo and its words as one block, build line included.
- A key that does nothing now is gray, its cap and its word.
- Three items on the status bar are evenly spaced. A blank row goes under every heading.
- A favorite shows as a heart on its own screen too.
- Sounds: a table of what plays at each setting. Alert only plays when something needs you. Move is a steady tick now.
- Joystick: one Hold Time for every hold.
- Releases: every package, and the source, is its own download on the release page.
- GUI Demo now carries the standard's version, so it's v1.2 (build 109).

## 1.12 (2026-12-28)

- New section, Favorites: `*` on a favorite asks before it removes it, in every list. A setting, Ask to Remove, turns the question off. Adding never asks. The favorites view is titled "<list>: Favorites" and has no hearts.
- Screens with pages (Help, About, Thanks, Testers) show `-` Prev and `+` Next on the key bar, gray when there is nowhere to go.
- Back is on the key bar once.
- About and Quit are only on main screens, not in Config. F7 in Config opens Help at the Config page.
- GUI Demo (still v0.1) is now build 89 and shows all of it. Its favorites work now.

## 1.11 (2026-12-28)

- Release packages: a program that can't run without an Ultimate may ship only its Software IEC zip. Programs that also run on a plain C64 still ship all five packages.

## 1.1 (2026-12-28)

- New section, Release packages: every program ships as a Software IEC zip, an IEC zip, a `.d81`, a `.d64` and a cartridge (`.crt`), plus a `.dnp` when it needs more room. Every release explains what each file is for.
- GUI Demo (still v0.1, build 88) comes as separate `softiec` and `iec` zips with a README in each, and as a `.d81` too. A cartridge isn't ready yet.

## 1.0 (2026-12-28)

- First public version of the standard.
- ck.fnt version 1.
- GUI Demo v0.1, build 88, shows every part of it.
