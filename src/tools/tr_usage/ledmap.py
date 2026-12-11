import os, re, sys, csv, collections
root, out = sys.argv[1], sys.argv[2]
RS = re.compile(rb'LEDGER\.Svcd\s*=\s*"([^"]*)"', re.I)
rows = []
for d, _, fs in os.walk(root):
    for f in fs:
        b = open(os.path.join(d, f), 'rb').read()
        if len(b) < 0x58: continue
        t = b[0x25:0x2d]
        if not (t[0:1] != b'\0' and all(32 < c < 127 for c in t)): continue
        if b[0x2e] != 6: continue
        h = b[0x2f:0x4f].split(b'\0')[0].decode('latin1')
        svc = h[3:11] if len(h) >= 11 else ''
        rows.append((t.decode(), f, h, svc, 'trxH'))
        for m in RS.finditer(b):
            line_start = b.rfind(b'\n', 0, m.start()) + 1
            if b[line_start:m.start()].strip().startswith(b"'"): continue
            rows.append((t.decode(), f, h, m.group(1).decode('latin1'), 'script'))
with open(out, 'w', newline='', encoding='utf-8') as fp:
    w = csv.writer(fp); w.writerow(['tr','map','trxh','svcd','src']); w.writerows(rows)
print(len(rows), len({r[1] for r in rows}))
print(collections.Counter(r[0].lower() for r in rows).most_common(20))
print('empty svcd', [r[:3] for r in rows if not re.fullmatch(r'[A-Z]{5}\d{3}', r[3])][:20])
print(collections.Counter(r[2][:3] for r in rows).most_common(10))
