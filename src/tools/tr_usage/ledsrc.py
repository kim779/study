import os, re, sys, csv, collections
root, mapcsv, out = sys.argv[1], sys.argv[2], sys.argv[3]
known = {r['svcd'] for r in csv.DictReader(open(mapcsv, encoding='utf-8'))}
lit = re.compile(rb'"(?:\d\d[A-Z0-9])?([SRCW][A-Z]{3}[QTRM]\d{3})"')
ctx = re.compile(rb'svcd|ledger|#define|TK_|svc|SendTR|sendTR|SetData', re.I)
EXCL = ('\ubcf5\uc0ac\ubcf8', '_back', 'Wizard_20240827')
rows = []
for d, dirs, fs in os.walk(root):
    dirs[:] = [x for x in dirs if x not in ('.git', '.vs', 'Debug', 'Release', 'x64', 'packages')]
    for f in fs:
        if not f.lower().endswith(('.cpp', '.h', '.c', '.hpp', '.inl', '.py', '.cs')): continue
        p = os.path.join(d, f); rp = os.path.relpath(p, root).replace('\\', '/')
        if rp.startswith('src_7_11/') or any(x in rp for x in EXCL): continue
        try: lines = open(p, 'rb').read().split(b'\n')
        except: continue
        for i, ln in enumerate(lines, 1):
            if ln.lstrip().startswith(b'//'): continue
            for m in lit.finditer(ln):
                if b'//' in ln[:m.start()]: continue
                s = m.group(1).decode()
                ink = s in known; inc = bool(ctx.search(ln))
                if not (ink or inc): continue
                rows.append((s, rp, i, int(ink), int(inc)))
with open(out, 'w', newline='', encoding='utf-8') as fp:
    w = csv.writer(fp); w.writerow(['svcd', 'file', 'line', 'inmap', 'inctx']); w.writerows(rows)
print(len(rows), len({r[0] for r in rows}), sum(1 for r in rows if not r[3]))
print(sorted({r[0] for r in rows if not r[3]}))
