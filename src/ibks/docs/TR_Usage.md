# TR(서비스) 사용 현황 — 맵 + 소스

## 목차

- [1. 범위와 방법](#1-범위와-방법)
- [2. 요약](#2-요약)
- [3. 맵·소스 공통 TR](#3-맵소스-공통-tr)
- [4. 소스에서만 쓰는 TR](#4-소스에서만-쓰는-tr)
- [5. 맵에서만 쓰는 TR](#5-맵에서만-쓰는-tr)
- [6. 암호화가 섞여 있는 TR](#6-암호화가-섞여-있는-tr)
- [7. 원장 TR](#7-원장-tr)
- [8. 원장 서비스(svcd)](#8-원장-서비스svcd)
- [9. 한계](#9-한계)

## 1. 범위와 방법

> 2026-12-10 자동 수집. 전체 목록(맵 전부, 소스 파일:줄 전부)은 [TR_Usage.csv](TR_Usage.csv). 프로젝트(소스 폴더)별로 보려면 [TR_ByProject.md](TR_ByProject.md).

- **맵**: `C:\IBKS\IBK투자증권 HTS\map\IB` 컴파일된 맵 6,744개. `_mapH.trxC`(오프셋 0x25, [h/mapform.h](../h/mapform.h)) = 헤더 TR(H), 스크립트의 `.Service` / `.ServiceEx` / `.UploadTR_FILE "xxxxxxxx"` 리터럴 = 스크립트 TR(S). 맵 설명은 `map_src`의 `MAPDESC`.
- **소스**: `D:\src\IBKS\src` 전체(.cpp/.h/.c/.py/.cs, .bak 제외, 주석 줄 제외). 8자 문자열 리터럴 중 TR 접두사(pi/po/bo/no/ng/bg/bf/pm/go/ax/ch/ho 등)이면서 ① 맵 TR 목록에 있거나 ② 같은 줄에 `SetData`/`sendTR`/`Service`/`#define`/`trCode` 등 송신 문맥이 있는 것.
- TR 이름은 대소문자를 구분하지 않고 묶었다(`pooppoop`/`POOPPOOP`). 표기 열에 실제 표기가 모두 나온다.

### 암호화 판정 기준 (2026-12-11 추가)

송신 암호화는 Wizard가 `Xecure(DI_ENC)`로 하며, 요청 플래그가 있어야 한다 ([Guard.cpp](../Wizard/Guard.cpp) `Write`/`Service`/`Invoke`, [Stream.cpp](../Wizard/Stream.cpp) 1512). 서버가 `flagENX`를 주거나 `NOENC.TXT`가 있으면 플래그가 있어도 평문.

| 열 | 값 | 근거 |
|---|---|---|
| 맵암호화 | Y / N / `Y a/b` | 헤더 TR: `_mapH.options & OP_ENC`(0x400, 오프셋 0x15). 스크립트 `Service`/`ServiceEx`: 4번째 인자 mode `& US_ENC`(0x01). `Y a/b` = 이 TR을 쓰는 맵 b개 중 a개만 암호화 |
| 소스암호화 | Y | TR 리터럴 줄 또는 앞뒤 4줄에 `US_ENC`(다른 TR이 적힌 줄 제외), 또는 그 TR을 넘기는 송신 래퍼(`->trc`를 채우는 함수)가 `stat = US_ENC…`. `#define` TR이면 그 매크로 사용처 기준 |
| | N | 그 프로젝트 폴더에 `US_ENC`가 아예 없음, 또는 송신 래퍼가 `stat`을 `US_PASS`/`US_OOP`/`NULL` 등으로 고정 |
| | N? | `#define` TR인데 매크로 사용처 근처에 `US_ENC` 없음 |
| | ? | 폴더 안에 `US_ENC`는 있으나 이 TR 근처에는 없음 (래퍼 함수가 정하는 경우 등) → 사람이 확인 |
| | `Y2 N1` | 위치별 판정이 섞임 (CSV에 위치마다 [Y]/[N] 표기) |

### 원장 판정 기준 (2026-12-11 추가)

| 원장 열 값 | 뜻 |
|---|---|
| 조회공통(pibopbxq) | 원장조회 공통 게이트웨이. 실제 조회는 원장 헤더의 서비스 코드(svcd)로 정해진다 → [PibopbxqServices.md](PibopbxqServices.md) |
| 원장헤더 / 원장헤더 a/b | pibopbxq는 아니지만 맵 헤더 `typeH == TH_LEDGER`(6, 오프셋 0x2E)로 원장 헤더를 붙여 보냄 (주문·체결·잔고 계열). a/b = 헤더 TR로 쓰는 맵 b개 중 a개 |
| (빈칸) | 원장 아님. 소스에서만 쓰는 TR은 맵 근거가 없어 빈칸 |

## 2. 요약

| 구분 | TR 수 |
|---|---|
| 전체 | 760 |
| 맵·소스 공통 | 43 |
| 소스에서만 | 79 |
| 맵에서만 | 638 |

| 맵 암호화 | TR 수 |
|---|---|
| 모두 Y | 11 |
| 일부 Y | 6 |
| 모두 N | 664 |
| 맵에 없음 | 79 |

| 소스 암호화 | TR 수 |
|---|---|
| Y | 5 |
| N | 34 |
| N? | 18 |
| ? | 31 |
| 섞임 | 34 |
| 소스에 없음 | 638 |

맵 사용 상위 15: `pibopbxq`(1211), `pooppoop`(1117), `poop0200`(122), `pino2908`(59), `pibo2908`(52), `pihoschg`(50), `pihofchg`(48), `poop0090`(47), `pibopbxo`(42), `pibosjgo`(40), `pibo7710`(29), `pibofjgo`(29), `pibosodr`(23), `pibo2952`(22), `pibofodr`(22)

## 3. 맵·소스 공통 TR

| TR | 원장 | 맵수 | 맵암호화 | 소스암호화 | 방식 | 맵(예) | 소스(프로젝트/폴더) |
|---|---|---|---|---|---|---|---|
| `bo200522` |  | 7 | N | N | H | IB20001C 거래원_전일, IB200026 현재가_거래원_전일, IB20002I 현재가_거래원_전일, IB2000X3 현재가_거래원_전일 외 3 | CONTROL/CX_Market |
| `bo221199` |  | 2 | N | Y2 N4 ?1 | H | IB2007AB Untitled, IB221199 Untitled | CONTROL/CX_INTEREST(운영), APPL/IB202200[멀티쓰레딩], APPL/IB202700, APPL/IB202700[서버최적화] 외 2 |
| `bo292101` |  | 3 | N | N1 ?2 | H | IB22002K 매매동향 수량/금액, IB292110 [291510], IB292111 [291510] | HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test, python |
| `GOOPPOOP/gooppoop` |  | 10 | N | N1 ?2 | H | IB00013Z 미니지수_차트, IB101044 미니지수_차트, IB20005F 미니지수_차트, IB20005G 미니지수_차트 외 6 | AXIS, CONTROL/Cx_MiniChart, CONTROL/ibk_chart_dll_20220831 |
| `PIBFUSIF/pibfusif` |  | 1 | N | Y1 ?1 | H | IB999980 Untitled | CONTROL/CX_Account(운영), CONTROL/CX_Account(운영) - 20240530 |
| `pibfutp1` |  | 1 | Y | Y | H | IB190192 Untitled | APPL/IB300600(운영), APPL/IB300700 - 선물옵션복수계좌클릭주문(운영), APPL/IB301000 - 주식선물클릭주문(운영) |
| `PIBO1006/pibo1006` |  | 2 | N | N | H | IB191001 매도단가, IB191101 매도단가 | APPL/IB100600 - 주식복수종목주문 |
| `pibo2018` |  | 1 | N | ? | H | IB77004F Untitled | AXIS |
| `PIBO2022/pibo2022` |  | 3 | N | N6 ?4 | H | IB202221 뉴스본문(text), IB202222 뉴스본문(html), IB202224 | APPL/IB202200[멀티쓰레딩], APPL/IB202700[서버최적화], APPL/IB191000, CONTROL/CX_INTEREST(운영) |
| `pibo2133` |  | 1 | N | N | H | IB213301 시장지도 업종 | CONTROL/CX_MARKETMAP(운영) |
| `pibo2701` |  | 8 | N | N | H | IB20002G 테마별 종목조회, IB200055 테마별 종목조회, IB2000W7 테마별 종목조회, IB270100 테마별 종목조회 외 4 | APPL/IB0000x2 - DDE엑셀시세연동 |
| `PIBO2805/pibo2805` |  | 4 | N | N8 ?4 | H | IB105036 등락률상위, IB105037 거래량상위, IB280500 ELW 분석, IB280501 ELW 분석 | APPL/IB191000, APPL/IB202200[멀티쓰레딩], APPL/IB202201+-+관심종목설정(운영), APPL/IB202202+-+관심종목설정 외 2 |
| `PIBO2911/pibo2911` |  | 2 | N | N | H | IB213302 시장지도 업종내종목, IBYYYY02 시가총액순위 | CONTROL/CX_MARKETMAP(운영) |
| `PIBO4013/pibo4013` |  | 2 | N | N1 ?2 | H | IB300699 옵션일자별, IB401399 옵션일자별 | HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test, python |
| `pibo401c` |  | 2 | N | N | H | IB401397 Untitled, IB401398 Untitled | CONTROL/CX_OPTIONRTS |
| `pibo7710` |  | 29 | N | N | H | IB00010A 현재가_뉴스, IB000152 현재가_뉴스, IB100127 전체뉴스, IB100243 [1002]전체뉴스 외 25 | APPL/IB771000+-+종합시황(운영), APPL/IB771100 - 시황리서치, APPL/IB877000 - 시장부입력(운영) |
| `PIBOFJGO/pibofjgo` | 원장헤더 | 29 | Y | Y4 N9 N?2 ?3 | H | IB192250 선물잔고내역, IB192320 선물잔고내역, IB220034 선물잔고내역, IB22003B 선물잔고내역 외 25 | CONTROL/CX_INTEREST(운영), python, APPL/IB191000, APPL/IB200300 - 손익평가 외 12 |
| `PIBOFODR/piboFodr/pibofodr` | 원장헤더 | 22 | Y | Y25 N1 ?5 | H | IB230037 일괄청산확인, IB300301 일괄주문, IB300400 선물옵션 복수종목 �, IB304610 일괄정정확인 외 18 | APPL/IB300600(운영), APPL/IB192100 선물옵션클릭주문특화, APPL/IB300700 - 선물옵션복수계좌클릭주문(운영), APPL/IB300900-(상품선물클릭주문)(운영) 외 6 |
| `pibogodr` | 원장헤더 | 2 | Y | Y | H | IB99993B 주문전송, IB99993C 미국주문전송 | HTS_OpenAPI(운영)/IBKSConnector_test |
| `pibojggb` |  | 2 | N | Y | H | IB360002 주식종목명 Control, IB624155 | AXIS |
| `PIBOPBXO/piboPBxO` | 원장헤더 | 42 | Y | N | H | IB10301C 장외단주주문, IB104081 Untitled, IB104086 Untitled, IB121120 Untitled 외 38 | APPL/IB100700 - 주식복수계좌주문 |
| `PIBOPBXQ/PiboPBxQ/piboPBxQ/piboPBxq/piboPbxQ/pibopbxq` | 조회공통(pibopbxq) | 1211 | Y 1123/1211 | Y122 N27 N?2 ?18 | H | IB0000AY 임직원 매매한도 경�, IB0000B2 선물옵션 주문한도, IB100116 [주식]총예탁자산, IB100134 [주식]예수금현황 외 1207 | HTS_OpenAPI(운영)/IBKSConnector_test, HTS_OpenAPI(운영)/IBKSConnector, APPL/IB100700 - 주식복수계좌주문, APPL/IB300200 - 선물옵션클릭주문(운영) 외 31 |
| `pibopopu` |  | 4 | N | Y | H | IB0000C9, IB0000P0 이벤트팝업여부, IB999964 Untitled, IBAI0001 이벤트팝업여부 | AXIS |
| `pibopswd` |  | 20 | N | N1 N?2 ?1 | S | IB110400 주문체결내역, IB110430, IB110800 주문체결내역, IB110900 주문체결내역 외 16 | APPL/IB100300 - 주식클릭주문(운영), APPL/IB885200 - 주식클릭주문, ibks/sock_log, IBK_DRFN/ProjSrc |
| `PIBOSCHG/piboSchg/piboschg` | 원장헤더 | 2 | Y | Y2 N1 | H | IB650122 리츠 실시간체결, IB680125 주식실시간체결 | APPL/IB885200 - 주식클릭주문, HTS_OpenAPI(운영)/IBKSConnector, python |
| `PIBOSJGO/pibosjgo` | 원장헤더 1/40 | 40 | Y 39/40 | Y3 N7 N?3 ?2 | H | IB100133 주식 실시간 잔고, IB10013B 주식 실시간 잔고, IB1001F2 주식 실시간 잔고, IB1001FB 주식 실시간 잔고 외 36 | IBK_DRFN/ProjSrc, python, APPL/IB0000x2 - DDE엑셀시세연동, APPL/IB100400+-+주식스탑로스(운영) 외 9 |
| `PIBOSODR/piboSodr/pibosodr` | 원장헤더 | 23 | Y 22/23 | Y5 N4 N?1 ?2 | H | IB100599 주식주문 전송, IB100802 주식주문 전송, IB100807 일괄정정확인, IB100808 일괄취소확인 외 19 | HTS_OpenAPI(운영)/IBKSConnector_test, APPL/IB100600 - 주식복수종목주문, HTS_OpenAPI(운영)/IBKSConnector, python 외 3 |
| `pibostaf` |  | 1 | N | ? | H | IB0000AW 임직원사번 조회 | AXIS |
| `PIBOTUXQ/pibotuxq` | 원장헤더 | 1 | Y | N2 N?1 ?7 | H | IB880500 사이버수수료율 조회 | APPL/IB0000A2 - 계좌그룹편집, APPL/IB191000, APPL/IB202200[멀티쓰레딩], APPL/IB202700[서버최적화] 외 3 |
| `PIDOACCN/pidoaccn` |  | 1 | N | Y | H | IB931504 Untitled | APPL/IB0000A1(운영), APPL/IB0000A2 - 계좌그룹편집 |
| `PIDOLOGM/pidologm` |  | 1 | N | N2 N?2 ?1 | H | IB100520 (신)스탑로스실행내� | CONTROL/CX_STOPLOSS, APPL/IB100400+-+주식스탑로스(운영), APPL/IB300800+-+선물옵션스탑로스, H |
| `pidomemo` |  | 2 | N | Y1 N20 ?4 | H | IB209902 Untitled, IB209903 Untitled | CONTROL/cx_Symbol(운영), CONTROL/cx_log, APPL/IB202200[멀티쓰레딩], APPL/IB202700[서버최적화] 외 2 |
| `PIDOMYST/pidomyst` |  | 15 | N | N27 N?3 ?12 | HS | IB000130 관심, IB000157 관심, IB105043 관심, IB20003A 관심 외 11 | APPL/IBXXXX12, AXIS, CONTROL/CX_INTEREST(운영), CONTROL/CX_PORTFOLIO 외 16 |
| `pidouini` |  | 3 | N | N1 ?24 | H | IB498989 Untitled, IB905000 Untitled, IB952201 Untitled | AXIS, HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test, APPL/IB191000 외 2 |
| `PIHOFCHG/pihoFchg/pihofchg` | 원장헤더 | 48 | N | Y2 N4 | H | IB192310 실시간미체결, IB220031 실시간체결/잔고, IB220032 실시간미체결, IB220036 실시간체결 외 44 | APPL/IBXXXX00-선옵잔고(운영), APPL/IBXXXX01-운영, APPL/IBXXXX02, HTS_OpenAPI(운영)/IBKSConnector 외 2 |
| `pihorsdt` |  | 4 | N | N4 ?2 | H | IB202600 IBKS추천종목, IB202601 Untitled, IB202602 Untitled, IB202603 Untitled | APPL/IB191000, APPL/IB202200[멀티쓰레딩], APPL/IB202201+-+관심종목설정(운영), APPL/IB202202+-+관심종목설정 외 2 |
| `PIHOSCHG/pihoSchg/pihoschg` | 원장헤더 | 50 | Y 49/50 | Y3 N1 ?2 | H | IB100130 주식실시간체결, IB100132 주식실시간미체결, IB10013A 주식실시간미체결, IB100191 주식실시간미체결 외 46 | HTS_OpenAPI(운영)/IBKSConnector_test, APPL/IB100300 - 주식클릭주문(운영), APPL/IB100600 - 주식복수종목주문, APPL/IB871000 - 복수계좌체결내역 |
| `pino2901` |  | 1 | N | N1 ?1 | H | IB290100 주요 시장지표 | HTS_OpenAPI(운영)/IBKSConnector_test, python |
| `PMHOUPLD` |  | 1 | N | N1 ?2 | S | IB999988 Untitled | AXIS, CONTROL/cx_upload, TestDlg-b_TestDlg/TestDlg-b_TestDlg |
| `PMHOWURL/pmhowurl` |  | 3 | N | N | H | IB874400, IB951000 Untitled, IB95100A Untitled | CONTROL/CX_WEBEDGE, CONTROL/CX_NoticeWeb, CONTROL/CX_WebLink(운영), CONTROL/CX_WebLink(운영)_20250821 |
| `POOP0090/poop0090` |  | 47 | N | N1 ?1 | HS | IB00011B 종합화면_관심2, IB00013A 종합화면_관심1, IB00013B 종합화면_관심2, IB00013C 종합화면_관심3 외 43 | APPL/IB200300 - 손익평가, IBK_DRFN/ProjSrc |
| `poop0200` |  | 122 | N | ? | H | IB00013D 종목등락률, IB00013E 상하한가직전종목, IB00013F 상하한이탈종목, IB00013G 고가/저가근접종목 외 118 | APPL/TestDLL |
| `POOPPOOP/pooppoop` | 원장헤더 5/1027 | 1117 | Y 2/1117 | N65 N?5 ?27 | HS | IB000101 Untitled, IB000110 거래원정보, IB000111 현재가_체결, IB000113 주식종합_일간 외 1113 | HTS_OpenAPI(운영)/IBKSConnector_test, IBK_DRFN/ProjSrc, python, APPL/IB100700 - 주식복수계좌주문 외 46 |

## 4. 소스에서만 쓰는 TR

| TR | 원장 | 소스암호화 | 소스(프로젝트/폴더) | 예 |
|---|---|---|---|---|
| `AXISENCX` |  | ? | TestDlg-b_TestDlg/TestDlg-b_TestDlg | TestDlg-b_TestDlg/TestDlg-b_TestDlg/CSockDlg.cpp:291 |
| `AXLOGONC` |  | ? | ibks/Wizard, ibks/Wizard_test | ibks/Wizard/Guard.cpp:3227 |
| `AXLOGONE` |  | ? | ibks/Wizard | ibks/Wizard/Guard.cpp:3222 |
| `BO410101` |  | N? | APPL/IB410100 - 전략분석 | APPL/IB410100 - 전략분석/message.h:266 |
| `BO410102` |  | N? | APPL/IB410100 - 전략분석 | APPL/IB410100 - 전략분석/message.h:272 |
| `chbohold` |  | N? | CONTROL/ibk_chart_dll_20220831 | CONTROL/ibk_chart_dll_20220831/chart_dll/AxMCtrl/ConfigBar_TR.h:33 |
| `chbojrnk` |  | N?1 ?1 | CONTROL/ibk_chart_dll_20220831, H | CONTROL/ibk_chart_dll_20220831/chart_dll/AxMCtrl/ConfigBar_TR.h:14 |
| `chbospcl` |  | N? | CONTROL/ibk_chart_dll_20220831 | CONTROL/ibk_chart_dll_20220831/chart_dll/AxMCtrl/ConfigBar_TR.h:74 |
| `chhoinqu` |  | ? | CONTROL/ibk_chart_dll_20220831 | CONTROL/ibk_chart_dll_20220831/chart_dll/AxMCtrl/ConfigBar_TR.h:54 |
| `chhomyst` |  | ? | H | H/back_interSt.h:85 |
| `GOOPHOOP` |  | N?1 ?3 | IBK_DRFN/ProjSrc, CONTROL/ibk_chart_dll_20220831, HTS_OpenAPI(운영)/IBKSConnector_test | CONTROL/ibk_chart_dll_20220831/h/axisgenv.h:34 |
| `ho270102` |  | N | APPL/IB0000x2 - DDE엑셀시세연동 | APPL/IB0000x2 - DDE엑셀시세연동/MapWnd.cpp:3038 |
| `pibf2101` |  | N3 ?1 | APPL/IB202200[멀티쓰레딩], APPL/IB202700[서버최적화], APPL/IB210100+-+시세변동판, CONTROL/CX_INTEREST(운영) | APPL/IB202200[멀티쓰레딩]/sharemsg.h:1326 |
| `PIBF4203` |  | N | APPL/IB420300 | APPL/IB420300/MapWnd.cpp:18 |
| `PIBFACLS` |  | N | DLL/sm | DLL/sm/AcntDialogBar.cpp:1168 |
| `pibfenca` |  | ? | AXIS | AXIS/MainFrm.cpp:7857 |
| `pibfjinf` |  | ? | AXIS | AXIS/MainFrm.cpp:31256 |
| `pibfstup` |  | ? | AXIS | AXIS/MainFrm.cpp:29035 |
| `pibfwglb` |  | N | ibks/dll | ibks/dll/glb/glbDlg.cpp:242 |
| `PIBO1003/pibo1003` |  | N?2 ?2 | APPL/IB100300 - 주식클릭주문(운영), APPL/IB885200 - 주식클릭주문, HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test | APPL/IB100300 - 주식클릭주문(운영)/UserDefine.h:113 |
| `PIBO1011` |  | N | CONTROL/cx_depth(운영) | CONTROL/cx_depth(운영)/depth.cpp:9992 |
| `pibo1920` |  | N | APPL/IB192000, APPL/IB192000_20230831 | APPL/IB192000/MainWnd.cpp:1287 |
| `pibo2101` |  | N? | APPL/IB191000 | APPL/IB191000/sharemsg.h:908 |
| `PIBO3002/pibo3002` |  | ? | APPL/IB192100 선물옵션클릭주문특화, APPL/IB300200 - 선물옵션클릭주문(운영), APPL/IB300600(운영), APPL/IB300700 - 선물옵션복수계좌클릭주문(운영), APPL/IB301000 - 주식선물클릭주문(운영), HTS_OpenAPI(운영)/IBKSConnector 외 1 | APPL/IB192100 선물옵션클릭주문특화/MapWnd.cpp:737 |
| `PIBO3006` |  | ? | APPL/IB300600(운영) | APPL/IB300600(운영)/ModCanWnd.cpp:317 |
| `PIBO3101` |  | N | CONTROL/Cx_NotifyEx | CONTROL/Cx_NotifyEx/controlWnd.cpp:434 |
| `PIBO4015` |  | N | APPL/IB401500 - 옵션월물별시세 | APPL/IB401500 - 옵션월물별시세/MapWnd.cpp:975 |
| `pibo401B/pibo401b` |  | N | APPL/IB401300(운영) | APPL/IB401300(운영)/MapWnd.cpp:1229 |
| `PIBO4101` |  | N? | APPL/IB410100 - 전략분석 | APPL/IB410100 - 전략분석/message.h:190 |
| `pibo5101` |  | ? | HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test | HTS_OpenAPI(운영)/IBKSConnector/IBKSConnectorCtl.cpp:1775 |
| `pibo5102` |  | ? | HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test | HTS_OpenAPI(운영)/IBKSConnector/IBKSConnectorCtl.cpp:1799 |
| `pibo5103` |  | ? | HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test | HTS_OpenAPI(운영)/IBKSConnector/IBKSConnectorCtl.cpp:1823 |
| `pibo5104` |  | ? | HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test | HTS_OpenAPI(운영)/IBKSConnector/IBKSConnectorCtl.cpp:1842 |
| `piboac10` |  | ? | TestDlg-b_TestDlg/TestDlg-b_TestDlg | TestDlg-b_TestDlg/TestDlg-b_TestDlg/CSockDlg.cpp:108 |
| `piboatca` |  | N | CONTROL/CX_SimpleAuth | CONTROL/CX_SimpleAuth/MainWnd.cpp:292 |
| `PIBOFCAN` |  | ? | APPL/IB300200 - 선물옵션클릭주문(운영) | APPL/IB300200 - 선물옵션클릭주문(운영)/MapWnd.cpp:1902 |
| `PIBOFCHG` |  | Y6 N1 ?1 | APPL/IB300600(운영), APPL/IB192100 선물옵션클릭주문특화, APPL/IB300200 - 선물옵션클릭주문(운영), APPL/IB300700 - 선물옵션복수계좌클릭주문(운영), APPL/IB300900-(상품선물클릭주문)(운영), APPL/IB301000 - 주식선물클릭주문(운영) 외 1 | APPL/IB192100 선물옵션클릭주문특화/MapWnd.cpp:988 |
| `PIBOJRNK` |  | N | CONTROL/cx_Category | CONTROL/cx_Category/ControlWnd.cpp:859 |
| `pibonews` |  | N | APPL/IB771100 - 시황리서치, APPL/IB877000 - 시장부입력(운영) | APPL/IB771100 - 시황리서치/MapDlg.cpp:2356 |
| `PIBOSISE` |  | ? | AXIS | AXIS/MainFrm.cpp:18083 |
| `PIBOSJG2/pibosjg2` |  | Y2 N3 ?1 | CONTROL/CX_INTEREST(운영), APPL/IB202200[멀티쓰레딩], APPL/IB202700[서버최적화], APPL/IBXXXX01-운영, HTS_OpenAPI(운영)/IBKSConnector_test | APPL/IB202200[멀티쓰레딩]/treewnd.cpp:4287 |
| `PIBOTICK` |  | ? | AXIS | AXIS/MainFrm.cpp:18056 |
| `pibotran` |  | ? | AXIS, HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test | AXIS/MainFrm.cpp:28271 |
| `pibowglb` |  | N | DLL/glb | DLL/glb/glbDlg.cpp:259 |
| `PIDOJID2` |  | N | CONTROL/CX_MARKETMAP(운영) | CONTROL/CX_MARKETMAP(운영)/MainWnd.cpp:1004 |
| `pidomyfd` |  | N | APPL/IB611000 - 관심펀드 | APPL/IB611000 - 관심펀드/Dlg.cpp:1823 |
| `PIDOSETA/PIDOSETa/pidoseta` |  | Y2 N2 ?5 | APPL/IB0000A1(운영), APPL/IB191000, APPL/IB202200[멀티쓰레딩], APPL/IB202700[서버최적화], APPL/IB871000 - 복수계좌체결내역, CONTROL/CX_Account(운영) 외 3 | APPL/IB0000A1(운영)/MapForm.cpp:1540 |
| `pidosihw` |  | N | APPL/IB877000 - 시장부입력(운영) | APPL/IB877000 - 시장부입력(운영)/SiHwang.cpp:590 |
| `pidosyst` |  | N | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:75 |
| `pidotuja` |  | N | APPL/IB877000 - 시장부입력(운영) | APPL/IB877000 - 시장부입력(운영)/Tujaja.cpp:683 |
| `PIHO3002` |  | ? | APPL/IB300900-(상품선물클릭주문)(운영) | APPL/IB300900-(상품선물클릭주문)(운영)/MapWnd.cpp:712 |
| `piho7711` |  | N | APPL/IB771000+-+종합시황(운영), APPL/IB771100 - 시황리서치 | APPL/IB771000+-+종합시황(운영)/MapDlg.cpp:3961 |
| `PIHOAGLS` |  | N | DLL/sm | DLL/sm/AcntDialogBar.cpp:1134 |
| `pihocust` |  | ? | HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test | HTS_OpenAPI(운영)/IBKSConnector/IBKSConnectorCtl.cpp:3962 |
| `pihoerpt` |  | ? | AXIS | AXIS/MainFrm.cpp:18812 |
| `pihoifns` |  | N | CONTROL/cx_News | CONTROL/cx_News/ControlWnd.cpp:279 |
| `pihoitgy` |  | ? | AXIS, HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test | AXIS/MainFrm.cpp:29096 |
| `pihomyfd` |  | N | APPL/IB611000 - 관심펀드 | APPL/IB611000 - 관심펀드/Dlg.cpp:338 |
| `pihomyst` |  | N3 ?2 | APPL/IB191000, APPL/IB202200[멀티쓰레딩], APPL/IB202700[서버최적화], APPL/IBXXXX08 - 시세포착설정, CONTROL/CX_INTEREST(운영) | APPL/IB191000/sharemsg.h:590 |
| `pihoscrn` |  | N | APPL/IB210200+-+마켓레이더 | APPL/IB210200+-+마켓레이더/misc.h:103 |
| `piioaccn` |  | ? | APPL/IB191000, CONTROL/CX_INTEREST(운영) | APPL/IB191000/treewnd.cpp:2441 |
| `PIIOSETA` |  | ? | APPL/IB191000, CONTROL/CX_INTEREST(운영), ibks/h | APPL/IB191000/treewnd.cpp:2270 |
| `pijs0110` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:51 |
| `pijs0111` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:50 |
| `pijs0112` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:49 |
| `pijs0361` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:61 |
| `pijs0362` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:62 |
| `pijs0366` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:60 |
| `pijs0368` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:59 |
| `pijs0370` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:52 |
| `pijs0371` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:54 |
| `pijs0380` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:53 |
| `pijs0400` |  | ? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:56 |
| `pijs0410` |  | ? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:55 |
| `pijs0420` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:63 |
| `pijs0430` |  | ? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:58 |
| `pijs0500` |  | N? | IBK_DRFN/ProjSrc | IBK_DRFN/ProjSrc/SrcDrfn/Chart/COMMONTR/TRDefine.h:64 |
| `pino2301` |  | N | APPL/IB230100+-+장중종목거래원별거래동향(090327) | APPL/IB230100+-+장중종목거래원별거래동향(090327)/misc.h:183 |
| `pnewsrch` |  | N | APPL/IB771000+-+종합시황(운영), APPL/IB771100 - 시황리서치, APPL/IB877000 - 시장부입력(운영), APPL/IBNEWSXX(운영) | APPL/IB771000+-+종합시황(운영)/MapDlg.cpp:3521 |

## 5. 맵에서만 쓰는 TR

| TR | 원장 | 맵수 | 맵암호화 | 방식 | 맵(예) |
|---|---|---|---|---|---|
| `bf19090g` |  | 1 | N | H | IB19090G 지수종합 |
| `bf610112` |  | 1 | N | H | IB610112 수익증권 전종목시세 |
| `bf772001` |  | 1 | N | H | IB772001 시황_해외차트 |
| `bf772005` |  | 1 | N | H | IB772005 시황_국내금리차트 |
| `bf781110` |  | 1 | N | H | IB781110 세계대표지수 |
| `bf781111` |  | 1 | N | H | IB781111 업종지수 |
| `bf781112` |  | 1 | N | H | IB781112 [781112]순위별 |
| `bf781113` |  | 1 | N | H | IB781113 [150113]지수선물 |
| `bf781120` |  | 1 | N | H | IB781120 세계대표지수 |
| `bf781121` |  | 4 | N | H | IB781121 [740021]일별시세, IB875440 [740021]일별시세, IB875496 [740021]일별시세, IB875740 [740021]일별시세 |
| `bf781123` |  | 1 | N | H | IB781123 [150123]편입종목 |
| `bf781130` |  | 1 | N | H | IB781130 지수정보 |
| `bf781131` |  | 1 | N | H | IB781131 [150131]기간등락률 |
| `bf781132` |  | 1 | N | H | IB781132 년말지수 |
| `bf781140` |  | 1 | N | H | IB781140 분봉 |
| `bf781141` |  | 3 | N | H | IB780302 일봉, IB781141 일봉, IB781142 일봉 |
| `bf781501` |  | 1 | N | H | IB781501 Untitled |
| `bf782110` |  | 1 | N | H | IB782110 국가별 해외주식 |
| `bf782111` |  | 1 | N | H | IB782111 업종별 해외주식 |
| `bf782112` |  | 1 | N | H | IB782112 순위별 해외주식 |
| `bf782113` |  | 1 | N | H | IB782113 해외DR |
| `bf782121` |  | 1 | N | H | IB782121 [782121]일별시세 |
| `bf782123` |  | 1 | N | H | IB782123 [150123]편입종목 |
| `bf782130` |  | 1 | N | H | IB782130 현재가 |
| `bf782140` |  | 1 | N | H | IB782140 분봉 |
| `bf783110` |  | 1 | N | H | IB783110 상품별 해외선물 |
| `bf783111` |  | 1 | N | H | IB783111 거래소별 해외선물 |
| `bf783120` |  | 1 | N | H | IB783121 비교지수차트 |
| `bf783121` |  | 6 | N | H | IB783120 선물차트, IB784141 기간별 금리차트, IB784320 미국 국채수익률 차�, IB784321 일본 국채수익률 차� 외 2 |
| `bf783130` |  | 1 | N | H | IB785330 반도체가격 일별차트 |
| `bf783310` |  | 2 | N | H | IB783310 미국증시, IB876141 미국증시 |
| `bf783330` |  | 1 | N | H | IB783330 미국 지수별 일자 |
| `bf783350` |  | 1 | N | H | IB783350 미국 지수별 차트 |
| `bf784110` |  | 1 | N | H | IB784110 미국 주요기준금리 |
| `bf784120` |  | 1 | N | H | IB784120 주요LIBOR금리 |
| `bf784130` |  | 1 | N | H | IB784130 주요 국채수익률 |
| `bf784140` |  | 3 | N | H | IB784140 기간별 금리, IB784410 금리추이, IB784520 미국 금리추이 |
| `bf784141` |  | 1 | N | H | IB784510 국내금리추이 |
| `bf784210` |  | 1 | N | H | IB784210 주요통화별LIBOR금� |
| `bf784310` |  | 4 | N | H | IB784310 미국 국채수익률, IB784311 일본 국채수익률, IB784312 독일 국채수익률, IB784313 영국 국채수익률 |
| `bf784520` |  | 2 | N | H | IB784530 금리추이 차트, IB784531 미국금리추이 차트 |
| `bf785110` |  | 1 | N | H | IB785110 환율추이 |
| `bf785120` |  | 2 | N | H | IB785130 환율추이 차트, IB785231 주가추이차트 |
| `bf785210` |  | 1 | N | H | IB785210 환율추이 |
| `bf785220` |  | 1 | N | H | IB785220 주가추이 |
| `bf785310` |  | 1 | N | H | IB785310 현물가격 |
| `bf785320` |  | 1 | N | H | IB785320 반도체기업주가 |
| `bf785321` |  | 1 | N | H | IB785321 관련업종지수 |
| `BG013201` |  | 1 | N | H | IB230301 [230301]거래원업체 |
| `bg19090e` |  | 1 | N | H | IB19090E 주식, 지수 1분 차트 |
| `bg19091a` |  | 1 | N | H | IB19091A 거래소_코스닥 |
| `bg200058` |  | 2 | N | H | IB200058 거래소_코스닥, IB2000YG 거래소_코스닥 |
| `bg200059` |  | 2 | N | H | IB200059 선물_옵션, IB2000YH 선물_옵션 |
| `bg20005a` |  | 2 | N | H | IB20002S 거래소_코스닥, IB2000WB 거래소_코스닥 |
| `bg20005b` |  | 3 | N | H | IB20002T 선물_옵션, IB2000WC 선물_옵션, IB360242 선물_옵션 |
| `bg20005d` |  | 2 | N | H | IB20005D 가격흐름 차트, IB201412 [20005D]가격흐름차� |
| `bg20005e` |  | 2 | N | H | IB20005E 가격흐름 차트, IB201415 [20005E]가격흐름차� |
| `bg200105` |  | 3 | N | H | IB200017 매물, IB200105 현재가_매물, IB201416 현재가_매물 |
| `bg200431` |  | 1 | N | H | IB200431 틱차트 |
| `bg200614` |  | 4 | N | H | IB200614 틱차트, IB2006T5 현재가_일차트, IB2007T3 틱차트, IB201401 틱차트 |
| `bg200615` |  | 1 | N | H | IB200615 분차트 |
| `bg200616` |  | 1 | N | H | IB200616 일차트 |
| `bg200721` |  | 2 | N | H | IB200721 틱차트, IB20072A 틱차트 |
| `bg200920` |  | 3 | N | H | IB200108 현재가_추이, IB200920 일별가격흐름 차트, IB2009T2 일별가격흐름 차트 |
| `bg201020` |  | 2 | N | H | IB10103B 가격대별 매매비중, IB201020 가격대별 매매비중 |
| `bg201121` |  | 6 | N | H | IB10102I 일자별시세 차트, IB201112 일자별시세 차트, IB201122 일자별시세 차트, IB201132 일자별시세 차트 외 2 |
| `bg202421` |  | 5 | N | H | IB202421 종목별기관차트, IB2024T3 종목별기관차트, IB290921 Untitled, IB2909T3 [290921]종목별기관� 외 1 |
| `bg221105` |  | 2 | N | H | IB221105 틱차트, IB500021 틱차트 |
| `bg230204` |  | 2 | N | H | IB230204 실거래원동향_차트, IB2302T2 실거래원동향_차트 |
| `bg230205` |  | 2 | N | H | IB230205 실거래원동향_차트, IB2302T4 실거래원동향_차트 |
| `bg230315` |  | 3 | N | H | IB230317 시간차트_입체분석, IB230327 시간차트_입체분석, IB2303T8 시간차트_입체분석 |
| `bg230316` |  | 2 | N | H | IB230318 일별차트_입체분석, IB230328 일별차트_입체분석 |
| `bg230399` |  | 1 | N | H | IB230399 Untitled |
| `bg250121` |  | 1 | N | H | IB250121 일봉차트 |
| `bg281341` |  | 4 | N | H | IB10504A Untitled, IB105060 Untitled, IB281010 Untitled, IB281341 Untitled |
| `bg281342` |  | 3 | N | H | IB10504B 분차트, IB281020 분차트, IB281342 분차트 |
| `bg290001` |  | 4 | N | H | IB290023 Untitled, IB291023 Untitled, IB292124 Untitled, IB292126 Untitled |
| `bg290002` |  | 5 | N | H | IB290024 투자주체별, IB290033 Untitled, IB291024 투자주체별, IB292125 투자주체별 외 1 |
| `bg290201` |  | 1 | N | H | IB290201 증시주변자금차트 |
| `bg290402` |  | 2 | N | H | IB101647 [101647], IB290402 [141202] |
| `bg290702` |  | 2 | N | H | IB101662 [IB101662], IB290702 [141502] |
| `bg290862` |  | 2 | N | H | IB290862 [290862], IB2908T2 [144620] |
| `bg291821` |  | 1 | N | H | IB291821 Untitled |
| `bg291822` |  | 1 | N | H | IB291822 Untitled |
| `bg295201` |  | 3 | N | H | IB22002P Untitled, IB22002Y Untitled, IB295224 Untitled |
| `bg295310` |  | 3 | N | H | IB295321 프로그램매매일별차�, IB295322 프로그램매매일별차�, IB295323 프로그램매매일별차� |
| `bg295311` |  | 1 | N | H | IB295324 프로그램매매일별차� |
| `bg295721` |  | 2 | N | H | IB295721 차익 차트, IB2957T3 차익 차트 |
| `bg295801` |  | 1 | N | H | IB295841 Untitled |
| `bg298321` |  | 2 | N | H | IB298321 KOSPI예상+장중지수, IB2983T4 KOSPI예상+장중지수 |
| `bg33004g` |  | 1 | N | H | IB33004G 매물분포-차트 |
| `bg33004h` |  | 1 | N | H | IB33004H 체결분포-차트 |
| `bg400130` |  | 2 | N | H | IB400130 비교차트_상세, IB4001T2 비교차트_상세 |
| `bg410410` |  | 2 | N | H | IB410410 베이시스비교차트, IB410420 베이시스비교차트 |
| `bg420110` |  | 1 | N | H | IB420110 KP200차트 |
| `bg420130` |  | 1 | N | H | IB420130 KP200차트 |
| `bg420201` |  | 1 | N | H | IB420201 틱차트 |
| `bg420202` |  | 1 | N | H | IB420202 분챠트 |
| `bg425001` |  | 2 | N | H | IB230024 주식선물_비교차트, IB425030 주식선물_비교차트 |
| `bg430203` |  | 3 | N | H | IB291501 투자자별 차트, IB430203 투자자별 시간대별 �, IB4302T3 투자자별 시간대별 |
| `bg430404` |  | 4 | N | H | IB430441, IB430442, IB430443, IB430444 |
| `bg441420` |  | 1 | N | H | IB441420 Untitled |
| `bg441430` |  | 2 | N | H | IB441431 Untitled, IB441432 Untitled |
| `bg453731` |  | 1 | N | H | IB453731 스프레드 종목 |
| `bg453732` |  | 1 | N | H | IB453732 스프레드 종목 |
| `bg631130` |  | 3 | N | H | IB631130 분봉, IB670175 분봉, IB671120 분봉 |
| `bg740101` |  | 2 | N | H | IB740110 Untitled, IB740120 Untitled |
| `bg740102` |  | 4 | N | H | IB740130 Untitled, IB740140 Untitled, IB740150 Untitled, IB740160 Untitled |
| `bg740103` |  | 1 | N | H | IB740170 Untitled |
| `bg740104` |  | 2 | N | H | IB740180 Untitled, IB740190 Untitled |
| `bg772002` |  | 1 | N | H | IB772002 시황_업종차트 |
| `bg772003` |  | 1 | N | H | IB772003 시황_종목차트 |
| `bg783360` |  | 2 | N | H | IB781610 한국 지수별 차트, IB783360 한국 지수별 차트 |
| `bg785121` |  | 1 | N | H | IB785131 주가추이 차트 |
| `bo190911` |  | 3 | N | H | IB190911 주가상승율순위, IB190914 주가상승율순위, IB190915 주가상승율순위 |
| `bo200014` |  | 10 | N | H | IB000137 일자별 외국인/기관, IB200014 일자별 외국인/기관, IB20002D 일자별 외국인/기관, IB2000W3 일자별 외국인/기관 외 6 |
| `bo200019` |  | 1 | N | H | IB200019 종목별거래원매매추� |
| `bo20001a` |  | 1 | N | H | IB291300 일자별 외국인/기관 |
| `bo200051` |  | 5 | N | H | IB20002C 지수종합, IB200051 지수종합, IB2000W2 지수종합, IB2000Y2 지수종합 외 1 |
| `bo200055` |  | 3 | N | H | IB200029 Untitled, IB200056 Untitled, IB2000WE Untitled |
| `bo200092` |  | 1 | N | H | IB200092 Untitled |
| `bo20010a` |  | 17 | N | H | IB100121 현재가_뉴스, IB100240 현재가_뉴스, IB101013 현재가_뉴스, IB105040 뉴스/시황/공시 외 13 |
| `bo200115` |  | 3 | N | H | IB101015 현재가_예상체결, IB200115 현재가_예상체결, IB610125 현재가_예상체결 |
| `bo200411` |  | 4 | N | H | IB000102 현재가_상세3, IB000103 현재가_상세3, IB200411 현재가_상세3, IB2004T2 현재가_상세3 |
| `bo200436` |  | 1 | N | H | IB200436 프로그램매매시간대� |
| `bo200437` |  | 7 | N | H | IB2000XJ 현재가_투자, IB200114 현재가_투자, IB200437 현재가_투자, IB200540 현재가_투자 외 3 |
| `bo201010` |  | 2 | N | H | IB10103A 투자자시간대, IB201010 투자자시간대 |
| `bo203910` |  | 1 | N | H | IB203910 종목별 일자 |
| `bo204500` |  | 1 | N | H | IB204500 업종별 종목 |
| `bo210803` |  | 1 | N | H | IB210803 지수RTS |
| `bo221102` |  | 1 | N | H | IB221102 일별주가 |
| `bo230036` |  | 2 | N | H | IB230036 일괄청산확인, IB30013A 일괄청산확인 |
| `bo230202` |  | 2 | N | H | IB230202 실거래원동향_일별, IB2302T3 실거래원동향_일별 |
| `bo230203` |  | 2 | N | H | IB230201 실거래원동향_시간, IB2302T1 실거래원동향_시간 |
| `bo230315` |  | 2 | N | H | IB230315 회원매매입체분석, IB2303T6 회원매매입체분석 |
| `bo230316` |  | 1 | N | H | IB230316 회원매매입체분석 |
| `bo250500` |  | 4 | N | H | IB250510 cfd거래현황sub0, IB250511 cfd거래현황sub1, IB250512 cfd거래현황sub2, IB250513 cfd거래현황sub3 |
| `bo270101` |  | 1 | N | H | IB270101 테마별 종목조회 설� |
| `bo270201` |  | 8 | N | H | IB20001D 종목별 테마조회, IB20001U 종목별 테마조회, IB2000XC 종목별 테마조회, IB2000YI 종목별 테마조회 외 4 |
| `bo280122` |  | 1 | N | H | IB280122 기초자산 |
| `bo280595` |  | 1 | N | H | IB280502 ELW기초 |
| `bo280802` |  | 1 | N | H | IB280802 현재자산가치계산 |
| `bo282111` |  | 1 | N | H | IB282111 ETN 수익구조 내용 |
| `bo290001` |  | 2 | N | H | IB290031 Untitled, IB290032 Untitled |
| `bo290110` |  | 1 | N | H | IB290110 투자자 |
| `bo290201` |  | 1 | N | H | IB290203 [2902] 증시주변자금 |
| `bo290401` |  | 3 | N | H | IB101646 전체업종지수(텍스트, IB290401 전체업종지수(텍스트, IB330025 전체업종지수 |
| `bo290701` |  | 2 | N | H | IB101661 업종별거래비(텍스트, IB290701 업종별거래비(텍스트 |
| `bo290810` |  | 8 | N | H | IB290837 290837, IB290838 [290838], IB290875 [291510], IB290876 [291510] 외 4 |
| `bo291502` |  | 1 | N | H | IB291502 시간대별 |
| `bo291702` |  | 3 | N | H | IB101633 업종투자자, IB291210 업종투자자, IB291710 업종투자자 |
| `bo291801` |  | 1 | N | H | IB2918T1 144810 |
| `bo291810` |  | 5 | N | H | IB101636 Untitled, IB101637 Untitled, IB291810 Untitled, IB291820 Untitled 외 1 |
| `bo292510` |  | 1 | N | H | IB292510 투자자별 시간대별 |
| `bo292511` |  | 1 | N | H | IB292511 투자주체별순매수추� |
| `bo292520` |  | 1 | N | H | IB292520 투자자별 시간대별 |
| `bo295801` |  | 2 | N | H | IB295820 프로그램매매일자별, IB295840 프로그램 매매현황 |
| `bo298320` |  | 2 | N | H | IB298320 예상체결가 예상지수, IB2983T2 예상체결가 예상지수 |
| `bo314901` |  | 2 | N | H | IB314951 Untitled, IB316151 Untitled |
| `bo315103` |  | 1 | N | H | IB410203 [410203]기간조회 |
| `bo3161f0` |  | 1 | N | H | IB3161F0 Untitled |
| `bo330021` |  | 1 | N | H | IB330021 투자자전체 |
| `bo330045` |  | 1 | N | H | IB330045 매물분포 |
| `bo330046` |  | 1 | N | H | IB330046 체결분포 |
| `bo400290` |  | 1 | N | H | IB400290 [400290] 월물별 |
| `bo410201` |  | 1 | N | H | IB410201 [410201] ALL 콜옵션 |
| `bo420140` |  | 1 | N | H | IB420140 KOSPI200 2초지수 |
| `bo420210` |  | 1 | N | H | IB420200 [4202] 변동비중 TOP |
| `bo425301` |  | 2 | N | H | IB425301 Untitled, IB425301_ |
| `bo425401` |  | 1 | N | H | IB425401 Untitled |
| `bo430110` |  | 1 | N | H | IB430103 투자자옵션) |
| `bo430401` |  | 1 | N | H | IB430401 |
| `bo430520` |  | 2 | N | H | IB291401 [4305]종목비교-선물, IB430520 [4305]종목비교-선물 |
| `bo440001` |  | 1 | N | H | IB440001 [291510] |
| `bo440099` |  | 1 | N | H | IB440099 [4400] |
| `bo440202` |  | 1 | N | H | IB440202 [440202] 선물 |
| `bo441701` |  | 1 | N | H | IB441701 Untitled |
| `bo441810` |  | 1 | N | H | IB441810 Untitled |
| `bo441820` |  | 1 | N | H | IB441820 Untitled |
| `bo449900` |  | 4 | N | H | IB3161F3 3161f3, IB449900 [4499], IB449901 [4499], IB449902 [4499] |
| `bo450210` |  | 1 | N | H | IB450203 투자자옵션) |
| `bo453710` |  | 1 | N | H | IB453710 스프레드 종목 |
| `bo453720` |  | 4 | N | H | IB3161D1 스프레드 종목, IB3161D4 스프레드 종목, IB3161D5 스프레드 종목, IB453720 스프레드 종목 |
| `bo454010` |  | 1 | N | H | IB454010 Untitled |
| `bo500012` |  | 2 | N | H | IB190182 시간외단일가_일별, IB500012 시간외단일가_일별 |
| `bo611910` |  | 1 | N | H | IB611910 채권분류 |
| `bo611920` |  | 2 | N | H | IB611920 발행조건, IB630185 발행조건 |
| `bo611930` |  | 1 | N | H | IB611931 이자관련 |
| `bo611940` |  | 1 | N | H | IB611932 관련기관 |
| `bo611950` |  | 1 | N | H | IB611940 주식관련사채 상세 |
| `bo611960` |  | 1 | N | H | IB611951 변동금리형(금리연동 |
| `bo611970` |  | 1 | N | H | IB611952 상환방법 |
| `bo611980` |  | 1 | N | H | IB611960 옵션상세 |
| `bo611990` |  | 1 | N | H | IB611970 ELS/DLS채권 상세 |
| `bo630110` |  | 5 | N | H | IB630102 채권시세, IB630160 채권시세, IB650061 채권시세, IB650160 채권시세 외 1 |
| `bo631110` |  | 5 | N | H | IB631101 장내채권현재가 추이, IB631110 장내채권현재가 추이, IB650172 장내채권현재가 추이, IB670173 장내채권현재가 추이 외 1 |
| `bo631120` |  | 4 | N | H | IB630170 채권 호가, IB631120 채권 호가, IB670171 채권 호가, IB671130 채권 호가 |
| `bo631140` |  | 4 | N | H | IB631140 장내채권 체결, IB650173 장내채권 시간별 체�, IB670172 장내채권 체결, IB671140 장내채권 체결 |
| `bo640200` |  | 1 | N | H | IB640200 장외채권발행정보 |
| `bo641101` |  | 1 | N | H | IB641101 장외채권종목검색 |
| `bo641199` |  | 1 | N | H | IB641199 채권종목검색 |
| `bo647080` |  | 1 | N | H | IB611980 옵션상세 |
| `bo647090` |  | 1 | N | H | IB611990 ELS/DLS채권 상세 |
| `bo650110` |  | 1 | N | H | IB650171 채권 호가 |
| `bo650600` |  | 1 | N | H | IB650600 장외채권발행정보 |
| `bo660110` |  | 1 | N | H | IB660110 채권 호가 |
| `bo660111` |  | 1 | N | H | IB660111 소매채권 시간별 체� |
| `bo660112` |  | 1 | N | H | IB660112 [6601] 소매채권 일� |
| `bo660120` |  | 1 | N | H | IB660120 소매채권현재가 추이 |
| `bo783211` |  | 1 | N | H | IB783211 거래소별 해외선물 |
| `bo783320` |  | 1 | N | H | IB783320 한국증시 |
| `bo783340` |  | 1 | N | H | IB783340 한국 지수별 일자 |
| `bo880210` |  | 1 | N | H | IB880210 장외채권발행정보 |
| `ho270302` |  | 1 | N | H | IB270302 테마상세조회 |
| `ho280623` |  | 1 | N | H | IB280623 ELW시간별차트 |
| `ho280624` |  | 1 | N | H | IB280624 ELW일별투자지표차트 |
| `ho77300a` |  | 1 | N | H | IB773010 종목리서치내용 |
| `ng000133` |  | 1 | N | H | IB00013V 거래소_코스닥 |
| `ng200058` |  | 2 | N | H | IB200058 거래소_코스닥, IB2000YG 거래소_코스닥 |
| `ng20005a` |  | 2 | N | H | IB2000WB 거래소_코스닥, IB360241 거래소_코스닥 |
| `ng20005b` |  | 1 | N | H | IB2000WC 선물_옵션 |
| `ng200105` |  | 6 | N | H | IB000145 현재가_매물, IB101057 현재가_매물, IB200017 매물, IB200105 현재가_매물 외 2 |
| `ng200614` |  | 6 | N | H | IB200614 틱차트, IB2006T6 틱차트, IB2007T3 틱차트, IB201401 틱차트 외 2 |
| `ng200721` |  | 4 | N | H | IB10102A 틱차트, IB200721 틱차트, IB20072A 틱차트, IB999985 틱차트 |
| `ng200920` |  | 5 | N | H | IB00015A 일별가격흐름 차트, IB101027 일별가격흐름 차트, IB200108 현재가_추이, IB200920 일별가격흐름 차트 외 1 |
| `ng201020` |  | 1 | N | H | IB201020 가격대별 매매비중 |
| `ng201121` |  | 3 | N | H | IB201112 일자별시세 차트, IB201122 일자별시세 차트, IB201132 일자별시세 차트 |
| `ng202421` |  | 5 | N | H | IB10103E 종목별기관차트, IB202421 종목별기관차트, IB2024T3 종목별기관차트, IB290921 Untitled 외 1 |
| `ng230204` |  | 2 | N | H | IB230204 실거래원동향_차트, IB2302T2 실거래원동향_차트 |
| `ng230205` |  | 2 | N | H | IB230205 실거래원동향_차트, IB2302T4 실거래원동향_차트 |
| `ng230315` |  | 1 | N | H | IB2303T8 시간차트_입체분석 |
| `ng250121` |  | 1 | N | H | IB250121 일봉차트 |
| `ng290001` |  | 1 | N | H | IB292124 Untitled |
| `ng290002` |  | 1 | N | H | IB292125 투자주체별 |
| `ng291821` |  | 1 | N | H | IB291821 Untitled |
| `ng291822` |  | 1 | N | H | IB291822 Untitled |
| `ng295201` |  | 1 | N | H | IB295224 Untitled |
| `ng295310` |  | 3 | N | H | IB295321 프로그램매매일별차�, IB295322 프로그램매매일별차�, IB295323 프로그램매매일별차� |
| `ng295311` |  | 1 | N | H | IB295324 프로그램매매일별차� |
| `ng295801` |  | 1 | N | H | IB295841 Untitled |
| `ng430301` |  | 1 | N | H | IB430301 [430301]투자자별 종 |
| `no000133` |  | 1 | N | H | IB00013U 수량 |
| `no200019` |  | 2 | N | H | IB200019 종목별거래원매매추�, IB300019 종목별거래원매매추� |
| `no200115` |  | 1 | N | H | IB200115 현재가_예상체결 |
| `no200411` |  | 1 | N | H | IB200411 현재가_상세3 |
| `no200437` |  | 15 | N | H | IB000112 현재가_투자, IB000142 현재가_투자, IB100242 현재가_투자, IB101014 현재가_투자 외 11 |
| `no200522` |  | 13 | N | H | IB00011A 현재가_거래원_전일, IB00014A 현재가_거래원_전일, IB20001C 거래원_전일, IB200026 현재가_거래원_전일 외 9 |
| `no201010` |  | 1 | N | H | IB201010 투자자시간대 |
| `no230202` |  | 2 | N | H | IB230202 실거래원동향_일별, IB2302T3 실거래원동향_일별 |
| `no230203` |  | 2 | N | H | IB230201 실거래원동향_시간, IB2302T1 실거래원동향_시간 |
| `no230315` |  | 2 | N | H | IB230315 회원매매입체분석, IB2303T6 회원매매입체분석 |
| `no230316` |  | 1 | N | H | IB230316 회원매매입체분석 |
| `no270201` |  | 11 | N | H | IB101059 종목별 테마조회, IB20001D 종목별 테마조회, IB20001U 종목별 테마조회, IB2000XC 종목별 테마조회 외 7 |
| `no27020a` |  | 1 | N | H | IB00015B 종목별 섹터조회 |
| `no290110` |  | 1 | N | H | IB290110 투자자 |
| `no290810` |  | 8 | N | H | IB290837 290837, IB290838 [290838], IB290875 [291510], IB290876 [291510] 외 4 |
| `no291702` |  | 1 | N | H | IB291710 업종투자자 |
| `no291810` |  | 3 | N | H | IB291810 Untitled, IB291820 Untitled, IB2918T0 투자자별시장매매흐� |
| `no292101` |  | 4 | N | H | IB22002K 매매동향 수량/금액, IB292110 [291510], IB292111 [291510], IB876131 [291510] |
| `no295801` |  | 2 | N | H | IB295820 프로그램매매일자별, IB295840 프로그램 매매현황 |
| `piat0000` |  | 1 | N | H | IB102002 매도조건설정 |
| `piat0001` |  | 1 | N | H | IB102033 국내주식매도감시실� |
| `piat0002` |  | 1 | N | H | IB102037 매도일괄실행 |
| `piat0004` |  | 1 | N | H | IB102011 청산조건내역 |
| `piat0005` |  | 1 | N | H | IB102041 자동매도 감시내역 |
| `piat1000` |  | 1 | N | H | IB102003 매수조건설정 |
| `piat1001` |  | 1 | N | H | IB102031 국내주식매수감시실� |
| `piat1002` |  | 1 | N | H | IB102038 매수일괄실행 |
| `piat1004` |  | 1 | N | H | IB102012 매수조건내역 |
| `piat1005` |  | 1 | N | H | IB102040 자동매수 감시내역 |
| `piat2000` |  | 1 | N | H | IB102004 편입조건설정 |
| `piat2001` |  | 1 | N | H | IB102034 신규편입조건실행 |
| `piat2002` |  | 1 | N | H | IB102039 편입일괄실행 |
| `piat2004` |  | 1 | N | H | IB102013 편입조건내역 |
| `piat2005` |  | 1 | N | H | IB102042 신규편입 감시내역 |
| `piat3000` |  | 1 | N | H | IB102030 국내주식감시조건삭� |
| `piat3001` |  | 1 | N | H | IB102035 국내주식일괄삭제 |
| `piat3002` |  | 1 | N | H | IB102032 국내주식조건중지 |
| `piat3003` |  | 1 | N | H | IB102036 국내주식일괄중지 |
| `piat3004` |  | 1 | N | H | IB102016 주문내역 |
| `piat3005` |  | 1 | N | H | IB102017 감시이력상단 |
| `piat3006` |  | 1 | N | H | IB102018 감시이력하단 |
| `piat3007` |  | 1 | N | H | IB1020CC 약정 정보저장 |
| `piat3008` |  | 1 | N | H | IB1020EE 약정동의가능시간조� |
| `pibaauth` |  | 2 | N | H | IB832300 발신번호인증, IB832501 Untitled |
| `pibafast` |  | 1 | N | H | IB832400 Untitled |
| `pibainst` |  | 1 | N | H | IB832200 Untitled |
| `pibashor` |  | 1 | N | H | IB832500 단축메뉴 |
| `pibf0031` |  | 2 | N | H | IB2200AB 선물 틱차트, IB40012X 선물 틱차트 |
| `pibf0041` |  | 1 | N | H | IB2200OP 옵션 틱차트 |
| `pibf6812` |  | 1 | N | H | IB681200 전종목시세 |
| `pibf7815` |  | 1 | N | H | IB781500 세계대표지수 |
| `pibf7846` |  | 1 | N | H | IB784610 종목별/일별국내금리 |
| `pibf7847` |  | 1 | N | H | IB784710 국내외 금리현황 |
| `pibfhma1` |  | 1 | N | H | IB780301 Untitled |
| `pibfnot2` |  | 1 | N | H | IB960020 Untitled |
| `pibfnoti` |  | 2 | N | H | IB960010 Untitled, IB960100 Untitled |
| `pibfrm08` |  | 1 | N | H | IB0000C4 Untitled |
| `pibfrm09` |  | 1 | N | H | IB0000C5 Untitled |
| `pibfrmsd` |  | 1 | N | H | IB8985C1 Untitled |
| `pibfrsfd` |  | 1 | N | H | IB999926 상품선물STOP주문 전 |
| `pibftrlg` |  | 1 | N | H | IB960017 Untitled |
| `pibg1304` | 원장헤더 | 3 | Y | H | IB130402 투자수익률 차트, IB130421 투자수익률_chart, IB1304T3 투자수익률_chart |
| `pibg2008` |  | 3 | N | H | IB200830 차트, IB2008T1 차트, IB2008T3 차트 |
| `pibg2025` |  | 3 | N | H | IB202502 투자주체별, IB202522 투자주체별, IB202533 확장-차트-차트 |
| `pibg2120` |  | 2 | N | H | IB200071 Untitled, IB212010 차트 |
| `pibg2403` |  | 3 | N | H | IB10103H 외국인거래동향, IB240321 외국인거래동향, IB2403T3 외국인거래동향 |
| `pibg2412` |  | 1 | N | H | IB241221 Untitled |
| `pibg2503` |  | 1 | N | H | IB250320 Untitled |
| `pibg2722` |  | 1 | N | H | IB272221 Untitled |
| `pibg2724` |  | 1 | N | H | IB272420 Untitled |
| `pibg2725` |  | 1 | N | H | IB272520 Untitled |
| `pibg2804` |  | 1 | N | H | IB28040B 일봉차트 |
| `pibg2908` |  | 3 | N | H | IB101043 101013, IB290812 [290812], IB33002A 투자자전체-차트 |
| `pibg2911` |  | 5 | N | H | IB101627 투자주체별, IB291102 투자주체별, IB291104 투자주체별, IB425331 시간대별 외 1 |
| `pibg2914` |  | 1 | N | H | IB291402 투자주체별-차트 |
| `pibg2915` |  | 3 | N | H | IB101631 투자자별 차트, IB291503 투자자별 차트, IB2915T1 투자자별 차트 |
| `pibg2916` |  | 1 | N | H | IB291620 [144620] |
| `pibg2923` |  | 1 | N | H | IB292302 투자주체별 |
| `pibg2952` |  | 7 | N | H | IB22002Q Untitled, IB22002R 일중추이차트, IB22002X Untitled, IB295222 Untitled 외 3 |
| `pibg2953` |  | 1 | N | H | IB2953T3 프로그램매매일별차� |
| `pibg2958` |  | 1 | N | H | IB295831 Untitled |
| `pibg2983` |  | 2 | N | H | IB298312 예상체결가차트, IB2983T3 예상체결가차트 |
| `pibg4014` |  | 2 | N | H | IB401400 당일틱차트-선물옵션, IB4014T0 당일틱차트-선물옵션 |
| `pibg4018` |  | 3 | N | H | IB401801 일별가격흐름 차트, IB401802 일별가격흐름 차트, IB999978 일별가격흐름 차트 |
| `pibg4102` |  | 1 | N | H | IB410200 변동성 분석 |
| `pibg4103` |  | 1 | N | H | IB410310 풋/콜 레이쇼 분석 |
| `pibg4303` |  | 1 | N | H | IB430302 [430302]투자자별 |
| `pibg4306` |  | 1 | N | H | IB430610 [430610]투자자별 |
| `pibg4413` |  | 4 | N | H | IB3161BC Untitled, IB425330 Untitled, IB441230 Untitled, IB441330 Untitled |
| `pibg4416` |  | 3 | N | H | IB3161F1 Untitled, IB441610 Untitled, IB441620 Untitled |
| `pibg4417` |  | 1 | N | H | IB441720 Untitled |
| `pibg6313` |  | 2 | N | H | IB631320 시황_업종차트, IB671220 시황_업종차트 |
| `pibgcorr` |  | 3 | N | H | IB875211 Untitled, IB875212 Untitled, IB875213 Untitled |
| `pibo1201` |  | 3 | N | H | IB12011D 일괄매도주문, IB191002 일괄매도주문, IB191102 일괄매도주문 |
| `pibo1711` |  | 2 | N | H | IB171100 IBKS 투자비서, IB171101 Untitled |
| `pibo2009` |  | 3 | N | H | IB101028 일별가격흐름, IB200910 일별가격흐름, IB2009T1 일별가격흐름 |
| `pibo2010` |  | 1 | N | H | IB200810 투자자시간대 |
| `pibo2012` |  | 5 | N | H | IB200116 현재가_의견, IB200434 의견, IB201210 종목투자의견, IB201410 현재가_의견 외 1 |
| `pibo2013` |  | 1 | N | H | IB201300 종목투자의견현황 |
| `pibo2015` |  | 2 | N | H | IB201510 Untitled, IB201520 Untitled |
| `pibo2017` |  | 1 | N | H | IB201701 시간대별 가중평균가 |
| `pibo2024` |  | 5 | N | H | IB2000XI 종목별기관매매동향, IB202410 종목별기관매매동향, IB202420 종목별 기관매매2, IB2024T1 종목별기관매매동향 외 1 |
| `pibo2025` |  | 7 | N | H | IB20001A 종목별매매동향TXT, IB202510 종목별매매동향TXT, IB202521 종목별매매동향TXT, IB202532 확장-차트-데이터 외 3 |
| `pibo2029` |  | 1 | N | H | IB202901 종목별매매동향TXT |
| `pibo2035` |  | 2 | N | H | IB203520 관리종목, IB203599 관리종목 |
| `pibo2036` |  | 1 | N | H | IB203600 시장경보 종목 |
| `pibo2037` |  | 1 | N | H | IB203700 불성실공시 종목 |
| `pibo2038` |  | 1 | N | H | IB203800 |
| `pibo2040` |  | 1 | N | H | IB204000 우선주 종목 |
| `pibo2041` |  | 1 | N | H | IB204100 증거금률별종목 |
| `pibo2042` |  | 1 | N | H | IB204200 거래정지종목 |
| `pibo2043` |  | 1 | N | H | IB204300 자사주매매현황 |
| `pibo2044` |  | 1 | N | H | IB204400 일자별자사주매매현� |
| `pibo2046` |  | 1 | N | H | IB204600 관리종목 |
| `pibo2047` |  | 1 | N | H | IB204700 임의종료현황 |
| `pibo2048` |  | 1 | N | H | IB204810 Untitled |
| `pibo2049` |  | 1 | N | H | IB204900 이상급등종목 |
| `pibo2108` |  | 6 | N | H | IB2000AF 주가상승율순위, IB2000ZF 주가상승율순위, IB210800 주가상승율순위, IB210801 주가상승율순위 외 2 |
| `pibo2121` |  | 1 | N | H | IB212100 당일시세급변 |
| `pibo2123` |  | 1 | N | H | IB212300 상승하락 탄력종목 |
| `pibo2125` |  | 1 | N | H | IB212500 특정회원사매매집중 |
| `pibo2127` |  | 2 | N | H | IB2000W9 Untitled, IB212701 [성과분석] |
| `pibo2301` |  | 1 | N | H | IB230360 거래원순매수정보 |
| `pibo2303` |  | 3 | N | S | IB230300 회원매매입체분석, IB2303T0 회원매매입체분석, IB500000 시간외단일가종합 |
| `pibo2304` |  | 4 | N | H | IB101029 종목별거래원매매추�, IB230410 종목별거래원매매추�, IB2304T0 종목별거래원매매추�, IB230503 Untitled |
| `pibo2305` |  | 4 | N | H | IB230501 종목거래원매매동향, IB230502 종목거래원매매동향, IB2305T1 종목거래원매매동향, IB2305T2 종목거래원매매동향 |
| `pibo2306` |  | 1 | N | H | IB230610 거래원별 순매수/매� |
| `pibo2307` |  | 1 | N | H | IB230700 거래원별 연속순매수 |
| `pibo2308` |  | 5 | N | H | IB230810 Untitled, IB230820 Untitled, IB230900 거래원별 전체순매수, IB231010 Untitled 외 1 |
| `pibo2401` |  | 2 | N | H | IB240100 외국계창구 매매수신, IB771040 시황 -매매수신 |
| `pibo2402` |  | 5 | N | H | IB240211 [obj] 외국계창구, IB240220 [obj] 외국계창구, IB2402T0 외국계창구 매매상위, IB2402T1 [obj] 외국계창구 외 1 |
| `pibo2404` |  | 1 | N | H | IB240400 외국인 연속 순매수 |
| `pibo2405` |  | 1 | N | H | IB240500 외국인 누적순매수 |
| `pibo2408` |  | 1 | N | H | IB240800 업종별 외국인 보유� |
| `pibo2412` |  | 2 | N | H | IB241210 종목별매매동향TXT, IB241220 종목별매매동향TXT |
| `pibo2413` |  | 1 | N | H | IB241300 Untitled |
| `pibo2504` |  | 1 | N | H | IB250400 주가상승률순위 |
| `pibo2605` |  | 1 | N | H | IB260500 종목별 체결강도 |
| `pibo2702` |  | 8 | N | H | IB200015 현재가_테마, IB200054 종합화면_테마, IB2000XB 현재가_테마, IB2000Y6 종합화면_테마 외 4 |
| `pibo2703` |  | 2 | N | H | IB270310 상승률 상위테마1, IB279910 상승률 상위섹터1 |
| `pibo2704` |  | 1 | N | H | IB270400 그룹사별 주가 |
| `pibo2711` |  | 1 | N | H | IB271100 전종목기본정보 |
| `pibo2712` |  | 1 | N | H | IB271200 전종목시세 |
| `pibo2721` |  | 1 | N | H | IB272100 업종별공매도현황 |
| `pibo2722` |  | 2 | N | H | IB272210 종목별공매도현황-ob, IB272220 종목별공매도현황-ob |
| `pibo2723` |  | 2 | N | H | IB272310 대량매매현황, IB272320 대량매매현황 |
| `pibo2724` |  | 1 | N | H | IB272400 Untitled |
| `pibo2725` |  | 2 | N | H | IB272500 Untitled, IB272530 Untitled |
| `pibo2726` |  | 2 | N | H | IB100910 Untitled, IB272600 Untitled |
| `pibo2727` |  | 2 | N | H | IB272700 Untitled, IB272710 Untitled |
| `pibo2728` |  | 1 | N | H | IB272800 Untitled |
| `pibo2729` |  | 1 | N | H | IB272900 Untitled |
| `pibo2801` |  | 1 | N | H | IB280130 ELW검색 |
| `pibo2803` |  | 2 | N | H | IB280300 ELW 시세정보, IB280301 ELW 시세정보 |
| `pibo2808` |  | 1 | N | H | IB280801 ELW만기행사예상손익 |
| `pibo2809` |  | 1 | N | H | IB280900 ELW시장동향 |
| `pibo2811` |  | 5 | N | H | IB105033 관련종목, IB105042 지표검색, IB10504J 지표검색, IB10504K 지표검색 외 1 |
| `pibo2815` |  | 3 | N | H | IB280214 [2802]ELW상세, IB281500 조기종료 현황, IB281501 조기종료 현황 |
| `pibo2822` |  | 3 | N | H | IB282200 ETF 시세정보, IB282210 ETF 시세정보, IB282220 ETF 시세정보 |
| `pibo2826` |  | 3 | N | H | IB282610 ETF 배당정보, IB282620 ETF 배당정보, IB282630 Untitled |
| `pibo2827` |  | 1 | N | H | IB282710 합성ETF 일별 위험평 |
| `pibo2828` |  | 1 | N | H | IB282800 ETF/ETN 종목검색 |
| `pibo2900` |  | 2 | N | H | IB000132 지수종합, IB50001A Untitled |
| `pibo2901` |  | 1 | N | H | IB290100 주요 시장지표 |
| `pibo2902` |  | 1 | N | H | IB290200 [2902] 증시주변자금 |
| `pibo2908` |  | 52 | N | H | IB20002Q 수량, IB20002R 금액, IB20005A 수량, IB20005B 금액 외 48 |
| `pibo2909` |  | 4 | N | H | IB290910 [2909]데이터, IB290920 [2909]데이터+차트, IB2909T1 [obj]종목별기관1, IB2909T2 [obj]종목별기관2 |
| `pibo290a` |  | 8 | N | H | IB29086D 29086D 금액, IB29086Y 29086Y 금액, IB29087D 29087D 금액, IB29087Y 29087Y 수량 외 4 |
| `pibo2912` |  | 1 | N | H | IBYYYY01 시가총액순위 |
| `pibo2915` |  | 3 | N | H | IB101630 투자자시간대, IB291500 투자자시간대, IB2915T0 투자자시간대 |
| `pibo2916` |  | 4 | N | H | IB291610 [291610], IB29162A [291610], IB29162B [291610], IB29162C [291610] |
| `pibo2919` |  | 4 | N | H | IB291900 투자자별 시간대별 �, IB291901 투자자별 시간대별 �, IB291902 투자자별 시간대별 �, IB2919T0 투자자별 시간대별 � |
| `pibo2920` |  | 8 | N | H | IB292000 투자자별 시간대별, IB292001 투자자별 시간대별, IB292002 투자자별 시간대별, IB292003 투자자별 시간대별 외 4 |
| `pibo2921` |  | 4 | N | H | IB101621 IB101621, IB291510 [291510], IB2921T1 [2921T1], IB540010 [291510] |
| `pibo2923` |  | 2 | N | H | IB292310 종목별매매동향TXT, IB292320 종목별매매동향TXT |
| `pibo2924` |  | 1 | N | H | IB292401 Untitled |
| `pibo2951` |  | 2 | N | H | IB295100 프로그램매매, IB2951T0 프로그램매매 |
| `pibo2952` |  | 22 | N | H | IB220026 프로그램매매일중추�, IB22002A 일중추이 grid, IB22002B 일중추이, IB22002S 일중추이 grid 외 18 |
| `pibo2953` |  | 11 | N | H | IB295310 프로그램매매일별, IB295311 프로그램매매일별, IB295312 프로그램매매일별, IB295313 프로그램매매일별 외 7 |
| `pibo2954` |  | 2 | N | H | IB295400 프로그램매매 차익잔, IB2954T0 프로그램매매 차익잔 |
| `pibo2955` |  | 2 | N | H | IB295500 종목별매매현황, IB2955T0 종목별매매현황 |
| `pibo2956` |  | 2 | N | H | IB295600 종목별잔량/사전공시, IB295610 종목별잔량/사전공시 |
| `pibo2957` |  | 4 | N | H | IB295710 베이시스별차익거래, IB295720 차익Watcher, IB2957T1 베이시스별차익거래, IB2957T2 차익Watcher |
| `pibo2958` |  | 3 | N | H | IB295800 프로그램매매시간대�, IB295810 프로그램매매시간대�, IB295830 프로그램 매매현황 |
| `pibo2981` |  | 2 | N | H | IB298100 KOSPI예상비교지수, IB298200 예상체결가 KOSDAQ |
| `pibo2983` |  | 2 | N | H | IB298310 예상체결가 예상지수, IB2983T1 예상체결가 예상지수 |
| `pibo3005` |  | 2 | N | H | IB300500 Untitled, IB300510 콜옵션 그리드 |
| `pibo3149` |  | 2 | N | H | IB314920 Untitled, IB316120 Untitled |
| `pibo3203` |  | 2 | N | H | IB320310 일괄청산주문, IB32031D 일괄청산주문 |
| `pibo3209` |  | 2 | N | H | IB320900 Untitled, IB322602 Untitled |
| `pibo4011` |  | 2 | N | H | IB220024 선물일자별, IB4011T0 선물일자별 |
| `pibo4016` |  | 1 | N | H | IB401600 [4016] 콜옵션 전광� |
| `pibo4017` |  | 1 | N | H | IB401700 [4017] 풋옵션 전광� |
| `pibo401a` |  | 1 | N | H | IB220021 [4016] 콜옵션 전광� |
| `pibo4103` |  | 1 | N | H | IB410320 풋/콜 레이쇼 분석(� |
| `pibo4104` |  | 1 | N | H | IB410400 선물베이시스비교 |
| `pibo4201` |  | 1 | N | H | IB420120 KOSPI200 2초지수 |
| `pibo4204` |  | 2 | N | H | IB420400 [4204] KOSPI200 종�, IB4204T0 [4204] KOSPI200 종� |
| `pibo4254` |  | 2 | N | H | IB301099 Untitled, IB425400 Untitled |
| `pibo4305` |  | 2 | N | H | IB291400 [2914]종목비교, IB430500 [4305]종목비교 |
| `pibo4402` |  | 1 | N | H | IB440200 [4402] 주식옵션 전� |
| `pibo4413` |  | 12 | N | H | IB290835 290835, IB290836 [290836], IB290870 [291510], IB290877 [290877] 외 8 |
| `pibo4416` |  | 1 | N | H | IB441600 Untitled |
| `pibo4501` |  | 1 | N | H | IB450100 옵션월물별 종합시세 |
| `pibo4502` |  | 8 | N | H | IB450201 투자자(금액), IB450202 투자자(수량), IB450211 투자자(금액), IB450212 투자자(금액) 외 4 |
| `pibo4535` |  | 2 | N | H | IB453310 Untitled, IB453520 Untitled |
| `pibo4539` |  | 1 | N | H | IB453900 Untitled |
| `pibo4540` |  | 1 | N | H | IB454020 Untitled |
| `pibo4541` |  | 2 | N | H | IB3161CA, IB454120 Untitled |
| `pibo6119` |  | 3 | N | H | IB611900 채권발행정보, IB640310 채권발행정보, IB650710 채권발행정보 |
| `pibo6313` |  | 4 | N | H | IB631310 [6313] 채권일별, IB650174 [6501] 장내채권일별, IB670174 [6701] 채권일별, IB671210 [6313] 채권일별 |
| `pibo6314` |  | 1 | N | H | IB631400 소액채권 수익률 |
| `pibo6315` |  | 2 | N | H | IB631500 소매채권 발행현황, IB671400 주식관련사채발행현� |
| `pibo6316` |  | 1 | Y | H | IB6666XX 비밀번호검증 |
| `pibo6411` |  | 3 | N | H | IB641100 채권발행정보, IB641210 채권발행정보, IB646400 채권발행정보 |
| `pibo6502` |  | 3 | N | H | IB631200 소액채권 전체, IB650200 장내채권 전체, IB671300 소액채권 전체 |
| `pibo6602` |  | 1 | N | H | IB660200 소매채권 전체 |
| `pibo7700` |  | 1 | N | H | IB770020 해외시세 |
| `pibo8000` |  | 2 | N | H | IB800010 Untitled, IB800020 Untitled |
| `pibo8821` |  | 2 | N | H | IB882100 일자별 외국인/기관, IB882300 합성주문 |
| `pibo8888` |  | 1 | N | H | IB888871 전종목 돌려보기 |
| `piboblog` |  | 1 | N | H | IB820860 IB820860 |
| `piboBodr/pibobodr` | 원장헤더 | 6 | Y | H | IB630198 일괄정정확인, IB630199 일괄정정확인, IB650060 1901 일괄주문, IB650075 일괄정정확인 외 2 |
| `piboconf` |  | 1 | N | H | IB840352 Untitled |
| `pibocorr` |  | 1 | N | H | IB875290 Untitled |
| `piboelsp` |  | 1 | N | H | IB87521A Untitled |
| `piboemcd` |  | 1 | N | H | IB9999AD Untitled |
| `piboencu` |  | 1 | N | H | IBAI0000 기업분석 |
| `piboepba` |  | 1 | N | H | IB959810 Untitled |
| `piboetfc` |  | 1 | N | H | IB283300 |
| `piboetfl` |  | 2 | N | H | IB282910, IB283310 |
| `pibofser` |  | 1 | N | H | IB952000 [9520] 찾아가는 금� |
| `piboiss2` |  | 1 | N | H | IBTEST78 Untitled |
| `pibomemo` |  | 1 | N | H | IB209900 메모관리 |
| `piboPBxB/piboPbxB` | 원장헤더 | 14 | Y 11/14 | H | IB283210 증권->증권, IB594016 은행계좌로입금, IB594020 증권->증권, IB810110 증권->증권 외 10 |
| `piborels` |  | 1 | N | H | IB876002 Untitled |
| `piboro01` |  | 3 | N | H | IB867000 [8670]ETF가격, IB867100 [8671]ETF수익률, IB979100 Untitled |
| `piboro02` |  | 2 | N | H | IB867200 [8672]ETF공분산정보, IB867500 [8675]ETF불확실성 |
| `piboro03` |  | 1 | N | H | IB867301 [8673]균형초과수익1 |
| `piboro04` |  | 3 | N | H | IB867302 [8673]균형초과수익2, IB867303 [8673]균형초과수익3, IB867602 [8676]최종 포트폴리 |
| `piboro05` |  | 2 | N | H | IB867400 [8674]자산별전망, IB867401 삭제해주세요 |
| `piboro06` |  | 1 | N | H | IB867601 [8676]최종 포트폴리 |
| `piboro07` |  | 1 | N | H | IB867603 [8676]최종 포트폴리 |
| `piboro08` |  | 2 | N | H | IB867001 [867001]분기날짜1, IB867002 삭제해주세요 |
| `pibosimp` |  | 1 | N | H | IB8101AG Untitled |
| `pibotrrt` |  | 1 | N | H | IB0000AX 임직원 매매한도 경� |
| `pibtsndj` |  | 1 | N | H | IB989999 Untitled |
| `pido2001` |  | 6 | N | H | IB000116 현재가_재무, IB100125 현재가_재무, IB101054 현재가_재무, IB200053 재무 외 2 |
| `pido2410` |  | 1 | N | H | IB241000 외국인/기관 종목별 |
| `pido2420` |  | 1 | N | H | IB242000 외국인/기관 종목별 |
| `pidoacid` |  | 1 | N | H | IB190500 보유계좌 ID설정 |
| `pidoaged` |  | 4 | N | H | IB90021A Untitled, IB900221 Untitled, IB9002AA Untitled, IB9002AB Untitled |
| `pidoaprv` |  | 1 | N | H | IB953000 특별업무승인처리 |
| `pidobank` |  | 1 | N | H | IB955100 은행제휴 신규고객 � |
| `pidocfee` |  | 1 | N | H | IB12010D 매체수수료 |
| `pidocorr` |  | 1 | N | H | IB875201 Untitled |
| `pidocust` |  | 2 | N | H | IB871111 기본정보 - 기타정보, IB872101 기본정보 - 기타정보 |
| `pidoeldt` |  | 4 | N | H | IB875250 Untitled, IB875800 [IB875800] 일별 ELS, IB875810 Untitled, IB875830 [IB875800] 일별 ELS |
| `pidofuew` |  | 1 | N | H | IB875910 Untitled |
| `pidofund` |  | 4 | N | H | IB874300 Untitled, IB874301 Untitled, IB874302 Untitled, IB874310 Untitled |
| `pidogood` |  | 2 | N | H | IB0000C6 Untitled, IB0000C7 Untitled |
| `pidoiels` |  | 3 | N | H | IB875820 Untitled, IB876000 Untitled, IB876001 Untitled |
| `pidompsh` |  | 2 | N | H | IB970000 공지/이벤트/업데이�, IB970001 공지/이벤트/업데이� |
| `pidonjcd` |  | 1 | N | H | IB360004 종목등락률 |
| `pidoolm2` |  | 1 | N | H | IB190151 매매금지종목 조회 |
| `pidoolmt` |  | 3 | N | H | IB190011 Untitled, IB190150 매매금지종목 조회, IB931601 Untitled |
| `pidorank` |  | 1 | N | H | IB960201 Untitled |
| `pidoscpw` |  | 2 | N | H | IB0000C1 Untitled, IB0000D1 Untitled |
| `pidotalk` |  | 3 | N | H | IB959700 [9597]촉n토크, IB959710 Untitled, IB959720 Untitled |
| `pidowinl` |  | 1 | N | H | IB884002 Winners Club 추천종 |
| `pidowinm` |  | 1 | N | H | IB884000 Winners Club 추천종 |
| `pihe8523` |  | 4 | N | H | IB852200 Untitled, IB852300 Untitled, IB852301 IBK투자증권, IB852302 Untitled |
| `piho2039` |  | 1 | N | H | IB203900 신규상장/시장조치 |
| `piho2411` |  | 1 | N | H | IB241100 외국인 투자제한 종� |
| `piho2703` |  | 1 | N | H | IB279900 상승률 상위섹터 |
| `piho2900` |  | 1 | N | H | IB290000 업종 |
| `piho7730` |  | 1 | N | H | IB773000 종목리서치 |
| `piho9099` |  | 2 | N | H | IB905101, IB909703 전체긴급공지 |
| `pihobizd` |  | 2 | N | HS | IB624119, IB999938 해외주식 공통 proc |
| `pihocfee` |  | 6 | Y | H | IB100806 매체수수료, IB10400A 매체수수료, IB12010A 매체수수료, IB120210 계좌별 수수료율조회 외 2 |
| `pihocinv` |  | 2 | N | H | IB8958A9 Untitled, IB8985A9 Untitled |
| `pihoeldt` |  | 1 | N | H | IB875240 ELS 확률표 |
| `pihofcgs` |  | 1 | N | H | IB9999B0 주문 상세체결내역 |
| `pihofrpf` |  | 1 | N | H | IB810198 Untitled |
| `pihofund` |  | 2 | N | H | IB875300 Untitled, IB875320 Untitled |
| `pihomnga` |  | 2 | N | H | IB952400 이벤트데이터조회, IB952500 이벤트데이터조회 |
| `pihonew1` |  | 1 | N | H | IB950400 시황입력1 |
| `pihonew2` |  | 1 | N | H | IB950401 시황입력2 |
| `pihoscgs` |  | 1 | N | H | IB9999S0 주문 상세체결내역 |
| `pihoscpw` |  | 1 | N | H | IB0000C2 Untitled |
| `pihosmsi` |  | 1 | N | H | IB202100 관심종목SMS현황 |
| `pihscpre` |  | 1 | N | H | IB810299 Untitled |
| `pihsepba` |  | 1 | N | H | IB959800 [9598]E-PB PUSH�이� |
| `pihsflst` |  | 1 | N | H | IB314430 미실행조건주문 |
| `pihsfsta` |  | 1 | N | H | IB314600 추정담보비율계산 |
| `pihsrels` |  | 11 | N | H | IB875101 Untitled, IB875102 Untitled, IB875103 Untitled, IB875104 Untitled 외 7 |
| `pihswbbs` |  | 4 | N | H | IB770042 게시글(7700용), IB770043 게시글(바탕화면용), IB770044 게시글(7700용), IB77004T 게시글(7700용) |
| `ping2008` |  | 2 | N | H | IB200830 차트, IB2008T3 차트 |
| `ping2025` |  | 4 | N | H | IB00015F 투자주체별, IB202502 투자주체별, IB202522 투자주체별, IB202533 확장-차트-차트 |
| `ping2120` |  | 3 | N | H | IB00015K 차트, IB200071 Untitled, IB212010 차트 |
| `ping2403` |  | 2 | N | H | IB240321 외국인거래동향, IB2403T3 외국인거래동향 |
| `ping2412` |  | 1 | N | H | IB241221 Untitled |
| `ping2722` |  | 1 | N | H | IB272221 Untitled |
| `ping2911` |  | 1 | N | H | IB291102 투자주체별 |
| `ping2915` |  | 1 | N | H | IB291503 투자자별 차트 |
| `ping2916` |  | 2 | N | H | IB2908T2 [144620], IB291620 [144620] |
| `ping2923` |  | 1 | N | H | IB292302 투자주체별 |
| `ping2952` |  | 3 | N | H | IB295222 Untitled, IB295223 Untitled, IB295225 일중추이차트 |
| `ping2958` |  | 1 | N | H | IB295831 Untitled |
| `pino1201` |  | 1 | N | H | IB120110 일괄매도주문 |
| `pino2009` |  | 2 | N | H | IB200910 일별가격흐름, IB2009T1 일별가격흐름 |
| `pino2012` |  | 6 | N | H | IB101016 현재가_의견, IB10103J 종목투자의견, IB200116 현재가_의견, IB200434 의견 외 2 |
| `pino2015` |  | 2 | N | H | IB201510 Untitled, IB201520 Untitled |
| `pino2017` |  | 1 | N | H | IB201701 시간대별 가중평균가 |
| `pino2024` |  | 8 | N | H | IB10103C 종목별기관매매동향, IB10103D 종목별 기관매매2, IB202410 종목별기관매매동향, IB202420 종목별 기관매매2 외 4 |
| `pino2025` |  | 9 | N | H | IB00015E 종목별매매동향TXT, IB20001A 종목별매매동향TXT, IB202510 종목별매매동향TXT, IB202521 종목별매매동향TXT 외 5 |
| `pino2029` |  | 1 | N | H | IB202901 종목별매매동향TXT |
| `pino2040` |  | 1 | N | H | IB204000 우선주 종목 |
| `pino2041` |  | 1 | N | H | IB204100 증거금률별종목 |
| `pino2048` |  | 1 | N | H | IB204810 Untitled |
| `pino2108` |  | 9 | N | H | IB00013I 주가상승율순위, IB10173I 주가상승율순위, IB2000AF 주가상승율순위, IB2000ZF 주가상승율순위 외 5 |
| `pino2121` |  | 1 | N | H | IB212100 당일시세급변 |
| `pino2125` |  | 1 | N | H | IB212500 특정회원사매매집중 |
| `pino2127` |  | 4 | N | H | IB000138 성과분석, IB2000W9 Untitled, IB212701 [성과분석], IB360260 성과 |
| `pino2304` |  | 2 | N | H | IB230410 종목별거래원매매추�, IB2304T0 종목별거래원매매추� |
| `pino2305` |  | 6 | N | H | IB00015C 종목거래원매매동향, IB00015D 종목거래원매매동향, IB230501 종목거래원매매동향, IB230502 종목거래원매매동향 외 2 |
| `pino2401` |  | 1 | N | H | IB240100 외국계창구 매매수신 |
| `pino2402` |  | 4 | N | H | IB240211 [obj] 외국계창구, IB240220 [obj] 외국계창구, IB2402T0 외국계창구 매매상위, IB2402T2 [obj] 외국계창구 |
| `pino2404` |  | 1 | N | H | IB240400 외국인 연속 순매수 |
| `pino2405` |  | 1 | N | H | IB240500 외국인 누적순매수 |
| `pino2412` |  | 2 | N | H | IB241210 종목별매매동향TXT, IB241220 종목별매매동향TXT |
| `pino2413` |  | 1 | N | H | IB241300 Untitled |
| `pino2504` |  | 1 | N | H | IB250400 주가상승률순위 |
| `pino2605` |  | 1 | N | H | IB260500 종목별 체결강도 |
| `pino2701` |  | 8 | N | H | IB20002G 테마별 종목조회, IB200055 테마별 종목조회, IB2000W7 테마별 종목조회, IB270100 테마별 종목조회 외 4 |
| `pino2702` |  | 11 | N | H | IB000153 종합화면_테마, IB101058 현재가_테마, IB200015 현재가_테마, IB2000XB 현재가_테마 외 7 |
| `pino2703` |  | 3 | N | H | IB000134 지수종합, IB270310 상승률 상위테마1, IB279910 상승률 상위섹터1 |
| `pino2704` |  | 1 | N | H | IB270400 그룹사별 주가 |
| `pino270a` |  | 1 | N | H | IB00013W 테마상세조회 |
| `pino2722` |  | 2 | N | H | IB272210 종목별공매도현황-ob, IB272220 종목별공매도현황-ob |
| `pino2723` |  | 1 | N | H | IB272320 대량매매현황 |
| `pino2822` |  | 1 | N | H | IB282200 ETF 시세정보 |
| `pino2826` |  | 2 | N | H | IB282610 ETF 배당정보, IB282620 ETF 배당정보 |
| `pino2828` |  | 1 | N | H | IB282800 ETF/ETN 종목검색 |
| `pino2908` |  | 59 | N | H | IB10104A 투자자시장 금+수, IB10104B 투자자시장 수량, IB10104C 투자자시장 금액, IB20002Q 수량 외 55 |
| `pino2909` |  | 4 | N | H | IB290910 [2909]데이터, IB290920 [2909]데이터+차트, IB2909T1 [obj]종목별기관1, IB2909T2 [obj]종목별기관2 |
| `pino2915` |  | 2 | N | H | IB291500 투자자시간대, IB2915T0 투자자시간대 |
| `pino2916` |  | 2 | N | H | IB29162A [291610], IB430320 [291610] |
| `pino2919` |  | 1 | N | H | IB2919T0 투자자별 시간대별 � |
| `pino2920` |  | 8 | N | H | IB292000 투자자별 시간대별, IB292001 투자자별 시간대별, IB292002 투자자별 시간대별, IB292003 투자자별 시간대별 외 4 |
| `pino2923` |  | 1 | N | H | IB292310 종목별매매동향TXT |
| `pino2924` |  | 2 | N | H | IB00015G Untitled, IB292401 Untitled |
| `pino2951` |  | 1 | N | H | IB295100 프로그램매매 |
| `pino2952` |  | 8 | N | H | IB295210 일중추이 grid, IB295211 일중추이 grid, IB29521A 일중추이 grid, IB29521B 일중추이 grid 외 4 |
| `pino2953` |  | 2 | N | H | IB295310 프로그램매매일별, IB295320 프로그램매매일별 |
| `pino2955` |  | 1 | N | H | IB295500 종목별매매현황 |
| `pino2958` |  | 3 | N | H | IB295800 프로그램매매시간대�, IB295810 프로그램매매시간대�, IB295830 프로그램 매매현황 |
| `pino4301` |  | 6 | N | H | IB430111 투자자(금액), IB430112 투자자(금액), IB430113 투자자(금액), IB430121 투자자(수량) 외 2 |
| `pixompsh` |  | 1 | N | H | IB959900 [9599] 신MTS 푸시 |
| `pmbo0015` |  | 1 | N | H | IB951800 휴장일 등록 |
| `pmho0015` |  | 1 | N | H | IB950800 휴장일 등록 |
| `pmho1001` |  | 2 | N | H | IB952100 Untitled, IB952130 Untitled |
| `pmho1002` |  | 2 | N | H | IB952110 Untitled, IB952131 Untitled |
| `pmho1003` |  | 1 | N | H | IB952120 Untitled |
| `pmho1004` |  | 1 | N | H | IB952132 Untitled |
| `pmho9097` |  | 2 | N | H | IB909702 전체공지관리 OBJ, IB909704 전체공지관리 OBJ |
| `pmho9098` |  | 2 | N | H | IB909800 풍선공지, IB950700 풍선공지 |
| `pmho9099` |  | 16 | N | H | IB909700 전체긴급공지, IB909701 전체긴급공지 OBJ, IB950100 사용자현황, IB950101 사용자현황 외 12 |
| `pmho9503` |  | 1 | N | H | IB950300 OpenAPI 사용자 조회 |
| `pmho9506` |  | 1 | N | H | IB950610 종가실행 |
| `pmho950a` |  | 1 | N | H | IB950640 MAC 종목수신 |
| `pmho950b` |  | 4 | N | H | IB950620 종가확인, IB950621 종가확인B, IB950622 종가확인C, IB950650 로그확인 |
| `pmho950c` |  | 2 | N | H | IB950630 MAC 일마감처리, IB950660 MAC 종목수신2 |
| `pmho9516` |  | 1 | N | H | IB951600 Untitled |
| `pmho9517` |  | 1 | N | H | IB951700 Untitled |
| `pmho9519` |  | 1 | N | H | IB951900 Untitled |
| `pmho9522` |  | 1 | N | H | IB952200 Untitled |
| `pmhofvt2` |  | 1 | N | H | IB951410 Untitled |
| `pmhofvtr` |  | 1 | N | H | IB951400 일자별 선호도 |
| `pmhoglb1` |  | 1 | N | H | IB950500 접속자현황 |
| `pmhoglb5` |  | 1 | N | H | IB876130 [291510] |
| `pmhoibon` |  | 1 | N | H | IB954100 채권정보관리 |
| `pmholis2` |  | 1 | N | H | IB960012 팝업 반영 |
| `pmholis3` |  | 4 | N | H | IB960013 팝업 반영, IB960014 팝업 반영, IB960015 팝업 반영, IB960041 팝업 반영 |
| `pmholist` |  | 2 | N | H | IB884003 Winners Club 이미지, IB960011 Winners Club 이미지 |
| `pmhonoti` |  | 1 | N | H | IB950900 대량매매현황 |
| `pmhoselc` |  | 1 | N | H | IB952300 순접속자 통계 |
| `pmhoserv` |  | 3 | N | H | IB951510 일자별통계화면2, IB951511 22, IB951512 Untitled |
| `pmhosmsi` |  | 1 | N | H | IB954200 Untitled |
| `pmhotrlg` |  | 1 | N | H | IB950200 거래로그조회 |
| `pmhotrmt` |  | 1 | N | H | IB955000 MTS TR 조회 통계 |
| `pmhotrst` |  | 5 | N | H | IB951100 HTS 활용도 측정, IB951200 TR 조회 통계, IB951201 TR 조회 통계, IB951202 TR 조회 통계 외 1 |
| `pmhoulog` |  | 3 | N | H | IB959600 [9596] MTS 로그 관�, IB959610 [9596] MTS 로그 관�, IB959620 [9596] MTS 로그 관� |
| `pmhountd` |  | 3 | N | H | IB951501 일자별 통계0, IB951502 Untitled, IB951520 투자주체별 |
| `PMHOUPL5` |  | 1 | N | S | IB960040 Untitled |
| `poop0063` |  | 1 | N | H | IB425350 Untitled |
| `poop0300` |  | 10 | N | H | IB221200 시간외단일가 거래량, IB221300 시간외단일가 호가잔, IB221400 시간외단일가 종목등, IB221500 시간외단일가 업종별 외 6 |

## 6. 암호화가 섞여 있는 TR

같은 TR인데 화면/위치마다 암호화 여부가 다른 경우. 보안 점검 시 우선 확인 대상.

| TR | 맵암호화 | 암호화 안 하는 맵(예) | 소스암호화 | 암호화 안 하거나 미확인 소스(예) |
|---|---|---|---|---|
| `bo221199` | N | IB2007AB Untitled, IB221199 Untitled | Y2 N4 ?1 | APPL/IB202200[멀티쓰레딩]/MainWnd.cpp:2178, APPL/IB202700/MainWnd.cpp:870, APPL/IB202700[서버최적화]/MainWnd.cpp:2193 외 2 |
| `PIBFUSIF/pibfusif` | N | IB999980 Untitled | Y1 ?1 | CONTROL/CX_Account(운영) - 20240530/AccountCtrl.cpp:4908 |
| `PIBOFCHG` |  |  | Y6 N1 ?1 | APPL/IB300600(운영)/ModCanWnd.cpp:405, CONTROL/Cx_NotifyEx/controlWnd.cpp:410 |
| `PIBOFJGO/pibofjgo` | Y |  | Y4 N9 N?2 ?3 | APPL/IB191000/treewnd.cpp:3318, APPL/IB200300 - 손익평가/JangoDlg.cpp:199, APPL/IB202200[멀티쓰레딩]/treewnd.cpp:4245 외 10 |
| `PIBOFODR/piboFodr/pibofodr` | Y |  | Y25 N1 ?5 | APPL/IB300600(운영)/ModCanWnd.cpp:726, APPL/IB300600(운영)/OrderWnd.cpp:654, APPL/IB300800+-+선물옵션스탑로스/hdr_inc.h:115 외 3 |
| `piboPBxB/piboPbxB` | Y 11/14 | IB810218, IB9999C1 Untitled, IB9999C2 Untitled |  |  |
| `PIBOPBXQ/PiboPBxQ/piboPBxQ/piboPBxq/piboPbxQ/pibopbxq` | Y 1123/1211 | IB0000AY 임직원 매매한도 경�, IB1001FC [주식]총예탁자산, IB1001FE 종목별증거금율/주문, IB100804 종목별증거금율/주문 외 84 | Y122 N27 N?2 ?18 | APPL/IB0000A3 - 인쇄/MainDlg.cpp:557, APPL/IB100300 - 주식클릭주문(운영)/UserDefine.h:118, APPL/IB100400+-+주식스탑로스(운영)/MainWnd.cpp:4034 외 44 |
| `PIBOSCHG/piboSchg/piboschg` | Y |  | Y2 N1 | python/trading_bot.py:107 |
| `PIBOSJG2/pibosjg2` |  |  | Y2 N3 ?1 | APPL/IB202200[멀티쓰레딩]/treewnd.cpp:4287, APPL/IB202700[서버최적화]/treewnd.cpp:4323, APPL/IBXXXX01-운영/MapWnd.cpp:736 외 1 |
| `PIBOSJGO/pibosjgo` | Y 39/40 | IB100270 주식 잔고내역 | Y3 N7 N?3 ?2 | APPL/IB0000x2 - DDE엑셀시세연동/MapWnd.cpp:2898, APPL/IB100600 - 주식복수종목주문/OrderWnd.cpp:593, APPL/IB191000/treewnd.cpp:3377 외 8 |
| `PIBOSODR/piboSodr/pibosodr` | Y 22/23 | IB110111 [110111]주식일괄청� | Y5 N4 N?1 ?2 | APPL/IB100400+-+주식스탑로스(운영)/hdr_inc.h:113, APPL/IB100600 - 주식복수종목주문/ModCanWnd.cpp:1225, APPL/IB100600 - 주식복수종목주문/OrderWnd.cpp:935 외 3 |
| `pidomemo` | N | IB209902 Untitled, IB209903 Untitled | Y1 N20 ?4 | APPL/IB202200[멀티쓰레딩]/MainWnd.cpp:1820, APPL/IB202200[멀티쓰레딩]/MainWnd.cpp:2540, APPL/IB202200[멀티쓰레딩]/Memo.cpp:330 외 21 |
| `PIDOSETA/PIDOSETa/pidoseta` |  |  | Y2 N2 ?5 | APPL/IB191000/treewnd.cpp:2281, APPL/IB202200[멀티쓰레딩]/treewnd.cpp:3170, APPL/IB202700[서버최적화]/treewnd.cpp:3206 외 4 |
| `PIHOFCHG/pihoFchg/pihofchg` | N | IB192310 실시간미체결, IB220031 실시간체결/잔고, IB220032 실시간미체결, IB220036 실시간체결 외 44 | Y2 N4 | APPL/IBXXXX00-선옵잔고(운영)/MapWnd.cpp:922, APPL/IBXXXX01-운영/MapWnd.cpp:1053, APPL/IBXXXX02/MapWnd.cpp:827 외 1 |
| `PIHOSCHG/pihoSchg/pihoschg` | Y 49/50 | IB100250 [obja]주식 체결내역 | Y3 N1 ?2 | APPL/IB100600 - 주식복수종목주문/ModCanWnd.cpp:962, HTS_OpenAPI(운영)/IBKSConnector_test/IBKSConnectorCtl.cpp:2350, HTS_OpenAPI(운영)/IBKSConnector_test/IBKSConnectorCtl.cpp:6966 |
| `POOPPOOP/pooppoop` | Y 2/1117 | IB000101 Untitled, IB000110 거래원정보, IB000111 현재가_체결, IB000113 주식종합_일간 외 1111 | N65 N?5 ?27 | APPL/IB0000X8 - 미니종목팝업관리자(운영)/MapWnd.cpp:728, APPL/IB100300 - 주식클릭주문(운영)/UserDefine.h:116, APPL/IB100400+-+주식스탑로스(운영)/hdr_inc.h:112 외 92 |

## 7. 원장 TR

원장 헤더를 붙여 보내는 TR (맵 헤더 기준). 원장조회는 `pibopbxq` 하나로 통일되어 있고, 나머지는 주문·체결·잔고 등 전용 TR이다.

`서비스(svcd)` = 맵 헤더 `_mapH.trxH`(오프셋 0x2F)의 4번째 글자부터 8자리(예 `11CSONAQ411` → `SONAQ411`)와 스크립트 `LEDGER.Svcd = "…"`. 주문 TR은 trxH에 서비스가 없다(빈값 또는 `PIBOSODR`/`11FPIHOSCHG` 같은 TR명) — 서비스가 TR 자체로 정해지는 것으로 보인다.

| TR | 원장 | 맵수 | 맵암호화 | 소스암호화 | 서비스(svcd) 수 | 서비스(예) / 헤더에 서비스 없는 맵 | 맵(예) |
|---|---|---|---|---|---|---|---|
| `PIBOPBXQ/PiboPBxQ/piboPBxQ/piboPBxq/piboPbxQ/pibopbxq` | 조회공통(pibopbxq) | 1211 | Y 1123/1211 | Y122 N27 N?2 ?18 | 550 | `SRGSQ001`, `SACMT238`, `SDPAQ066`, `SONAQ201`, `SACMQ913` 외; 없음: (빈값) 7 | IB0000AY 임직원 매매한도 경�, IB0000B2 선물옵션 주문한도, IB100116 [주식]총예탁자산 외 1208 |
| `PIHOSCHG/pihoSchg/pihoschg` | 원장헤더 | 50 | Y 49/50 | Y3 N1 ?2 |  | 없음: 11FPIHOSCHG 34, (빈값) 21 | IB100130 주식실시간체결, IB100132 주식실시간미체결, IB10013A 주식실시간미체결 외 47 |
| `PIHOFCHG/pihoFchg/pihofchg` | 원장헤더 | 48 | N | Y2 N4 |  | 없음: (빈값) 54 | IB192310 실시간미체결, IB220031 실시간체결/잔고, IB220032 실시간미체결 외 45 |
| `PIBOPBXO/piboPBxO` | 원장헤더 | 42 | Y | N | 29 | `SONAT090`, `SOFFT133`, `SOFST501`, `SONBT701`, `SOFFT130` 외; 없음: (빈값) 1 | IB10301C 장외단주주문, IB104081 Untitled, IB104086 Untitled 외 39 |
| `PIBOFJGO/pibofjgo` | 원장헤더 | 29 | Y | Y4 N9 N?2 ?3 |  | 없음: (빈값) 33 | IB192250 선물잔고내역, IB192320 선물잔고내역, IB220034 선물잔고내역 외 26 |
| `PIBOSODR/piboSodr/pibosodr` | 원장헤더 | 23 | Y 22/23 | Y5 N4 N?1 ?2 |  | 없음: PIBOSODR 14, piboSorder 9 | IB100599 주식주문 전송, IB100802 주식주문 전송, IB100807 일괄정정확인 외 20 |
| `PIBOFODR/piboFodr/pibofodr` | 원장헤더 | 22 | Y | Y25 N1 ?5 |  | 없음: piboForder 10, PIBOFODR 9, (빈값) 4 | IB230037 일괄청산확인, IB300301 일괄주문, IB300400 선물옵션 복수종목 � 외 19 |
| `piboPBxB/piboPbxB` | 원장헤더 | 14 | Y 11/14 |  | 9 | `SDPKT410`, `SDPDT007`, `SDPET005`, `SDPET047`, `SDPKT163` 외 | IB283210 증권->증권, IB594016 은행계좌로입금, IB594020 증권->증권 외 11 |
| `piboBodr/pibobodr` | 원장헤더 | 6 | Y |  |  | 없음: piboBorder 4, PIBOBODR 2 | IB630198 일괄정정확인, IB630199 일괄정정확인, IB650060 1901 일괄주문 외 3 |
| `POOPPOOP/pooppoop` | 원장헤더 5/1027 | 1117 | Y 2/1117 | N65 N?5 ?27 |  | 없음: (빈값) 5 | IB000101 Untitled, IB000110 거래원정보, IB000111 현재가_체결 외 1114 |
| `pibg1304` | 원장헤더 | 3 | Y |  | 1 | `SSLBQ069` | IB130402 투자수익률 차트, IB130421 투자수익률_chart, IB1304T3 투자수익률_chart |
| `pibogodr` | 원장헤더 | 2 | Y | Y |  | 없음: piboGorder 2 | IB99993B 주문전송, IB99993C 미국주문전송 |
| `PIBOSCHG/piboSchg/piboschg` | 원장헤더 | 2 | Y | Y2 N1 |  | 없음: (빈값) 2 | IB650122 리츠 실시간체결, IB680125 주식실시간체결 |
| `PIBOSJGO/pibosjgo` | 원장헤더 1/40 | 40 | Y 39/40 | Y3 N7 N?3 ?2 |  | 없음: (빈값) 1 | IB100133 주식 실시간 잔고, IB10013B 주식 실시간 잔고, IB1001F2 주식 실시간 잔고 외 37 |
| `PIBOTUXQ/pibotuxq` | 원장헤더 | 1 | Y | N2 N?1 ?7 |  | 없음: SC229200_Q 1 | IB880500 사이버수수료율 조회 |

## 8. 원장 서비스(svcd)

원장 헤더 `_ledgerH.svcd`(오프셋 12, 8자리, [h/ledger.h](../h/ledger.h))에 들어가는 서비스 코드. 원장조회(pibopbxq)는 이 값으로 실제 조회가 정해진다. 서비스별 전체 목록(TR, 맵 목록, 소스 위치)은 [TR_LedgerSvcd.csv](TR_LedgerSvcd.csv).

- 맵: 원장 헤더 맵의 trxH + 스크립트 `LEDGER.Svcd`. 소스: `"SONAQ052"`/`"11CSONAQ411"` 형태 문자열 중 맵에서 쓰는 서비스이거나 같은 줄에 `svcd`/`ledger`/`#define`/`SendTR` 등이 있는 것(주석 제외). 프로젝트별로는 [TR_ByProject.md](TR_ByProject.md) `원장 서비스(svcd)` 열.
- 변수로 넘기는 svcd(소스 `CopyMemory(ledger.svcd, sTRCode, …)`, 스크립트 `LEDGER.Svcd = 변수`)는 잡히지 않는다.

| 구분 | 서비스 수 |
|---|---|
| 전체 | 602 |
| 맵·소스 공통 | 57 |
| 맵에서만 | 524 |
| 소스에서만 | 21 |

서비스 접두어 상위: `SACM`(57), `SONA`(55), `SONB`(43), `SOFF`(39), `SACA`(28), `SLNA`(26), `SBPG`(25), `SPBS`(22), `SDPA`(20), `SRGS`(16), `RMST`(16), `SOFR`(15)

- pibopbxq 맵에서 쓰는 서비스 550개, pibopbxq 외 TR(pibopbxo/pibopbxb/pibg1304) 맵에서만 쓰는 서비스 31개.
- pibopbxq로 서비스가 없는 맵: IB103300, IB180125, IB192200, IB8101AE, IB82085D, IB82085E, IB840900 (trxH 빈값, 스크립트에서 변수로 정하거나 미사용 화면).

### 8.1 맵 사용 상위 30

| 서비스 | TR | 맵수 | 맵(예) | 소스 프로젝트 |
|---|---|---|---|---|
| `SRGSQ001` | pibopbxq | 22 | IB841030, IB841031, IB841032 외 19 |  |
| `SACMT238` | pibopbxq | 19 | IB100598 비밀번호검증, IB100809 비밀번호검증, IB102098 비밀번호검증 외 16 | APPL/IB0000A1(운영), APPL/IB100300 - 주식클릭주문(운영), APPL/IB100400+-+주식스탑로스(운영), APPL/IB100600 - 주식복수종목주문 외 15 |
| `SACMQ913` | pibopbxq | 15 | IB103215 계좌현황, IB150101 계좌현황, IB283201 계좌현황 외 12 | HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test, python |
| `SDPAQ066` | pibopbxq | 14 | IB100134 [주식]예수금현황, IB1001F3 [주식]예수금현황, IB100260 [주식]예수금현황 외 11 |  |
| `SDLDQ003` | pibopbxq | 13 | IB190002 Untitled, IB190003 Untitled, IB190191 관리 그룹/계좌 조회 외 10 | APPL/IB190000 - 복수계좌그룹편집, APPL/IB300600(운영), APPL/IB300700 - 선물옵션복수계좌클릭주문(운영), APPL/IB300900-(상품선물클릭주문)(운영) 외 2 |
| `SONAQ201` | pibopbxq | 13 | IB10013C 종목별증거금율/주문, IB1001FE 종목별증거금율/주문, IB100804 종목별증거금율/주문 외 10 |  |
| `SACMT111` | pibopbxq | 12 | IB498706 투자자확인서 정정, IB49879C 투자자확인서 정정, IB49879H 투자자확인서 정정 외 9 |  |
| `SONAQ112` | pibopbxq | 12 | IB12010C 가능금액, IB120220 1202 obj, IB1202D2 [주식]D+2 잔고 외 9 |  |
| `SACMT545` | pibopbxq | 11 | IB498705 Untitled, IB498710 Untitled, IB498714 Untitled 외 8 |  |
| `SRGSQ007` | pibopbxq | 11 | IB840100 IB840100, IB840110 Untitled, IB840120 Untitled 외 8 |  |
| `COSAQ003` | pibopbxq | 10 | IB550540 5500 잔고, IB550580, IB551040 5500 잔고 외 7 | HTS_OpenAPI(운영)/IBKSConnector_test |
| `SPBST024` | pibopbxq | 10 | IB693167 투자설명서 다운로드, IB693168 투자설명서 다운로드, IB69316H 핵심설명서 다운로드 외 7 |  |
| `SACAQ519` | pibopbxo, pibopbxq | 9 | IB49892E 서비스약정 조회, IB49892F 서비스약정 조회, IB611520 Untitled 외 6 | HTS_OpenAPI(운영)/IBKSConnector, HTS_OpenAPI(운영)/IBKSConnector_test, python |
| `SACMQ101` | pibopbxq | 9 | IB171011 Untitled, IB49892Z Untitled, IB81019A Untitled 외 6 | AXIS |
| `SOFFQ141` | pibopbxq | 9 | IB498800 펀드가상매매, IB498932 매수-보유펀드조회, IB498942 매수-보유펀드조회 외 6 |  |
| `SOFFQ242` | pibopbxq | 9 | IB498935 펀드개요, IB498937, IB498970 펀드개요 외 6 |  |
| `SONAQ124` | pibopbxq | 9 | IB100139 Untitled, IB100141 Untitled, IB1001FD Untitled 외 6 |  |
| `SONAQ127` | pibopbxq | 9 | IB10013F Untitled, IB100142 Untitled, IB1001FG Untitled 외 6 |  |
| `SRGSQ917` | pibopbxq | 9 | IB871900 권리현황, IB871910 권리, IB871920 유상증자 외 6 |  |
| `SACAQ501` | pibopbxo, pibopbxq | 8 | IB1020BB 자동주문약정현황, IB171012 Untitled, IB30303A 선물연계지정/해지-� 외 5 |  |
| `SDPAQ908` | pibopbxq | 8 | IB120330, IB630181 소액채권-잔고, IB640130 외 5 |  |
| `SONAQ411` | pibopbxq | 8 | IB100116 [주식]총예탁자산, IB1001FC [주식]총예탁자산, IB102043 [주식]총예탁자산 외 5 | tools, tools/tr_usage |
| `SRGSQ034` | pibopbxq | 8 | IB841300 [8413], IB841310 [8413]유상, IB841320 [8413]무상 외 5 |  |
| `SACMQ201` | pibopbxq | 7 | IB5940XY 계좌기본정보조회, IB650510 Untitled, IB8101XY Untitled 외 4 |  |
| `SLNAQ003` | pibopbxq | 7 | IB102122 대출잔고, IB150171 신용잔고, IB150410 신용대출이자내역 외 4 |  |
| `SLNAQ210` | pibopbxq | 7 | IB1032XX Untitled, IB1033XX Untitled, IB150170 신용이자가계산내역 외 4 |  |
| `SLNBQ201` | pibopbxq | 7 | IB102123 담보비율, IB103122 담보비율, IB150130 담보비율 외 4 |  |
| `SOFFQ371` | pibopbxq | 7 | IB170711 펀드조회, IB498969 펀드조회, IB610610 펀드조회 외 4 |  |
| `SONAQ061` | pibopbxq | 7 | IB630182 소액채권-체결, IB630184 소액채권-체결, IB650070 펀드정상주문 외 4 |  |
| `SONBQ003` | pibopbxq | 7 | IB30200F 선옵예약내역[팝업], IB302022 예약주문내역, IB302023 예약처리결과 외 4 |  |

### 8.2 소스에서만 나오는 서비스

맵(현재 배포 맵 폴더)에서는 쓰지 않고 소스에만 있는 서비스. 소스 전용 화면·Open API 또는 더 이상 안 쓰는 코드.

| 서비스 | 소스 위치 |
|---|---|
| `COSAT003` | HTS_OpenAPI(운영)/IBKSConnector_test/IBKSConnectorCtl.cpp:6851 |
| `COSCQ002` | HTS_OpenAPI(운영)/IBKSConnector_test/IBKSConnectorCtl.cpp:6118, HTS_OpenAPI(운영)/IBKSConnector_test/IBKSConnectorCtl.cpp:6925 |
| `SACAQ029` | CONTROL/CX_Account(운영) - 20240530/AccountCtrl.cpp:6085, CONTROL/CX_Account(운영)/AccountCtrl.cpp:6061 |
| `SACAQ504` | HTS_OpenAPI(운영)/IBKSConnector/IBKSConnectorCtl.cpp:1074, HTS_OpenAPI(운영)/IBKSConnector_test/IBKSConnectorCtl.cpp:1423 |
| `SACMQ748` | CONTROL/CX_Account(운영) - 20240530/AccountCtrl.cpp:2856, CONTROL/CX_Account(운영) - 20240530/AccountCtrl.cpp:3667, CONTROL/CX_Account(운영)/AccountCtrl.cpp:3101 외 1 |
| `SACMQ902` | APPL/IB191000/treewnd.cpp:2327, CONTROL/CX_Account(운영) - 20240530/AccountCtrl.cpp:3822, CONTROL/CX_Account(운영)/AccountCtrl.cpp:4175 |
| `SAMFQ014` | AXIS/MainFrm.cpp:17531 |
| `SDPDT901` | HTS_OpenAPI(운영)/IBKSConnector/IBKSConnectorCtl.cpp:3533, HTS_OpenAPI(운영)/IBKSConnector_test/IBKSConnectorCtl.cpp:4449 |
| `SONAQ015` | APPL/IB100700 - 주식복수계좌주문/CancelWnd.cpp:508, APPL/IB100700 - 주식복수계좌주문/ModifyWnd.cpp:594 |
| `SONAQ038` | APPL/IB100700 - 주식복수계좌주문/MapWnd.cpp:806, APPL/IB100701 - 주식복수계좌설정/MapWnd.cpp:854 |
| `SONAQ039` | APPL/IB100700 - 주식복수계좌주문/MapWnd.cpp:1241, APPL/IB100701 - 주식복수계좌설정/MapWnd.cpp:1101 |
| `SONAQ041` | APPL/IB100700 - 주식복수계좌주문/CancelWnd.cpp:580, APPL/IB100700 - 주식복수계좌주문/ModifyWnd.cpp:667 |
| `SONAQ113` | APPL/IB100700 - 주식복수계좌주문/SellWnd.cpp:543 |
| `SONAQ428` | APPL/TestDLL/TestDLL/TestDLL/CMainWnd.cpp:758 |
| `SONAQ429` | APPL/TestDLL/TestDLL/TestDLL/CMainWnd.cpp:799 |
| `SONAT000` | HTS_OpenAPI(운영)/IBKSConnector_test/IBKSConnectorCtl.cpp:6935 |
| `SONAT060` | APPL/IB100700 - 주식복수계좌주문/BuyWnd.cpp:782, APPL/IB100700 - 주식복수계좌주문/SellWnd.cpp:846 |
| `SONAT061` | APPL/IB100700 - 주식복수계좌주문/ModifyWnd.cpp:1170 |
| `SONAT062` | APPL/IB100700 - 주식복수계좌주문/CancelWnd.cpp:1028 |
| `SONAT626` | APPL/IB100701 - 주식복수계좌설정/MapWnd.cpp:996 |
| `SONBQ021` | APPL/IB191000/sharemsg.h:1126, APPL/IB202200[멀티쓰레딩]/sharemsg.h:1544, APPL/IB202700[서버최적화]/sharemsg.h:1546 외 12 |

## 9. 한계

- 변수로 넘기는 TR은 잡히지 않는다: 맵 `.SendTr szT`(21곳), `.Service ls_bp_p`류, 소스에서 문자열 조합·멤버 변수로 넘기는 경우.
- 맵 폴더에는 현재 메뉴에 없는 화면도 들어 있을 수 있다.
- 소스 제외 경로(2026-12-10 사용자 지정): `src_7_11/` 전체, 경로에 `복사본` / `_back` / `Wizard_20240827` 이 들어간 파일. 그 밖의 날짜 붙은 사본(예: `CX_Account(운영) - 20240530`)은 포함되어 있다.
- 소스 암호화 판정은 정적 근사치다. 래퍼 함수가 TR별로 stat을 정하는 경우(예: CX_INTEREST `MainWnd::OnSendTR`의 TR별 분기)는 `?`로 남는다. 확정은 실행 로그 `[SENDENC]` 의 `req(US_ENC)`/`enc(statENC)`로 한다.
- 서버 TR 정의(입출력 레이아웃·설명)와는 대조하지 않았다.
