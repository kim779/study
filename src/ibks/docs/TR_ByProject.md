# 프로젝트별 TR(서비스) 사용 · 암호화 여부

## 목차

- [1. 보는 법](#1-보는-법)
- [2. 프로젝트 요약](#2-프로젝트-요약)
- [3. 프로젝트별 상세](#3-프로젝트별-상세)

## 1. 보는 법

> 2026-12-11 자동 생성. TR 기준 전체 현황은 [TR_Usage.md](TR_Usage.md), 원장조회 서비스 코드는 [PibopbxqServices.md](PibopbxqServices.md).

- 대상: `D:\src\IBKS\src` 아래 프로젝트 폴더(최상위/2단계 폴더 단위). 제외: `src_7_11/`, 경로에 `복사본`·`_back`·`Wizard_20240827`.
- 수집: 8자 TR 리터럴이 송신 문맥(`sendTR("…")`, `SetData("…")`, `->trc` 복사, `#define`)에 있거나 맵 TR 목록에 있는 것. 변수로 넘기는 TR은 빠진다.
- **원장**: `조회공통` = pibopbxq(원장조회 게이트웨이), `원장헤더` = 맵 헤더가 TH_LEDGER인 주문·체결·잔고 TR, 빈칸 = 원장 아님(또는 맵 근거 없음). 맵 절반 미만만 원장헤더인 TR(`pooppoop` 5/1363, `pibosjgo` 1/40)은 예외로 보고 빈칸.
- **암호화** (TR 위치마다 판정, 여러 위치면 `Y2 N1`처럼 개수 표시)
  - `Y`: 호출 줄 또는 앞뒤 4줄에 `US_ENC`, 또는 그 TR을 넘기는 **송신 래퍼 함수**(`->trc`를 채우는 함수) 안에서 `stat = US_ENC…`
  - `N`: 프로젝트 폴더에 `US_ENC`가 아예 없음, 또는 송신 래퍼가 `stat`을 `US_PASS`/`US_OOP`/`NULL` 등으로 고정
  - `N?`: `#define` TR인데 사용처 근처·래퍼 어디에도 `US_ENC` 근거 없음
  - `?`: 폴더엔 `US_ENC`가 있으나 이 TR은 판정 근거를 못 찾음(stat을 인자로 받는 래퍼 등) → 사람이 확인
- 요약 표의 `폴더에 US_ENC`는 그 프로젝트 소스 어디에든 `US_ENC`가 있는지다. `있음`이어도 TR마다 쓰는지는 다르다.
- **원장 서비스(svcd)**: 그 프로젝트 소스에 있는 원장 서비스 코드 문자열(`ledger.svcd`에 넣는 8자리, 예 `SONAQ052`). 형식 `[SRCW]xxx[QTRM]999`이면서 맵에서 쓰는 서비스이거나 같은 줄에 `svcd`/`ledger`/`#define`/`SendTR` 등이 있는 것. 어느 TR로 나가는지까지는 따지지 않았다(대부분 pibopbxq, 주문 계열은 `SONAT…`). 변수로 넘기는 svcd(예: IB0000A3 인쇄)는 빠진다.
- 확정은 실행 로그 `[SENDENC] req(US_ENC)=… enc(statENC)=…`로 한다.

## 2. 프로젝트 요약

| 프로젝트 | TR 수 | 원장 TR | 원장 서비스(svcd) | 암호화(Y) | 평문(N) | 평문 추정(N?) | 확인 필요(?) | 폴더에 US_ENC | 사용 서비스(TR) |
|---|---|---|---|---|---|---|---|---|---|
| [APPL/IB0000A1(운영)](#applib0000a1운영) | 3 | 1 | SACMT238 | 3 |  |  |  | 있음 | PIBOPBXQ, pidoaccn, pidoseta |
| [APPL/IB0000A2 - 계좌그룹편집](#applib0000a2---계좌그룹편집) | 2 | 1 |  | 1 |  |  | 1 | 있음 | PIBOTUXQ, PIDOACCN |
| [APPL/IB0000A3 - 인쇄](#applib0000a3---인쇄) | 1 | 1 |  |  | 1 |  |  | 없음 | PIBOPBXQ |
| [APPL/IB0000X8 - 미니종목팝업관리자(운영)](#applib0000x8---미니종목팝업관리자운영) | 3 | 1 | SACAQ601 | 1 |  |  | 2 | 있음 | pibopbxq, PIDOMYST/pidomyst, pooppoop |
| [APPL/IB0000x2 - DDE엑셀시세연동](#applib0000x2---dde엑셀시세연동) | 4 |  | SONAQ052 |  | 4 |  |  | 없음 | ho270102, pibo2701, PIBOSJGO, pidomyst |
| [APPL/IB100300 - 주식클릭주문(운영)](#applib100300---주식클릭주문운영) | 6 | 3 | SACMT238, SONAQ200, SONAQ222 | 2 |  | 4 |  | 있음 | pibopbxq, PIBOSODR, PIHOSCHG, PIBO1003, pibopswd, POOPPOOP |
| [APPL/IB100400+-+주식스탑로스(운영)](#applib100400-주식스탑로스운영) | 5 | 2 | SACMT238, SONAQ052 | 1 |  | 3 | 1 | 있음 | piboPBxQ, PIBOSODR, PIBOSJGO, pidologm, POOPPOOP |
| [APPL/IB100600 - 주식복수종목주문](#applib100600---주식복수종목주문) | 6 | 3 | SACMT238, SONAQ052 |  | 6 |  |  | 없음 | piboPBxQ, PIBOSODR, PIHOSCHG, PIBO1006, PIBOSJGO, POOPPOOP |
| [APPL/IB100700 - 주식복수계좌주문](#applib100700---주식복수계좌주문) | 3 | 2 | SACMT238, SONAQ015, SONAQ038, SONAQ039, SONAQ041, SONAQ113, SONAQ200, SONAT060, SONAT061, SONAT062 |  | 3 |  |  | 없음 | PIBOPBXO, PIBOPBXQ/piboPBxQ, POOPPOOP |
| [APPL/IB100701 - 주식복수계좌설정](#applib100701---주식복수계좌설정) | 1 | 1 | SONAQ038, SONAQ039, SONAT626 |  | 1 |  |  | 없음 | PIBOPBXQ |
| [APPL/IB110600 - 주식실시간매매현황](#applib110600---주식실시간매매현황) | 1 | 1 | SACMT238 |  | 1 |  |  | 없음 | piboPBxQ |
| [APPL/IB190000 - 복수계좌그룹편집](#applib190000---복수계좌그룹편집) | 1 | 1 | SDLDQ003, SDLDT003 | 1 |  |  |  | 있음 | piboPBxQ |
| [APPL/IB191000](#applib191000) | 15 | 3 | SACMQ902, SONAQ052, SONBQ021 | 1 |  | 2 | 12 | 있음 | PIBOFJGO, piboPBxQ/pibopbxq, PIBOTUXQ, PIBO2022, pibo2101, PIBO2805, PIBOSJGO, pidomyst, PIDOSETA, pidouini, pihomyst, pihorsdt, piioaccn, PIIOSETA, pooppoop |
| [APPL/IB192000](#applib192000) | 1 |  |  |  | 1 |  |  | 없음 | pibo1920 |
| [APPL/IB192000_20230831](#applib192000_20230831) | 2 |  |  |  | 2 |  |  | 없음 | pibo1920, POOPPOOP |
| [APPL/IB192100 선물옵션클릭주문특화](#applib192100-선물옵션클릭주문특화) | 4 | 2 | SACMT238 | 3 |  |  | 1 | 있음 | pibofodr, piboPBxQ, PIBO3002, PIBOFCHG |
| [APPL/IB200200 - 관심종목전광판](#applib200200---관심종목전광판) | 2 |  |  |  | 2 |  |  | 없음 | pidomyst, pooppoop |
| [APPL/IB200300 - 손익평가](#applib200300---손익평가) | 3 | 1 | SONAQ052 |  | 3 |  |  | 없음 | PIBOFJGO, PIBOSJGO, POOP0090 |
| [APPL/IB201600(운영)](#applib201600운영) | 1 |  |  |  | 1 |  |  | 없음 | POOPPOOP |
| [APPL/IB202200[멀티쓰레딩]](#applib202200멀티쓰레딩) | 14 | 3 | SONAQ452, SONBQ021 |  | 14 |  |  | 없음 | PIBOFJGO, piboPBxQ, PIBOTUXQ, bo221199, pibf2101, PIBO2022, PIBO2805, PIBOSJG2, pidomemo, pidomyst, PIDOSETA, pihomyst, pihorsdt, pooppoop |
| [APPL/IB202201+-+관심종목설정(운영)](#applib202201-관심종목설정운영) | 4 |  |  |  | 4 |  |  | 없음 | PIBO2805, pidomyst, pihorsdt, pooppoop |
| [APPL/IB202202+-+관심종목설정](#applib202202-관심종목설정) | 4 |  |  |  | 4 |  |  | 없음 | PIBO2805, PIDOMYST/pidomyst, pihorsdt, pooppoop |
| [APPL/IB202700](#applib202700) | 3 |  |  |  | 3 |  |  | 없음 | bo221199, pidomyst, pooppoop |
| [APPL/IB202700[서버최적화]](#applib202700서버최적화) | 14 | 3 | SONAQ452, SONBQ021 |  | 14 |  |  | 없음 | PIBOFJGO, piboPBxQ, PIBOTUXQ, bo221199, pibf2101, PIBO2022, PIBO2805, PIBOSJG2, pidomemo, pidomyst, PIDOSETA, pihomyst, pihorsdt, pooppoop |
| [APPL/IB210100+-+시세변동판](#applib210100-시세변동판) | 1 |  |  |  | 1 |  |  | 없음 | pibf2101 |
| [APPL/IB210200+-+마켓레이더](#applib210200-마켓레이더) | 2 |  |  |  | 2 |  |  | 없음 | pihoscrn, pooppoop |
| [APPL/IB230100+-+장중종목거래원별거래동향(090327)](#applib230100-장중종목거래원별거래동향090327) | 2 |  |  |  | 2 |  |  | 없음 | pino2301, pooppoop |
| [APPL/IB300200 - 선물옵션클릭주문(운영)](#applib300200---선물옵션클릭주문운영) | 6 | 3 | SACMT207, SACMT238, SOFSQ220, SONBQ101 | 3 |  |  | 3 | 있음 | PIBOFODR, PIBOPBXQ/piboPBxQ/pibopbxq, PIBOTUXQ, PIBO3002, PIBOFCAN, PIBOFCHG |
| [APPL/IB300600(운영)](#applib300600운영) | 7 | 3 | SACMT238, SDLDQ003, SONBQ021, SONBQ101 | 4 |  |  | 3 | 있음 | PIBOFJGO, PIBOFODR/pibofodr, piboPBxQ, pibfutp1, PIBO3002, PIBO3006, PIBOFCHG |
| [APPL/IB300700 - 선물옵션복수계좌클릭주문(운영)](#applib300700---선물옵션복수계좌클릭주문운영) | 5 | 2 | SACMT238, SDLDQ003, SONBQ101 | 4 |  |  | 1 | 있음 | pibofodr, piboPBxQ, pibfutp1, PIBO3002, PIBOFCHG |
| [APPL/IB300800+-+선물옵션스탑로스](#applib300800-선물옵션스탑로스) | 6 | 3 | SACMT238, SONAQ052, SONBQ021 | 2 |  | 2 | 2 | 있음 | PIBOFJGO, PIBOFODR/pibofodr, piboPBxQ, PIBOSJGO, pidologm, POOPPOOP |
| [APPL/IB300900-(상품선물클릭주문)(운영)](#applib300900-상품선물클릭주문운영) | 4 | 2 | SACMT238, SDLDQ003, SONBQ101 | 3 |  |  | 1 | 있음 | pibofodr, piboPBxQ, PIBOFCHG, PIHO3002 |
| [APPL/IB301000 - 주식선물클릭주문(운영)](#applib301000---주식선물클릭주문운영) | 5 | 2 | SACMT238, SDLDQ003, SONBQ101 | 4 |  |  | 1 | 있음 | pibofodr, piboPBxQ, pibfutp1, PIBO3002, PIBOFCHG |
| [APPL/IB310600 - 선물실시간매매현황](#applib310600---선물실시간매매현황) | 1 | 1 | SACMT238 |  | 1 |  |  | 없음 | piboPBxQ |
| [APPL/IB315400 - 상품선물옵션복수계좌설정](#applib315400---상품선물옵션복수계좌설정) | 1 | 1 | SONBQ743, SONBQ744 |  | 1 |  |  | 없음 | PIBOPBXQ |
| [APPL/IB401300(운영)](#applib401300운영) | 2 |  |  |  | 2 |  |  | 없음 | pibo401B/pibo401b, pooppoop |
| [APPL/IB401500 - 옵션월물별시세](#applib401500---옵션월물별시세) | 2 |  |  |  | 2 |  |  | 없음 | PIBO4015, POOPPOOP |
| [APPL/IB410100 - 전략분석](#applib410100---전략분석) | 5 | 1 |  |  |  | 5 |  | 있음 | PIBOTUXQ, BO410101, BO410102, PIBO4101, POOPPOOP |
| [APPL/IB420300](#applib420300) | 1 |  |  |  | 1 |  |  | 없음 | PIBF4203 |
| [APPL/IB611000 - 관심펀드](#applib611000---관심펀드) | 2 |  |  |  | 2 |  |  | 없음 | pidomyfd, pihomyfd |
| [APPL/IB650001 - 복수계좌그룹편집](#applib650001---복수계좌그룹편집) | 1 | 1 | SDLDQ003, SDLDT003 | 1 |  |  |  | 있음 | piboPBxQ |
| [APPL/IB771000+-+종합시황(운영)](#applib771000-종합시황운영) | 5 |  |  |  | 5 |  |  | 없음 | pibo7710, pidouini, piho7711, pnewsrch, POOPPOOP |
| [APPL/IB771100 - 시황리서치](#applib771100---시황리서치) | 5 |  |  |  | 5 |  |  | 없음 | pibo7710, pibonews, piho7711, pnewsrch, POOPPOOP |
| [APPL/IB871000 - 복수계좌체결내역](#applib871000---복수계좌체결내역) | 2 | 1 |  | 1 |  |  | 1 | 있음 | pihoschg, pidoseta |
| [APPL/IB877000 - 시장부입력(운영)](#applib877000---시장부입력운영) | 5 |  |  |  | 5 |  |  | 없음 | pibo7710, pibonews, pidosihw, pidotuja, pnewsrch |
| [APPL/IB885200 - 주식클릭주문](#applib885200---주식클릭주문) | 6 | 3 | SONAQ200 | 2 |  | 4 |  | 있음 | pibopbxq, PIBOSCHG, PIBOSODR, PIBO1003, pibopswd, POOPPOOP |
| [APPL/IBNEWSXX(운영)](#applibnewsxx운영) | 1 |  |  |  | 1 |  |  | 없음 | pnewsrch |
| [APPL/IBXXXX00-선옵잔고(운영)](#applibxxxx00-선옵잔고운영) | 4 | 2 | SONAQ052, SONAQ056, SONBQ021 |  | 4 |  |  | 없음 | PIBOFJGO, PIHOFCHG, PIBOSJGO, POOPPOOP |
| [APPL/IBXXXX01-운영](#applibxxxx01-운영) | 4 | 2 | SONAQ056, SONAQ452, SONBQ021 |  | 4 |  |  | 없음 | PIBOFJGO, PIHOFCHG, PIBOSJG2, POOPPOOP |
| [APPL/IBXXXX02](#applibxxxx02) | 4 | 2 | SONAQ052, SONAQ056, SONBQ021 |  | 4 |  |  | 없음 | PIBOFJGO, PIHOFCHG, PIBOSJGO, POOPPOOP |
| [APPL/IBXXXX08 - 시세포착설정](#applibxxxx08---시세포착설정) | 3 |  |  |  | 3 |  |  | 없음 | pidomyst, pihomyst, POOPPOOP |
| [APPL/IBXXXX09](#applibxxxx09) | 1 |  |  |  | 1 |  |  | 없음 | POOPPOOP |
| [APPL/IBXXXX12](#applibxxxx12) | 1 |  |  |  | 1 |  |  | 없음 | PIDOMYST/pidomyst |
| [APPL/IBXXXX13](#applibxxxx13) | 1 |  |  |  | 1 |  |  | 없음 | pidomyst |
| [APPL/TestDLL](#appltestdll) | 3 | 1 | SACMT238, SONAQ338, SONAQ428, SONAQ429 |  |  |  | 3 | 있음 | pibopbxq, poop0200, POOPPOOP |
| [AXIS](#axis) | 18 | 1 | SACMQ101, SACMT279, SAMFQ014, SBPGT104, SBPGT336 | 3 |  |  | 15 | 있음 | pibopbxq, GOOPPOOP, pibfenca, pibfjinf, pibfstup, pibo2018, pibojggb, pibopopu, PIBOSISE, pibostaf, PIBOTICK, pibotran, pidomemo, PIDOMYST, pidouini, pihoerpt, pihoitgy, PMHOUPLD |
| [CONTROL/CX_Account(운영)](#controlcx_account운영) | 3 | 1 | SACAQ029, SACMQ329, SACMQ748, SACMQ902 | 3 |  |  |  | 있음 | pibopbxq, PIBFUSIF, PIDOSETa |
| [CONTROL/CX_Account(운영) - 20240530](#controlcx_account운영---20240530) | 3 | 1 | SACAQ029, SACMQ329, SACMQ748, SACMQ902 | 1 |  |  | 2 | 있음 | pibopbxq, PIBFUSIF, PIDOSETa |
| [CONTROL/CX_ContractX](#controlcx_contractx) | 1 |  |  |  | 1 |  |  | 없음 | pooppoop |
| [CONTROL/CX_INTEREST(운영)](#controlcx_interest운영) | 16 | 3 | SONAQ452, SONBQ021 | 4 |  |  | 12 | 있음 | PIBOFJGO, piboPBxQ, PIBOTUXQ, bo221199, pibf2101, PIBO2022, PIBO2805, PIBOSJG2, pidomemo, pidomyst, PIDOSETA, pihomyst, pihorsdt, piioaccn, PIIOSETA, pooppoop |
| [CONTROL/CX_MARKETMAP(운영)](#controlcx_marketmap운영) | 3 |  |  |  | 3 |  |  | 없음 | pibo2133, PIBO2911, PIDOJID2 |
| [CONTROL/CX_Market](#controlcx_market) | 2 |  |  |  | 2 |  |  | 없음 | bo200522, POOPPOOP |
| [CONTROL/CX_NoticeWeb](#controlcx_noticeweb) | 1 |  |  |  | 1 |  |  | 없음 | PMHOWURL |
| [CONTROL/CX_OOPSise](#controlcx_oopsise) | 1 |  |  |  | 1 |  |  | 없음 | pooppoop |
| [CONTROL/CX_OPTIONRTS](#controlcx_optionrts) | 1 |  |  |  | 1 |  |  | 없음 | pibo401c |
| [CONTROL/CX_OrderCfg](#controlcx_ordercfg) | 2 | 1 | SONBQ101 | 1 |  |  | 1 | 있음 | piboPBxQ, POOPPOOP |
| [CONTROL/CX_PORTFOLIO](#controlcx_portfolio) | 1 |  |  |  | 1 |  |  | 없음 | PIDOMYST/pidomyst |
| [CONTROL/CX_STOPLOSS](#controlcx_stoploss) | 1 |  |  |  | 1 |  |  | 없음 | PIDOLOGM |
| [CONTROL/CX_SimpleAuth](#controlcx_simpleauth) | 1 |  |  |  | 1 |  |  | 없음 | piboatca |
| [CONTROL/CX_WEBEDGE](#controlcx_webedge) | 1 |  |  |  | 1 |  |  | 없음 | PMHOWURL |
| [CONTROL/CX_WebLink(운영)](#controlcx_weblink운영) | 1 |  |  |  | 1 |  |  | 없음 | PMHOWURL |
| [CONTROL/CX_WebLink(운영)_20250821](#controlcx_weblink운영_20250821) | 1 |  |  |  | 1 |  |  | 없음 | PMHOWURL |
| [CONTROL/Cx_MiniChart](#controlcx_minichart) | 1 |  |  |  | 1 |  |  | 없음 | gooppoop |
| [CONTROL/Cx_NotifyEx](#controlcx_notifyex) | 4 | 1 | SONBQ021 |  | 4 |  |  | 없음 | PIBOFJGO, PIBO3101, PIBOFCHG, POOPPOOP |
| [CONTROL/IMaxContainer](#controlimaxcontainer) | 1 | 1 | SACMT518 | 1 |  |  |  | 있음 | pibopbxq |
| [CONTROL/IMaxContainer_](#controlimaxcontainer_) | 1 | 1 | SACMT518 | 1 |  |  |  | 있음 | pibopbxq |
| [CONTROL/cx_Category](#controlcx_category) | 2 |  |  |  | 2 |  |  | 없음 | PIBOJRNK, PIDOMYST/pidomyst |
| [CONTROL/cx_FODepth(운영)](#controlcx_fodepth운영) | 2 |  |  |  | 2 |  |  | 없음 | bo221199, pooppoop |
| [CONTROL/cx_MKcodectrl(운영)](#controlcx_mkcodectrl운영) | 1 |  |  |  | 1 |  |  | 없음 | POOPPOOP |
| [CONTROL/cx_News](#controlcx_news) | 1 |  |  |  | 1 |  |  | 없음 | pihoifns |
| [CONTROL/cx_Price](#controlcx_price) | 1 |  |  |  | 1 |  |  | 없음 | pooppoop |
| [CONTROL/cx_Symbol(운영)](#controlcx_symbol운영) | 2 |  |  |  | 2 |  |  | 없음 | pidomemo, POOPPOOP/pooppoop |
| [CONTROL/cx_codectrl](#controlcx_codectrl) | 1 |  |  |  | 1 |  |  | 없음 | POOPPOOP |
| [CONTROL/cx_codectrl(운영)](#controlcx_codectrl운영) | 1 |  |  |  | 1 |  |  | 없음 | POOPPOOP |
| [CONTROL/cx_codectrl(초성)](#controlcx_codectrl초성) | 1 |  |  |  | 1 |  |  | 없음 | POOPPOOP |
| [CONTROL/cx_codectrlex(운영)](#controlcx_codectrlex운영) | 1 |  |  |  | 1 |  |  | 없음 | POOPPOOP |
| [CONTROL/cx_comboList](#controlcx_combolist) | 1 |  |  |  | 1 |  |  | 없음 | POOPPOOP |
| [CONTROL/cx_depth(운영)](#controlcx_depth운영) | 2 |  |  |  | 2 |  |  | 없음 | PIBO1011, POOPPOOP |
| [CONTROL/cx_libctrl](#controlcx_libctrl) | 1 |  |  | 1 |  |  |  | 있음 | bo221199 |
| [CONTROL/cx_log](#controlcx_log) | 1 |  |  |  | 1 |  |  | 없음 | pidomemo |
| [CONTROL/cx_upload](#controlcx_upload) | 1 |  |  |  | 1 |  |  | 없음 | PMHOUPLD |
| [CONTROL/ibk_chart_dll_20220831](#controlibk_chart_dll_20220831) | 8 | 1 | SONAQ052, SONBQ021 |  |  | 6 | 2 | 있음 | PIBOFJGO, chbohold, chbojrnk, chbospcl, chhoinqu, GOOPHOOP, GOOPPOOP, PIBOSJGO |
| [DLL/glb](#dllglb) | 1 |  |  |  | 1 |  |  | 없음 | pibowglb |
| [DLL/sm](#dllsm) | 3 |  |  |  | 3 |  |  | 없음 | PIBFACLS, pidomyst, PIHOAGLS |
| [H](#h) | 4 |  |  |  |  |  | 4 | 있음 | chbojrnk, chhomyst, pidologm, PIDOSETA |
| [HTS_OpenAPI(운영)/IBKSConnector](#hts_openapi운영ibksconnector) | 20 | 6 | SACAQ504, SACAQ519, SACMQ229, SACMQ913, SACMT238, SBPGT339, SDPBQ001, SDPBQ905, SDPDT901, SDPKT300, SDPKT360, SDPNQ002, SDPNQ031, SDPNQ060, SDPNQ180, SONAQ052, SONAQ200, SONBQ021, SONBQ101, SONBQ105, SONBQ114, SONBQ123, SONBQ504, SONBQ740, SONBT709, SONDQ304, SONDQ401, SSLAQ826, SSLBQ033 | 5 |  |  | 15 | 있음 | pibofjgo, pibofodr, piboPBxQ, piboschg, pibosodr, pihofchg, bo292101, pibo1003, pibo3002, PIBO4013, pibo5101, pibo5102, pibo5103, pibo5104, pibosjgo, pibotran, pidouini, pihocust, pihoitgy, pooppoop |
| [HTS_OpenAPI(운영)/IBKSConnector_test](#hts_openapi운영ibksconnector_test) | 24 | 7 | COSAQ003, COSAQ005, COSAQ027, COSAQ058, COSAQ208, COSAT003, COSCQ002, SACAQ504, SACAQ519, SACMQ229, SACMQ913, SACMT238, SBPGT339, SDPBQ001, SDPBQ005, SDPBQ905, SDPDQ099, SDPDT080, SDPDT901, SDPKT169, SDPKT183, SDPKT300, SDPKT360, SDPNQ002, SDPNQ031, SDPNQ060, SDPNQ180, SDPWQ002, SONAQ052, SONAQ200, SONAT000, SONBQ021, SONBQ101, SONBQ105, SONBQ114, SONBQ123, SONBQ504, SONBQ740, SONBT709, SONDQ304, SONDQ401, SSLAQ826, SSLBQ033 | 9 |  |  | 15 | 있음 | pibofjgo, pibofodr, pibogodr, piboPBxQ, pibosodr, pihofchg, pihoschg, bo292101, GOOPHOOP, pibo1003, pibo3002, PIBO4013, pibo5101, pibo5102, pibo5103, pibo5104, pibosjg2, pibosjgo, pibotran, pidouini, pihocust, pihoitgy, pino2901, pooppoop |
| [IBK_DRFN/ProjSrc](#ibk_drfnprojsrc) | 23 | 1 | SONAQ052, SONAQ200, SONBQ021, SONBQ101, SONBT001 |  | 1 | 15 | 7 | 있음 | PIBOFJGO, GOOPHOOP, pibopswd, PIBOSJGO, PIDOMYST, pidosyst, pijs0110, pijs0111, pijs0112, pijs0361, pijs0362, pijs0366, pijs0368, pijs0370, pijs0371, pijs0380, pijs0400, pijs0410, pijs0420, pijs0430, pijs0500, poop0090, POOPPOOP/pooppoop |
| [TestDlg-b_TestDlg/TestDlg-b_TestDlg](#testdlg-b_testdlgtestdlg-b_testdlg) | 5 |  |  |  |  |  | 5 | 있음 | AXISENCX, piboac10, pidouini, PMHOUPLD, pooppoop |
| [ibks/Wizard](#ibkswizard) | 3 |  |  |  |  |  | 3 | 있음 | AXLOGONC, AXLOGONE, pidomyst |
| [ibks/Wizard_test](#ibkswizard_test) | 2 |  | SACMT238 |  |  |  | 2 | 있음 | AXLOGONC, pidomyst |
| [ibks/dll](#ibksdll) | 1 |  |  |  | 1 |  |  | 없음 | pibfwglb |
| [ibks/h](#ibksh) | 1 |  |  |  |  |  | 1 | 있음 | PIIOSETA |
| [ibks/sock_log](#ibkssock_log) | 1 |  |  |  | 1 |  |  | 없음 | pibopswd |
| [python](#python) | 10 | 5 | SACAQ519, SACMQ229, SACMQ913, SACMT238, SBPGT339, SDPBQ001, SDPBQ905, SDPKT300, SDPKT360, SDPNQ002, SDPNQ031, SDPNQ060, SDPNQ180, SONAQ200, SONBQ101, SONBQ105, SONBQ114, SONBQ123, SONBQ504, SONBQ740, SONBT709, SONDQ304, SONDQ401, SSLAQ826, SSLBQ033 |  | 10 |  |  | 없음 | pibofjgo, pibofodr, piboschg, pibosodr, pihofchg, bo292101, PIBO4013, pibosjgo, pino2901, pooppoop |
| [tools](#tools) | 1 | 1 | SONAQ411 |  | 1 |  |  | 없음 | piboPBxQ/pibopbxq |

## 3. 프로젝트별 상세

### APPL/IB0000A1(운영)

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOPBXQ` | 조회공통 | Y | accout.h:7[Y] |
| `pidoaccn` |  | Y | accout.h:6[Y] |
| `pidoseta` |  | Y | MapForm.cpp:1540[Y] |

원장 서비스(svcd): `SACMT238` (MapForm.cpp:498 외 1)

### APPL/IB0000A2 - 계좌그룹편집

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOTUXQ` | 원장헤더 | ? | mapForm.cpp:1309[?], mapForm.cpp:1612[?], mapForm.cpp:1635[?], mapForm.cpp:1649[?] |
| `PIDOACCN` |  | Y | mapForm.cpp:38[Y] |

### APPL/IB0000A3 - 인쇄

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOPBXQ` | 조회공통 | N | MainDlg.cpp:557[N] |

### APPL/IB0000X8 - 미니종목팝업관리자(운영)

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibopbxq` | 조회공통 | Y | MapWnd.cpp:2785[Y] |
| `PIDOMYST/pidomyst` |  | N1 ?1 | MapWnd.cpp:2151[N], ioformat.h:6[?] |
| `pooppoop` |  | ? | MapWnd.cpp:728[?] |

원장 서비스(svcd): `SACAQ601` (MapWnd.cpp:2768)

### APPL/IB0000x2 - DDE엑셀시세연동

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `ho270102` |  | N | MapWnd.cpp:3038[N] |
| `pibo2701` |  | N | MapWnd.cpp:2996[N] |
| `PIBOSJGO` |  | N | MapWnd.cpp:2898[N] |
| `pidomyst` |  | N | InterMon.h:5[N] |

원장 서비스(svcd): `SONAQ052` (MapWnd.cpp:2878)

### APPL/IB100300 - 주식클릭주문(운영)

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibopbxq` | 조회공통 | N? | UserDefine.h:118[N?] |
| `PIBOSODR` | 원장헤더 | Y | UserDefine.h:115[Y] |
| `PIHOSCHG` | 원장헤더 | Y | UserDefine.h:114[Y] |
| `PIBO1003` |  | N? | UserDefine.h:113[N?] |
| `pibopswd` |  | N? | UserDefine.h:119[N?] |
| `POOPPOOP` |  | N? | UserDefine.h:116[N?] |

원장 서비스(svcd): `SACMT238` (UserDefine.h:120), `SONAQ200` (UserDefine.h:129), `SONAQ222` (UserDefine.h:130)

### APPL/IB100400+-+주식스탑로스(운영)

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `piboPBxQ` | 조회공통 | ? | MainWnd.cpp:4034[?] |
| `PIBOSODR` | 원장헤더 | N? | hdr_inc.h:113[N?] |
| `PIBOSJGO` |  | Y | hdr_inc.h:110[Y] |
| `pidologm` |  | N? | hdr_inc.h:114[N?] |
| `POOPPOOP` |  | N? | hdr_inc.h:112[N?] |

원장 서비스(svcd): `SACMT238` (MainWnd.cpp:3997), `SONAQ052` (hdr_inc.h:111)

### APPL/IB100600 - 주식복수종목주문

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `piboPBxQ` | 조회공통 | N | MapWnd.cpp:1032[N] |
| `PIBOSODR` | 원장헤더 | N | ModCanWnd.cpp:1225[N], OrderWnd.cpp:935[N] |
| `PIHOSCHG` | 원장헤더 | N | ModCanWnd.cpp:962[N] |
| `PIBO1006` |  | N | ModCanWnd.cpp:825[N], ModCanWnd.cpp:827[N], OrderWnd.cpp:1163[N], OrderWnd.cpp:1165[N] |
| `PIBOSJGO` |  | N | OrderWnd.cpp:593[N] |
| `POOPPOOP` |  | N | ModCanWnd.cpp:636[N] |

원장 서비스(svcd): `SACMT238` (MapWnd.cpp:987), `SONAQ052` (OrderWnd.cpp:573)

### APPL/IB100700 - 주식복수계좌주문

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOPBXO` | 원장헤더 | N | BuyWnd.cpp:944[N], CancelWnd.cpp:1105[N], ModifyWnd.cpp:1344[N], SellWnd.cpp:1008[N] |
| `PIBOPBXQ/piboPBxQ` | 조회공통 | N | BuyWnd.cpp:1332[N], CancelWnd.cpp:543[N], CancelWnd.cpp:618[N], MapWnd.cpp:818[N], MapWnd.cpp:1252[N], MapWnd.cpp:1540[N] 외 3 |
| `POOPPOOP` |  | N | BuyWnd.cpp:456[N], CancelWnd.cpp:401[N], MapWnd.cpp:1117[N], ModifyWnd.cpp:483[N], SellWnd.cpp:440[N] |

원장 서비스(svcd): `SACMT238` (MapWnd.cpp:1507), `SONAQ015` (CancelWnd.cpp:508 외 1), `SONAQ038` (MapWnd.cpp:806), `SONAQ039` (MapWnd.cpp:1241), `SONAQ041` (CancelWnd.cpp:580 외 1), `SONAQ113` (SellWnd.cpp:543), `SONAQ200` (BuyWnd.cpp:1294), `SONAT060` (BuyWnd.cpp:782 외 1), `SONAT061` (ModifyWnd.cpp:1170), `SONAT062` (CancelWnd.cpp:1028)

### APPL/IB100701 - 주식복수계좌설정

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOPBXQ` | 조회공통 | N | MapWnd.cpp:865[N], MapWnd.cpp:1008[N], MapWnd.cpp:1113[N] |

원장 서비스(svcd): `SONAQ038` (MapWnd.cpp:854), `SONAQ039` (MapWnd.cpp:1101), `SONAT626` (MapWnd.cpp:996)

### APPL/IB110600 - 주식실시간매매현황

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `piboPBxQ` | 조회공통 | N | MapWnd.cpp:735[N] |

원장 서비스(svcd): `SACMT238` (MapWnd.cpp:704)

### APPL/IB190000 - 복수계좌그룹편집

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `piboPBxQ` | 조회공통 | Y | MapWnd.cpp:128[Y], MapWnd.cpp:228[Y], MapWnd.cpp:1321[Y], MapWnd.cpp:1602[Y] |

원장 서비스(svcd): `SDLDQ003` (MapWnd.cpp:114 외 1), `SDLDT003` (MapWnd.cpp:1281 외 1)

### APPL/IB191000

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | ? | treewnd.cpp:3318[?] |
| `piboPBxQ/pibopbxq` | 조회공통 | Y1 ?2 | treewnd.cpp:2343[Y], treewnd.cpp:3265[?], treewnd.cpp:3420[?] |
| `PIBOTUXQ` | 원장헤더 | ? | treewnd.cpp:2484[?] |
| `PIBO2022` |  | ? | GridWnd.cpp:8573[?], treewnd.cpp:2724[?] |
| `pibo2101` |  | N? | sharemsg.h:908[N?] |
| `PIBO2805` |  | ? | treewnd.cpp:429[?], treewnd.cpp:531[?] |
| `PIBOSJGO` |  | ? | treewnd.cpp:3377[?] |
| `pidomyst` |  | N? | sharemsg.h:589[N?] |
| `PIDOSETA` |  | ? | treewnd.cpp:2281[?] |
| `pidouini` |  | ? | GroupWnd.cpp:160[?] |
| `pihomyst` |  | ? | sharemsg.h:590[?] |
| `pihorsdt` |  | ? | treewnd.cpp:452[?] |
| `piioaccn` |  | ? | treewnd.cpp:2441[?] |
| `PIIOSETA` |  | ? | treewnd.cpp:2270[?] |
| `pooppoop` |  | ? | GridWnd.cpp:2015[?] |

원장 서비스(svcd): `SACMQ902` (treewnd.cpp:2327), `SONAQ052` (sharemsg.h:1127), `SONBQ021` (sharemsg.h:1126)

### APPL/IB192000

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibo1920` |  | N | MainWnd.cpp:1287[N] |

### APPL/IB192000_20230831

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibo1920` |  | N | MainWnd.cpp:1296[N] |
| `POOPPOOP` |  | N | MainWnd.cpp:185[N] |

### APPL/IB192100 선물옵션클릭주문특화

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibofodr` | 원장헤더 | Y | MapWnd.cpp:1670[Y], MapWnd.cpp:1732[Y], MapWnd.cpp:2083[Y], MapWnd.cpp:2111[Y] |
| `piboPBxQ` | 조회공통 | Y | MapWnd.cpp:886[Y] |
| `PIBO3002` |  | ? | MapWnd.cpp:737[?] |
| `PIBOFCHG` |  | Y | MapWnd.cpp:988[Y] |

원장 서비스(svcd): `SACMT238` (MapWnd.cpp:875)

### APPL/IB200200 - 관심종목전광판

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pidomyst` |  | N | ioformat.h:8[N] |
| `pooppoop` |  | N | MapDlg.cpp:678[N], MapWnd.cpp:830[N] |

### APPL/IB200300 - 손익평가

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | N | JangoDlg.cpp:199[N] |
| `PIBOSJGO` |  | N | JangoDlg.cpp:212[N] |
| `POOP0090` |  | N | MapWnd.cpp:1561[N] |

원장 서비스(svcd): `SONAQ052` (JangoDlg.cpp:182)

### APPL/IB201600(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `POOPPOOP` |  | N | SiseWnd.cpp:946[N] |

### APPL/IB202200[멀티쓰레딩]

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | N | treewnd.cpp:4245[N] |
| `piboPBxQ` | 조회공통 | N | treewnd.cpp:4205[N], treewnd.cpp:4330[N] |
| `PIBOTUXQ` | 원장헤더 | N | treewnd.cpp:3230[N] |
| `bo221199` |  | N | MainWnd.cpp:2178[N] |
| `pibf2101` |  | N | sharemsg.h:1326[N] |
| `PIBO2022` |  | N | GridWnd.cpp:8097[N], treewnd.cpp:3472[N], treewnd.cpp:3476[N] |
| `PIBO2805` |  | N | treewnd.cpp:568[N], treewnd.cpp:685[N] |
| `PIBOSJG2` |  | N | treewnd.cpp:4287[N] |
| `pidomemo` |  | N | MainWnd.cpp:1820[N], MainWnd.cpp:2540[N], Memo.cpp:330[N], Memo.cpp:382[N] |
| `pidomyst` |  | N | sharemsg.h:683[N] |
| `PIDOSETA` |  | N | treewnd.cpp:3170[N] |
| `pihomyst` |  | N | sharemsg.h:684[N] |
| `pihorsdt` |  | N | treewnd.cpp:594[N] |
| `pooppoop` |  | N | GridWnd.cpp:2166[N] |

원장 서비스(svcd): `SONAQ452` (sharemsg.h:1546), `SONBQ021` (sharemsg.h:1544)

### APPL/IB202201+-+관심종목설정(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBO2805` |  | N | MapWnd.cpp:1317[N], MapWnd.cpp:1393[N] |
| `pidomyst` |  | N | ioformat.h:8[N] |
| `pihorsdt` |  | N | MapWnd.cpp:1255[N] |
| `pooppoop` |  | N | MapWnd.cpp:342[N] |

### APPL/IB202202+-+관심종목설정

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBO2805` |  | N | MapWnd.cpp:1468[N], MapWnd.cpp:1544[N] |
| `PIDOMYST/pidomyst` |  | N | MapWnd.cpp:2113[N], MapWnd.cpp:2137[N], ioformat.h:6[N] |
| `pihorsdt` |  | N | MapWnd.cpp:1405[N] |
| `pooppoop` |  | N | MapWnd.cpp:498[N] |

### APPL/IB202700

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `bo221199` |  | N | MainWnd.cpp:870[N] |
| `pidomyst` |  | N | ioformat.h:6[N] |
| `pooppoop` |  | N | GridWnd.cpp:2043[N], GridWnd.cpp:3661[N] |

### APPL/IB202700[서버최적화]

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | N | treewnd.cpp:4281[N] |
| `piboPBxQ` | 조회공통 | N | treewnd.cpp:4241[N], treewnd.cpp:4366[N] |
| `PIBOTUXQ` | 원장헤더 | N | treewnd.cpp:3266[N] |
| `bo221199` |  | N | MainWnd.cpp:2193[N] |
| `pibf2101` |  | N | sharemsg.h:1328[N] |
| `PIBO2022` |  | N | GridWnd.cpp:7984[N], treewnd.cpp:3508[N], treewnd.cpp:3512[N] |
| `PIBO2805` |  | N | treewnd.cpp:568[N], treewnd.cpp:685[N] |
| `PIBOSJG2` |  | N | treewnd.cpp:4323[N] |
| `pidomemo` |  | N | MainWnd.cpp:1820[N], MainWnd.cpp:2568[N], Memo.cpp:330[N], Memo.cpp:382[N] |
| `pidomyst` |  | N | sharemsg.h:684[N] |
| `PIDOSETA` |  | N | treewnd.cpp:3206[N] |
| `pihomyst` |  | N | sharemsg.h:685[N] |
| `pihorsdt` |  | N | treewnd.cpp:594[N] |
| `pooppoop` |  | N | GridWnd.cpp:2169[N] |

원장 서비스(svcd): `SONAQ452` (sharemsg.h:1548), `SONBQ021` (sharemsg.h:1546)

### APPL/IB210100+-+시세변동판

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibf2101` |  | N | misc.h:102[N] |

### APPL/IB210200+-+마켓레이더

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pihoscrn` |  | N | misc.h:103[N] |
| `pooppoop` |  | N | misc.h:104[N] |

### APPL/IB230100+-+장중종목거래원별거래동향(090327)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pino2301` |  | N | misc.h:183[N] |
| `pooppoop` |  | N | misc.h:184[N] |

### APPL/IB300200 - 선물옵션클릭주문(운영)

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFODR` | 원장헤더 | Y | MapWnd.cpp:1735[Y] |
| `PIBOPBXQ/piboPBxQ/pibopbxq` | 조회공통 | Y2 ?4 | MapWnd.cpp:1824[?], MapWnd.cpp:1828[?], MapWnd.cpp:1850[?], MapWnd.cpp:2405[Y], MapWnd.cpp:2449[?], MapWnd.cpp:2482[Y] |
| `PIBOTUXQ` | 원장헤더 | ? | MapWnd.cpp:1873[?] |
| `PIBO3002` |  | ? | MapWnd.cpp:507[?] |
| `PIBOFCAN` |  | ? | MapWnd.cpp:1902[?], MapWnd.cpp:1906[?] |
| `PIBOFCHG` |  | Y | MapWnd.cpp:1973[Y] |

원장 서비스(svcd): `SACMT207` (MapWnd.cpp:2430), `SACMT238` (MapWnd.cpp:2383 외 1), `SOFSQ220` (MapWnd.cpp:1836), `SONBQ101` (MapWnd.cpp:1796)

### APPL/IB300600(운영)

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | ? | OrderWnd.cpp:492[?] |
| `PIBOFODR/pibofodr` | 원장헤더 | Y5 ?2 | MapWnd.cpp:2255[Y], MapWnd.cpp:2489[Y], MapWnd.cpp:2656[Y], MapWnd.cpp:2719[Y], MapWnd.cpp:2781[Y], ModCanWnd.cpp:726[?] 외 1 |
| `piboPBxQ` | 조회공통 | Y | Control2Wnd.cpp:398[Y], ControlWnd.cpp:2328[Y], ControlWnd.cpp:2332[Y], MapWnd.cpp:3043[Y], MapWnd.cpp:3089[Y], MapWnd.cpp:3289[Y] |
| `pibfutp1` |  | Y | MapWnd.cpp:3062[Y] |
| `PIBO3002` |  | ? | MapWnd.cpp:887[?] |
| `PIBO3006` |  | ? | ModCanWnd.cpp:317[?], OrderWnd.cpp:966[?] |
| `PIBOFCHG` |  | Y1 ?1 | MapWnd.cpp:1469[Y], ModCanWnd.cpp:405[?] |

원장 서비스(svcd): `SACMT238` (MapWnd.cpp:3267), `SDLDQ003` (MapWnd.cpp:3033 외 1), `SONBQ021` (OrderWnd.cpp:473), `SONBQ101` (Control2Wnd.cpp:368 외 1)

### APPL/IB300700 - 선물옵션복수계좌클릭주문(운영)

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibofodr` | 원장헤더 | Y | MapWnd.cpp:1828[Y], MapWnd.cpp:2042[Y], MapWnd.cpp:2212[Y], MapWnd.cpp:2274[Y] |
| `piboPBxQ` | 조회공통 | Y | Control2Wnd.cpp:399[Y], ControlWnd.cpp:1797[Y], ControlWnd.cpp:1801[Y], MapWnd.cpp:2536[Y], MapWnd.cpp:2582[Y], MapWnd.cpp:2779[Y] |
| `pibfutp1` |  | Y | MapWnd.cpp:2555[Y] |
| `PIBO3002` |  | ? | MapWnd.cpp:753[?] |
| `PIBOFCHG` |  | Y | MapWnd.cpp:1152[Y] |

원장 서비스(svcd): `SACMT238` (MapWnd.cpp:2767), `SDLDQ003` (MapWnd.cpp:2526 외 1), `SONBQ101` (Control2Wnd.cpp:369 외 1)

### APPL/IB300800+-+선물옵션스탑로스

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | Y | MainWnd.cpp:2549[Y] |
| `PIBOFODR/pibofodr` | 원장헤더 | Y1 ?1 | MainWnd.cpp:3595[Y], hdr_inc.h:115[?] |
| `piboPBxQ` | 조회공통 | ? | MainWnd.cpp:4951[?] |
| `PIBOSJGO` |  | ? | hdr_inc.h:112[?] |
| `pidologm` |  | N? | hdr_inc.h:116[N?] |
| `POOPPOOP` |  | N? | hdr_inc.h:114[N?] |

원장 서비스(svcd): `SACMT238` (MainWnd.cpp:4915), `SONAQ052` (hdr_inc.h:113), `SONBQ021` (MainWnd.cpp:2523)

### APPL/IB300900-(상품선물클릭주문)(운영)

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibofodr` | 원장헤더 | Y | MapWnd.cpp:1718[Y], MapWnd.cpp:1899[Y], MapWnd.cpp:2063[Y], MapWnd.cpp:2125[Y] |
| `piboPBxQ` | 조회공통 | Y | Control2Wnd.cpp:396[Y], ControlWnd.cpp:1392[Y], ControlWnd.cpp:1396[Y], MapWnd.cpp:2388[Y], MapWnd.cpp:2415[Y], MapWnd.cpp:2585[Y] |
| `PIBOFCHG` |  | Y | MapWnd.cpp:1053[Y] |
| `PIHO3002` |  | ? | MapWnd.cpp:712[?] |

원장 서비스(svcd): `SACMT238` (MapWnd.cpp:2563), `SDLDQ003` (MapWnd.cpp:2378 외 1), `SONBQ101` (Control2Wnd.cpp:368 외 1)

### APPL/IB301000 - 주식선물클릭주문(운영)

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibofodr` | 원장헤더 | Y | MapWnd.cpp:2077[Y], MapWnd.cpp:2313[Y], MapWnd.cpp:2480[Y], MapWnd.cpp:2542[Y] |
| `piboPBxQ` | 조회공통 | Y | Control2Wnd.cpp:398[Y], ControlWnd.cpp:1840[Y], ControlWnd.cpp:1844[Y], MapWnd.cpp:2804[Y], MapWnd.cpp:2848[Y], MapWnd.cpp:3056[Y] |
| `pibfutp1` |  | Y | MapWnd.cpp:2821[Y] |
| `PIBO3002` |  | ? | MapWnd.cpp:865[?] |
| `PIBOFCHG` |  | Y | MapWnd.cpp:1393[Y] |

원장 서비스(svcd): `SACMT238` (MapWnd.cpp:3026), `SDLDQ003` (MapWnd.cpp:2794 외 1), `SONBQ101` (Control2Wnd.cpp:368 외 1)

### APPL/IB310600 - 선물실시간매매현황

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `piboPBxQ` | 조회공통 | N | MapWnd.cpp:676[N] |

원장 서비스(svcd): `SACMT238` (MapWnd.cpp:645)

### APPL/IB315400 - 상품선물옵션복수계좌설정

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOPBXQ` | 조회공통 | N | MapWnd.cpp:909[N], MapWnd.cpp:1081[N] |

원장 서비스(svcd): `SONBQ743` (MapWnd.cpp:897), `SONBQ744` (MapWnd.cpp:1068)

### APPL/IB401300(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibo401B/pibo401b` |  | N | MapWnd.cpp:1229[N], MapWnd.cpp:1236[N] |
| `pooppoop` |  | N | MapWnd.cpp:1242[N], MapWnd.cpp:1249[N], MapWnd.cpp:1261[N], MapWnd.cpp:1269[N], MapWnd.cpp:1454[N] |

### APPL/IB401500 - 옵션월물별시세

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBO4015` |  | N | MapWnd.cpp:975[N] |
| `POOPPOOP` |  | N | MapWnd.cpp:985[N], MapWnd.cpp:989[N], MapWnd.cpp:994[N] |

### APPL/IB410100 - 전략분석

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOTUXQ` | 원장헤더 | N? | MapWnd.cpp:51[N?] |
| `BO410101` |  | N? | message.h:266[N?] |
| `BO410102` |  | N? | message.h:272[N?] |
| `PIBO4101` |  | N? | message.h:190[N?] |
| `POOPPOOP` |  | N? | message.h:187[N?] |

### APPL/IB420300

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBF4203` |  | N | MapWnd.cpp:18[N] |

### APPL/IB611000 - 관심펀드

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pidomyfd` |  | N | Dlg.cpp:274[N], Dlg.cpp:281[N], Dlg.cpp:493[N], Dlg.cpp:510[N], Dlg.cpp:1823[N], Dlg.cpp:1857[N] 외 3 |
| `pihomyfd` |  | N | Dlg.cpp:338[N], Dlg.cpp:528[N], Dlg.cpp:529[N], Dlg.cpp:3600[N], EditGroup.cpp:925[N], EditGroup.cpp:926[N] 외 2 |

### APPL/IB650001 - 복수계좌그룹편집

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `piboPBxQ` | 조회공통 | Y | MapWnd.cpp:122[Y], MapWnd.cpp:224[Y], MapWnd.cpp:1221[Y], MapWnd.cpp:1501[Y] |

원장 서비스(svcd): `SDLDQ003` (MapWnd.cpp:108 외 1), `SDLDT003` (MapWnd.cpp:1181 외 1)

### APPL/IB771000+-+종합시황(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibo7710` |  | N | MapDlg.cpp:4251[N] |
| `pidouini` |  | N | MapDlg.cpp:9042[N] |
| `piho7711` |  | N | MapDlg.cpp:3961[N] |
| `pnewsrch` |  | N | MapDlg.cpp:3521[N] |
| `POOPPOOP` |  | N | MapDlg.cpp:4974[N] |

### APPL/IB771100 - 시황리서치

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibo7710` |  | N | MapDlg.cpp:3033[N] |
| `pibonews` |  | N | MapDlg.cpp:2356[N] |
| `piho7711` |  | N | MapDlg.cpp:2802[N] |
| `pnewsrch` |  | N | MapDlg.cpp:2326[N] |
| `POOPPOOP` |  | N | MapDlg.cpp:3786[N] |

### APPL/IB871000 - 복수계좌체결내역

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pihoschg` | 원장헤더 | Y | MapWnd.cpp:689[Y] |
| `pidoseta` |  | ? | MapWnd.cpp:387[?] |

### APPL/IB877000 - 시장부입력(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibo7710` |  | N | SiHwang.cpp:135[N] |
| `pibonews` |  | N | SiHwang.cpp:438[N] |
| `pidosihw` |  | N | SiHwang.cpp:590[N], SiHwang.cpp:690[N], SiHwang.cpp:721[N], SiHwang.cpp:752[N] |
| `pidotuja` |  | N | Tujaja.cpp:683[N], Tujaja.cpp:744[N] |
| `pnewsrch` |  | N | SiHwang.cpp:444[N] |

### APPL/IB885200 - 주식클릭주문

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibopbxq` | 조회공통 | N? | UserDefine.h:101[N?] |
| `PIBOSCHG` | 원장헤더 | Y | UserDefine.h:97[Y] |
| `PIBOSODR` | 원장헤더 | Y | UserDefine.h:98[Y] |
| `PIBO1003` |  | N? | UserDefine.h:96[N?] |
| `pibopswd` |  | N? | UserDefine.h:102[N?] |
| `POOPPOOP` |  | N? | UserDefine.h:99[N?] |

원장 서비스(svcd): `SONAQ200` (UserDefine.h:109)

### APPL/IBNEWSXX(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pnewsrch` |  | N | MapWnd.cpp:434[N] |

### APPL/IBXXXX00-선옵잔고(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | N | MapWnd.cpp:593[N] |
| `PIHOFCHG` | 원장헤더 | N | MapWnd.cpp:922[N] |
| `PIBOSJGO` |  | N | MapWnd.cpp:621[N] |
| `POOPPOOP` |  | N | MapWnd.cpp:1787[N] |

원장 서비스(svcd): `SONAQ052` (DefineAll.h:55), `SONAQ056` (DefineAll.h:57), `SONBQ021` (DefineAll.h:56)

### APPL/IBXXXX01-운영

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | N | MapWnd.cpp:700[N] |
| `PIHOFCHG` | 원장헤더 | N | MapWnd.cpp:1053[N] |
| `PIBOSJG2` |  | N | MapWnd.cpp:736[N] |
| `POOPPOOP` |  | N | MapWnd.cpp:1981[N] |

원장 서비스(svcd): `SONAQ056` (DefineAll.h:59), `SONAQ452` (DefineAll.h:57), `SONBQ021` (DefineAll.h:58)

### APPL/IBXXXX02

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | N | MapWnd.cpp:520[N] |
| `PIHOFCHG` | 원장헤더 | N | MapWnd.cpp:827[N] |
| `PIBOSJGO` |  | N | MapWnd.cpp:537[N] |
| `POOPPOOP` |  | N | MapWnd.cpp:1705[N] |

원장 서비스(svcd): `SONAQ052` (DefineAll.h:55), `SONAQ056` (DefineAll.h:57), `SONBQ021` (DefineAll.h:56)

### APPL/IBXXXX08 - 시세포착설정

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pidomyst` |  | N | mapForm.cpp:59[N] |
| `pihomyst` |  | N | mapForm.cpp:60[N] |
| `POOPPOOP` |  | N | mapForm.cpp:2042[N] |

### APPL/IBXXXX09

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `POOPPOOP` |  | N | mapWnd.cpp:410[N] |

### APPL/IBXXXX12

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIDOMYST/pidomyst` |  | N | IBXXXX12/CHDwnd.cpp:332[N], IBXXXX12/CHDwnd.cpp:383[N], IBXXXX12/CHiddenWnd.cpp:105[N], IBXXXX12/CHiddenWnd.cpp:132[N], IBXXXX12/CMapWnd.cpp:157[N], IBXXXX12/CMapWnd.cpp:184[N] 외 1 |

### APPL/IBXXXX13

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pidomyst` |  | N | IBXXXX13/ioformat.h:8[N] |

### APPL/TestDLL

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibopbxq` | 조회공통 | ? | TestDLL/TestDLL/CMainWnd.cpp:485[?], TestDLL/TestDLL/CMainWnd.cpp:560[?], TestDLL/TestDLL/CMainWnd.cpp:747[?], TestDLL/TestDLL/CMainWnd.cpp:788[?], TestDLL/TestDLL/CMainWnd.cpp:827[?], TestDLL/TestDLL/CMainWnd.cpp:976[?] |
| `poop0200` |  | ? | TestDLL/TestDLL/CMainWnd.cpp:201[?], TestDLL/TestDLL/CMainWnd.cpp:895[?] |
| `POOPPOOP` |  | ? | TestDLL/TestDLL/CMainWnd.cpp:567[?], TestDLL/TestDLL/CSampleWnd.cpp:286[?], TestDLL/TestDLL/CSampleWnd.cpp:312[?] |

원장 서비스(svcd): `SACMT238` (TestDLL/TestDLL/CMainWnd.cpp:544), `SONAQ338` (TestDLL/TestDLL/CMainWnd.cpp:693 외 1), `SONAQ428` (TestDLL/TestDLL/CMainWnd.cpp:758), `SONAQ429` (TestDLL/TestDLL/CMainWnd.cpp:799)

### AXIS

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibopbxq` | 조회공통 | Y3 ?2 | EmpPassChangeDlg.cpp:162[Y], MainFrm.cpp:17519[?], MainFrm.cpp:17538[?], MainFrm.cpp:17562[Y], MainFrm.cpp:17603[Y] |
| `GOOPPOOP` |  | ? | MainFrm.cpp:22455[?] |
| `pibfenca` |  | ? | MainFrm.cpp:7857[?] |
| `pibfjinf` |  | ? | MainFrm.cpp:31256[?] |
| `pibfstup` |  | ? | MainFrm.cpp:29035[?] |
| `pibo2018` |  | ? | MainFrm.cpp:7840[?] |
| `pibojggb` |  | Y | MainFrm.cpp:32284[Y], MainFrm.cpp:32286[Y] |
| `pibopopu` |  | Y | MainFrm.cpp:17634[Y] |
| `PIBOSISE` |  | ? | MainFrm.cpp:4264[?], MainFrm.cpp:18083[?], MainFrm.cpp:19417[?] |
| `pibostaf` |  | ? | MainFrm.cpp:32034[?] |
| `PIBOTICK` |  | ? | MainFrm.cpp:18056[?], MainFrm.cpp:19392[?] |
| `pibotran` |  | ? | MainFrm.cpp:28271[?], MainFrm.cpp:28321[?] |
| `pidomemo` |  | ? | MainFrm.cpp:31928[?] |
| `PIDOMYST` |  | ? | MainFrm.cpp:741[?], MainFrm.cpp:742[?], MainFrm.cpp:4229[?], MainFrm.cpp:4254[?], MainFrm.cpp:4311[?] |
| `pidouini` |  | ? | MainFrm.cpp:19662[?], MainFrm.cpp:19691[?], MainFrm.cpp:19746[?], MainFrm.cpp:19768[?], MainFrm.cpp:27006[?], MainFrm.cpp:27041[?] 외 11 |
| `pihoerpt` |  | ? | MainFrm.cpp:18812[?], MainFrm.cpp:22959[?], MainFrm.cpp:22963[?], MainFrm.cpp:23781[?], MainFrm.cpp:23855[?] |
| `pihoitgy` |  | ? | MainFrm.cpp:29096[?], MainFrm.cpp:29138[?] |
| `PMHOUPLD` |  | ? | CUploadFile.cpp:167[?] |

원장 서비스(svcd): `SACMQ101` (MainFrm.cpp:17511), `SACMT279` (MainFrm.cpp:17585), `SAMFQ014` (MainFrm.cpp:17531), `SBPGT104` (EmpPassChangeDlg.cpp:151), `SBPGT336` (MainFrm.cpp:17551)

### CONTROL/CX_Account(운영)

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibopbxq` | 조회공통 | Y | AccountCtrl.cpp:4034[Y], AccountCtrl.cpp:4113[Y], AccountCtrl.cpp:4188[Y], AccountCtrl.cpp:6080[Y] |
| `PIBFUSIF` |  | Y | AccountCtrl.cpp:5323[Y] |
| `PIDOSETa` |  | Y | AccountCtrl.cpp:2335[Y] |

원장 서비스(svcd): `SACAQ029` (AccountCtrl.cpp:6061), `SACMQ329` (AccountCtrl.cpp:3096 외 1), `SACMQ748` (AccountCtrl.cpp:3101 외 1), `SACMQ902` (AccountCtrl.cpp:4175)

### CONTROL/CX_Account(운영) - 20240530

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibopbxq` | 조회공통 | Y | AccountCtrl.cpp:3681[Y], AccountCtrl.cpp:3760[Y], AccountCtrl.cpp:3835[Y], AccountCtrl.cpp:6099[Y] |
| `PIBFUSIF` |  | ? | AccountCtrl.cpp:4908[?] |
| `PIDOSETa` |  | ? | AccountCtrl.cpp:2238[?] |

원장 서비스(svcd): `SACAQ029` (AccountCtrl.cpp:6085), `SACMQ329` (AccountCtrl.cpp:2851 외 1), `SACMQ748` (AccountCtrl.cpp:2856 외 1), `SACMQ902` (AccountCtrl.cpp:3822)

### CONTROL/CX_ContractX

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pooppoop` |  | N | ControlWnd.cpp:345[N] |

### CONTROL/CX_INTEREST(운영)

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | Y1 ?1 | MainWnd.cpp:1373[Y], treewnd.cpp:3163[?] |
| `piboPBxQ` | 조회공통 | ? | treewnd.cpp:3110[?], treewnd.cpp:3268[?] |
| `PIBOTUXQ` | 원장헤더 | ? | treewnd.cpp:2273[?] |
| `bo221199` |  | Y1 ?1 | MainWnd.cpp:1378[Y], MainWnd.cpp:1722[?] |
| `pibf2101` |  | ? | sharemsg.h:1276[?] |
| `PIBO2022` |  | ? | GridWnd.cpp:10552[?], treewnd.cpp:2521[?] |
| `PIBO2805` |  | ? | treewnd.cpp:438[?], treewnd.cpp:540[?] |
| `PIBOSJG2` |  | Y1 ?1 | MainWnd.cpp:1373[Y], treewnd.cpp:3223[?] |
| `pidomemo` |  | Y1 ?3 | MainWnd.cpp:1384[?], MainWnd.cpp:2479[Y], Memo.cpp:336[?], Memo.cpp:388[?] |
| `pidomyst` |  | N?1 ?3 | MainWnd.cpp:2274[?], MainWnd.cpp:2303[?], MainWnd.cpp:2383[?], sharemsg.h:682[N?] |
| `PIDOSETA` |  | ? | treewnd.cpp:2183[?] |
| `pihomyst` |  | ? | sharemsg.h:683[?] |
| `pihorsdt` |  | ? | treewnd.cpp:461[?] |
| `piioaccn` |  | ? | treewnd.cpp:2230[?] |
| `PIIOSETA` |  | ? | treewnd.cpp:2172[?] |
| `pooppoop` |  | ? | GridWnd.cpp:1460[?], GridWnd.cpp:2614[?], GridWnd.cpp:2813[?] |

원장 서비스(svcd): `SONAQ452` (sharemsg.h:1496), `SONBQ021` (sharemsg.h:1494)

### CONTROL/CX_MARKETMAP(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibo2133` |  | N | MainWnd.cpp:1011[N], MainWnd.cpp:1013[N] |
| `PIBO2911` |  | N | MainWnd.h:72[N] |
| `PIDOJID2` |  | N | MainWnd.cpp:1004[N], MainWnd.cpp:1006[N], MainWnd.cpp:1169[N], MainWnd.cpp:1171[N], MainWnd.cpp:1195[N], MainWnd.cpp:1197[N] |

### CONTROL/CX_Market

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `bo200522` |  | N | ControlWnd.cpp:1076[N] |
| `POOPPOOP` |  | N | ControlWnd.cpp:121[N] |

### CONTROL/CX_NoticeWeb

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PMHOWURL` |  | N | WebLinkCtrl.cpp:571[N] |

### CONTROL/CX_OOPSise

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pooppoop` |  | N | ControlWnd.cpp:820[N] |

### CONTROL/CX_OPTIONRTS

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibo401c` |  | N | Mainwnd.cpp:90[N] |

### CONTROL/CX_OrderCfg

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `piboPBxQ` | 조회공통 | Y | ControlWnd.cpp:1227[Y] |
| `POOPPOOP` |  | ? | ControlWnd.cpp:50[?] |

원장 서비스(svcd): `SONBQ101` (ControlWnd.cpp:329 외 1)

### CONTROL/CX_PORTFOLIO

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIDOMYST/pidomyst` |  | N | Portfolio.cpp:120[N], Portfolio.cpp:163[N], Portfolio.cpp:201[N], dataio.h:8[N] |

### CONTROL/CX_STOPLOSS

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIDOLOGM` |  | N | MainWnd.cpp:482[N], MainWnd.cpp:507[N] |

### CONTROL/CX_SimpleAuth

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `piboatca` |  | N | MainWnd.cpp:292[N], MainWnd.cpp:398[N] |

### CONTROL/CX_WEBEDGE

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PMHOWURL` |  | N | EdgeWnd.cpp:1763[N], IEWnd.cpp:333[N] |

### CONTROL/CX_WebLink(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PMHOWURL` |  | N | WebLinkCtrl.cpp:580[N] |

### CONTROL/CX_WebLink(운영)_20250821

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PMHOWURL` |  | N | WebLinkCtrl.cpp:575[N] |

### CONTROL/Cx_MiniChart

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `gooppoop` |  | N | GrpWnd.cpp:600[N] |

### CONTROL/Cx_NotifyEx

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | N | controlWnd.cpp:375[N] |
| `PIBO3101` |  | N | controlWnd.cpp:434[N] |
| `PIBOFCHG` |  | N | controlWnd.cpp:410[N] |
| `POOPPOOP` |  | N | controlWnd.cpp:731[N], controlWnd.cpp:1157[N] |

원장 서비스(svcd): `SONBQ021` (controlWnd.cpp:348)

### CONTROL/IMaxContainer

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibopbxq` | 조회공통 | Y | ControlWnd.cpp:993[Y] |

원장 서비스(svcd): `SACMT518` (ControlWnd.cpp:967)

### CONTROL/IMaxContainer_

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibopbxq` | 조회공통 | Y | ControlWnd.cpp:989[Y] |

원장 서비스(svcd): `SACMT518` (ControlWnd.cpp:963)

### CONTROL/cx_Category

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOJRNK` |  | N | ControlWnd.cpp:859[N] |
| `PIDOMYST/pidomyst` |  | N | ControlWnd.cpp:1822[N], ControlWnd.cpp:1840[N], dataio.h:8[N] |

### CONTROL/cx_FODepth(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `bo221199` |  | N | depth.cpp:5146[N] |
| `pooppoop` |  | N | depth.cpp:1168[N], depth.cpp:1171[N], depth.cpp:1257[N], depth.cpp:1285[N] |

### CONTROL/cx_MKcodectrl(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `POOPPOOP` |  | N | ControlWnd.cpp:796[N], SymbolWnd.cpp:946[N] |

### CONTROL/cx_News

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pihoifns` |  | N | ControlWnd.cpp:279[N] |

### CONTROL/cx_Price

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pooppoop` |  | N | ControlWnd.cpp:952[N] |

### CONTROL/cx_Symbol(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pidomemo` |  | N | ControlWnd.cpp:1694[N], ControlWnd.cpp:2225[N], ControlWnd.cpp:2238[N], InfoPopup.cpp:632[N], InfoPopup.cpp:637[N], InfoPopup.cpp:657[N] 외 1 |
| `POOPPOOP/pooppoop` |  | N | ControlWnd.cpp:259[N], ControlWnd.cpp:1037[N], ControlWnd.cpp:1062[N], ControlWnd.cpp:2087[N] |

### CONTROL/cx_codectrl

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `POOPPOOP` |  | N | ControlWnd.cpp:658[N], SymbolWnd.cpp:946[N] |

### CONTROL/cx_codectrl(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `POOPPOOP` |  | N | ControlWnd.cpp:658[N], SymbolWnd.cpp:946[N] |

### CONTROL/cx_codectrl(초성)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `POOPPOOP` |  | N | ControlWnd.cpp:658[N], SymbolWnd.cpp:946[N] |

### CONTROL/cx_codectrlex(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `POOPPOOP` |  | N | ControlWnd.cpp:658[N], SymbolWnd.cpp:1012[N] |

### CONTROL/cx_comboList

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `POOPPOOP` |  | N | ControlWnd.cpp:1229[N] |

### CONTROL/cx_depth(운영)

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBO1011` |  | N | depth.cpp:9992[N] |
| `POOPPOOP` |  | N | depth.cpp:11714[N] |

### CONTROL/cx_libctrl

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `bo221199` |  | Y | ControlWnd.cpp:197[Y] |

### CONTROL/cx_log

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pidomemo` |  | N | MapWnd.cpp:220[N], MapWnd.cpp:229[N], MapWnd.cpp:727[N], MapWnd.cpp:823[N], MapWnd.cpp:867[N] |

### CONTROL/cx_upload

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PMHOUPLD` |  | N | ControlWnd.cpp:81[N] |

### CONTROL/ibk_chart_dll_20220831

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | N? | chart_dll/AxMCtrl/ConfigBar_TR.h:145[N?] |
| `chbohold` |  | N? | chart_dll/AxMCtrl/ConfigBar_TR.h:33[N?] |
| `chbojrnk` |  | N? | chart_dll/AxMCtrl/ConfigBar_TR.h:14[N?] |
| `chbospcl` |  | N? | chart_dll/AxMCtrl/ConfigBar_TR.h:74[N?] |
| `chhoinqu` |  | ? | chart_dll/AxMCtrl/ConfigBar_TR.h:54[?] |
| `GOOPHOOP` |  | N? | h/axisgenv.h:34[N?] |
| `GOOPPOOP` |  | ? | h/axisgenv.h:33[?] |
| `PIBOSJGO` |  | N? | chart_dll/AxMCtrl/ConfigBar_TR.h:107[N?] |

원장 서비스(svcd): `SONAQ052` (chart_dll/AxMCtrl/ConfigBar_Pru.cpp:430 외 1), `SONBQ021` (chart_dll/AxMCtrl/ConfigBar_Pru.cpp:425 외 1)

### DLL/glb

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibowglb` |  | N | glbDlg.cpp:259[N], glbDlg.cpp:320[N] |

### DLL/sm

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBFACLS` |  | N | AcntDialogBar.cpp:1168[N] |
| `pidomyst` |  | N | ioformat.h:8[N] |
| `PIHOAGLS` |  | N | AcntDialogBar.cpp:1134[N] |

### H

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `chbojrnk` |  | ? | back_interSt.h:117[?] |
| `chhomyst` |  | ? | back_interSt.h:85[?] |
| `pidologm` |  | ? | logio.h:9[?] |
| `PIDOSETA` |  | ? | group.h:4[?] |

### HTS_OpenAPI(운영)/IBKSConnector

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibofjgo` | 원장헤더 | Y | IBKSConnectorCtl.cpp:1751[Y] |
| `pibofodr` | 원장헤더 | ? | IBKSConnectorCtl.cpp:1359[?], IBKSConnectorCtl.cpp:1445[?] |
| `piboPBxQ` | 조회공통 | Y | IBKSConnectorCtl.cpp:1110[Y], IBKSConnectorCtl.cpp:1908[Y], IBKSConnectorCtl.cpp:2059[Y], IBKSConnectorCtl.cpp:2098[Y], IBKSConnectorCtl.cpp:2140[Y], IBKSConnectorCtl.cpp:2680[Y] 외 23 |
| `piboschg` | 원장헤더 | Y | IBKSConnectorCtl.cpp:1966[Y] |
| `pibosodr` | 원장헤더 | ? | IBKSConnectorCtl.cpp:1536[?], IBKSConnectorCtl.cpp:1634[?] |
| `pihofchg` | 원장헤더 | Y | IBKSConnectorCtl.cpp:1709[Y] |
| `bo292101` |  | ? | IBKSConnectorCtl.cpp:2525[?] |
| `pibo1003` |  | ? | IBKSConnectorCtl.cpp:1856[?] |
| `pibo3002` |  | ? | IBKSConnectorCtl.cpp:1646[?] |
| `PIBO4013` |  | ? | IBKSConnectorCtl.cpp:2781[?] |
| `pibo5101` |  | ? | IBKSConnectorCtl.cpp:1775[?] |
| `pibo5102` |  | ? | IBKSConnectorCtl.cpp:1799[?] |
| `pibo5103` |  | ? | IBKSConnectorCtl.cpp:1823[?] |
| `pibo5104` |  | ? | IBKSConnectorCtl.cpp:1842[?] |
| `pibosjgo` |  | Y | IBKSConnectorCtl.cpp:2010[Y] |
| `pibotran` |  | ? | IBKSConnectorCtl.cpp:2598[?], IBKSConnectorCtl.cpp:2633[?] |
| `pidouini` |  | ? | IBKSConnectorCtl.cpp:663[?], IBKSConnectorCtl.cpp:870[?], IBKSConnectorCtl.cpp:4174[?] |
| `pihocust` |  | ? | IBKSConnectorCtl.cpp:3962[?] |
| `pihoitgy` |  | ? | IBKSConnectorCtl.cpp:966[?] |
| `pooppoop` |  | ? | IBKSConnectorCtl.cpp:2351[?], IBKSConnectorCtl.cpp:2396[?], IBKSConnectorCtl.cpp:2436[?], IBKSConnectorCtl.cpp:2487[?] |

원장 서비스(svcd): `SACAQ504` (IBKSConnectorCtl.cpp:1074), `SACAQ519` (IBKSConnectorCtl.cpp:3886), `SACMQ229` (IBKSConnectorCtl.cpp:3935), `SACMQ913` (IBKSConnectorCtl.cpp:3790), `SACMT238` (IBKSConnectorCtl.cpp:3048), `SBPGT339` (IBKSConnectorCtl.cpp:3825), `SDPBQ001` (IBKSConnectorCtl.cpp:3124), `SDPBQ905` (IBKSConnectorCtl.cpp:3679), `SDPDT901` (IBKSConnectorCtl.cpp:3533), `SDPKT300` (IBKSConnectorCtl.cpp:3586), `SDPKT360` (IBKSConnectorCtl.cpp:3474), `SDPNQ002` (IBKSConnectorCtl.cpp:3631), `SDPNQ031` (IBKSConnectorCtl.cpp:3753), `SDPNQ060` (IBKSConnectorCtl.cpp:3728), `SDPNQ180` (IBKSConnectorCtl.cpp:3854), `SONAQ052` (IBKSConnectorCtl.cpp:1981), `SONAQ200` (IBKSConnectorCtl.cpp:2076), `SONBQ021` (IBKSConnectorCtl.cpp:1723), `SONBQ101` (IBKSConnectorCtl.cpp:2032), `SONBQ105` (IBKSConnectorCtl.cpp:3085), `SONBQ114` (IBKSConnectorCtl.cpp:3195), `SONBQ123` (IBKSConnectorCtl.cpp:2849), `SONBQ504` (IBKSConnectorCtl.cpp:1874), `SONBQ740` (IBKSConnectorCtl.cpp:2999), `SONBT709` (IBKSConnectorCtl.cpp:3302), `SONDQ304` (IBKSConnectorCtl.cpp:3417), `SONDQ401` (IBKSConnectorCtl.cpp:2889), `SSLAQ826` (IBKSConnectorCtl.cpp:2941), `SSLBQ033` (IBKSConnectorCtl.cpp:2117)

### HTS_OpenAPI(운영)/IBKSConnector_test

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibofjgo` | 원장헤더 | Y | IBKSConnectorCtl.cpp:2173[Y] |
| `pibofodr` | 원장헤더 | Y | IBKSConnectorCtl.cpp:1693[Y], IBKSConnectorCtl.cpp:1778[Y] |
| `pibogodr` | 원장헤더 | Y | IBKSConnectorCtl.cpp:6712[Y] |
| `piboPBxQ` | 조회공통 | Y | IBKSConnectorCtl.cpp:1443[Y], IBKSConnectorCtl.cpp:2324[Y], IBKSConnectorCtl.cpp:2530[Y], IBKSConnectorCtl.cpp:2569[Y], IBKSConnectorCtl.cpp:2611[Y], IBKSConnectorCtl.cpp:3607[Y] 외 35 |
| `pibosodr` | 원장헤더 | Y | IBKSConnectorCtl.cpp:1867[Y], IBKSConnectorCtl.cpp:1962[Y], IBKSConnectorCtl.cpp:2058[Y] |
| `pihofchg` | 원장헤더 | Y | IBKSConnectorCtl.cpp:2132[Y] |
| `pihoschg` | 원장헤더 | Y1 ?2 | IBKSConnectorCtl.cpp:2350[?], IBKSConnectorCtl.cpp:2385[Y], IBKSConnectorCtl.cpp:6966[?] |
| `bo292101` |  | ? | IBKSConnectorCtl.cpp:3420[?] |
| `GOOPHOOP` |  | ? | IBKSConnectorCtl.cpp:3033[?] |
| `pibo1003` |  | ? | IBKSConnectorCtl.cpp:2273[?] |
| `pibo3002` |  | ? | IBKSConnectorCtl.cpp:2070[?] |
| `PIBO4013` |  | ? | IBKSConnectorCtl.cpp:3697[?] |
| `pibo5101` |  | ? | IBKSConnectorCtl.cpp:2196[?] |
| `pibo5102` |  | ? | IBKSConnectorCtl.cpp:2219[?] |
| `pibo5103` |  | ? | IBKSConnectorCtl.cpp:2242[?] |
| `pibo5104` |  | ? | IBKSConnectorCtl.cpp:2260[?] |
| `pibosjg2` |  | Y | IBKSConnectorCtl.cpp:2481[Y] |
| `pibosjgo` |  | Y | IBKSConnectorCtl.cpp:2429[Y] |
| `pibotran` |  | ? | IBKSConnectorCtl.cpp:3520[?], IBKSConnectorCtl.cpp:3556[?] |
| `pidouini` |  | ? | IBKSConnectorCtl.cpp:1141[?], IBKSConnectorCtl.cpp:5121[?] |
| `pihocust` |  | ? | IBKSConnectorCtl.cpp:4877[?] |
| `pihoitgy` |  | ? | IBKSConnectorCtl.cpp:1229[?] |
| `pino2901` |  | ? | IBKSConnectorCtl.cpp:2858[?] |
| `pooppoop` |  | ? | IBKSConnectorCtl.cpp:2850[?], IBKSConnectorCtl.cpp:3113[?], IBKSConnectorCtl.cpp:3198[?], IBKSConnectorCtl.cpp:3291[?], IBKSConnectorCtl.cpp:3331[?], IBKSConnectorCtl.cpp:3382[?] |

원장 서비스(svcd): `COSAQ003` (IBKSConnectorCtl.cpp:5905 외 1), `COSAQ005` (IBKSConnectorCtl.cpp:5798 외 1), `COSAQ027` (IBKSConnectorCtl.cpp:5971 외 1), `COSAQ058` (IBKSConnectorCtl.cpp:6730 외 1), `COSAQ208` (IBKSConnectorCtl.cpp:6052 외 1), `COSAT003` (IBKSConnectorCtl.cpp:6851), `COSCQ002` (IBKSConnectorCtl.cpp:6118 외 1), `SACAQ504` (IBKSConnectorCtl.cpp:1423), `SACAQ519` (IBKSConnectorCtl.cpp:4802 외 1), `SACMQ229` (IBKSConnectorCtl.cpp:4851 외 1), `SACMQ913` (IBKSConnectorCtl.cpp:4706), `SACMT238` (IBKSConnectorCtl.cpp:3964), `SBPGT339` (IBKSConnectorCtl.cpp:4741), `SDPBQ001` (IBKSConnectorCtl.cpp:4040), `SDPBQ005` (IBKSConnectorCtl.cpp:5682 외 1), `SDPBQ905` (IBKSConnectorCtl.cpp:4595 외 1), `SDPDQ099` (IBKSConnectorCtl.cpp:6369), `SDPDT080` (IBKSConnectorCtl.cpp:6450 외 1), `SDPDT901` (IBKSConnectorCtl.cpp:4449), `SDPKT169` (IBKSConnectorCtl.cpp:6168 외 1), `SDPKT183` (IBKSConnectorCtl.cpp:6224 외 1), `SDPKT300` (IBKSConnectorCtl.cpp:4502 외 1), `SDPKT360` (IBKSConnectorCtl.cpp:4390), `SDPNQ002` (IBKSConnectorCtl.cpp:4547 외 1), `SDPNQ031` (IBKSConnectorCtl.cpp:4669), `SDPNQ060` (IBKSConnectorCtl.cpp:4644), `SDPNQ180` (IBKSConnectorCtl.cpp:4770 외 1), `SDPWQ002` (IBKSConnectorCtl.cpp:6330 외 2), `SONAQ052` (IBKSConnectorCtl.cpp:2400 외 2), `SONAQ200` (IBKSConnectorCtl.cpp:2547 외 1), `SONAT000` (IBKSConnectorCtl.cpp:6935), `SONBQ021` (IBKSConnectorCtl.cpp:2146), `SONBQ101` (IBKSConnectorCtl.cpp:2503), `SONBQ105` (IBKSConnectorCtl.cpp:4001), `SONBQ114` (IBKSConnectorCtl.cpp:4111), `SONBQ123` (IBKSConnectorCtl.cpp:3765), `SONBQ504` (IBKSConnectorCtl.cpp:2291), `SONBQ740` (IBKSConnectorCtl.cpp:3915), `SONBT709` (IBKSConnectorCtl.cpp:4218), `SONDQ304` (IBKSConnectorCtl.cpp:4333), `SONDQ401` (IBKSConnectorCtl.cpp:3805), `SSLAQ826` (IBKSConnectorCtl.cpp:3857), `SSLBQ033` (IBKSConnectorCtl.cpp:2588)

### IBK_DRFN/ProjSrc

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIBOFJGO` | 원장헤더 | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:66[N?] |
| `GOOPHOOP` |  | ? | SrcDrfn/DrCommon/PartnerMng/_PartnerManager.cpp:597[?], SrcDrfn/WrapDll/common/DrChartCtl.cpp:2389[?] |
| `pibopswd` |  | ? | SrcSite/include/define.h:48[?] |
| `PIBOSJGO` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:65[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:19[N?] |
| `PIDOMYST` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:68[N?] |
| `pidosyst` |  | N | SrcDrfn/Chart/COMMONTR/TRDefine.h:75[N] |
| `pijs0110` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:51[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:3[N?] |
| `pijs0111` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:50[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:2[N?] |
| `pijs0112` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:49[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:1[N?] |
| `pijs0361` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:61[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:13[N?] |
| `pijs0362` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:62[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:14[N?] |
| `pijs0366` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:60[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:12[N?] |
| `pijs0368` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:59[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:11[N?] |
| `pijs0370` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:52[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:4[N?] |
| `pijs0371` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:54[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:6[N?] |
| `pijs0380` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:53[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:5[N?] |
| `pijs0400` |  | ? | SrcDrfn/Chart/COMMONTR/TRDefine.h:56[?], SrcDrfn/TRDll/DR_Include/TRDefine.h:8[?] |
| `pijs0410` |  | ? | SrcDrfn/Chart/COMMONTR/TRDefine.h:55[?], SrcDrfn/TRDll/DR_Include/TRDefine.h:7[?] |
| `pijs0420` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:63[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:15[N?] |
| `pijs0430` |  | ? | SrcDrfn/Chart/COMMONTR/TRDefine.h:58[?], SrcDrfn/TRDll/DR_Include/TRDefine.h:10[?] |
| `pijs0500` |  | N? | SrcDrfn/Chart/COMMONTR/TRDefine.h:64[N?], SrcDrfn/TRDll/DR_Include/TRDefine.h:16[N?] |
| `poop0090` |  | ? | SrcDrfn/DrCommon/PartnerMng/_PartnerManager.cpp:148[?] |
| `POOPPOOP/pooppoop` |  | ? | SrcDrfn/Chart/MULTICHART/InputBarDlg.cpp:7320[?], SrcDrfn/DrCommon/PartnerMng/_PartnerManager.cpp:163[?], SrcDrfn/DrCommon/PartnerMng/_PartnerManager.cpp:196[?], SrcDrfn/TRDll/ChartSectionSearch/MainFrmWnd.cpp:6016[?], SrcDrfn/TRDll/SignalSearch/MainFrmWnd.cpp:3312[?], SrcDrfn/WrapDll/common/RealMng.cpp:158[?] |

원장 서비스(svcd): `SONAQ052` (SrcDrfn/DrCommon/TreeListMng/AgentTreeList.cpp:3716 외 1), `SONAQ200` (SrcDrfn/Chart/CHARTSTINDEXADDIN_KSC/WndAssistIndexManager.cpp:5367), `SONBQ021` (SrcDrfn/DrCommon/TreeListMng/AgentTreeList.cpp:3655), `SONBQ101` (SrcDrfn/Chart/CHARTSTINDEXADDIN_KSC/WndAssistIndexManager.cpp:5341), `SONBT001` (SrcDrfn/Chart/CHARTSTINDEXADDIN_KSC/WndAssistIndexManager.cpp:5336)

### TestDlg-b_TestDlg/TestDlg-b_TestDlg

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `AXISENCX` |  | ? | CSockDlg.cpp:291[?] |
| `piboac10` |  | ? | CSockDlg.cpp:108[?] |
| `pidouini` |  | ? | TestDlgDlg.cpp:2285[?] |
| `PMHOUPLD` |  | ? | CUploadFile.cpp:122[?] |
| `pooppoop` |  | ? | CSockDlg.cpp:147[?], CSockDlg.cpp:373[?] |

### ibks/Wizard

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `AXLOGONC` |  | ? | Guard.cpp:3227[?] |
| `AXLOGONE` |  | ? | Guard.cpp:3222[?] |
| `pidomyst` |  | ? | Client.cpp:4280[?] |

### ibks/Wizard_test

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `AXLOGONC` |  | ? | Guard.cpp:2988[?] |
| `pidomyst` |  | ? | Client.cpp:4318[?], Client.cpp:4336[?] |

원장 서비스(svcd): `SACMT238` (Client.cpp:4285)

### ibks/dll

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibfwglb` |  | N | glb/glbDlg.cpp:242[N] |

### ibks/h

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `PIIOSETA` |  | ? | group.h:4[?] |

### ibks/sock_log

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibopswd` |  | N | Wsh.cpp:199[N] |

### python

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `pibofjgo` | 원장헤더 | N | trading_bot.py:112[N], trading_bot.py:112[N] |
| `pibofodr` | 원장헤더 | N | trading_bot.py:111[N] |
| `piboschg` | 원장헤더 | N | trading_bot.py:107[N] |
| `pibosodr` | 원장헤더 | N | trading_bot.py:106[N], trading_bot.py:106[N] |
| `pihofchg` | 원장헤더 | N | trading_bot.py:111[N] |
| `bo292101` |  | N | trading_bot.py:110[N] |
| `PIBO4013` |  | N | trading_bot.py:113[N] |
| `pibosjgo` |  | N | trading_bot.py:107[N], trading_bot.py:107[N] |
| `pino2901` |  | N | trading_bot.py:105[N] |
| `pooppoop` |  | N | trading_bot.py:104[N], trading_bot.py:104[N], trading_bot.py:105[N], trading_bot.py:105[N], trading_bot.py:110[N], trading_bot.py:111[N] |

원장 서비스(svcd): `SACAQ519` (trading_bot.py:120), `SACMQ229` (trading_bot.py:121), `SACMQ913` (trading_bot.py:119), `SACMT238` (trading_bot.py:114), `SBPGT339` (trading_bot.py:120), `SDPBQ001` (trading_bot.py:116), `SDPBQ905` (trading_bot.py:118), `SDPKT300` (trading_bot.py:118), `SDPKT360` (trading_bot.py:117), `SDPNQ002` (trading_bot.py:118), `SDPNQ031` (trading_bot.py:119), `SDPNQ060` (trading_bot.py:119), `SDPNQ180` (trading_bot.py:120), `SONAQ200` (trading_bot.py:108), `SONBQ101` (trading_bot.py:112), `SONBQ105` (trading_bot.py:115), `SONBQ114` (trading_bot.py:113), `SONBQ123` (trading_bot.py:116), `SONBQ504` (trading_bot.py:115), `SONBQ740` (trading_bot.py:114), `SONBT709` (trading_bot.py:114), `SONDQ304` (trading_bot.py:117), `SONDQ401` (trading_bot.py:115), `SSLAQ826` (trading_bot.py:116), `SSLBQ033` (trading_bot.py:113)

### tools

> 이 프로젝트에는 `US_ENC`가 없어 모든 TR이 평문 송신.

| TR | 원장 | 암호화 | 위치(파일:줄) [판정] |
|---|---|---|---|
| `piboPBxQ/pibopbxq` | 조회공통 | N | pbxq_scan.py:3[N], pbxq_scan.py:20[N], pbxq_scan.py:94[N], pbxq_scan.py:157[N], pbxq_scan.py:158[N] |

원장 서비스(svcd): `SONAQ411` (pbxq_scan.py:43 외 1)

