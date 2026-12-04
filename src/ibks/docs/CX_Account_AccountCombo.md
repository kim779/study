# CX_Account 계좌 콤보 — 직원/고객 동작 정리

## 목차

- [1. 개요](#1-개요)
- [2. 계좌가 들어오는 3가지 원천](#2-계좌가-들어오는-3가지-원천)
- [3. 직원 vs 고객 동작 비교](#3-직원-vs-고객-동작-비교)
- [4. 버튼 배치와 클릭 동작](#4-버튼-배치와-클릭-동작)
- [5. 그룹 선택 규칙 (999 그룹)](#5-그룹-선택-규칙-999-그룹)
- [6. 계좌 필터 (유형 · 전체목록 교집합)](#6-계좌-필터-유형--전체목록-교집합)
- [7. 그룹 데이터 출처 — IB0000A2 계좌그룹편집](#7-그룹-데이터-출처--ib0000a2-계좌그룹편집)
- [8. 최근 사용 계좌(히스토리)](#8-최근-사용-계좌히스토리)
  - [8.1 언제 읽고 언제 저장하나](#81-언제-읽고-언제-저장하나-2026-12-01-실측)
  - [8.2 삭제 2가지](#82-삭제-2가지-2026-12-01-실측)
- [9. 이번에 고친 버그](#9-이번에-고친-버그)
- [10. 업무 확인 필요 / 잠복 이슈](#10-업무-확인-필요--잠복-이슈)
- [11. 로그 적용 위치와 읽는 법](#11-로그-적용-위치와-읽는-법)
- [12. 테스트 방법 (직원 강제 모드)](#12-테스트-방법-직원-강제-모드)

---

## 1. 개요

- 대상: `src/CONTROL/CX_Account(운영)/AccountCtrl.cpp` (CP949)
- 2026-11-30 공통 로그 체계(`axlog.h`, 카테고리 `LOG_ACCOUNT`, 모듈 태그 `cxAccount`)를 적용해서, 계좌 콤보에 계좌가 들어가는 경로를 실측으로 추적했다.
- 실측 화면: IB101100, 컨트롤 `AN1A` (허용 유형 10,11,12,15,30,31,32,37,91)
- 줄 번호는 2026-11-30 작업본 기준이다. 수정하면 바뀔 수 있다.

## 2. 계좌가 들어오는 3가지 원천

| 원천 | 멤버 | 채우는 곳 | 시점 |
|---|---|---|---|
| 전체 계좌 | `m_arrAllAcc` | `Initialize` — `Variant(accountCC)` 파싱 + 필터 약 10종 + `IsFirstValidAcc`(유형) | 화면 열 때 |
| 그룹 계좌 | `m_arrGroupList` → `m_arrGroupAcc` | `OnTimer(TT_INIT)` → `QueryGroupList`(PIDOSETa 송신) → `OnMessage` TRKEY_GROUP → `ParseGroupList`; 드롭다운 시 `LoadGroupAcc`(IsValidAcc 필터) | 화면 열고 10ms 뒤 조회, **화면당 1회** |
| 최근 사용 계좌 | `m_arrHistoryAcc` | `LoadHistoryAcc` — `PopAccHistory()` = `Variant(popCC, "PP_SYM0")` (AXIS 전체 공용 메모리) + `IsValidAcc` | 열 때 / 저장 시 / 닫을 때 |

- 대리인 계좌는 `ParseSACMQ329` → `AddAcc`에서 `m_arrAllAcc`에 추가된다. 대리인 옵션(`m_nAgentType` = ITEM5/ITEM6)이 있는 맵에서만 동작한다.
- 부서가 `ACCNTDEPT.INI`의 DEPT(기본 811)와 같으면 `ReadAcc813` 경로를 탄다. 이 경우 히스토리 로드와 저장은 SKIP된다.

## 3. 직원 vs 고객 동작 비교

직원 여부는 `m_staff = IsNumber(m_strUser)` (`Initialize` 697줄)로 정한다. 로그인 ID가 숫자면 직원이다.

| 항목 | 고객 (`staff=0`) | 직원 (`staff=1`) |
|---|---|---|
| 버튼 그리기 (OnPaint) | 안 그림 (`sz = 0`) | 최근계좌 ▼ · G · 그룹메뉴 ▼ |
| 클릭 (OnLButtonDown) | 어디를 눌러도 `ShowAccountList(TRUE)` | 위치별로 3갈래 (§4) |
| 그룹 메뉴 (`ShowGroupList`) | **없음** | 있음 (전체 / 그룹들 / 계좌정보) |
| 최근 사용 계좌 드롭다운 | **볼 방법 없음** (저장·읽기는 내부에서 계속 함) | ① 삼각형 |
| PIDOSETa 응답 후 자동 선택 | 999 그룹이 있으면 자동 선택 | **자동 선택 안 함** (`no auto select`) → 0(전체)에서 시작 |
| 999 그룹이 없을 때 | 0 = 전체 (`m_arrAllAcc`) | 0 = 전체 |
| `IsValidAcc`의 "전체목록에 있는가" 검사 | 적용 (그룹은 전체목록을 **좁히기만** 함) | 생략 (dept 비교가 주석 처리돼 있어 유형 검사만 남음) |
| wrap(랩) 계좌 | wrap 불일치 계좌 제외 / 랩 컨트롤은 종합(00)만 | 랩 계좌를 종합계좌로 치환, 콤보에서 wrap 불일치 skip |
| 주문대리인 설정 (`!m_staff` 블록, 748줄) | 적용 | 생략 |
| 계좌 직접입력 후 이름 조회 TR (`QueryAccntCheck`) | 안 함 | 함 |

**요약**
- **고객**: 999 그룹이 있으면 999 그룹 계좌, 없으면 전체 계좌. 고객이 바꿀 수는 없다(맵 스크립트 `Group` 속성만 바꿀 수 있음).
- **직원**: 처음에는 전체 계좌. 그룹 메뉴에서 그룹을 고르고, G 버튼으로 그 그룹의 계좌를 본다.

## 4. 버튼 배치와 클릭 동작

직원 모드 화면이다.

```
[ 계좌입력칸 ][▼]   [ G ]   [▼]
              ①      ②      ③
```

| 버튼 | 호출 | 보이는 목록 | 끝에 붙는 항목 | 로그 첫 줄 |
|---|---|---|---|---|
| ① 입력칸 옆 삼각형 | `ShowAccountList(FALSE)` | 최근 사용 계좌 | "전체삭제" | `in group=[0] src=[history]` |
| ② G 버튼 | `ShowAccountList(TRUE)` | 선택 그룹 계좌, 선택이 0이면 전체 | 없음 | `in group=[1] src=[group]` / `src=[all]` |
| ③ 맨 오른쪽 삼각형 | `ShowGroupList()` | 그룹 메뉴 | — | `ShowGroupList in selectGroup=..` |

- ①의 "전체삭제"는 전체 계좌가 아니라 **히스토리 전부 삭제**(`DeleteAcc(-1)`)다. 로그로는 `combo=4 allDelete=1` = 계좌 3 + 전체삭제 1로 보인다.
- 고객은 버튼이 없고 컨트롤 전체가 ②처럼 동작한다.

## 5. 그룹 선택 규칙 (999 그룹)

`m_nSelectGroup` 값의 의미: **0 = 전체**, **1~N = 응답 순서 인덱스+1**. 그룹 아이디와는 무관하다.

값이 들어가는 곳은 세 군데뿐이다.

| 라인 | 코드 | 누가 |
|---|---|---|
| 290 | 생성자 `m_nSelectGroup(0)` | 공통 초기값 |
| 529 | `_SetGroup` 안 `m_nSelectGroup = ii + 1` | 고객 자동선택(3635) / 맵 스크립트 `Group` 속성(418 `DISP_PROPERTY_EX`) |
| 1987 | `ShowGroupList` 메뉴 선택 | 직원 |

고객 자동 선택 흐름 (`ParseGroupList` 끝):

```cpp
3581  if (pGp->m_strGroupID == GID_CLIENT)   // "999" — detect by group ID
3583      bFind_GID_CLIENT = true;
3633  if (bFind_GID_CLIENT && (!m_staff))
3635      _SetGroup(GID_CLIENT);             // select by group NAME == "999"
```

- **응답 순서와 무관**하다. 999가 몇 번째로 오든 그 위치를 찾아간다. 실측에서 999가 #0일 때 `selectGroup=1`이었다.
- 999가 없으면 아무도 값을 바꾸지 않아 0(전체)이 남고, `ShowAccountList`가 0을 "전체"(`m_arrAllAcc`)로 해석한다.
- 서버 응답 순서는 그룹 아이디 순이 아니다. 실측에서 아이디 2가 1보다 앞에 왔다. `seqn` 또는 IB0000A2 트리 순서로 추정한다.
- 그룹 계좌 캐시: `ShowAccountList`는 `m_pCombo->GetGroupKey() != m_nSelectGroup`일 때만 `LoadGroupAcc`를 다시 호출한다. 같은 그룹이면 `group cache key=.. -> reuse`.

## 6. 계좌 필터 (유형 · 전체목록 교집합)

- 유형: 계좌번호 4~5번째 자리를 `LoadAccountType`의 컨트롤별 허용 목록과 비교한다 (AN1A = 10,11,12,15,30,31,32,37,91 / AN99 = 00).
- `IsValidAcc(acc, ...)` = 유형 OK **AND** (`m_arrAllAcc`에 있음). 직원은 뒤 조건을 생략한다.
- 그래서 고객 화면에 보이는 계좌는 다음과 같다.
  - 999 그룹 있음: **999 그룹 ∩ 컨트롤 유형 ∩ 전체목록**
  - 999 그룹 없음: **전체목록 ∩ 컨트롤 유형**

실측 (고객, IB101100 AN1A):

| 단계 | 결과 |
|---|---|
| accountCC | 10개 → 4개 (00/51/53 유형 6개 제외) |
| 999 그룹 | 8개 → `LoadGroupAcc kept=3` |
| 콤보 | `added=3` — 001-10 계좌는 999 그룹에 없어서 **안 보임** (컨트롤 버그 아님) |

## 7. 그룹 데이터 출처 — IB0000A2 계좌그룹편집

- 전문: `PIDOSETA` (`h/group.h` `_gmid.xflg`: `'1'` 조회, `'2'` 저장). 그룹 레코드 `_group.xflg`: `I`/`U`/`D`.
- 저장 화면: `APPL/IB0000A2 - 계좌그룹편집/mapForm.cpp` (저장 1408, 조회 1339). 고객 모드(`m_bCustomer`, 316줄)가 따로 있다(비밀번호 입력·변경 숨김).
- `APPL/IB0000A4/MapWnd.cpp:904`에도 같은 저장 코드가 있다. 어떤 화면인지, 지금 쓰는지는 미확인.
- CX_Account는 조회만 한다. IB0000A2에서 저장한 내용은 **다음에 화면을 열 때** 반영된다(그룹 목록·메뉴는 화면당 1회 생성).
- 새 그룹은 아이디를 빈 값으로 저장한다(576줄). 아이디는 서버가 부여한다(실측: test=1, 123=2). IB0000A2에는 `"999"`를 만드는 코드가 없다. → **999는 서버가 만드는 고객 기본 그룹으로 추정**한다.
- 실측: IB0000A2에서 999 그룹 이름을 바꾸면 **새 아이디가 부여되고 999 그룹이 사라진다**(`findClient=0`). 계좌 구성도 저장한 대로 내려온다.

| 고객이 IB0000A2에서 하는 일 | 고객 CX_Account 콤보 영향 |
|---|---|
| 999 그룹 계좌 추가/삭제 | **있음** — 보이는 계좌가 바뀜 |
| 999 그룹 이름 변경 / 계좌 전부 삭제 | **있음** — 999 그룹 소멸 → 전체 계좌로 바뀜, 고객 스스로 복구 불가 |
| 다른 그룹 생성·편집 | 없음 (고객은 그룹을 선택할 수 없음). 다른 화면(IB871000 등)에서 쓰이는지는 미확인 |

## 8. 최근 사용 계좌(히스토리)

- 공용 저장소: `PushAccHistory`/`PopAccHistory` = `Variant(pushCC/popCC, "PP_SYM0")`. **AXIS 전체 화면이 공유**한다.
- 각 컨트롤은 `IsValidAcc`로 자기 유형만 골라 쓴다. 예: AN99 화면에서 쓴 00 유형 계좌는 AN1A에서 `type not in AN1A`로 빠진다(정상).
- INI 저장: `user\<id>\<id>.ini` `[AccountHistory]`, 키 = 컨트롤 이름(AN1A). `WriteAccountHistory`(암호화).
- 닫을 때 **두 번 저장**한다.
  1. `OnDestroy`가 메모리 `m_arrHistoryAcc`로 저장한다(`write#1`).
  2. `PushDeleteAccHistory()`를 호출한다. 이 화면에서 X로 지운 계좌(`m_arrDelectAcc`)를 공용 히스토리에서 **실제로 제거**한다(8.2).
  3. `SaveHistory()`가 공용 히스토리를 다시 읽고 걸러서 같은 키로 덮어쓴다(`write`).
- 고객은 히스토리 드롭다운을 볼 수 없지만 저장·읽기는 계속 일어난다.

### 8.1 언제 읽고 언제 저장하나 (2026-12-01 실측)

| 시점 | 동작 | 로그 |
|---|---|---|
| 화면 열기 | `Initialize` → `LoadHistoryAcc` | `pop/kept` (Initialize 아래 2칸) |
| TT_INIT 타이머 | `OnTimer`(3770)가 `LoadHistoryAcc` 직접 호출 → `SaveHistory` | `#1.T3 pop/kept`(들여쓰기 없음 — OnTimer에 SCOPE 없음), `#1.T4~T6` |
| 계좌 선택 | `OnComboSelChange` → `DeleteDeleteAccList(선택계좌)` → 마지막 저장 계좌와 다를 때만 `SaveHistory` | `pop/kept`, `write len` (같은 계좌 재선택이면 로그 없음) |
| ① 세모 클릭 | **다시 읽지 않는다.** 메모리 `m_arrHistoryAcc`를 그대로 표시 | `ShowAccountList` 앞에 `LoadHistoryAcc` 없음 |
| 닫기 | `OnDestroy` → `write#1` → `PushDeleteAccHistory` → `SaveHistory` | `destroy` ~ `write` |

- 다른 화면에서 계좌를 써도, 이미 열려 있는 화면의 ①에는 그 화면이 다음에 `SaveHistory`할 때까지 반영되지 않는다. 새로 연 화면은 바로 보인다(실측: 한 화면에서 3개 → 새 화면 3개).
- 히스토리가 0개이면 `SaveHistory`/`OnDestroy`는 **입력칸 계좌 1개**를 대신 INI에 쓴다(`history=0`인데 `len=23`).

### 8.2 삭제 2가지 (2026-12-01 실측)

| 삭제 | 경로 | 공용 히스토리 | 적용 범위 |
|---|---|---|---|
| **X (단건)** | `AccCombo::OnDeleteMouseButton` → `AddDeleteAccList` + `DeleteAcc(nSel)` | **그대로** (`pop=n kept=n-1`, `why=[user deleted]`로 걸러질 뿐) | 그 화면만. 다른 화면에는 계속 보임 → **화면을 닫을 때 `PushDeleteAccHistory`가 공용에서 제거해 확정** → 다시 열면 안 보임 |
| **전체삭제** | ① 목록의 "전체삭제" 선택 → `OnComboSelChange` → `DeleteAcc(-1)` | `PushDeleteAllAccHistory`로 **즉시 비움** | 모든 화면 (새로 연 화면 `pop=0`) |

- X로 지운 계좌를 G/전체에서 다시 선택하면 `DeleteDeleteAccList`가 삭제 목록에서 빼므로 히스토리에 다시 나온다(정상).
- 그룹 목록(②)·검색 모드에서는 X가 동작하지 않는다(`m_bGroup`, `m_bSearchType`).
- 고객은 ①이 없으므로 히스토리를 지울 수 없다.

## 9. 이번에 고친 버그

사용자가 직접 수정했고, 수정안 코드는 Claude가 제시했다.

| # | 위치 | 증상 | 수정 | 검증 |
|---|---|---|---|---|
| 1 | `_GetGroup` 511 | `GetAt(m_nSelectGroup)` — 인덱스+1을 그대로 사용. 999 선택 시 다른 그룹 이름 반환, 마지막 그룹이면 범위 초과 | `GetAt(m_nSelectGroup - 1)` | 코드 확인 (getter 사용 맵은 미조사) |
| 2 | `ShowGroupList` 1909/1932 | 그룹 메뉴에서 **ESC/바깥 클릭 시 "전체"로 초기화**. "전체" 메뉴 ID가 0이고 `TrackPopupMenu(TPM_RETURNCMD)`도 취소 시 0을 반환. 직원만 해당 | `#define GROUPMENU_ALL 9999`(96), "전체" ID 변경, `itmp==0`이면 cancel 로그 후 return, `GROUPMENU_ALL`이면 0으로 변환 | **실측 OK** (`cancel -> keep selectGroup=2`, G 버튼 `src=[group] count=[1]`) |

## 10. 업무 확인 필요 / 잠복 이슈

- **[업무]** 고객이 999 그룹 이름을 바꾸거나 계좌를 다 빼면 그 고객의 계좌 필터가 영구히 풀린다(전체 표시). 허용되는 동작인가?
- **[업무]** 999 그룹에 지금 화면 유형의 계좌가 하나도 없으면 고객 콤보가 **비어 버린다**(전체로 돌아가지 않음). 의도된 동작인가?
- **[업무]** 999 그룹을 서버가 언제 생성하는지(개설 시점 등).
- **[잠복]** 999 감지는 아이디, 선택은 이름으로 한다. 아이디 999이면서 이름이 다르면 감지는 되지만 선택은 안 된다 → 전체. IB0000A2 경로로는 발생하지 않음을 실측했다(이름 변경 시 아이디도 바뀜). 수정하려면 감지한 인덱스로 바로 선택하면 된다.
- **[잠복]** `ParseSACMQ329` 4120: `m_nAgentType < 0 && m_nAgentType > AGENT_ITEM8` → 항상 false (`||`가 맞음). 지금은 `AddAcc` switch default가 대신 걸러서 영향 없음.
- **[잠복·추정]** 직원 + 전체목록 + wrap 계좌일 때, 콤보는 wrap 불일치 계좌를 skip하는데 `DeleteAcc`는 콤보 인덱스로 `m_arrAllAcc.RemoveAt` → 다른 계좌가 지워질 수 있다. 테스트 계정은 `wrap=0`이라 미재현.
- **[잠복]** `PushDeleteAccHistory`는 `"계좌\t\t계좌명|"` 문자열을 `Replace`로 지운다. 공용 히스토리에 비밀번호 칸이 차 있거나 계좌명이 다르거나 마지막 항목이라 `|`가 없으면 지워지지 않는다. 실측(일반 케이스)에서는 지워졌다.
- **[낭비]** 전체삭제 시 `DeleteAcc(-1)` 안에서 `PushDeleteAllAccHistory`+`SaveHistory`를 하고, `OnComboSelChange`(2047~2049)가 둘 다 한 번 더 한다(로그 `write len=0` 2회). 결과 영향 없음.
- **[동작]** X 단건 삭제는 화면을 닫기 전까지 다른 화면에 반영되지 않는다(8.2). 설계상 동작으로 보이나 사용자 체감은 "지웠는데 다른 화면에 보임".
- **[정리]** 기존 `[ACCN] 1 [%s]` 로그가 히스토리를 평문으로 찍는다 → 배포 전 제거 또는 마스킹.

## 11. 로그 적용 위치와 읽는 법

형식: `[cxAccount][화면:컨트롤@인스턴스][<들여쓰기>함수:줄]<#요청.단계> 메시지`. 2026-12-01부터 `[함수:줄]` 블록은 최소 40칸(넘으면 10단위), `<#..>`는 12칸으로 채워 열이 맞는다(LogConvention 3절). 계좌번호는 `AccMaskLog`로 마스킹하고, 비밀번호·계좌명은 찍지 않는다.

| 함수 | BEGIN | 주요 로그 |
|---|---|---|
| `Initialize` | O | `in staff/dept/...`, accountCC `total/add/skip`, skip 사유 10종, `out all/history/groupList -> TT_INIT` |
| `IsFirstValidAcc` / `IsValidAcc` / `IsValidAccComplete` | — | false 사유 (`type not in AN1A`, `not in all list` ...) |
| `OnTimer` TT_INIT | 꼬리표 T | `timer=[TT_INIT] fired` |
| `QueryGroupList` | — | `-> PIDOSETa send sflag` |
| `OnMessage` TRKEY_GROUP | 꼬리표 R | `<< PIDOSETa okgb/size` |
| `ParseGroupList` | — | `group #n GROUP ID/name/nrec`, `add acc`, `kept`, `out ... -> _SetGroup / no auto select`, `selectGroup=` |
| `LoadGroupAcc` | — | skip, `group=[..] total kept` |
| `ShowAccountList` | O | SKIP, `group cache`, `in group/search/selectGroup/src/count`, `add #n`, `out added/combo/allDelete` |
| `ShowGroupList` | O | `in selectGroup`, SKIP, `cancel -> keep`, `ret=.. (0=all) a -> b`, `-> account info` |
| `LoadHistoryAcc` | — | SKIP, `pop/kept` |
| `SaveHistory` | — | SKIP, `in sort/history/destroy`, `write key/len` |
| `OnDestroy` | O | `destroy history`, `write#1`, `PushDeleteAccHistory -> SaveHistory` |
| `AddAcc` | — | `agent skip` (권한/already valid/유형 — 유형 skip 로그는 미적용), `agent add` |
| `DeleteAcc` | O | `in index/...`, `out src/remain` |

읽는 법:
- 들여쓰기 2칸 = 호출 깊이 1. 자식 줄이 먼저 찍히고, 부모의 결과 줄은 그 아래에 찍힌다.
- `@n`이 다르면 다른 화면/인스턴스다. 예: 닫히는 이전 화면의 줄이 섞여 들어온다.
- `#n.Tk`는 타이머, `#n.Rk`는 TR 응답이다. 요청 번호가 건너뛰면 BEGIN은 했지만 줄을 찍지 않은 호출이 있었다는 뜻이다.

## 12. 테스트 방법 (직원 강제 모드)

- `StdAfx.h`: `#define DF_TEST_STAFF` (기존 `DF_TEST_MODE`는 편집모드·검사생략 등 부수효과가 커서 별도로 둠)
- `AccountCtrl.cpp` 703: `m_staff = true;`, 805: `TEST force staff=1` 로그
- **배포 전 반드시 `DF_TEST_STAFF` 주석 처리** (켜져 있으면 고객도 직원처럼 동작)

ESC 버그 시나리오 (수정 후 기대값):

| # | 동작 | 기대 로그 |
|---|---|---|
| 1 | ② G | `src=[all] count=[4]` |
| 2 | ③ → test | `ret=2 ... 0 -> 2` |
| 3 | ② G | `LoadGroupAcc group=[test] kept=..` → `src=[group]` |
| 4 | ③ → ESC | `group menu cancel -> keep selectGroup=2` |
| 5 | ② G | `group cache key=2 -> reuse` → `src=[group]` |
| 6 | ③ → 전체 | `ret=0 (0=all) 2 -> 0` (미확인) |

히스토리 시나리오 (2026-12-01 실측):

| # | 동작 | 결과 로그 | 판정 |
|---|---|---|---|
| H1 | 화면 열기 | `LoadHistoryAcc pop=2 kept=2` → `out history=2` | OK |
| H2 | ① | `src=[history] count=[2]` → `combo=3 allDelete=1` | OK |
| H3 | ①에서 X | `DeleteAcc in index=0 history=1` → `out remain=0` → `user deleted` → `pop=1 kept=0` | 이 화면만 숨김 |
| H3' | 다른 화면 ① | 지운 계좌 그대로 보임 | 화면별 |
| H5 | 전체삭제 | `index=-1` → `pop=0` → `write len=0` ×2 | 공용까지 비움 |
| H6 | 새 화면 열기 | `pop=0 kept=0` | 전체삭제는 전 화면 적용 |
| H7/H8 | X 삭제 → 닫기 → 다시 열기 | 지운 계좌 안 보임 | 닫을 때 확정 |
