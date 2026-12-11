import csv, sys, collections, re
S, outmd, outcsv = sys.argv[1], sys.argv[2], sys.argv[3]
sr = list(csv.DictReader(open(S + '/src_tr2.csv', encoding='utf-8')))
st = list(csv.DictReader(open(S + '/stat_sites.csv', encoding='utf-8-sig')))
mr = list(csv.DictReader(open(S + '/map_tr2.csv', encoding='utf-8')))
led = collections.defaultdict(lambda: [0, 0])
for r in mr:
    if r['how'] == 'header':
        led[r['tr'].lower()][1] += 1
        if r['typeh'] == '6': led[r['tr'].lower()][0] += 1
isled = lambda t: t == 'pibopbxq' or (led[t][0] and led[t][0] * 2 >= led[t][1])
PW = {'pibosjg2', 'pibofjgo', 'pibopbxq'}
def pk(f):
    p = f.split('/'); return '/'.join(p[:2]) if len(p) > 2 else p[0]
P = collections.defaultdict(lambda: collections.defaultdict(list))
for r in sr: P[pk(r['file'])][r['tr'].lower()].append(r)
SS = collections.defaultdict(list)
for r in st: SS[r['project']].append(r)
def agg(rs):
    e = {x['enc'] for x in rs}
    return 'Y' if e == {'Y'} else ('N' if e <= {'N'} else ('?' if '?' in e else ('N?' if 'N?' in e else 'mix')))
rows = []
for p in sorted(P):
    trs = P[p]; a = {t: agg(rs) for t, rs in trs.items()}
    todo = sorted(t for t, e in a.items() if e != 'Y')
    if not todo: continue
    ledt = [t for t in todo if isled(t)]
    pri = 'P1' if ledt else 'P2'
    if p.split('/')[0] in ('python', 'tools', 'HTS_OpenAPI(운영)') or 'test' in p.lower(): pri = 'P3'
    names = lambda ts: ', '.join('/'.join(sorted({x['tr'] for x in trs[t]})) + f'[{a[t]}]' for t in ts)
    sites = '; '.join(f"{r['file']}:{r['line']} `{r['code'].strip()}`" for r in SS[p] if not r['has_US_ENC'])
    oks = len([t for t, e in a.items() if e == 'Y'])
    rows.append((pri, p, len(trs), oks, names(ledt), names([t for t in todo if t not in ledt]), sites))
rows.sort(key=lambda r: (r[0], r[1]))
with open(outcsv, 'w', newline='', encoding='utf-8-sig') as fp:
    w = csv.writer(fp); w.writerow(['priority', 'project', 'tr_count', 'already_Y', 'ledger_TR_todo', 'other_TR_todo', 'stat_sites_without_US_ENC', 'status'])
    for r in rows: w.writerow(list(r) + [''])
L = ['| 우선 | 상태 | 프로젝트 | TR | 이미 Y | 원장 TR(미적용) | 그 밖의 TR(미적용) | US_ENC 없는 stat 지정 위치 |', '|---|---|---|---|---|---|---|---|']
for r in rows:
    s = r[6].replace('|', '\\|')
    sl = s.split('; '); s = '; '.join(sl[:3]) + (f' 외 {len(sl)-3}' if len(sl) > 3 else '')
    L.append(f'| {r[0]} | ☐ | {r[1]} | {r[2]} | {r[3] or ""} | {r[4]} | {r[5][:300]}{"…" if len(r[5]) > 300 else ""} | {s or "(래퍼 인자/직접 SendTR — 소스 확인)"} |')
open(outmd, 'w', encoding='utf-8').write('\n'.join(L) + '\n')
print(collections.Counter(r[0] for r in rows), len(rows))
