# Changelog

## 1.23 (2027-01-02)

- New section, Program requirements: every program says what each setup gets, from a stock 1982 C64 to an Ultimate 64. Each one decides for itself, and a stock C64 can get everything, a part or nothing.
- Every setup in that table is tested on real hardware before a release. Until then it says "not tested yet".
- Real REUs count: each program names the smallest one it needs, as low as 128K.
- F6 is About on every main screen, and only there. On any other screen it's up to the program.
- F4 on an item's own screen (Now Playing) is free for the program's own job. It never changes favorites: `*` does that.
- The main job is never interrupted to load a screen. A key whose screen would have to load from a drive right then is gray until the job is done. With an REU it's never gray for this reason.
- New look: the title bar and the status bar end in square corners, always dark gray, so together they box the screen in. A program may add the sides too, but doesn't have to.
- With sides, a scroll bar stays in column 39 and is part of the right side.
- Lists are always in ABC order, folders first. A list people put in order themselves, like a playlist, keeps its own order.
- In a program with sides, long lists have the letters # to Z as their left side. White means this page has a name with that letter.
- GUI Demo has the sides and the letters. List Edge: Letters+Bar (the default), Scroll Bar, None or In Border.
- GUI Demo waits a whole frame after it turns its sprites off, before it uses a drive.
- Test builds have names like `STU-v0.45-b143.d81`: the version the screen shows, then b and the build number.
- New key: the up arrow key starts the screensaver right away, on any screen. Only in a text box does it type its own character. GUI Demo has it too.
- The screensaver doesn't start by itself on a screen people read or watch, like lyrics. Each program decides which screens those are.
- New section, Workarounds: every step around a fault in firmware, a drive or a chip, each with a number, its report and its status, until it's no longer needed. It also lists everything we've reported to other projects.
- Check every REU transfer, and repeat it if it didn't arrive. Right after an Ultimate starts a program, its REU can drop out for a moment.
- Stay at 1 MHz from OPEN to CLOSE, for reading and saving.
- After turning sprites off, wait a full frame before using a drive. Thanks to the JiffyDOS project for finding that.
- The loading screen keeps the C64's own font until it's gone.
- No dialog box opens over the loading screen. A problem gets its own line there.
- A new screen is drawn first, then its contents load. Never a blank screen while something loads.
- A program's logo can be made of PETSCII, its own characters or sprites.
- A `.cfg` file beside a program turns on what it needs on an Ultimate: the REU, the command interface and the turbo. It works on the Ultimate II+ too, except for the turbo.
- The pre-loader finds every SID, up to 8, and System Properties lists them all.
- GUI Demo never hangs when an Ultimate stops answering: it gives up after 20 seconds.
- GUI Demo checks every REU transfer, and repeats one that didn't arrive.
- The SID search finds ARMSIDs too. Thanks to C64U 2600 for finding that.
- GUI Demo needs only 128K of REU to keep all its parts there. It was 512K.
- GUI Demo's halt screen really resets the C64 when you press a key. Before, it dropped to READY.
- GUI Demo has its own crash link, `s.chriskewl.com/8a6d`. Before, it used SIDAmp's.
- GUI Demo finds its files in a network folder too, and much faster: seconds instead of minutes.
- On an Ultimate, GUI Demo's search for its own files skips copies from another version. Before, an old copy in another folder could stop a new one from starting.
- System Properties opens at once, even without an REU.
- GUI Demo is v1.23 (build 178).

## 1.22 (2027-01-01)

- Saving on an Ultimate is simpler. Save (F1) goes to its Flash Disk only. This replaces v1.21's automatic backup.
- A backup is your choice now: the Save Backup and Load Backup buttons, or Save To set to Flash+Disk to save both every time. The first save asks once whether you want one.
- Several computers can share one folder. When another one saved a newer backup there, the program asks at the start whether to use it (Ask If Newer, on by default). A new computer offers the saved settings it finds.
- The program compares the dates of saves, but never shows them.
- A program started from a disk on an Ultimate saves to the Flash Disk too, with the backup on that disk.
- Restart on the crash screen really starts over: the C64 is put back the way a reset leaves it, and the program loads again.
- Test builds have a test key: `@` on the main menu shows the crash screen. Public releases don't have it.
- Two buttons that belong together can share a row.
- A module's settings: a Settings button beside the module's checkbox.
- Working with an Ultimate: how to get past its remembered copies of network files, and how to read its clock.
- GUI Demo is v1.22 (build 162).

## 1.21 (2026-12-31)

- Settings are saved in a safer place on an Ultimate: `/Flash/saves/` on its Flash Disk, with a backup in the program's own folder, or for a cartridge on the SD card or a USB stick. If the Flash copy is gone, the newest backup is put back. A program started from a disk still saves on that disk.
- New setting, Backup Saves, on by default. Turning it off asks first.
- A save says where the copies went (Saved: Flash, Backup on /SD), or why it failed (Can't Save: Write Protected).
- An older program leaves a newer program's settings file alone.
- About: the first page is laid out the same in every program, with a QR code for chriskewl.com, the build number and date, and a System button.
- New page, System Properties: the facts about the program and the computer, for bug reports. It takes the place of the page called This Program and This Machine.
- Build numbers keep counting through the small steps like 1.21, and start again at 1 at the next minor or major version.
- A file that loads with its end missing is loaded again, up to 3 tries.
- New section, Working with an Ultimate: what to watch out for on official firmware.
- The cartridge is a GMod2 `.crt`, and GUI Demo has one now.
- GUI Demo is v1.21 (build 147). Its Config really saves.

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
