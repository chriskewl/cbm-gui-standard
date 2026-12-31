Safer saving on an Ultimate, a new About page, and GUI Demo's first cartridge.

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

**Which file do you need?** Take just the one that fits.

| You want | File |
|---|---|
| To read the standard | `cbm-gui-standard-v1.21.pdf` |
| GUI Demo as a cartridge, with nothing to load: an Ultimate or VICE | `gui-demo-v1.21.crt` |
| GUI Demo on a C64 Ultimate, Ultimate 64 or Ultimate II+, from USB, SD or a network folder | `gui-demo-v1.21-softiec.zip` |
| GUI Demo in VICE with a folder as a drive, or on SD2IEC or Pi1541 | `gui-demo-v1.21-iec.zip` |
| GUI Demo on a 1581 or as a `.d81` | `gui-demo-v1.21.d81` |
| GUI Demo on a 1541, or anything else that takes a disk image | `gui-demo-v1.21.d64` |
| GUI Demo's source code | `gui-demo-v1.21-source.zip` |
| Everything together, with the ck.fnt font | GitHub's own `Source code (zip)`, at the bottom of the list |

Every GUI Demo here is build 147.

The cartridge was tested in VICE and on a C64 Ultimate. It hasn't been tried on a real GMod2 board. For it to save on an Ultimate, turn on the Command Interface in the Ultimate's C64 and Cartridge Settings.
