import os, re, sys, csv, collections
root, mapcsv, out = sys.argv[1], sys.argv[2], sys.argv[3]
maptr = {r['tr'].lower() for r in csv.DictReader(open(mapcsv, encoding='utf-8'))}
pref2 = {t[:2] for t in maptr} | {'ax','ch','ho'}
BAD = {'homepage','nochange','noinline','logcheck','userdrfn','bknotice','usecolor','useimage','axisgrid','axisonly','childpos','chkrange'}
lit = re.compile(rb'"([A-Za-z][A-Za-z0-9]{7})"')
ctx = re.compile(rb'SetData|sendTR|SendTR|SendTr|Service|trxC|trcode|trCode|TRCODE|TrCode|#define|sendTrans|Request|Send\(|_TR|TR_|\btr\w*\s*=', re.I)
skip_ext = ('.bak',)
STRICT = re.compile(rb'(?:\b(?:sendTR|SendTR|SendTr|SetData|Service|ServiceEx|sendTransaction|RequestTR)\s*\(\s*(?:_T\(\s*)?|trc\s*,\s*(?:_T\(\s*)?)"([A-Za-z0-9]{8})"')
EXCL = ('\ubcf5\uc0ac\ubcf8', '_back', 'Wizard_20240827')
rows = []; ctxcnt = collections.Counter()
for d, dirs, fs in os.walk(root):
    dirs[:] = [x for x in dirs if x not in ('.git', '.vs', 'Debug', 'Release', 'x64', 'packages')]
    for f in fs:
        if not f.lower().endswith(('.cpp', '.h', '.py', '.cs', '.c', '.hpp', '.inl')): continue
        p = os.path.join(d, f)
        rp = os.path.relpath(p, root).replace('\\', '/')
        if rp.startswith('src_7_11/') or any(x in rp for x in EXCL): continue
        try: lines = open(p, 'rb').read().split(b'\n')
        except: continue
        for i, ln in enumerate(lines, 1):
            s = ln.lstrip()
            if s.startswith(b'//'): continue
            strict = {x.lower() for x in STRICT.findall(ln)}
            for m in lit.finditer(ln):
                t = m.group(1).decode('latin1'); tl = t.lower()
                if tl in BAD: continue
                if tl[:2] not in pref2 and tl.encode() not in strict: continue
                pre = ln[:m.start()]
                if b'//' in pre: continue
                inmap = tl in maptr; inctx = bool(ctx.search(ln))
                if not (inmap or inctx): continue
                rel = os.path.relpath(p, root).replace('\\', '/')
                rows.append((t, rel.split('/')[0], rel, i, int(inmap), int(inctx)))
with open(out, 'w', newline='', encoding='utf-8') as fp:
    w = csv.writer(fp); w.writerow(['tr', 'proj', 'file', 'line', 'inmap', 'inctx']); w.writerows(rows)
print(len(rows), 'distinct', len({r[0].lower() for r in rows}))
