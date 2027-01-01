"""Generates src/data.c: font, QR code, build info and the demo's lists."""
import datetime, os, re
import qrcode   # pip install qrcode
from qrcode.util import QRData, MODE_8BIT_BYTE, MODE_ALPHA_NUM
ck = open('ck.fnt', 'rb').read()[2:]
assert len(ck) == 2048
# the C64 character for each 2 x 2 pattern (top left, top right, bottom left, bottom right)
quad = {(0, 0, 0, 0): 0x20, (0, 0, 0, 1): 0x6C, (0, 0, 1, 0): 0x7B, (0, 0, 1, 1): 0x62, (0, 1, 0, 0): 0x7C, (0, 1, 0, 1): 0xE1, (0, 1, 1, 0): 0xFF, (0, 1, 1, 1): 0xFE, (1, 0, 0, 0): 0x7E, (1, 0, 0, 1): 0x7F, (1, 0, 1, 0): 0x61, (1, 0, 1, 1): 0xFC, (1, 1, 0, 0): 0xE2, (1, 1, 0, 1): 0xFB, (1, 1, 1, 0): 0xEC, (1, 1, 1, 1): 0xA0}
url = 'https://s.chriskewl.com/8a6d?e='; det = '0.0T0-00-ZZ-DEAD-000000-FF-00'
q = qrcode.QRCode(error_correction=qrcode.constants.ERROR_CORRECT_L, border=0)
q.add_data(QRData(url.encode(), mode=MODE_8BIT_BYTE)); q.add_data(QRData(det.encode(), mode=MODE_ALPHA_NUM)); q.make(fit=True)
M = q.get_matrix(); n = len(M); Q = 2; N = n + 2 * Q; NC = (N + 1) // 2
def light(y, x):
    if y >= N or x >= N: return False
    y -= Q; x -= Q
    if 0 <= y < n and 0 <= x < n: return not M[y][x]
    return True
qrb = []
for rr in range(NC):
    for cc in range(NC):
        pat = tuple(1 if light(2 * rr + dy, 2 * cc + dx) else 0 for dy, dx in ((0, 0), (0, 1), (1, 0), (1, 1)))
        qrb.append(quad[pat])
# build.txt holds the version and the last build number ("1.2 112"). A new minor version (1.2, 1.3)
# starts again at build 1; an iteration of it (1.21) keeps counting.
ver = re.search(r'#define VERSION "(.*?)"', open('src/version.h').read())[1]
last = open('build.txt').read().split() if os.path.exists('build.txt') else []
minor = lambda v: v.split('.')[0] + '.' + v.split('.')[1][:1]
bn = int(last[1]) + 1 if len(last) == 2 and minor(last[0]) == minor(ver) else 1
if bn > 255: raise SystemExit('Build number over 255: make buildnum a u16 (and the byte at the end of each part) first')
open('build.txt', 'w').write('%s %d' % (ver, bn))
now = datetime.datetime.now()
songs = sorted(set("""After All|Against All Odds|Angel|Anytime|Armageddon|Axel F|Baby I Love You|Bad|Big Love|Billie Jean|Brilliant Disguise|Broken Wings|Be Still My Heart|Boys Of Summer|Careless Whisper|Celebration|Cherish|Christmas Wrapping|Close To Me|Crazy For You|Dancing Queen|Don't You Want Me|Drive|Easy Lover|Eternal Flame|Every Breath You Take|Eye Of The Tiger|Faith|Fame|Flashdance|Footloose|Forever Young|Free Fallin'|Get Here|Ghostbusters|Glory Of Love|Hands To Heaven|Heaven|Heart Of Glass|Hold On|Holding Back|Hungry Heart|I Will Survive|In The Air Tonight|Islands|Jessie's Girl|Jump|Just Like Heaven|Karma Chameleon|Kokomo|Kyrie|La Bamba|Lady In Red|Let It Be|Like A Prayer|Live To Tell|Lovesong|Maneater|Material Girl|Missing You|Money For Nothing|Mr. Roboto|Nikita|Nothing Compares|Never Gonna Give|Nine To Five|One More Night|Open Arms|Our House|Owner Of A Heart|Penny Lane|Physical|Pour Some Sugar|Purple Rain|Push It|Rio|Rock Me|Rosanna|Running Up|Sailing|Say You Say Me|Separate Ways|Shout|Sledgehammer|Smooth Operator|Somebody|Sussudio|Sweet Dreams|Take On Me|Tainted Love|Thriller|Time After Time|Total Eclipse Of The Heart (Long Version)|True|Tubular Bells|Under Pressure|Union Of Snake|Up Where We|Uptown Girl|Vienna|Video Killed|Vogue|Wake Me Up|Walk Like|Waterloo|West End Girls|What's Love|When Doves Cry|White Wedding|Wild Boys|With Or Without|Xanadu|You Spin Me|Young Turks|Your Love|Zoom""".split('|')), key=str.lower)
artists = sorted("""00 Commodore64|A Brown|Anon Star Trek|Bach Inventions|Beatles Songs|Billy Joel|Chopin Etudes|DC Star|DC Star and CPR|DC Starr|Disney Themes|Eagles|Elton John|Fleetwood Mac|Games Music|Genesis|Holiday Songs|Journey|Ken Fuller|Led Zeppelin|Michael Jackson|Movie Themes|Queen|Rush|Startravlr|TV Themes|ABBA|Billy Idol|Bon Jovi|Cyndi Lauper|Dire Straits|Duran Duran|Erasure|Eurythmics|Foreigner|Heart|Huey Lewis|INXS|Madonna|Men At Work|Pet Shop Boys|Phil Collins|Police|Prince|Rick Astley|Roxette|Tears For Fears|The Cars|The Cure|Toto|U2|Van Halen|Yes|ZZ Top|Bruce Springsteen|Hall and Oates|Joe Jackson|Kenny Loggins|REO Speedwagon|Simple Minds|Talking Heads|Whitney Houston|Survivor""".split('|'), key=str.lower)
drives = ['Usb0', 'Usb1', 'SD Card', 'Flash', 'Temp', 'Drive 8', 'Drive 9', 'Drive 10', 'Drive 11', 'FTP Server', 'Network', 'RAM Disk']
colnames = ['Black', 'White', 'Red', 'Cyan', 'Purple', 'Green', 'Blue', 'Yellow', 'Orange', 'Brown', 'Lt Red', 'Dk Gray', 'Mid Gray', 'Lt Green', 'Lt Blue', 'Lt Gray']
def cstr(s): return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'
def arr(name, xs): return 'const char *const %s[] = {\n    %s };\n' % (name, ',\n    '.join(cstr(x) for x in xs))
o = ['#include "gui.h"\n']
o.append('const u8 ckfont[2048] = {\n' + ',\n'.join(','.join('0x%02X' % b for b in ck[i:i + 16]) for i in range(0, 2048, 16)) + '};\n')
o.append('const u8 qr_n = %d;\nconst u8 qr[] = {\n' % NC + ',\n'.join(','.join('0x%02X' % b for b in qrb[i:i + NC]) for i in range(0, len(qrb), NC)) + '};\n')
# About's QR code: 25 modules, a white border of 2, half a character down. ck.fnt has the half blocks but not the
# quarters, so page 1 of About borrows ten of its glyphs for them (about.c) and puts them back
import segno     # the same code, square for square, as SIDAmp's About: every program shows this one
aq = segno.make('https://chriskewl.com', error='m', boost_error=False, micro=False)
am = [[0] * 30] + [[0 if x else 1 for x in row] + [0] for row in aq.matrix_iter(border=2)]     # 1 = white
HALF = {0: 0x20, 15: 0xA0, 5: 0x61, 10: 0xE1, 12: 0x62, 3: 0xE2}                        # bits: 1 up left, 2 up right, 4 down left, 8 down right
SLOT = [0x6C, 0x7B, 0x7C, 0x7E, 0x7F, 0xEC, 0xFB, 0xFC, 0xFE, 0xFF]
PAT = [p for p in range(16) if p not in HALF]; code = {**HALF, **dict(zip(PAT, SLOT))}
def glyph(p):
    up = (0xF0 if p & 1 else 0) | (0x0F if p & 2 else 0); dn = (0xF0 if p & 4 else 0) | (0x0F if p & 8 else 0)
    return [up] * 4 + [dn] * 4
aqb = [code[am[r][c] | am[r][c + 1] << 1 | am[r + 1][c] << 2 | am[r + 1][c + 1] << 3] for r in range(0, 30, 2) for c in range(0, 30, 2)]
def bl(name, xs): return 'const u8 %s[] = { %s };\n' % (name, ','.join('0x%02X' % x for x in xs))
open('src/aboutqr.c', 'w').write('#include "gui.h"\n#pragma rodata-name ("OVRO6")\n' + bl('aqr', aqb) + bl('aq_slot', SLOT)
    + bl('aq_quad', sum((glyph(p) for p in PAT), [])) + bl('aq_ck', sum((list(ck[s * 8:s * 8 + 8]) for s in SLOT), [])))
o.append('const char *const builddate = "%s";\nconst char *const buildtime = "%s";\nconst u8 buildnum = %d;\n' % (now.strftime('%Y-%m-%d'), now.strftime('%H:%M'), bn & 255))
# the build line: a public release (PUBLIC=1 sh build.sh) shows only the date and time here; About always has the number
o.append('const char *const buildline = "%s%s";\n' % ('' if os.environ.get('PUBLIC') else 'Build %d ' % bn, now.strftime('%Y-%m-%d %H:%M')))
o.append(arr('songs', songs) + 'const u8 nsongs = %d;\n' % len(songs))
# the folder names are only shown by the folder picker, so they live in its part (a file of their own: see addbbs.c)
open('src/artists.c', 'w').write('#include "gui.h"\n#pragma rodata-name ("OVRO3")\n' + arr('artists', artists) + 'const u8 nartists = %d;\n' % len(artists))
o.append(arr('drives', drives) + 'const u8 ndrives = %d;\n' % len(drives))
o.append(arr('colnames', colnames))
open('src/data.c', 'w').write('\n'.join(o))
print('QR', q.version, NC, 'songs', len(songs), 'artists', len(artists), 'build', bn)
