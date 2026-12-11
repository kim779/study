import os, re, sys, csv, struct
root, out = sys.argv[1], sys.argv[2]
pat = re.compile(rb'\.(Service|ServiceEx|SendTr|SendTR|UploadTR_FILE)\s*(\(?)\s*"([A-Za-z0-9]{8})"([^\r\n]*)', re.I)
def split_args(s):
    args, cur, dep, q = [], '', 0, False
    for ch in s:
        if ch == '"': q = not q
        if not q:
            if ch == '(': dep += 1
            elif ch == ')':
                if dep == 0: break
                dep -= 1
            elif ch == ',' and dep == 0:
                args.append(cur.strip()); cur = ''; continue
            elif ch == "'" : break
        cur += ch
    if cur.strip(): args.append(cur.strip())
    return args
def ev(a):
    a = a.strip()
    m = re.fullmatch(r'&[Hh]([0-9A-Fa-f]+)&?', a)
    if m: return int(m.group(1), 16)
    if re.fullmatch(r'\d+', a): return int(a)
    return None
rows = []
for d, _, fs in os.walk(root):
    for f in fs:
        p = os.path.join(d, f); b = open(p, 'rb').read()
        if len(b) < 0x58: continue
        opt = struct.unpack('<I', b[0x15:0x19])[0]
        t = b[0x25:0x2d]
        if t[0:1] != b'\0' and all(32 < c < 127 for c in t):
            rows.append((t.decode(), 'header', f, 'Y' if opt & 0x400 else 'N', 'OP_ENC' if opt & 0x400 else '', 'Y' if opt & 0x800 else '', b[0x2e]))
        for m in pat.finditer(b):
            how = m.group(1).decode(); rest = m.group(4).decode('latin1')
            rest = rest[1:] if rest.lstrip().startswith(',') else rest
            args = split_args(rest.lstrip().lstrip(','))
            enc, note = '?', ''
            if how.lower() in ('service', 'serviceex'):
                if len(args) >= 3:
                    v = ev(args[2]); note = 'mode=' + args[2][:20]
                    if v is not None: enc = 'Y' if v & 1 else 'N'
                else: note = 'mode 없음'
            else: note = how
            rows.append((m.group(3).decode(), 'script.' + how, f, enc, note, '', ''))
with open(out, 'w', newline='', encoding='utf-8') as fp:
    w = csv.writer(fp); w.writerow(['tr', 'how', 'map', 'enc', 'note', 'ca', 'typeh']); w.writerows(rows)
import collections
print(len(rows), collections.Counter((r[1].split('.')[0], r[3]) for r in rows))
print(collections.Counter(r[4] for r in rows if r[3] == '?').most_common(15))
