"""mkcrt.py: out-cart/ -> guidemo.crt, a GMod2 cartridge (type 60): 64 banks of 8K, then its 2K EEPROM, empty.
Bank 0 the start code, 1-2 the pre-loader, 3-7 the main program, 9-14 its six parts. Every file starts at a bank."""
import struct, sys
O = 'out-cart/'
rom = bytearray(b'\xff' * 0x80000)
def put(bank, b, most): assert len(b) <= most * 8192, (bank, len(b)); rom[bank * 8192:bank * 8192 + len(b)] = b
put(0, open('obj-cart/cartrom.bin', 'rb').read(), 1)
put(1, b'\0' + open(O + 'guidemo', 'rb').read()[2:], 2)
put(3, open(O + 'gdmain.obj', 'rb').read()[2:], 6)
for i, f in enumerate(('gdcfg', 'gdlist', 'gdpick', 'gdmisc', 'gdsave', 'gdabout')): put(9 + i, open(O + f + '.obj', 'rb').read()[2:], 1)
name = b'GUI DEMO V' + sys.argv[1].encode()
crt = b'C64 CARTRIDGE   ' + struct.pack('>IHHBB6x', 0x40, 0x100, 60, 0, 1) + name.ljust(32, b'\0')
assert len(crt) == 64
for b in range(64): crt += b'CHIP' + struct.pack('>IHHHH', 0x2010, 2, b, 0x8000, 0x2000) + rom[b * 8192:b * 8192 + 8192]
crt += b'CHIP' + struct.pack('>IHHHH', 0x810, 0, 0, 0xDE00, 0x800) + b'\xff' * 0x800
open(O + 'guidemo.crt', 'wb').write(crt); print('guidemo.crt', len(crt))
