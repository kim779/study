# DataGuard 플랫폼 적용 안내 (axWizard)

## 목차

- [1. 개요](#1-개요)
- [2. 전달 파일](#2-전달-파일)
- [3. 적용 위치 요약](#3-적용-위치-요약)
- [4. 적용 방법](#4-적용-방법)
  - [4.1 Guard.h](#41-guardh)
  - [4.2 Guard.cpp — 로드](#42-guardcpp--로드)
  - [4.3 Guard.cpp — 로그인 정보 등록](#43-guardcpp--로그인-정보-등록)
  - [4.4 Guard.cpp — 계좌 등록·삭제](#44-guardcpp--계좌-등록삭제)
  - [4.5 Stream.cpp — 송신 검사](#45-streamcpp--송신-검사)
- [5. 동작 방식](#5-동작-방식)
- [6. 배포](#6-배포)
- [7. 적용 확인](#7-적용-확인)
- [8. 자주 묻는 것](#8-자주-묻는-것)

---

## 1. 개요

HTS 송신 데이터를 메모리에서 바꿔 다른 사람의 개인정보를 조회하는 공격을 막는 모듈입니다.

- 로그인한 사용자의 **계좌·ID·주민번호·전화번호**를 DataGuard.dll에 등록해 둡니다.
- 맵이 서비스를 보내기 직전(암호화 전)에 송신 데이터 안의 값이 **로그인한 사용자 본인 값인지** 확인합니다.
- 어떤 서비스의 어떤 위치를 검사할지는 **DLL 안의 규칙**이 정합니다. 서비스가 늘거나 줄어도 플랫폼은 다시 고칠 필요가 없습니다.
- **직원 로그인**(로그인 ID가 전부 숫자)은 DLL이 알아서 검사하지 않습니다. 플랫폼에서 따로 할 일이 없습니다.
- 자동 판정이 맞지 않는 경우(예: 영문이 섞인 직원 ID)에는 플랫폼이 `SetUserType()`으로 직원·고객을 직접 지정할 수 있습니다(선택, DLL v3부터).

플랫폼에서 할 일은 **헤더 include, 멤버 1개, 호출 9곳**입니다. 우리 로그 체계(axlog)는 쓰지 않습니다.

## 2. 전달 파일

| 파일 | 위치 | 설명 |
|---|---|---|
| `DataGuardApi.h` | `h\` | DLL과 주고받는 C 인터페이스 정의. 직접 쓸 일은 없음 |
| `DataGuardClient.h` | `h\` | 플랫폼용 클래스 `CDataGuard`. **헤더만 있어서 vcxproj 수정 불필요** |
| `DataGuard.dll` | 실행 폴더(axis.exe와 같은 폴더) | 규칙과 검사 로직 |

`DataGuardClient.h`가 `DataGuardApi.h`를 include하므로 플랫폼 소스에서는 `DataGuardClient.h`만 include하면 됩니다.

## 3. 적용 위치 요약

`Wizard_test`(=`Wizard_20240827`) 기준입니다. 정확한 위치는 4장의 앞뒤 코드로 찾아 주십시오.

| # | 파일 | 함수 | 추가 코드 |
|---|---|---|---|
| 1 | Guard.h | — | `#include "../h/DataGuardClient.h"` |
| 2 | Guard.h | class CGuard | `CDataGuard m_dg;` |
| 3 | Guard.cpp | `Initial()` | `m_dg.Load();` |
| 4 | Guard.cpp | `Sign()` signON | ID·주민번호·전화번호 등록 3줄 |
| (4-1) | Guard.cpp | `Sign()` signON | (선택) `m_dg.SetUserType(...)` — [4.3](#43-guardcpp--로그인-정보-등록) 참고 |
| 5 | Guard.cpp | `AddRegistry(datB, datL, dns)` regK_ACCNO | `m_dg.Add(DG_ACCOUNT, name);` |
| 6 | Guard.cpp | `RemoveRegistry()` | `m_dg.Clear();` |
| 7 | Guard.cpp | `SetAccounts()` 삭제 | `m_dg.Remove(DG_ACCOUNT, entry);` |
| 8 | Guard.cpp | `SetAccounts()` 추가 | `m_dg.Add(DG_ACCOUNT, keys);` |
| 9 | Guard.cpp | `AddRegistry(datB, datL, cbonly)` | `m_dg.ClearKind(DG_ACCOUNT);` |
| 10 | Stream.cpp | `MakeStream(screen, trx)` | 송신 검사 6줄 |

소멸자는 고칠 필요가 없습니다. `CDataGuard`가 소멸될 때 DLL을 해제합니다.

## 4. 적용 방법

### 4.1 Guard.h

include 목록 끝(`#include "encrypt/lz4.h"` 아래)에 추가합니다.

```cpp
#include "../h/DataGuardClient.h"
```

`class CGuard`의 public 멤버(예: `void SetAccounts(CString entry);` 근처)에 추가합니다.

```cpp
	CDataGuard	m_dg;		// DataGuard.dll (no-op when the DLL is missing)
```

### 4.2 Guard.cpp — 로드

`Initial()`에서 `m_sock->CreateControl(...)` 바로 위에 추가합니다.

```cpp
	m_dg.Load();		// DataGuard.dll in the exe folder
```

DLL이 없어도 실패하지 않습니다. 결과는 `OutputDebugString`으로 `[DG] load OK ...` 또는 `[DG] load FAILED ... -> fail-open`이 남습니다.

### 4.3 Guard.cpp — 로그인 정보 등록

`Sign()`의 `case signON:`에서 `AddRegistry(&signB[idx], signL-idx, dns);` 바로 아래에 추가합니다.

```cpp
	case signON:
		m_status |= WS_SIGN;
		RemoveRegistry();
		AddRegistry(&signB[idx], signL-idx, dns);
		m_dg.AddField(DG_USERID, signR->sign, sizeof(signR->sign));		// login id
		m_dg.AddTab(DG_JUNO,  signR->infox, sizeof(signR->infox), 7);	// infox tab field 7
		m_dg.AddTab(DG_PHONE, signR->infox, sizeof(signR->infox), 0 /* TBD */);
		break;
```

- 순서가 중요합니다. `RemoveRegistry()`가 이전 세션 값을 지운 **뒤에** 등록해야 합니다.
- 전화번호 줄의 필드 번호는 **확정 후 다시 안내**합니다. 그 전까지는 이 줄을 빼 두십시오.
- 값 앞뒤 공백·NUL 정리, 빈 값 무시는 클래스가 합니다.

**(선택) 직원·고객 직접 지정 — `SetUserType()`**

기본은 DLL이 로그인 ID로 판정합니다(전부 숫자 = 직원 → 검사 안 함). 플랫폼이 직원 여부를 더 정확히 알고 있을 때만 위 등록 줄 **아래**에 추가합니다.

```cpp
		m_dg.SetUserType(isStaff ? DG_USER_STAFF : DG_USER_CUSTOMER);	// optional
```

| 값 | 의미 |
|---|---|
| `DG_USER_AUTO` (0) | 기본값. 로그인 ID로 자동 판정 |
| `DG_USER_CUSTOMER` (1) | 고객으로 고정 → 검사함 (숫자 ID여도) |
| `DG_USER_STAFF` (2) | 직원으로 고정 → 검사 안 함 |

- 지정값이 자동 판정보다 우선합니다.
- `Clear()`(= `RemoveRegistry()`)가 지정값을 `DG_USER_AUTO`로 되돌립니다. 그래서 **반드시 `RemoveRegistry()` 뒤에** 호출합니다. 앞에서 부르면 지워집니다. 로그아웃 후 다른 사용자가 로그인해도 이전 지정값이 남지 않습니다.
- DLL v2 이하에서는 아무 동작도 하지 않습니다(자동 판정만 동작).

### 4.4 Guard.cpp — 계좌 등록·삭제

**`AddRegistry(char* datB, int datL, CString& dns)`**: `case regK_ACCNO:` 안, `m_accno.Add(name);` 아래

```cpp
				m_accno.Add(name);
				m_dg.Add(DG_ACCOUNT, name);
```

**`RemoveRegistry()`**: `m_account.RemoveAll();` 아래

```cpp
	m_combo.RemoveAll();
	m_account.RemoveAll();
	m_dg.Clear();
```

**`SetAccounts(CString entry)`** 삭제 분기: `m_account.RemoveKey(entry);` 아래

```cpp
		m_account.RemoveKey(entry);
		m_dg.Remove(DG_ACCOUNT, entry);
```

**`SetAccounts(CString entry)`** 추가 분기: `m_account.SetAt(keys, tmps);` 아래

```cpp
		m_account.SetAt(keys, tmps);
		m_dg.Add(DG_ACCOUNT, keys);
```

**`AddRegistry(char* datB, int datL, bool cbonly)`**: `m_account.RemoveAll();` 아래 (cbonly 분기가 아닌 쪽)

```cpp
	m_accno.RemoveAll();
	m_account.RemoveAll();
	m_dg.ClearKind(DG_ACCOUNT);
	AddRegistry(datB, datL, string);
```

계좌 재조회 때는 계좌만 지우고 다시 등록합니다. ID·주민번호는 유지됩니다.

### 4.5 Stream.cpp — 송신 검사

`MakeStream(CScreen* screen, CString trx)`에서 **공동인증 블록(`OP_CERTIFY`)과 암호화 블록(`OP_ENC`) 사이**에 추가합니다. 반드시 **암호화 전**이어야 합니다.

```cpp
		axisH->auxs |= auxsCA;
	}

	if (screen->m_mapH->typeH == TH_LEDGER
		&& m_guard->m_dg.CheckSend(&m_sndB[m_sndL], axisL) == DG_BLOCK)
	{
		m_sndL -= L_axisH;		// drop this screen from the send buffer
		SetGuide(screen, "Data verification failed.");
		return;
	}

	if (!(m_guard->m_term & flagENX) && screen->m_mapH->options & OP_ENC)
	{
```

- `CheckSend()`는 ledger를 포함한 송신 데이터 전체를 넘겨받아, DLL 규칙에 정해진 위치(주로 ledger 뒤 입력 데이터)를 검사합니다.
- 서비스코드는 클래스가 ledger 헤더(offset 12)에서 직접 읽습니다. 플랫폼은 `ledger.h`를 include하지 않아도 됩니다.
- 차단되면 그 화면만 송신 버퍼에서 빠지고 화면에 안내 문구가 표시됩니다. 응답 대기 상태로 멈추지 않습니다.
- 안내 문구는 업무와 협의해서 바꿔도 됩니다.

## 5. 동작 방식

- **DLL이 없거나 로드에 실패하면** 모든 호출이 아무 일도 하지 않고, 검사는 항상 통과입니다(fail-open). 기존 동작과 같아집니다.
- **검사 대상이 아닌 서비스**는 바로 통과합니다. 대상 서비스와 검사 위치는 DLL 규칙이 정합니다.
- **결과는 3가지**입니다: `DG_PASS`(통과), `DG_LOG`(불일치, 기록만 하고 통과), `DG_BLOCK`(불일치, 차단). 서비스·필드별로 LOG/BLOCK을 DLL에서 정하므로 처음에는 LOG로 운영하다가 BLOCK으로 전환할 수 있습니다.
- **직원 로그인**(로그인 ID 전부 숫자)은 DLL이 검사를 건너뜁니다. `SetUserType()`으로 지정하면 그 값이 우선합니다.
- 등록한 값은 DLL 안에 **해시로만** 저장됩니다(실행마다 다른 salt + SHA-256). 원문은 남지 않습니다.
- DLL 인터페이스는 **끝에만 추가**하는 방식이라, 클래스와 DLL 버전이 달라도 기존 기능은 계속 동작합니다.

## 6. 배포

| 상황 | 배포 대상 |
|---|---|
| 최초 적용 | axWizard.ocx(이번 수정) + `DataGuard.dll` |
| 서비스 추가·삭제, 검사 위치·LOG/BLOCK 변경 | **`DataGuard.dll`만** |
| 검사 항목 추가(예: 새 개인정보 종류) | `DataGuard.dll` + 플랫폼 등록 코드 1줄 (별도 안내) |

- 어느 쪽을 먼저 배포해도 장애는 나지 않습니다. 둘 다 새 버전이어야 검사가 켜집니다.
- `DataGuard.dll`은 axis.exe와 같은 폴더에 둡니다.

## 7. 적용 확인

DebugView(또는 우리 로그)로 확인합니다.

1. 실행: `[DG] load OK path=...\DataGuard.dll ver=3`
2. `DataGuard.dll`을 빼고 실행: `[DG] load FAILED ... -> fail-open`, 로그인·조회·주문 정상
3. 고객 ID로 로그인 후 검사 대상 서비스 조회: 정상 조회. DLL 로그에 `own=1`
4. 직원(사번) ID로 로그인: 정상 업무. DLL 로그에 `[DG] login staffAuto=1 type=0 -> check OFF`
5. (`SetUserType` 적용 시) 로그인 직후 DLL 로그에 `[DG] user type=1|2 staffAuto=... -> check ON|OFF`

## 8. 자주 묻는 것

**Q. 기존 플랫폼 코드에 `if (DLL 로드됨)` 같은 분기가 필요한가요?**
필요 없습니다. DLL이 없으면 `CDataGuard`의 모든 메서드가 그냥 반환합니다.

**Q. 검사 위치를 axsock(송신 마지막 단계)으로 옮길 수 없나요?**
axsock에 도착할 때는 이미 암호화된 데이터라 내용을 볼 수 없습니다. 평문을 볼 수 있는 마지막 지점이 Stream.cpp의 암호화 직전입니다.

**Q. 직원이 고객 계좌로 주문을 내면 막히나요?**
아닙니다. 직원으로 판정되면 아이디·계좌·주민번호 모두 검사하지 않고 통과합니다. 직원 ID가 숫자만이 아니라면 `SetUserType(DG_USER_STAFF)`로 지정해 주십시오.

**Q. 직원 여부를 송신 데이터(ledger의 단말 구분)로 판단하면 안 되나요?**
송신 데이터는 변조 대상이라, 그 값으로 예외를 주면 공격자가 값을 바꿔 검사를 피할 수 있습니다. 서버 로그인 응답(signON)에서 받은 정보로 판단해야 합니다.

**Q. DLL과 헤더 버전이 다르면 어떻게 되나요?**
새 헤더 + 옛 DLL이면 새 메서드(`ClearKind`, `SetUserType` 등)만 아무 일도 하지 않고 나머지는 정상입니다. 옛 헤더 + 새 DLL도 정상입니다.

**Q. 계좌 비밀번호도 등록하나요?**
아닙니다. 계좌번호만 등록합니다.

**Q. 로그는 어디에 남나요?**
플랫폼 쪽은 로드 결과만 남깁니다. 검사 로그는 DataGuard.dll이 남깁니다. 둘 다 `OutputDebugString`이라 DebugView로 봅니다. 운영 빌드의 DLL은 개인정보를 가려서 남깁니다(계좌는 끝 4자리만, 주민번호·전화번호는 표시 안 함).
