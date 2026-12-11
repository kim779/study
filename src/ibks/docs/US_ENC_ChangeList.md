---
project: ibks
category: plan
status: 진행중
updated: 2026-12-11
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
| 1 | APPL/IB0000A3 - 인쇄 | 필요 | MainDlg.cpp:87 |
| 2 | APPL/IB0000x2 - DDE엑셀시세연동 | 필요 | MapWnd.cpp:2898 (+ 권장 InterMon.cpp:53) |
| 3 | APPL/IB100300 - 주식클릭주문(운영) | 필요 | MapWnd.cpp:2391, 2468, 2519, 2837, 2922, 3296 |
| 4 | APPL/IB110600 - 주식실시간매매현황 | 필요 | MapWnd.cpp:735 |
| 5 | APPL/IB202200[멀티쓰레딩] | **완료** | MainWnd.cpp:1277 |
| 6 | APPL/IB300200 - 선물옵션클릭주문(운영) | **완료** | MapWnd.cpp:1824, 1828 |
| 7 | APPL/IB300600(운영) | 불필요 | – |
| 8 | APPL/IB300700 - 선물옵션복수계좌클릭주문(운영) | 불필요 | – |
| 9 | APPL/IB300800+-+선물옵션스탑로스 | 필요 | MainWnd.cpp:3616, 4951 |
| 10 | APPL/IB300900-(상품선물클릭주문)(운영) | 불필요 | – |
| 11 | APPL/IB301000 - 주식선물클릭주문(운영) | 불필요 | – |
| 12 | APPL/IB310600 - 선물실시간매매현황 | 필요 | MapWnd.cpp:676 |
| 13 | APPL/IB315400 - 상품선물옵션복수계좌설정 | 필요 | MapWnd.cpp:909, 1081 |
| 14 | APPL/IB650001 - 복수계좌그룹편집 | 불필요 | – |
| 15 | APPL/IB871000 - 복수계좌체결내역 | 필요 | MapWnd.cpp:387 |
| 16 | APPL/IB885200 - 주식클릭주문 | 필요 | MapWnd.cpp:1607, 1927, 2010 |
| 17 | APPL/IBXXXX00-선옵잔고(운영) | 필요 | MapWnd.cpp:593, 621, 922 |
| 18 | APPL/IBXXXX01-운영 | **완료** | MapWnd.cpp:700, 736, 1053 |
| 19 | APPL/IBXXXX02 | 필요 | MapWnd.cpp:520, 537, 827 |
| 20 | AXIS | 필요 | MainFrm.cpp:17519, 17538 (+ 권장 7857 외) |
| 21 | CONTROL/CX_Account(운영) | 불필요 | – |
| 22 | CONTROL/CX_INTEREST(운영) | 필요 | MainWnd.cpp:1380, 1390, 1401, 2412 |
| 23 | CONTROL/CX_OrderCfg | 불필요 | – |
| 24 | CONTROL/Cx_NotifyEx | 필요 | controlWnd.cpp:375, 410 |
| 25 | CONTROL/IMaxContainer | 불필요 | – |
| 26 | CONTROL/ibk_chart_dll_20220831 | 필요 | AxMCtrl/ConfigBar_Pru.cpp:470, 1581 |
| 27 | HTS_OpenAPI(운영)/IBKSConnector | 필요 | IBKSConnectorCtl.cpp:1359, 1445, 1536, 1634, 3962 |
| 28 | HTS_OpenAPI(운영)/IBKSConnector_test | 필요 | IBKSConnectorCtl.cpp:4877 |
| 29 | IBK_DRFN/ProjSrc | 필요 | SrcDrfn/DrCommon/TreeListMng/AgentTreeList.cpp:3687, 3747 |

## 2. 적용 원칙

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
대상 13개 TR: PIBOSJG2, PIBOFJGO, piboPBxQ, PIBOTUXQ, PIDOSETA, PIBO2805, pihorsdt, pidomyst, pihomyst, pidomemo, PIBO2022, pibf2101, bo221199. 테스트: PIBOSJG2 암호화 확인(12-11).

### APPL/IB300200 - 선물옵션클릭주문(운영) — MapWnd.cpp
| 줄 | TR / svcd | 내용 | 변경 |
|---|---|---|---|
| 1824 | PIBOPBXQ / SONBQ101 | 주문가능수량 매도 (비밀번호 포함) | `US_XRTM` → `US_XRTM \| US_ENC` |
| 1828 | PIBOPBXQ / SONBQ101 | 주문가능수량 매수 | `US_XRTM` → `US_XRTM \| US_ENC` |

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

### CONTROL/Cx_NotifyEx — controlWnd.cpp
`sendTR`이 `nStat | US_KEY`로 보냄.
| 줄 | TR | before → after |
|---|---|---|
| 375 | PIBOFJGO (선옵 잔고) | `sendTR("PIBOFJGO", sData, KEY_FREMAIN, 0)` → `…, KEY_FREMAIN, US_ENC)` |
| 410 | PIBOFCHG (선옵 미체결) | `sendTR("PIBOFCHG", sData, KEY_CONT, 0)` → `…, KEY_CONT, US_ENC)` |
유지: PIBO3101(434, 시세).

### CONTROL/ibk_chart_dll_20220831 — chart_dll/AxMCtrl/ConfigBar_Pru.cpp (axis.sln 빌드 대상)
차트 계좌 잔고(PIBOFJGO/SONBQ021, PIBOSJGO/SONAQ052).
| 줄 | before | after |
|---|---|---|
| 470 | `trInfo.stat = 0;` | `trInfo.stat = US_ENC;` |
| 1581 | `m_bar->SendRequestFromGroup(trCode, (LPSTR)sData.operator LPCTSTR(), sData.GetLength(), 0);` | `…, sData.GetLength(), US_ENC);` |
유지: 376 `FEATURE_TRCODE`(특징종목, 정보계). 차트 내부 전달 경로가 `trInfo.stat`을 그대로 쓰는지 체이서로 확인.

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
제외: 그 밖의 비원장 TR(pihocust, pidoseta, bo221199, pidomemo, pidomyst, PIHOFCHG/PIBOFCHG, pibofodr 등) — §4에 수정안은 남아 있지만 이번 범위 아님.

"사용자 표기"는 사용자가 정리한 값(수정 전 기준, 오늘 수정분도 N). "소스 확인"은 12-11 정적 확인 결과. 수정 코드(before/after)는 §4의 같은 프로젝트 절 참고.

| # | 프로젝트 | 서비스(svcd) | 사용자 표기 | 소스 확인 | 수정할 줄 (이번 범위만) |
|---|---|---|---|---|---|
| 1 | APPL/IB0000A3 - 인쇄 | SDPAQ911 · SDPBQ005 · SONBQ750 · SDPBQ001 · SONAQ001 · SDPNQ002 · SDPBQ905 | N | N | MainDlg.cpp:87 `US_PASS` → `US_ENC \| US_PASS` (7개 한 번에) |
| 2 | APPL/IB0000x2 - DDE엑셀시세연동 | SONAQ052 | N | N | MapWnd.cpp:2898 |
| 3 | APPL/IB100300 - 주식클릭주문(운영) | SACMT238 · SONAQ200 · SONAQ222 · **pibopswd** | N | N | MapWnd.cpp:2391, 2468, 2519, 2922, 3296 (pibopbxq) + **2837** (pibopswd) |
| 4 | APPL/IB110600 - 주식실시간매매현황 | SACMT238 | N | N | MapWnd.cpp:735 |
| 5 | APPL/IB202200[멀티쓰레딩] | SONAQ452 · SONBQ021 | N | **수정 완료** (SONAQ452 체이서 ✅) | MainWnd.cpp:1277 — 끝. 테스트만 |
| 6 | APPL/IB300200 - 선물옵션클릭주문(운영) | SACMT238 · SONBQ101 | N | SACMT238 **원래 Y**(2405, 2482) / SONBQ101 **수정 완료** | MapWnd.cpp:1824, 1828 — 끝. 테스트만 |
| 7 | APPL/IB300800+-+선물옵션스탑로스 | SACMT238 · SONBQ021 | N | SACMT238 N / SONBQ021 **원래 Y**(2549) | MainWnd.cpp:4951 |
| 8 | APPL/IB310600 - 선물실시간매매현황 | SACMT238 | N | N | MapWnd.cpp:676 |
| 9 | APPL/IB315400 - 상품선물옵션복수계좌설정 | SONBQ743 · SONBQ744 | N | N | MapWnd.cpp:909, 1081 |
| 10 | APPL/IB885200 - 주식클릭주문 | SONAQ200 | N | N | MapWnd.cpp:1607, 2010 (1927 pibopswd는 결정 필요 ↓) |
| 11 | APPL/IBXXXX00-선옵잔고(운영) | SONAQ052 · SONBQ021 | N | N | MapWnd.cpp:621 (SJGO), 593 (FJGO) |
| 12 | APPL/IBXXXX01-운영 | SONAQ452 · SONBQ021 | N | **수정 완료** (SONAQ452 체이서 ✅) | MapWnd.cpp:736, 700 — 끝. 테스트만 |
| 13 | APPL/IBXXXX02 | SONAQ052 · SONBQ021 | N | N | MapWnd.cpp:537 (SJGO), 520 (FJGO) |
| 14 | AXIS | SACMQ101 · SAMFQ014 | N | N | MainFrm.cpp:17519, 17538 `US_KEY` → `US_KEY \| US_ENC` |
| 15 | CONTROL/CX_INTEREST(운영) | SONAQ452 · SONBQ021 | N | PIBOSJG2/PIBOFJGO 경로 **원래 Y**(1375) / piboPBxQ 경로 N | MainWnd.cpp:1401 (pooppoop 제외 `US_ENC`, §4 코드) — **US_OOP+US_ENC 첫 사례, 1건 먼저 테스트** |
| 16 | CONTROL/Cx_NotifyEx | SONBQ021 | N | N | controlWnd.cpp:375 |
| 17 | CONTROL/ibk_chart_dll_20220831 | SONAQ052 · SONBQ021 | N | N | AxMCtrl/ConfigBar_Pru.cpp:470, 1581 |
| 18 | IBK_DRFN/ProjSrc | SONAQ052 · SONAQ200 · SONBQ021 · SONBQ101 · SONBT001 | N | SONAQ052 · SONBQ021 N / 나머지 3개 **송신 안 함**(주석) | DrCommon/TreeListMng/AgentTreeList.cpp:3747, 3687 `US_KEY` → `US_KEY \| US_ENC` |

남은 수정: 15개 프로젝트(#5·#6·#12는 테스트만).

### 9.1 결정 필요 (사용자에게 물을 것)

- **IB885200 `pibopswd`(MapWnd.cpp:1927)** — IB100300과 같은 비밀번호 확인 TR. IB100300은 포함하기로 했으니 같이 넣을지.
- **IB300800 `pibofodr`(MainWnd.cpp:3616)** — 스탑로스 **주문**이 `udat->stat = 0`으로 평문·무서명 송신. 원장 범위 밖이지만 주문이라 포함 여부. 넣으면 `US_ENC`만(서명 `US_CA`는 별도 결정).
- 사용자 표기와 소스가 다른 칸(#6 SACMT238, #7 SONBQ021, #15 잔고 TR 경로)은 이미 Y라 수정 불필요 — 테스트 때 체이서로 확인만.

## 관련 문서

- [US_ENC_Rollout.md](US_ENC_Rollout.md) — 작업 계획·플래그 설명·진행 기록·서비스별 현황
- [TR_ByProject.md](TR_ByProject.md) — 프로젝트별 TR·원장·암호화 정적 판정
- [TR_LedgerSvcd.csv](TR_LedgerSvcd.csv) — 원장 서비스(svcd) 목록
