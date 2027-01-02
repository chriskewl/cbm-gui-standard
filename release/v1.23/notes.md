A new look with a box around every screen, a key for the screensaver, and a list of everything we work around in firmware and drives.

**The look**
- The title bar and the status bar end in square corners, always dark gray, so together they box the screen in.
- A program can close the box with side lines too. The scroll bar is part of the right side, and on a long list the letters # A B C are the left side. White letters have a name on this page.
- Lists are always in ABC order, folders first. A list you put in order yourself, like a playlist, keeps its own order.
- The loading screen keeps the C64's own font until it's gone.
- A new screen is drawn first, then its contents load. Never a blank screen while something loads.
- A program's logo can be made of PETSCII, its own characters or sprites, so each one can have a look of its own.

**Keys**
- The up arrow key starts the screensaver right away, on any screen. Only in a text box does it type its own character.
- The screensaver doesn't start by itself on a screen people read or watch, like lyrics.
- F6 is About on every main screen, and only there.

**For program authors**
- Program requirements: every program says what each setup gets, from a stock 1982 C64 to an Ultimate 64, and tests each one on real hardware.
- Workarounds: 14 faults in firmware, drives and chips, each with its report, its status and what to do about it. It also lists everything we've reported to other projects.
- Check every REU transfer, stay at 1 MHz while a drive is in use, and wait a full frame after turning sprites off.
- A `.cfg` file beside a program turns on what it needs on an Ultimate.
- Names for test builds, like `STU-v0.45-b143.d81`.

**GUI Demo is v1.23 (build 178)**
- It has the new look, the letters and the screensaver key. List Edge: Letters+Bar, Scroll Bar, None or In Border.
- 128K of REU is enough to keep all its parts there. It was 512K.
- It finds every SID, up to 8, ARMSIDs included, and System Properties lists them all.
- It starts much faster from a network folder, and never picks up old copies of its files.
- It checks every REU transfer, and never hangs when an Ultimate stops answering.
- Its halt screen really resets the C64.

Every change is in the [changelog](https://github.com/chriskewl/cbm-gui-standard/blob/main/CHANGELOG.md).

**Which file do you need?** Take just the one that fits.

| You want | File |
|---|---|
| To read the standard | `cbm-gui-standard-v1.23.pdf` |
| GUI Demo as a cartridge, with nothing to load: an Ultimate or VICE | `gui-demo-v1.23.crt` |
| GUI Demo on a C64 Ultimate, Ultimate 64 or Ultimate II+, from USB, SD or a network folder | `gui-demo-v1.23-softiec.zip` |
| GUI Demo in VICE with a folder as a drive, or on SD2IEC or Pi1541 | `gui-demo-v1.23-iec.zip` |
| GUI Demo on a 1581 or as a `.d81` | `gui-demo-v1.23.d81` |
| GUI Demo on a 1541, or anything else that takes a disk image | `gui-demo-v1.23.d64` |
| GUI Demo's source code | `gui-demo-v1.23-source.zip` |
| Everything together, with the ck.fnt font | GitHub's own `Source code (zip)`, at the bottom of the list |

Every GUI Demo here is build 178.

The cartridge was tested in VICE, on a C64 Ultimate and on an Ultimate 64. It hasn't been tried on a real GMod2 board. For it to save on an Ultimate, turn on the Command Interface in the Ultimate's C64 and Cartridge Settings.
