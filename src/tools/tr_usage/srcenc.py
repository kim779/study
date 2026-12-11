import os, re, sys, csv, collections
root, incsv, out = sys.argv[1], sys.argv[2], sys.argv[3]
EXCL = ('\ubcf5\uc0ac\ubcf8', '_back', 'Wizard_20240827')
EXT = ('.cpp', '.h', '.py', '.cs', '.c', '.hpp', '.inl')
W = 4
LIT = re.compile(rb'"[A-Za-z][A-Za-z0-9]{7}"')
def fkey(rel):
    p = rel.split('/'); return '/'.join(p[:2]) if len(p) > 2 else p[0]
files_by_folder = collections.defaultdict(list); enc_folder = set(); cache = {}
for d, dirs, fs in os.walk(root):
    dirs[:] = [x for x in dirs if x not in ('.git', '.vs', 'Debug', 'Release', 'x64', 'packages')]
    for f in fs:
        if not f.lower().endswith(EXT): continue
        p = os.path.join(d, f); rel = os.path.relpath(p, root).replace('\\', '/')
        if rel.startswith('src_7_11/') or any(x in rel for x in EXCL): continue
        files_by_folder[fkey(rel)].append(rel)
        try: b = open(p, 'rb').read()
        except: continue
        if b'US_ENC' in b:
            enc_folder.add(fkey(rel)); cache[rel] = b.split(b'\n')
def lines(rel):
    if rel not in cache:
        try: cache[rel] = open(os.path.join(root, rel), 'rb').read().split(b'\n')
        except: cache[rel] = []
    return cache[rel]
def near(ls, i, tr=None):
    lo, hi = max(0, i - 1 - W), min(len(ls), i + W)
    for j in range(lo, hi):
        if b'US_ENC' in ls[j] and not ls[j].lstrip().startswith(b'//'):
            if j != i - 1 and tr is not None:
                others = [x for x in LIT.findall(ls[j]) if x.strip(b'"').lower() != tr]
                if others: continue
            return 'same' if j == i - 1 else 'near'
    return None
DEF = re.compile(rb'^[A-Za-z_][\w:\*&<> ,]*?\b\w+::(\w+)\s*\([^;]*$')
STAT = re.compile(rb'(?:->|\.)\s*stat\s*=\s*([^;]+);')
wrap_cache = {}
def wrappers(fk):
    if fk in wrap_cache: return wrap_cache[fk]
    W2 = {}
    for f2 in files_by_folder[fk]:
        if not f2.lower().endswith(('.cpp', '.c')): continue
        ls = lines(f2); cur = None; body = []
        def flush():
            if cur is None: return
            txt = b'\n'.join(x for x in body if not x.lstrip().startswith(b'//'))
            if b'trc' not in txt and b'invokeTRx' not in txt: return
            sts = [m.strip() for m in STAT.findall(txt)]
            if not sts: return
            if all(b'US_ENC' in x for x in sts): v = 'Y'
            elif any(b'US_ENC' in x for x in sts): v = '?'
            elif all(re.fullmatch(rb'[\sA-Z_0-9|()]*|NULL|0', x) for x in sts): v = 'N'
            else: v = '?'
            prev = W2.get(cur.decode())
            W2[cur.decode()] = (v if prev is None or prev[0] == v else '?', b' / '.join(sorted(set(sts)))[:60].decode('latin1'))
        for ln in ls:
            m = DEF.match(ln)
            if m:
                flush(); cur = m.group(1); body = []
            elif cur is not None:
                body.append(ln)
        flush()
    wrap_cache[fk] = W2
    return W2
CALL = re.compile(rb'\b(\w+)\s*\(')
def by_wrapper(fk, ln):
    W2 = wrappers(fk)
    for name in CALL.findall(ln):
        n = name.decode()
        if n in W2 and W2[n][0] != '?':
            return W2[n][0], f'wrapper {n}: stat={W2[n][1]}'
    return None
rows = []
for r in csv.DictReader(open(incsv, encoding='utf-8')):
    rel, i = r['file'], int(r['line']); fk = fkey(rel)
    if fk not in enc_folder:
        rows.append({**r, 'enc': 'N', 'why': 'folder has no US_ENC'}); continue
    ls = lines(rel); n = near(ls, i, r['tr'].lower().encode())
    if n:
        rows.append({**r, 'enc': 'Y', 'why': 'US_ENC ' + ('same line' if n == 'same' else f'within {W} lines')}); continue
    if i - 1 < len(ls):
        bw = by_wrapper(fk, ls[i - 1])
        if bw:
            rows.append({**r, 'enc': bw[0], 'why': bw[1]}); continue
    m = re.match(rb'\s*#define\s+(\w+)\s+', ls[i - 1]) if i - 1 < len(ls) else None
    why = 'US_ENC elsewhere in folder'; enc = '?'
    if m:
        name = m.group(1); hit = 0; enc_hit = 0; wv = []
        rx = re.compile(rb'\b' + re.escape(name) + rb'\b')
        for f2 in files_by_folder[fk]:
            l2 = lines(f2)
            for k, ln in enumerate(l2, 1):
                if rx.search(ln) and b'#define' not in ln:
                    hit += 1
                    if near(l2, k): enc_hit += 1; continue
                    bw = by_wrapper(fk, ln)
                    if bw: wv.append(bw)
        wy = [x for x in wv if x[0] == 'Y']; wn = [x for x in wv if x[0] == 'N']
        if enc_hit or wy:
            enc, why = 'Y', f'macro {name.decode()}: ' + (f'US_ENC near {enc_hit}/{hit} uses' if enc_hit else wy[0][1])
        elif wn and len(wn) == hit:
            enc, why = 'N', f'macro {name.decode()}: ' + wn[0][1]
        elif hit: enc, why = 'N?', f'macro {name.decode()}: {hit} uses, none near US_ENC'
    rows.append({**r, 'enc': enc, 'why': why})
with open(out, 'w', newline='', encoding='utf-8') as fp:
    w = csv.DictWriter(fp, fieldnames=list(rows[0].keys())); w.writeheader(); w.writerows(rows)
print(collections.Counter(x['enc'] for x in rows))
