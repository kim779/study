---
project: ibks
category: plan
status: 진행중
updated: 2026-12-13
---

# US_ENC 송신 암호화 — 프로젝트별 실제 수정 내역

## 목차

- [1. 요약](#1-요약)
- [2. 적용 원칙](#2-적용-원칙)
- [3. 수정 완료](#3-수정-완료)
- [4. 수정 필요 (필수)](#4-수정-필요-필수)
- [5. 수정 권장 (정보계 · 결정 필요)](#5-수정-권장-정보계--결정-필요)
- [6. 수정 불필요 (이미 암호화)](#6-수정-불필요-이미-암호화)
- [7. 테스트 방법](#7-테스트-방법)
- [8. 화면별 원장 서비스(svcd) 암호화 현황](#8-화면별-원장-서비스svcd-암호화-현황)
- [9. 확정 대상 목록 (사용자 추림, 2026-12-11)](#9-확정-대상-목록-사용자-추림-2026-12-11)
- [10. 테스트 중 발견 — 후속 과제 (12-14)](#10-테스트-중-발견--후속-과제-12-14)
- [관련 문서](#관련-문서)

---

## 1. 요약

대상: 원장 서비스(`ledger.svcd`)를 쓰는 네이티브(C++) 프로젝트 29개. 2026-12-11 소스 정적 확인 기준(주석 블록·미빌드 파일 제외).

| 구분 | 프로젝트 수 | 수정 줄 수 |
|---|---|---|
| 수정 완료 (사용자 수정, 리뷰 완료) | 3 | 7 |
| 수정 필요 — 계좌·비밀번호·원장·주문·잔고 | 18 | 약 40 |
| 수정 불필요 — 이미 `US_ENC` 또는 시세 TR만 사용 | 11 | 0 |

| # | 프로젝트 | 상태 | 수정 위치 |
|---|---|---|---|
| 1 | APPL/IB0000A3 - 인쇄 | **완료 (12-14 테스트 OK)** | MainDlg.cpp:87 |
| 2 | APPL/IB0000x2 - DDE엑셀시세연동 | **완료 (12-14 테스트 OK)** | MapWnd.cpp:2898 (+ 권장 InterMon.cpp:53) |
| 3 | APPL/IB100300 - 주식클릭주문(운영) | **수정 (12-13, 테스트 전)** | MapWnd.cpp:2391, 2468, 2555, 2837, 2922, 3296 (2519는 주석) |
| 4 | APPL/IB110600 - 주식실시간매매현황 | **수정 (12-13, 테스트 전)** | MapWnd.cpp:735 |
| 5 | APPL/IB202200[멀티쓰레딩] | **완료** | MainWnd.cpp:1277 |
| 6 | APPL/IB300200 - 선물옵션클릭주문(운영) | **완료** | MapWnd.cpp:1824, 1828 |
| 7 | APPL/IB300600(운영) | 불필요 | – |
| 8 | APPL/IB300700 - 선물옵션복수계좌클릭주문(운영) | 불필요 | – |
| 9 | APPL/IB300800+-+선물옵션스탑로스 | **수정 (12-13, 테스트 전)** | MainWnd.cpp:3616, 4521, 4533, 4951 |
| 10 | APPL/IB300900-(상품선물클릭주문)(운영) | 불필요 | – |
| 11 | APPL/IB301000 - 주식선물클릭주문(운영) | 불필요 | – |
| 12 | APPL/IB310600 - 선물실시간매매현황 | **수정 (12-13, 테스트 전)** | MapWnd.cpp:676 |
| 13 | APPL/IB315400 - 상품선물옵션복수계좌설정 | **수정 (12-13, 테스트 전)** | MapWnd.cpp:909, 1081 |
| 14 | APPL/IB650001 - 복수계좌그룹편집 | 불필요 | – |
| 15 | APPL/IB871000 - 복수계좌체결내역 | 필요 | MapWnd.cpp:387 |
| 16 | APPL/IB885200 - 주식클릭주문 | **수정 (12-13, 테스트 전)** | MapWnd.cpp:1607, 1927, 2010 |
| 17 | APPL/IBXXXX00-선옵잔고(운영) | **완료 (12-14 테스트 OK)** | MapWnd.cpp:593, 621, 922 |
| 18 | APPL/IBXXXX01-운영 | **완료** | MapWnd.cpp:700, 736, 1053 |
| 19 | APPL/IBXXXX02 | **수정만, 테스트 생략 — HTS 미호출(AXIS 호출부 주석), Open API는 IBXXXX02 잔고조회 미사용 방향 (12-14)** | MapWnd.cpp:520, 537, 827 |
| 20 | AXIS | **운영 소스 반영(12-14, 사용자). DF_CDDUSE가 개발·운영 모두 주석이라 호출 안 됨 → 테스트 생략** | MainFrm.cpp:17519, 17538 (+ 권장 7857 외) |
| 21 | CONTROL/CX_Account(운영) | 불필요 | – |
| 22 | CONTROL/CX_INTEREST(운영) | **수정 (12-13, 테스트 전)** | MainWnd.cpp:1380, 1390, 1401, 2412 |
| 23 | CONTROL/CX_OrderCfg | 불필요 | – |
| 24 | CONTROL/Cx_NotifyEx | **수정만, 테스트 생략 — 미사용 확인(12-14): CONTROL.INI 등록·dev 배포는 돼 있으나 map_src·배포 map 사용 0건(CX_Notify는 211개), 소스 참조는 IB200300 common/cx_notify.cpp뿐인데 프로젝트 미포함·호출 없음** | controlWnd.cpp:375, 410 |
| 25 | CONTROL/IMaxContainer | 불필요 | – |
| 26 | CONTROL/ibk_chart_dll_20220831 | **수정 (12-13, 테스트 전)** | AxMCtrl/ConfigBar_Pru.cpp:470, 1581 |
| 27 | HTS_OpenAPI(운영)/IBKSConnector | 필요 | IBKSConnectorCtl.cpp:1359, 1445, 1536, 1634, 3962 |
| 28 | HTS_OpenAPI(운영)/IBKSConnector_test | 필요 | IBKSConnectorCtl.cpp:4877 |
| 29 | IBK_DRFN/ProjSrc | **제외 (12-13) — 타사 소스** | SrcDrfn/DrCommon/TreeListMng/AgentTreeList.cpp:3687, 3747 |

## 2. 적용 원칙

> **비밀번호 필드 방식 (12-13 정리, US_ENC와 별개)** — 소스마다 세 가지가 섞여 있다. ① 일방향 SHA256: 원장 `epwd`(44, `hsiz="44"`)에 `CX_SHA256.DLL axEncrypt`, 본문 비밀번호 칸은 `"HEAD"` (맵은 `System.EncryptSHA` / DLL은 `encSHAx`로 같은 값) ② `encPASSx`: `dt_crypt.dll`, 키=계좌 앞 8자리, 본문 칸에 넣음 ③ **원문 그대로**. ③인 곳(IB110600·IB310600 SACMT238, IB100300 SONAQ200·SONAQ222·PIHOFEE `zPwd`)은 US_ENC 전까지 비밀번호 원문이 평문 송신이었다. 필드 자체를 ①로 바꾸는 건 서버의 서비스별 epwd 검증 지원 여부에 달려 있어 **별도 과제**.

- 화면은 `_userTH.stat`에 `US_ENC`(0x01)를 켜서 요청하고, 실제 암호화는 Wizard가 송신 직전에 한다(`Xecure(DI_ENC)` → `statENC`). 자세한 구조는 [US_ENC_Rollout.md §2](US_ENC_Rollout.md#2-암호화가-실제로-일어나는-곳-wizard).
- **기존 플래그는 유지하고 `US_ENC`만 OR** 한다. `US_PASS`(대기 알림 생략), `US_KEY`(컨트롤 응답 키), `US_OOP`, `US_CA`(서명), `US_XRTM`은 그대로 둔다.
- **시세 조회 TR은 평문 유지**: `pooppoop`, `PIBO1003`, `PIBO3002`/`PIHO3002`, `PIBO3101`, `pibo5101~5104`, `PIBO4013` 등 (계좌·비밀번호 없음, 호출 빈도 높음).
- 코드 주석은 영어만. 소스는 CP949 — iconv로 변환해 수정.

## 3. 수정 완료

### APPL/IBXXXX01-운영 — MapWnd.cpp
| 줄 | TR | 내용 | 변경 |
|---|---|---|---|
| 700 | PIBOFJGO | 선옵 잔고 (비밀번호 포함) | `sendTR("PIBOFJGO", sData, skey, 0, sAccn)` → `…, US_ENC, sAccn)` |
| 736 | PIBOSJG2 | 주식 잔고 (비밀번호 포함) | `0` → `US_ENC` |
| 1053 | PIHOFCHG | 선옵 미체결 | `0` → `US_ENC` |

테스트: PIBOSJG2 AxisChaser로 본문 암호화 확인(12-11).

### APPL/IB202200[멀티쓰레딩] — MainWnd.cpp:1277 (`CMainWnd::sendTR`, 화면의 모든 송신이 모임)
```cpp
uTH->stat = US_PASS;
if (trCode.CompareNoCase("pooppoop") != 0)	// quote query stays plain
	uTH->stat |= US_ENC;
```
대상 13개 TR: PIBOSJG2, PIBOFJGO, piboPBxQ, PIBOTUXQ, PIDOSETA, PIBO2805, pihorsdt, pidomyst, pihomyst, pidomemo, PIBO2022, pibf2101, bo221199. 테스트: PIBOSJG2 암호화 확인(12-11). 12-14 bo221199·pidomyst(그룹 목록·저장, 재오픈 유지) 암호화 OK, pooppoop 평문 유지.

### APPL/IB300200 - 선물옵션클릭주문(운영) — MapWnd.cpp
| 줄 | TR / svcd | 내용 | 변경 |
|---|---|---|---|
| 1824 | PIBOPBXQ / SONBQ101 | 주문가능수량 매도 (비밀번호 포함) | `US_XRTM` → `US_XRTM \| US_ENC` |
| 1828 | PIBOPBXQ / SONBQ101 | 주문가능수량 매수 | `US_XRTM` → `US_XRTM \| US_ENC` |

### APPL/IB0000A3 - 인쇄 — MainDlg.cpp:87 (12-13 수정, 테스트 전)
| 줄 | TR / svcd | 내용 | 변경 |
|---|---|---|---|
| 87 | PIBOPBXQ / SDPAQ911 · SDPBQ005 · SONBQ750 · SDPBQ001 · SONAQ001 · SDPNQ002 · SDPBQ905 | 인쇄 양식 조회 (계좌 20 + 비밀번호 8) | `uTH->stat = US_PASS` → `US_ENC \| US_PASS` |

- 송신은 `CMainDlg::sendTR` 하나, 호출도 557줄 하나뿐(첫 조회·"다음" 연속조회 공통) → 이 줄로 7개 서비스가 모두 암호화된다. 서비스는 `tab\WXREPORT_01~07`의 `[INPUT] SVCNAME`으로 정해짐(303줄).
- 테스트: §7.1 IB0000A3 항목.

### APPL/IB0000x2 - DDE엑셀시세연동 — MapWnd.cpp:2898 (12-13 수정, 12-14 테스트 OK)
| 줄 | TR / svcd | 내용 | 변경 |
|---|---|---|---|
| 2898 | PIBOSJGO / SONAQ052 | 주식 잔고 (계좌 + 비밀번호, `encPASSx` 처리 후) | `SendTR("PIBOSJGO", …, KEY_REMAIN, 0)` → `…, US_ENC)` |

- `CMapWnd::SendTR`(2901)이 4번째 인자를 그대로 `user.stat`에 넣으므로 인자만 바꿈. 호출은 `OnNotify`의 `IDC_REMAINDER_PASSWORD`(757) → `OnRemain()`.
- 범위 밖(평문 유지): InterMon.cpp:53 `pidomyst`(`US_PASS`), MapWnd.cpp:3038 `ho270102` — §5 권장 목록. `CTool::SendTR`은 호출처 없음.
- 테스트: §7.1 IB0000x2 항목.

### APPL/IB100300 - 주식클릭주문(운영) — MapWnd.cpp (12-13 수정, 테스트 전)
래퍼 `CTool::SendTR(…, int iStat = NULL)`(Tool.cpp:185/203)의 마지막 인자에 `US_ENC` 추가.

| 줄 | 함수 | TR / svcd | 내용 | 변경 |
|---|---|---|---|---|
| 2391 | `SendMaxJmcn` | pibopbxq / SONAQ200 | 주문가능수량 | `…, nTrKey)` → `…, nTrKey, US_ENC)` |
| 2468 | `SendMaxJmcn` | pibopbxq / SONAQ222 | 신용 주문가능수량 | 〃 |
| 2555 | `SendFee` | **PIHOFEE** (매체수수료) | 원장 + 계좌 + 비밀번호(`zPwd`) | `…, TK_FEE)` → `…, TK_FEE, US_ENC)` — **§9 범위 밖이지만 개인정보라 추가(사용자 결정)**. TR 사용 조사(TR_Usage)에서 누락됐던 TR |
| 2837 | `CheckPswd` | **pibopswd** | 비밀번호 확인 — **현재 호출 안 됨**(호출부 2659·3272 둘 다 주석) | `…, TK_CHECKPSWD)` → `…, TK_CHECKPSWD, US_ENC)` (char* 오버로드, 5번째 인자). 되살릴 때 대비, 무해 |
| 2922 | `ParsingCheckPswd` | pibopbxq / SONAQ200 | 비밀번호 확인 후 가능수량 — **현재 실행 안 됨**(pibopswd 응답 처리 함수라 pibopswd 미송신이면 미실행) | `…, nTrKey)` → `…, nTrKey, US_ENC)` |
| 3296 | `SendPSWD` | pibopbxq / SACMT238 | 계좌 비밀번호 체크 | 〃 |

- **2519는 수정 안 함**: 2478 `/*` ~ 2520 `*/` 주석 블록 안이라 송신하지 않음(12-11 목록 오류 정정).
- 이미 암호화: 2309 주문 `PIBOSODR`(`US_ENC \| US_CA`), 2705 미체결 `PIHOSCHG`(`US_ENC`).
- 평문 유지(시세): 748 `PIBO1003`, 756·2722·2725 `POOPPOOP`.
- 테스트: §7.1 IB100300 항목.

### APPL/IB110600 - 주식실시간매매현황 — MapWnd.cpp:735 (12-13 수정, 테스트 전)
| 줄 | 함수 | TR / svcd | 내용 | 변경 |
|---|---|---|---|---|
| 735 | `CheckPassWord` | piboPBxQ / SACMT238 | 계좌 비밀번호 확인 (계좌 20 + 비밀번호 8) | `SendTR(…, KEY_CHKPASS, 0)` → `…, US_ENC)` |

- 프로젝트의 송신은 이 줄 하나(`CMapWnd::SendTR`, 739). 호출: 조회 버튼(`IDC_BTN_INQUIRY`), 비밀번호 칸 Enter(`IDC_EDIT_PASS`), 트리거 `TRIGGER_RPASS` — 모두 `!m_nOrder`일 때.
- **비밀번호를 `encPASSx`로 변환하지 않고 원문으로 원장에 붙인다** → 수정 전에는 계좌·비밀번호 모두 평문 전송. 이번 수정으로 전송 구간은 보호됨. 필드 자체 변환은 서버 검증 형식 문제라 범위 밖(별도 과제 후보).
- 테스트: §7.1 IB110600 항목.

### APPL/IB300800+-+선물옵션스탑로스 — MainWnd.cpp (12-13 수정, 테스트 전)
송신 래퍼 2개: `SendTransaction(…, char cstate, …)`(135, stat 그대로) / `SendTR(name, type, …)`(3606, **type을 무시하고 stat=0 고정**, 호출은 3595 주문 1곳뿐).

| 줄 | 함수 | TR / svcd | 내용 | 변경 |
|---|---|---|---|---|
| 3616 | `SendTR` (래퍼) | **pibofodr** (스탑로스 주문, `ExecJumunQuery` 3595에서 호출) | 주문. 호출부는 `US_ENC\|US_CA`를 넘기지만 래퍼가 0으로 덮어써 평문·무서명이었음 | `udat->stat = 0` → `US_ENC` (사용자 결정 A안: 암호화만, 서명 `US_CA`는 별도 결정) |
| 4521 | `SendLog` | **pidologm** (서버 로그) | 로그 본문에 계좌번호(`[계좌%s] 주문단가…`, 3598) | `US_OOP` → `US_OOP\|US_ENC` — 개인정보라 추가(사용자 결정). **`US_OOP\|US_ENC` 첫 사례** |
| 4533 | `SendLargeLog` | pidologm | 〃 | 〃 |
| 4951 | `CheckPassWord` | piboPBxQ / SACMT238 | 계좌 비밀번호 확인 (비밀번호는 원장 epwd SHA256 + 본문 "HEAD") | `0` → `US_ENC` |

- 이미 암호화: 2549 `PIBOFJGO`(`US_ENC`). 평문 유지(시세): `POOPPOOP` 2393, ConfigDlg.cpp 612·655. 210 `SENDTR` 전달은 프로젝트 안 송신자 없음.
- 테스트: §7.1 IB300800 항목.

### APPL/IB310600 - 선물실시간매매현황 — MapWnd.cpp:676 (12-13 수정, 테스트 전)
| 줄 | 함수 | TR / svcd | 내용 | 변경 |
|---|---|---|---|---|
| 676 | `CheckPassWord` | piboPBxQ / SACMT238 | 계좌 비밀번호 확인 (종합계좌 20 + 비밀번호 원문 8) | `SendTR(…, KEY_CHKPASS, 0)` → `…, US_ENC)` |

- IB110600과 같은 구조. 프로젝트의 송신은 이 줄 하나(`CMapWnd::SendTR`, 680). 비밀번호 원문(③ 방식).
- 테스트: §7.1 IB310600 항목.

### APPL/IB315400 - 상품선물옵션복수계좌설정 — MapWnd.cpp (12-13 수정, 테스트 전)
| 줄 | 함수 | TR / svcd | 내용 | 변경 |
|---|---|---|---|---|
| 909 | `QueryGroupList` | PIBOPBXQ / SONBQ743 | 복수계좌 그룹 목록 | `SendTR(…, KEY_GROUPLIST, 0)` → `…, US_ENC)` |
| 1081 | `QueryGroupAccount` | PIBOPBXQ / SONBQ744 | 그룹별 계좌 | `SendTR(…, KEY_GROUPACCOUNT, 0)` → `…, US_ENC)` |

- 두 TR 모두 본문에 사용자 ID(`zFundOrdUserId`)와 `Variant(passCCx)`(`zEmpPwd`, 로그인 때 저장된 비밀번호로 보임 — 직원이면 직원 비밀번호)를 **원문으로** 실음 → 수정 전 평문 송신. 래퍼 `CMapWnd::SendTR`(828). 850대 옛 래퍼는 주석.
- 테스트: §7.1 IB315400 항목.

### APPL/IB885200 - 주식클릭주문 — MapWnd.cpp (12-13 수정, 테스트 전)
IB100300과 같은 구조. 래퍼 `CTool::SendTR(…, int iStat = NULL)` 마지막 인자에 `US_ENC`.

| 줄 | 함수 | TR / svcd | 실행 여부 | 변경 |
|---|---|---|---|---|
| 1607 | `SendMaxJmcn` | pibopbxq / SONAQ200 (계좌 + `zPwd` 원문) | 실행됨 | `…, nTrKey)` → `…, nTrKey, US_ENC)` |
| 1927 | `CheckPswd` | pibopswd | **실행 안 됨** (호출부 582·1561·1756 모두 주석) | `…, TK_CHECKPSWD)` → `…, TK_CHECKPSWD, US_ENC)` — 되살릴 때 대비 |
| 2010 | `ParsingCheckPswd` | pibopbxq / SONAQ200 | **실행 안 됨** (pibopswd 응답 처리 함수) | `…, nTrKey)` → `…, nTrKey, US_ENC)` — 〃 |

- 1651은 주석 블록이라 제외. 이미 암호화: 1525 `PIBOSODR`(`US_ENC\|US_CA`), 1801 `PIBOSCHG`(`US_ENC`). 평문 유지(시세): 555 `PIBO1003`, 1818 `POOPPOOP`.
- 테스트: §7.1 IB885200 항목.

### APPL/IBXXXX00-선옵잔고(운영) — MapWnd.cpp (12-13 수정, 12-14 테스트 OK)
IBXXXX01과 같은 구조. 래퍼 `CMapWnd::sendTR(sTR, sData, nKey, nStat, Acnt)`(1637)의 **4번째 인자가 stat**.

| 줄 | 함수 | TR / svcd | 내용 | 변경 |
|---|---|---|---|---|
| 593 | `sendRemainTR` | PIBOFJGO / SONBQ021 | 선옵 잔고 (비밀번호 포함) | `0` → `US_ENC` |
| 621 | `sendRemainTR` | PIBOSJGO / SONAQ052 | 주식 잔고 (비밀번호 포함) | `0` → `US_ENC` |
| 922 | `sendNContTR` | **PIHOFCHG** (선옵 미체결) | 원장 + 계좌 + 비밀번호(encPASSx) | `0` → `US_ENC` — §9 범위 밖, 개인정보라 추가 (IBXXXX01 1053과 동일) |

- 1787 `POOPPOOP`, RemainFuture.cpp:643 `pidouini`는 주석.
- 테스트: §7.1 IBXXXX00 항목.

### APPL/IBXXXX02 — MapWnd.cpp (12-13 수정, 테스트 생략)
IBXXXX00과 같은 구조(래퍼 `sendTR` 1563, 4번째 인자 stat).

| 줄 | 함수 | TR / svcd | 변경 |
|---|---|---|---|
| 520 | `sendRemainTR` | PIBOFJGO / SONBQ021 | `0` → `US_ENC` |
| 537 | `sendRemainTR` | PIBOSJGO / SONAQ052 | `0` → `US_ENC` |
| 827 | `sendNContTR` | **PIHOFCHG** (계좌 + 비밀번호) | `0` → `US_ENC` — 개인정보라 추가 |

- 1705 `POOPPOOP`는 주석. 테스트: §7.1 IBXXXX02 항목.

## 4. 수정 필요 (필수)

계좌번호·비밀번호·원장·주문·잔고가 평문으로 나가는 곳.

### APPL/IB0000A3 - 인쇄 — MainDlg.cpp:87
`sendTR`이 stat을 `US_PASS`로 고정(4번째 인자는 stat이 아니라 key). 송신 TR은 PIBOPBXQ 하나이고, 서비스는 인쇄 양식 파일 `tab\WXREPORT_01~07`의 `[INPUT] SVCNAME`으로 정해진다(MainDlg.cpp:303): SDPAQ911, SDPBQ005, SONBQ750, SDPBQ001, SONAQ001, SDPNQ002, SDPBQ905. 입력에 계좌(20)·비밀번호(8)가 들어간다.
```cpp
// before
uTH->stat = US_PASS;
// after
uTH->stat = US_ENC | US_PASS;
```

### APPL/IB0000x2 - DDE엑셀시세연동 — MapWnd.cpp:2898
```cpp
// before
SendTR("PIBOSJGO", strSendData, KEY_REMAIN, 0);
// after
SendTR("PIBOSJGO", strSendData, KEY_REMAIN, US_ENC);
```

### APPL/IB100300 - 주식클릭주문(운영) — MapWnd.cpp
`CTool::SendTR`의 stat 기본 인자가 `NULL`이라 그대로 평문. `TN_MAXJMCT`="pibopbxq"(svcd SC217000_Q/주문가능수량), `TN_CHECKPSWD`="pibopswd"(비밀번호 확인).
| 줄 | before | after |
|---|---|---|
| 2391 | `m_pTool->SendTR(TN_MAXJMCT, strData, nTrKey);` | `m_pTool->SendTR(TN_MAXJMCT, strData, nTrKey, US_ENC);` |
| 2468 | 〃 | 〃 |
| 2519 | `m_pTool->SendTR(TN_MAXJMCT, strLedger + strMid, iTrKey);` | `m_pTool->SendTR(TN_MAXJMCT, strLedger + strMid, iTrKey, US_ENC);` |
| 2837 | `m_pTool->SendTR(TN_CHECKPSWD, (char*)&mid, L_pmid, TK_CHECKPSWD);` | `m_pTool->SendTR(TN_CHECKPSWD, (char*)&mid, L_pmid, TK_CHECKPSWD, US_ENC);` |
| 2922 | `m_pTool->SendTR(TN_MAXJMCT, strData, nTrKey);` | `m_pTool->SendTR(TN_MAXJMCT, strData, nTrKey, US_ENC);` |
| 3296 | 〃 | 〃 |
유지: TN_SISE(PIBO1003), TN_SYMBOL(POOPPOOP) — 시세. 이미 Y: TN_JUMUN(2309), TN_MICHE(2705).

### APPL/IB110600 - 주식실시간매매현황 — MapWnd.cpp:735
비밀번호 확인(piboPBxQ / SACMT238).
```cpp
// before
SendTR(_T("piboPBxQ"), strSendData, KEY_CHKPASS, 0);
// after
SendTR(_T("piboPBxQ"), strSendData, KEY_CHKPASS, US_ENC);
```

### APPL/IB300800+-+선물옵션스탑로스 — MainWnd.cpp
| 줄 | TR / svcd | before | after |
|---|---|---|---|
| 3616 | pibofodr (주문, `CMainWnd::SendTR`) | `udat->stat = 0;` | `udat->stat = US_ENC;` |
| 4951 | piboPBxQ / SACMT238 (비밀번호 확인) | `SendTransaction(_T("piboPBxQ"), strSendData, 0, PASSKEY);` | `SendTransaction(_T("piboPBxQ"), strSendData, US_ENC, PASSKEY);` |

> **확인 필요:** 3616의 `SendTR`은 호출부(3595)가 `US_ENC|US_CA`를 넘겨도 무시하고 0으로 보낸다 → 스탑로스 **주문이 암호화·서명 없이** 나가는 상태. `udat->stat = type;`으로 바꾸면 `US_CA`(서명)까지 살아나 자동 주문 시 서명 동작이 달라질 수 있어, 이번에는 `US_ENC`만 고정. 서명 적용은 별도 결정.
>
> 유지: POOPQUERY(POOPPOOP), LOGQUERY(pidologm) `US_OOP`. 이미 Y: PIBOFJGO(2549).

### APPL/IB310600 - 선물실시간매매현황 — MapWnd.cpp:676
비밀번호 확인(piboPBxQ / SACMT238).
```cpp
// before
SendTR(_T("piboPBxQ"), strSendData, KEY_CHKPASS, 0);
// after
SendTR(_T("piboPBxQ"), strSendData, KEY_CHKPASS, US_ENC);
```

### APPL/IB315400 - 상품선물옵션복수계좌설정 — MapWnd.cpp
직원 비밀번호(`zEmpPwd`) 포함.
| 줄 | TR / svcd | before | after |
|---|---|---|---|
| 909 | PIBOPBXQ / SONBQ743 | `SendTR("PIBOPBXQ", strSendData, KEY_GROUPLIST, 0);` | `…, KEY_GROUPLIST, US_ENC);` |
| 1081 | PIBOPBXQ / SONBQ744 | `SendTR("PIBOPBXQ", strSendData, KEY_GROUPACCOUNT, 0);` | `…, KEY_GROUPACCOUNT, US_ENC);` |

### APPL/IB871000 - 복수계좌체결내역 — MapWnd.cpp:387
계좌 그룹 조회(pidoseta, 사용자 ID 포함). 다른 화면(IB0000A1, CX_Account)은 이미 암호화.
```cpp
// before
SendTR("pidoseta", 0, (char*)&mid, sizeof(mid), TK_PIDOSETA);
// after
SendTR("pidoseta", US_ENC, (char*)&mid, sizeof(mid), TK_PIDOSETA);
```

### APPL/IB885200 - 주식클릭주문 — MapWnd.cpp
IB100300과 같은 구조(`TN_MAXJMCT`="pibopbxq"/SONAQ200, `TN_CHECKPSWD`="pibopswd").
| 줄 | before | after |
|---|---|---|
| 1607 | `m_pTool->SendTR(TN_MAXJMCT, strData, nTrKey);` | `m_pTool->SendTR(TN_MAXJMCT, strData, nTrKey, US_ENC);` |
| 1927 | `m_pTool->SendTR(TN_CHECKPSWD, (char*)&mid, L_pmid, TK_CHECKPSWD);` | `…, TK_CHECKPSWD, US_ENC);` |
| 2010 | `m_pTool->SendTR(TN_MAXJMCT, strData, nTrKey);` | `m_pTool->SendTR(TN_MAXJMCT, strData, nTrKey, US_ENC);` |

### APPL/IBXXXX00-선옵잔고(운영) — MapWnd.cpp (IBXXXX01과 동일 구조)
| 줄 | TR | before → after |
|---|---|---|
| 593 | PIBOFJGO (선옵 잔고) | `sendTR("PIBOFJGO", sData, skey, 0, sAccn)` → `…, US_ENC, sAccn)` |
| 621 | PIBOSJGO (주식 잔고) | `0` → `US_ENC` |
| 922 | PIHOFCHG (선옵 미체결) | `0` → `US_ENC` |

### APPL/IBXXXX02 — MapWnd.cpp (동일 구조)
| 줄 | TR | before → after |
|---|---|---|
| 520 | PIBOFJGO | `0` → `US_ENC` |
| 537 | PIBOSJGO | `0` → `US_ENC` |
| 827 | PIHOFCHG | `0` → `US_ENC` |

### AXIS — MainFrm.cpp
| 줄 | TR / svcd | before | after |
|---|---|---|---|
| 17519 | pibopbxq / SACMQ101 (`SendSACMQ101`, 17701에서 호출) | `sendTR("pibopbxq", data, L_ledgerH + 25, US_KEY, 235);` | `…, US_KEY \| US_ENC, 235);` |
| 17538 | pibopbxq / SAMFQ014 (`SendSAMFQ014`, 31764에서 호출) | `sendTR("pibopbxq", data, L_ledgerH, US_KEY, 236);` | `…, US_KEY \| US_ENC, 236);` |
이미 Y: SBPGT336(17562), SACMT279(17603), pibopopu(17634), pibojggb(32284/32286), EmpPassChangeDlg SBPGT104(162).

**12-13 결정: 집에서는 소스 수정 안 함.** 개발 트리 AXIS가 운영 소스와 달라 그대로 push하면 위험 → **사무실에서 운영 소스 기준으로 위 확정 2줄(17519, 17538)만** 적용한다. 줄 번호는 운영 소스에서 다를 수 있으니 함수명(`SendSACMQ101`, `SendSAMFQ014`)으로 찾을 것. 두 함수에 `//test CDD` 주석이 있으니 운영 소스에서 실제 호출되는지(개발 트리 기준 17701, 31764)도 확인.

**AXIS 송신 전수 분류 (12-13, 개발 트리 `axis.vcxproj` 빌드 대상만, `MainFrm - 복사본.cpp` 제외)** — 범위 밖 개인정보 후보, 다음 단계 과제:

| 줄 (개발 트리) | 함수 | TR | 실리는 정보 | 의견 |
|---|---|---|---|---|
| 7857 | `SendEnca` | pibfenca | 인증서 DN(실명+고유번호) | 권장. 로그인 전('E', 인증서 비번 오류)에도 송신 → 그 시점 보안 세션 유무 테스트 필요. 암호화 실패 시 송신 안 돼 CCertErrDialog 안내가 사라질 위험 |
| 31256 | `SendCBSerachTR` | pibfjinf | 사용자 ID | 권장 |
| 31928 | `UploadEachMemo` | pidomemo | 사용자 메모(자유 입력) | 권장 |
| 19662 외 약 17곳 | `trouble_shooting`, `SendInstallPath`, `SendConfig`, `SendLastStat`, `load_secure_agree`, `ini_report` 등 | pidouini | 사용자 ID + 설정/오류 메시지/설치 경로/상태(최대 2000자) | 권장. 래퍼 `CMainFrame::sendTR`(9507)에서 TR명 조건으로 일괄 처리도 가능 |
| Infofile.cpp 303·340·819·881 | | PMHOUPDN | 관심종목 업/다운로드(사용자 ID) | 선택 (관심종목은 지금까지 비개인정보로 분류) |
| 18812, 22959, 22963, 23781, 23855 | `OnELOG`, `checkOpenedList`, `checkDelayList` | pihoerpt | 오류 보고(파일 내용) | 내용 확인 필요 |
| CUploadFile.cpp:167 | | PMHOUPLD | 크래시 덤프·로그 파일 업로드 | 보류 — 대용량이라 암호화 크기 한도 확인 필요 |

평문 유지(개인정보 없음): pibo2018(날짜), pibotran(파일 경로), pibfstup(`"Y"`), pibostaf(공백), PIBOTICK·PIBOSISE·GOOPPOOP·PIDOMYST(시세·관심), pihoitgy(무결성 목록으로 보임). 4748 대기열 송신(`pTr->stat`)은 각 화면 값 그대로.

### CONTROL/CX_INTEREST(운영) — MainWnd.cpp (`CMainWnd::SendOper` + 관심그룹 저장)
IB202200과 같은 기능. 지금은 잔고(PIBOSJG2/PIBOFJGO)와 메모 조회(2479)만 암호화.
| 줄 | TR | before | after |
|---|---|---|---|
| 1380 | bo221199 | `US_PASS\|US_KEY` | `US_PASS\|US_KEY\|US_ENC` |
| 1390 | pidomemo | `US_OOP \| US_KEY` | `US_OOP \| US_KEY \| US_ENC` |
| 1401 | 그 밖의 모든 TR (piboPBxQ, PIBOTUXQ, PIDOSETA, PIBO2805, pihorsdt, PIBO2022, pidomyst …, pooppoop 포함) | `US_OOP \| US_KEY` | 아래 코드 (pooppoop만 제외) |
| 2412 | pidomyst (`trUPDOWN`) | `US_KEY` | `US_KEY \| US_ENC` |
```cpp
// 1401 after
char stat = US_OOP | US_KEY;
if (sdata->GetTRCODE().CompareNoCase("pooppoop") != 0)	// quote query stays plain
	stat |= US_ENC;
sendTR(sdata->GetTRCODE(), CString(sdata->GetData(), sdata->GetDataLen()), stat, m_param.key, m_param.name, sdata->GetDataKey());
```
> `US_OOP`와 `US_ENC`를 함께 쓰는 첫 사례 — OOP 경로에서 서버가 복호화하는지 먼저 1건 테스트.

**12-13 적용 결과 (수정, 테스트 전):** 1401만 위 코드대로 적용(diff 4줄). `SendOper`가 화면의 모든 송신을 모으는 곳(래퍼 `CMainWnd::sendTR` 1066, `BYTE type`). `treewnd.cpp`의 `CTreeWnd::sendTR`(3274)은 호출처 없음.
- **제외(사용자 결정):** 1390 `pidomemo`(종목 메모 저장, 메모 본문) — "메모는 우선 제외". 메모 검색(2479)은 원래 `US_ENC`라 저장/조회가 섞여 있음(후속 검토 후보). 1380 `bo221199`(장운영시간), 2412 `pidomyst`(관심그룹) 평문 유지.
- 이미 암호화: 1375 잔고(PIBOSJG2/PIBOFJGO), 2479 메모 검색.
- 테스트: §7.1 CX_INTEREST 항목.

### CONTROL/Cx_NotifyEx — controlWnd.cpp
`sendTR`이 `nStat | US_KEY`로 보냄.
| 줄 | TR | before → after |
|---|---|---|
| 375 | PIBOFJGO (선옵 잔고) | `sendTR("PIBOFJGO", sData, KEY_FREMAIN, 0)` → `…, KEY_FREMAIN, US_ENC)` |
| 410 | PIBOFCHG (선옵 미체결) | `sendTR("PIBOFCHG", sData, KEY_CONT, 0)` → `…, KEY_CONT, US_ENC)` |
유지: PIBO3101(434, 시세).

**12-13 적용 (수정, 테스트 전):** 375 PIBOFJGO, 410 PIBOFCHG(계좌+비밀번호 encPASSx, 개인정보라 추가) → `US_ENC` (diff 2줄). 래퍼 `CControlWnd::sendTR`(458)이 `nStat | US_KEY`. 731·1157 `POOPPOOP`, 434 `PIBO3101` 평문 유지.

> ⚠ **실제 사용 여부 미확인 (사용자: OPEN API용으로 만든 것 같다).** 12-13 확인 범위: `axis.sln`·빌드 솔루션에 프로젝트 없음, `HTS_OpenAPI(운영)`·`python`·`AXIS`·`Wizard`·`CX_INTEREST` 소스에 이름 참조 없음, **`map_src` 전체에도 참조 없음**(검색 결과 프로젝트 자신의 vcxproj·ReadMe뿐) → 미사용 가능성 높음.
> 사무실에서 확인: ① 운영 HTS `dev\` 폴더에 `CX_NOTIFYEX.DLL`(또는 `Cx_NotifyEx.dll`) 배포 여부 ② `tab\infoRSC`에 패치 대상으로 있는지 ③ `map_src`에서 `CX_NOTIFYEX` 이름을 쓰는 맵(맵이 `{root}\dev\{이름}.dll`로 로드, WizardDependency.md §④) ④ OPEN API 배포 폴더(`C:\HTS_OPENAPI\exe`) 포함 여부. **아무 데도 없으면 미사용 → 테스트 생략, 배포 대상 아님**으로 정리.
> **12-14 결론: 미사용.** ① 로컬 HTS `dev\CX_NOTIFYEX.DLL` 배포·`tab\CONTROL.INI` 13번 "잔고컨트롤2" 등록·infoRSC 패치 대상은 맞음 ② 그러나 `map_src`와 배포 `map\`에서 이 컨트롤을 쓰는 맵 0건(같은 방식으로 CX_Notify는 211개 검출) ③ 소스 참조는 `IB200300 - 손익평가/common/cx_notify.cpp`의 LoadLibrary뿐인데 이 파일은 vcxproj에 없고 `CreateNotify` 호출도 없음. → 수정은 유지(무해), 테스트 생략. 참고: 실제로 쓰이는 CX_Notify(운영)는 TR을 직접 보내지 않음(SendTR 정의만, 호출 없음 — 잔고 TR은 맵이 보냄).

### CONTROL/ibk_chart_dll_20220831 — chart_dll/AxMCtrl/ConfigBar_Pru.cpp (axis.sln 빌드 대상)
차트 계좌 잔고(PIBOFJGO/SONBQ021, PIBOSJGO/SONAQ052).
| 줄 | before | after |
|---|---|---|
| 470 | `trInfo.stat = 0;` | `trInfo.stat = US_ENC;` |
| 1581 | `m_bar->SendRequestFromGroup(trCode, (LPSTR)sData.operator LPCTSTR(), sData.GetLength(), 0);` | `…, sData.GetLength(), US_ENC);` |
유지: 376 `FEATURE_TRCODE`(특징종목, 정보계). 차트 내부 전달 경로가 `trInfo.stat`을 그대로 쓰는지 체이서로 확인.

**12-13 적용 (수정, 테스트 전):**

| 줄 | 함수 | TR / svcd | 변경 |
|---|---|---|---|
| 470 | `CConfigBarPru::RequestHaveItem` | PIBOFJGO(SONBQ021) / PIBOSJGO(SONAQ052) | `trInfo.stat = 0` → `US_ENC` |
| 1581 | `CAxTargetGroupPru::SetListHoldItem` | 〃 | `SendRequestFromGroup(…, 0)` → `…, US_ENC)` |

- 경로: `WM_VIEW_SENDTR` → `CGrpView::OnViewSendTR` → `CGrpView::SendTR`(gView/grpView.cpp:3110)이 `trInfo.stat`을 그대로 `userTH->stat`에. `US_ENC`는 `../../h/axisfire.h`(include됨).
- 비밀번호: `GetAccountPassword` 값을 원문으로(③ 방식, `EncrytoAccountPassword`는 주석).
- 평문 유지: 376 `chbospcl`(특징종목, 날짜), 1503 `RANK_TRCODE`(순위).
- 테스트: §7.1 ibk_chart 항목.

### HTS_OpenAPI(운영)/IBKSConnector — IBKSConnectorCtl.cpp (고객 배포 OCX)
**주문이 암호화 없이 나감.** `_test` 트리에는 이미 `US_ENC`가 들어가 있음(1693/1778/1867/1962/2058) → 운영 트리에 이식.
| 줄 | TR | before | after |
|---|---|---|---|
| 1359 | pibofodr (선옵 주문) | `US_CA \| US_KEY` | `US_CA \| US_KEY \| US_ENC` |
| 1445 | pibofodr | `US_CA \| US_KEY` | `US_CA \| US_KEY \| US_ENC` |
| 1536 | pibosodr (주식 주문) | `US_CA \| US_KEY` | `US_CA \| US_KEY \| US_ENC` |
| 1634 | pibosodr | `US_CA \| US_KEY` | `US_CA \| US_KEY \| US_ENC` |
| 3962 | pihocust (고객 등급, 계좌번호) | `0` | `US_ENC` |
유지: pidouini, pihoitgy(버전), pibotran, pibo3002/1003/5101~5104/4013, pooppoop, bo292101.

### HTS_OpenAPI(운영)/IBKSConnector_test — IBKSConnectorCtl.cpp:4877
```cpp
// before
return SendTR("pihocust", key, 0, (LPCSTR)&buff[0], buff.size(), &CIBKSConnectorCtrl::DEF_CALLBACK);
// after
return SendTR("pihocust", key, US_ENC, (LPCSTR)&buff[0], buff.size(), &CIBKSConnectorCtrl::DEF_CALLBACK);
```

### IBK_DRFN/ProjSrc — SrcDrfn/DrCommon/TreeListMng/AgentTreeList.cpp
차트 트리의 계좌 잔고 조회(PIBOFJGO/SONBQ021, 주식 계좌/SONAQ052).
| 줄 | before | after |
|---|---|---|
| 3687 | `char cStat = US_KEY;` | `char cStat = US_KEY \| US_ENC;` |
| 3747 | `char cStat = US_KEY;` | `char cStat = US_KEY \| US_ENC;` |

**12-13 결정: 범위 제외 — 우리 회사 소스 아님(타사).** 아래는 업체 전달용 조사 결과.
- 위 표의 수정안(3687·3747 `cStat`)은 **효과 없음**: `cStat`은 선언만 되고 송신 문자열(`"TR\t사이트\t키\t길이\t데이터"`)에 안 들어감.
- 실제 경로 ①: AgentTreeList → `RMSG_SENDMESSAGE` → 래퍼 `SrcDrfn/WrapDll/SI050000/ViewWrap.cpp` `CViewWrap::_DoDirectSendTR`(404)이 `user.stat = US_KEY` **고정**. DRFN 화면의 `RMSG_SENDMESSAGE` 송신 공용(GOOPHOOP 등 포함). 계좌 TR만 암호화하려면 여기서 `PIBOSJGO`/`PIBOFJGO`일 때 `\|= US_ENC`.
- 실제 경로 ②: `TRDll/ConditionSearch/FnSetScreenWnd.cpp:1589` `SendTr_AccountInfo` — SONAQ052(계좌+비밀번호)를 `US_KEY`로 송신, 래퍼 `SendTR`(252)이 stat 그대로 → `US_KEY \| US_ENC`.
- 미확정: AgentTreeList의 `m_hWrapper`가 런타임에 SI050000 래퍼인지(PctrWinix LocalHeader/_GwanManager도 같은 메시지 사용).

## 5. 수정 권장 (정보계 · 결정 필요)

계좌·비밀번호는 없지만 사용자 정보/설정이 실리는 TR. IB202200·IBXXXX01에서는 "시세 외 전부 암호화"로 진행했으므로 같은 기준이면 적용.

| 프로젝트 | 위치 | TR | 내용 | 변경안 |
|---|---|---|---|---|
| IB0000x2 | InterMon.cpp:53 | pidomyst, pibo2701 | 관심그룹, 테마명 | `uTH->stat = US_PASS;` → `US_ENC \| US_PASS` |
| IB0000x2 | MapWnd.cpp:3038 | ho270102 | 테마 종목 | `0` → `US_ENC` |
| AXIS | MainFrm.cpp:7857 | pibfenca | 인증서 DN + 성공/실패 | `0` → `US_ENC` (**권장도 높음**) |
| AXIS | MainFrm.cpp:741, 742, 4229, 4254, 4311 | PIDOMYST | 관심그룹 | `US_PASS` → `US_PASS \| US_ENC` |
| AXIS | MainFrm.cpp:19662 외 `pidouini` 8곳 | pidouini | 사용자 설정 저장 | `0` → `US_ENC` |
| AXIS | MainFrm.cpp:7840 | pibo2018 | – | `0` → `US_ENC` |
| ibk_chart_dll | ConfigBar_Pru.cpp:376 | FEATURE_TRCODE | 특징종목 | `0` → `US_ENC` |

AXIS의 PIBOSISE/PIBOTICK(시세·티커), pihoerpt(오류 리포트), GOOPPOOP(시세)는 유지.

## 6. 수정 불필요 (이미 암호화)

| 프로젝트 | 근거 |
|---|---|
| IB300600(운영) | 원장·주문·미체결 모두 `US_ENC`. PIBO3002(시세)만 0. OrderWnd/ModCanWnd.cpp는 vcxproj에 없음(미빌드) |
| IB300700 | IB300600과 동일 |
| IB300900 | 동일 (PIHO3002 시세만 0) |
| IB301000 | 동일 |
| IB650001 | piboPBxQ 4곳 모두 `US_ENC` (IB190000과 동일, 사용자 확인) |
| CX_Account(운영) | 송신 래퍼가 `type \| US_KEY \| US_ENC`로 항상 암호화, 원장 직접 송신도 `US_ENC \| US_KEY` |
| CX_OrderCfg | 원장(SONBQ101) `US_ENC \| US_KEY`. 호가 조회만 `US_OOP` |
| IMaxContainer | SACMT518 `US_ENC \| US_KEY`. `SendTR_Control`은 호출처 없음 |
| IB190000 (참고) | 사용자 확인 완료 |

## 7. 테스트 방법

1. 수정 DLL/OCX 빌드 후 실행 폴더에 교체(원본 백업), 실행 폴더에 `NOENC.TXT` 없음 확인.
2. **AxisChaser**에서 해당 화면 조작 → `[Send Data N Bytes]`의 TR 확인:
   - 헤더(`…PIBOSJG2 00480…`)는 평문, **그 뒤 본문이 깨진 문자열 = 암호화 성공**
   - 계좌번호·종목코드가 읽히면 평문 → 수정 누락 또는 다른 송신 경로
3. 또는 **DebugView**(필터 `SENDENC`): `[SENDENC][DLL-send] … tr=XXXX req(US_ENC)=1 enc(statENC)=1 enx=0` (CX 컨트롤은 `[CTRL-send]`)
4. **화면 결과가 수정 전과 같은지**(잔고·가능수량·체결 내역), 대기 커서 동작 동일, 오류 안내 없음.
5. 시세 TR(`pooppoop` 등)은 체이서에 평문으로 보여야 정상.
6. 정보계 TR 첫 적용 시(bo221199, pidomyst 등)·`US_OOP|US_ENC` 조합(CX_INTEREST) 첫 적용 시 서버 응답 정상 여부를 먼저 1건 확인.
7. 결과는 [US_ENC_Rollout.md §9 진행 기록](US_ENC_Rollout.md#9-진행-기록)에 기록.

### 7.1 프로젝트별 테스트 매뉴얼 (12-13 주말 수정분 → 사무실 테스트)

주말(집)에는 소스 수정·빌드까지만 하고, 사무실에서 `git pull` 후 아래 순서로 확인한다.

**공통 준비 (한 번)**
1. `git pull` → 수정된 프로젝트를 Release|Win32로 빌드
2. HTS 실행 폴더의 기존 DLL/OCX 백업 후 새 파일 교체. 실행 폴더에 `NOENC.TXT` 없음 확인
3. DebugView(관리자, Capture Win32 + Global), Filter Include `SENDENC;LEDGER-DLLSEND` / 또는 AxisChaser 실행
4. 가능하면 원본 DLL로 같은 조작을 한 번 해서 `req(US_ENC)=0 enc(statENC)=0`(체이서 평문 본문)을 찍어 두고 비교

**공통 판정** (TR마다)
- 로그 `[SENDENC][DLL-send] map=<화면> tr=<TR> … req(US_ENC)=1 enc(statENC)=1 enx=0` → 성공 (CX 컨트롤은 `[CTRL-send]`)
- 체이서: TR 헤더 뒤 본문이 깨진 문자열 → 성공 / 계좌번호가 읽힘 → 실패
- 화면 결과가 수정 전과 같음, 대기 커서가 새로 생기지 않음, 오류 안내 없음
- 비밀번호를 일부러 틀려 서버 오류 메시지가 정상으로 오는지(복호화 실패와 구분)
- 판정 표는 [US_ENC_Rollout.md §7.3](US_ENC_Rollout.md#73-수정-후-확인-tr마다)

| # | 프로젝트 | 교체 파일 | 조작 | 확인할 TR / svcd | 결과 |
|---|---|---|---|---|---|
| 1 | APPL/IB0000A3 - 인쇄 | `IB0000A3.dll` | 인쇄 화면 열기 → 계좌·비밀번호 입력 → 양식(WXREPORT_01~07) 선택 → 조회. 페이지 넘어가는 양식이면 "다음" 1회. 다른 양식 1~2개 더 | PIBOPBXQ / 선택 양식의 SVCNAME (화면의 서비스명 표시 칸에 보임) | ✅ 12-14 인쇄 버튼 조회 → 체이서 본문 암호화. 7개 양식이 87행 하나를 지나므로 1건으로 갈음 |
| 2 | APPL/IB0000x2 - DDE엑셀시세연동 | `IB0000x2.dll` | DDE 엑셀 시세연동 화면 열기 → 잔고 계좌 선택 → 비밀번호 입력(입력칸 알림으로 바로 조회됨) → 잔고 목록 표시 확인. 4자리 미만 비밀번호 경고는 송신 전이라 로그 없음이 정상 | PIBOSJGO / SONAQ052 || ✅ 12-14 잔고 조회 → 체이서 PIBOSJGO 본문 암호화 |
| 3 | APPL/IB100300 - 주식클릭주문(운영) | `IB100300.dll` | ① 계좌 선택 → 비밀번호 입력 → 계좌 비밀번호 체크(SACMT238) ② 종목·가격 지정 후 매도/매수 가능수량 표시(SONAQ200), 신용 주문이면 SONAQ222 ③ 매체수수료 표시(PIHOFEE) ④ 비밀번호 틀려 오류 메시지 확인. 주문(PIBOSODR)은 원래 암호화라 대상 아님. pibopswd·2922는 호출 안 되는 코드라 확인 불가(로그에 안 나오는 게 정상) | pibopbxq(SACMT238/SONAQ200/SONAQ222) · PIHOFEE | ☐ |
| 4 | APPL/IB110600 - 주식실시간매매현황 | `IB110600.dll` | 화면 열기 → 계좌 선택 → 비밀번호 입력 후 Enter 또는 조회 버튼 → 매매현황 표시 확인. 비밀번호 틀려 오류 메시지 확인 | piboPBxQ / SACMT238 | ☐ |
| 9 | APPL/IB300800+-+선물옵션스탑로스 | `IB300800.dll` | ① 계좌 선택 → 비밀번호 입력 후 확인(SACMT238) ② 스탑로스 조건 충족 또는 수동 주문으로 주문 1건 — **실주문이므로 테스트 계좌·소량 또는 개발 서버** (pibofodr) ③ 주문 접수 직후 서버 로그 송신(pidologm, `US_OOP\|US_ENC` 첫 사례 → 오류 응답 없는지, 서버에 로그가 남는지 확인) ④ 잔고(PIBOFJGO)는 원래 암호화 | piboPBxQ/SACMT238 · pibofodr · pidologm | ☐ |
| 12 | APPL/IB310600 - 선물실시간매매현황 | `IB310600.dll` | 화면 열기 → 선물옵션 계좌 선택 → 비밀번호 입력 후 Enter 또는 조회 버튼 → 매매현황 표시 확인. 비밀번호 틀려 오류 메시지 확인 | piboPBxQ / SACMT238 | ☐ |
| 13 | APPL/IB315400 - 상품선물옵션복수계좌설정 | `IB315400.dll` | 화면 열기 → 그룹 목록 표시(SONBQ743) → 그룹 하나 선택 → 그룹별 계좌 표시(SONBQ744). 직원·고객 로그인 각각 한 번 | PIBOPBXQ / SONBQ743 · SONBQ744 | ☐ |
| 16 | APPL/IB885200 - 주식클릭주문 | `IB885200.dll` | 계좌 선택 → 비밀번호 입력 → 종목·가격 지정 후 매도/매수 가능수량 표시(SONAQ200). 비밀번호 틀려 오류 메시지 확인. pibopswd·2010은 실행 안 되는 코드라 로그에 안 나오는 게 정상 | pibopbxq / SONAQ200 | ☐ |
| 17 | APPL/IBXXXX00-선옵잔고(운영) | `IBXXXX00.dll` | 선옵잔고 화면 → 선물옵션 계좌·비밀번호 → 잔고 조회(PIBOFJGO) → 미체결 표시(PIHOFCHG). 주식 계좌로 바꿔 잔고(PIBOSJGO). 연속조회가 있으면 1회 | PIBOFJGO/SONBQ021 · PIBOSJGO/SONAQ052 · PIHOFCHG | ✅ (12-14) |
| 19 | APPL/IBXXXX02 | `IBXXXX02.dll` | IBXXXX00과 같은 순서 (선옵 잔고 → 미체결 → 주식 잔고) | PIBOFJGO/SONBQ021 · PIBOSJGO/SONAQ052 · PIHOFCHG | ➖ 생략 (12-14) |
| 20 | AXIS (사무실에서 수정) | `axis.exe` | **운영 소스에 17519·17538만 적용 후 빌드.** `SendSACMQ101`(SACMQ101)·`SendSAMFQ014`(SAMFQ014)가 불리는 동작(개발 트리 호출부 17701·31764 확인) 실행 → `[SENDENC][DLL-send]`가 아니라 AXIS 직접 송신이므로 체이서로 본문 확인. 로그인·종료 등 기본 동작 회귀 확인 | pibopbxq / SACMQ101 · SAMFQ014 | ☐ |
| 22 | CONTROL/CX_INTEREST(운영) | `CX_INTEREST.dll` | **`US_OOP\|US_ENC` 서버 수용 먼저**: 관심종목 화면에서 계좌 관련 조회 1건(piboPBxQ — 계좌 그룹/잔고 연동) → `[SENDENC][CTRL-send] … tr=piboPBxQ req=1 enc=1` + 정상 응답. 이어서 그룹 목록·편집(PIDOSETA, PIBOTUXQ, PIBO2805, pihorsdt, PIBO2022, pibf2101) 동작. 시세(pooppoop)는 체이서에 평문이어야 정상. 잔고(PIBOSJG2/PIBOFJGO)는 원래 암호화 | piboPBxQ · PIBOTUXQ · PIDOSETA · PIBO2805 · pihorsdt · PIBO2022 · pibf2101 | ☐ |
| 24 | CONTROL/Cx_NotifyEx | `CX_NOTIFYEX.DLL` | **먼저 사용 여부 확인**(위 Cx_NotifyEx 절 ①~④). 쓰는 맵이 있으면 그 맵에서 선옵 계좌·비밀번호 → 잔고(PIBOFJGO)·미체결(PIBOFCHG) 조회 → `[SENDENC][CTRL-send] req=1 enc=1`. 없으면 테스트 생략 | PIBOFJGO/SONBQ021 · PIBOFCHG | ☐ |
| 26 | CONTROL/ibk_chart_dll_20220831 | 차트 DLL (`axisGView.dll` 계열, gView/AxMCtrl 빌드 결과) | 차트 화면 → 종목 대상 트리에서 "보유종목" 그룹 선택(주식 계좌, 선옵 계좌 각각) → 보유종목 목록 표시. 체이서로 PIBOSJGO/PIBOFJGO 본문 확인 (차트는 CTRL 경로가 아니라 `[SENDENC][DLL-send]`로 찍힐 것) | PIBOSJGO/SONAQ052 · PIBOFJGO/SONBQ021 | ☐ |

## 8. 화면별 원장 서비스(svcd) 암호화 현황

OpenAPI 제외. `Y` 원래 암호화 · `Y(수정)` 이번에 수정 완료 · **`N`** 평문(§4 수정 필요) · `-` 소스에 있으나 송신 안 함(주석/미사용).

| 프로젝트 | 서비스(svcd) | 송신 TR | 송신 위치 | 암호화 |
|---|---|---|---|---|
| APPL/IB0000A3 - 인쇄 | SDPAQ911 | PIBOPBXQ | `tab\WXREPORT_01` (종합잔고내역) → MainDlg.cpp:557 → 87 `US_PASS` | **N** |
| | SDPBQ005 | PIBOPBXQ | `tab\WXREPORT_02` (거래원장내역) → MainDlg.cpp:557 → 87 `US_PASS` | **N** |
| | SONBQ750 | PIBOPBXQ | `tab\WXREPORT_03` (선물옵션 주문체결내역) → MainDlg.cpp:557 → 87 `US_PASS` | **N** |
| | SDPBQ001 | PIBOPBXQ | `tab\WXREPORT_04` (선물옵션 거래내역) → MainDlg.cpp:557 → 87 `US_PASS` | **N** |
| | SONAQ001 | PIBOPBXQ | `tab\WXREPORT_05` (주식단가별체결내역) → MainDlg.cpp:557 → 87 `US_PASS` | **N** |
| | SDPNQ002 | PIBOPBXQ | `tab\WXREPORT_06` (계좌별 은행이체 내역) → MainDlg.cpp:557 → 87 `US_PASS` | **N** |
| | SDPBQ905 | PIBOPBXQ | `tab\WXREPORT_07` (대체 내역 조회) → MainDlg.cpp:557 → 87 `US_PASS` | **N** |
| APPL/IB0000x2 - DDE엑셀시세연동 | SONAQ052 | PIBOSJGO | MapWnd.cpp:2898 | **N** |
| APPL/IB100300 - 주식클릭주문(운영) | SACMT238 | pibopbxq | MapWnd.cpp:3296 | **N** |
| | SONAQ200 | pibopbxq | MapWnd.cpp:2391, 2519, 2922 | **N** |
| | SONAQ222 | pibopbxq | MapWnd.cpp:2468 | **N** |
| APPL/IB110600 - 주식실시간매매현황 | SACMT238 | piboPBxQ | MapWnd.cpp:735 | **N** |
| APPL/IB202200[멀티쓰레딩] | SONAQ452 | PIBOSJG2, piboPBxQ | treewnd.cpp → MainWnd.cpp:1277 | Y(수정) |
| | SONBQ021 | PIBOFJGO, piboPBxQ | treewnd.cpp → MainWnd.cpp:1277 | Y(수정) |
| APPL/IB300200 - 선물옵션클릭주문(운영) | SACMT207 | piboPBxQ | MapWnd.cpp:2449 (`USE_SACMT207` 미정의) | - |
| | SACMT238 | piboPBxQ | MapWnd.cpp:2405, 2482 | Y |
| | SOFSQ220 | pibopbxq | MapWnd.cpp:1836~1850 (주석 블록) | - |
| | SONBQ101 | PIBOPBXQ | MapWnd.cpp:1824, 1828 | Y(수정) |
| APPL/IB300800+-+선물옵션스탑로스 | SACMT238 | piboPBxQ | MainWnd.cpp:4951 | **N** |
| | SONAQ052 | – | `SJGOSERVICE` 정의만 있고 미사용 | - |
| | SONBQ021 | PIBOFJGO | MainWnd.cpp:2549 | Y |
| APPL/IB310600 - 선물실시간매매현황 | SACMT238 | piboPBxQ | MapWnd.cpp:676 | **N** |
| APPL/IB315400 - 상품선물옵션복수계좌설정 | SONBQ743 | PIBOPBXQ | MapWnd.cpp:909 | **N** |
| | SONBQ744 | PIBOPBXQ | MapWnd.cpp:1081 | **N** |
| APPL/IB871000 - 복수계좌체결내역 | (원장 svcd 없음) | pidoseta | MapWnd.cpp:387 | **N** |
| APPL/IB885200 - 주식클릭주문 | SONAQ200 | pibopbxq | MapWnd.cpp:1607, 2010 | **N** |
| APPL/IBXXXX00-선옵잔고(운영) | SONAQ052 | PIBOSJGO | MapWnd.cpp:621 | **N** |
| | SONAQ056 | – | `sv_LAW` 정의만 있고 미사용 | - |
| | SONBQ021 | PIBOFJGO | MapWnd.cpp:593 | **N** |
| APPL/IBXXXX01-운영 | SONAQ056 | – | `sv_LAW` 미사용 | - |
| | SONAQ452 | PIBOSJG2 | MapWnd.cpp:736 | Y(수정) |
| | SONBQ021 | PIBOFJGO | MapWnd.cpp:700 | Y(수정) |
| APPL/IBXXXX02 | SONAQ052 | PIBOSJGO | MapWnd.cpp:537 | **N** |
| | SONAQ056 | – | `sv_LAW` 미사용 | - |
| | SONBQ021 | PIBOFJGO | MapWnd.cpp:520 | **N** |
| AXIS | SACMQ101 | pibopbxq | MainFrm.cpp:17519 | **N** |
| | SACMT279 | pibopbxq | MainFrm.cpp:17603 | Y |
| | SAMFQ014 | pibopbxq | MainFrm.cpp:17538 | **N** |
| | SBPGT104 | pibopbxq | EmpPassChangeDlg.cpp:162 | Y |
| | SBPGT336 | pibopbxq | MainFrm.cpp:17562 | Y |
| CONTROL/CX_INTEREST(운영) | SONAQ452 | PIBOSJG2 | treewnd.cpp:3223 → MainWnd.cpp:1375 | Y |
| | SONAQ452 | piboPBxQ | treewnd.cpp:3268 → MainWnd.cpp:1401 `US_OOP\|US_KEY` | **N** |
| | SONBQ021 | PIBOFJGO | treewnd.cpp:3163 → MainWnd.cpp:1375 | Y |
| | SONBQ021 | piboPBxQ | treewnd.cpp:3110 → MainWnd.cpp:1401 | **N** |
| CONTROL/Cx_NotifyEx | SONBQ021 | PIBOFJGO | controlWnd.cpp:375 | **N** |
| CONTROL/IMaxContainer | SACMT518 | pibopbxq | ControlWnd.cpp:994 | Y |
| CONTROL/ibk_chart_dll_20220831 | SONAQ052 | PIBOSJGO | AxMCtrl/ConfigBar_Pru.cpp:470, 1581 | **N** |
| | SONBQ021 | PIBOFJGO | AxMCtrl/ConfigBar_Pru.cpp:470, 1581 | **N** |
| IBK_DRFN/ProjSrc | SONAQ052 | 주식 잔고 | DrCommon/TreeListMng/AgentTreeList.cpp:3747 | **N** |
| | SONBQ021 | PIBOFJGO | AgentTreeList.cpp:3687 | **N** |
| | SONAQ200 · SONBQ101 · SONBT001 | – | WndAssistIndexManager.cpp 송신 줄 주석(4998/5003/5314), 응답 분기만 남음 | - |

## 9. 확정 대상 목록 (사용자 추림, 2026-12-11)

**주말 작업은 이 표가 기준이다.** 범위: 원장(pibopbxq 계열) 서비스 + 잔고조회(PIBOSJGO/PIBOSJG2 = SONAQ052/SONAQ452, PIBOFJGO = SONBQ021) + **IB100300 `pibopswd`**(비밀번호 확인, 사용자 추가).
**추가 원칙 (12-13 사용자):** 원장 범위 밖 TR이라도 계좌·비밀번호·개인정보가 실리면 암호화한다(예: IB100300 PIHOFEE). 프로젝트마다 소스를 볼 때 미리 표시.
제외: 그 밖의 비원장 TR(pihocust, pidoseta, bo221199, pidomemo, pidomyst, PIHOFCHG/PIBOFCHG, pibofodr 등) — §4에 수정안은 남아 있지만 이번 범위 아님.

"사용자 표기"는 사용자가 정리한 값(수정 전 기준, 오늘 수정분도 N). "소스 확인"은 12-11 정적 확인 결과. 수정 코드(before/after)는 §4의 같은 프로젝트 절 참고.

| # | 프로젝트 | 서비스(svcd) | 사용자 표기 | 소스 확인 | 수정할 줄 (이번 범위만) |
|---|---|---|---|---|---|
| 1 | APPL/IB0000A3 - 인쇄 | SDPAQ911 · SDPBQ005 · SONBQ750 · SDPBQ001 · SONAQ001 · SDPNQ002 · SDPBQ905 | N | **수정 완료** (12-13) | MainDlg.cpp:87 `US_PASS` → `US_ENC \| US_PASS` (7개 한 번에) — ✅ 12-14 테스트 OK |
| 2 | APPL/IB0000x2 - DDE엑셀시세연동 | SONAQ052 | N | **수정 완료** (12-13) | MapWnd.cpp:2898 `0` → `US_ENC` — ✅ 12-14 테스트 OK |
| 3 | APPL/IB100300 - 주식클릭주문(운영) | SACMT238 · SONAQ200 · SONAQ222 · **pibopswd** · **PIHOFEE** | N | **수정 완료** (12-13) | MapWnd.cpp:2391, 2468, 2922, 3296 (pibopbxq) + 2837 (pibopswd) + 2555 (PIHOFEE, 추가) — 끝. 테스트만 (§7.1). 2519는 주석 블록 |
| 4 | APPL/IB110600 - 주식실시간매매현황 | SACMT238 | N | **수정 완료** (12-13) | MapWnd.cpp:735 `0` → `US_ENC` — 끝. 테스트만 (§7.1) |
| 5 | APPL/IB202200[멀티쓰레딩] | SONAQ452 · SONBQ021 | N | **수정 완료** (SONAQ452 체이서 ✅) | MainWnd.cpp:1277 — 끝. 테스트만 |
| 6 | APPL/IB300200 - 선물옵션클릭주문(운영) | SACMT238 · SONBQ101 | N | SACMT238 **원래 Y**(2405, 2482) / SONBQ101 **수정 완료** | MapWnd.cpp:1824, 1828 — 끝. 테스트만 |
| 7 | APPL/IB300800+-+선물옵션스탑로스 | SACMT238 · SONBQ021 (+ pibofodr 주문, pidologm 로그) | N | **수정 완료** (12-13). SONBQ021 원래 Y(2549) | MainWnd.cpp:4951 + 3616(pibofodr, A안) + 4521·4533(pidologm) — 끝. 테스트만 (§7.1) |
| 8 | APPL/IB310600 - 선물실시간매매현황 | SACMT238 | N | **수정 완료** (12-13) | MapWnd.cpp:676 `0` → `US_ENC` — 끝. 테스트만 (§7.1) |
| 9 | APPL/IB315400 - 상품선물옵션복수계좌설정 | SONBQ743 · SONBQ744 | N | **수정 완료** (12-13) | MapWnd.cpp:909, 1081 `0` → `US_ENC` — 끝. 테스트만 (§7.1) |
| 10 | APPL/IB885200 - 주식클릭주문 | SONAQ200 (+ pibopswd) | N | **수정 완료** (12-13) | MapWnd.cpp:1607 + 1927·2010(실행 안 되는 코드, 함께 적용) — 끝. 테스트만 (§7.1) |
| 11 | APPL/IBXXXX00-선옵잔고(운영) | SONAQ052 · SONBQ021 (+ PIHOFCHG) | N | **수정 완료** (12-13) | MapWnd.cpp:593, 621 + 922(PIHOFCHG, 추가) — 끝. 테스트 OK (12-14) |
| 12 | APPL/IBXXXX01-운영 | SONAQ452 · SONBQ021 | N | **수정 완료** (SONAQ452 체이서 ✅) | MapWnd.cpp:736, 700 — 끝. 테스트만 |
| 13 | APPL/IBXXXX02 | SONAQ052 · SONBQ021 (+ PIHOFCHG) | N | **수정 완료** (12-13) | MapWnd.cpp:520, 537 + 827(PIHOFCHG, 추가) — 끝. 테스트 생략(12-14, Open API 전용·미사용 방향). 테스트만 (§7.1) |
| 14 | AXIS | SACMQ101 · SAMFQ014 | N | **운영 소스 반영(12-14, 사용자). DF_CDDUSE가 개발·운영 모두 주석이라 호출 안 됨 → 테스트 생략** | MainFrm.cpp:17519, 17538 `US_KEY` → `US_KEY \| US_ENC` (운영 소스는 함수명으로 찾기) |
| 15 | CONTROL/CX_INTEREST(운영) | SONAQ452 · SONBQ021 | N | **수정 완료** (12-13). 잔고 TR 경로는 원래 Y(1375) | MainWnd.cpp:1401 (pooppoop 제외 `US_ENC`) — 끝. 테스트만 (§7.1). **US_OOP+US_ENC 1건 먼저**. 1390 pidomemo는 제외(사용자 결정) |
| 16 | CONTROL/Cx_NotifyEx | SONBQ021 (+ PIBOFCHG) | N | **수정 완료** (12-13) · **미사용 확인, 테스트 생략 (12-14)** | controlWnd.cpp:375 + 410(PIBOFCHG, 추가) — 끝. 사용처 확인 후 테스트 (§7.1) |
| 17 | CONTROL/ibk_chart_dll_20220831 | SONAQ052 · SONBQ021 | N | **수정 완료** (12-13) | AxMCtrl/ConfigBar_Pru.cpp:470, 1581 `0` → `US_ENC` — 끝. 테스트만 (§7.1) |
| 18 | IBK_DRFN/ProjSrc | SONAQ052 · SONAQ200 · SONBQ021 · SONBQ101 · SONBT001 | N | **제외 (12-13, 타사 소스)** | 수정 안 함. 조사 결과는 §4 IBK_DRFN 절(업체 전달용) |

**남은 수정: 없음 (12-13).** #1~#13·#15~#17은 테스트만(§7.1), #14 AXIS는 사무실에서 운영 소스에 확정 2줄 적용, #18 IBK_DRFN은 타사 소스라 제외.

### 9.1 결정 필요 (사용자에게 물을 것)

- ~~IB885200 `pibopswd`(MapWnd.cpp:1927)~~ — **결정(12-13): 포함.** 단 IB100300·IB885200 모두 호출부가 주석이라 실제로는 송신 안 되는 코드(되살릴 때 대비).
- ~~IB300800 `pibofodr`(MainWnd.cpp:3616)~~ — **결정(12-13): A안 `US_ENC`만 적용.** 서명(`US_CA`, 호출부 의도)은 별도 결정으로 남김 — 자동 주문이라 자동서명 미체크 사용자에게 비밀번호 창이 뜰 수 있음.
- 사용자 표기와 소스가 다른 칸(#6 SACMT238, #7 SONBQ021, #15 잔고 TR 경로)은 이미 Y라 수정 불필요 — 테스트 때 체이서로 확인만.

## 10. 테스트 중 발견 — 후속 과제 (12-14)

### 10.1 맵 화면 pihoFchg(선물옵션 미체결) 평문
- 12-14 IB310600(3106) 테스트 중 체이서에서 `3106pihoFchg` 563 Bytes가 **평문**(계좌번호가 그대로 보임). 송신 주체는 DLL이 아니라 내부 맵 `map_src/IB/IB3/IB310601`·`IB31060A`.
- 원인: 맵 헤더 `OPTIONS(CR2TAB)` — `ENCODE` 없음. pihoFchg를 쓰는 IB3 맵 29개가 모두 `OPTIONS(CR2TAB)`.
- 수정안(맵): `OPTIONS(CR2TAB)` → `OPTIONS(ENCODE|CR2TAB)` (저장소에 1,576개 사용 중인 표기). 맵은 CP949 — iconv 절차 필수. 네이티브 범위 밖이라 별도 과제로 분리.
- 비교: 1106 화면의 `pihoSchg`(주식 미체결)는 같은 테스트에서 암호화돼 있었음.

### 10.2 IBXXXX 계열(Win 130) 송신 — 새 DLL 교체 전 상태 (12-14 IBXXXX00 교체 후 해소)
- 같은 캡처의 `XXXXPIBOFJGO`(SONBQ021) 본문이 평문 — IBXXXX00/02가 아직 **수정 전 DLL**이라 그런 것으로 판단(소스는 593·520행 `US_ENC` 반영됨). §7.1 #17·#19 테스트 때 재확인.
- `XXXXPIHOFCHG` 453 Bytes 본문에 `DBWIN_BUFFER_READY`, `[CScreen::~CScreen:86]` 같은 **프로세스 메모리 문자열**이 보임 → 암호문이 아니라 쓰레기 값으로 보임. 현재 소스(IBXXXX00 922 부근)는 `FillMemory(&cmid, …, ' ')`로 초기화하므로 원인 미확정. 새 DLL 교체 후 같은 조작으로 재확인, 그래도 보이면 원장 헤더(`ledgerTR`) 반환 버퍼 확인.
- **12-14 결과**: IBXXXX00.dll 교체 후 3106 화면에서 `XXXXPIBOFJGO`(488B)·`XXXXPIHOFCHG`(1544B) 모두 본문 암호화, 응답 정상. 메모리 문자열 건은 수정 전 DLL에서 생긴 것으로 보고 종결(암호화 후에는 눈으로 확인 불가 — 서버 응답 정상으로 판단).

### 10.3 AXIS 로그에 주민번호 평문 기록 (12-14 발견, 이번 범위 밖)
- `CMainFrame::SendSACMQ101`(MainFrm.cpp 17520 부근)과 `CheckCDDEDD`(31758 부근)가 `m_sjumin`을 `WriteLog`/`OutputDebugString`에 그대로 씀 → 송신을 암호화해도 로그 파일·DebugView에 주민번호가 남음.
- 지금은 `DF_CDDUSE`가 꺼져 있어 실행 안 됨. CDD 기능을 켜기 전에 마스킹(예: `%.6s*******`) 필요.

## 관련 문서

- [US_ENC_Rollout.md](US_ENC_Rollout.md) — 작업 계획·플래그 설명·진행 기록·서비스별 현황
- [TR_ByProject.md](TR_ByProject.md) — 프로젝트별 TR·원장·암호화 정적 판정
- [TR_LedgerSvcd.csv](TR_LedgerSvcd.csv) — 원장 서비스(svcd) 목록
