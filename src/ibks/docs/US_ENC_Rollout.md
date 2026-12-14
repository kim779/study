---
project: ibks
category: plan
status: 진행중
updated: 2026-12-13
---

# US_ENC 송신 암호화 전면 적용 — 네이티브 소스 작업 계획

## 목차

- [0. 집에서 시작하는 법 (Claude 세션 인계)](#0-집에서-시작하는-법-claude-세션-인계)
- [1. 목표와 범위](#1-목표와-범위)
- [2. 암호화가 실제로 일어나는 곳 (Wizard)](#2-암호화가-실제로-일어나는-곳-wizard)
  - [2.1 stat 플래그별 의미](#21-stat-플래그별-의미-2026-12-11-소스-확인)
  - [2.2 encPASSx — 비밀번호 필드 암호화](#22-encpassx--비밀번호-필드-암호화-us_enc와-별개)
- [3. 현재 현황](#3-현재-현황)
- [4. 수정 패턴](#4-수정-패턴)
- [5. 시작 전에 정할 것 / 주의할 것](#5-시작-전에-정할-것--주의할-것)
- [6. 작업 순서](#6-작업-순서)
  - [6.1 사용자 지정 작업 순서](#61-사용자-지정-작업-순서-2026-12-11)
- [7. 검증 방법](#7-검증-방법)
- [8. 프로젝트별 작업 목록](#8-프로젝트별-작업-목록)
- [9. 진행 기록](#9-진행-기록)
- [10. 서비스별 적용 현황](#10-서비스별-적용-현황)
- [관련 문서·도구](#관련-문서도구)

---

## 0. 집에서 시작하는 법 (Claude 세션 인계)

> 이 절은 집 PC의 Claude Code 세션이 이 문서만 읽고 바로 이어가기 위한 것이다.

**12-11 퇴근 시점 상태 (먼저 읽을 것)**

- **작업 기준표 = [US_ENC_ChangeList.md §9](US_ENC_ChangeList.md#9-확정-대상-목록-사용자-추림-2026-12-11)** (사용자 확정, 18개 프로젝트). 범위는 원장(pibopbxq) 서비스 + 잔고조회(PIBOSJGO/SJG2/FJGO) + IB100300 `pibopswd`. 아래 §6.1(29개)·§8(99개)은 배경 자료.
- 줄 단위 before/after 코드는 ChangeList §4. §9 표의 "수정할 줄"에 있는 줄만 고친다(§4에 있어도 §9에 없는 줄은 이번 범위 아님).
- 완료(테스트만 남음): IBXXXX01, IB202200, IB300200. 남은 수정 15개.
- 진행 방식: **사용자가 직접 소스를 고치고, Claude는 확인(check-my-edit)·문서 갱신만** 해 왔다. 시작할 때 이 방식 그대로인지 한 번 묻는다.
- 한 프로젝트 끝날 때마다: 리뷰 → 사용자 체이서 확인 → §9 진행 기록 한 줄 + ChangeList §1·§9 상태 갱신 → 커밋·푸시(문서만; 사용자 소스 변경은 커밋하지 않는다).
- 결정 대기: ChangeList §9.1 (IB885200 `pibopswd`, IB300800 주문 `pibofodr`).
- `IB300200.vcxproj` 변경(WindowsTargetPlatformVersion)은 자동 변경분이라 커밋하지 말 것.

1. `git pull` 후 이 문서 전체를 읽는다. 함께 볼 것: [TR_ByProject.md](TR_ByProject.md)(프로젝트별 TR·암호화 판정), [US_ENC_Worklist.csv](US_ENC_Worklist.csv)(§8 표의 원본, 엑셀용).
2. **인코딩 규칙 (필수)**: `.cpp/.h/.rc`는 CP949다. Edit/Write로 직접 고치지 말 것. `iconv -f CP949 -t UTF-8 f > f.utf8.tmp` → tmp 수정 → `iconv -f UTF-8 -t CP949 f.utf8.tmp > f` → tmp 삭제 → `git diff --stat -- f`로 변경 줄 수 확인 (수백 줄이면 즉시 `git checkout -- f`). 저장소 루트 `CLAUDE.md` 참고.
3. **코드 주석은 영어만** (한글 주석은 빌드 오류 사례 있음).
4. 진행 방식은 사용자 지시에 따른다. 회사에서는 "수정안 코드만 제시, 사용자가 직접 수정"이 기본이었다. 집 작업 시작 시 "직접 고칠지, 코드만 보여줄지"를 먼저 물어본다.
5. 판정 데이터를 다시 만들려면: `sh D:/src/IBKS/src/tools/tr_usage/run.sh` (소스만 재스캔, 맵 데이터는 `data/`에 저장된 것 재사용. 수십 초). 한 프로젝트 고친 뒤 다시 돌리면 §8 표(`tools/tr_usage/data/worklist.md`)와 TR_ByProject.md가 갱신된다.
6. 한 프로젝트 끝날 때마다 §9 진행 기록에 한 줄 추가하고 커밋한다.

## 1. 목표와 범위

- **목표**: 네이티브(C++) 화면·컨트롤이 서버로 보내는 TR에 `US_ENC`를 붙여, Wizard가 송신 데이터를 암호화(`statENC`)해서 보내게 한다. 비밀번호·계좌·주문 데이터가 평문으로 나가는 경로를 없애는 보안 강화.
- **대상**: `D:\src\IBKS\src` 아래 C++ 프로젝트 — `APPL/*`(DLL 화면), `CONTROL/*`(CX 컨트롤), `DLL/*`·`AXIS`(플랫폼, 해당 시). §8 목록 99개 프로젝트.
- **제외**: `src_7_11/`, 경로에 `복사본`·`_back`·`Wizard_20240827`. 맵(map_src) 화면은 이번 범위 아님(맵은 `OP_ENC` 옵션으로 별도 관리).
- **P3(나중/결정 필요)**: `python`, `tools`, `HTS_OpenAPI(운영)`, `TestDLL` 류 — §5 참고.

## 2. 암호화가 실제로 일어나는 곳 (Wizard)

화면은 `_userTH` 헤더의 `stat` 비트로 "암호화해 달라"고 **요청만** 한다. 실제 암호화는 Wizard(`ibks/Wizard/Guard.cpp`)가 한다.

```cpp
// ibks/h/axisfire.h
struct _userTH { char trc[8]; char key; char stat; };
#define US_ENC   0x01   // encrypt request
#define US_OOP   0x02   // OOP (auxsOOP)
#define US_PASS  0x04   // no wait cursor/panel (PostAxis waitPAN skipped)
#define US_CA    0x08   // certify (sign) - order
#define US_KEY   0x10   // userTH + DATAs[0] -> user TRx key
#define US_XRTM  0x80   // no RTM
```

| 송신 경로 | Guard.cpp 위치 (2026-12-11) | 조건 | 로그 |
|---|---|---|---|
| DLL 화면 `invokeTRx` → `CGuard::Write` | 3136 | `!IsNoEncMode() && !(m_term & flagENX) && stat & US_ENC` | `[SENDENC][DLL-send]` |
| 스크립트 `Service` | 3287 | `mode & US_ENC` | `[SENDENC][SVC-send]` |
| `UploadFile` / `DownloadFile` | 3450 / 3522 | `mode & US_ENC` | — |
| CX 컨트롤 `Invoke` | 3639 | `stat & US_ENC` | `[SENDENC][CTRL-send]` |

- 조건 통과 시: `GetFdsValue`(FDS 정보 첨부, `auxsFDS`) → `Xecure(DI_ENC)` → `axisH->stat |= statENC`. 실패하면 `AE_CSECURE` 안내 후 **송신 안 함**.
- `flagENX`(0x10, `ibks/h/axis.h:228`)는 로그인 응답 `signR->flag`로 서버가 내려줌 → 1이면 요청해도 평문.
- `NOENC.TXT`가 실행 폴더에 있으면 개발용으로 암호화 생략(`IsNoEncMode`). `DF_NOENC` 정의 시 컴파일 단계에서 생략(현재 `DF_NOENC1`이라 꺼져 있음).
- **`US_PASS`는 "평문"이 아니라 "대기 표시 안 함"이다.** 기존 `stat = US_PASS`를 `US_ENC`로 바꾸면 대기 커서가 생기는 부작용 → **`US_ENC | US_PASS`**로 OR 해야 동작이 그대로다. `US_OOP`, `US_KEY`, `US_CA`도 마찬가지로 유지하고 `US_ENC`만 OR.

### 2.1 stat 플래그별 의미 (2026-12-11 소스 확인)

| 플래그 | 역할 | DLL 화면 (`invokeTRx` → `Write`) | CX 컨트롤 (`Invoke`) |
|---|---|---|---|
| `US_ENC` | 본문 전체 암호화 요청 | 사용 | 사용 |
| `US_PASS` | 대기 알림(`waitPAN` true) 안 보냄. **평문이란 뜻 아님**, 응답은 정상 도착 | 사용 | 사용 |
| `US_KEY` | 컨트롤 이름 첫 바이트를 컨트롤 내부 응답 키로 사용 | **무시됨** | 그 컨트롤이 쓰면 필요 |
| `US_OOP` / `US_CA` / `US_XRTM` | OOP / 서명(주문) / 실시간 제외 | 사용 | 사용 |

- **응답 라우팅은 플래그가 아니라 key로 한다**: 송신 때 `axisH->winK`=화면 키, `axisH->unit`=`_userTH.key`(sendTR의 key 인자). 송신 성공 시 `OnUnit(key)`로 `m_keys`에 등록([Dll.cpp:68](../Wizard/Dll.cpp)), 응답 시 `m_keys.RemoveKey(axisH->unit)` 후 화면에 전달([Dll.cpp:557](../Wizard/Dll.cpp)), 남은 키가 없으면 `waitPAN` false. `US_PASS`여도 이 흐름은 같다.
- `US_KEY`는 Invoke 경로([Guard.cpp:3598](../Wizard/Guard.cpp))에서만 해석: 이름 첫 글자를 떼어 `GetKey(userth->key, pos, index)`로 컨트롤별 키를 만든다. CX_INTEREST가 `US_ENC|US_KEY`인 이유. APPL DLL에 새로 넣을 필요 없음.
- 결론: **기존 stat에 `US_ENC`만 OR**. `US_PASS`/`US_KEY`/`US_OOP` 등 기존 비트는 그대로 둔다.

### 2.2 encPASSx — 비밀번호 필드 암호화 (US_ENC와 별개)

```cpp
passX.Format("%s\t%s", sPswd, sAccn.Left(8));   // "password<TAB>account8"
passX = (char*)m_pParent->SendMessage(WM_USER, MAKEWPARAM(encPASSx, modeACN), (LPARAM)(LPCTSTR)passX);
```
- `encPASSx`(0x31, `h/axisfire.h`) → [Dll.cpp:291](../Wizard/Dll.cpp)이 탭 앞=원문, 뒤=키로 나눠 `CGuard::Secure(src, key, mode)` → `tab\axis.ini` `[SECURE] file=`의 DLL(운영: `dev/dt_crypt.dll`)의 `axEncrypt(src, key, mode)`. 결과는 원래 길이까지 공백 채움.
- `modeACN`(0) = 계좌번호 키, `modeUID`(1) = 사용자 ID 키.
- 설정이 없거나 DLL 로드 실패면 **원문 그대로 반환**(오류 없음).

| | encPASSx | US_ENC |
|---|---|---|
| 대상 | 비밀번호 한 칸 | 송신 본문 전체 (계좌·수량 등) |
| 주체 | 화면이 TR 만들기 전에 요청 | Wizard가 송신 직전 자동 |
| 방식 | `dt_crypt.dll` `axEncrypt`, 키=계좌 | `Xecure(DI_ENC)` 보안 세션, `statENC` |
| 목적 | 서버 비밀번호 검증 형식 | 전송 구간 보호 |

## 3. 현재 현황

정적 분석 결과(2026-12-11, [TR_ByProject.md](TR_ByProject.md) 기준). TR 위치 단위:

| 판정 | 건수 | 뜻 |
|---|---|---|
| Y | 189 | 이미 `US_ENC` |
| N | 292 | 프로젝트에 `US_ENC`가 아예 없거나 래퍼가 `US_PASS`/`NULL` 등으로 고정 |
| N? | 55 | `#define` TR인데 사용처에 `US_ENC` 근거 없음 (기본 인자 0으로 나가는 경우가 대부분) |
| ? | 213 | 판정 불가(stat을 인자로 받는 래퍼, 변수 TR) → 소스 확인 |

미적용 TR이 하나라도 있는 프로젝트 99개: **P1 27 / P2 65 / P3 7** (§8).

대표 사례:
- **IB202200[멀티쓰레딩]**: `MainWnd.cpp:1275` `sendTR`이 모든 TR을 `uTH->stat = US_PASS`로 보냄 → 직원 계좌 비밀번호가 실리는 `PIBOSJG2`/`PIBOFJGO`(treewnd.cpp 4245/4287)까지 평문. 같은 기능의 `CX_INTEREST(운영)`은 `US_ENC|US_KEY`로 보냄.
- **IB100300 주식클릭주문**: `CTool::SendTR(..., int iStat = NULL)` 기본 인자 → 주문(`TN_JUMUN`)과 미체결만 `US_ENC`, 비밀번호 확인 `TN_CHECKPSWD "pibopswd"`(MapWnd.cpp:2837)와 원장조회 `TN_MAXJMCT "pibopbxq"`는 평문.
- **IB100600 주식복수종목주문**: `MapWnd.cpp:674` `user.stat = 0` → 주문 `PIBOSODR`까지 평문.

## 4. 수정 패턴

**A. 래퍼가 상수로 고정** (`stat = US_PASS` / `0` / `NULL`)
```cpp
// before
uTH->stat = US_PASS;
// after
uTH->stat = US_ENC | US_PASS;
```

**B. 래퍼가 인자를 받고 기본값이 0** (`SendTR(code, data, key, int iStat = NULL)`)
- B-1(권장): 호출부에서 개별 지정 — 의도가 보이고 영향 범위가 좁다.
```cpp
m_pTool->SendTR(TN_CHECKPSWD, (char*)&mid, L_pmid, TK_CHECKPSWD, US_ENC);
```
- B-2: 래퍼 안에서 일괄 OR — 빠르지만 시세/종목조회 TR까지 전부 암호화됨(§5 결정 사항).
```cpp
puserTH->stat = iStat | US_ENC;
```

**C. 직접 `_userTH`를 채워 `invokeTRx`** — A와 동일하게 `stat`에 `US_ENC` OR.

**D. CX 컨트롤** — 컨트롤이 Wizard `Invoke`로 보내는 경로도 같은 `stat` 비트를 본다. 처리 방법은 A~C와 동일.

공통: 기존 비트(`US_OOP`, `US_KEY`, `US_CA`, `US_PASS`, `US_XRTM`)는 지우지 말고 **OR만** 한다.

## 5. 시작 전에 정할 것 / 주의할 것

**사용자 결정 필요 (작업 시작 시 확인):**
1. **범위**: 모든 TR에 붙일지, 민감 TR(비밀번호·계좌·원장·주문·잔고)만 우선할지. 시세/종목 조회(`pooppoop`, `PIBO1003` 등)까지 암호화하면 서버·클라이언트 부하가 늘어난다.
2. **방식**: §4 B-1(호출부 개별) vs B-2(래퍼 일괄).
3. **P3 프로젝트**: `HTS_OpenAPI(운영)`(고객 배포 OCX — 배포 일정 별도), `python`, `TestDLL`, `tools` 포함 여부.
4. **날짜 붙은 사본**(예: `CX_Account(운영) - 20240530`), `IMaxContainer_`, `ibk_chart_dll_20220831` 등 빌드 대상 아닌 사본은 건너뛸지 — 프로젝트별로 `.sln`/`axis.sln` 참조 여부 확인.

**확인할 것:**
- **서버 수용 여부**: 지금까지 평문으로만 오던 TR이 `statENC`로 와도 서버가 복호화하는지. 원장·주문 계열은 이미 암호화 TR이 많아 문제 없을 가능성이 높지만, `pooppoop`·`pidomyst`·`bo221199`·`pnewsrch` 같은 정보계 TR은 **한 개씩 먼저 테스트**(응답 정상 여부)한 뒤 넓힌다.
- **암호화 실패 시 송신 중단**: `Xecure` 실패면 TR이 아예 안 나간다. 보안모듈(Xecure/securesession) 세션이 없는 상황(로그인 전, 일부 팝업)에서 보내는 TR은 영향 확인.
- **FDS**: `US_ENC` TR은 `GetFdsValue`로 FDS 정보가 붙는다. 송신 버퍼는 `+2048`이라 크기 문제는 없지만 FDS 대상 TR 목록과의 관계는 확인.
- **실시간 등록/해제, 파일 전송**은 TR 송신과 경로가 다르다 — `alertR.stat` 등 실시간 구조체의 `stat`은 건드리지 않는다.
- 플랫폼(Wizard) 코드는 바꾸지 않는다. DLL 경계 vtable 변경 없음.

## 6. 작업 순서

1. **0단계 — 테스트 기반**: 개발 빌드에서 `NOENC.TXT` 없는지 확인, 로그에 `[SENDENC]`가 찍히는지 확인(`axlog` LOG_DATA).
2. **1단계 — 민감 TR (P1, 27개)**: 원장 TR 또는 비밀번호 TR이 평문인 프로젝트. 첫 번째로 **IB202200** (`sendTR` → TR별 분기 또는 `US_ENC|US_PASS`), 다음 IB100300(`pibopswd`, `pibopbxq`), IB100600(주문 평문).
3. **2단계 — 정보계 TR 서버 수용 테스트**: 대표 TR 3~5개만 `US_ENC`로 보내 응답 확인 → 결과를 §9에 기록.
4. **3단계 — 나머지 (P2, 65개)**: 2단계 결과에 따라 일괄 적용.
5. **4단계 — P3**: 사용자 결정에 따라.
6. 매 프로젝트: 수정 → 빌드 → 화면 실행 → 로그 확인 → `run.sh` 재실행 → §9 기록 → 커밋.

### 6.1 사용자 지정 작업 순서 (2026-12-11)

원장 서비스(svcd)를 쓰는 프로젝트 기준. 위 단계보다 이 순서를 우선한다. 시세 조회(`pooppoop`)는 암호화하지 않는다(IBXXXX01에서 사용자 결정).

| # | 프로젝트 | 상태 |
|---|---|---|
| 1 | APPL/IB0000A3 - 인쇄 | ✅ (12-14 체이서 확인) |
| 2 | APPL/IB0000x2 - DDE엑셀시세연동 | ✅ (12-14 체이서 확인) |
| 3 | APPL/IB100300 - 주식클릭주문(운영) | 🔧 (12-14 pibopbxq ✅, PIHOFEE 확인 전) |
| 4 | APPL/IB110600 - 주식실시간매매현황 | ✅ (12-14 직원 모드로 확인) |
| 5 | APPL/IB202200[멀티쓰레딩] | 🔧 (12-14 그룹 조회·저장·장운영시간 OK, 뉴스·메모 남음) |
| 6 | APPL/IB300200 - 선물옵션클릭주문(운영) | 🔧 (12-11 수정, 테스트 전) |
| 7 | APPL/IB300600(운영) | ☐ |
| 8 | APPL/IB300700 - 선물옵션복수계좌클릭주문(운영) | ☐ |
| 9 | APPL/IB300800+-+선물옵션스탑로스 | 🔧 (12-14 piboPBxQ·pidologm ✅, pibofodr 주문 확인 전 — 파생 잔고 없음) |
| 10 | APPL/IB300900-(상품선물클릭주문)(운영) | ☐ |
| 11 | APPL/IB301000 - 주식선물클릭주문(운영) | ☐ |
| 12 | APPL/IB310600 - 선물실시간매매현황 | ✅ (12-14 직원 모드로 확인) |
| 13 | APPL/IB315400 - 상품선물옵션복수계좌설정 | ✅ (12-14 체이서 확인) |
| 14 | APPL/IB650001 - 복수계좌그룹편집 | ☐ |
| 15 | APPL/IB871000 - 복수계좌체결내역 | ☐ |
| 16 | APPL/IB885200 - 주식클릭주문 | 🔧 (12-13 수정, 테스트 전) |
| 17 | APPL/IBXXXX00-선옵잔고(운영) | ✅ (12-14 PIBOFJGO·PIHOFCHG 테스트 OK, PIBOSJGO는 같은 함수라 함께 확인) |
| 18 | APPL/IBXXXX01-운영 | 🔧 (PIBOSJG2 ✅) |
| 19 | APPL/IBXXXX02 | ➖ (수정만, 테스트 생략 — HTS 미호출(AXIS 호출부 주석), Open API는 IBXXXX02 잔고조회 미사용 방향 (12-14)) |
| 20 | AXIS | ➖ (운영 소스 반영(12-14, 사용자). DF_CDDUSE가 개발·운영 모두 주석이라 호출 안 됨 → 테스트 생략) |
| 21 | CONTROL/CX_Account(운영) | ☐ |
| 22 | CONTROL/CX_INTEREST(운영) | 🔧 (12-13 수정, 테스트 전) |
| 23 | CONTROL/CX_OrderCfg | ☐ |
| 24 | CONTROL/Cx_NotifyEx | ➖ (수정만, 테스트 생략 — 미사용 확인(12-14): CONTROL.INI 등록·dev 배포는 돼 있으나 map_src·배포 map 사용 0건(CX_Notify는 211개), 소스 참조는 IB200300 common/cx_notify.cpp뿐인데 프로젝트 미포함·호출 없음) |
| 25 | CONTROL/IMaxContainer | ☐ |
| 26 | CONTROL/ibk_chart_dll_20220831 | 🔧 (12-13 수정, 테스트 전) |
| 27 | HTS_OpenAPI(운영)/IBKSConnector | ☐ |
| 28 | HTS_OpenAPI(운영)/IBKSConnector_test | ☐ |
| 29 | IBK_DRFN/ProjSrc | ✖ 제외 (타사 소스) |

## 7. 검증 방법

### 7.1 준비
- 수정한 DLL을 개발 빌드(Release|Win32)로 만들어 HTS 실행 폴더의 `dev\` 같은 위치에 교체한다. 교체 전 원본 DLL은 백업.
- 실행 폴더에 `NOENC.TXT`가 **없는지** 확인 (있으면 Wizard가 암호화를 건너뛴다).
- **DebugView**(관리자 권한, Capture Win32 + Global) 실행 → Filter Include에 `SENDENC;LEDGER-DLLSEND` 입력. Wizard의 `axlog`는 DebugView로 나간다([LogConvention.md](LogConvention.md)).

### 7.2 수정 전 기준 로그 (가능하면)
- 원본 DLL로 같은 동작을 한 번 해서 `req(US_ENC)=0 enc(statENC)=0`가 찍히는 것을 캡처해 둔다 → 수정 후와 비교.

### 7.3 수정 후 확인 (TR마다)
1. 그 TR을 보내는 화면 동작을 한다 (예: 잔고 화면에서 계좌 선택 → 조회).
2. DebugView에서 해당 TR 줄을 찾는다.
   ```
   [LEDGER-DLLSEND] trc=PIBOSJG2 map=IBXXXX01 svcd=........ strm=[...]
   [SENDENC][DLL-send] map=IBXXXX01 tr=PIBOSJG2 winK=.. unit=.. req(US_ENC)=1 enc(statENC)=1 enx=0
   ```
3. 판정:

| 로그 | 뜻 | 조치 |
|---|---|---|
| `req=1 enc=1 enx=0` | **성공** — 요청했고 실제 암호화됨 | 화면 결과 확인으로 |
| `req=0` | 수정이 반영 안 됨 | DLL 교체 위치/빌드 확인, 다른 송신 경로(다른 sendTR 호출) 확인 |
| `req=1 enc=0 enx=1` | 서버가 이 사용자에 암호화 금지(`flagENX`) | 정상 동작. 다른 계정으로 재확인 |
| `req=1 enc=0 enx=0` | `NOENC.TXT` 있음 또는 `DF_NOENC` 빌드 | 개발 설정 확인 |
| 로그 없음 + `AE_CSECURE` 안내 | 암호화 실패로 **송신 중단** | 보안 세션 상태 확인, 즉시 원복 |
| CX 컨트롤이면 `[SENDENC][CTRL-send]` | 경로만 다름, 판정 동일 | |

4. **화면 결과**: 조회 값이 수정 전과 같은지(잔고 수량·금액, 연속조회), 오류 메시지 없는지.
5. **대기 표시**: 원래 `US_PASS`였던 TR은 `US_ENC|US_PASS`로 바꿨는지 — 대기 커서/패널이 새로 뜨면 `US_PASS` 누락.
6. **비밀번호 오류 경로**: 일부러 틀린 비밀번호로 한 번 조회해 서버 오류 메시지가 정상으로 오는지 (복호화 실패와 구분).
7. **직원/고객 각각**: 직원은 비밀번호 입력, 고객은 `9999` 등 경로가 다를 수 있어 둘 다 확인.

### 7.3-b AxisChaser로 확인 (DebugView 대신)
- AxisChaser의 `[Send Data N Bytes]` 줄에서 해당 TR을 본다. 앞부분(`axisH`: 메시지 종류, TR 코드, 길이)은 평문으로 보이고 **그 뒤 본문이 깨진 문자열이면 암호화된 것**이다. 계좌번호·종목코드 같은 숫자가 그대로 읽히면 평문.
- 예 (2026-12-11, IBXXXX01 PIBOSJG2): `……XXXXPIBOSJG200480A…` 뒤로 본문 전체가 깨져 보임 → 암호화 확인.
- 수정 전 DLL로 한 번 찍어 두면 평문과 암호문 차이가 바로 보인다.

### 7.4 기록
- §9 진행 기록에 한 줄: 날짜, 프로젝트, TR(서비스), 파일:줄, 빌드, 로그 결과(`req/enc/enx`), 화면 확인.
- §10 서비스별 적용 현황에서 해당 칸을 `✅`로.
- `sh tools/tr_usage/run.sh` 재실행 → [TR_ByProject.md](TR_ByProject.md)에서 그 TR이 `Y`로 바뀌는지.

## 8. 프로젝트별 작업 목록

`tools/tr_usage/worklist.py`가 생성(원본 [US_ENC_Worklist.csv](US_ENC_Worklist.csv)). TR 뒤 `[N]/[N?]/[?]`는 현재 판정. "stat 지정 위치"는 `US_ENC` 없이 `stat`을 정하는 코드 줄(자동 검색, 실시간 구조체 제외) — 없으면 래퍼 인자·기본 인자로 나가는 경우라 소스를 직접 봐야 한다.

- **P1**: 원장 TR(pibopbxq·주문·체결·잔고) 중 미적용이 있음 → 먼저
- **P2**: 그 밖의 TR만 미적용
- **P3**: python / tools / HTS_OpenAPI / test — 결정 후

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
| P1 | 🔧 | APPL/IB202200[멀티쓰레딩] | 14 |  | PIBOFJGO[N], piboPBxQ[N], PIBOTUXQ[N] | bo221199[N], pibf2101[N], PIBO2022[N], PIBO2805[N], PIBOSJG2[N], pidomemo[N], pidomyst[N], PIDOSETA[N], pihomyst[N], pihorsdt[N], pooppoop[N] | MainWnd.cpp:1275 `uTH->stat = US_PASS` |
| P1 | ☐ | APPL/IB202700[서버최적화] | 14 |  | PIBOFJGO[N], piboPBxQ[N], PIBOTUXQ[N] | bo221199[N], pibf2101[N], PIBO2022[N], PIBO2805[N], PIBOSJG2[N], pidomemo[N], pidomyst[N], PIDOSETA[N], pihomyst[N], pihorsdt[N], pooppoop[N] | MainWnd.cpp:1272 `uTH->stat = US_PASS` |
| P1 | 🔧 | APPL/IB300200 - 선물옵션클릭주문(운영) | 6 | 2 | PIBOPBXQ/piboPBxQ/pibopbxq[?], PIBOTUXQ[?] | PIBO3002[?], PIBOFCAN[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB300600(운영) | 7 | 2 | PIBOFJGO[?], PIBOFODR/pibofodr[?] | PIBO3002[?], PIBO3006[?], PIBOFCHG[?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB300800+-+선물옵션스탑로스 | 6 | 1 | PIBOFODR/pibofodr[?], piboPBxQ[?] | PIBOSJGO[?], pidologm[N?], POOPPOOP[N?] | MainWnd.cpp:3616 `udat->stat = 0` |
| P1 | ☐ | APPL/IB310600 - 선물실시간매매현황 | 1 |  | piboPBxQ[N] |  | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB315400 - 상품선물옵션복수계좌설정 | 1 |  | PIBOPBXQ[N] |  | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB410100 - 전략분석 | 5 |  | PIBOTUXQ[N?] | BO410101[N?], BO410102[N?], PIBO4101[N?], POOPPOOP[N?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IB885200 - 주식클릭주문 | 6 | 2 | pibopbxq[N?] | PIBO1003[N?], pibopswd[N?], POOPPOOP[N?] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | ☐ | APPL/IBXXXX00-선옵잔고(운영) | 4 |  | PIBOFJGO[N], PIHOFCHG[N] | PIBOSJGO[N], POOPPOOP[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
| P1 | 🔧 | APPL/IBXXXX01-운영 | 4 |  | PIBOFJGO[N], PIHOFCHG[N] | PIBOSJG2[N], POOPPOOP[N] | (래퍼 인자/직접 SendTR — 소스 확인) |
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

## 9. 진행 기록

| 날짜 | 프로젝트 | TR(서비스) | 변경 (파일:줄) | 빌드 | 로그 (req/enc/enx) | 화면 | 비고 |
|---|---|---|---|---|---|---|---|
| 12-11 | APPL/IBXXXX01-운영 | PIBOSJG2 (주식 잔고), PIBOFJGO (선옵 잔고), PIHOFCHG (선옵 미체결) | MapWnd.cpp:700 / 736 / 1053 — `sendTR(…, 0 → US_ENC, …)` | ✅ | PIBOSJG2 ✅ (AxisChaser: 본문 암호화 확인) / PIBOFJGO ☐ / PIHOFCHG ☐ | ☐ | 리뷰 OK, 활성 송신 3곳 전부 적용(프로젝트 완료). POOPPOOP(1981)는 `/* */` 주석 블록 안이라 송신 안 함 — 되살릴 경우 5번째 인자에 `US_OOP`를 넘기는 버그(4번째가 stat) 주의 |
| 12-11 | APPL/IB190000 - 복수계좌그룹편집 | piboPBxQ (SDLDQ003 그룹/계좌 조회, SDLDT003 저장) | 수정 불필요 — MapWnd.cpp:128/228/1321/1602 모두 `SendTR("piboPBxQ", US_ENC, …)`, 래퍼 AxisExt.cpp:100 `udat->stat = type` | - | ✅ (사용자 확인) | | 원래 암호화. 다른 송신 없음 |
| 12-11 | APPL/IB202200[멀티쓰레딩] | pooppoop 외 13개 (PIBOSJG2, PIBOFJGO, piboPBxQ, PIBOTUXQ, PIDOSETA, PIBO2805, pihorsdt, pidomyst, pihomyst, pidomemo, PIBO2022, pibf2101, bo221199) | MainWnd.cpp:1277 `CMainWnd::sendTR`(모든 송신이 모이는 곳)에 `if (trCode.CompareNoCase("pooppoop") != 0) uTH->stat \|= US_ENC;` — `US_PASS` 유지 | ✅ | PIBOSJG2 ✅ (12-11) / 12-14: bo221199 ✅, pidomyst 그룹목록 ✅, **pidomyst 그룹 저장 344B ✅ (재오픈 시 저장 내용 유지 = 서버 복호화·DB 반영 정상)**, pooppoop 평문 유지 ✅ / PIBO2022·pidomemo ☐ | ☐ | 리뷰 OK. GridWnd.cpp:8986 빈 TR 송신에도 US_ENC가 붙음(기존 문제, 영향 없음 예상). 같은 구조 IB202700[서버최적화]도 필요 여부 확인 |
| 12-13 | APPL/IB0000A3 - 인쇄 | PIBOPBXQ / SDPAQ911·SDPBQ005·SONBQ750·SDPBQ001·SONAQ001·SDPNQ002·SDPBQ905 | MainDlg.cpp:87 `US_PASS` → `US_ENC \| US_PASS` | ✅ | ✅ 12-14 09:12 AxisChaser: `PIBOPBXQ00512A` 헤더 뒤 본문 암호화(536 Bytes, Win134) | ✅ 인쇄 버튼 조회 | 리뷰 OK. 송신 함수·호출 1곳뿐. 테스트는 ChangeList §7.1 |
| 12-13 | APPL/IB0000x2 - DDE엑셀시세연동 | PIBOSJGO / SONAQ052 (주식 잔고, 비밀번호 포함) | MapWnd.cpp:2898 `SendTR(…, 0)` → `US_ENC` | ✅ | ✅ 12-14 09:26 AxisChaser: `PIBOSJGO00496A` 헤더 뒤 본문 암호화(520 Bytes, Win41). 같은 화면 PIDOSETA는 원래 암호화, pooppoop·AXISDDE(종목코드만)는 평문 | ✅ 잔고 조회 | 리뷰 OK. pidomyst(InterMon.cpp:53)·ho270102(3038)는 범위 밖 평문 유지 |
| 12-13 | APPL/IB100300 - 주식클릭주문(운영) | pibopbxq(SONAQ200·SONAQ222·SACMT238), pibopswd(호출 안 됨), PIHOFEE | MapWnd.cpp:2391, 2468, 2555, 2837, 2922, 3296 — `CTool::SendTR` 마지막 인자 `US_ENC` | ✅ | 12-14 10:14 AxisChaser(Win42): pibopbxq 520 Bytes ×3(Unit 10·11·…) 본문 암호화 ✅ / PIHOFEE ☐ (캡처에 없음) | 🔧 | 리뷰 OK. 2519는 주석 블록(목록 오류 정정). PIHOFEE는 조사 누락 TR, 개인정보라 추가 |
| 12-13 | APPL/IB110600 - 주식실시간매매현황 | piboPBxQ / SACMT238 (계좌 비밀번호 확인) | MapWnd.cpp:735 `SendTR(…, 0)` → `US_ENC` | ✅ | ✅ 12-14 10:32 AxisChaser(Win53): `1106piboPBxQ00480A` 504 Bytes, Unit 250(=KEY_CHKPASS) 본문 암호화 | ✅ 조회 버튼 | **고객 모드(`m_nOrder`=1)는 비밀번호 칸 비활성·piboPBxQ 송신 안 함 → 직원 모드에서만 해당.** 테스트는 94행 뒤 `m_nOrder = 0;` 임시 강제(커밋 금지) | 리뷰 OK. 송신 1곳뿐. 비밀번호가 encPASSx 없이 원문 → 별도 과제 후보 |
| 12-13 | APPL/IB300800+-+선물옵션스탑로스 | piboPBxQ/SACMT238, pibofodr(주문), pidologm(로그, 계좌 포함) | MainWnd.cpp:4951 `0`→`US_ENC`, 3616 래퍼 `stat=0`→`US_ENC`(A안), 4521·4533 `US_OOP`→`US_OOP\|US_ENC` | ✅ | 12-14 AxisChaser(Win63): piboPBxQ Unit 7 암호화 ✅ / **pidologm(`US_OOP\|US_ENC` 첫 사례) 168 Bytes Unit 6 암호화 ✅, 오류 응답 없음** (전체설정 [확인]으로 송신) / PIBOFJGO 원래 Y / pibofodr ☐ (테스트 계좌 파생 잔고 없음) | 🔧 | 리뷰 OK. 래퍼가 호출부 `US_ENC\|US_CA`를 무시하던 버그. 서명은 별도 결정. pidologm = `US_OOP\|US_ENC` 첫 사례 |
| 12-13 | APPL/IB310600 - 선물실시간매매현황 | piboPBxQ / SACMT238 (계좌 비밀번호 확인) | MapWnd.cpp:676 `SendTR(…, 0)` → `US_ENC` | ✅ | ✅ 12-14 10:48 AxisChaser(Win58): `3106piboPBxQ00480A` 504 Bytes, Unit 250 본문 암호화 | ✅ 조회 버튼 | 고객 모드는 송신 안 함(IB110600과 동일, 92행 뒤 `m_nOrder = 0;` 임시 강제로 테스트). **같은 화면의 내부 맵 `pihoFchg`(IB310601 등)는 평문 — 맵 `OPTIONS(CR2TAB)`에 ENCODE 없음, 네이티브 범위 밖 → 후속(ChangeList §10)** | 리뷰 OK. IB110600과 같은 구조, 비밀번호 원문 |
| 12-13 | APPL/IB315400 - 상품선물옵션복수계좌설정 | PIBOPBXQ / SONBQ743 · SONBQ744 (ID + passCCx 원문) | MapWnd.cpp:909, 1081 `0` → `US_ENC` | ✅ | ✅ 12-14 11:12~13 AxisChaser(Win65): `3154PIBOPBXQ00640A` 664 Bytes Unit 100(그룹 목록 SONBQ743)·Unit 102(그룹 계좌 SONBQ744) 본문 암호화 | ✅ | 리뷰 OK. 송신 2곳뿐 |
| 12-13 | APPL/IB885200 - 주식클릭주문 | pibopbxq / SONAQ200, pibopswd(실행 안 됨) | MapWnd.cpp:1607, 1927, 2010 — `CTool::SendTR` 마지막 인자 `US_ENC` | ☐ | ☐ | ☐ | 리뷰 OK. 실제 송신은 1607뿐. 1651은 주석. IB100300 2922도 같은 이유로 실행 안 됨(정정) |
| 12-13 | APPL/IBXXXX00-선옵잔고(운영) | PIBOFJGO/SONBQ021, PIBOSJGO/SONAQ052, PIHOFCHG | MapWnd.cpp:593, 621, 922 `sendTR(…, 0, …)` → `US_ENC` | ✅ | ✅ PIBOFJGO·PIHOFCHG (12-14, 3106 화면 Win 130: 송신 본문 암호화, 응답 정상) | ✅ | 리뷰 OK. IBXXXX01과 같은 구조. PIBOSJGO(621)는 같은 함수·같은 방식이라 별도 화면 테스트 생략 |
| 12-13 | APPL/IBXXXX02 | PIBOFJGO/SONBQ021, PIBOSJGO/SONAQ052, PIHOFCHG | MapWnd.cpp:520, 537, 827 `0` → `US_ENC` | ✅ | ➖ 생략 | ➖ | 리뷰 OK. IBXXXX00과 같은 구조. 사용처는 Open API `IBKSConnectorCtl.cpp` InitJanGo의 axWorkView("IBXXXX02")뿐이고, Open API는 이 DLL로 잔고조회를 하지 않는 방향이라 테스트 생략(12-14). 빌드 주의: Debug 출력이 dev/IBXXXX01.dll로 되어 있음 |
| 12-13 | AXIS | pibopbxq / SACMQ101 · SAMFQ014 | 수정 안 함 (계획만) | - | - | - | 개발 트리가 운영과 달라 push 주의 → 사무실에서 운영 소스에 확정 2줄만. 송신 전수 분류·개인정보 후보는 ChangeList AXIS 절 |
| 12-13 | CONTROL/CX_INTEREST(운영) | piboPBxQ 외 그 밖의 TR 전체 (pooppoop 제외) | MainWnd.cpp:1401 `SendOper` else 분기 `US_OOP\|US_KEY` → pooppoop 아니면 `\|US_ENC` | ☐ | ☐ | ☐ | 리뷰 OK. US_OOP+US_ENC 조합 — 서버 수용 1건 먼저. pidomemo(1390)는 사용자 결정으로 제외 |
| 12-13 | CONTROL/Cx_NotifyEx | PIBOFJGO/SONBQ021, PIBOFCHG | controlWnd.cpp:375, 410 `0` → `US_ENC` | ☐ | ☐ | ☐ | 리뷰 OK. **OPEN API용으로 만든 것으로 추정, 실제 사용 여부 미확인** — axis.sln·OPEN API·python 소스에 참조 없음. 사무실에서 배포/맵 참조 확인 |
| 12-13 | CONTROL/ibk_chart_dll_20220831 | PIBOSJGO/SONAQ052, PIBOFJGO/SONBQ021 (보유종목) | AxMCtrl/ConfigBar_Pru.cpp:470 `trInfo.stat=0`→`US_ENC`, 1581 `SendRequestFromGroup(…,0)`→`US_ENC` | ☐ | ☐ | ☐ | 리뷰 OK. 비밀번호 원문. map_src 검색 결과 Cx_NotifyEx는 참조 없음(미사용 가능성↑) |
| 12-13 | IBK_DRFN/ProjSrc | PIBOSJGO/PIBOFJGO, SONAQ052 | 수정 안 함 | - | - | - | 타사 소스라 범위 제외. 원래 수정안(cStat)은 효과 없음 — 실제 stat은 WrapDll/SI050000/ViewWrap.cpp:404, ConditionSearch/FnSetScreenWnd.cpp:1589 (ChangeList 업체 전달용 메모) |
| 12-11 | APPL/IB300200 - 선물옵션클릭주문(운영) | PIBOPBXQ / SONBQ101 (주문가능수량 매도·매수, 비밀번호 포함) | MapWnd.cpp:1824/1828 `US_XRTM` → `US_XRTM \| US_ENC` | ☐ | ☐ | ☐ | 리뷰 OK. 이미 Y: PIBOFODR(1735), PIBOFCHG(1973), piboPBxQ/SACMT238(2405, 2482). PIBO3002(507) 시세라 평문 유지. 1850~1906은 주석, 2449는 `USE_SACMT207` 미정의 |

## 10. 서비스별 적용 현황

같은 TR(서비스)을 여러 프로젝트가 쓰므로 TR 기준으로도 추적한다. `✅` 적용+테스트 완료, `🔧` 수정함(테스트 전), `☐` 미적용, `Y` 원래 암호화, `?` 확인 필요. 위치는 2026-12-11 정적 분석 기준.

### PIBOSJG2 — 주식 잔고 (계좌 비밀번호 포함)

| 프로젝트 | 위치 | 상태 |
|---|---|---|
| APPL/IBXXXX01-운영 | MapWnd.cpp:736 | 🔧 |
| APPL/IB202200[멀티쓰레딩] | treewnd.cpp:4287 → MainWnd.cpp:1267 `sendTR` | ✅ |
| APPL/IB202700[서버최적화] | treewnd.cpp:4323 | ☐ |
| CONTROL/CX_INTEREST(운영) | MainWnd.cpp:1373 | Y |
| CONTROL/CX_INTEREST(운영) | treewnd.cpp:3223 | ? |
| HTS_OpenAPI(운영)/IBKSConnector_test | IBKSConnectorCtl.cpp:2481 | Y |

### PIBOFJGO — 선물옵션 잔고 (계좌 비밀번호 포함)

| 프로젝트 | 위치 | 상태 |
|---|---|---|
| APPL/IBXXXX01-운영 | MapWnd.cpp:700 (PIBOSJG2와 같은 함수 `sendRemainTR`) | 🔧 |
| APPL/IBXXXX00-선옵잔고(운영) | MapWnd.cpp:593 | 🔧 |
| APPL/IBXXXX02 | MapWnd.cpp:520 | 🔧 |
| APPL/IB202200[멀티쓰레딩] | treewnd.cpp:4245 → MainWnd.cpp:1267 `sendTR` | 🔧 |
| APPL/IB202700[서버최적화] | treewnd.cpp:4281 | ☐ |
| APPL/IB200300 - 손익평가 | JangoDlg.cpp:199 | ☐ |
| CONTROL/Cx_NotifyEx | controlWnd.cpp:375 | 🔧 (사용 여부 미확인) |
| APPL/IB191000 | treewnd.cpp:3318 | ? |
| APPL/IB300600(운영) | OrderWnd.cpp:492 | ? |
| CONTROL/CX_INTEREST(운영) | treewnd.cpp:3163 | ? |
| CONTROL/CX_INTEREST(운영) | MainWnd.cpp:1373 | Y |
| APPL/IB300800+-+선물옵션스탑로스 | MainWnd.cpp:2549 | Y |
| HTS_OpenAPI(운영)/IBKSConnector(_test) | IBKSConnectorCtl.cpp:1751 / 2173 | Y |
| CONTROL/ibk_chart_dll_20220831, IBK_DRFN | 매크로 `ACC_FJANGO` / `TRNO_FO_ACCOUNTINFO` | ? (P3) |

### PIHOFCHG — 선물옵션 미체결 (원장 헤더)

| 프로젝트 | 위치 | 상태 |
|---|---|---|
| APPL/IBXXXX01-운영 | MapWnd.cpp:1053 (`sendNContTR`) | 🔧 |
| APPL/IBXXXX00-선옵잔고(운영) | MapWnd.cpp:922 | 🔧 |
| APPL/IBXXXX02 | MapWnd.cpp:827 | 🔧 |
| HTS_OpenAPI(운영)/IBKSConnector(_test) | IBKSConnectorCtl.cpp:1709 / 2132 | Y |
| python | trading_bot.py:111 | ☐ (P3) |

(다른 서비스는 작업하면서 같은 형식으로 추가)

## 관련 문서·도구

- [US_ENC_ChangeList.md](US_ENC_ChangeList.md) — **프로젝트별 실제 수정 내역** (before/after, 29개 프로젝트)
- [TR_ByProject.md](TR_ByProject.md) — 프로젝트별 TR·원장·암호화 판정
- [TR_Usage.md](TR_Usage.md) — TR 기준 전체 현황(맵+소스), 원장 서비스(svcd)
- [PibopbxqServices.md](PibopbxqServices.md) — 원장조회 서비스 코드
- [DataGuard_PlatformGuide.md](DataGuard_PlatformGuide.md) — 송신 메모리 변조 대응(암호화 직전 검사)
- `tools/tr_usage/` — 생성 스크립트(`run.sh`), `data/` 중간 결과
