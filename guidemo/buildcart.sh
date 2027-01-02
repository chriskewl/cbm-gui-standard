#!/bin/sh
# The same program as a GMod2 cartridge: out-cart/guidemo.crt. Run build.sh first (same version, build number and date).
# -DCART: the parts come out of the ROM (cart.s) and save.c keeps a copy of the settings in the cartridge's EEPROM too.
set -e
cd "$(dirname "$0")"
[ -n "$PUBLIC" ] && XCF="$XCF -DPUBLIC"
mkdir -p obj-cart out-cart
rm -f obj-cart/*.o out-cart/*
for f in main scr input dlg edit form screens hw data artists cfg lists addbbs pick misc save about aboutqr; do
  cc65 -t c64 -Or -Cl $XCF -DCART -I src -o obj-cart/$f.s src/$f.c
  ca65 -t c64 -o obj-cart/$f.o obj-cart/$f.s
done
cc65 -t c64 -Or -DCART -I src -o obj-cart/ovl.s src/ovl.c
ca65 -t c64 -o obj-cart/ovl.o obj-cart/ovl.s
for f in low load fast border snd restart ovtab; do ca65 -t c64 -DCART -o obj-cart/$f.o src/$f.s; done
ca65 -t c64 -DINMAIN -o obj-cart/cart.o src/cart.s
ld65 -C gd.cfg -Ln obj-cart/guidemo.lbl -m obj-cart/guidemo.map -o out-cart/gdmain.obj obj-cart/*.o c64.lib
python3 check.py obj-cart
BN=$(($(cut -d" " -f2 build.txt) & 255)); VT=$(($(cut -d" " -f1 build.txt | tr -cd 0-9) & 255)); BD=$(sed -n 's/.*builddate = "\(.*\)";/\1/p' src/data.c); BT=$(sed -n 's/.*buildtime = "\(.*\)";/\1/p' src/data.c)
cd out-cart; mv gdmain.obj.1 gdcfg.obj; mv gdmain.obj.2 gdlist.obj; mv gdmain.obj.3 gdpick.obj; mv gdmain.obj.4 gdmisc.obj; mv gdmain.obj.5 gdsave.obj; mv gdmain.obj.6 gdabout.obj
L=""
for f in gdmain gdcfg gdlist gdpick gdmisc gdsave gdabout; do
  printf "\\$(printf %03o $VT)\\$(printf %03o $BN)" >> $f.obj
  L="$L$(($(stat -c %s $f.obj) - 2)), "
done
cd ..
echo "#define CARTLENS { $L}" > obj-cart/cartlen.h
ca65 -t c64 -o obj-cart/loader.obj src/loader.s
ca65 -t c64 -o obj-cart/cartb.obj src/cart.s
cc65 -t c64 -Or -Cl $XCF -DCART -DMAINLEN=0 -DBUILD=$BN -DVERTAG=$VT -DBUILDDATE="\"$BD $BT\"" -DTESTHALT=0 -I src -I obj-cart -o obj-cart/boot.s src/boot.c
ca65 -t c64 -o obj-cart/boot.obj obj-cart/boot.s
ld65 -C loader.cfg -Ln obj-cart/loader.lbl -m obj-cart/loader.map -o out-cart/guidemo obj-cart/loader.obj obj-cart/boot.obj obj-cart/load.o obj-cart/cartb.obj c64.lib
echo "LOADLEN = $(stat -c %s out-cart/guidemo)" > obj-cart/loadlen.inc
ca65 -t c64 -I obj-cart -o obj-cart/cartrom.obj src/cartrom.s
ld65 -C cartrom.cfg -o obj-cart/cartrom.bin obj-cart/cartrom.obj
python3 mkcrt.py $(cut -d" " -f1 build.txt)
