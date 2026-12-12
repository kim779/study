---
project: ibks
category: guide
status: 작성됨
updated: 2026-12-06
---

# DataGuard 적용 안내 (axWizard 플랫폼 개발자용)

## 목차

- [1. 무엇을 하는 모듈인가](#1-무엇을-하는-모듈인가)
- [2. 준비 — 파일 2개](#2-준비--파일-2개)
- [3. 전체 흐름](#3-전체-흐름)
- [4. 호출 위치 9곳](#4-호출-위치-9곳)
- [5. 동작 규칙 (알아둘 것)](#5-동작-규칙-알아둘-것)
- [6. 확인 방법 (DebugView 로그)](#6-확인-방법-debugview-로그)
- [7. 배포](#7-배포)
- [8. 플랫폼에서 하지 않는 일](#8-플랫폼에서-하지-않는-일)

---

## 1. 무엇을 하는 모듈인가

TR을 서버로 보내기 직전(암호화 전)에, 전문 안의 **계좌번호·로그인 ID·주민번호**가 **지금 로그인한 사용자 본인의 것인지** 확인합니다. 화면이 남의 계좌나 남의 주민번호를 실어 보내는 것을 잡아내는 용도입니다.

- 검사 로직과 "어떤 서비스의 몇 번째 바이트를 볼지"(규칙)는 전부 **`DataGuard.dll`** 안에 있습니다.
- axWizard가 할 일은 두 가지뿐입니다.
  1. 로그인할 때와 계좌가 바뀔 때 **본인 값을 DLL에 알려 준다**(세션 등록).
  2. 원장 TR을 보내기 직전에 **`Check()`를 부르고, 결과가 BLOCK이면 보내지 않는다**.
- DLL은 값을 해시로만 보관합니다. 평문 계좌·주민번호를 메모리에 남기지 않습니다.

---

## 2. 준비 — 파일 2개

| 파일 | 위치 | 설명 |
|---|---|---|
| `DataGuardApi.h` | `ibks/h/` | DLL과 주고받는 C 인터페이스, 상수(`DG_ACCOUNT` 등) |
| `DataGuardClient.h` | `ibks/h/` | **헤더 전용 래퍼 클래스 `CDataGuard`**. 이것만 include하면 됩니다. lib 링크·vcxproj 설정 불필요 |

`CDataGuard`가 해 주는 것:
- `LoadLibrary` / `GetProcAddress` 처리
- **DLL이 없거나 버전이 안 맞으면 모든 함수가 아무것도 안 하고 `Check()`는 `DG_PASS`** (fail-open). 그래서 호출하는 쪽에 `if (loaded)` 같은 검사가 필요 없습니다.
- 고정폭 필드(NUL/공백 패딩)와 탭 구분 필드에서 값 꺼내기(`AddField`, `AddTab`)

| 함수 | 용도 |
|---|---|
| `Load()` | 시작 시 1회. exe 폴더의 `DataGuard.dll` 로드 |
| `Add(kind, value)` | 본인 값 등록 (앞뒤 공백 자동 제거, 빈 값 무시) |
| `AddField(kind, p, n)` | 고정폭 필드에서 꺼내서 등록 (예: `_signR.sign`) |
| `AddTab(kind, p, n, index)` | 고정폭 필드 안의 탭 구분 index번째 값 등록 (예: `_signR.infox`) |
| `Remove(kind, value)` | 값 하나 삭제 |
| `Clear()` | 전부 삭제 (로그아웃·재로그인) |
| `ClearKind(kind)` | 한 종류만 삭제 (계좌 목록 재수신) |
| `Check(svc, data, len)` | 송신 전 검사. `DG_PASS` / `DG_LOG` / `DG_BLOCK` |

---

## 3. 전체 흐름

```mermaid
flowchart TD
    A["CGuard::Initial<br/>m_dg.Load()"] --> B["로그인 응답<br/>CGuard::Sign (signON)"]
    B --> C["RemoveRegistry → m_dg.Clear()"]
    C --> D["AddRegistry(..., dns)<br/>계좌마다 m_dg.Add(DG_ACCOUNT)"]
    D --> E["m_dg.AddField(DG_USERID, sign)<br/>m_dg.AddTab(DG_JUNO, infox, 7)"]
    E --> F{"세션 중 계좌 변경?"}
    F -->|"saveACC → SetAccounts"| G["m_dg.Add / m_dg.Remove(DG_ACCOUNT)"]
    F -->|"accountDLL / setACCB → AddRegistry(datB,datL,cbonly)"| H["m_dg.ClearKind(DG_ACCOUNT)<br/>→ AddRegistry가 다시 Add"]
    E --> S["화면 Send → CStream::MakeStream"]
    G --> S
    H --> S
    S --> K{"TH_LEDGER 맵?"}
    K -->|No| X["검사 없이 송신"]
    K -->|Yes| L["m_dg.Check(svcd, body, len)"]
    L -->|"DG_PASS / DG_LOG"| Y["암호화(Xecure) → 송신"]
    L -->|DG_BLOCK| Z["송신 취소<br/>SetGuide 안내"]
```

---

## 4. 호출 위치 9곳

아래는 현재 우리 `ibks/Wizard`에 적용된 코드 그대로입니다. 플랫폼 소스에서 같은 함수를 찾아 같은 자리에 넣으면 됩니다.

### ① 선언 — `Guard.h`

```cpp
#include "../h/DataGuardClient.h"
...
class CGuard
{
	...
	CDataGuard	m_dg;
};
```
소멸자에서 따로 해제할 필요 없습니다(`CDataGuard` 소멸자가 `FreeLibrary`).

### ② 로드 — `CGuard::Initial()`

```cpp
	m_dg.Load();	// DataGuard.dll next to the exe. missing -> fail-open
```
소켓 컨트롤 생성 전 등, 세션 시작 시 한 번이면 됩니다.

### ③ 로그인 성공 — `CGuard::Sign()` 의 `case signON`

```cpp
	case signON:
		m_status |= WS_SIGN;
		RemoveRegistry();				// ④ m_dg.Clear() 포함
		AddRegistry(&signB[idx], signL-idx, dns);	// ⑤ 계좌 등록
		m_dg.AddField(DG_USERID, signR->sign, sizeof(signR->sign));
		m_dg.AddTab(DG_JUNO, signR->infox, sizeof(signR->infox), 7);
		break;
```
- **순서 중요:** `RemoveRegistry()`(이전 세션 삭제) → `AddRegistry()`(계좌) → ID·주민번호. 거꾸로 하면 방금 넣은 값이 지워집니다.
- `DG_USERID`는 로그인 ID입니다. DLL은 이 값으로 **직원 여부(전부 숫자 = 사번)**도 판단합니다(5절).
- `infox`의 탭 구분 7번째 항목이 주민번호입니다. `infox`에는 개인정보가 많으니 **로그로 찍지 마세요**.

### ④ 세션 초기화 — `CGuard::RemoveRegistry()`

```cpp
void CGuard::RemoveRegistry()
{
	m_combo.RemoveAll();
	m_account.RemoveAll();
	m_accno.RemoveAll();
	m_stock_accs.Empty();
	m_future_accs.Empty();
	m_dg.Clear();
}
```
로그인·로그아웃(`signOX`) 때 이미 호출되는 함수이므로 마지막 줄만 추가합니다.

### ⑤ 로그인 계좌 등록 — `CGuard::AddRegistry(char* datB, int datL, CString& dns)` 의 `regK_ACCNO`

```cpp
				lz4enc(entry);
				m_account.SetAt(name, entry);
				m_accno.Add(name);
				m_dg.Add(DG_ACCOUNT, name);	// name = account no. (password part is NOT passed)
```
**계좌번호(`name`)만** 넘깁니다. 비밀번호(`entry`)는 넘기지 않습니다.

### ⑥⑦ 화면에서 계좌 추가·삭제 — `CGuard::SetAccounts(CString entry)` (`saveACC`)

```cpp
	if (idx == -1)			// delete
	{
		...
		m_account.RemoveKey(entry);
		m_dg.Remove(DG_ACCOUNT, entry);		// ⑥
	}
	else				// add / update
	{
		...
		m_account.SetAt(keys, tmps);
		m_dg.Add(DG_ACCOUNT, keys.GetString());	// ⑦ keys = account no.
	}
```

### ⑧ 계좌 목록 재수신 — `CGuard::AddRegistry(char* datB, int datL, bool cbonly)` (`accountDLL`, `setACCB`)

```cpp
	if (cbonly)
	{
		m_combo.RemoveAll();
		AddRegistry(datB, datL, string);
		return;				// combo only: accounts unchanged -> no DataGuard call
	}
	m_accno.RemoveAll();
	m_account.RemoveAll();
	m_dg.ClearKind(DG_ACCOUNT);		// ⑧ accounts only. keep USERID / JUNO
	AddRegistry(datB, datL, string);	// ⑤ registers accounts again
```
`Clear()`가 아니라 **`ClearKind(DG_ACCOUNT)`**입니다. `Clear()`를 쓰면 로그인 ID·주민번호까지 지워져 이후 검사가 전부 건너뛰어집니다.

### ⑨ 송신 전 검사 — `CStream::MakeStream(CScreen*, CString)`

`GetDataNRM`/`GetDataOOP` 등으로 본문을 조립하고 `OP_CERTIFY` 서명까지 끝난 뒤, **`Xecure(DI_ENC)` 암호화 전**에 넣습니다.

```cpp
	if (screen->m_mapH->typeH == TH_LEDGER && axisL >= (int)L_ledgerH)
	{
		const struct _ledgerH* lg = (const struct _ledgerH*)&m_sndB[m_sndL];
		if (m_guard->m_dg.Check(lg->svcd, &m_sndB[m_sndL], axisL) == DG_BLOCK)
		{
			m_sndL -= L_axisH;		// drop this screen's _axisH header too
			SetGuide(screen, "Data verification failed.");
			return;
		}
	}

	// ... then FDS / Xecure(DI_ENC) / send as before
```
- **넘기는 데이터:** `&m_sndB[m_sndL]` = 원장(384바이트)부터 시작하는 **평문 본문**, `axisL` = 그 길이. `_axisH` 헤더(24바이트)는 포함하지 않습니다.
- **`svc`:** 원장의 `svcd` 8바이트 그대로 (NUL로 안 끝나도 됨).
- **BLOCK일 때 `m_sndL -= L_axisH` 필수.** 빠뜨리면 이미 써 둔 헤더 24바이트만 서버로 나갑니다(`InStream`이 `m_sndL > 0`이면 `RouteTR` 호출).
- `DG_LOG`는 DLL이 로그만 남긴 것이므로 그대로 송신합니다.

---

## 5. 동작 규칙 (알아둘 것)

| 상황 | DLL 동작 |
|---|---|
| `DataGuard.dll` 없음 / 옛 버전 | 아무것도 안 함, `Check()` = `DG_PASS` (fail-open) |
| 규칙에 없는 서비스 | 공통 검사(원장 `usid` = 로그인 ID)만, 불일치 시 `DG_LOG` |
| 규칙에 있는 서비스 | 규칙의 필드(offset/길이/종류)를 세션 값과 비교. 불일치 시 규칙의 mode(`DG_LOG`/`DG_BLOCK`) |
| 그 종류 값이 세션에 없음 (로그인 전 등) | 그 필드는 건너뜀 (`[DG][Skip] reason=no-session`) — 전 고객 차단 방지 |
| 전문이 규칙 offset보다 짧음 | 건너뜀 (`reason=range`) |
| 직원 로그인 (로그인 ID가 전부 숫자) | 모든 검사 `DG_PASS` (직원은 고객 데이터를 다룸) |
| 원장 `svcd`가 공백 | 공통 검사 생략 (원장을 채우지 않는 정보성 TR) |

값 비교는 영문·숫자만 남겨서 합니다. `001-00-014444`와 `00100014444`는 같은 값입니다.

---

## 6. 확인 방법 (DebugView 로그)

필터: `[DG]`

| 시점 | 기대 로그 |
|---|---|
| 시작 | `[DG] load OK path=...\DataGuard.dll ver=2`, `[DG] GetApi request=1 dll=2 -> OK`, `[DG] rules=N fields=M` |
| DLL 없을 때 | `[DG] load FAILED path=... err=126 -> fail-open` |
| 로그인 | `[DG] session clear`, `[DG] login staff=0 -> check ON` (사번이면 `staff=1 -> check OFF`) |
| 계좌 재수신 | `[DG] session clear kind=1 count=N` |
| 규칙 서비스 송신 | `[DG][Check] TR=SACMT289 dir=0 off=390 kind=3 vlen=13 val=- own=1 mode=1` |

`[DG][Check]`의 `own=1`은 본인 값, `own=0`은 불일치입니다. `mode=1`은 LOG, `mode=2`는 BLOCK. 계좌는 `val=*******1744`처럼 끝 4자리만, 그 외 종류는 `val=-`로 값을 찍지 않습니다.

실측 예 (2026-12-06, 테스트 맵, SACMT289):
- 본인 주민번호·본인 계좌 → 둘 다 `own=1`
- 남의 계좌 → `kind=1 vlen=9 val=*****4321 own=0 mode=1`

---

## 7. 배포

- **`axWizard.ocx`와 `DataGuard.dll`을 반드시 같이 배포**합니다. 새 ocx만 나가고 DLL이 없거나 옛 DLL이면 fail-open으로 검사가 전부 꺼진 상태로 동작합니다(장애는 아니지만 보호도 안 됨). 옛 ocx + 새 DLL은 정상입니다(DLL을 안 부를 뿐).
- `DataGuard.dll` 위치: exe와 같은 폴더.
- 32비트(Win32) 빌드.

---

## 8. 플랫폼에서 하지 않는 일

- **규칙(어떤 서비스의 어느 필드를 볼지) 추가·변경은 DLL 쪽(`DataGuard/Rules.h`, `TrLayout.h`)에서만** 합니다. axWizard는 다시 빌드할 필요 없이 DLL만 교체하면 됩니다.
- 검사 결과에 따른 추가 처리(화면별 안내 등)는 지금 범위가 아닙니다. BLOCK일 때 송신 취소와 안내 한 줄만 합니다.
- 현재 검사 대상은 `CStream::MakeStream`의 **원장(`TH_LEDGER`) 맵 송신**뿐입니다. CTRL/DLL 화면/`ServiceEx` 송신 경로는 2차 범위입니다.
