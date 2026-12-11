import csv, sys, re, collections, os
S, out = sys.argv[1], sys.argv[2]
sr = list(csv.DictReader(open(S + '/src_tr2.csv', encoding='utf-8')))
mr = list(csv.DictReader(open(S + '/map_tr2.csv', encoding='utf-8')))
led = collections.defaultdict(lambda: [0, 0])
for r in mr:
    if r['how'] == 'header':
        led[r['tr'].lower()][1] += 1
        if r['typeh'] == '6': led[r['tr'].lower()][0] += 1
def ledger(t):
    t = t.lower()
    if t == 'pibopbxq': return '조회공통'
    y, n = led.get(t, (0, 0))
    if not y or y * 2 < n: return ''
    return '원장헤더' if y == n else f'원장헤더 {y}/{n}'
ok = lambda v: re.fullmatch(r'[A-Z]{5}\d{3}', v)
LS = collections.defaultdict(lambda: collections.defaultdict(list))
for r in csv.DictReader(open(S + '/led_src.csv', encoding='utf-8')):
    LS['/'.join(r['file'].split('/')[:2]) if r['file'].count('/') > 1 else r['file'].split('/')[0]][r['svcd']].append(r)
def pkey(f):
    p = f.split('/'); return '/'.join(p[:2]) if len(p) > 2 else p[0]
def slug(s):
    return re.sub(r'[^\w\- ]', '', s.lower()).replace(' ', '-')
P = collections.defaultdict(lambda: collections.defaultdict(list))
for r in sr: P[pkey(r['file'])][r['tr'].lower()].append(r)
nofolder = {pkey(r['file']) for r in sr if r['why'] == 'folder has no US_ENC'}
def agg(rs):
    c = collections.Counter(x['enc'] for x in rs)
    ks = [k for k in ('Y', 'N', 'N?', '?') if c[k]]
    return ks[0] if len(ks) == 1 else ' '.join(f'{k}{c[k]}' for k in ks)
L = ['# 프로젝트별 TR(서비스) 사용 · 암호화 여부\n']
L.append('## 목차\n\n- [1. 보는 법](#1-보는-법)\n- [2. 프로젝트 요약](#2-프로젝트-요약)\n- [3. 프로젝트별 상세](#3-프로젝트별-상세)\n')
L.append('## 1. 보는 법\n')
L.append('> 2026-12-11 자동 생성. TR 기준 전체 현황은 [TR_Usage.md](TR_Usage.md), 원장조회 서비스 코드는 [PibopbxqServices.md](PibopbxqServices.md).\n')
L.append('- 대상: `D:\\src\\IBKS\\src` 아래 프로젝트 폴더(최상위/2단계 폴더 단위). 제외: `src_7_11/`, 경로에 `복사본`·`_back`·`Wizard_20240827`.')
L.append('- 수집: 8자 TR 리터럴이 송신 문맥(`sendTR("…")`, `SetData("…")`, `->trc` 복사, `#define`)에 있거나 맵 TR 목록에 있는 것. 변수로 넘기는 TR은 빠진다.')
L.append('- **원장**: `조회공통` = pibopbxq(원장조회 게이트웨이), `원장헤더` = 맵 헤더가 TH_LEDGER인 주문·체결·잔고 TR, 빈칸 = 원장 아님(또는 맵 근거 없음). 맵 절반 미만만 원장헤더인 TR(`pooppoop` 5/1363, `pibosjgo` 1/40)은 예외로 보고 빈칸.')
L.append('- **암호화** (TR 위치마다 판정, 여러 위치면 `Y2 N1`처럼 개수 표시)\n  - `Y`: 호출 줄 또는 앞뒤 4줄에 `US_ENC`, 또는 그 TR을 넘기는 **송신 래퍼 함수**(`->trc`를 채우는 함수) 안에서 `stat = US_ENC…`\n  - `N`: 프로젝트 폴더에 `US_ENC`가 아예 없음, 또는 송신 래퍼가 `stat`을 `US_PASS`/`US_OOP`/`NULL` 등으로 고정\n  - `N?`: `#define` TR인데 사용처 근처·래퍼 어디에도 `US_ENC` 근거 없음\n  - `?`: 폴더엔 `US_ENC`가 있으나 이 TR은 판정 근거를 못 찾음(stat을 인자로 받는 래퍼 등) → 사람이 확인\n- 요약 표의 `폴더에 US_ENC`는 그 프로젝트 소스 어디에든 `US_ENC`가 있는지다. `있음`이어도 TR마다 쓰는지는 다르다.')
L.append('- **원장 서비스(svcd)**: 그 프로젝트 소스에 있는 원장 서비스 코드 문자열(`ledger.svcd`에 넣는 8자리, 예 `SONAQ052`). 형식 `[SRCW]xxx[QTRM]999`이면서 맵에서 쓰는 서비스이거나 같은 줄에 `svcd`/`ledger`/`#define`/`SendTR` 등이 있는 것. 어느 TR로 나가는지까지는 따지지 않았다(대부분 pibopbxq, 주문 계열은 `SONAT…`). 변수로 넘기는 svcd(예: IB0000A3 인쇄)는 빠진다.')
L.append('- 확정은 실행 로그 `[SENDENC] req(US_ENC)=… enc(statENC)=…`로 한다.\n')
L.append('## 2. 프로젝트 요약\n')
L.append('| 프로젝트 | TR 수 | 원장 TR | 원장 서비스(svcd) | 암호화(Y) | 평문(N) | 평문 추정(N?) | 확인 필요(?) | 폴더에 US_ENC | 사용 서비스(TR) |\n|---|---|---|---|---|---|---|---|---|---|')
order = sorted(P)
for p in order:
    trs = P[p]
    a = [agg(rs) for rs in trs.values()]
    y = sum(1 for x in a if x == 'Y' or x.startswith('Y'))
    n = sum(1 for x in a if x == 'N'); n2 = sum(1 for x in a if x == 'N?')
    q = len(a) - y - n - n2
    lg = sum(1 for t in trs if ledger(t))
    svc = ', '.join('/'.join(sorted({x['tr'] for x in trs[t]})) for t in sorted(trs, key=lambda t: (ledger(t) == '', t)))
    L.append(f"| [{p}](#{slug(p)}) | {len(trs)} | {lg or ''} | {', '.join(sorted(LS[p])) if p in LS else ''} | {y or ''} | {n or ''} | {n2 or ''} | {q or ''} | {'없음' if p in nofolder else '있음'} | {svc} |")
L.append('\n## 3. 프로젝트별 상세\n')
for p in order:
    L.append(f'### {p}\n')
    if p in nofolder: L.append('> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.\n')
    L.append('| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |\n|---|---|---|---|')
    for t in sorted(P[p], key=lambda t: (ledger(t) == '', t)):
        rs = P[p][t]; names = '/'.join(sorted({x['tr'] for x in rs}))
        locs = ', '.join(f"{x['file'][len(p)+1:]}:{x['line']}[{x['enc']}]" for x in sorted(rs, key=lambda x: (x['file'], int(x['line'])))[:6])
        more = f' 외 {len(rs)-6}' if len(rs) > 6 else ''
        L.append(f"| `{names}` | {ledger(t)} | {agg(rs)} | {locs}{more} |")
    if p in LS:
        L.append('\n원장 서비스(svcd): ' + ', '.join(f"`{k}` ({v[0]['file'][len(p)+1:]}:{v[0]['line']}{' 외 ' + str(len(v)-1) if len(v) > 1 else ''})" for k, v in sorted(LS[p].items())))
    L.append('')
open(out, 'w', encoding='utf-8').write('\n'.join(L) + '\n')
print(len(P), 'projects')
