#!/bin/sh
# Builds GUI Demo into out/. Needs cc65 and Python 3 with the qrcode module.
# GUIDEMO is the pre-loader (boot.c, loader.s, load.s; needs.h says what the program needs).
# GDMAIN.OBJ is the main program, the other .OBJ files are its parts. Every .OBJ ends with the version (1.2 = 12) and the build number, a byte each.
set -e
# PUBLIC=1 sh build.sh makes a public release: no build number on the boot screen or in the screensaver (About always has it)
[ -n "$PUBLIC" ] && XCF="$XCF -DPUBLIC"
export PUBLIC
cd "$(dirname "$0")"
python3 gen.py
mkdir -p obj out
rm -f obj/*.o out/*
for f in main scr input dlg edit form screens hw data artists cfg lists addbbs pick misc save about aboutqr; do
  cc65 -t c64 -Or -Cl $XCF -I src -o obj/$f.s src/$f.c
  ca65 -t c64 -o obj/$f.o obj/$f.s
done
cc65 -t c64 -Or -I src -o obj/ovl.s src/ovl.c && ca65 -t c64 -o obj/ovl.o obj/ovl.s
for f in low load fast border snd saveio restart ovtab; do ca65 -t c64 -o obj/$f.o src/$f.s; done
ld65 -C gd.cfg -Ln obj/guidemo.lbl -m obj/guidemo.map -o out/gdmain.obj obj/*.o c64.lib
python3 check.py
BN=$(($(cut -d" " -f2 build.txt) & 255)); VT=$(($(cut -d" " -f1 build.txt | tr -cd 0-9) & 255)); BD=$(sed -n 's/.*builddate = "\(.*\)";/\1/p' src/data.c); BT=$(sed -n 's/.*buildtime = "\(.*\)";/\1/p' src/data.c)
ca65 -t c64 -o obj/loader.obj src/loader.s
ldr() {   # name, TESTHALT: $2
  cc65 -t c64 -Or -Cl $XCF -DMAINLEN=$(($(stat -c %s out/gdmain.obj) + 2)) -DBUILD=$BN -DVERTAG=$VT -DBUILDDATE="\"$BD $BT\"" -DTESTHALT=$2 -I src -o obj/boot$2.s src/boot.c
  ca65 -t c64 -o obj/boot$2.obj obj/boot$2.s
  ld65 -C loader.cfg -Ln obj/loader$2.lbl -m obj/loader$2.map -o out/$1 obj/loader.obj obj/boot$2.obj obj/load.o c64.lib
}
ldr guidemo 0; ldr gdhalt 1; ldr gdhalt2 2
cd out && mv gdmain.obj.1 gdcfg.obj && mv gdmain.obj.2 gdlist.obj && mv gdmain.obj.3 gdpick.obj && mv gdmain.obj.4 gdmisc.obj && mv gdmain.obj.5 gdsave.obj && mv gdmain.obj.6 gdabout.obj
for f in *.obj; do printf "\\$(printf %03o $VT)\\$(printf %03o $BN)" >> $f; done
[ $((2049 + $(stat -c %s gdmain.obj) - 2)) -lt 40960 ] || { echo "GDMAIN.OBJ would load over the pre-loader's work memory"; exit 1; }
ls -l
