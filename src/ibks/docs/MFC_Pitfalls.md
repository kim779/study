---
project: ibks
category: knowledge
status: 누적 중
updated: 2026-12-27
---

# MFC / C++ 오류 사례집

## 목차

- [문서 목적](#문서-목적)
- [빠른 진단표](#빠른-진단표)
- [1. CHtmlView(CView) 직접 delete → 이중 해제](#1-chtmlviewcview-직접-delete--이중-해제)
- [2. 같은 이름의 구조체 두 개 → 엉뚱한 소멸자 (ODR 위반)](#2-같은-이름의-구조체-두-개--엉뚱한-소멸자-odr-위반)
- [3. new[] 로 만들고 delete 로 지움](#3-new-로-만들고-delete-로-지움)
- [4. OnPaint에서 로드 실패한 비트맵(NULL) 사용](#4-onpaint에서-로드-실패한-비트맵null-사용)
- [5. 덤프 처리기의 AfxMessageBox가 "죽은 뒤에도 계속 도는" 착시를 만든다](#5-덤프-처리기의-afxmessagebox가-죽은-뒤에도-계속-도는-착시를-만든다)
- [6. DLL 의존 모듈 이름의 d 접미사](#6-dll-의존-모듈-이름의-d-접미사)
- [덤프 분석 방법 (cdb 없는 PC)](#덤프-분석-방법-cdb-없는-pc)
- [관련 문서](#관련-문서)

---

## 문서 목적

실제로 겪은 MFC/C++ 오류를 **증상 → 원인 → 수정 → 찾는 법** 순서로 모은다. 컴파일러가 경고하지 않고, 죽는 위치와 원인 위치가 멀어서 찾기 어려웠던 것 위주. 새 사례는 번호를 이어 붙인다.

---

## 빠른 진단표

| 증상 | 먼저 의심할 것 | 절 |
|---|---|---|
| 창을 닫고 몇 초~수십 초 뒤 `mfc140.dll` 안에서 접근 위반, 위치가 매번 비슷 | 이미 해제된 객체를 또 해제(힙 손상) | 1 |
| 프로그램 **종료 시** 전역 객체 소멸자(`??__F...`)에서 이상한 주소 접근 | 같은 이름의 구조체/클래스 중복 정의 | 2 |
| 크래시 주소가 `0x40000001`처럼 "플래그 값 같은" 숫자 | 다른 타입의 멤버(정수/플래그)를 포인터로 읽음 | 2 |
| 리소스 파일 없는 PC에서만 화면 열 때 죽음 | 로드 실패(NULL) 검사 없는 그리기 코드 | 4 |
| 덤프는 생겼는데 로그는 한참 더 진행됨 | 덤프 처리기의 메시지 상자가 메시지 루프를 돌림 | 5 |
| `LoadLibrary` 오류 126 | 의존 DLL 누락(`dumpbin /dependents`로 확인) | 6 |

---

## 1. CHtmlView(CView) 직접 delete → 이중 해제

**발견:** 2026-12-27, `ibks/EasyAuthManager/DlgQr.cpp` (간편인증 QR 창). 운영 `cx_SimpleAuth.dll`에도 같은 코드.

**증상:** QR 창이 닫히고 10~20초 뒤 `mfc140.dll` 안에서 접근 위반. Debug/Release 모두.

**원인:**
- `m_pBrowser`는 `CAxBrowser : public CHtmlView`.
- MFC의 **뷰(CView 계열)는 창이 파괴될 때 `PostNcDestroy()`에서 스스로 `delete this`** 한다 (자식 창으로 만든 경우도 같음).
- 그런데 코드가 `delete m_pBrowser;` → 소멸자가 창을 파괴 → `PostNcDestroy` → `delete this` → **같은 객체를 두 번 해제** → 힙 손상.
- 힙이 깨진 자리에서 바로 죽지 않고, 나중에 MFC가 그 메모리를 다시 쓸 때 죽어서 원인과 증상이 멀다.

**수정:**
```cpp
if (m_pBrowser)
{
	if (m_pBrowser->GetSafeHwnd())
		m_pBrowser->DestroyWindow();	// CHtmlView deletes itself in PostNcDestroy
	else
		delete m_pBrowser;		// Create failed -> no window, delete manually
	m_pBrowser = NULL;
}
```
같은 코드가 `OnOK`/`OnCancel`/`OnClose` 세 곳에 있었다 — **해제 코드가 복사돼 있으면 전부 찾을 것.**

**규칙:** `CView`/`CHtmlView`/`CFrameWnd`처럼 `PostNcDestroy`에서 자기를 지우는 클래스는 `delete` 대신 `DestroyWindow()`. 일반 `CWnd`/`CDialog`(모달 아닌 것)는 반대로 직접 `delete` 해야 한다 — 클래스마다 다르니 `PostNcDestroy` 재정의 여부를 확인.

---

## 2. 같은 이름의 구조체 두 개 → 엉뚱한 소멸자 (ODR 위반)

**발견:** 2026-12-27, `TestDlg-b_TestDlg` 종료 시 크래시.

**증상:** 프로그램 종료 때마다 덤프. 콜스택:
```
WinMainCRTStartup → __scrt_common_main_seh (종료 처리)
 → ??__FgridHdr   (전역 배열 gridHdr 소멸자)
 → CString 소멸자 (mfc140.dll)  ← 0x40000001 / 0x3ffffffd 에 쓰다가 접근 위반
```

**원인:**
- 전역 이름 `_gridHdr`가 두 파일에 **서로 다른 모양**으로 정의돼 있었다.
  - `CDlg_Grid.h`: `{ UINT stid; UINT width; UINT attr; CString symbol; ... }`
  - `DefineData.h`: `{ CString m_sHeadCaption; char symbol[8]; DWORD m_dAttr; CString editFormat; }`
- 컴파일러는 .cpp마다 `_gridHdr::~_gridHdr()`(자동 생성 소멸자)를 만들고, 링크 이름이 같으니 **링커가 하나만 남긴다** (COMDAT). C++ ODR(One Definition Rule) 위반이지만 **경고가 없다.**
- 결과: `DefineData.h`의 배열을 `CDlg_Grid.h` 모양의 소멸자로 지움 → `CString`이 있어야 할 오프셋에 실제로는 `m_dAttr`(`IGAT_COMMA|IGAT_RIGHT` = **0x40000001**)이 있음 → 그 값을 문자열 포인터로 알고 참조 카운트를 감소 → 접근 위반.
- 크래시 주소가 "플래그 조합" 값이라는 게 결정적 단서였다.

**수정:** 한쪽 이름 변경 (`DefineData.h`: `_gridHdr` → `_threadGridHdr`, `sizeof(struct ...)` 사용처 1곳).

**규칙:**
- 헤더에 정의하는 구조체 이름은 프로젝트 안에서 겹치지 않게 (모듈 접두사).
- 한 .cpp 안에서만 쓰는 구조체는 이름 없는 네임스페이스 `namespace { struct X {...}; }` 에 넣는다.
- 헤더에 `static` 전역 배열을 두면 포함하는 .cpp마다 사본이 생긴다 — 가능하면 .cpp로 옮긴다.

---

## 3. new[] 로 만들고 delete 로 지움

**발견:** 2026-12-27, `DlgQr::m_pPubkey` (`new PUCHAR[1024]` → `delete m_pPubkey`).

- 기준은 변수 타입이 아니라 **할당 방식**: `new` ↔ `delete`, `new[]` ↔ `delete[]`. 포인터는 자기가 배열의 첫 칸인지 모른다.
- 원소가 소멸자 없는 단순 타입이면 MSVC에서 실제 피해는 거의 없지만 표준상 정의되지 않은 동작 → `delete[]`로.
- 덤으로: `new PUCHAR[1024]`는 바이트 1024개가 아니라 **포인터 1024개**(32비트 4096바이트). 문자 버퍼가 목적이면 `char buf[1024]`.
- `if (p) delete p; p = NULL;` 한 줄 쓰기는 `if`가 `delete`에만 걸린다 (동작은 맞지만 오해 쉬움) → 중괄호로 묶는다.

---

## 4. OnPaint에서 로드 실패한 비트맵(NULL) 사용

**발견:** 2026-12-27, `DlgQr::OnPaint` — `<ROOT>\image\EVENT09.BMP`가 없는 PC에서 창 열자마자 죽음.

- `LoadBitmapFromFile` 실패 시 NULL인데 `OnPaint`가 검사 없이 `m_pBmpMain->GetBitmap()`.
- 운영 PC엔 파일이 있어서 안 드러났을 뿐 — **설치 파일이 빠진 PC에서만 나는 크래시**의 전형.
- 수정: `if (m_pBmpMain) { ... }`로 그리기만 건너뛰고, 로드 실패 시 로그 남기기. `SelectObject`로 넣은 비트맵은 되돌리기(`mdc.SelectObject(oldBmp)`).

---

## 5. 덤프 처리기의 AfxMessageBox가 "죽은 뒤에도 계속 도는" 착시를 만든다

**발견:** 2026-12-27, TestDlg `MiniDumper::TopLevelFilter` (`whdump.cpp`).

- 처리기가 덤프 파일을 쓰기 **전에** `AfxMessageBox(경로)`를 띄운다. 메시지 상자는 메시지 루프를 돌리므로 **타이머·소켓 등이 계속 실행**된다.
- 그래서 실제로는 창 열자마자 죽었는데, 로그는 몇 단계 더 진행되고 덤프 시각은 "확인" 누른 시각이 된다 → 죽은 시점을 잘못 판단하기 쉽다.
- 같은 이유로 덤프가 2개씩(처음 크래시 + 메시지 루프 중 두 번째 크래시) 생기기도 한다.
- 처리기 안에서는 UI를 띄우지 말고 파일만 쓰는 게 맞다. 또 경로를 `"%s_%s..."`로 만들어 덤프가 `dump\` 폴더 안이 아니라 **exe 폴더에 `dump_*.dmp`** 로 생긴다(찾을 때 주의).

---

## 6. DLL 의존 모듈 이름의 d 접미사

**발견:** 2026-12-27, `EasyAuthManager.dll` → `AtPassRsaMD.dll` / `AtPassRsaMDd.dll`.

- `...d.dll`은 **그 DLL을 쓰는 모듈의 빌드 종류**를 따라간다. 실행 폴더(debug/release) 이름과 무관.
  - Release `EasyAuthManager.dll` → `AtPassRsaMD.dll` → `libcryptoMD.dll`, `MSVCR90.dll`
  - Debug용은 `AtPassRsaMDd.dll` → `libcryptoMDd.dll`, `MSVCR90D.dll`
- 확인: `dumpbin /dependents <dll>`을 의존 사슬 끝까지 재귀로. 오류 126 = 사슬 어딘가가 없음.
- `.gitignore`의 `*.lib`/`*.dll` 때문에 벤더 lib·dll은 git으로 안 따라온다 → 새 PC에서는 원본 폴더에서 복사.

---

## 덤프 분석 방법 (cdb 없는 PC)

WinDbg/cdb가 없는 노트북에서 쓴 방법 (2026-12-27).

1. **크래시 모듈·오프셋**: python `minidump` 패키지로 예외 레코드(코드, 주소, 접근 대상 주소) + 모듈 기준 오프셋.
2. **함수 이름**: 우리 DLL은 PDB가 있으면 `dumpbin /disasm <dll>`이 함수 라벨을 붙여 준다 → 오프셋이 속한 함수 확인. exe는 `.map` 파일(Preferred load address 기준)로 대조.
3. **콜스택**: 크래시 스레드의 스택 메모리(ESP부터)를 스캔해 모듈 범위 안의 값(리턴 주소 후보)을 뽑고 `.map`/disasm으로 이름 매칭. 정확한 스택 워크는 아니지만 종료 처리·전역 소멸자 같은 큰 흐름은 충분히 보인다.
4. 접근 주소가 `0x40000001` 같은 "의미 있는 숫자"면 그 값을 소스에서 역으로 찾는다 (플래그 조합, 문자 코드 등).

---

## 관련 문서

- [SimpleAuth_Login.md](SimpleAuth_Login.md) — 간편인증(QR) 흐름, §8 결함 목록
- [KnowledgeBase.md](KnowledgeBase.md) §16 — 포맷스트링 타입 불일치로 지연 크래시 (같은 "원인과 증상이 먼" 유형)
- [AxisformArchitecture.md](AxisformArchitecture.md) §8 — DLL 경계 vtable 슬롯 밀림 크래시
