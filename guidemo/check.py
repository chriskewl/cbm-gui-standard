# a part that calls another must keep its work bytes where the other can't reach
import re, sys
m = open((sys.argv[1] if len(sys.argv) > 1 else 'obj') + '/guidemo.map').read()
def seg(n):
    r = re.search(r'^' + n + r'\s+(\S+)\s+(\S+)', m, re.M)
    return (int(r.group(1), 16), int(r.group(2), 16)) if r else None
ends = {i: seg('OVRO%d' % i)[1] for i in (1, 2, 3, 4)}
b1 = seg('OVBS1')
# part 2 (lists) may: Config never calls it, only the other way round, and it is fetched again after
bad = [i for i in ends if i != 2 and ends[i] >= b1[0]]
if ends[2] >= 0xD000: sys.exit("part 2 is too big")
if bad: sys.exit('part(s) %s reach Config work bytes at $%04X' % (bad, b1[0]))
# work bytes in a part's own slot must stay clear of Config's too
for n in ('OVBS3', 'OVBS4', 'OVBS5', 'OVBS6'):
    b = seg(n)
    if b and b[1] >= b1[0]: sys.exit('%s reaches Config work bytes: $%04X' % (n, b[1]))
if seg('BSS')[1] >= 0xAE80: sys.exit('main memory is full')
print('parts end:', ' '.join('%d:$%04X' % (i, ends[i]) for i in ends), ' Config bytes at $%04X' % b1[0])
