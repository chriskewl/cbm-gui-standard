# Chris Kewl CBM Text-Based GUI Standard

**Version 1.23**, by Chris Kewl. More at [chriskewl.com](https://chriskewl.com).

One set of rules for how my Commodore text-screen programs look, read and behave, so once you know one of
them, you know them all. It covers the 40 x 25 screen: where things go, what each color means, what each key
does, how dialog boxes, lists and settings work, how a program starts, and what it does when hardware is
missing.

![GUI Demo's menu](images/menu.png)

## What's here

| | |
|---|---|
| [STANDARD.md](STANDARD.md) | The standard itself. Also as a [PDF](STANDARD.pdf). |
| [demo/](demo) | **GUI Demo**, a real C64 program that shows every part of the standard. Disk images and zips. |
| [guidemo/](guidemo) | GUI Demo's source code, pre-loader included. |
| [font/](font) | **ck.fnt**, the shared character set, version 1, with a [chart](font/ck-fnt.png). |
| [tests/](tests) | Small test programs: bars in all four borders, and when an Ultimate's turbo comes on. |

## Try GUI Demo

Which file do you need?

| Your setup | File |
|---|---|
| C64 Ultimate, Ultimate 64 or Ultimate II+, from its USB stick, SD card or a network folder | [gui-demo-v1.23-softiec.zip](demo/gui-demo-v1.23-softiec.zip): run `guidemo.prg` |
| VICE with a folder as a drive, SD2IEC, Pi1541 | [gui-demo-v1.23-iec.zip](demo/gui-demo-v1.23-iec.zip) |
| A 1581 or a `.d81` | [gui-demo-v1.23.d81](demo/gui-demo-v1.23.d81) |
| A 1541, or anything else that takes a disk image | [gui-demo-v1.23.d64](demo/gui-demo-v1.23.d64) |
| An Ultimate or VICE, as a cartridge with nothing to load | [gui-demo-v1.23.crt](demo/gui-demo-v1.23.crt) |

They all have the same build number. With the zips, keep all the files together. From a disk or an IEC folder:

```
LOAD"GUIDEMO",8
RUN
```

What your setup gives you:

| Setup | What you get |
|---|---|
| Stock C64 with a 1541 | Everything except the folder picker and the border bars. Each screen loads from the disk when you open it |
| C64 with an SD2IEC | The same |
| C64 with an REU, 128K or more | The same, and every screen opens at once |
| C64 with an SD2IEC and an REU | The same, and every screen opens at once |
| C64 with an Ultimate II+ (REU and command interface on) | Everything except the border bars |
| C64 Ultimate or Ultimate 64 (REU, command interface and turbo on) | Everything |
| Turbo CPU, 40 MHz or more | Only for the border bars |

To see what a program does when something it must have is missing, run `GDHALT`: it acts as
if there is no REU.

GUI Demo only demonstrates. Its songs, boards and folders are made up, and nothing is played or dialed. Its settings
do save, so you can see how that works: on the disk it started from, or on an Ultimate in `/Flash/saves/`, with a
backup on the disk or in the folder when you want one. The file is `guidemo.ini`, plain text you can read and edit.

| | |
|---|---|
| ![The pre-loader](images/pre-loader.png) | ![The halt screen](images/halt.png) |
| The pre-loader checks the machine before anything loads | A must-have is missing: it says what and how to fix it |
| ![A long list](images/list.png) | ![A long list with border bars](images/list-in-border.png) |
| A long list: the letters are the left side of the box, the scroll bar is part of the right side | The same list with its bars in the border, for a fast CPU |
| ![Config](images/config.png) | ![The screensaver](images/screensaver.png) |
| Settings | The screensaver: the up arrow key starts it right away |
| ![The color picker](images/color-picker.png) | ![Test Joystick](images/test-joystick.png) |
| A dialog box: everything behind it dims | Test Joystick, for 1, 2 or 3 buttons |
| ![Remove Favorite](images/remove-favorite.png) | ![Help](images/help.png) |
| Removing a favorite asks first | Help: the page keys are on the key bar |
| ![About](images/about.png) | ![System Properties](images/system.png) |
| About: the first page is the same in every program | System Properties, one press from About |
| ![Saving](images/saving.png) | ![First Save](images/first-save.png) |
| On an Ultimate, settings go to its Flash Disk, and you choose about a backup | The first save asks once |
| ![Newer Settings](images/newer-save.png) | ![Saved](images/saved.png) |
| Another computer saved a newer backup in the same folder | A save says where it went |

## Some of the ideas

- **A color is a job, not decoration.** Cyan is where you are, yellow is something happening, light green is done,
  light red is a problem, dark gray can't be used right now.
- **The same key does the same thing everywhere.** F5 is Config, F7 is Help, F8 always asks before it quits, and
  the back arrow and RUN/STOP always go back.
- **Say it in plain words.** What happened, what to do about it, and never an error number by itself.
- **Look before loading.** A small pre-loader checks the machine first, then loads only what that machine can use.
- **One build for every machine,** from a plain C64 to an Ultimate at full speed.

## Using it in your own program

You're welcome to. Start with these parts of GUI Demo:

- The pre-loader: `boot.c`, `loader.s`, `load.s` and `handoff.h`. `needs.h` is the table of what your program needs.
- The bars and drawing: `scr.c` and `fast.s`
- The dialog boxes: `dlg.c`
- The settings rows: `form.c` and `cfg.c`
- Saving settings, on a disk, an Ultimate or a cartridge: `save.c` and `saveio.s`
- The About page: `about.c`
- Starting over after a crash: `restart.s`

## Building GUI Demo

You need [cc65](https://cc65.github.io) and Python 3 with the `qrcode` and `segno` modules.

```
pip install qrcode segno
cd guidemo
sh build.sh
sh buildcart.sh
```

The files end up in `guidemo/out`, and the cartridge in `guidemo/out-cart`. Keep the files in `out` together: every part carries its build number, and the pre-loader
refuses a mix of old and new ones.

## Programs that use it

These are moving to the standard one release at a time:

- [SIDAmp](https://github.com/chriskewl/sidamp-cbm), a stereo player for Compute!'s Sidplayer songs
- [StrikeTerm Ultimate](https://github.com/chriskewl/striketerm-ultimate), a terminal program
- [C64U 2600](https://github.com/chriskewl/c64u-2600), Atari 2600 games on the C64 Ultimate and Ultimate 64
- UltiPix, a picture viewer for the C64 Ultimate and Ultimate 64

Enjoying this? It's free, and it always will be. If you'd like to
say thanks, you can buy me a cold brew: https://ko-fi.com/chriskewl

## License

[GPL version 3](LICENSE), like my other programs. The letters, numbers and punctuation in ck.fnt are the
Commodore 64's own; the icons and patterns are new.
