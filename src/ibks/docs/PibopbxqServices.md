---
project: ibks
category: reference
status: 작성됨
updated: 2026-11-23
---

# piboPBxQ 원장조회 서비스 목록

## 목차

- [1. 요약](#1-요약)
- [2. 검색 방식](#2-검색-방식)
  - [2.1 맵 화면 (map_src/IB)](#21-맵-화면-map_srcib)
  - [2.2 DLL 화면 (src/APPL)](#22-dll-화면-srcappl)
- [3. 결과 파일](#3-결과-파일)
- [4. 주의할 점](#4-주의할-점)
- [5. 다시 돌리는 방법](#5-다시-돌리는-방법)
- [관련 문서](#관련-문서)

---

## 1. 요약

| 항목 | 값 |
|---|---|
| piboPBxQ를 쓰는 맵 화면 | **1,108개** (`map_src/IB`) |
| piboPBxQ를 쓰는 DLL 화면 프로젝트 | **24개** (`src/APPL`) |
| 서비스 코드 수 (중복 제거) | **538개** (맵 527개 + DLL에만 있는 11개) |
| 많이 쓰는 서비스 | SACMT238(19화면), SACMQ913(14), SDLDQ003(13), SDPAQ066(13), SONAQ112(12) |
| 서비스 접두어 상위 | SACM 55, SONA 47, SOFF 35, SONB 35, SLNA 26, SACA 25, SBPG 24 |

- piboPBxQ는 원장(LEDGER) 헤더를 붙여 보내는 공통 TR입니다. 실제로 어떤 조회인지는 원장 헤더의 **서비스 코드(svcd, 8자리)**로 정해집니다.
- 그래서 목록은 "화면 → 서비스 코드" 형태로 만들었습니다.

## 2. 검색 방식

### 2.1 맵 화면 (map_src/IB)

맵 파일 헤더에 TR과 서비스가 고정으로 적혀 있습니다.
```
TRXCODE("piboPBxQ")
HEADER(LEDGER)
TRXH("11CSONAQ411")      <- 2자리 코드 + 1자리 구분 + 서비스 8자리
```

| 단계 | 내용 |
|---|---|
| 대상 | `TRXCODE("piboPBxQ")`가 있는 맵 (대소문자 무시). map_src 안의 piboPBxQ는 모두 이 형태였음 (TRXCODE 3,492건, 그 외는 VBS 파일쓰기 문자열 2건) |
| 서비스 | `TRXH` 값의 4번째 글자부터 8자리. 구분자는 대부분 `C`이고 일부는 숫자 (`110SONAT611`, `315SACAT502` 등 8건) |
| 스크립트 변경 | 스크립트에서 `LEDGER.Svcd = "..."`로 서비스를 바꾸는 경우도 추가 (주석 줄 제외). 3건: IB1001FF SONAQ222, IB303040 SDPET014·SDPET015 |
| TRXH 없음 | 3개: IB103300, IB192200, IB8101AE. 헤더에 서비스가 없고 스크립트에서도 Svcd를 정하지 않음. 수동 확인 필요 |

### 2.2 DLL 화면 (src/APPL)

C++ 화면은 원장 구조체에 서비스를 넣고 보냅니다.
```cpp
CopyMemory(ledger->svcd, "SONBQ101", 8);
SendTR("piboPBxQ", US_ENC, &data[0], data.size(), TK_SONBQ101);
```

| 단계 | 내용 |
|---|---|
| 대상 프로젝트 | `.cpp/.h` 중 하나라도 `pibopbxq`가 있는 프로젝트. 이름에 `_back`, `back`, `test`, `bak`, `old`가 들어간 폴더는 제외 |
| 서비스 | 프로젝트 안의 8자리 서비스 형태 문자열(`"SONBQ101"`, `"11CSONAQ411"` 등). `KOSPI200` 같은 오탐은 제외 |
| TR 확인 | 서비스 문자열 뒤 80줄 안에서 처음 나오는 `SendTR`/`SetData`/`LedgerTR` 등의 TR 이름을 기록 (`sent_tr` 열) |
| 서비스 목록 반영 | `sent_tr`가 pibopbxq이거나 확인 불가(`?`)인 것만 `pibopbxq_services.csv`에 넣음. 확인 불가는 프로젝트명 뒤에 `(TR?)` 표시 |

`sent_tr` 결과: pibopbxq 46건, 확인 불가 15건, 다른 TR 4건 (pibofjgo 2, pibosjgo 1, pibopbxo 1). 다른 TR로 보내는 4건은 서비스 목록에서 뺐습니다.

## 3. 결과 파일

모두 `ibks/docs/pibopbxq/` 폴더에 있습니다. CSV는 UTF-8(BOM)이라 엑셀에서 바로 열립니다.

| 파일 | 내용 |
|---|---|
| `pibopbxq_services.csv` | **서비스 기준 목록.** 서비스, 맵 화면 수, 맵 목록, DLL 프로젝트 수, DLL 프로젝트 목록 |
| `pibopbxq_maps.csv` | 맵 기준 목록. 맵, 화면 제목(TITLE), 코드(앞 3자리), 서비스, 출처(TRXH / script / TRXH none) |
| `pibopbxq_appl.csv` | DLL 프로젝트 기준 목록. 프로젝트, 서비스, sent_tr, 파일, 비고(동적 svcd 등) |
| `pibopbxq_only_old_tree.txt` | `map_src/map`(옛 트리)에만 있는 piboPBxQ 맵 197개 (TT 190, TE 6, AM 1) |

## 4. 주의할 점

- **기준 트리:** 맵은 `map_src/IB`(최근 수정 2026-11-13)를 기준으로 했습니다. `map_src/map`(최근 수정 2026-07-03)은 옛 사본으로 보고 제외했습니다. 그쪽에만 있는 맵은 TT/TE/AM 계열 197개이며 별도 파일로 남겼습니다.
- **DLL 화면은 근사치입니다.** 문자열 검색이라 같은 프로젝트의 다른 TR용 서비스가 섞일 수 있습니다. `(TR?)` 표시는 서비스가 헤더에 `#define`되어 있거나 변수로 넘겨져 TR을 자동으로 확인하지 못한 경우입니다. 예: IB100700 SONAT060/061(주문 계열), IB191000·IB202200·IB202700 SONBQ021.
- **동적 서비스:** `CopyMemory(&ledger.svcd, sTRCode, ...)`처럼 변수로 넣는 곳은 `pibopbxq_appl.csv` 비고에 "dynamic svcd"로 남겼습니다. 변수에 들어가는 값이 문자열로 프로젝트 안에 있으면 목록에 잡혀 있습니다. IB0000A3(인쇄)은 호출하는 쪽에서 서비스를 넘겨받아 서비스 문자열이 없습니다.
- **같은 화면 DLL의 여러 사본:** IB191000, IB202200[멀티쓰레딩], IB202700[서버최적화]처럼 사본 프로젝트도 각각 집계됩니다.

## 5. 다시 돌리는 방법

```
python -I D:\src\IBKS\src\tools\pbxq_scan.py D:\src\IBKS\src\ibks\docs\pibopbxq
```
- 맵과 DLL 소스를 모두 다시 읽어 위 4개 파일을 새로 씁니다. 수십 초 걸립니다.
- 소스는 읽기만 하고 수정하지 않습니다.

## 관련 문서

- [[MigrationSpec_SocketToDrawing.md]] — 원장(LEDGER) 헤더와 TR 송수신 구조
- [[_Index.md]] — ibks 문서 홈
