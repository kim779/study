---
project: ibks
category: worklog
status: 진행중
updated: 2026-12-27
---

# 작업 일지 (하루 성과 / 다음 계획)

## 목차

- [사용법](#사용법)
- [다음 할 일 (누적)](#다음-할-일-누적)
- [2026-12-27 (일)](#2026-12-27-일)
- [2026-12-25 (금)](#2026-12-25-금)
- [2026-12-17 (목)](#2026-12-17-목)
- [2026-12-16 (수)](#2026-12-16-수)
- [2026-12-15 (화)](#2026-12-15-화)
- [2026-12-13 (일)](#2026-12-13-일)
- [2026-12-11 (금)](#2026-12-11-금)
- [2026-12-10 (목)](#2026-12-10-목)
- [2026-12-08 (화)](#2026-12-08-화)
- [2026-12-07 (월)](#2026-12-07-월)
- [2026-12-04 (금)](#2026-12-04-금)
- [2026-12-03 (목)](#2026-12-03-목)
- [2026-12-02 (수)](#2026-12-02-수)
- [2026-12-01 (화)](#2026-12-01-화)
- [2026-11-30 (월)](#2026-11-30-월)
- [2026-11-27 (금)](#2026-11-27-금)
- [2026-11-26 (목)](#2026-11-26-목)
- [2026-11-25 (수)](#2026-11-25-수)
- [2026-11-24 (화)](#2026-11-24-화)
- [2026-11-19 (목)](#2026-11-19-목)
- [2026-11-18 (수)](#2026-11-18-수)
- [2026-11-17 (화)](#2026-11-17-화)
- [2026-11-16 (월)](#2026-11-16-월)
- [2026-11-12 (목)](#2026-11-12-목)
- [2026-11-11 (수)](#2026-11-11-수)
- [2026-11-10 (화)](#2026-11-10-화)
- [2026-11-09 (월)](#2026-11-09-월)
- [2026-11-06 (목)](#2026-11-06-목)

---

## 사용법

- 하루가 끝날 때 맨 위에 날짜 절을 하나 추가한다. 최신 날짜가 위로 온다.
- 날짜 절에는 **한 일**과 **다음 할 일**을 적는다. 자세한 내용은 해당 과제 문서에 두고 여기서는 링크만 건다.
- **다음 할 일 (누적)** 은 아직 끝나지 않은 일만 남긴다. 끝난 항목은 체크한 뒤 그날 절의 "한 일"로 옮기고 여기서 지운다.

---

## 다음 할 일 (누적)

### US_ENC 송신 암호화 전면 적용 — 네이티브 소스 ([US_ENC_Rollout.md](US_ENC_Rollout.md))

- [ ] **(12-28 월) 반영분 이상 여부 확인**: 12-18(금)에 전부 반영, 휴가 중(12-21~25)이라 결과 못 봄 — 지금까지 별다른 문의 없음. 담당 부서·서버 로그로 오류/거부 여부 확인 후 아래 테스트 항목 정리
- [ ] **(12-14 사무실) 수정분 빌드·테스트**: 테스트 매뉴얼 = [US_ENC_ChangeList.md §7.1](US_ENC_ChangeList.md#71-프로젝트별-테스트-매뉴얼-12-13-주말-수정분--사무실-테스트) (공통 준비 → 프로젝트별 조작/확인 TR). 대상: IB0000A3, IB0000x2, IB100300, IB110600, IB300800, IB310600, IB315400, IB885200, CX_INTEREST, ibk_chart + 12-11분 IBXXXX01(PIBOFJGO·PIHOFCHG), IB300200(SONBQ101) — (12-14 끝남: IBXXXX00 OK, IBXXXX02 테스트 생략(Open API 미사용), IB202200 그룹 로드/저장 OK, Cx_NotifyEx 미사용 확인)
- [ ] **`US_OOP|US_ENC` 서버 수용 먼저 1건**: CX_INTEREST piboPBxQ 또는 IB300800 pidologm — 실패하면 두 곳 되돌리고 결정
- [ ] AXIS 개인정보 후보(pibfenca·pibfjinf·pidomemo·pidouini 등)는 ChangeList AXIS 절 표 → 다음 단계 (확정 2줄은 12-14 적용 완료, DF_CDDUSE off, 테스트 생략)
- [ ] 테스트 결과를 Rollout §9 빌드/로그/화면 칸과 ChangeList §7.1 결과 칸에 기록, `tools/tr_usage/run.sh` 재실행
- [ ] 별도 과제 후보: 비밀번호 필드 원문 송신(③ 방식: IB110600·IB310600 SACMT238, IB100300 SONAQ200·222·PIHOFEE, ibk_chart) → 서버 epwd 지원 여부 확인 후 SHA256 방식 전환 검토 (ChangeList §2)
- [ ] 정보계 TR(`pooppoop` 등) `US_ENC` 서버 수용 테스트 3~5개 → 결과 보고 P2 65개 일괄
- [ ] (보류) IB300800 pibofodr 서명(`US_CA`) 적용 여부, CX_INTEREST pidomemo(메모) 암호화 여부
- 제외: IBK_DRFN(타사 소스 — 조사 결과만 ChangeList에 업체 전달용으로)

### AxisAgent / HTS 감시 ([AxisAgent.md](AxisAgent.md))

- [ ] 운영 소스 반영 전에 diff 확인 (오늘 이전부터 커밋 안 된 변경이 섞여 있음; `AxisAgent.rc`는 UTF-16)
- [ ] 배포 빌드의 PDB를 symstore에 등록 (axis.exe, cx_shared/form 등 DLL)
- [ ] 개발기 배포: `axis.exe` + `AxisAgent.exe`를 함께 (Agent만 새것이면 `MAPS=(unknown)`, 시작 유예 미동작). `AxisAgent.exe`는 수동 복사(A-19)
- [ ] 사무실 단위 테스트
  - [ ] 저사양 PC에서 화면 복원이 60초 안에 끝나는지 (60초 직후 Hung 덤프가 생기면 유예 연장)
  - [ ] `[M5] … 정상 복귀 (cnt n -> 0)`의 평소 n 분포 → 30초 기준 적정성
  - [ ] 장중 `MAIN[core]` 평소 수준
  - [ ] 각 PC `<HTS>\exe\ping\`의 `monitorlog_*.txt`, `dump_analysis_*.ini`, `*.dmp` 7일 안에 회수
- [ ] 남은 과제: A-1, A-2, A-6, A-8, A-9, A-10, A-12, A-18, A-20

### IB771000 종합시황 — 브릿지경제 추가

- [ ] 서버팀 작업 요청/확인: 브릿지경제 `GUBN=18`, BULRU 분류 코드를 룰대로 반영
- [ ] 서버 반영 후 조회 테스트: 전체 / 언론사별 / 카테고리 / 브릿지 노드 단독, 기존 언론사 결과 누락 없는지
- [ ] 버전 이행 테스트: v4 ini에서 이력 유지 + 브릿지만 자동 체크, 저장 후 v5로 기록돼 재자동체크 안 되는지
- [ ] `tab\newstab`이 로그인 파일 패치 배포 대상인지 확인
- [ ] 배포: `newstab`과 `MapDlg`(VERSION 5) 반드시 동시 배포 (MapDlg만 먼저 나가면 v5 저장돼 브릿지 자동 체크 안 됨)
- [ ] (선택) `MapDlg.cpp` 3963줄 주석의 원래 값 정정 (`11111101…` → 실제 `10111101…`)
- [ ] 전체 맵화면 신규뉴스 관련 브릿지뉴스 조회 구분자 확인: `pibo7710`, `pibo7711`, `bo20010a`, `bomystns`
- [x] (12-09) 브릿지 노드 클릭 시 "수신 데이터 오류" 수정: 언론사 TR key가 1부터 증가해 브릿지=15가 `type_content`(15)와 충돌 → `TRKEY_MEDIA_BASE 40`/`IS_MEDIA_KEY`(tr_data.h), ikey 시작값·수신큐 필터(914)·리스트 분기(1171) 반영, 개발기 확인 OK

### HTS 송신 보안 — 메모리 변조 대응 (클라이언트 한정)

- [ ] **(최우선) `NOENC.TXT` 운영 빌드 차단**: `Guard.cpp` `CGuard::IsNoEncMode()`에 `#ifdef _DEBUG` 등 제한이 없어 고객 PC exe 폴더에 빈 파일만 있으면 모든 송신 암호화가 꺼짐 → Release에서는 항상 `FALSE`
- [ ] **조회전용 로그인 전 구간 평문** (2026-11-16 확인): 서버가 조회전용 로그인 응답 `_signR::flag`에 `0x30`(flagENX+flagCAX)을 내림(일반은 `0x09` ENC+CA) → 키 교환 생략(WizardCtrl.cpp:1010), `m_xecure` 삭제(960), 송신 조건 `!(m_term & flagENX)`가 false → 맵(OP_ENC 포함)·DLL·SVC·CTRL 송신 전부 평문
  - [ ] 서버팀 확인: 조회전용에 ENX를 내리는 게 의도된 정책인지, 조회전용 세션(termN 끝자리 1, menu HTS010)에서 AXISENCX 키 교환·암호 TR 처리 가능한지
  - [ ] 결정: A 서버가 조회전용 flag를 `0x21`(ENC+CAX)로 / B 클라이언트가 ENX 무시(904·960·1010·송신 조건, 테스트 서버 선검증 필수) / C 조회전용에서 OP_ENC 화면 송신 차단 또는 개인정보 화면을 조회전용 메뉴에서 제외
- [ ] **DataGuard.dll 모듈화** (`ibks/DataGuard/DataGuard/`, MFC 일반 DLL·자동화 없음·MultiByte, 출력 `src/release/DataGuard.dll`) — 4-3·4-4·USERID·`SessionClearKind`까지 완료(2026-11-17), 현재 `DG_VERSION 2`. **2026-12-04 정부 요청으로 확대**(서비스 70~80개, 계좌·ID·주민번호·전화번호) → [2026-12-04](#2026-12-04-금) 참고
  - [ ] **(다음) HTS 실경로 테스트** (테스트 앱 `ibks/TEST_DLL`에서는 PASS/LOG·직원 자동/지정·fail-open 확인 완료, 12-07): Wizard(`CheckSend` 적용) 빌드 + v3 DLL을 axis.exe 폴더에 → 고객 ID 로그인 `login staffAuto=0 type=0 -> check ON` → SACMT289 화면(IB820850 또는 사용자 테스트 화면) `[DG][Check] off=390 own=1`·`off=414 own=1`, 다른 계좌 `own=0 mode=1`. DebugView 필터 `*[DG]*;*LEDGERCHK*`
  - [ ] DLL `DG_TEST_LOG`(①~⑨: 테스트 빌드만 평문 `val=`, `[DG][Result] fields= mismatch=` 요약, Shape 위치 이동) 적용
  - [ ] **(다음) 소스 분석 확실히**: 기준값 입력 경로 전수 확인(Sign·AddRegistry·SetAccounts·RemoveRegistry·cbonly), 직원 판정(로그인 ID 전부 숫자, `'9'` 시작=객장 시세전용) 맞는지, 보호 서비스 offset 산정 방식
  - [ ] 전화번호 infox 필드 index 확인(**마스킹 필수**, LoginSequence.md에도 값 기록 금지) → Wizard Guard.cpp `m_dg.AddTab(DG_PHONE, …)` 주석 해제
  - [ ] 서비스 70~80개 목록 수령 → `DataGuard/Rules.h`에 행 추가 (서비스별 `svcd / kind / off = 384 + 앞 입력필드 LEN 합 / 선택입력(DGF_EMPTY_OK) / LOG·BLOCK`)
  - [ ] 플랫폼 개발자 안내서 [DataGuard_PlatformGuide.md](DataGuard_PlatformGuide.md) 전달 (12-07 작성·v3/`SetUserType`/`CheckSend` 반영, 줄번호 열 제거). 전달 전 HTS 실경로 테스트 결과 확인
  - [ ] 배포: `axWizard.ocx` + `DataGuard.dll`(v3) 함께. 래퍼는 `getApi(1)` + `DG_HAS`라 옛 DLL이면 `ClearKind`/`SetUserType`만 무시되고 나머지 정상
  - [ ] BLOCK 전환 판단: 운영 LOG 기간 동안 `[DG][Common]`(ID 불일치) 0건 확인. 나오면 usid에 로그인 ID가 아닌 값을 넣는 화면 → 화면별 확인
  - [ ] 2차: CTRL/DLL/`ServiceEx` 송신 경로 적용(지금은 Stream.cpp `TH_LEDGER` 맵 송신만), 수신 검증(`DG_RECV`), DLL 무결성 확인(서명/해시), 해시 재생성 경로를 로그인으로 제한(`AddRegistry(datB,datL)` Dll.cpp:116·Event.cpp:372) (직원 예외는 12-04 DLL에 반영, 테스트 남음)
  - [ ] 세션 후보 추가 검토: `[AddRegistry] COMBO[n]` 목록 로그 확인, infox IP 필드 ↔ ledger `pcip`/`puip`(NAT 오탐 우려), `name`(본문에 이름 싣는 서비스 있을 때만). `termN`은 접속마다 바뀌어 제외
  - [ ] 운영 전 로그 정리: (`[DG][Check] val=`는 12-04 끝 4자리 마스킹으로 해결, Stream.cpp `[DG] result` 로그는 12-04 클래스 적용으로 삭제됨) `[AddRegistry] ACCNO account=`(Wizard Guard.cpp ~1979), `[LEDGERCHK]`, Guard.cpp LOG_OUTP 비밀번호 출력 제거. DLL `DG_SHAPE_LOG`(송신 평문 덤프)는 반드시 미정의(`#define DG_SHAPE_LOG1`) 상태로 배포
  - [ ] (선택) Wizard Guard.cpp 30~31줄 bcrypt 주석 삭제, DLL 규칙 테이블 위 옛 주석(`test rule: map puts own account into ledger fil2`) 정리
- [ ] **`CClient::sendInterGroup` 하드코딩 후속** (2026-11-17 소스에서 삭제 완료)
  - [ ] 삭제분 커밋. 같은 코드가 남은 사본 `Wizard_20240827`, `Wizard_test` 처리 여부 결정
  - [ ] 2023-01-17 `[kjs]` 변경 이력 확인, 하드코딩 계정(`rhk62`)·계좌·비밀번호가 실고객 것인지 확인 → 실계정이면 비밀번호 변경
- [ ] **계좌·비밀번호 노출 / 테스트 잔재** (2026-11-18 발견, 운영 배포본 포함 여부 확인 필요)
  - [ ] `APPL/IB0000A1(운영)/MapForm.cpp:1347` `ChangePasswordNotifyToMain`: `적용` 때마다 `계좌\t비밀번호\t…`를 `OutputDebugString`으로 평문 출력(DebugView로 누구나 열람) → **11-18 소스 주석 처리 완료**, IB0000A1 배포 남음
  - [ ] `CONTROL/CX_DATATRANS/MainWnd.cpp:361` `OnLButtonDblClk`: `SetAccountInfo("AN10|00110000014|zPwd|0423|")` 고정 계좌·비밀번호 → 컨트롤 더블클릭 시 동작. 운영 배포 여부 확인 후 제거
- [ ] **(잠복 결함) 계좌 목록 재수신(`accountDLL`) 형식 불일치** — 지금은 실행되지 않아 운영 영향 없음, 이번 DataGuard 수정과 무관한 기존 결함
  - 수신: Wizard `Dll.cpp:116`/`Event.cpp:372` → `CGuard::AddRegistry(datB,datL,cbonly=false)`(Guard.cpp 6016)가 `m_accno`/`m_account`를 **먼저 비운 뒤** `AddRegistry(…, dns)`(1914)로 파싱. 기대 형식은 로그인 응답과 같은 `_regH{regK 1B, regL 4B}` + `계좌\t비밀번호\0` × N (`regK_ACCNO 0x02`, h/axis.h:242)
  - 송신 ① `IB0000A1/MapForm.cpp:879` `processSave`: 저장 TR(`pidoaccn` 'U') 응답의 `_acInfo` 배열(59B 고정: accn 11 + acnm 45 + ownf 1 + fill 2, **비밀번호 없음**)을 헤더 없이 그대로 전송 → 첫 바이트 `0x20`을 regK로 읽고 `UNKNOWN regK=0x20 - parsing stopped` → **계좌 목록 0건**(계좌 콤보·비밀번호 사용 화면 막힘, 재로그인해야 복구)
  - 지금 안 터지는 이유: `OnOK`가 저장 TR 송신 직후 `CloseDll()`(992)로 화면을 닫아 응답이 와도 `processSave`가 실행되지 않음 → 우연히 막혀 있음. `CloseDll` 위치를 옮기거나 지우면 바로 재현(11-18 `CloseDll` 주석 처리로 재현 확인, `datL=1593` = 59 × 27)
  - 송신 ② `APPL/AxMapForm/AxMapForm.cpp:725·759` `SetAccountInfo`/`SetAccountINIT`: `0x02` + **개수 1바이트**(regL은 4자리 문자열이어야 함) → 역시 형식 불일치. 호출하는 화면은 못 찾음(IBXXXX08 시세포착설정 포함)
  - 두 송신자 모두 Wizard 형식이 바뀐 뒤 갱신 안 된 옛 프로토콜로 보임. 수정한다면 IB0000A1은 879줄 `SendMessage(accountDLL)` 삭제가 가장 안전(이미 `ChangePasswordNotifyToMain`(WM_USER+5555)으로 계좌·비밀번호를 건별 통지 중). 급하지 않음
- [ ] 서버팀 한 줄 확인: fil2 뒤쪽 12바이트(228~239) 클라이언트 사용 가능 여부, `term`/`usid`/`pbid`를 요청값으로 믿는지
- [ ] ENCODE 누락 맵 전수 조사: `HEADER(LEDGER)`인데 `OPTIONS`에 `ENCODE` 없는 맵 목록 → 고객 데이터 서비스인지 판단 (예: 직원용 IB9999AA/AC `SSLEQ450`)
- [ ] `svcd` 기준 평문 송신 목록 수집: `grep -A1 LEDGERCHK | grep -B1 "enc(statENC)=0"`

### 해외주식 — 미국 23시간 거래 (연합인포맥스 IMAX, 12/7(월) 시작)

- 개발서버 접속: `exe\IMAX\ini\sysenv.ini`를 인포맥스 제공본으로 교체(원본은 `sysenv_.ini`) → 재접속 시 `IMAX\bin` DLL이 TEST 버전으로 자동 갱신. 테스트 종목은 `D:\src\IBKS\testcode\미국23시간_TEST_종목코드.xlsx` 30종목(AMX/NYS/NAS, 예 KORU·SOXL·TQQQ)만
- 운영시간(ET 고정): Overnight 21:00~04:00(신규) / 거래 중단 20:00~21:00 / Pre·정규·After 기존. 한국시간 동절기 Overnight **11:00~18:00**, 중단 10:00~11:00. 서머타임(2027-03-14~11-07)엔 한국시간 전체 −1시간(길이 동일) → 시간 판정은 ET 기준 또는 DST 반영 필수
- [x] 11-17 확인: KORU 야간 체결·거래량 있음, 비대상(AA) 거래량 0 → 설정 정상. 일봉은 Overnight 시작 시 다음 거래일(11/17)로 전환
- [x] 11-18 확인(KORU): ET 20:00 체결 멈춤(마지막 19:59:41) → ET 21:00 재개(21:00:52). 21:00에 전일종가 6.67→6.48(11/17 종가), 시고저·거래량 초기화, 등락률 6.48 기준 → **Overnight = 다음 거래일(11/18)의 첫 세션**. 분차트에 Overnight 봉 나옴(After 봉은 분차트에 안 나왔음)
- [ ] 18:00(화면 18:15) Pre 전환·시세 연속성
- [ ] **(고민 중) 날짜 기준 불일치**: 일봉은 거래일(11/18), 분봉은 현지 달력 시각(`11/17 21:01`) → 거래일 하루가 분봉에서 이틀(전날 21:00 ~ 당일 20:00)에 걸침. 분봉 일자 구분·"당일" 필터·분봉→일봉 합성·일자별 분봉 조회 범위에 영향 가능. 우리가 해외 분봉을 쓰게 되면 거래일 기준 재그룹 필요
- [ ] 인포맥스 회신: ① 세션 표시가 Overnight·거래중단 중에도 `AFter`(대상·비대상 동일, IMAX DLL에 Overnight 라벨 문자열 없음) ② Overnight 시작 시 다음 거래일 전환이 의도인지 + 분봉에 거래일 정보가 있는지·분봉 조회 일자 기준(현지일/거래일)·분봉 화면 일자 구분 기준 ③ After 시세 대비가 당일 정규장 종가가 아닌 전일종가 기준(7.08, +0.41 = 6.67 기준)인지 ④ (참고) 전일거래량 57.2M vs After 종료 시 당일 거래량 17.6M 집계 범위 차이
- [ ] 업무부서 확인: 12/7부터 야간 **주문**도 받는지 (받으면 주문 가능시간·세션 처리 등 우리 쪽 작업 발생, 시세만이면 확인으로 끝)
- [ ] 11-26 메일(화면·차트 작업 내역): 실시간 화면 일자 기준 현지일→**Trading Day**, 실시간 수신 시 전일종가 등 재조회·재계산, 차트 N분봉 00시 전 데이터 누락·일봉 00시 끊김/2개 수정. 대상 5500·5560·5660·5670·5680·5681·5682·5683·5685·5720·5860. 테스트 시점(KST 동절기): 09:50 미리 열기 → 10:00 장마감 → **11:00 열어둔 화면 실시간값 = 재조회값** → 14:00(ET 00시) 분봉 연속·일봉 1개·일별추이 → 18:00 Pre 전환. 추가로 볼 것: 비대상 종목 섞어 비교, 5685 ADR 비교 기준일, 5720 업종지수, 11시 이후 새로 연 화면 vs 열어둔 화면. 확인 필요: 작업 완료 여부/우리 역할(테스트·배포), 주문화면 5500·5560 변경 범위

### 티커 뉴스 — 브릿지경제 추가 (axiscm + sm)

- [x] (12-09 사용자 적용, 설정화면 목록 표시 확인) `DLL/axiscm/AxCommon.cpp:709` `newsSource[]`의 `"뉴스웨이",` 뒤에 `"브릿지경제",` (반드시 맨 뒤 — 저장값=목록위치+1)
- [x] (11-13 커밋에 이미 반영) `DLL/sm/Pane.cpp:3468` 다음 줄 `case 16: index = 18; break;` (저장값 16 → GUBN 18, GUBN은 7710과 같은 가정)
- [ ] 서버 실시간 뉴스 필드41 브릿지 구분값=18 확인 후 티커 수신 테스트, `axiscm.dll`+`sm.dll` 동시 배포

### VBScript 지원 중단 대응 ([VBScriptDeprecation.md](VBScriptDeprecation.md))

- [ ] **(배포 전 필수)** `ibks/dll/vbs/scriptEngine.cpp` `Initialize`의 테스트 코드 `CLSIDFromProgID(L"VBScript1", ...)` 블록 제거 — 남기면 모든 PC에서 스크립트 미동작
- [ ] HTS 쪽 안내: 프로세스당 1회(`static bool`) 메시지 + 실패 로그. 화면 열 때마다 띄우지 않음
- [ ] AxisAgent 활성화 경로(시작 시 검사 + `VB체크등록` 버튼)를 Win11 24H2 이상에서 실측: Sysnative DISM + runas, exit 코드, 켠 뒤 재실행 필요 여부
- [ ] AxisAgent에서 "아니오" 선택 시 다시 묻는 주기 결정 (지금은 HTS 실행 때마다)
- [ ] 메시지박스를 화면 오픈 중에 띄우면 느려지는 현상 원인 설명
- [ ] 회사 보고(2단계 일정·증상·단기/장기 대응), 아이티젠 제안서의 맵 스크립트 처리 방안 확인, 직접 로드 대안 법무·보안 확인 여부 결정

### astxManager.dll — ASTx 모듈화 ([astxManager_construction.txt](../astxManager/astxManager/astxManager_construction.txt))

- [ ] installASTx 경로 실측 (ASTx 미설치 PC/VM): `AM_Install` → 설치 후 `AOSRESTART` 재시작까지
- [ ] 6단계: MainFrm의 fallback 코드를 `AstxClient`로 이동, MainFrm ASTx 함수는 UI·정책만 남김
- [ ] 7단계: 두 콜백(`STSDKEX_EventCallback`, `AKSDK_Callback`) 스레드 ID 확인 → AstxClient static 콜백 + `PostMessage`로 MainFrm 전달 (pParam 값은 Post 전에 복사)
- [ ] 8단계: MainFrm.h의 SDK include/lib를 AstxClient로 이동, `Err2Str`·`g_pIAstxAkSDK` 정리
- [ ] `MainFrm.cpp` 336 `WriteLog()`에 넣은 테스트용 `OutputDebugString` 3줄 배포 전 제거 여부 결정 (원래 본문 `#if 0`이라 no-op 함수, 켜면 176곳 출력)
- [ ] astxManager 프로젝트 Debug|Win32 문자 집합 MultiByte로 변경 (지금 Unicode → Debug 빌드 시 `IAstxMkd8A` 타입 오류)
- [ ] 배포: `axis.exe` + `astxManager.dll` 함께 (DLL 없으면 기존 경로로 동작하므로 반대 경우는 안전)

### IB771000 종합시황 — 하단 Edge(WebView2) 뷰어 방어 로직

- [ ] 프로세스 종료(kind=0·1) 복구 재확인 1회 (IE 폴백 추가 후, kind=0 env 재생성 실패 시 IE로 가는지 포함)
- [ ] env 미준비 재시도 경로(`env NOT ready -> retry`) 확인: PC 재부팅 직후·저사양 PC 첫 실행 — 5초 안에 env가 안 되면 이제 IE로 전환됨(why=2)
- [ ] 배포: `BrowserWindowEdge.cpp/.h` + `MapDlg.cpp/.h` (브릿지 작업과 같은 DLL이므로 newstab과 함께 나감)
- [ ] 참고(범위 외): `NavigationStarting`이 http:// 링크 차단, `Resize()` 콤마 연산자, `Navigate()`의 무의미한 Event 대기, kind=0 화면 2개일 때 env 2회 생성(무해). `UploadEdgeEnv` 판단은 axis.ini `[EDGE]` 하루 1회 캐시(당일 런타임 제거·손상 시 그날은 Edge 시도 → 이제 IE 폴백으로 흡수)

### axis.exe — 캡션바 끌기 중 화면 닫힘 크래시 (2026-11-25 덤프 `khs779_11259h32m21s.dmp`)

원인: `AXIS/XCaption.cpp` `CXCaption::OnLButtonDown`에서 `WM_NCLBUTTONDOWN(HTCAPTION)` 끌기 루프 중 화면이 닫혀 `GetParent()` NULL → `ModifyStyle` 크래시. 개발 트리 수정 완료(`hThis` + `::IsWindow` 검사)

- [ ] 운영 소스 가져와 diff: `MapHelper.cpp`(WM_CLOSE Send→Post), `CertLogin.cpp`(Alt+F1 체이서), `MainFrm.cpp/.h`, `XCaption.cpp`, `PrinterSettings.cpp`, `whdump.cpp`, `StdAfx.h`, `axis.vcxproj`, `H/TickStore.h`, `H/axis.h` (가능하면 AXIS·H 폴더 통째로 → `diff -rq`)
- [ ] 운영 트리에 `OnLButtonDown` 함수만 교체해서 빌드 → 캡션 끌기·최소화/최대화/닫기·아이콘 상태 끌기 확인
- [ ] 배포 빌드 `axis.pdb` symstore 등록 (운영 09-11 빌드는 Age 1 PDB가 없어 Age 2로 추정 분석했음)
- [ ] `H/axis.h` `_caH`의 `map[256]`(미커밋)은 Wizard `Guard.cpp:1995`와 짝 — Wizard와 함께 커밋

### CX_WEBEDGE (맵용 WebView2 컨트롤) — CX_EDGEWnd 기능 병합 ([CX_WEBEDGE_EdgeFallback.md](CX_WEBEDGE_EdgeFallback.md))

기준 소스: `CONTROL/CX_WEBEDGE` (구 `CX_WebView`, 배포본이 이 소스로 빌드됨). 옮겨올 원본: `CONTROL/CX_EDGEWnd`

- [ ] **(집에서) IE 전환 상태 공동인증서 로그인 POST 테스트**: `if (!SUCCEEDED(hr2))` → `if (1)` 강제 실패 후 공동인증 로그인 상태에서 IB201800/IB980002 → 로그 마지막 줄 `IE POST url = [https://www.ibks.com/LoadService.jsp] body len=…` + 로그인된 페이지 표시 확인, 끝나면 `if (1)` 원복
- [ ] IE 전환 상태 IB212800 탭 변경(`Seturl2` → `IE navigate`), 창 크기 변경·화면 닫기 확인
- [ ] IB212800 운영: Edge READY 뒤 아무 호출 없음 → 맵이 READY(`evOnDblClk`)에서 이동하지 않음(핸들러가 `WebLink1`, 이동은 종목 OnChange·BTN_JM·탭 클릭에서만). 종목 입력·탭 클릭 로그 확인 + 기존 배포 DLL에서는 열자마자 페이지가 떴는지 비교
- [ ] (선택) `OnTimer` case 첫 줄 `ELOG("timer=[TM_xxx] fired")` — 들여쓰기 부모 줄 보이게. Frame 로그 2줄도 `ELOG_EV(..., m_seqNav, ...)`로 번호 묶기
- [ ] 개선 후보: Edge READY 시 받아 둔 URL 바로 이동 (지금은 TM_IB2023 1초 타이머까지 약 640ms 대기)
- [ ] (참고) `Navigate` 경로의 `IsDupNavigate`는 맵이 `NavigateAuth`로 바뀌어 실측 못 함 — `Navigate` 쓰는 맵에서 기회 될 때 확인
- [ ] FnGuide: 이 PC `ONLYBROWSER.INI [FNGUIDE] PublicKey` 없음 → `auth=FAIL(PublicKey?)`, auth 없이도 현재 페이지는 열림(서버 미강제). 배포 계획과 함께 확인
- [ ] 배포 전: `GetAuthParam` 로그의 id/ip/mac 출력 정리
- [ ] 4 `CX_EDGEWnd` 폴더 정리(`_old`), [CX_WEBEDGE_EdgeFallback.md](CX_WEBEDGE_EdgeFallback.md) 경로·내용 갱신
- [x] (12-25 사용자 확인: 잘 됨) FnGuide Auth(전 개발자 추가, 기한 2026-12-30): IB2023Y0~Y6을 `NavigateAuth`로 바꿀지, `ONLYBROWSER.INI [FNGUIDE] PublicKey` 배포 — 전 개발자와 계획 확인. **테스트 맵을 개발자에게 받아** Edge·IE 전환 양쪽에서 `auth=` 붙는지 확인 (11-25 IB2023Y0은 아직 `Navigate`로 `comp.wisereport.co.kr` 호출)
- [ ] `CheckCloude()`가 axis.ini → 레지스트리로 바뀜: 클라우드 인증서 사용자 웹 로그인 테스트
- [ ] 배포 로더 정리: 운영 `dev\WEBVIEW2LOADER.DLL`이 1.0.622.22 → 3595.46(`db0a118b…`)으로 맞출지 결정
- [ ] (참고) IB212800 `WebLink.strLog` 속성은 어느 소스에도 없음
- [ ] **웹 담당 문의 (IB980002 8414 로그인 페이지)**: 12-02 운영 ID 로그인 + 새 DLL, 운영 전체 재설치(기존 DLL) 모두 `serviceWrapper → ISR00070 → regular.jsp` 동일 → **CX_WEBEDGE는 기획대로 동작, 원인은 웹 서버/화면 쪽**. 문의: ① LoadService/serviceWrapper가 auth를 성공 처리했는지 ② ISR00070이 regular.jsp로 보낸 이유(세션 없음/인증 수준) ③ HTS 연동으로 열리는 화면인지. 로그인만 필요한 다른 웹 화면으로도 비교. (운영 테스트는 기록이 남으니 개발기에서)
- [ ] (보안·배포 근거) **기존 운영 DLL은 `[EDGE] FrameNavigationCompleted strUrl=[...]`에 auth 전체 평문 출력** → 고정키 XOR라 id/접속비번 복원 가능. 새 DLL(`LogUrl` 마스킹) 배포 필요
- [ ] **(주중, 집) 운영 반영 테스트** (12-07: 집 노트북 개발 빌드 로그인 정상까지 확인, 운영 DLL 교체는 남음): 맵 수정 없이 운영 `dev\CX_WEBEDGE.DLL`만 오늘 최종 빌드로 교체(원본 백업 `CX_WEBEDGE_.DLL` = 11-23본과 동일 확인). 8414(IB980002 `Navigate2 1`) → **IB980004 `Navigate2 3, u`(오늘 미테스트, IE 경로는 신규·https 보정 없음)** → IB212800(`Seturl2`·뒤로/앞으로) → `BrowserPopup` 맵(IB498973/IB610900). 문제 시 `CX_WEBEDGE_.DLL`로 원복
- [ ] [IEWnd.cpp:440](../../CONTROL/CX_WEBEDGE/IEWnd.cpp#L440) `MakeFinalUrl` 로그 `ILOG("url=[%s]", (LPCTSTR)LogUrl(url))`로 마스킹 반영 확인 (12-02 테스트 중 auth 평문 출력됨 — 해당 로그 줄 삭제)
- [ ] CIEWnd 정리: `PopupUrl`의 미사용 `hRet`, 이제 아무도 안 쓰는 `EmbedGet(..., FALSE)` 경로
- [ ] (선택) [EdgeWnd.cpp:823](../../CONTROL/CX_WEBEDGE/EdgeWnd.cpp#L823) 주석 `// CAxBrowser (IE) URL navigate, not CEdgeWnd::Navigate2(gubn)`
- [ ] 테스트 후 설정 원복: `BROWSERPOPUP_.TXT` 이름, `WEBINFO.INI [cx_webEdge] browser=` (빈 값). `BrowserMode`는 이제 안 읽음
- [ ] (잠복) 팝업 인증서 POST용 `tab\edge.html`에 `certType` 없음 → 클라우드 인증서 사용자 실패 가능, 팝업은 FDS 미전송(운영 CX_WebLink `openhtml`과 동일)
- [ ] (배포 전) 팝업 인증서 POST가 만든 `tab\edgeRP.html`(서명값 auth 포함)이 지워지지 않고 남음 — CX_WebLink부터 같은 방식
- [ ] (보류) Ready 이후 Edge 런타임 크래시는 IE 전환 안 됨(`ProcessFailed` 미등록) → 빈 화면, 화면 재오픈으로 회복. 필요 시 `add_ProcessFailed` → `WM_EDGE_FAILED 7`
- [ ] (참고) `Navigate`는 `TM_FNAUTH`/`m_strAuthUrl`을 안 지움 — 지금은 `NavigateAuth` 쓰는 맵이 IB2023Y0뿐이고 `Navigate`와 섞지 않아 무해. 섞게 되면 `Navigate`에 `KillTimer(TM_FNAUTH); m_strAuthUrl.Empty();`

### HTS — 디버거 연결 시 mshtml.dll 접근 위반 (다른 직원 PC)

다른 직원 PC에서 cx_Amount 릴리스 디버깅하려고 axis.exe(x86)에 VS 연결 → `mshtml.dll 0xC0000005 (0x0000010C 읽기)`, F5 해도 반복. 디버거 없이는 정상 → 64비트 Windows가 WndProc 안 예외를 삼키는 것으로 추정(숨은 예외). procmon 결과 mshtml 첫 로드: 화면번호 입력 → `CMapHelper::CreateChild` → 맵 vbscript → **axisform `CfmBrowser::_Navigate` → `Cbrowser::xNavigate`(browser.cpp:115, CHtmlView)** → ieframe → `LoadLibraryExA` → **`paperphk32.dll` 후킹(보안 프로그램 추정)** → mshtml

- [ ] (내일, 그 직원 PC) AxisAgent 종료 → VS 연결 대상 **네이티브만** → 재현 시 `덤프를 다른 이름으로 저장`(힙 포함 미니덤프) → `D:\src\IBKS\err\crash\` → cdb(`D:\symbol;D:\symstore`, mshtml.pdb 8개 버전 보유)로 분석. 끝낼 때는 `모두 분리`
- [ ] 그때 입력한 화면번호 확인 → 그 맵의 브라우저 컴포넌트 사용 방식 보기
- [ ] 문제없는 PC의 axis.exe에도 `paperphk32.dll`이 로드되는지 Process Explorer로 비교
- [ ] (참고) `Cbrowser::xNavigate`: `GetBusy()`면 `TM_WAIT` 반복 재시도, 아니면 `Navigate2` 후 UI 스레드 `Sleep(150)`

### 공통 로그 체계 ([LogConvention.md](LogConvention.md))

- [ ] CX_MarketPicker: (선택) create `this=%p`·`OnDestroy` destroy 로그, `OnMessage`(DLL_TRIGGER/DLL_OUBx) 입구 로그, 기존 `OutputDebugString` 상태덤프 정리
- [ ] 새 아이디어는 LogConvention §10 표에 추가 (후보: E 꼬리표 공통화, 요청 단위 경과시간, TR 송신 시 seq 저장, Wizard TR 송신 시점 로그)

### CX_Account(운영) 계좌 콤보 로그 · 직원/고객 동작 ([CX_Account_AccountCombo.md](CX_Account_AccountCombo.md))

- [ ] (선택) `AddAcc` 1155 유형 skip 로그 미적용분 넣기 (`agent skip ... why=[type=%s not allowed]`)
- [ ] 그룹 메뉴 "전체" 직접 선택 시 `ret=0 (0=all) 2 -> 0` 확인
- [ ] 테스트 계정 999 그룹 원복 (IB0000A2에서 이름 바꿔 소멸 → 서버에서 재생성 필요할 수 있음)
- [ ] 배포 전: `StdAfx.h` `DF_TEST_STAFF` 주석 처리, 기존 `[ACCN] 1 [%s]` 평문 히스토리 로그 정리
- [ ] (업무 확인) 고객이 999 그룹 이름변경/계좌 전부삭제 → 필터 영구 해제 허용 여부, 999 그룹에 유효 유형 계좌 0개면 빈 콤보 의도 여부, 999 그룹 서버 생성 시점
- [ ] (잠복·기록만) 999 감지=아이디/선택=이름 불일치, `ParseSACMQ329` 4120 `&&`→`||`, 직원 wrap skip 시 `DeleteAcc` 인덱스 어긋남 가능성, `_GetGroup` 사용 맵 조사

### 종합화면(IB2000XX) 같은 종목 재조회 낭비 — 보류 (로그 근거: [LogConvention.md §9](LogConvention.md#9-적용-현황))

- [ ] 같은 종목 재입력 시 TR 10건 재조회(IB2000XE/ZQ/XF/XG/X6/X0/X3/XI, IB999918, IB10011Z). IB12010A·IB20008C는 skip → 두 맵의 skip 방식 확인 후 적용 검토. 직접 입력 새로고침 의도인지 기획 확인 필요
- [ ] (부차) 피커 `SetsCode`/`SetsMarket` 같은 값 반복 + 매번 `FROM_MAPNMAP` 송신 (클릭 1회 29회) — 맵 스크립트가 같은 값을 연속 2번 넣는 곳 있음

### 2027 HTS 고도화 — 분석 문서 소스 대조 (`D:\src\IBKS\기획\고도화\HTS 분석`)

- [ ] (CX_WEBEDGE 끝난 뒤) axis-protocol-master 3장 AXIS HEADER(`h/axis.h` `_axisH`: msgK/stat/auxs/winK/unit ↔ MSGK/ACTF/CHKF/XWIN/YWIN)부터 한 장씩 대조. 1~2장(G/W HEADER = `_fmH`, `sock/Stream.cpp`)은 11-26 완료
- [ ] 이후 fms-rts-format → oop-cases → ledger-plaintext-census 순
- [ ] **(12-09 오전)** 업체 플랫폼 설치본 HSolution(`D:\util\HTS\HSolution`) 분석 이어서: `ibks/docs/` 문서화 또는 우리 맵/VBScript ↔ HSolution `.xms`/JavaScript 1:1 대응표 (어느 쪽부터 할지 사용자 선택)
- [ ] (부차) [CertifyArchitecture.md §7](CertifyArchitecture.md) 에 신규 엔진(`DF_MD_CERTSIGN`, `m_pCSSign` 축약서명) 경로 반영 — 현재 벤더 OCX 기준만 있음

### 클라우드 로그인 유도 팝업 (IB820850 → IB9999AE → IB9999AF, 작업 폴더 `D:\src\IBKS\기획\클라우드유도`)

- [ ] 개발기 테스트: 레지스트리 `CLOUDELOGIN`/`OnlySise` 0·1 조합, 직원 로그인 미표시, Trace에 `reg=IBK투자증권MAC` 확인
- [ ] 기획부 결정 후 설정파일 확정 (`tab\CLOUDEGUIDE.INI [CLOUDEGUIDE] USE/F2/F4/POS` 안) → 패치 목록 등록
- [ ] 배포 전 IB9999AE의 USE·기간 체크 주석 해제
- [ ] IB9999AF 화면 내용(안내 문구/이미지, 버튼 동작) 정하기

### CX_Symbol — 실시간 VI 처리 (2016 화면)

- [ ] 2016 화면에서 CX_Symbol 실시간 VI 발동/해제 처리 확인 (참고: 2026-08-27 `m_jinfo` 실시간 alert 미갱신 수정 건)

### 공동인증서 고도화 — SignKorea 클라이언트 모듈 10.0.9.9 (`D:\src\IBKS\기획\공동인증서 고도화\6. HTS DLL 모듈`)

- [ ] **(다음, 12-11) 공동인증 로그인 플로우부터 다시 이해**: 로그인 → `CGuard::Certify`/`OnCertify` → `CCertifyCtrl::CertifyFull`(`sk_if_CertSetSelectExt` → `SignDataWithR`) → `CertifyName`/`CertifyId` → `OnSign` → `AddRegistry` CA → `caOKx→caRUN` (참고 [CertLogin_3Ways.md](CertLogin_3Ways.md))
- [ ] 남은 테스트 (새 OCX + 10.0.9.9): 클라우드 로그인, 이체 등 TR 서명(`Certify(TR-sign) local sign OK signedLen=`), 비번 오류횟수·취소
- [ ] (확인용) 운영 OCX + 새 DLL에서 **클라우드 로그인** — `CloudConfig` 값전달 크기 불일치 위험이 가장 먼저 드러날 곳
- [ ] 3072비트 테스트 인증서 사인코리아에 요청 → signedLen 실측(추정 2.2~2.4KB, HEX 4.5~4.8KB), Wizard caFULL `wb[8K]` 여유 확인
- [ ] 서버 담당: 3072비트 서명 검증·서명 길이 필드 지원 여부
- [ ] 플랫폼 개발자 전달: **axCertify 소스 수정 없음**, CaLib 헤더 2 + lib 2 교체 후 재빌드, OCX + SK DLL 10개 동시 배포
- [ ] (12-11 결정) 재빌드 OCX + 10.0.9.9를 **개발기에 반영해 여러 사람이 쓰면서 추이 관찰** → ID/PC인증서/클라우드 로그인, 이체 서명, 인증서 관리 메뉴 이상 여부 수집. 원복 세트 = 이전 OCX + `CaLib/back_261210` DLL 전체
- [ ] 개인 엔진 `ibks/certsign` 재사용 시 `include`/`lib`를 10.0.9.9로 교체 후 재빌드 (현재 실행폴더 certsign.dll 이름 변경해 둔 상태)
- [ ] 업무 결정 대기: 14세 미만 클라우드 가입(`USE_MINOR`), 해외번호 인증(`AbroadPhone`, CertifyCtrl.cpp 1797 주석)
- [ ] `클라이언트버전별_기능대조표--V10,0,9,9.hwp` 내용 정리(PDF/텍스트 변환 필요)

### Open API (IBKSConnector.ocx) — 무결성 검사 (`OCX_INTEGRITY_ENFORCE`)

- [ ] (다음 패치) `S_PIDOVERS` 해시 대상 경로를 `m_home\exe` → `GetRootPath()`(실제 로드된 OCX 폴더)로 변경. 수정: `filename.Format("%s\\IBKSCONNECTOR.OCX", (LPCSTR)GetRootPath());` + `integrity file=[..] home=[..]` 비교 로그. 먼저 `ENFORCE 0`으로 두 경로 동일 여부 확인 후 반영 (토러스 확인 끝난 상태라 이번 패치에선 제외)
- [ ] 이번 패치(`ENFORCE 1`) 반영 전: DebugView로 `integrity result nrec` 실측(12-09 서버 미등록 상태에서 `nrec=[1] module=[IBKSCONNECTOR.OCX]` 확인 → 불일치 쪽 OK; 서버 등록 후 `nrec=0` 확인 남음), Themida 처리 후 최종 OCX 해시를 서버 등록, 토러스 OCX와 자사 배포 OCX가 같은 파일인지(서버가 해시 1개만 받는지) 확인
- [ ] 이후 OCX 패치마다 서버 해시 동시 갱신을 운영 절차에 포함
- [ ] 참고(미수정): `C_PIDOVERS` 서버오류(ecod) 미검사·응답 타임아웃 없음, `GetFileSHA256` 예외시 미초기화 반환

### 간편인증 (ATON AtPass) HTS 로그인 ([SimpleAuth_Login.md](SimpleAuth_Login.md))

- [ ] 서버 담당자 확인: 기획안 **간편인증(푸시) 탭**의 서버 경로 — `axlogonc optn[0]='5'/'6'` + ATON 0109 직접 방식인지, 중계 + `CUST_NO`인지 (§10, §8)
- [ ] 서버 `5101` 처리 확인: `sdat`(0807 요청 = 번호 묶음)를 0807 재호출로 확인하는지(`060008` 우려), 채널서버(`piborely`)가 결과를 기록해 대조하는지
- [ ] 기획안 질문: QR 흐름의 "앱 푸시"는 누구에게 보내나(QR은 사용자 미상), HTS "간편인증 로그인 사용등록"(PC↔고객 바인딩) 저장 위치
- [ ] 요건정의서 `v0.3_1129.pptx`는 DRM → PC에서 직접 열어 HTS 부분 확인
- [ ] 업체(ATON) 질문 정리·전달: NONCE 형식, 서명 데이터(6144) 형식, BIO `CRTC_DATA_CON`·키 바인딩·앱 위변조 탐지, PIN-개인키 관계, 4단계 `060008` 거부 여부 (§8)
- [ ] 기획안 보고 → UI 맞춰 개발 계획: ① QR 로그인(`cx_SimpleEasy` 정리 — DLL 이름 충돌, 결함 A~F, 새 로그인창 탭) ② 간편인증(푸시) 탭 신규 ③ MOTP(`CX_SimpleAuth`) 연결 점검. 개발 후 스위치로 꺼 두기 가능
- [ ] (향후 검토) 축약서명으로 송신 데이터 서명 — 간편인증 사용자의 `US_CA` 대체·출처 증명용(메모리 변조 대응 아님). 서버 MTS 검증 재사용·ctx 유지·최신 lib 필요 ([§12.1](SimpleAuth_Login.md#121-축약서명으로-송신-데이터-서명))
- [ ] (업체 질문) `AtPassRsa` PC용 화이트박스 버전 유무·OpenSSL 1.1.0f 대체 빌드 — 키 탈취 방지용 ([§12.2](SimpleAuth_Login.md#122-pc-화이트박스--메모리-변조를-막을-수-있나))
- [x] (12-27) `EasyAuthManager`(`ibks/EasyAuthManager`) 빌드·`axis.sln` 등록 확인, 단계 로그(STEP0~9)·실패 처리(`FailAuth`/`RestartAuth`)·결함 A~M 수정, 세션 보관 `CEasySession` + export `EA_*` 4개 → [SimpleAuth_Login.md §13](SimpleAuth_Login.md#13-easyauthmanager-정비-2026-12-27)
- [ ] **(사무실) 실서버 테스트**: TestDlg(Release)로 실제 중계서버 IP/PORT → 폰 승인 → STEP0~9, QR 그림 표시(H), `[QRCODE][SESSION] SetLogin READY`, `EA_IsReady=1`·`EA_Sign ret=512`. 오류 응답(0805/0806/0807) 나오면 `FailAuth` 메시지 확인. 준비물은 §13.4
- [ ] **(사무실) AXIS 연결** (운영 소스 기준): `CertLogin.cpp` `ShowQRDlg` DLL 이름 `cx_SimpleAuth.dll` → `EasyAuthManager.dll`(2줄), 성공 시 `FreeLibrary` 하지 말고 `CMainFrame` 멤버에 보관, 종료·로그아웃 때 `EA_Clear` → `FreeLibrary`. 운영 `cx_SimpleAuth.dll`의 브라우저 이중 해제(K)도 이걸로 해소
- [ ] 커밋 시 제외: TestDlg `pch.h` `DF_PLACE_COMPANY1`(노트북 경로용), `TestDlg-b_TestDlg/image/`
- [ ] (선택) `DlgQr::OnQROther`도 `EndDialog` → `OnCancel()`, `CDlg_SimpleEasy::OnDestroy`에서 `ReleaseEasy()`를 `CDialog::OnDestroy()` 앞으로
- [ ] (모듈화 개선 후보) `ShowQrCode`: DLL 경계 `CString`, 반환 `new char[100]` 미해제, `pdata` 2048 고정 복사, 실패 사유 없음(1/0만), `StdAfx.h`가 AtPassRsa lib 4종 동시 링크, 입출력 구조체로 정리(B-2 로그인창 삽입 대비)
- [ ] 푸시 탭: UI는 B-1(EasyAuthManager 안 팝업 다이얼로그, 탭 [간편인증|QR])로 먼저 → 서버 호출은 빈 함수로. 서버 경로(휴대폰 인증·PC 등록·푸시 요청이 중계서버인지 HTS TR인지) 확인 후 채움
- [ ] (업체/기획 질문 후보) 사전 발급 시 일련번호↔고객번호 등록 주체, 미가입 고객 QR 스캔 응답, 폰 앱 접속 PC 정보 표시(QR 피싱)

### axCertify — HTS 시작 시 조용히 죽음 (2026-12-16)

- [ ] 재발 시 마지막 로그로 위치 판별: `GetLocalIP end`만 → CludeUSE 전 / `CludeUSE igubn=`까지 → 위자드→axCertify 진입 / `CertifyCloud ENTER`까지 → axCertify 내부
- [ ] 재발 시 `lmvm axCertify`(타임스탬프·경로), `.exr -1`, `kv` 확보. 재빌드한 OCX PDB symstore 등록
- [ ] (선택) `CGuard::CertifyCloude` InvokeHelper 전후 로그 추가(코드 제시만 함)

### 7111 종합차트 — cx_Symbol 위 종목명 덮어쓰기 (2026-12-16)

- [ ] 원인 확정: 차트 툴바의 종목명 에디트(cx_Symbol보다 넓고 Z-order 아래, `WS_CLIPSIBLINGS` 없음)가 다시 그려지며 덮음 → 차트 소스에서 에디트 숨김(권장) 또는 `WS_CLIPSIBLINGS` 추가. 차트 소스 위치 확인 필요
- [ ] cx_Symbol `OnPaint`의 진단용 `DrawText` 주석 처리·로그 원복 확인

### CX_NEWPHONEPAD — IB878800 화면 열 때 자동로그인 실패 (2026-12-18 접수, 휴가 후)

현재 흐름: 맵 `OnStart` → `EAPI_connect()` → `Settimerx 2, 1000` (1초 뒤 1회) → `EAPI_login()` (`EAPILogin(edID=SYSTEM.UserID, edDevID, "", "")`). 실제 성공/실패는 콜백 `1101 RES_LOGIN` → `1305 EVT_IN_SERVICE`로 옴. 지금 로그는 전부 `OutputDebugString`라 현장 PC에서 남는 게 없음.

- [x] (12-27 집) 파일 로그 추가: `MainWnd.cpp`에 `PLOG`(`axDiagLog` + `t=GetTickCount()`) — 위치 `<HTS>\exe\ping\cx_newphonepad_YYYYMMDD.log`(폴더 없으면 생성). OnCreate(init·lib)/Connect(begin·end·isConnect·server)/Login(begin·end·isConnect·isLogin)/OnAppLog(콜백 1101·1305·1304 전부)/PhonePad(길이만)/Logout·Disconnect·Destroy. CB_UUI 1314·UUI 로그의 DATA(암호화 비번 토큰) → 길이만, `HTS^ token not found` 추가. 코드 원본 `src/source.txt`
- [ ] **`OnAppLog`의 `PLOG`를 `if (pStr) {` 안으로 옮기기**(지금은 NULL 검사보다 앞) → 빌드
- [ ] **(12-28 사무실) 테스트**: 사무실에서만 가능, 테스트 방법(서버 IP·내선·직원 계정 등) 현장에서 다시 확인 → 확인되면 문서 정리(새 문서 또는 메모리 `project_cx_newphonepad` 보강). 판별: `connect end bRtn=0` 접속 실패 / `login begin isConnect=0` 대기 부족 / `RES_LOGIN Cause=1017~1020` 서버 등록 / 1101·1305 없음 = 응답 없음
- [ ] **비밀번호는 절대 파일에 안 쓰기**: `CB_UUI` 복호화 값·`m_sAccPass`·`SendPassToMap` 내용 제외 (`OnAppLog`로 오는 메시지만 기록)
- [ ] 의심 ① 접속 실패해도 1초 뒤 로그인 시도: `EAPI_connect`가 결과와 상관없이 타이머 2를 검 → `ret = False`면 로그인 건너뛰고 로그 남기기
- [ ] 의심 ② 1초 대기 부족: `EAPIConnect`가 TRUE여도 서버 세션 준비 전 로그인 가능성 → 로그 시각으로 확인 후 필요시 재시도(예: 1101 실패 시 3초 뒤 1~2회)
- [ ] 의심 ③ 로그인 실패 시 재시도 없음: 맵 `OnChange`는 "로그인실패"면 접속 버튼만 켬. Cause 코드(1017 장치없음 / 1018 중복 / 1019 HR 내선없음 / 1020 다른 HR)를 파일 로그로 확인
- [ ] 맵 오타: `EAPI_login`의 `bLogin = F` → `bLogin = True` (F는 미선언 변수라 Empty)
- [ ] 재현: 안 된다고 한 직원 PC에서 새 DLL로 화면 열기 → 로그 파일 회수 → 접속/로그인/Cause 중 어디서 멈췄는지 판별
- 참고: 메모리 `project_cx_newphonepad`(콜백 구조·9단계 흐름), 소스는 CP949 → iconv 절차

---

## 2026-12-27 (일)

### 한 일

- **CX_NEWPHONEPAD 파일 로그**(집, 사용자 수정·Claude 리뷰): `PLOG` 추가, 비번 토큰·전화번호 마스킹. 대상은 직원(8788 열면 바로 자동 로그인 → 실패) 확인
- IB878800 맵 사본(`기획/폰패드/IB878800`)은 6월 버전이라 자동 로그인 없음 → 맵 수정(접속 실패 시 로그인 건너뛰기, `bLogin = F`)은 사무실 `map_src`에서
- (참고) `SendPassToMap`이 콜백 스레드에서 `m_sRes`에 비번을 넣고, UI 스레드 `OnAppLog`도 `m_sRes`를 덮어씀 → 겹치면 맵이 로그 문자열을 받을 수 있음. 이번 증상과 무관, 기록만
- **간편인증 EasyAuthManager 정비**(집, TestDlg) → [SimpleAuth_Login.md §13](SimpleAuth_Login.md#13-easyauthmanager-정비-2026-12-27)
  - ATON lib/dll이 `*.lib` gitignore로 git에 없음 → `src/ATON_lib/lib`·`bin` 원본에서 복사
  - 단계 로그 STEP0~9 + 파일 로그 `ping\easyauth_*.log`, 송신은 `SendRelay` 한 곳
  - 중계서버 응답을 흉내 내는 시뮬레이션으로 정상 흐름 끝까지 확인 후 시뮬레이션 코드 제거(사용자 결정)
  - 크래시 2건 원인 확정·수정: `OnPaint` 배경 그림 NULL, **브라우저(CHtmlView) 이중 해제**(운영 DLL에도 있음)
  - 실패 처리 `FailAuth`/`RestartAuth`(만료·연결 실패·무응답·0805/0806/0807 오류), QR 그림 안 보이던 버그(H), 메모리 누수(J), `OnExit` 정리 누락(M)
  - 축약서명 대비 `CEasySession`(키쌍·0807 결과 보관) + export `EA_IsReady/EA_Sign/EA_GetCustNo/EA_Clear`
  - `127.0.0.1:1` 실패 경로 테스트 OK
- **TestDlg**: Release 출력 경로를 상대경로로(`..\release\`, VS가 열린 채 저장해 한 번 덮어써짐), 종료 시 크래시 = 같은 이름 구조체 `_gridHdr` 두 개(ODR) → `DefineData.h` `_threadGridHdr`로 변경
- 덤프 분석: 이 PC에 cdb 없음 → python `minidump` + `dumpbin /disasm` + `.map`으로 크래시 함수·종료 콜스택 확인
- **[MFC_Pitfalls.md](MFC_Pitfalls.md) 신설** — MFC/C++ 오류 사례집(CHtmlView 이중 해제, ODR 소멸자, new[]/delete, NULL 비트맵, 덤프 처리기 메시지 상자, d 접미사 DLL)
- 코드 원본: `src/source.txt`(폰패드), `src/source_easyauth*.txt`(간편인증, `source_easyauth.txt`의 시뮬레이션 부분은 제거돼 무효)

### 다음 할 일

- 12-28 사무실: `OnAppLog` 수정·빌드 → 8788 테스트(방법 현장 확인) → 결과 보고 문서 정리
- 사무실: 간편인증 실서버 테스트 + AXIS 연결(DLL 이름, 성공 시 DLL 유지) — 누적 목록 간편인증 절
- US_ENC 12-18 반영분 결과 확인, 해외주식 야간주문 업무부서 확인, `NOENC.TXT` 운영 차단

---

## 2026-12-25 (금)

### 한 일

- 휴가 주간(12-21~25). 상태 확인: US_ENC는 12-18(금)에 전부 반영, 별다른 문의 없음(결과는 아직 못 봄). FnGuide Auth 잘 됨
- 이 PC `git pull` 오류: 커밋 안 된 `src/AXIS/axis.sln`(AxMCtrl·Cx_NotifyEx 추가)이 원격 `e4f30932`와 겹침 → 현재 원격과 같은 커밋, axis.sln만 M으로 남음

### 다음 할 일

- 12-26(토): CX_NEWPHONEPAD 파일 로그 작업 (누적 목록 해당 절)
- 12-26~27 주말: 간편인증 EasyAuthManager (빌드 확인 → TestDlg QR 로그인 → `CertLogin.cpp` DLL 이름)
- 12-28(월)~: 당번(12-28~1-1). US_ENC 반영 결과 확인, 해외주식 야간주문 업무부서 확인, `NOENC.TXT` 운영 차단

---

## 2026-12-17 (목)

### 한 일

- **간편인증 로그인 1~6단계 복습**(2~6단계 대화로 정리): 주체는 폰(QR 번호=어느 요청, 폰 인증서 일련번호=누구), NONCE는 2단계 복호화 키로 풂(공개키 아님), 4단계 입력에 `AUTH_TRAN_NO` 없음(정정), 서명 검증은 6단계 0807 → [SimpleAuth_Login.md §4.3](SimpleAuth_Login.md#43-단계별-한-줄-정리-2026-12-17) 한 줄 정리 추가
- **간편인증 모듈화 착수**: `CONTROL/cx_SimpleEasy` → **`CONTROL/EasyAuthManager`**(폴더·vcxproj·출력 `EasyAuthManager.dll`·`.def` LIBRARY 변경, 소스 파일명은 유지). 이유: 출력 `cx_SimpleAuth.dll`이 MOTP `CX_SimpleAuth`와 이름 충돌
- ATON 라이브러리 `include`/`lib`를 `기획/간편인증/.../01.HTS축약서명라이브러리`에서 `src/ATON_lib/`로 복사(StdAfx.h 경로 그대로 빌드되게)
- **TestDlg 간편인증 테스트 다이얼로그**: 사용자가 버튼(CBtnPanel `IDC_BTN_SIMPLEEASY`)·`CDlg_SimpleEasy`·리소스 `IDD_DLG_SIMPLE` 작성, Claude가 코드 작성 — ini(`SimpleAuthTest.ini`) 읽기/저장, 찾기(DLL 선택 → ROOT 자동), QR 로그인(`LoadLibraryEx` + `ShowQrCode(..., 1, ip, port)`, 결과·qrdata HEX 로그). 빌드·실행 미확인
- 빌드 오류 2건(C2440 `OnMouseHover`, C2593 `trData = (BYTE)key`) 원인과 수정 코드 제시

### 다음 할 일

- EasyAuthManager 빌드 확인 → axis.sln 추가 → TestDlg로 QR 로그인 실측
- AXIS `CertLogin.cpp` DLL 이름 변경

---

## 2026-12-16 (수)

### 한 일

- **HTS 시작 시 조용히 죽는 현상**: 스택은 CertLogin `OnInitDialog` → `CludeUSE` → 위자드 → `CGuard::CertifyCloude` → axCertify 진입. 실패 로그에 `CertifyCloud ENTER` 없음 → SK 함수가 아니라 axCertify 호출 진입 시점. 사용자가 CludeUSE 로그 추가·axCertify 재빌드 후 미재현 → 예전 OCX 빌드 불일치 가능성 높음(간헐성은 미해명)
- **7111 cx_Symbol 이상 그리기**: Inspect로 같은 HWND 확인, 부모 `WS_CLIPCHILDREN`=1, `DrawText` 제거 실험으로 **차트 쪽 종목명 에디트가 덮어 그림** 확정. `WS_CLIPSIBLINGS` 개념 정리

### 다음 할 일

- 7111 차트 에디트 수정 위치 찾기, axCertify 재발 시 판별 데이터 확보

---

## 2026-12-15 (화)

### 한 일

- **US_ENC 수정 코드 확인**(코드 제시만): IB202200 `sendTR`, IB300200 `SendMaxJmcn` PIBOPBXQ, IB315400 SONBQ743/744(`CMapWnd::SendTR` 4번째 인자), IBXXXX01 PIBOFJGO·PIBOSJG2·PIHOFCHG, IBXXXX02 PIBOFJGO·PIBOSJGO·PIHOFCHG
- **간편인증 분석**(공동인증서와 비교): 다른 PC에서 옛 QR 로그인 소스를 찾아 `src/CONTROL/cx_SimpleEasy`로 가져옴(출력 `cx_SimpleAuth.dll` — MOTP와 이름 충돌, AXIS `DF_SIMPLEAUTH` OFF). 중계서버 명세 + 코드로 로그인 1~6단계(0801→폰 2~4단계→0805/0806→0807→`signOnSimpleAuth` `5101`)와 금융거래(0808)를 단계별로 정리
  - 1단계: HTS가 `AtPassRsa` 키쌍 생성 → 공개키 등록 → 간편인증번호 받아 QR 표시. 로그인 원문(NONCE)은 서버가 생성, `"IBKs"`는 더미
  - `AtPassRsa` 키는 ctx 메모리에만 있음(RSA 2048, OpenSSL 1.1.0f), `getPubkey`가 즉시 `CleanUp` → 개인키 소실
  - 폰 서명은 폰 인증서 키로, HTS 공개키는 서명 대상일 뿐. 우리 서버에는 결과 대신 증표(번호 묶음)를 보냄
  - 바이오 "Y" 판정은 클라이언트 판정과 같다는 사용자 지적 → 업체 질문으로
- **결론**: HTS 금융거래 = 모바일OTP(요건 PNG 2021-05, 기존 `CX_SimpleAuth`), 축약서명은 MTS 전용("기 축약서명 화면 대체"), HTS에 축약서명·0808 없음(사용자 판단 일치)
- **기획안 확인**(`기획/간편인증/간편인증/기획/*.JPG`, v0.5): 새 HTS 로그인창 탭 [간편인증(앱 푸시, PC 사용등록 필요) | QR(등록 없음, ≈ cx_SimpleEasy) | 인증서 | ID], 폰 승인 화면에 PC IP 표시. 요건정의서 pptx는 DRM으로 못 읽음
- **방향 합의**: 기획안 보고 → UI 맞춰 개발, 기능 추가라 개발해 두고 꺼 둘 수 있음. 2027 고도화에 간편인증 포함 → 먼저 구현해 두면 유리
- 문서: [SimpleAuth_Login.md](SimpleAuth_Login.md) 작성·갱신(§2.1~2.3, §4.1~4.2, §5.1, §6, §8 결함 A~G·질문, §10 기획안, §11 방향) — Remote Control로 폰에 전달
- Claude Remote Control(`/rc`) 설정해 폰에서 세션 확인
- **향후 아이디어 정리**(SimpleAuth §12): 축약서명 송신 서명 = 출처 증명·`US_CA` 대체(메모리 변조는 못 막음), PC 화이트박스 = 키 탈취 방지(데이터 변조는 ASTx·DataGuard·폰 확인과 겹겹이)

### 다음 할 일

- 서버 담당자에게 간편인증(푸시) 탭 서버 경로와 `5101` 처리 확인 → 결과로 개발 범위 확정
- US_ENC 남은 테스트(IB300200, IB315400, IBXXXX01 PIBOFJGO·PIHOFCHG 등)

---

## 2026-12-13 (일)

### 한 일

- **US_ENC 주말 작업(집)**: 사용자가 소스 수정, Claude가 diff 리뷰·문서화. 확정 목록(ChangeList §9) 기준 수정 완료 — IB0000A3(87), IB0000x2(2898), IB100300(2391·2468·2555·2837·2922·3296), IB110600(735), IB300800(3616·4521·4533·4951), IB310600(676), IB315400(909·1081), IB885200(1607·1927·2010), IBXXXX00(593·621·922), IBXXXX02(520·537·827), CX_INTEREST(1401, pooppoop 제외), Cx_NotifyEx(375·410), ibk_chart(ConfigBar_Pru 470·1581). 빌드·테스트는 12-14 사무실
- **범위 확장 원칙**(사용자): 원장이 아니어도 계좌·비밀번호·개인정보가 실리면 암호화 → PIHOFEE(IB100300, TR 조사 누락분), PIHOFCHG/PIBOFCHG(미체결), pidologm(IB300800 로그, 계좌번호 포함) 추가
- **발견**: IB300800 주문 래퍼가 호출부의 `US_ENC|US_CA`를 무시하고 stat=0(평문·무서명) → A안 `US_ENC` 고정. IB100300·IB885200 pibopswd 및 그 응답 처리(2922/2010)는 호출부가 주석이라 실행 안 되는 코드. IB100300 2519·IB885200 1651은 주석 블록
- **비밀번호 필드 방식 3가지 정리**(ChangeList §2): ① SHA256 원장 epwd + 본문 "HEAD"(맵 `System.EncryptSHA`) ② encPASSx ③ 원문 — ③인 화면이 있음
- AXIS 송신 전수 분류(개인정보 후보 표), Cx_NotifyEx 사용처 없음 확인(map_src 포함), IBK_DRFN은 원래 수정안이 효과 없음(실제 stat은 ViewWrap.cpp:404) — 타사 소스라 제외
- 테스트 매뉴얼 [ChangeList §7.1](US_ENC_ChangeList.md#71-프로젝트별-테스트-매뉴얼-12-13-주말-수정분--사무실-테스트) 작성

### 다음 할 일

- 12-14 사무실: `git pull` → 빌드 → §7.1 순서로 테스트(`US_OOP|US_ENC` 1건 먼저), AXIS는 운영 소스에 확정 2줄, Cx_NotifyEx 사용 여부 확인

---

## 2026-12-11 (금)

### 한 일

- **TR(서비스) 사용 전수 조사** (12-10 시작): 맵 6,744개 + 소스 전체 → TR 760개. [TR_Usage.md](TR_Usage.md)/[TR_Usage.csv](TR_Usage.csv) (TR 기준), [TR_ByProject.md](TR_ByProject.md) (프로젝트 기준: TR·원장·암호화·사용 서비스)
- **암호화 판정** 추가: 맵 `OP_ENC`/스크립트 mode, 소스 `US_ENC`(근처 4줄 + 송신 래퍼 `stat` 추적). 래퍼 누락으로 IB0000A1이 N으로 나오던 문제 수정, 요약 열을 Y/N/N?/? 로 분리
- **원장 판정·서비스(svcd)** 추가: pibopbxq=조회공통, 그 외 TH_LEDGER 14개 TR. `ledger.svcd` 서비스 602개(맵 trxH + 스크립트 `LEDGER.Svcd` + 소스 문자열) → [TR_LedgerSvcd.csv](TR_LedgerSvcd.csv), TR_Usage §8
- 발견: IB202200 `sendTR`이 전부 `US_PASS`(평문) — 직원 비밀번호 실리는 PIBOSJG2/PIBOFJGO도 평문 (CX_INTEREST는 `US_ENC|US_KEY`). IB100300 `pibopswd`, IB100600 주문 `stat = 0` 등
- **주말 작업 문서화**: [US_ENC_Rollout.md](US_ENC_Rollout.md) (배경·수정 패턴·결정 사항·작업 순서·검증·프로젝트 99개 목록) + [US_ENC_Worklist.csv](US_ENC_Worklist.csv). 생성 스크립트를 `tools/tr_usage/`(run.sh + data/)로 저장소에 보관
- **US_ENC 적용 시작(사용자 수정·Claude 리뷰)**: IBXXXX01·IB202200·IB300200 완료(PIBOSJG2 체이서 암호화 확인). 29개 프로젝트 수정안 [US_ENC_ChangeList.md](US_ENC_ChangeList.md) 작성, 사용자가 원장 서비스 기준 18개로 확정(§9, IB100300 pibopswd 추가). IB0000A3 서비스는 `tab\WXREPORT_01~07`의 SVCNAME(7개)

### 다음 할 일

- 주말(집): US_ENC 적용 시작 — 누적 목록 "US_ENC 송신 암호화 전면 적용" 참고
- 월요일: 공동인증서 고도화 남은 테스트(클라우드·TR 서명), CX_WEBEDGE 비교

---

## 2026-12-10 (목)

### 한 일

- **공동인증서 고도화 모듈 도착·분석** (SignKorea 10.0.9.9 + 샘플 BetaNetCloudHTS): RSA 3072 지원으로 구조체 증가(`ExtCertInfo` signature/publicKey 1600, `SD_API_CONTEXT` 키·인증서 3072 → `SD_API_CONTEXT_NEW`, `SIGNEDMSG_INFO_V2`, `CERTKEY_CONTEXT`), `CloudConfig`에 14세 미만 필드 4개, API는 추가만(삭제 없음). axCertify가 `m_contextNew` 멤버 보유 + `CloudConfig` 값전달 → **DLL만 교체 불가, 재빌드 필요**. axis.exe는 `sk_if_` 미사용
- **사용자 작업**: `certify_cloude_log/CaLib` 헤더2·lib2 교체(이전본 `CaLib/back_261210`, 운영 DLL 10.0.6.6 세트 포함) → axCertify.ocx 빌드 OK(수입 DLL `SKComdIF.dll`, 사용 함수 28개 모두 10.0.9.9에 있음) → `D:\util\HTS\IBK_SMART\exe`에 OCX + SK 10개 적용(버전 전부 일치 확인)
- **첫 시도 인증 오류 원인**: 실행폴더 axWizard(개인 빌드 `DF_MD_CERTSIGN`)가 `certsign.dll`(10-12 빌드, 2월 헤더) 경로를 탐 → `[CertSign] SelectInteractive rc=3`. certsign.dll 이름 변경 → axCertify 경로로 **PC 인증서 로그인 정상**(`sk_if_CertSetSelectExt success=1`, `signedLen=1929` = 기존 2048비트와 동일, `caRUN`까지)
- **운영 axCertify.ocx(구 헤더 빌드) + 새 DLL도 로그인 됨**: 넘친 부분이 `m_ca`/`m_nBytes`/`m_pBytes` 앞부분이라 이후 재기록돼 우연히 무사 → 클라우드(`CloudConfig`)·3072 인증서·재선택 시 위험은 남음 → 정식 배포는 재빌드 OCX 필수
- 백업 세트 확인: 2월 헤더·lib는 10.0.6.6 DLL보다 약간 새 버전(lib에만 있는 함수 5개, `AbroadPhone` 포함 → 그래서 1797행 주석으로 추정). 구조체 크기는 10.0.6.6과 일치
- CX_WEBEDGE 사무실/집 차이: 잘 되는 사무실 PC 로그(다른 직원 계정, 메뉴 5960 → IOS00001 도달) 확인. 비교 대상이 달라(메뉴 8414 vs 5960, 계정 다름) 판단 보류. `signkorea library.html`/`127.0.0.1:14098`은 정상 로그에도 나옴 → 실패 신호는 `regular.jsp` 이동뿐

### 다음 할 일

- 12-11: 공동인증 로그인 플로우부터 소스로 다시 이해 → 남은 테스트(클라우드·TR 서명). 누적 목록 "공동인증서 고도화" 참고
- CX_WEBEDGE: 잘 되는 PC에서 같은 계정으로 8414 / 내 인증서로 5960·8414 비교

---

## 2026-12-08 (화)

### 한 일

- **Sourcetree 스태시 사용법 안내**: untracked 포함 전체 스태시는 터미널 `git stash push -u`; 사용자가 스태시 → 적용으로 복원 확인
- **주문 축약서명 위치 확인 (Wizard, 소스 수정 없음)**: [Stream.cpp:1481](../Wizard/Stream.cpp) `OP_CERTIFY` 맵이면 송신 직전 `m_guard->Certify(...)` → [Guard.cpp:4874](../Wizard/Guard.cpp) `CGuard::Certify(char*, int&, CString)`: 자동서명/필수재확인맵(`m_csEmaps`) 판단 → `m_pCSSign`(인증서 미포함 서명) → 원문 뒤에 붙임, 실패 시 벤더 OCX `DI_CA`. [CertifyArchitecture.md §7](CertifyArchitecture.md)은 신규 엔진 경로 미반영
- **업체 플랫폼 설치본 HSolution 정적 분석** (`D:\util\HTS\HSolution`, 현대차증권, itgenv/itglib=아이티젠): 전부 x86, MFC VS2019(mfc140). 화면 `.xms` 3,555개 = ZIP(로컬헤더 시그니처 `PK\3\4`→`AF B4 FC FB`) 안의 UTF-8 XML(MAP_INFO/CONTROL_INFO 약 45종/TRIO_INFO TR 레이아웃/SCRIPT_INFO **JavaScript, V8**). 스크립트 API `TRANMANAGER.RequestData("TR")`(약 8천 회), `Form.*`. 복잡 화면은 `screen\scr*.dll` 102개. 보안: SignKorea(정적 링크)·Yettiesoft 클라우드·ASTx·Xecure 2.0. 지적점: 64bit 불가(3rd party 전부 32bit), 구버전 lib(nsldap 1.1, msvcr90), 리소스 `TODO: <회사 이름>` 35개. 추정(미확인): 2006년부터의 화면 다수가 `let` 사용 → 2025년 JS 일괄 변환 가능성

### 다음 할 일

- 12-09 오전: HSolution 분석 문서화 또는 맵/VBScript 대응표 (누적 목록 "2027 HTS 고도화" 참고). 풀어둔 XML은 스크래치 폴더라 사라졌을 수 있음 → 필요하면 다시 풀기

---

## 2026-12-07 (월)

### 한 일

- **CX_WEBEDGE 집 노트북 확인** (주말, 사용자 보고): 노트북에서 **개발 빌드**로 CX_WEBEDGE 빌드 → **공동인증서·ID 로그인 모두 정상**. 운영 `dev\CX_WEBEDGE.DLL` 교체 테스트(IB980004 `Navigate2 3` 포함)는 아직
- **DataGuard 마무리 (사용자 수정, 코드는 Claude 제시)**
  - 플랫폼 개발자 안내서 [DataGuard_PlatformGuide.md](DataGuard_PlatformGuide.md) 작성 (기준 `Wizard_test`=`Wizard_20240827`)
  - 테스트 앱 `ibks/TEST_DLL/TEST_DLL` (MFC 대화상자, MultiByte): 로드/언로드, ADD/REMOVE/ClearKind/Clear, CHECK(서비스·계좌·아이디·주민 → 가짜 ledger), 직원/고객 콤보. 핸들러마다 Wizard 적용 예시 주석
  - Rules.h: SACMT289에 계좌 `{414, 20, DG_ACCOUNT}` 추가 (390 = 384 + INA 5 + TrxTp 1, IB820850 IOORDER)
  - **v3**: `SetUserType(DG_USER_AUTO/CUSTOMER/STAFF)` (지정값이 숫자ID 자동판정보다 우선, `Clear()`가 AUTO로 복귀), 래퍼 `CheckSend(data,len)`(ledger svcd@12 직접 읽음, `ledger.h` 불필요) — Wizard Stream.cpp도 `CheckSend` 적용
  - **Common(usid) 검사는 Rules.h에 있는 서비스에만** (`FindRule`을 lock 앞으로, 규칙 없는 서비스는 검사 0)
  - 테스트 앱 실측 OK: 본인 PASS / 계좌·아이디·주민 불일치 LOG / 규칙 없음·no-session·fail-open PASS / 직원 지정·고객 지정 전환

---

## 2026-12-04 (금)

### 한 일

- **DataGuard 정부 요청 대응 착수** — 서비스 70~80개로 확대, 검사 항목 계좌·ID·주민번호·전화번호, 기능 확장 고려
- **axsock 이관 검토 → 중단**
  - 요청: 검사를 axWizard 대신 axsock(송신 마지막 단계)에서
  - 소스 확인: Wizard `Stream.cpp` 순서가 `[DG] Check → Xecure(DI_ENC) → Guard::Write → axsock WriteStream`(LZW 압축·송신만) → **axsock은 암호문만 봄**. 로그인 응답도 axsock은 해석 안 하고 `FEV_AXIS`로 올림(Wizard `OnRead`가 `statENC`면 복호화 후 `OnSign`). 계좌 변경(`saveACC`/`setACCB`/`accountDLL`)은 네트워크를 안 거침
  - 1단계(Wizard 기존 코드 제거)·2단계(axsock 로드 include) 진행 중 **플랫폼 개발자 협의로 기존 Wizard 위치 유지, axsock 안 건드림** → `git checkout`으로 원복
- **플랫폼용 래퍼 클래스 `ibks/h/DataGuardClient.h`** (사용자 작성, ASCII, 헤더 전용 → vcxproj 수정 불필요)
  - `CDataGuard`: `Load / Add / AddField / AddTab / Remove / Clear / ClearKind / Check`, DLL 없으면 전부 no-op·`DG_PASS`(호출부 `if (m_dg)` 제거), `getApi(1)` + `DG_HAS(fn)` size 검사로 옛 DLL과도 동작, axlog 없음(로드 결과는 `OutputDebugString`)
  - `h/DataGuardApi.h`에 `DG_PHONE 4` 추가
- **우리 Wizard에 클래스 적용** (사용자 수정, Claude diff 확인): Guard.h include·`CDataGuard m_dg;`, 소멸자 해제 삭제, `Initial()` → `m_dg.Load();`, `Sign()` → `AddField(USERID)`·`AddTab(JUNO, infox, 7)`, 계좌 5곳 한 줄씩, Stream.cpp `if (m_guard->m_dg.Check(...) == DG_BLOCK)`. 인코딩 유지(Guard.h CP949, Guard.cpp UTF-8, Stream.cpp ASCII), **빌드 통과**
- **DataGuard.dll 보강** (사용자 수정, Claude 확인, **DLL 빌드·테스트 전**)
  - 규칙 분리 `DataGuard/Rules.h`(ASCII): `Rule{svc, mode, vector<Field>}`, `Field{off, len, kind, mode, opt}`(필드별 LOG/BLOCK, `DGF_EMPTY_OK`), `g_common`, `g_staffExempt`. 서비스 추가는 이 파일만
  - Guard.cpp(CP949, ledger 주석 블록 보유): kind 미등록이면 `[DG][Skip] reason=no-session`, offset 초과면 `reason=range`로 건너뜀(전 고객 오탐 방지), 계좌 로그 `Mask()` 끝 4자리, `ValidateRules()`(8자·중복·빈 규칙), `DG_GetApi` 로드 로그
  - **직원 예외**: 로그인 ID가 전부 숫자(= CX_Account(운영) `m_staff = IsNumber(m_strUser)`, AccountCtrl.cpp:698)면 `g_staff` → `Check()` 즉시 `DG_PASS`. 플랫폼 수정 없음
  - 형식 통일은 기존 `Normalize()`(영숫자만)로 이미 해결 확인

### 다음 할 일

- 주말 노트북에서 이어감: 12-04 변경분 테스트, 소스 분석 확실히 → 누적 목록 "HTS 송신 보안" 참고

---

## 2026-12-03 (목)

### 한 일

- **공지팝업 룰 분석** (IB820850 → IB0000P0 → IB0000P4, `tab\NOTICEPOPUP.INI`/`NOTICECOOKIE.INI`)
  - P0: `[TYPE] TP`(D=끔) + **TP 섹션의 F2~F4만** 기간 판단 + 쿠키 `EVENT_POPUP FIRST=1`(날짜 바뀌면 리셋) → `IB0000P4 /p1`
  - P4: TP A/B/C = 이미지 1/2/3개 가로 배치(ATYPE/BTYPE/CTYPE의 MI/MS/MT), "오늘 열지 않음"은 공통 쿠키 하나
  - F1/F3/MD는 맵 어디서도 안 읽음 (운영 컴파일 맵도 확인). `CDLG_Notice`(AXIS)는 최선집행 안내라 무관
  - 2개 이상 운영 방침 (사용자 결정): 짧은 기간으로 A·B 같은 F2/F4 + `TP=B` → 짧은 쪽 끝나면 `TP=A` + 남은 공지·기간 입력. 긴 공지를 A에 두면 전환이 편함
- **클라우드 로그인 유도 팝업 (신규, 기존 공동인증 팝업 프로세스는 손대지 않음)**
  - IB820850 `OBJECT20` = `IB9999AE` (숨은 판단 오브젝트, timer 5) → `IB9999AF` 팝업 (사용자 작성)
  - 조건: 직원(`SYSTEM.ConnectBy=1`) 제외, 시세전용(레지스트리 `OnlySise=1`) 제외, 클라우드(`CLOUDELOGIN=1`) 제외. ID 로그인은 표시. 로그인마다 표시
  - 레지스트리 경로 = `HKCU\Software\` + `tab\axis.ini [AXIS] reg` + `\AXIS Workstation V04.00\Workstation\`. axis.ini `[CLOUDELOGIN] USE`는 AXIS에서 주석 처리돼 안 씀
  - 시행착오: `IB820889`는 앞 4자리 `8208`(웹화면) 규칙 때문에 8208이 열림 → 화면번호 IB9999AE/AF로 변경. 팝업 맵은 `MAPTYPE(FIXED)`로 (NORM은 로그인 직후 다른 창에 가려짐)
  - 위치: p1(공지팝업)·p5(중앙) 피함, 기본 p3

### 다음 할 일

- 클라우드 유도 팝업 개발기 테스트 → 기획부 설정파일 결정 후 이어감 (누적 목록 참고)
- 간편인증: 자료를 `D:\src\IBKS\기획\간편인증\간편인증`으로 옮김. FLOW PDF 2종 PNG 캡처 + DRM 엑셀은 txt로 추출(`중계서버.txt`, `IBK 간편인증.txt`, `HTS_테스트시나리오…txt`)
  - 핵심: 로그인은 기존 axlogonc 패킷 + `optn[0]`=5/6(ATON) + ATON LOGIN 7486바이트(0109 verifyLoginTranWithoutPreTran)
  - 남은 것: `개발요건_v0.3.pptx` 캡처 1개 → `기획/간편인증/`만 커밋(비공개 저장소 확인됨, push 여부 확인) → QR 흐름도(`relay_server_kb_*.png`)·axlogonc 경로 분석

## 2026-12-02 (수)

### 한 일

- **HTS 로그인 3방식 소스 정리** → [CertLogin_3Ways.md](CertLogin_3Ways.md) 신규 (ID / PC 인증서 / 클라우드: 서명 대상·DN 쓰임·`m_cpass`·웹 auth 차이)
- **IB980002(8414) 로그인 페이지 원인 결론**: 운영 ID 로그인, 운영 재설치(기존 DLL), 개발기 인증서/ID 로그인 모두 `serviceWrapper → ISR00070 → regular.jsp` 동일 → CX_WEBEDGE는 기획대로 동작, **웹 서버/화면 쪽 확인 필요** (누적 "웹 담당 문의")
- **CX_WEBEDGE `BrowserMode`/`ignoreWMAP` 제거** (사용자 수정, Claude 코드 제시·검증): MAP 등은 항상 LoadService + auth(BROWSER 방식). CEdgeWnd(`m_bCertLogin`/`m_sCert` 응답마다 초기화 포함), CIEWnd `OnMessage` 정리(①~④ + 함수 위 주석)
- `EdgeWnd.cpp:467` `m_strurl.Trim()` 추가(사용자) — 맵 `edurl` LEN(200) 고정길이 공백 원인
- 맵 `map_src`에 `Navigate2 3/5` 쓰는 곳 없음(T8 해당 없음) — 단 **운영 IB980002/IB980004는 `Navigate2 3, u` 사용**(map_src에 최신본 없음)
- `OnEdgeFailed` 검토: `m_pHtml->Navigate2`는 CAxBrowser(IE) URL 이동. 초기화 실패 시 `NavigateAuth`(→`NavigateCore` auth 재생성)/`Navigate`(대기 URL)/`Navigate2`(`evOnDblClk` 후 맵 재호출) 모두 IE 전환됨. 남은 빈틈 = Ready 이후 런타임 크래시
- 운영 반영 검토: 운영 맵 16개 사용 메서드(Navigate/Navigate2/BrowserPopup/Seturl2/GoBack/GoForward) 모두 지원, dispid 1~7 동일, 운영 tab 설정 OK → **맵 수정 없이 DLL만 교체 가능**
- 다른 직원 PC mshtml 접근 위반 조사 시작 (누적 새 절)

### 테스트 결과 (사용자 확인)

| | Edge | IE |
|---|---|---|
| 인증서 로그인 임베드 BrowserMode 1/0 (A/B, C/D) | ✅ POST | ✅ POST |
| ID 로그인 임베드 (T4) | ✅ GET+FDS (auth ~128자) | ✅ `EmbedGet` GET+FDS (len 762) |
| 팝업 인증서 (T3) / 팝업 ID (T5) — 팝업은 항상 IE | – | ✅ `PopupCertPost` / ✅ `PopupUrl` (FDS 없음, CX_WebLink `openhtml`과 동일) |
| 다른 맵 `Navigate` 직접 URL (T7): IB201800, IB212800 탭·리사이즈·닫기 | ✅ | – |

모든 경우 웹 쪽은 serviceWrapper → ISR00070 → `regular.jsp`로 같음 (ID 로그인 Edge는 프레임 `status=9` 한 줄 추가)

### 다음 할 일

- 내일: 직원 PC mshtml 덤프 (누적 "디버거 연결 시 mshtml" 절)
- 주중: 집에서 운영 DLL 교체 테스트 (IB980004 `Navigate2 3` 포함)

## 2026-12-01 (화)

### 한 일

**CX_Account(운영) — 히스토리 실측 완료** — [CX_Account_AccountCombo.md](CX_Account_AccountCombo.md) §8.1/8.2/§10/§12 반영 (Claude 문서 수정)

- X 단건삭제 = 그 화면만 숨김(`m_arrDelectAcc`) → 닫을 때 `PushDeleteAccHistory`가 공용(PP_SYM0)에서 제거해 확정 / 전체삭제 = 즉시 전 화면 / ① 은 다시 읽지 않음 / 고객은 ① 없음

**공통 로그 — 칸 맞춤 확정** (Claude `axlog.h` 수정, 사용자 확인 "훨씬 낫내요") — [LogConvention.md](LogConvention.md) §3/§10

- `[들여쓰기 Func:line]` 최소 40자 후 10단위, `<#seq.step>` 12자 패딩

**CX_WEBEDGE `CIEWnd`(IE 모드) 기능 추가 (사용자 수정, 코드는 Claude 제시) — 빌드·IB980002 실측 OK**

- evOnDblClk을 `OnCreate` 안에서 보내 맵이 못 받던 문제 → `PostMessage(WM_IE_READY)`, Edge READY처럼 **항상** 보냄
- `Navigate2(gubn, 화면번호)` dispid 4(odl 포함) + PMHOWURL TR 송수신 + 인증 헬퍼(GetAuthParam/MakeFinalUrl/GetFSDValue 등, Edge 버전 복사). `CEdgeWnd::CheckCloude`를 public static으로
- 팝업(BROWSERPOPUP.TXT): CX_WebLink `openhtml` 방식 — LoadService+auth GET(ShellExecute), 인증서는 `tab\edge.html`→`edgeRP.html` 자동 POST → OK
- 임베드 BROWSER: CEdgeWnd와 같게 인증서 POST / 비번 GET+FDS(`EmbedGet`) → serviceWrapper 도달 OK
- 임베드 non-BROWSER(BrowserMode=0): CX_WebLink LoadService GET. **인증서 로그인이면 GET 6408자가 IE URL 한도 2083자에서 잘려 serviceWrapper 생략 → 실패** 발견 → 인증서면 BROWSER(POST)로 전환하게 수정, 실측 OK
- `Navigate2(5, url)` 임베드 = MakeFinalUrl+FDS GET (미검증)
- `PopupUrl` URL 전체 출력 로그 제거(인증값 노출)
- 모든 경우 마지막은 `member/login/regular.jsp`(Edge도 동일) → 서버/웹 쪽 원인, 집에서 인증서 테스트 예정

### 다음 할 일 — 먼저 공동인증서 로그인 3방식 소스 설명, 그다음 CIEWnd 전체 테스트

0. **HTS 공동인증서 로그인 3가지 방식** 소스를 짚어가며 설명(로그인 화면 → MainFrm 비번/인증서 비번 저장 → `GetAuthParam` `PW`/`CERT` 판정까지). 사용자 관찰: 인증서 선택 팝업에서 인증서 비번만 넣은 로그인이 `m_bCertLogin=1`, 서명값이 김 / 아이디 로그인은 짧음

준비: `WEBINFO.INI [cx_webEdge] browser=IE`, BROWSERPOPUP 파일 이름(`.TXT` 켬 / `_.TXT` 끔), `ONLYBROWSER.INI BrowserMode`. 맵 IB980002(8414). DebugView 로그 확인.

| # | 설정 | 기대 로그 |
|---|---|---|
| T1 | IE, 팝업 끔, BrowserMode=1, 인증서 | `OnIEReady -> evOnDblClk` → `PMHOWURL` → `type=[BROWSER]` → `-> CERT POST` → IE `serviceWrapper.jsp` |
| T2 | IE, 팝업 끔, BrowserMode=0, 인증서 | `type=[MAP]` → `cert login: GET len over IE limit(2083) -> type=[BROWSER] POST` → `serviceWrapper.jsp` |
| T3 | IE, 팝업 켬, 인증서 | `popup=1` → `PopupCertPost` ret>32 → 외부 브라우저 열림 |
| T4 | IE, 팝업 끔, 비밀번호 로그인 | `mode=[PW]` → `-> GET ... fds len>0` → IE 주소 len이 잘리지 않음(2083 아님) |
| T5 | IE, 팝업 켬, 비밀번호 로그인 | `PopupUrl` → 외부 브라우저에 LoadService+auth |
| T6 | Edge(browser 빈 값), 팝업 끔 | 기존 Edge 경로 회귀: `CEdgeWnd::Navigate2` → `CERT POST` → `Edge POST hr=0` |
| T7 | IE, 다른 맵(IB201800, IB212800 탭 클릭) | evOnDblClk 수신, 화면 크기 변경·닫기 크래시 없음 |
| T8 | IE, `Navigate2 5` 쓰는 맵(있으면) | `-> direct url` → `-> GET` |

끝나면 설정 원복(BrowserMode=1, browser 빈 값, BROWSERPOPUP_.TXT).

---

## 2026-11-30 (월)

### 한 일

**CX_Account(운영) — 공통 로그 적용 + 계좌 콤보 경로 추적 (사용자 수정, 코드는 Claude 제시)** — 정리: [CX_Account_AccountCombo.md](CX_Account_AccountCombo.md)

- `axlog.h`에 `LOG_ACCOUNT` 카테고리 추가 (Claude 수정), `AccountCtrl.h` 모듈 태그 `cxAccount`, `ALOG`·`AccMaskLog`·`SetLogOwner`
- Initialize / IsFirstValidAcc / IsValidAcc(Complete) / QueryGroupList / OnMessage(R) / ParseGroupList / LoadGroupAcc / ShowAccountList / ShowGroupList 로그 → 빌드·실측 OK
- LoadHistoryAcc / SaveHistory / OnDestroy / AddAcc / DeleteAcc 로그 → 소스 반영 확인, **빌드·실측은 내일** (AddAcc 1155 유형 skip 1곳 미적용)
- 실측 결론 (IB101100 AN1A): 고객은 999 그룹 자동 선택(아이디·이름 999, 순서 무관), 없으면 전체 / 직원은 자동선택 없음 + 그룹메뉴. 고객 001-10 미표시는 999 그룹 구성 때문(컨트롤 정상)
- 그룹 원천 = IB0000A2 계좌그룹편집(PIDOSETA `xflg='2'` 저장). 999 이름 변경 시 새 아이디 → 999 소멸 실측
- 버그 수정 2건: `_GetGroup` 인덱스 −1 보정, **그룹메뉴 ESC → "전체" 초기화**(`GROUPMENU_ALL` 9999) — 실측 OK
- 테스트용 `DF_TEST_STAFF`(직원 강제) 추가 — 배포 전 주석 처리 필요

### 다음 할 일

- CX_Account: AddAcc 1155 로그 넣고 빌드 → 열기/히스토리 삭제/전체삭제/닫기 로그 실측, 닫을 때 이중 저장 `len` 비교
- 테스트 끝나면 `DF_TEST_STAFF` 끄기, 999 그룹 원복
- CX_WEBEDGE·고도화 분석 등 기존 누적 항목

---

## 2026-11-27 (금)

### 한 일

**CX_WEBEDGE — 로그 검증**

- IB980002 실측 OK: `#1.R…` 연속, `#1.E1`(GET·POST 직전 `m_seqIssued` 사용자 추가분), frame E 연속
- 들여쓰기 규칙 통일: 들여쓰기 = 호출 깊이, `>>` = 외부 콜백(앞 탭 제거). Frame·READY·IE 콜백도 `ELOG_EV`/`>> IE`로 (사용자 수정)

**공통 로그 체계 — axlog.h 보강 (사용자 요청으로 Claude가 수정)**

- `LOG_MARKET` 카테고리, `axLogCtx::owner`(`[화면:컨트롤]`), 인스턴스 번호 `@n`, `AXLOG_BEGIN` → RAII `axLogBeginScope`(재진입 시 바깥 seq/step/tag 복원)
- `AXLOG_MODULE_TAG`는 DLL당 하나 규칙 정리 ([LogConvention.md](LogConvention.md) §2~§5, §9, §10)

**CX_MarketPicker — 두 번째 적용 모듈 (사용자 수정, 빌드·실측 OK)**

- `MainWnd.h/.cpp`: `MLOG`, `StateStr()`, `SetLogOwner()`, `SetsCode`/`SetsMarket`/`OnLButtonDown`에 입구·`in`/`out`·결정 로그
- 확인: 클릭 → evOnClick → 중첩 `SetsCode` 재진입 번호 복원(`#2.6` → `#3.x` → `#2.7`), 종합화면 IB2000XX 피커 `@1/@2/@7/@8` 구분
- 부하 조사(Wizard `[TR-RTT]` 함께): 시장 변경 클릭은 TR 맵당 1건(정상), **같은 종목 재입력은 피커 전부 unchanged인데 TR 10건 재조회(낭비)**. IB12010A·IB20008C는 skip → 개선은 보류(누적 항목)

### 다음 할 일

- CX_WEBEDGE 재빌드 후 IB2023Y0 최상위 번호 재확인, IB212800 종목 입력·탭 클릭 로그
- (집) IE 전환 공동인증서 POST 테스트
- 고도화 HTS 분석 3장(`_axisH`)부터 재개

---

## 2026-11-26 (목)

### 한 일

**CX_WEBEDGE — 연달아 Navigate 중복 방지** ([CX_WEBEDGE_Navigate.md](CX_WEBEDGE_Navigate.md))

- `IsDupNavigate`(같은 원본 URL 500ms 이내 skip) 추가: `Navigate`(webView/IE 준비 후만), `Navigate_strUrl`, `NavigateCore`(auth 붙이기 전 rawUrl 비교 — auth에 시각이 들어가 최종 URL은 매번 다름)
- `LogUrl`: `cmp_cd`/`menuType`/`cn` 값 표시, `url=` 안의 `%3F` 뒤(FDS) 가림, 끝 `&` 제거
- 테스트 OK: IB2023Y0(이제 `NavigateAuth` 사용) 종목 변경 005930 → `NavigateAuth` 2번 중 2번째 `same url within 31 ms -> skip`, 실제 이동 1번. 수정 전에는 441800 변경 시 2번 이동(+ETF.aspx 리다이렉트 2번) 확인

**공통 로그 체계 — 상관관계 로그** ([LogConvention.md](LogConvention.md) 신설)

- CX_WEBEDGE에서 단계적으로 도입: `<#seq.step>` 요청 번호(입구에서만 `++seq`) → 콜백 `ELOG_EV` `.E<n>`(NavigationId로 요청에 묶음) → 비동기 꼬리표 `T`(OnTimer)·`R`(OnMessage DLL_OUBx, TR 응답)
- `#0.E1` 원인: `NavigateFinalGet`(GET)·공동인증 POST 경로가 `IsDupNavigate`를 안 거쳐 `m_seqIssued` 미설정 → 사용자가 두 곳에 추가(검증은 내일)
- 공통화(사용자 요청으로 Claude가 수정): `ibks/h/axlog.h`에 `LOG_WEB` + `axLogCtx`/`axlogc`/`AXLOG_BEGIN`/`AXLOG_SCOPE`(호출 깊이 들여쓰기)/`AXLOG_TAG` 추가(기존 axlog 무변경). `EdgeWnd.cpp/.h`의 `ELOG`를 `axlogc(m_log, LOG_WEB, …)`로 전환, `AXLOG_SCOPE` 23개 함수 (CP949 유지, diff cpp 67줄·h 10줄, 백업 scratchpad `bak_axlogc`)
- 사용자 빌드·실측 OK (IB2023Y0): `#1.1~#4.1` + `WAIT`(사용자 추가) → `#4.T1~T4`(NavigateCore 깊이 3) → `#4.E1~E3`
- IB212800 운영 배포 테스트: READY 뒤 로그 없음 → 맵이 READY에서 이동 안 하는 구조로 판단(위 누적 항목)

**기타 검토**

- 해외주식 Overnight 메일 검토 → 테스트 시점표·추가 확인 항목 정리(누적 "미국 23시간" 항목)
- 고도화 `D:\src\IBKS\기획\고도화\HTS 분석` 문서 4종 개요 + axis-protocol-master 1~2장(G/W HEADER = `h/axisfm.h` `_fmH`, 처리 = `sock/Stream.cpp` `ParseFrame`/`WriteData`/`ResponseFM`) 대조 → **CX_WEBEDGE 끝난 뒤 3장(AXIS HEADER = `h/axis.h` `_axisH`)부터 재개**

### 다음 할 일

- IB980002 로그로 axlogc 전환 검증 (R 경로·깊이·`#1.E1`)
- IB212800 종목 입력·탭 클릭 로그, 기존 DLL 동작 비교
- (집) IE 전환 상태 공동인증서 로그인 POST 테스트
- IB980002 로그인 페이지 원인(운영 DLL 비교), FnGuide PublicKey 배포 확인

---

## 2026-11-25 (수)

### 한 일

**CX_WEBEDGE — 병합 2~3단계** ([CX_WEBEDGE_Navigate.md](CX_WEBEDGE_Navigate.md) 신규)

- 2-1 `BrowserPopup`(IB610900), 2-2 `Seturl2`(IB212800 탭 변경), 2-3 `BROWSERPOPUP.TXT` 팝업 모드(중복 1개만), 2-4 CIEWnd `GoBack`/`GoForward`/`BrowserPopup`/`Seturl2` — 빌드·테스트 OK
- 3-1 Edge 실패 시 화면 안 IE 전환: 실패 지점 5곳 → `PostMessage(WM_EDGE_FAILED, why)`(번호는 IB771000과 맞춤, 6=DComp), 메시지박스 2개 → 로그, `OnEdgeFailed`(CAxBrowser + 받아 둔 URL + `evOnDblClk`), `[MODE] main` 없어도 Edge 생성 시도(7710 방식), why 5 경로 DPI 복원 순서 수정
- 3-2 IE 경로 연결: `NavigateIE`, `Navigate`/`Seturl2`, `NavigateAuth`/`NavigateCore`, `NavigateFinalGet`, OnMessage 인증서 POST(`CHtmlView::Navigate2` POST), `GoBack`/`GoForward`
- 강제 실패(why 6) 테스트: IB2023Y0 받아 둔 URL, IE GoBack/GoForward, Navigate2 GET(메뉴 8414 → LoadService.jsp) OK. `if (1)` 원복 확인
- Navigate 계열 함수(10여 개)·URL 변수·설정 파일·눈에 띈 점 정리 문서 작성

- Navigate 계열 전 경로 로그 추가(사용자 적용, `Output_DebugString` FormatV 버전 + `LogUrl` 파라미터 값 가림, 88곳 인자 개수 점검 OK). IE 쪽 `CAxBrowser` `OnBeforeNavigate2`/`OnNavigateComplete2`/`OnDocumentComplete`/`OnNavigateError`, Edge `add_NavigationCompleted`/`add_FrameNavigationStarting` 로그 추가
- 로그 추적 결과: IB2023Y0(Navigate x5 → READY → 타이머 1회 이동), IB980002(Navigate2 8414 → PMHOWURL MAP → BrowserMode=1 → GetURL → MakeFinalUrl → FDS → GET) Edge·IE 강제 실패 모두 정상 동작
- 발견: `m_bCertLogin`은 `GetAuthParam`이 정하며 `GetURL` 경로에서도 불림(문서 관찰 2번 정정). LoadService.jsp는 frameset이고 IB980002는 Edge·IE 모두 `regular.jsp` 로그인 페이지로 넘어감(브라우저 문제 아님), Edge `status=9`는 그 전환 때 끊긴 ISR00070 프레임

**axis.exe** — 캡션바 끌기 중 화면 닫힘 크래시 덤프 분석·수정 (누적 목록 참고)

### 다음 할 일

- **연달아 Navigate 중복 방지 B안(`IsDupNavigate`) 적용·테스트** — 내일 바로
- `LogUrl` FDS 가리기, IB980002 로그인 페이지 원인(운영 DLL 비교)
- (집) IE 전환 상태 공동인증서 로그인 POST 테스트
- FnGuide 테스트 맵 개발자에게 요청

---

## 2026-11-24 (화)

### 한 일

**CX_WEBEDGE — 소스 이원화 정리** (11-23 CX_EDGEWnd 방어 로직 작업에 이어서)

- 원인 확인: `CONTROL/CX_EDGEWnd`와 `CONTROL/CX_WebView`가 둘 다 `CX_WEBEDGE.dll`을 같은 경로로 출력. 운영·UAT 배포본은 `CX_WebView.pdb`가 박혀 있어 **CX_WebView 소스로 빌드된 것** → 어제 작업은 배포본과 다른 소스였음
- 맵별 의존 확인: `Navigate2`·생성 후 `evOnDblClk`(IB201800, IB980002)는 CX_WebView에만, `BrowserPopup`(IB498973, IB610900)·`Seturl2`(IB212800)는 CX_EDGEWnd에만 → 병합 필요. 전 개발자가 익숙한 **CX_WebView를 기준**으로 결정
- 오프라인 빌드: `packages`에 없던 WebView2 x86·cpprest x86 바이너리를 `AXIS\packages`(같은 버전)에서 복사, `NuGet.Config` 추가, include 경로 `$(SolutionDir)` → `$(ProjectDir)` (배포 DLL은 cpprest DLL을 import하지 않음)
- 프로젝트·폴더 이름 변경: `CX_WebView.*` → `CX_WEBEDGE.*`(git mv), 폴더 `CONTROL/CX_WEBEDGE`, axis.sln 321행. 빌드 확인
- 전 개발자 수정본 반영(`EdgeWnd.cpp/.h`, odl id 5): FnGuide `NavigateAuth`(RSA-OAEP, 기한 12-30), `Navigate2` 구분 3/5, OnMessage 버퍼·NULL 방어, `URLEncode` 부호 버그, `CheckCloude` 레지스트리 방식
- 크래시 지점 수정: `Navigate`/`Navigate_strUrl`의 `char[256]`+`strcpy_s` → `ToWide()`, `GoBack`/`GoForward` NULL 검사, 생성 전 Navigate 재시도(최대 10회) — 화면 정상 확인
- 2-1 `BrowserPopup`(dispid 6) 코드 반영 (h/cpp/odl 번호 일치 확인, 빌드·테스트는 내일)
- 라이브러리 버전 점검: CX_EDGEWnd는 헤더 2151.40 + x86 바이너리 3595.46 혼재, 배포 로더는 운영 dev 1.0.622.22 / exe 1.0.1587.40

**기타**

- 공동인증서 원리 정리: NPKI 폴더 이름은 무관(SDK가 `signCert.der` 내용의 DN으로 찾음, `queryDn` → `sign()`), 서버가 준 DN 기준
- `flag=0x30`(ENX+CAX) 로그 해석: 인증서·암호화 없이 로그인된 회차(OCX 시세전용 `norm='1'` 가능성)
- OCX `axlogon_mid` 오프셋이 Wizard `CertifyId`(ID 로그인 24/34)와 일치함 확인, `loginERR` 사유 메시지 추가 확인

### 다음 할 일

- CX_WEBEDGE 2-1 빌드·테스트 → 2-2 `Seturl2`부터 이어서 (누적 목록 참고)
- 남은 `Guard.cpp.utf8.tmp2` 임시 파일 정리

---

## 2026-11-19 (목)

### 한 일

**VBScript 지원 중단 대응** ([VBScriptDeprecation.md](VBScriptDeprecation.md) 신규)

- MS 일정 정리: Win11 24H2부터 FOD(기본 활성) → 2027년 무렵 기본 비활성 → 제거(미정). 설정 경로 `시스템 > 선택적 기능 > VBSCRIPT`, `DISM /Online /Add-Capability /CapabilityName:VBSCRIPT~~~~`
- 엔진 생성 실패 실측(ProgID를 `VBScript1`로 바꿔 재현): 수정 전에는 첫 스크립트 맵에서 HTS 크래시(`AddObject`의 `m_as` NULL) → `scriptEngine.cpp` NULL 방어 4곳 추가 후 크래시 없음, 화면은 열리고 스크립트 조회만 안 됨
- 화면(CScreen)마다 엔진을 새로 만드는 구조라 실패 메시지박스가 화면마다 뜨고 프로세스가 느려짐 → 메시지박스 제거로 해소
- AxisAgent: 시작 시 VBScript 검사 스레드(`CLSIDFromProgID` + `CoCreateInstance`, 경로는 Release 전에 읽음) + 꺼져 있으면 Sysnative DISM runas. `VB체크등록` 버튼으로 수동 검사(중복 실행 방지 플래그). 이 PC(Win10)에서 `사용 가능 path=…SysWOW64\vbscript.dll` 확인
- 직접 로드 대안(`LoadLibrary` → `DllGetClassObject`) 검토: 가능하나 라이선스·패치·오탐 문제로 비상용 보류

**127 로드 오류 진단 + 모듈 종속 검사 도구**

- 원인: 새로 빌드한 axWizard.ocx 옆에 운영 axisvbs.dll(CEngineWrapper 없음)을 둬서 정적 import 누락(127) → COM이 레지스트리 CLSID 경로의 운영 위자드를 대신 띄움
- `tools/peimp.py` 작성(같은 폴더 DLL의 export와 import 비교), [WinDbg.md](WinDbg.md) 8장에 사용법 기록
- 같은 기능을 AxisAgent `모듈종속` 버튼으로 C++ 이식(`LoadLibraryEx(AS_IMAGE_RESOURCE)`, Python 불필요) — 동작 확인
- AxisAgent resource.h ID 중복(DEPEND/DEPEND2/VBCHECK, `_APS_NEXT_CONTROL_VALUE`) 정리

**astxManager.dll — ASTx 모듈화** ([명세서](../astxManager/astxManager/astxManager_construction.txt))

- `ibks/astxManager` 일반 Win32 DLL(MFC 미사용, MultiByte) 생성·Release 빌드: export 14개, StSdkEx.dll ordinal 11개가 axis.exe와 동일
- axis.exe 쪽 `AstxClient` 클래스(AXIS/AstxClient.h/.cpp, 플랫폼 중립·SDK 헤더 불필요) + MainFrm 멤버 `m_astx`. 없으면 기존 코드로 fallback
- MainFrm 연결 1~5단계 적용·로그 확인: 로드 / init·uninit / PB·FW / AK / 설치확인·IsASTxRunning
  - 종료 순서가 `AK stop → Stop(PB·FW·PCSCAN) → Uninit`으로 바뀜(기존은 SDK 종료 뒤 AK 해제)
  - IsASTxRunning(강제 종료 조건)은 DLL 초기화 후에만 DLL 사용 → 로그인 직후·30초 타이머 모두 `on[0]` 유지

**기타**

- 직원/고객 ID 숫자 필터 위치 확인: `AXIS/Dtconnect.cpp:715`, `CertLogin.cpp:822` (`IsNumber(m_user)`; MainFrm 232 pibostaf는 호출부 주석으로 죽은 코드)

### 다음 할 일

- astxManager 6~8단계(fallback·콜백 이관), installASTx 실측
- VBScript: `VBScript1` 테스트 코드 제거, Win11 실측
- 누적 "HTS 송신 보안" 배포 전 항목

---

## 2026-11-18 (수)

### 한 일

**DataGuard — `SessionClearKind` 검증 완료**

- 실제 화면에서 `accountDLL` 경로를 타는 곳이 없어(IB0000A1 `적용`은 응답 전에 화면 닫힘) 테스트 PC에서만 `IB0000A1 OnOK`의 `CloseDll()`을 임시 주석 처리해 강제 실행
- `[DG] session clear kind=1 count=2` → 계좌(kind 1)만 지우고 USERID·JUNO 2건 유지 확인. 이후 SACMT289 `Kind=3 chk res=1` 유지
- IB170900도 `SACMT289`를 보내며 offset 390이 주민번호(`vlen=15 chk res=1`) → 같은 규칙으로 커버됨
- 계좌 재등록은 IB0000A1 데이터 형식 불일치로 이 경로에서 원래 동작하지 않음(누적 "잠복 결함" 참고). 로그인 경로의 재등록(1984)은 11-16에 검증됨

**발견 (누적 할 일에 기록)**

- 잠복 결함: `accountDLL` 형식 불일치 → 경로가 열리면 Wizard 계좌 목록 0건
- IB0000A1 비밀번호 평문 `OutputDebugString`, CX_DATATRANS 고정 계좌·비밀번호

### 다음 할 일

- (완료) IB0000A1 `CloseDll()` 원복·재빌드. 비밀번호 평문 `OutputDebugString`(1347~1348)도 주석 처리 → IB0000A1 배포 시 반영
- 미국 23시간: 시간대별 확인 → 인포맥스 회신, 업무부서에 야간 주문 여부 확인
- 누적 "HTS 송신 보안": 운영 전 로그 정리 범위에 IB0000A1·CX_DATATRANS 추가 검토

---

## 2026-11-17 (화)

### 한 일

**DataGuard.dll — 4-3 · 4-4 · BLOCK 검증** (`DataGuard/DataGuard/Guard.cpp` CP949, `Wizard/Stream.cpp`, `Wizard/Guard.cpp/.h`, `h/DataGuardApi.h`, 사용자 적용)

- 4-3 `Check()` 연결: Stream.cpp `TH_LEDGER` 송신에서 `m_dg->Check(lg->svcd, …, DG_SEND)` → `[DG] result`. `DG_BLOCK`이면 `m_sndL -= L_axisH`로 그 화면 송신만 빼고 `SetGuide("Data verification failed.")`
- SACMT289 규칙 `{ "SACMT289", DG_LOG, 1, {{390,24,DG_JUNO}} }`: 처음 `n=2`(+AcntNo 414)는 AcntNo가 비어 있어 `dg=1` 오탐 → `n=1`. 주민번호는 실제 `vlen=15`로 들어옴(문제 없음)
- SAMFQ014 테스트 규칙(fil2 228 계좌)은 IB820899가 fil2를 비워 보내 오탐 → 삭제
- 검증: 정상 `own=1 dg=0` / 송신 직전 메모리 변조 `own=0 dg=1` / 규칙을 `DG_BLOCK`·off 392로 바꿔 `dg=2 BLOCK` + 송신 차단, 다른 화면 정상 → 규칙 원복 확인
- 4-4: Wizard inline 검사(`ACCCHK`/`protSvcd`/`DF_ACCCHK_BLOCK`)와 `AccHash*`·`m_accHash`·`m_accSalt`, Wizard의 bcrypt 링크 제거 → DLL만 남김, 빌드·동작 확인
- `[DG][Check]` 로그 안전화: `data=[%s]`(평문 + 길이 초과 읽기) 제거, 값은 계좌 종류만 출력(나머지 `-`). 사용자 확인용 전체 덤프는 `#ifdef DG_SHAPE_LOG`로 묶고 평소에는 꺼둠(`#define DG_SHAPE_LOG1`)

**DataGuard — 사용자 ID 검사 추가 (`DG_USERID`, `DG_VERSION 2`)**

- 로그인 데이터 검토: 로그인 응답 `sign`(h12589)이 login.dll을 거쳐 ledger `usid`(offset 23, 16B)에 들어감(libLogin.cpp:32, ledgerx.cpp:558) → 모든 원장 송신 같은 위치라 서비스 공통 검사로 적합
- DLL: 서비스 규칙과 별도로 `g_common[] = {{23,16,DG_USERID}}`, `g_commonMode = DG_LOG`. 송신마다 돌기 때문에 **불일치일 때만** `[DG][Common]` 로그. 세션에 그 종류가 없으면(로그인 전) 건너뜀(`HasKind`). 결과는 가장 강한 mode
- **svcd 공백이면 공통 검사 제외**: IB200088(주식실시간체결, `TRXCODE("pihoSchg")`, `HEADER(LEDGER)`이지만 svcd·usid 공백)이 `vlen=0` 오탐 → 정보계 TR로 보고 제외. svcd가 있는데 usid가 빈 경우는 계속 불일치로 잡음
- Wizard signON: juno 다음에 `signR->sign` → `SessionAdd(DG_USERID)`
- `SessionClearKind(kind)`를 `DG_API` 끝에 추가: 계좌 목록 재수신(`AddRegistry(…, cbonly=false)`, Guard.cpp 6040)이 `SessionClear()`로 주민번호·ID까지 지우던 문제 → `SessionClearKind(DG_ACCOUNT)`로 계좌만 교체
- 검증: `[DG] load OK … ver=2 size=28`(함수 포인터 5개 포함 크기) / 계정계 송신(SAMFQ014·SFCAT006·SACMQ528·SONAQ135·SDPAQ066·SONAQ201) 전부 통과 / IB200088 제외 확인 / usid 변조 → `[DG][Common] TR=SONAQ135 … kind=2 vlen=6 own=0 mode=1` 탐지

**발견: `CClient::sendInterGroup` 하드코딩 송신** (`Wizard/Client.cpp` CP949, −90줄, 사용자 삭제)

- 그리드 오른쪽 클릭 메뉴(`AS_PORTFOLIO`, Client.cpp:2248)를 만들 때마다 `if (1)` 블록이 다른 사용자 ID(`rhk62`)·고정 계좌·`SACMT238`·고정 비밀번호를 담은 ledger를 `ServiceEx("pidomyst", …)`로 보내고 있었음. 원래 동작은 `else`의 관심그룹("MY") 조회. 주석 `[2023/01/17] [kjs]`, git은 `ffd9e2e4`(2026-02-17, 트리 최초 등록)부터 존재
- 운영 `C:\IBKS\IBK투자증권 HTS\exe\axWizard.ocx`(2026-06-05, 667,600B)에는 해당 문자열 없음(ASCII·UTF-16 모두) → **운영 고객 영향 없음**. 개발 빌드에만 있었음
- `if (1)` ~ `else` 삭제 후 빌드 ocx에서 `rhk62`·계좌·`SACMT238` 0건, `pidomyst` 1건 확인. `ServiceEx` 경로라 DataGuard로는 못 잡는 송신이었음

### 다음 할 일

- 계좌 재조회 후 주민번호 유지 확인(`session clear kind=1`, SACMT289 `own=1`)
- 누적 "HTS 송신 보안": 운영 전 로그 정리, ocx+DLL 동시 배포 준비, `sendInterGroup` 이력·계정 확인
- 누적 "IB771000": 브릿지 서버 작업 → 테스트 → 동시 배포

---

## 2026-11-16 (월)

### 한 일

**DataGuard.dll — 3단계 ~ 4-2단계** (`ibks/DataGuard/DataGuard/Guard.cpp`, `Wizard/Guard.cpp/.h`, 사용자 적용)

- 3단계 `Guard.cpp`(DLL): 규칙 테이블 `Field{off,len,kind}`/`Rule{svc,mode,n,f[4]}`(`n`=사용 필드 수), 세션 저장소(salt SHA-256, 해시 앞 8자리·개수만 로그), `Check`, `DG_GetApi`. 빌드 25,600B x86, export `DG_GetApi` 하나 확인 → `D:\util\HTS\IBK_SMART\exe` 배포
- 4-1 Wizard 로드: `CGuard::Initial`에서 exe 폴더 전체 경로로 `LoadLibrary` → `DG_GetApi(DG_VERSION)`, 실패 시 **fail-open**(`m_dg == NULL`이면 검사 전부 생략, 사용자 결정 — 테스트 기간 충분히). 소멸자에서 `FreeLibrary`
  - 경로 버그 2회: `else dgPath = "DataGuard.dll"` / `else dgPath += …` 때문에 폴더 경로로 로드 → err=126 → `else` 제거로 해결. 이 과정에서 fail-open 경로(로드 실패해도 HTS 정상)도 확인됨
  - HTS 실행 중에는 ocx가 교체되지 않아 옛 버전이 돌던 것도 원인 중 하나 → HTS 종료 후 복사
- 4-2 세션 전달: `AccHashAdd/Remove`, `m_accHash.RemoveAll()` 2곳에 `SessionAdd/Remove/Clear` → 로그 `[DG] session clear` 1회 + `add count=1..38`이 `[ACCHASH]` 38건과 짝으로 나옴
- 사고: VS가 CP949 `Guard.h`를 UTF-8로 저장해 한글 주석 11줄 깨짐 → git checkout + iconv 절차로 복구(+3줄, 한글 정상). CP949 파일은 VS에서 "한국어(949)"로 저장할 것
- 발견: Stream.cpp `//#ifdef DF_ACCCHK_BLOCK`가 주석 처리돼 inline 차단이 항상 동작 → IB820899 오차단 (누적 할 일)

**SACMT289(IB820850) 본문 분석 — 첫 타깃 서비스**

- 맵 IOORDER 기준 입력 블록 258B: INA(5) TrxTp(1) **Rmnno(24, `LOGIN.Juno`=주민번호)** AcntNo(20, 스크립트에서 값 안 넣음) Pwd(8) INB(200). ledger 384 + 258 = 642 = 로그 `[Xecure] nBytesIn=642`로 offset 검증
- 민감 데이터는 계좌가 아니라 주민번호(data offset 390) → 세션 종류 `DG_JUNO` 추가안. 주민번호는 login.dll과 같은 출처인 `_signR::infox` 탭 7번 필드(덤프로 13자리 확인)
- 4-3(`Check()` 연결) + SACMT289 규칙 코드 제시 — 적용·검증은 다음

**평문 송수신 보고서 대응**

- 보고서의 "IB820850 평문"은 IB820850이 로그인 직후 자동으로 보내는 서브맵 **IB820899(`SAMFQ014`, OPTIONS에 ENCODE 없음)** 로 추정 → `OPTIONS(ENCODE|CR2TAB)`로 수정, 통과 확인(사용자). `SAMDT002` 맵도 OP_ENC 추가 후 통과
- 클라이언트 암호화 판단은 서비스 성격이 아니라 맵 `OPTIONS(ENCODE)`/호출 시 `US_ENC` 플래그 하나뿐. 같은 조회(Q) 서비스도 맵마다 ENCODE 유무가 다름 = 누락
- **조회전용 로그인은 전부 평문**: 로그인 응답 덤프 비교 — flag 조회전용 `0x30`(ENX+CAX) vs 일반 `0x09`(ENC+CA), termN 끝자리 1/2, menu HTS010/HTS001, 나머지 동일. 디버거의 `m_term` "0"/"9"는 `unsigned char`라 문자 `'0'`(48)과 `'\t'`(9)였음
- `m_term` 세팅 경로: `msgK_SIGN`/`SIGNx` → `CWizardCtrl::OnSign`(853, `[OnSign-response]` 로그에 flag) → `CGuard::Sign`(Guard.cpp:1853) → 플래그 보정 후 WizardCtrl.cpp:906 → 키 교환 판단 1010

**IB771000 — Edge 실패 시 IE 폴백** (`BrowserWindowEdge.cpp` CP949, `.h`, `MapDlg.cpp/.h` CP949, +79/−13)

- 원인: `m_bUsingEdgeBrowser`는 런타임 설치 여부(`GetAvailableCoreWebView2BrowserVersionString`, axis.ini `[EDGE]` 하루 1회)만 보고, 실제 생성 실패 시 흰 화면으로 멈춤. IE 컨트롤 `m_pBrowser`는 Edge 사용 시에도 숨겨진 채 항상 생성돼 있음
- 이전 메모 정정: `IsProgramInstalled`가 한글 표시명을 비교한다는 건 오기(레지스트리 열거는 주석, 한글은 ini 키 이름일 뿐)
- `BrowserWindowEdge::NotifyFail(why)` → 부모에 `WM_EDGE_FAILED`(WM_USER+0x771) Post. why 1 env 생성 실패(`!m_bEnvCreating`이면 대기 없이 즉시) / 2 env 5초(100ms×50) 미완료 / 3 컨트롤러 생성 실패(**E_ABORT 제외**) / 4 WebView 획득 실패 / 5 컨트롤러 요청 실패. `IsWindow(m_hWnd)` 가드
- `CMapDlg::OnEdgeFailed`: 한 번만 전환, Edge 위치를 IE에 복사, Edge 숨김, `m_bUsingEdgeBrowser = FALSE`, 현재 기사 `Navigate2`. 창 생성 실패는 `AfxMessageBox` 제거하고 바로 IE
- 검증: why=1(env 콜백 `result`를 디버거로 E_FAIL) → IE / why=3 → IE, 화면 다시 열면 Edge 정상 / 열자마자 닫기 3회 `hr=0x80004004` 후 NotifyFail 없음(첫 적용 때 why=3 오판 재현 → E_ABORT 조건 추가로 해결) / 정상 경로 회귀·IE 상태 기사 클릭·인쇄·리사이즈 정상
- 관찰: IB771000 화면을 모두 닫으면 DLL이 내려가 정적 env도 초기화 → 다음 열 때 env 새로 생성(실패한 PC도 다음에 다시 Edge 시도)

### 다음 할 일

- 누적 "HTS 송신 보안": 4-3 + SACMT289 소스 적용까지 완료(저녁) → 배포본 갱신 확인 → 로그인·IB820850·IB820899 로그 검증, 조회전용 ENX 정책 서버팀 확인
- 누적 "IB771000": 브릿지 서버 작업 → 테스트 → newstab + MapDlg/BrowserWindowEdge 동시 배포

---

## 2026-11-12 (목)

### 한 일

**계좌 변조 검증 — 프로토타입 완료** (`Wizard/Guard.cpp/.h`, `Stream.cpp` — 키워드 `ACCHASH`, `ACCCHK`)

- `m_account`(계좌→비밀번호·계좌명), `m_accno`(계좌 순서 목록) 역할 확인. 로그인 응답 `AddRegistry` `regK_ACCNO`에서 채워짐
- 해시 목록 `m_accHash` 추가: 영숫자만 남겨 정규화 + 프로세스별 16바이트 salt(`BCryptGenRandom`) + SHA-256. 추가(`AddRegistry` ACCNO·`SetAccounts`)/삭제/전체삭제 지점에 연결 → 로그인 로그 `[ACCHASH] add` 38건 = `ACCNO count=38` 확인. 계좌는 11자리라 fil2 12바이트 칸에 들어감
- `CGuard::AccHashCheck` + `[LEDGERCHK]` 블록에서 fil2 228~239(`lg->fil2 + 37`) 대조 → IB170900(`SAMFQ014`) 테스트: 타인값 `own=0`, 본인 계좌 `own=1`
- 로그 인자 순서 오류(tr/acc 뒤바뀜) 수정
- 보호 svcd 목록 + 차단 코드 제시(`own=0` 또는 보호 서비스인데 필러 비어 있으면 BLOCK, `m_sndL -= L_axisH` 롤백 + `SetGuide`) → 차단 후 다른 조회 정상 확인
- `m_sndL -= L_axisH` 의미: MakeStream이 axisH(+24)를 먼저 확정하고 본문 길이는 성공 시 마지막에 더하므로, 중단 시 axisH만 빼면 이 화면이 버퍼에서 빠짐(여러 화면 동시 송신 시 다음 프레임 위치 보호)

**axisH 문의 정리**

- `msgK_CTRL`: 맵 안 컨트롤 TR 송수신(송신 Guard.cpp:3691, 수신 Stream.cpp:231 → 해당 FM_CONTROL `WriteData`). MakeStream을 안 거쳐서 `[ACCCHK]` 대상 아님
- `msgK_MAPX`: 클라이언트→서버 전용, 화면 닫힘/맵 변경 시 해당 key들의 실시간 등록 해제(Guard `xAlert`, Dll `xAlert`, Dde `OnExit`). 수신 처리 없음
- `statAUX`(0x80): 수신 시 axisH와 본문 사이에 `auxH`(cursor 8 + type 1 + datL 1) + 안내 메시지가 있음. type `'1'` GUIDE 폼, `'2'` 시스템, `'3'` 경고창, `'4'` 확인창
- `ACTF`: 클라이언트 axisH에 해당 필드 없음(서버 쪽 명칭으로 추정, 출처 확인 필요)

**DataGuard.dll 모듈 설계·착수**

- 방향(사용자 결정): 별도 DLL `DataGuard`, 세션 검증 데이터를 계좌에 한정하지 않고 종류별로 Wizard→DLL 전달, 장기적으로는 ledger 필러가 아니라 **서비스별 본문 I/O 구조의 민감 필드를 DLL이 직접 판정**(맵 수정 불필요, "필러만 두고 본문 변경" 한계 해소). DLL 함수는 서비스명 + 데이터 포인터만 받음
- 인터페이스: export는 `DG_GetApi(version)` 하나 → `DG_API` 함수 테이블(size/version, append-only). `SessionClear/Add/Remove(kind,value)`, `Check(svc, data, len, dir)` → `DG_PASS/LOG/BLOCK`. 규칙 테이블은 DLL 내장(offset은 ledger 포함 data 시작 기준 → 현재 fil2 228 테스트를 규칙 한 줄로 재현), 차단 여부는 규칙 `mode`가 결정
- 프로젝트: 처음 자동화 포함으로 생성 → 자동화 빼고 MFC 일반 DLL로 재생성, Release|Win32 MultiByte·`DATAGUARD_EXPORTS`, 빌드 확인. 공용 헤더는 프로젝트 `DataGuard.h`와 이름 충돌 피해 `h/DataGuardApi.h`
- `Guard.cpp` 코드는 제시까지 (내일 추가)

### 다음 할 일

- 누적 할 일 "HTS 송신 보안 → DataGuard 3단계"부터: `Guard.cpp` 추가 → 빌드 → export 확인 → Wizard 연결

---

## 2026-11-11 (수)

### 한 일

**송신 암호화 여부 로그** (`Wizard/Stream.cpp`, `Guard.cpp` — 검색 키워드 `SENDENC`)

- 송신 경로 4곳에 요청 플래그와 실제 결과 기록: 맵 `[0-MakeStream-enc]`(`OP_ENC`), Service `[SVC-send]`, DLL 화면 `[DLL-send]`(신규, `CGuard::Write`), 맵 내 컨트롤 `[CTRL-send]` (`US_ENC`)
- 관계 정리: `US_ENC`/`OP_ENC`=요청, `statENC`=결과. 결과 = 요청 && !`flagENX`(서버 로그인 응답의 암호화 금지) && !`NOENC.TXT` && Xecure 성공
- 첫 로그에서 전부 `enc=0` → exe 폴더(`D:\util\HTS\IBK_SMART\exe`)의 `NOENC.TXT` 때문 → 이름 변경 후 `req=1`이면 모두 `enc=1` 확인
- 평문 송신 TR(`req=0`): DLL `pibfenca` `GOOPPOOP` `PIBOTICK` `pibfstup` `pibo2018` `pidouini` `PIDOMYST`, 맵 `pmho1001` `pihoscpw` `pibotrrt` `pidogood` `pibo1711` `pihswbbs` `pibo7700` `pibo2018`, 그리고 `piboPBxQ`는 IB820899만 평문(IB8208A0/50/75/88은 암호화)

**와이어샤크 패킷 분석**

- 프레임 = fmH(12) + [axisH(24) + 본문]. axisH는 TR 세션(`ssM=01`)에만 있고 시세(`ssM=08`)는 실시간 레코드가 바로 옴
- 압축(`fmH.stat & 0x02`)은 종류별 규칙이 아니라 프레임별: 클라이언트 송신은 "압축해서 줄면 압축", 시세도 압축/비압축 혼재 → 서버 기준은 미확인
- 처리 순서 확인: 본문 암호화 → axisH 포함 통째 압축 → fmH. 그래서 압축 프레임은 TR 코드도 안 보임, 암호화된 송신은 대부분 비압축
- LZW(9→13비트, LSB, 사전 257부터) 디코더로 압축 송신 패킷을 풀어 axisH `stat=0x00`(평문) 확인. 스크립트는 세션 scratchpad `lzw.py`
- 서버 IP는 211.255.204.38 / .70 두 대 확인

**메모리 변조(타인 개인정보 조회) 대응 논의**

- 원리: 같은 사용자 권한이면 프로세스 메모리 읽기/쓰기 가능(치트엔진과 동일). 암호화(Xecure/HTTPS)는 회선만 보호, 암호화 전 평문 변조는 못 막음
- 근본 대책은 서버의 세션 기준 소유 검증이지만 단기간 어려워 **클라이언트 한정**으로 진행하기로 함
- `[LEDGERCHK]` 로그 추가 (`Stream.cpp` 1495, 인증서 처리 후·Xecure 직전): svcd/usid/pbid/term/brno/odrf/fil1/fil2 (epwd·본문은 기록 안 함)
- `SAMDT002`의 정체 = ledger `svcd`(서비스코드, 맵 TxHead). IB820899 `SAMDT002`, IB170900 `SAMFQ014` 모두 `odrf=1`(주문)인데 평문 송신
- `pbid`/`term`은 첫 송신엔 공백, 응답 ledger가 화면 ledger를 덮어써서 이후 송신에 서버 값이 그대로 실려 감 → 클라이언트가 바꿀 수 있는 값
- 맵 스크립트 `SCREEN.SetLedger pos,len,val` / `GetLedger(pos,len)`로 fil2 접근 가능 확인 (송신까지 전달)
- fil2(191~239) 서버 처리: 191 그대로, **192~195 화면번호(svcN)로 덮어씀**, 196~199 그대로, **200~207 공백화**, 208~209 그대로, **210~227 공백화**, **228~239(12바이트) 그대로**
- 설계 방향: 로그인 계좌 해시 목록(Wizard) + 보호 화면은 fil2 228~239에 본문과 같은 계좌를 **평문**으로 넣음 + `Xecure` 직전에 해시 목록과 대조. 화면 값 변조(치트엔진 "전부 바꾸기")는 차단, "필러만 빼고 본문 변경"·후킹(검사 후 변조)은 못 막음(한계로 수용)
- 발견: `NOENC.TXT` 우회가 운영 빌드에도 살아 있음 (누적 할 일 최우선)

### 다음 할 일

- 위 [다음 할 일 (누적)](#다음-할-일-누적)의 "HTS 송신 보안" — 로그인 계좌 목록 수신 위치 파악부터

---

## 2026-11-10 (화)

### 한 일

**IB771000 — 하단 Edge(WebView2) 뷰어 방어 로직** (`BrowserWindowEdge.cpp` CP949 +149/−35, `.h`, `MapDlg.cpp`)

모든 수정은 `[edge]` 로그로 재현하고 다시 확인함. 진단 로그는 남겨 둠.

- **컨트롤러 중복 생성(②) 수정**: `m_bCreating` 플래그. 생성 중에 `Init`이 다시 들어오면 URI만 바꿔 두고, 생성이 끝나면 그 URI로 이동. 완료 콜백·요청 실패 시 해제 → 화면 열 때 create 1회 확인
- **렌더러 종료(kind=1) 자동 복구**: `RESULT_CODE_KILLED` 화면 대신 `Reload` (3회 제한, 탐색 성공 시 횟수 초기화) → 다시 그려지는 것 확인
- **브라우저 프로세스 종료(kind=0) 자동 재생성**: 까만 화면 원인. controller/webview/env를 비우고 `InitInstance` → `InitWebView`. env 미준비면 100ms 타이머로 재시도(최대 50회). 정적 `m_bEnvCreating`으로 env 중복 생성 방지 → 화면 1개·2개, 여러 차례 종료 모두 복구 확인
- **응답 없음(kind=2)**: MessageBox 대신 `Reload`
- **MessageBox 3곳을 로그로 대체**: kind=2, 런타임 없음(`ERROR_FILE_NOT_FOUND`), `CheckFailure`
- **잠재 null 참조 크래시 제거**
  - 완료 콜백에서 `get_CoreWebView2`가 실패하면 controller를 비우고 빠져나감
  - `Settings`를 `wil::com_ptr`로 바꿈 (참조 누수 해소)
  - DevTools receiver 2곳에 null 체크
- **[인쇄]/[인쇄 미리보기]가 Edge에서 동작하지 않던 문제**: IE 경로만 있었음. `ShowPrintUI`(ICoreWebView2_16, 없으면 `window.print()`)를 추가해 인쇄창이 뜨는 것까지 확인. Edge 인쇄에는 기존 IE의 사용자 머리글/바닥글이 없음
- **확인만 함 (문제 없음)**
  - 열자마자 닫기: `E_ABORT` 완료 콜백이 dtor보다 먼저 옴. dtor 이후 콜백 없음
  - 화면 하나 닫고 다시 열기: env 재사용
  - 연속 클릭: 서버 TR을 한 번 거치므로 탐색이 겹치지 않음
  - 폰트 콤보 동작

### 다음 할 일

- 위 [다음 할 일 (누적)](#다음-할-일-누적)의 IB771000 두 묶음 (Edge 회귀 확인 → 브릿지 서버 작업 → 동시 배포)

---

## 2026-11-09 (월)

### 한 일

**IB771000 종합시황 — 브릿지경제 추가** (`MapDlg.cpp` CP949, +19/−10)

- `tab\newstab`: `COUNT=17`, `[NEWS_17]`(브릿지경제, GUBN=18 가정), `[BULRU_17]`(뉴스웨이와 같은 8분류) 추가 → UI 확인
- `VERSION` 4→5, 이력 로딩 조건 `atoi(version) >= 2` (기존엔 4 누락 → v4 사용자 이력 무시, 매번 전체 체크되던 버그 함께 해소)
- 버전 4 이하 사용자는 브릿지경제 자동 체크
- 뉴스웨이 미조회 버그 수정: 서버는 마스크 비트로 조회 범위를 정하는데 "전체"/"언론사별" 마스크에 idx16 비트가 빠져 있었음 → 수정 후 조회 확인
- 브릿지 idx17 비트까지 반영: 전체/카테고리 `11111101111111111100`(3878/3923/4033/4043/4194), 언론사별 `10111101111111111100`(3963). 4194의 "전체" 판단 비교값은 카테고리 루트 마스크와 일치해야 함
- 서버에 아직 없는 idx17 비트를 보내도 문제없음 확인 (서버는 뉴스웨이까지만 읽고 나머지 비트는 무시)

**IB771000 — 하단 Edge(WebView2) 뷰어 점검**

- `BrowserWindowEdge` 콜백 구조 점검: 방어 로직은 파일 미존재 시 `TM_HTMLFILE` 2초 1회 재시도뿐
- 의심 지점 4개 도출: ① env 미준비 시 조용히 skip ② 컨트롤러 생성 중 재진입 → 중복 생성 ③ 탐색 실패 무처리 ④ ProcessFailed 복구 코드 주석 처리
- `[edge]` 진단 로그 9곳 추가 (BrowserWindowEdge.cpp ①~⑦, MapDlg.cpp TM_HTMLFILE else / selectTab IsWindowVisible else), CP949·diff 검증
- 첫 로그로 **②번 재현 확인**: 화면 열기 `Init(about:blank)` 생성 완료 전에 `selectTab`의 첫 기사 `Init` → `create controller request` 2회, 두 번째 완료 시 `old≠0`으로 덮어씀

### 다음 할 일

- 위 [다음 할 일 (누적)](#다음-할-일-누적)의 IB771000 항목 (서버 작업 → 조회·버전 이행 테스트 → 동시 배포)

---

## 2026-11-06 (목)

### 한 일

**AxisAgent** — 상세: [AxisAgent.md](AxisAgent.md) 과제 목록 A-4~A-30, 변경 이력

- A-5 로그 스레드 안전: 대기열 + `PostMessage`(`m_bLogPosted`), UI 스레드에서만 리스트 갱신, 중지 해제 시 다시 표시
- A-7 크래시 덤프 분석: 예외 순간 컨텍스트로 StackWalk → `CMainWnd::OnCreate`부터 `initShared`까지 소스 줄 단위로 풀림
- 덤프-화면 대조(A-25): HTS `SetLastMaps`에서 `[MAP] open/close/change | now=[…]` 전송, 덤프 ini에 `MAPS=`
- 덤프 ini에 `TRIGGER=`(사유, MAIN/CPU, 카운트) (A-26)
- 덤프 정책(A-27): CpuSpike는 30초 연속일 때만, `cpudump`(기본 1), 첫 `[MAP]` 후 60초는 CpuSpike·Hung 덤프 안 함, NoResponse는 항상
- `[M5]` 로그에 `MAIN/CPU/cnt=n/30`, 연속이 끊기면 `정상 복귀`
- `dump_analysis_YYYYMMDD.ini` 날짜별 + 7일 삭제 (A-28)
- UI(A-29): SymPath 상단 이동, 리스트 더블클릭 상세보기(RichEdit), 버튼 리사이즈 등록, SymPath 직접 입력 저장
- A-4, A-11은 코드상 이미 해소된 것 확인
- 덤프 해석 사례: IB201100 열기 직후 4초 CPU 부하, 시작 시 화면 복원 부하(`NtGdiSaveDC` ← `CfmBase` 생성자의 `setFontSize` GDI 호출)
- 관찰(A-30): form DLL `CfmBase::getDC()`의 `while (dc == nullptr)` 무한 루프 위험

**기타**

- 저장소 `.gitignore`에 `*.dmp`/`*.DMP` 추가
- IB771000 브릿지경제 추가 사전 분석: 트리는 `tab\newstab`으로 동적 생성, 기존 사용자 자동 체크에는 코드 수정 필요 (위 "다음 할 일" 참고)

### 다음 할 일

- 위 [다음 할 일 (누적)](#다음-할-일-누적) 참고
