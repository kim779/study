---
project: ibks
category: guide
status: 진행중
updated: 2026-11-26
---

# 로그 작성 규칙 (LogConvention)

## 목차

- [1. 목적과 범위](#1-목적과-범위)
- [2. 도구 한눈에 보기 (h/axlog.h)](#2-도구-한눈에-보기-haxlogh)
- [3. 한 줄의 모양](#3-한-줄의-모양)
- [4. 상관관계 번호 `<#seq.step>`](#4-상관관계-번호-seqstep)
  - [4.1 seq는 외부 입구에서만 올린다](#41-seq는-외부-입구에서만-올린다)
  - [4.2 비동기 꼬리표 T / R / E](#42-비동기-꼬리표-t--r--e)
  - [4.3 #0의 의미](#43-0의-의미)
- [5. 호출 깊이 들여쓰기](#5-호출-깊이-들여쓰기)
- [6. 공통 키워드](#6-공통-키워드)
- [7. 민감정보 처리](#7-민감정보-처리)
- [8. 새 모듈에 적용하는 순서](#8-새-모듈에-적용하는-순서)
- [9. 적용 현황](#9-적용-현황)
- [10. 아이디어 · 보강 이력](#10-아이디어--보강-이력)
- [11. 관련 문서](#11-관련-문서)

---

## 1. 목적과 범위

여러 모듈(AXIS, Wizard, axisvbs, axSock, CONTROL/*)이 같은 DebugView에 로그를 남긴다. **어느 모듈이든 같은 규칙으로 찍어서, 로그만 보고 "어떤 요청이 어떤 경로로 어디까지 갔는지"를 따라갈 수 있게** 하는 것이 목적이다.

- 이 문서는 **로그를 쓰는 규칙**을 정한다.
- Wizard 화면 열기, 소켓, 스크립트 등 **이미 있는 로그의 키워드 목록**은 [[DebugLogGuide.md]]에 있다.

## 2. 도구 한눈에 보기 (h/axlog.h)

`ibks/h/axlog.h` 하나에 모두 들어 있다. 헤더 전용(inline)이라 링크 의존성이 없다. CONTROL 프로젝트에서는 `#include "../../ibks/h/axlog.h"`로 쓴다.

| 도구 | 용도 | 출력 |
|---|---|---|
| `axlog(cat, fmt, ...)` | 일반 로그 (기존) | DebugView |
| **`axlogc(ctx, cat, fmt, ...)`** | **상관관계 로그 (2026-11-26 추가)**: 요청 번호, 비동기 꼬리표, 호출 깊이 | DebugView |
| `axDiagLog(dir, file, fmt, ...)` | 드물게 재현되는 문제용 파일 로그. 카테고리와 무관하게 항상 기록 | 파일 |
| `axlogShow(cat, fmt, ...)` | 화면을 띄운 채 값을 실시간으로 보기 (모달 없음) | DebugView + 떠 있는 창 |

**모듈 태그:** 모듈 태그는 axlog.h를 include하기 **전에** `#define AXLOG_MODULE_TAG "edge"`처럼 정의한다. 정의하지 않으면 `WIZARD`가 붙는다.
- axlog.h에는 기본값(`WIZARD`)만 있다. 모듈 이름은 **각 모듈 쪽 파일**에서 정의한다. 예: CX_WEBEDGE `EdgeWnd.h`, axSock `Wsh.cpp`, DataGuard `Guard.cpp`, C_Bong `GrpWnd.cpp`
- **한 DLL/EXE 안에서는 태그를 하나만 쓴다.** 태그가 inline 함수 본문에 들어가기 때문이다. 같은 DLL의 cpp 두 개가 서로 다른 태그로 include하면, 링커가 그중 한 벌만 남겨서 한쪽 로그에 다른 태그가 찍힐 수 있다. DLL이 다르면 각자 따로 링크되므로 문제없다.

**카테고리:** `DF_LOG_*`로 켜고 끈다. 새 카테고리를 넣을 때는 다음 4곳을 함께 고친다.
- `enum axLogCat`의 **맨 뒤**에 추가한다. `catNames[]`가 위치로 이름을 찾기 때문에 중간에 넣으면 이름이 밀린다.
- `axLogOn()`에 `case`를 추가한다.
- `catNames[]` 두 곳(`axlogImpl`, `axlogShowImpl`)에 이름을 추가한다.

| 카테고리 | 기본 | 추가 | 쓰는 곳 |
|---|---|---|---|
| `LOG_WEB` | ON | 2026-11-26 | CX_WEBEDGE (웹 컨트롤) |
| `LOG_MARKET` | ON | 2026-11-27 | CX_MarketPicker (거래소 KRX/NXT/통합 선택 컨트롤) |
| `LOG_ACCOUNT` | ON | 2026-11-30 | CX_Account (계좌 콤보 컨트롤) |

나머지 카테고리는 [[DebugLogGuide.md]] 1절을 본다.

## 3. 한 줄의 모양

```
[edge][  CEdgeWnd::NavigateCore:654]<#4.T1> in=[https://...] fnTarget=1
 ^^^^  ^^ ^^^^^^^^^^^^^^^^^^^^^^ ^^^ ^^^^^^ ^^^^^^^^^^^^^^^^^^^^^^^^^^^^
 모듈  깊이  함수                 줄   요청.단계  메시지
```

| 부분 | 규칙 |
|---|---|
| `[모듈]` | `AXLOG_MODULE_TAG`. DebugView 필터의 1차 기준 |
| `[주인@번호]` (선택) | `m_log.owner`가 있을 때만 찍힘. **여러 화면에 동시에 뜨는 컨트롤**이 어느 인스턴스인지 표시 (예: `[IB100800:mk1@3]` = 화면번호:컨트롤이름@인스턴스번호). `@번호`는 `axLogCtx`가 만들어질 때 모듈 안에서 1, 2, 3… 자동 부여 — 이름이 같은 인스턴스(종합화면의 이름 없는 피커 여러 개)도 구분됨. 화면에 하나뿐인 모듈은 owner를 비워 둠(번호도 안 찍힘) |
| 들여쓰기 (함수 앞) | 호출 깊이 1단계마다 공백 2칸 (5절) |
| `함수:줄` | `__FUNCTION__:__LINE__`. 매크로라서 **호출한 자리** 값이 찍힌다 |
| 칸 맞춤 | `[들여쓰기 함수:줄]` 블록 뒤를 공백으로 채워 **최소 40칸, 넘으면 10자 단위**로 맞춘다 → `<#seq>`가 같은 열에 선다 (대개 40칸, 길면 50칸). 2026-12-01 (처음엔 10단위만 → 30자 이하 짧은 함수가 30칸으로 어긋나 최소 40 추가). `<#seq.step>`도 12칸으로 채워 메시지 시작 열을 맞춘다 (`>` 뒤 공백 약 5칸) |
| `<#seq.step>` | 4절 |
| 메시지 | `키=[값]` 형식. 값은 대괄호로 감싸서 빈 값과 공백이 보이게 한다 |

**들여쓰기는 호출 깊이만 나타낸다. 외부 콜백은 `>>`로 표시한다** (2026-11-27 통일).

```
[edge][    CEdgeWnd::NavigateCore:681]<#5.T4> Edge Navigate hr=0x00000000
[edge][>> NavigationStarting:1082]<#5.E1> id=2 redirect=0 url=[...]
[edge][>> IE DocumentComplete] url=[...]
```
- **외부 라이브러리 콜백**(WebView2 이벤트, IE `CHtmlView` 이벤트 등)은 `[모듈][>> 이벤트명:줄]` 형식으로 찍는다.
- 줄 맨 앞에 탭을 넣지 않는다. 탭은 뷰어마다 너비가 달라서 깊이 공백과 섞이면 읽기 어렵다. 모든 줄이 `[모듈]`로 시작해야 정렬과 필터(`^\[edge\]`)가 일정하다.
- 예전 방식(줄 맨 앞 `\t\t`)은 2026-11-26에 도입했다가 깊이 들여쓰기와 겹쳐서 바꿨다.

## 4. 상관관계 번호 `<#seq.step>`

| 요소 | 의미 |
|---|---|
| `seq` | 요청 번호. 외부에서 한 번 들어올 때마다 +1 |
| `step` | 그 요청 안에서 몇 번째 줄인지 (1부터) |

```
<#1.1> <#1.2> <#1.3>   -> 요청 #1의 1·2·3번째 줄
<#2.1>                 -> 다음 요청
```

**상태는 객체마다 따로 둔다.** `axLogCtx`를 창이나 컨트롤 클래스의 멤버로 하나씩 둔다. 전역으로 두면 화면 A의 타이머 로그가 화면 B의 번호를 달게 된다.

### 4.1 seq는 외부 입구에서만 올린다

- **입구**: 맵이나 스크립트가 부르는 함수(dispatch 메서드), 사용자 입력 핸들러 등. 함수 첫 부분에서 `AXLOG_BEGIN(m_log);`을 부른다.
- **입구가 아닌 함수**(입구가 부르는 B, C 등)는 seq를 건드리지 않는다. B에서 seq를 올리면 하나의 요청이 두 번호로 쪼개진다.
- 입구가 입구를 부르는 경우(예: `Seturl2` → `Navigate`)에는 안쪽 입구에서 새 번호가 시작된다. 바깥쪽 줄은 이전 번호로 찍힌다.
- **재진입(중첩 요청)** (2026-11-27): 요청이 진행 중인데 다른 입구가 다시 불리는 경우다. 예를 들어 피커 클릭 → `SendMessage(evOnClick)` → 맵 스크립트 → `sCode` 설정 → `SetsCode`. 이때 안쪽은 새 번호를 받고, 끝나면 **바깥 번호·단계·꼬리표로 되돌아간다**.
  ```
  <#2.6> -> map evOnClick ...
    <#3.1> in newVal=[000660] ...      SetsCode (nested #3, indented)
    <#3.4> out ...
  <#2.7> -> MainFrm MMSG_MKMSG_FROM_MAP [1]   (back to #2)
  ```
  - 바깥에 진행 중인 요청이 없을 때(최상위)는 새 번호가 함수가 끝난 뒤에도 남는다. 그래야 타이머(`T`)나 TR 응답(`R`)이 그 번호를 이어받는다.
  - `AXLOG_BEGIN`은 RAII(`axLogBeginScope`)라서 **`AXLOG_SCOPE` 다음 줄**에 둔다. 번호는 `last` 카운터에서 받으므로 되돌아가도 겹치지 않는다.

### 4.2 비동기 꼬리표 T / R / E

요청 처리가 타이머나 응답으로 **나중에 이어질 때**, 번호는 그대로 두고 단계 앞에 글자를 붙인다.

| 글자 | 뜻 | 붙이는 법 | 예 |
|---|---|---|---|
| (없음) | 입구에서 바로 이어진 흐름 | — | `<#5.2>` |
| `T` | 타이머가 이어서 실행 | `OnTimer`의 case 블록 첫 줄에 `AXLOG_TAG(m_log, 'T');` | `<#5.T1>` |
| `R` | TR 응답(서버 회신)이 이어서 실행 | 응답 처리 블록 첫 줄에 `AXLOG_TAG(m_log, 'R');` | `<#1.R3>` |
| `E` | 외부 라이브러리 이벤트 콜백 | 현재는 CX_WEBEDGE의 `ELOG_EV(ev, seq, fmt, ...)`로만 씀. seq를 인자로 받고, `[edge][>> ev:줄]` 형식으로 찍음. top 이동과 frame 이동이 같은 E 카운터를 써서 일어난 순서대로 이어짐 | `<#4.E2>` |

- `AXLOG_TAG`는 블록을 빠져나갈 때 **이전 꼬리표로 되돌린다**(RAII). 중간에 `return`해도 꼬리표가 남지 않는다.
- `E`만 seq를 따로 받는 이유가 있다. 콜백이 올 때쯤이면 맵이 이미 다음 요청을 보냈을 수 있다. 그래서 "이 이동은 #N 요청"이라고 묶어 둔 값(`m_seqNav`)을 쓴다.

**읽는 예 (CX_WEBEDGE, 준비 전 4번 호출):**
```
<#1.1> <#2.1> <#3.1>   T가 따라오지 않음 -> 다음 호출에 흡수됨
<#4.1> ... <#4.T1~T4>  타이머가 마지막 요청(#4)만 실행
<#4.E1~E3>             Edge가 그 요청을 시작 -> redirect -> 완료
```

### 4.3 #0의 의미

`#0`은 **맵 요청이 하나도 없는 시점**이거나 **우리 요청과 연결되지 않은 이벤트**다. 초기화(`OnCreate`), 페이지가 스스로 일으킨 이동 등이 여기에 해당한다. 우리 요청에서 나온 콜백이 `#0`으로 찍힌다면, 번호를 묶는 코드가 빠진 경로가 있다는 뜻이다.
- 2026-11-26 사례: GET/POST 경로에서 `m_seqIssued`가 설정되지 않아 `#0.E1`로 찍혔다.

## 5. 호출 깊이 들여쓰기

각 함수 첫 줄에 `AXLOG_SCOPE(m_log);`을 넣는다. `AFX_MANAGE_STATE`가 있으면 그 다음 줄에 넣는다. 들어갈 때 +1, 나갈 때 −1이 RAII로 처리된다.

```
[edge][CEdgeWnd::Navigate2:503]<#1.1> ...            depth 1
[edge][  CEdgeWnd::GetInformation:1732]<#1.2> ...    depth 2 (Navigate2 -> GetInformation)
[edge][  CEdgeWnd::SearchURL:1759]<#1.3> ...         depth 2 (Navigate2 -> SearchURL)
```
- 순서 번호(`.1 .2 .3`)만으로는 "A→B→C"인지 "A→B, A→C"인지 구분되지 않는다. 들여쓰기가 이것을 구분해 준다.
- `AXLOG_SCOPE`가 없는 함수의 로그는 부른 쪽과 같은 깊이로 찍힌다. 틀린 정보는 아니고 덜 자세할 뿐이다.
- **들여쓰기는 "그 줄이 찍힌 순간의 깊이"다.** 부모 함수가 자식을 부른 **뒤에** 로그를 찍으면 자식 줄이 먼저 나와서 `깊이 3 → 2 → 1`처럼 거꾸로 보인다(2026-11-27 IB980002: `SearchURL`이 `GetInformation()`을 부른 뒤 `SendTR` 줄을 찍음).
  - 읽는 법: 들여쓰기가 **줄어드는** 줄은 바로 위 줄들을 부른 부모다.
  - 쓰는 법: 흐름을 보이게 하려면 함수의 첫 로그를 **자식 호출 전에**(입력값 위주로) 찍는다. 로그가 없는 중간 함수(예: `GetURL`)는 깊이만 올리고 줄을 남기지 않으므로, 필요하면 입구에 한 줄을 넣는다.

## 6. 공통 키워드

판단 결과는 아래 단어로 통일한다. DebugView 하이라이트에 그대로 등록해서 쓴다.

| 키워드 | 뜻 | 예 |
|---|---|---|
| `->` | 판단 결과 / 다음 분기 | `-> PW`, `-> CERT`, `-> evOnDblClk` |
| `SKIP` | 조건에 걸려 의도적으로 건너뜀 | `same url within 31 ms -> SKIP` |
| `WAIT` | 준비 안 됨, 나중에 다시 시도 | `webView not ready -> WAIT (timer)` |
| `retry n/N` | 재시도 회차 | `retry 3/10` |
| `GIVE UP` | 재시도 한도 초과로 포기 | `webView not ready -> GIVE UP` |
| `FAIL` | 실패 (원인 값을 같이 찍음) | `FAIL status=9`, `auth=FAIL(PublicKey?)` |
| `hr=0x........` | COM/Win32 결과. 0이면 **접수**됐다는 뜻일 뿐 완료가 아님 | `Edge GET hr=0x00000000` |
| `elapsed=N ms` | 걸린 시간 | `Edge READY elapsed=422 ms` |
| `id=N` | 외부 라이브러리가 준 상관관계 id | `NavigationId id=2` |

## 7. 민감정보 처리

- **비밀번호**는 길이만 찍는다(`pwLen=8`).
- **URL 쿼리**는 `LogUrl()`처럼 값을 `*`로 가리고 길이를 덧붙인다. 위치 확인에 필요한 키(`cmp_cd`, `menuType`, `cn`)만 값을 남긴다.
- **id, ip, mac, 계좌번호**는 배포 전에 지우거나 가린다.
  - 미해결: CX_WEBEDGE `GetAuthParam` 로그.
- BSTR로 받은 ANSI 문자열은 `Format("%s", s)`로 찍는다. `CString(bstr)`로 감싸면 한글과 URL이 깨진다.

## 8. 새 모듈에 적용하는 순서

1. include 전에 모듈 태그를 정의한다: `#define AXLOG_MODULE_TAG "xxx"` → `#include "../../ibks/h/axlog.h"`.
2. 클래스에 `axLogCtx m_log;` 멤버를 추가한다.
3. 모듈 안에서 쓸 짧은 매크로를 만든다: `#define XLOG(fmt, ...) axlogc(m_log, LOG_xxx, fmt, ##__VA_ARGS__)`.
4. 입구 함수에 `AXLOG_SCOPE` + `AXLOG_BEGIN`을 넣는다. 내부 함수에는 `AXLOG_SCOPE`만 넣는다.
5. 타이머·응답 핸들러에 `AXLOG_TAG(m_log, 'T'/'R')`를 넣는다.
6. 실측 로그를 한 번 떠서 `#0`으로 찍히는 우리 경로가 없는지 확인한다.

## 9. 적용 현황

| 모듈 | 방식 | 상태 |
|---|---|---|
| CX_WEBEDGE (`EdgeWnd.cpp`) | `ELOG` → `axlogc(m_log, LOG_WEB, ...)`, `AXLOG_SCOPE` 23개 함수, T(OnTimer)·R(OnMessage DLL_OUBx), E는 `ELOG_EV` 유지 | 2026-11-26 적용·빌드 OK, IB2023Y0 실측 확인(T·E·깊이·WAIT), 11-27 IB980002 확인(R 경로·`#1.E1`·frame E 연속) |
| CX_MarketPicker (`MainWnd.cpp`) | `MLOG` → `axlogc(m_log, LOG_MARKET, ...)`, owner=`화면[:컨트롤]`, `SetsCode`/`SetsMarket`/`OnLButtonDown` 입구 + `in`/`out` 쌍 | 2026-11-27 적용(사용자 수정)·빌드 OK, 종합화면 IB2000XX 실측 확인(`@n` 구분·재진입 복원·`(unchanged)`) |
| CX_Account(운영) (`AccountCtrl.cpp`) | `ALOG` → `axlogc(m_log, LOG_ACCOUNT, ...)`, 모듈 태그 `cxAccount`, owner=`화면:컨트롤`, 계좌번호 `AccMaskLog` 마스킹. BEGIN = Initialize/ShowAccountList/ShowGroupList/OnDestroy/DeleteAcc, T(TT_INIT)·R(PIDOSETa) | 2026-11-30 적용(사용자 수정). 열기~그룹~드롭다운 경로 실측 OK(IB101100 AN1A, 직원/고객 차이·ESC 버그 발견). 히스토리/닫기/삭제/대리인 로그는 빌드·실측 대기. 정리: [CX_Account_AccountCombo.md](CX_Account_AccountCombo.md) |
| Wizard / axisvbs / axSock / AXIS 등 | 기존 `axlog()` | 변경 없음 |

**실측 활용 사례 (2026-11-27, CX_MarketPicker + Wizard `[TR-RTT]`, 종합화면 IB2000XX)**

- 시장 KRX→통합 클릭 1회: 피커 Set 27회 중 실제 변경 3회, MainFrm `FROM_MAPNMAP` 29회. TR은 맵당 1건(12건) → 정상 조회
- 같은 종목(000660) 재입력: 피커 Set 11회 전부 `(unchanged)`인데 TR 10건 재조회 → **낭비 확인**. IB12010A(`pihocfee`)·IB20008C(`piboPBxQ`)는 같은 종목이면 조회 안 함 → 개선 시 참고

## 10. 아이디어 · 보강 이력

| 날짜 | 내용 | 상태 |
|---|---|---|
| 2026-12-01 | `[함수:줄]` 블록 10자 단위 칸 맞춤 (`<#seq>` 열 정렬, axlog.h `axlogcImpl`) | axlog.h 적용 (최소 40칸 + `<#..>` 12칸), CX_Account DebugView 확인 OK. 비례폭 글꼴이면 약간 어긋남 → DebugView 글꼴을 Consolas 등 고정폭으로 |
| 2026-11-26 | 외부 콜백 줄 `\t\t` 들여쓰기 | 11-27 `>>` 표시로 대체 |
| 2026-11-27 | 들여쓰기 = 깊이, `>>` = 외부 콜백으로 통일. Frame 이벤트·Edge READY도 `ELOG_EV`로 번호 연결, IE 콜백 4줄 `>> IE …` | 적용 (사용자 수정), IB2023Y0 로그 확인 OK |
| 2026-11-26 | `<#seq.step>` 요청 번호 | 적용 |
| 2026-11-26 | T/R 비동기 꼬리표 | 적용 |
| 2026-11-26 | 호출 깊이 들여쓰기 (`AXLOG_SCOPE`) | 적용, IB2023Y0 확인 |
| 2026-11-26 | 공통화: `axlog.h`에 `axLogCtx`/`axlogc` | 적용, IB2023Y0 확인 |
| 2026-11-26 | 준비 전 흡수 표시: `NavigateAuth` 대기 분기에 `WAIT` 줄 | 적용 (`<#1.2> ... WAIT`) |
| 2026-11-27 | `axLogCtx::owner` — 인스턴스 이름 `[화면:컨트롤]` 출력 (비면 기존 형식 그대로). 카테고리 `LOG_MARKET` | axlog.h 적용, CX_MarketPicker에서 검증 예정 |
| 2026-11-27 | 재진입 시 번호 보존: `AXLOG_BEGIN` → RAII `axLogBeginScope` (중첩이면 나갈 때 바깥 seq/step/tag 복원, `last` 카운터로 번호 유일). CX_MarketPicker 클릭 → evOnClick → SetsCode 재진입에서 발견 | axlog.h 적용, CX_MarketPicker 확인 OK (`#2.6` → 중첩 `#3.1~3.4` → `#2.7~2.9` 복원). CX_WEBEDGE 최상위 동작도 11-27 재빌드 후 IB2023Y0 확인 OK (`#5.2 WAIT` → `#5.T1~T4` → `#5.E1~E3`) |
| 2026-11-27 | 인스턴스 번호 `@n`: `axLogCtx` 생성자에서 모듈별 카운터로 부여, `[owner@n]` 출력. 종합화면(IB2000XX)에서 같은 owner 피커 3개 이상이 섞여 `#1`이 두 번 나오는 등 구분 불가 → 보완 | axlog.h 적용, IB2000XX 확인 OK (`@1`/`@2`/`@7`/`@8` 구분) |
| 2026-11-27 | 상태 바꾸는 함수는 `in …` / `out …` 한 쌍으로 시작·끝 상태 기록 (CX_MarketPicker `StateStr()`) | 적용 |
| 후보 | 상태 요약 함수 `StateStr()`: 같은 멤버 덤프를 여러 곳에 복사하지 말고 함수 하나로 (CX_MarketPicker에서 시도) | 미정 |
| 후보 | 화면 간 흐름 연결: 다른 창으로 보내는 메시지 `-> 대상 MSG [내용]`과 받는 쪽 입구 로그를 같은 키워드로 맞추기 | 미정 |
| 후보 | `E` 꼬리표 공통화: `axlogc`에 seq를 받는 콜백용 변형 추가 | 미정 |
| 후보 | 비동기 시작점 한 줄: `OnTimer`/응답 핸들러 첫 줄에 `timer=[TM_xxx] fired` 같은 줄을 찍어서 들여쓰기 부모가 보이게 | 미정 |
| 후보 | 요청 단위 경과시간: `Begin()` 시각을 저장해 두고 `+N ms` 출력 | 미정 |
| 후보 | TR 송신 시 seq 저장: 응답이 오기 전에 다음 요청이 오면 R 번호가 새 요청 번호를 따라가는 한계 보완 | 미정 |
| 후보 | Wizard TR **송신 시점** 로그(`map`/`tr`/`winK`/`unit`): 지금 `[TR-RTT]`는 수신 시점뿐이라 어떤 클릭·연동이 TR을 유발했는지 `winK`로만 겨우 연결됨 (11-27 MarketPicker 부하조사에서 필요성 확인) | 미정 |

## 11. 관련 문서

- [[DebugLogGuide.md]] — Wizard 등 기존 axlog 키워드 목록과 DebugView 필터
- [[CX_WEBEDGE_Navigate.md]] — CX_WEBEDGE 이동 경로 (이 규칙을 처음 적용한 모듈)
- [[WorkLog.md]]
