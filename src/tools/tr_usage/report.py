import csv, json, sys, collections
S, outmd, outcsv = sys.argv[1], sys.argv[2], sys.argv[3]
mr = list(csv.DictReader(open(S + '/map_tr2.csv', encoding='utf-8')))
sr = list(csv.DictReader(open(S + '/src_tr2.csv', encoding='utf-8')))
desc = json.load(open(S + '/mapdesc.json', encoding='utf-8'))
import re
okv = lambda v: re.fullmatch(r'[A-Z]{5}\d{3}', v)
MS = collections.defaultdict(collections.Counter); NOH = collections.defaultdict(collections.Counter)
SV = collections.defaultdict(lambda: {'tr': set(), 'maps': set(), 'src': set(), 'files': []})
for r in csv.DictReader(open(S + '/led_map.csv', encoding='utf-8')):
    k = r['tr'].lower()
    if okv(r['svcd']):
        MS[k][r['svcd']] += 1; SV[r['svcd']]['tr'].add(k); SV[r['svcd']]['maps'].add(r['map'] + ('(script)' if r['src'] == 'script' else ''))
    else: NOH[k][r['trxh'].strip() or '(빈값)'] += 1
for r in csv.DictReader(open(S + '/led_src.csv', encoding='utf-8')):
    p = r['file'].split('/'); key = '/'.join(p[:2]) if len(p) > 2 else p[0]
    SV[r['svcd']]['src'].add(key); SV[r['svcd']]['files'].append(f"{r['file']}:{r['line']}")
def svcs(k):
    return '; '.join(f'{x}({n})' for x, n in sorted(MS[k].items()))
T = collections.defaultdict(lambda: {'var': set(), 'maps': {}, 'how': set(), 'src': collections.Counter(), 'files': set(), 'menc': {}, 'led': {}, 'senc': collections.Counter(), 'fenc': {}})
for r in mr:
    t = T[r['tr'].lower()]; t['var'].add(r['tr']); t['maps'][r['map']] = r['how']; t['how'].add('H' if r['how'] == 'header' else 'S')
    if r['how'] == 'header': t['led'][r['map']] = (r['typeh'] == '6')
    prev = t['menc'].get(r['map'], ''); t['menc'][r['map']] = 'Y' if 'Y' in (prev, r['enc']) else ('N' if 'N' in (prev, r['enc']) else r['enc'])
for r in sr:
    t = T[r['tr'].lower()]; t['var'].add(r['tr'])
    p = r['file'].split('/'); key = '/'.join(p[:2]) if len(p) > 2 else p[0]
    t['src'][key] += 1; t['files'].add(f"{r['file']}:{r['line']}"); t['senc'][r['enc']] += 1; t['fenc'][f"{r['file']}:{r['line']}"] = r['enc']
def menc(v):
    if not v['menc']: return ''
    y = sum(1 for e in v['menc'].values() if e == 'Y'); n = len(v['menc'])
    return 'Y' if y == n else ('N' if y == 0 else f'Y {y}/{n}')
def senc(v):
    if not v['senc']: return ''
    order = ['Y', 'N', 'N?', '?']
    ks = [k for k in order if v['senc'][k]]
    return ks[0] if len(ks) == 1 else ' '.join(f'{k}{v["senc"][k]}' for k in ks)
def ledger(v, k=None):
    k = k or next(iter(v['var'])).lower()
    y = sum(1 for e in v['led'].values() if e); n = len(v['led'])
    if k == 'pibopbxq': return '조회공통(pibopbxq)'
    if y == 0: return ''
    return '원장헤더' if y == n else f'원장헤더 {y}/{n}'
def cls(v):
    return '둘다' if v['maps'] and v['src'] else ('맵만' if v['maps'] else '소스만')
keys = sorted(T)
cnt = collections.Counter(cls(T[k]) for k in keys)
with open(outcsv, 'w', newline='', encoding='utf-8-sig') as fp:
    w = csv.writer(fp); w.writerow(['TR', '표기', '구분', '원장', '맵수', '맵암호화', '맵(설명)[암호화]', '맵호출방식', '소스위치수', '소스암호화', '소스 프로젝트', '소스 파일:줄[암호화]', '원장서비스(svcd)(맵수)'])
    for k in keys:
        v = T[k]
        w.writerow([k, '/'.join(sorted(v['var'])), cls(v), ledger(v, k), len(v['maps']), menc(v),
                    '; '.join(f"{m}({desc.get(m.upper(), '')})[{v['menc'].get(m, '')}]" for m in sorted(v['maps'])),
                    ''.join(sorted(v['how'])), len(v['files']), senc(v), '; '.join(sorted(v['src'])),
                    '; '.join(f"{f}[{v['fenc'][f]}]" for f in sorted(v['files'])), svcs(k)])
L = []
L.append('# TR(서비스) 사용 현황 — 맵 + 소스\n')
L.append('## 목차\n\n- [1. 범위와 방법](#1-범위와-방법)\n- [2. 요약](#2-요약)\n- [3. 맵·소스 공통 TR](#3-맵소스-공통-tr)\n- [4. 소스에서만 쓰는 TR](#4-소스에서만-쓰는-tr)\n- [5. 맵에서만 쓰는 TR](#5-맵에서만-쓰는-tr)\n- [6. 암호화가 섞여 있는 TR](#6-암호화가-섞여-있는-tr)\n- [7. 원장 TR](#7-원장-tr)\n- [8. 원장 서비스(svcd)](#8-원장-서비스svcd)\n- [9. 한계](#9-한계)\n')
L.append('## 1. 범위와 방법\n')
L.append('> 2026-12-10 자동 수집. 전체 목록(맵 전부, 소스 파일:줄 전부)은 [TR_Usage.csv](TR_Usage.csv). 프로젝트(소스 폴더)별로 보려면 [TR_ByProject.md](TR_ByProject.md).\n')
L.append('- **맵**: `C:\\IBKS\\IBK투자증권 HTS\\map\\IB` 컴파일된 맵 6,744개. `_mapH.trxC`(오프셋 0x25, [h/mapform.h](../h/mapform.h)) = 헤더 TR(H), 스크립트의 `.Service` / `.ServiceEx` / `.UploadTR_FILE "xxxxxxxx"` 리터럴 = 스크립트 TR(S). 맵 설명은 `map_src`의 `MAPDESC`.')
L.append('- **소스**: `D:\\src\\IBKS\\src` 전체(.cpp/.h/.c/.py/.cs, .bak 제외, 주석 줄 제외). 8자 문자열 리터럴 중 TR 접두사(pi/po/bo/no/ng/bg/bf/pm/go/ax/ch/ho 등)이면서 ① 맵 TR 목록에 있거나 ② 같은 줄에 `SetData`/`sendTR`/`Service`/`#define`/`trCode` 등 송신 문맥이 있는 것.')
L.append('- TR 이름은 대소문자를 구분하지 않고 묶었다(`pooppoop`/`POOPPOOP`). 표기 열에 실제 표기가 모두 나온다.\n')
L.append('### 암호화 판정 기준 (2026-12-11 추가)\n')
L.append('송신 암호화는 Wizard가 `Xecure(DI_ENC)`로 하며, 요청 플래그가 있어야 한다 ([Guard.cpp](../Wizard/Guard.cpp) `Write`/`Service`/`Invoke`, [Stream.cpp](../Wizard/Stream.cpp) 1512). 서버가 `flagENX`를 주거나 `NOENC.TXT`가 있으면 플래그가 있어도 평문.\n')
L.append('| 열 | 값 | 근거 |\n|---|---|---|')
L.append('| 맵암호화 | Y / N / `Y a/b` | 헤더 TR: `_mapH.options & OP_ENC`(0x400, 오프셋 0x15). 스크립트 `Service`/`ServiceEx`: 4번째 인자 mode `& US_ENC`(0x01). `Y a/b` = 이 TR을 쓰는 맵 b개 중 a개만 암호화 |')
L.append('| 소스암호화 | Y | TR 리터럴 줄 또는 앞뒤 4줄에 `US_ENC`(다른 TR이 적힌 줄 제외), 또는 그 TR을 넘기는 송신 래퍼(`->trc`를 채우는 함수)가 `stat = US_ENC…`. `#define` TR이면 그 매크로 사용처 기준 |')
L.append('| | N | 그 프로젝트 폴더에 `US_ENC`가 아예 없음, 또는 송신 래퍼가 `stat`을 `US_PASS`/`US_OOP`/`NULL` 등으로 고정 |')
L.append('| | N? | `#define` TR인데 매크로 사용처 근처에 `US_ENC` 없음 |')
L.append('| | ? | 폴더 안에 `US_ENC`는 있으나 이 TR 근처에는 없음 (래퍼 함수가 정하는 경우 등) → 사람이 확인 |')
L.append('| | `Y2 N1` | 위치별 판정이 섞임 (CSV에 위치마다 [Y]/[N] 표기) |\n')
L.append('### 원장 판정 기준 (2026-12-11 추가)\n')
L.append('| 원장 열 값 | 뜻 |\n|---|---|')
L.append('| 조회공통(pibopbxq) | 원장조회 공통 게이트웨이. 실제 조회는 원장 헤더의 서비스 코드(svcd)로 정해진다 → [PibopbxqServices.md](PibopbxqServices.md) |')
L.append('| 원장헤더 / 원장헤더 a/b | pibopbxq는 아니지만 맵 헤더 `typeH == TH_LEDGER`(6, 오프셋 0x2E)로 원장 헤더를 붙여 보냄 (주문·체결·잔고 계열). a/b = 헤더 TR로 쓰는 맵 b개 중 a개 |')
L.append('| (빈칸) | 원장 아님. 소스에서만 쓰는 TR은 맵 근거가 없어 빈칸 |\n')
L.append('## 2. 요약\n')
L.append(f"| 구분 | TR 수 |\n|---|---|\n| 전체 | {len(keys)} |\n| 맵·소스 공통 | {cnt['둘다']} |\n| 소스에서만 | {cnt['소스만']} |\n| 맵에서만 | {cnt['맵만']} |\n")
top = sorted(keys, key=lambda k: -len(T[k]['maps']))[:15]
mm = collections.Counter(); ss = collections.Counter()
for k in keys:
    e = menc(T[k]); mm['없음' if not e else ('일부' if e.startswith('Y ') else e)] += 1
    e = senc(T[k]); ss['없음' if not e else (e if e in ('Y', 'N', 'N?', '?') else '섞임')] += 1
L.append(f"| 맵 암호화 | TR 수 |\n|---|---|\n| 모두 Y | {mm['Y']} |\n| 일부 Y | {mm['일부']} |\n| 모두 N | {mm['N']} |\n| 맵에 없음 | {mm['없음']} |\n")
L.append(f"| 소스 암호화 | TR 수 |\n|---|---|\n| Y | {ss['Y']} |\n| N | {ss['N']} |\n| N? | {ss['N?']} |\n| ? | {ss['?']} |\n| 섞임 | {ss['섞임']} |\n| 소스에 없음 | {ss['없음']} |\n")
L.append('맵 사용 상위 15: ' + ', '.join(f"`{k}`({len(T[k]['maps'])})" for k in top) + '\n')
def maps_s(v, n=4):
    ms = sorted(v['maps']); s = ', '.join(f"{m} {desc.get(m.upper(), '')}".strip() for m in ms[:n])
    return s + (f' 외 {len(ms)-n}' if len(ms) > n else '')
def src_s(v, n=4):
    ks = [k for k, _ in v['src'].most_common()]; s = ', '.join(ks[:n])
    return s + (f' 외 {len(ks)-n}' if len(ks) > n else '')
def table(title, sel, cols):
    L.append(title + '\n'); L.append('| TR | ' + ' | '.join(c[0] for c in cols) + ' |'); L.append('|---' * (len(cols) + 1) + '|')
    for k in keys:
        v = T[k]
        if cls(v) != sel: continue
        name = '/'.join(sorted(v['var']))
        L.append(f'| `{name}` | ' + ' | '.join(c[1](v).replace('|', '/') for c in cols) + ' |')
    L.append('')
mc = ('맵수', lambda v: str(len(v['maps']))); hw = ('방식', lambda v: ''.join(sorted(v['how'])))
me = ('맵암호화', menc); se = ('소스암호화', senc); ld = ('원장', ledger)
table('## 3. 맵·소스 공통 TR', '둘다', [ld, mc, me, se, hw, ('맵(예)', maps_s), ('소스(프로젝트/폴더)', src_s)])
table('## 4. 소스에서만 쓰는 TR', '소스만', [ld, se, ('소스(프로젝트/폴더)', lambda v: src_s(v, 6)), ('예', lambda v: sorted(v['files'])[0])])
table('## 5. 맵에서만 쓰는 TR', '맵만', [ld, mc, me, hw, ('맵(예)', maps_s)])
L.append('## 6. 암호화가 섞여 있는 TR\n')
L.append('같은 TR인데 화면/위치마다 암호화 여부가 다른 경우. 보안 점검 시 우선 확인 대상.\n')
L.append('| TR | 맵암호화 | 암호화 안 하는 맵(예) | 소스암호화 | 암호화 안 하거나 미확인 소스(예) |\n|---|---|---|---|---|')
for k in keys:
    v = T[k]; e1 = menc(v); e2 = senc(v)
    if not ((e1.startswith('Y ')) or (e2 and e2 not in ('Y', 'N', 'N?', '?') and 'Y' in e2)): continue
    nm = [m for m in sorted(v['maps']) if v['menc'].get(m) != 'Y']
    nf = [f for f in sorted(v['files']) if v['fenc'][f] != 'Y']
    name = '/'.join(sorted(v['var']))
    L.append(f"| `{name}` | {e1} | {', '.join((m + ' ' + desc.get(m.upper(), '')).strip() for m in nm[:4])}{' 외 ' + str(len(nm)-4) if len(nm) > 4 else ''} | {e2} | {', '.join(nf[:3])}{' 외 ' + str(len(nf)-3) if len(nf) > 3 else ''} |")
L.append('')
L.append('## 7. 원장 TR\n')
L.append('원장 헤더를 붙여 보내는 TR (맵 헤더 기준). 원장조회는 `pibopbxq` 하나로 통일되어 있고, 나머지는 주문·체결·잔고 등 전용 TR이다.\n')
L.append('`서비스(svcd)` = 맵 헤더 `_mapH.trxH`(오프셋 0x2F)의 4번째 글자부터 8자리(예 `11CSONAQ411` → `SONAQ411`)와 스크립트 `LEDGER.Svcd = "…"`. 주문 TR은 trxH에 서비스가 없다(빈값 또는 `PIBOSODR`/`11FPIHOSCHG` 같은 TR명) — 서비스가 TR 자체로 정해지는 것으로 보인다.\n')
L.append('| TR | 원장 | 맵수 | 맵암호화 | 소스암호화 | 서비스(svcd) 수 | 서비스(예) / 헤더에 서비스 없는 맵 | 맵(예) |\n|---|---|---|---|---|---|---|---|')
for k in sorted(keys, key=lambda k: -sum(1 for e in T[k]['led'].values() if e)):
    v = T[k]; e = ledger(v, k)
    if not e: continue
    ex = ', '.join(f'`{x}`' for x, _ in MS[k].most_common(5)) + (' 외' if len(MS[k]) > 5 else '')
    nh = ', '.join(f'{x} {n}' for x, n in NOH[k].most_common(3))
    ex = (ex + ('; ' if ex and nh else '') + (f'없음: {nh}' if nh else '')).replace('|', '/')
    L.append(f"| `{'/'.join(sorted(v['var']))}` | {e} | {len(v['maps'])} | {menc(v)} | {senc(v)} | {len(MS[k]) or ''} | {ex} | {maps_s(v, 3)} |")
L.append('')
L.append('## 8. 원장 서비스(svcd)\n')
L.append('원장 헤더 `_ledgerH.svcd`(오프셋 12, 8자리, [h/ledger.h](../h/ledger.h))에 들어가는 서비스 코드. 원장조회(pibopbxq)는 이 값으로 실제 조회가 정해진다. 서비스별 전체 목록(TR, 맵 목록, 소스 위치)은 [TR_LedgerSvcd.csv](TR_LedgerSvcd.csv).\n')
L.append('- 맵: 원장 헤더 맵의 trxH + 스크립트 `LEDGER.Svcd`. 소스: `"SONAQ052"`/`"11CSONAQ411"` 형태 문자열 중 맵에서 쓰는 서비스이거나 같은 줄에 `svcd`/`ledger`/`#define`/`SendTR` 등이 있는 것(주석 제외). 프로젝트별로는 [TR_ByProject.md](TR_ByProject.md) `원장 서비스(svcd)` 열.')
L.append('- 변수로 넘기는 svcd(소스 `CopyMemory(ledger.svcd, sTRCode, …)`, 스크립트 `LEDGER.Svcd = 변수`)는 잡히지 않는다.\n')
allm = {x for x in SV if SV[x]['maps']}; alls = {x for x in SV if SV[x]['src']}
L.append(f"| 구분 | 서비스 수 |\n|---|---|\n| 전체 | {len(SV)} |\n| 맵·소스 공통 | {len(allm & alls)} |\n| 맵에서만 | {len(allm - alls)} |\n| 소스에서만 | {len(alls - allm)} |\n")
pc = collections.Counter(x[:4] for x in SV)
L.append('서비스 접두어 상위: ' + ', '.join(f'`{a}`({n})' for a, n in pc.most_common(12)) + '\n')
pibo = {x for x in SV if 'pibopbxq' in SV[x]['tr']}
other = {x for x in SV if SV[x]['tr'] and 'pibopbxq' not in SV[x]['tr']}
L.append(f"- pibopbxq 맵에서 쓰는 서비스 {len(pibo)}개, pibopbxq 외 TR(pibopbxo/pibopbxb/pibg1304) 맵에서만 쓰는 서비스 {len(other)}개.")
L.append(f"- pibopbxq로 서비스가 없는 맵: {', '.join(m['map'] for m in csv.DictReader(open(S + '/led_map.csv', encoding='utf-8')) if m['tr'].lower() == 'pibopbxq' and not okv(m['svcd']))} (trxH 빈값, 스크립트에서 변수로 정하거나 미사용 화면).\n")
L.append('### 8.1 맵 사용 상위 30\n')
L.append('| 서비스 | TR | 맵수 | 맵(예) | 소스 프로젝트 |\n|---|---|---|---|---|')
for x in sorted(allm, key=lambda x: (-len(SV[x]['maps']), x))[:30]:
    v = SV[x]; ms = sorted(v['maps'])
    L.append(f"| `{x}` | {', '.join(sorted(v['tr']))} | {len(ms)} | {', '.join((m + ' ' + desc.get(m.split('(')[0].upper(), '')).strip() for m in ms[:3])}{' 외 ' + str(len(ms)-3) if len(ms) > 3 else ''} | {', '.join(sorted(v['src'])[:4])}{' 외 ' + str(len(v['src'])-4) if len(v['src']) > 4 else ''} |")
L.append('\n### 8.2 소스에서만 나오는 서비스\n')
L.append('맵(현재 배포 맵 폴더)에서는 쓰지 않고 소스에만 있는 서비스. 소스 전용 화면·Open API 또는 더 이상 안 쓰는 코드.\n')
L.append('| 서비스 | 소스 위치 |\n|---|---|')
for x in sorted(alls - allm):
    fs = sorted(set(SV[x]['files']))
    L.append(f"| `{x}` | {', '.join(fs[:3])}{' 외 ' + str(len(fs)-3) if len(fs) > 3 else ''} |")
L.append('')
with open(S + '/TR_LedgerSvcd.csv', 'w', newline='', encoding='utf-8-sig') as fp:
    w = csv.writer(fp); w.writerow(['서비스(svcd)', 'TR', '맵수', '맵(설명)', '소스 프로젝트', '소스 파일:줄'])
    for x in sorted(SV):
        v = SV[x]
        w.writerow([x, '; '.join(sorted(v['tr'])), len(v['maps']), '; '.join(f"{m}({desc.get(m.split('(')[0].upper(), '')})" for m in sorted(v['maps'])), '; '.join(sorted(v['src'])), '; '.join(sorted(set(v['files'])))])
L.append('## 9. 한계\n')
L.append('- 변수로 넘기는 TR은 잡히지 않는다: 맵 `.SendTr szT`(21곳), `.Service ls_bp_p`류, 소스에서 문자열 조합·멤버 변수로 넘기는 경우.')
L.append('- 맵 폴더에는 현재 메뉴에 없는 화면도 들어 있을 수 있다.\n- 소스 제외 경로(2026-12-10 사용자 지정): `src_7_11/` 전체, 경로에 `복사본` / `_back` / `Wizard_20240827` 이 들어간 파일. 그 밖의 날짜 붙은 사본(예: `CX_Account(운영) - 20240530`)은 포함되어 있다.')
L.append('- 소스 암호화 판정은 정적 근사치다. 래퍼 함수가 TR별로 stat을 정하는 경우(예: CX_INTEREST `MainWnd::OnSendTR`의 TR별 분기)는 `?`로 남는다. 확정은 실행 로그 `[SENDENC]` 의 `req(US_ENC)`/`enc(statENC)`로 한다.')
L.append('- 서버 TR 정의(입출력 레이아웃·설명)와는 대조하지 않았다.')
open(outmd, 'w', encoding='utf-8').write('\n'.join(L) + '\n')
print(len(keys), cnt)
