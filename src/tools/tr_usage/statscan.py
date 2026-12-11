import os, re, sys, csv, collections
root, out = sys.argv[1], sys.argv[2]
sr = list(csv.DictReader(open('src_tr2.csv', encoding='utf-8')))
def pk(f):
    p = f.split('/'); return '/'.join(p[:2]) if len(p) > 2 else p[0]
projs = {pk(r['file']) for r in sr}
RS = re.compile(rb'(\w+(?:->|\.))stat\s*(\|?=)\s*([^;]*);')
EXCL = ('\ubcf5\uc0ac\ubcf8', '_back', 'Wizard_20240827')
rows = []
for p in sorted(projs):
    base = os.path.join(root, p)
    if not os.path.isdir(base): continue
    for d, dirs, fs in os.walk(base):
        dirs[:] = [x for x in dirs if x not in ('.git', '.vs', 'Debug', 'Release', 'x64', 'packages')]
        for f in fs:
            if not f.lower().endswith(('.cpp', '.h', '.c')): continue
            fp = os.path.join(d, f); rp = os.path.relpath(fp, root).replace('\\', '/')
            if rp.startswith('src_7_11/') or any(x in rp for x in EXCL): continue
            for i, ln in enumerate(open(fp, 'rb').read().split(b'\n'), 1):
                if ln.lstrip().startswith(b'//'): continue
                for m in RS.finditer(ln):
                    v = m.group(3).decode('latin1').strip()
                    o = m.group(1).decode('latin1')
                    if re.search(r'alert|second|rts', o, re.I) or re.search(r'(->|\.)stat\b', v): continue
                    if not re.search(r'US_|NULL|^0$|\bmode\b|\bstat\b|\bflag|\benc|0x', v, re.I): continue
                    rows.append((p, rp[len(p)+1:], i, m.group(1).decode('latin1') + 'stat ' + m.group(2).decode() + ' ' + v, 'Y' if 'US_ENC' in v else ''))
with open(out, 'w', newline='', encoding='utf-8-sig') as fp:
    w = csv.writer(fp); w.writerow(['project', 'file', 'line', 'code', 'has_US_ENC']); w.writerows(rows)
c = collections.Counter(r[0] for r in rows); print(len(rows), len(c), sum(1 for r in rows if r[4]))
for r in rows[:15]: print(r)
