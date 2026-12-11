| 우선 | 상태 | 프로젝트 | TR | 이미 Y | 원장 TR(미적용) | 그 밖의 TR(미적용) | US_ENC 없는 stat 지정 위치 |
|---|---|---|---|---|---|---|---|
| P1 | ☐ | APPL/IB0000A2 - 계좌그룹편집 | 2 | 1 | PIBOTUXQ[?] |  | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB0000A3 - 인쇄 | 1 |  | PIBOPBXQ[N] |  | MainDlg.cpp:87 `uTH->stat = US_PASS` |
| P1 | ☐ | APPL/IB100300 - 주식클릭주문(운영) | 6 | 2 | pibopbxq[N?] | PIBO1003[N?], pibopswd[N?], POOPPOOP[N?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB100400+-+주식스탑로스(운영) | 5 | 1 | piboPBxQ[?], PIBOSODR[N?] | pidologm[N?], POOPPOOP[N?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB100600 - 주식복수종목주문 | 6 |  | piboPBxQ[N], PIBOSODR[N], PIHOSCHG[N] | PIBO1006[N], PIBOSJGO[N], POOPPOOP[N] | MapWnd.cpp:674 `user.stat = 0` |
| P1 | ☐ | APPL/IB100700 - 주식복수계좌주문 | 3 |  | PIBOPBXO[N], PIBOPBXQ/piboPBxQ[N] | POOPPOOP[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB100701 - 주식복수계좌설정 | 1 |  | PIBOPBXQ[N] |  | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB110600 - 주식실시간매매현황 | 1 |  | piboPBxQ[N] |  | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB191000 | 15 |  | PIBOFJGO[?], piboPBxQ/pibopbxq[?], PIBOTUXQ[?] | PIBO2022[?], pibo2101[N?], PIBO2805[?], PIBOSJGO[?], pidomyst[N?], PIDOSETA[?], pidouini[?], pihomyst[?], pihorsdt[?], piioaccn[?], PIIOSETA[?], pooppoop[?] | MainWnd.cpp:778 `uTH->stat = US_PASS`; RTSWnd.cpp:247 `userth->stat = 0` |
| P1 | ☐ | APPL/IB200300 - 손익평가 | 3 |  | PIBOFJGO[N] | PIBOSJGO[N], POOP0090[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB202200[멀티쓰레딩] | 14 |  | PIBOFJGO[N], piboPBxQ[N], PIBOTUXQ[N] | bo221199[N], pibf2101[N], PIBO2022[N], PIBO2805[N], PIBOSJG2[N], pidomemo[N], pidomyst[N], PIDOSETA[N], pihomyst[N], pihorsdt[N], pooppoop[N] | MainWnd.cpp:1275 `uTH->stat = US_PASS` |
| P1 | ☐ | APPL/IB202700[서버최적화] | 14 |  | PIBOFJGO[N], piboPBxQ[N], PIBOTUXQ[N] | bo221199[N], pibf2101[N], PIBO2022[N], PIBO2805[N], PIBOSJG2[N], pidomemo[N], pidomyst[N], PIDOSETA[N], pihomyst[N], pihorsdt[N], pooppoop[N] | MainWnd.cpp:1272 `uTH->stat = US_PASS` |
| P1 | ☐ | APPL/IB300200 - 선물옵션클릭주문(운영) | 6 | 2 | PIBOPBXQ/piboPBxQ/pibopbxq[?], PIBOTUXQ[?] | PIBO3002[?], PIBOFCAN[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB300600(운영) | 7 | 2 | PIBOFJGO[?], PIBOFODR/pibofodr[?] | PIBO3002[?], PIBO3006[?], PIBOFCHG[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB300800+-+선물옵션스탑로스 | 6 | 1 | PIBOFODR/pibofodr[?], piboPBxQ[?] | PIBOSJGO[?], pidologm[N?], POOPPOOP[N?] | MainWnd.cpp:3616 `udat->stat = 0` |
| P1 | ☐ | APPL/IB310600 - 선물실시간매매현황 | 1 |  | piboPBxQ[N] |  | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB315400 - 상품선물옵션복수계좌설정 | 1 |  | PIBOPBXQ[N] |  | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB410100 - 전략분석 | 5 |  | PIBOTUXQ[N?] | BO410101[N?], BO410102[N?], PIBO4101[N?], POOPPOOP[N?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB885200 - 주식클릭주문 | 6 | 2 | pibopbxq[N?] | PIBO1003[N?], pibopswd[N?], POOPPOOP[N?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IBXXXX00-선옵잔고(운영) | 4 |  | PIBOFJGO[N], PIHOFCHG[N] | PIBOSJGO[N], POOPPOOP[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IBXXXX01-운영 | 4 |  | PIBOFJGO[N], PIHOFCHG[N] | PIBOSJG2[N], POOPPOOP[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IBXXXX02 | 4 |  | PIBOFJGO[N], PIHOFCHG[N] | PIBOSJGO[N], POOPPOOP[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | AXIS | 18 | 2 | pibopbxq[?] | GOOPPOOP[?], pibfenca[?], pibfjinf[?], pibfstup[?], pibo2018[?], PIBOSISE[?], pibostaf[?], PIBOTICK[?], pibotran[?], pidomemo[?], PIDOMYST[?], pidouini[?], pihoerpt[?], pihoitgy[?], PMHOUPLD[?] | Infofile.cpp:303 `userTH->stat = US_PASS`; Infofile.cpp:340 `userTH->stat = US_PASS`; Infofile.cpp:819 `userTH->stat = US_PASS` 외 6 |
| P1 | ☐ | CONTROL/CX_INTEREST(운영) | 16 |  | PIBOFJGO[?], piboPBxQ[?], PIBOTUXQ[?] | bo221199[?], pibf2101[?], PIBO2022[?], PIBO2805[?], PIBOSJG2[?], pidomemo[?], pidomyst[?], PIDOSETA[?], pihomyst[?], pihorsdt[?], piioaccn[?], PIIOSETA[?], pooppoop[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | CONTROL/Cx_NotifyEx | 4 |  | PIBOFJGO[N] | PIBO3101[N], PIBOFCHG[N], POOPPOOP[N] | controlWnd.cpp:465 `user.stat = nStat \| US_KEY` |
| P1 | ☐ | CONTROL/ibk_chart_dll_20220831 | 8 |  | PIBOFJGO[N?] | chbohold[N?], chbojrnk[N?], chbospcl[N?], chhoinqu[?], GOOPHOOP[N?], GOOPPOOP[?], PIBOSJGO[N?] | chart_dll/AxMCtrl/ConfigBar_Pru.cpp:326 `trInfo.stat = stat`; chart_dll/AxMCtrl/ConfigBar_Pru.cpp:376 `trInfo.stat = 0`; chart_dll/AxMCtrl/ConfigBar_Pru.cpp:470 `trInfo.stat = 0` 외 7 |
| P1 | ☐ | IBK_DRFN/ProjSrc | 23 |  | PIBOFJGO[N?] | GOOPHOOP[?], pibopswd[?], PIBOSJGO[N?], PIDOMYST[N?], pidosyst[N], pijs0110[N?], pijs0111[N?], pijs0112[N?], pijs0361[N?], pijs0362[N?], pijs0366[N?], pijs0368[N?], pijs0370[N?], pijs0371[N?], pijs0380[N?], pijs0400[?], pijs0410[?], pijs0420[N?], pijs0430[?], pijs0500[N?], poop0090[?], POOPPOOP/poop… | SrcDrfn/Chart/MULTICHART/InputBarDlg.cpp:7322 `userth->stat = US_OOP`; SrcDrfn/TRDll/ChartSectionSearch/MainFrmWnd.cpp:6018 `userth->stat = US_OOP`; SrcDrfn/TRDll/Lib_SignalMng/Lib_SignalMng.cpp:253 `stHeader.stat = US_KEY` 외 4 |
| P2 | ☐ | APPL/IB0000X8 - 미니종목팝업관리자(운영) | 3 | 1 |  | PIDOMYST/pidomyst[?], pooppoop[?] | MapWnd.cpp:2126 `uTH->stat = US_PASS` |
| P2 | ☐ | APPL/IB0000x2 - DDE엑셀시세연동 | 4 |  |  | ho270102[N], pibo2701[N], PIBOSJGO[N], pidomyst[N] | InterMon.cpp:53 `uTH->stat = US_PASS` |
| P2 | ☐ | APPL/IB192000 | 1 |  |  | pibo1920[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IB192000_20230831 | 2 |  |  | pibo1920[N], POOPPOOP[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IB192100 선물옵션클릭주문특화 | 4 | 3 |  | PIBO3002[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IB200200 - 관심종목전광판 | 2 |  |  | pidomyst[N], pooppoop[N] | MapDlg.cpp:1823 `uTH->stat = US_PASS`; MapWnd.cpp:1931 `uTH->stat = US_PASS` |
| P2 | ☐ | APPL/IB201600(운영) | 1 |  |  | POOPPOOP[N] | SiseWnd.cpp:948 `uTH->stat = US_PASS` |
| P2 | ☐ | APPL/IB202201+-+관심종목설정(운영) | 4 |  |  | PIBO2805[N], pidomyst[N], pihorsdt[N], pooppoop[N] | MapWnd.cpp:1546 `uTH->stat = US_PASS`; Page3.cpp:986 `uTH->stat = US_PASS` |
| P2 | ☐ | APPL/IB202202+-+관심종목설정 | 4 |  |  | PIBO2805[N], PIDOMYST/pidomyst[N], pihorsdt[N], pooppoop[N] | MapWnd.cpp:1792 `uTH->stat = US_PASS`; Page3.cpp:988 `uTH->stat = US_PASS` |
| P2 | ☐ | APPL/IB202700 | 3 |  |  | bo221199[N], pidomyst[N], pooppoop[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IB210100+-+시세변동판 | 1 |  |  | pibf2101[N] | MapWnd.cpp:600 `userth->stat = 0` |
| P2 | ☐ | APPL/IB210200+-+마켓레이더 | 2 |  |  | pihoscrn[N], pooppoop[N] | MapWnd.cpp:572 `userth->stat = oop ? US_OOP : 0` |
| P2 | ☐ | APPL/IB230100+-+장중종목거래원별거래동향(090327) | 2 |  |  | pino2301[N], pooppoop[N] | MapWnd.cpp:1003 `userth->stat = oop ? US_OOP\|US_PASS : US_PASS` |
| P2 | ☐ | APPL/IB300700 - 선물옵션복수계좌클릭주문(운영) | 5 | 4 |  | PIBO3002[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IB300900-(상품선물클릭주문)(운영) | 4 | 3 |  | PIHO3002[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IB301000 - 주식선물클릭주문(운영) | 5 | 4 |  | PIBO3002[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IB401300(운영) | 2 |  |  | pibo401B/pibo401b[N], pooppoop[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IB401500 - 옵션월물별시세 | 2 |  |  | PIBO4015[N], POOPPOOP[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IB420300 | 1 |  |  | PIBF4203[N] | MapWnd.cpp:199 `udat.stat = US_PASS` |
| P2 | ☐ | APPL/IB611000 - 관심펀드 | 2 |  |  | pidomyfd[N], pihomyfd[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IB771000+-+종합시황(운영) | 5 |  |  | pibo7710[N], pidouini[N], piho7711[N], pnewsrch[N], POOPPOOP[N] | MapDlg.cpp:4976 `userth->stat = US_OOP`; MapDlg.cpp:5014 `uTH->stat = US_PASS`; MapDlg.cpp:5035 `userTH->stat = NULL` |
| P2 | ☐ | APPL/IB771100 - 시황리서치 | 5 |  |  | pibo7710[N], pibonews[N], piho7711[N], pnewsrch[N], POOPPOOP[N] | MapDlg.cpp:3788 `userth->stat = US_OOP`; MapDlg.cpp:3822 `uTH->stat = US_PASS`; MapDlg.cpp:3844 `userTH->stat = NULL` |
| P2 | ☐ | APPL/IB871000 - 복수계좌체결내역 | 2 | 1 |  | pidoseta[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IB877000 - 시장부입력(운영) | 5 |  |  | pibo7710[N], pibonews[N], pidosihw[N], pidotuja[N], pnewsrch[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IBNEWSXX(운영) | 1 |  |  | pnewsrch[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | APPL/IBXXXX08 - 시세포착설정 | 3 |  |  | pidomyst[N], pihomyst[N], POOPPOOP[N] | mapForm.cpp:2534 `udat->stat = stat`; mapForm.cpp:2581 `uTH->stat = US_PASS` |
| P2 | ☐ | APPL/IBXXXX09 | 1 |  |  | POOPPOOP[N] | mapWnd.cpp:1187 `udat->stat = stat` |
| P2 | ☐ | APPL/IBXXXX12 | 1 |  |  | PIDOMYST/pidomyst[N] | IBXXXX12/CHDwnd.cpp:119 `uTH->stat = US_PASS`; IBXXXX12/CHiddenWnd.cpp:165 `uTH->stat = US_PASS`; IBXXXX12/CMapWnd.cpp:217 `uTH->stat = US_PASS` |
| P2 | ☐ | APPL/IBXXXX13 | 1 |  |  | pidomyst[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/CX_Account(운영) - 20240530 | 3 | 1 |  | PIBFUSIF[?], PIDOSETa[?] | AccountCtrl.cpp:3416 `udat.stat = type \| US_KEY` |
| P2 | ☐ | CONTROL/CX_ContractX | 1 |  |  | pooppoop[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/CX_MARKETMAP(운영) | 3 |  |  | pibo2133[N], PIBO2911[N], PIDOJID2[N] | MainWnd.cpp:1035 `udat.stat = US_KEY` |
| P2 | ☐ | CONTROL/CX_Market | 2 |  |  | bo200522[N], POOPPOOP[N] | ControlWnd.cpp:1094 `udat.stat = istat \| US_KEY` |
| P2 | ☐ | CONTROL/CX_NoticeWeb | 1 |  |  | PMHOWURL[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/CX_OOPSise | 1 |  |  | pooppoop[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/CX_OPTIONRTS | 1 |  |  | pibo401c[N] | Mainwnd.cpp:110 `userth.stat = stat` |
| P2 | ☐ | CONTROL/CX_OrderCfg | 2 | 1 |  | POOPPOOP[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/CX_PORTFOLIO | 1 |  |  | PIDOMYST/pidomyst[N] | Portfolio.cpp:240 `udat.stat = US_KEY` |
| P2 | ☐ | CONTROL/CX_STOPLOSS | 1 |  |  | PIDOLOGM[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/CX_SimpleAuth | 1 |  |  | piboatca[N] | MainWnd.cpp:107 `udat->stat = US_KEY` |
| P2 | ☐ | CONTROL/CX_WEBEDGE | 1 |  |  | PMHOWURL[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/CX_WebLink(운영) | 1 |  |  | PMHOWURL[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/CX_WebLink(운영)_20250821 | 1 |  |  | PMHOWURL[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/Cx_MiniChart | 1 |  |  | gooppoop[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/cx_Category | 2 |  |  | PIBOJRNK[N], PIDOMYST/pidomyst[N] | ControlWnd.cpp:1260 `udat.stat = US_KEY` |
| P2 | ☐ | CONTROL/cx_FODepth(운영) | 2 |  |  | bo221199[N], pooppoop[N] | depth.cpp:5163 `udat.stat = US_OOP`; depth.cpp:5179 `udat.stat = US_KEY` |
| P2 | ☐ | CONTROL/cx_MKcodectrl(운영) | 1 |  |  | POOPPOOP[N] | AxWnd.cpp:171 `udat.stat = stat` |
| P2 | ☐ | CONTROL/cx_News | 1 |  |  | pihoifns[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/cx_Price | 1 |  |  | pooppoop[N] | ControlWnd.cpp:702 `udat->stat = type \| US_KEY`; ControlWnd.cpp:718 `udat.stat = type \| US_KEY` |
| P2 | ☐ | CONTROL/cx_Symbol(운영) | 2 |  |  | pidomemo[N], POOPPOOP/pooppoop[N] | ControlWnd.cpp:2064 `udat.stat = stat \| US_KEY`; ControlWnd.cpp:2088 `info->stat = US_KEY \| US_PASS \| US_OOP`; ControlWnd.cpp:2141 `udat.stat = stat` 외 3 |
| P2 | ☐ | CONTROL/cx_codectrl | 1 |  |  | POOPPOOP[N] | AxWnd.cpp:171 `udat.stat = stat` |
| P2 | ☐ | CONTROL/cx_codectrl(운영) | 1 |  |  | POOPPOOP[N] | AxWnd.cpp:171 `udat.stat = stat` |
| P2 | ☐ | CONTROL/cx_codectrl(초성) | 1 |  |  | POOPPOOP[N] | AxWnd.cpp:171 `udat.stat = stat` |
| P2 | ☐ | CONTROL/cx_codectrlex(운영) | 1 |  |  | POOPPOOP[N] | AxWnd.cpp:174 `udat.stat = stat` |
| P2 | ☐ | CONTROL/cx_comboList | 1 |  |  | POOPPOOP[N] | AxWnd.cpp:175 `udat.stat = stat` |
| P2 | ☐ | CONTROL/cx_depth(운영) | 2 |  |  | PIBO1011[N], POOPPOOP[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | CONTROL/cx_log | 1 |  |  | pidomemo[N] | MapWnd.cpp:761 `udat.stat = stat`; MapWnd.cpp:782 `udat.stat = stat` |
| P2 | ☐ | CONTROL/cx_upload | 1 |  |  | PMHOUPLD[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | DLL/glb | 1 |  |  | pibowglb[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | DLL/sm | 3 |  |  | PIBFACLS[N], pidomyst[N], PIHOAGLS[N] | AcntDialogBar.cpp:1096 `userTH->stat = stat` |
| P2 | ☐ | H | 4 |  |  | chbojrnk[?], chhomyst[?], pidologm[?], PIDOSETA[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | ibks/Wizard | 3 |  |  | AXLOGONC[?], AXLOGONE[?], pidomyst[?] | Dde.cpp:523 `userth->stat = US_PASS` |
| P2 | ☐ | ibks/dll | 1 |  |  | pibfwglb[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | ibks/h | 1 |  |  | PIIOSETA[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P2 | ☐ | ibks/sock_log | 1 |  |  | pibopswd[N] | Stream.cpp:327 `fmh->stat = 0`; Stream.cpp:371 `fmh->stat = 0` |
| P3 | ☐ | APPL/TestDLL | 3 |  | pibopbxq[?] | poop0200[?], POOPPOOP[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P3 | ☐ | HTS_OpenAPI(운영)/IBKSConnector | 20 | 5 | pibofodr[?], pibosodr[?] | bo292101[?], pibo1003[?], pibo3002[?], PIBO4013[?], pibo5101[?], pibo5102[?], pibo5103[?], pibo5104[?], pibotran[?], pidouini[?], pihocust[?], pihoitgy[?], pooppoop[?] | IBKSConnectorCtl.cpp:648 `th->stat = (char)stat` |
| P3 | ☐ | HTS_OpenAPI(운영)/IBKSConnector_test | 24 | 8 | pihoschg[?] | bo292101[?], GOOPHOOP[?], pibo1003[?], pibo3002[?], PIBO4013[?], pibo5101[?], pibo5102[?], pibo5103[?], pibo5104[?], pibotran[?], pidouini[?], pihocust[?], pihoitgy[?], pino2901[?], pooppoop[?] | IBKSConnectorCtl.cpp:770 `th->stat = (char)stat` |
| P3 | ☐ | TestDlg-b_TestDlg/TestDlg-b_TestDlg | 5 |  |  | AXISENCX[?], piboac10[?], pidouini[?], PMHOUPLD[?], pooppoop[?] | TestDlgDlg.cpp:2250 `th->stat = (char)stat` |
| P3 | ☐ | ibks/Wizard_test | 2 |  |  | AXLOGONC[?], pidomyst[?] | Dde.cpp:520 `userth->stat = US_PASS` |
| P3 | ☐ | python | 10 |  | pibofjgo[N], pibofodr[N], piboschg[N], pibosodr[N], pihofchg[N] | bo292101[N], PIBO4013[N], pibosjgo[N], pino2901[N], pooppoop[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P3 | ☐ | tools | 1 |  | piboPBxQ/pibopbxq[N] |  | (래퍼 인자/직접 SendTR — 소스 확인) |
