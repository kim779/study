---
project: ibks
category: control
status: 작성됨
updated: 2026-11-23
---

# CX_WEBEDGE Edge 방어 로직과 IE 전환

## 목차

- [1. 요약](#1-요약)
- [2. 대상 화면](#2-대상-화면)
- [3. 생성 흐름](#3-생성-흐름)
- [4. 수정 내용](#4-수정-내용)
  - [4.1 WebView2 설치 확인](#41-webview2-설치-확인)
  - [4.2 Edge를 못 쓸 때 모드 선택 (ControlWnd)](#42-edge를-못-쓸-때-모드-선택-controlwnd)
  - [4.3 BrowserWindowEdge 교체](#43-browserwindowedge-교체)
  - [4.4 Edge 실패 시 화면 안 IE로 전환 (CMainWnd)](#44-edge-실패-시-화면-안-ie로-전환-cmainwnd)
  - [4.5 스크립트 메서드 보강](#45-스크립트-메서드-보강)
  - [4.6 팝업 모드 중복 실행 방지 (BROWSERPOPUP.TXT)](#46-팝업-모드-중복-실행-방지-browserpopuptxt)
- [5. 실패 코드 (why)](#5-실패-코드-why)
- [6. 테스트 결과](#6-테스트-결과)
- [7. 빌드와 배포](#7-빌드와-배포)
- [8. 남은 일](#8-남은-일)
- [관련 문서](#관련-문서)

---

## 1. 요약

| 항목 | 내용 |
|---|---|
| 모듈 | `src/CONTROL/CX_EDGEWnd` → `CX_WEBEDGE.dll` (맵에 올리는 WebView2 브라우저 컨트롤) |
| 작업일 | 2026-11-23 |
| 계기 | IB771000(종합시황)에 넣은 Edge 방어 로직(11-10, 11-16)을 같은 WebView2 코드를 쓰는 CX_WEBEDGE에도 반영 |
| 결과 | 설치 확인을 WebView2 API로 변경, Edge를 못 쓰면 **화면 안 IE**로 표시, Edge가 도중에 실패해도 IE로 전환, 컨트롤러 중복 생성 방지 |

수정 전 문제:

- 설치 확인을 레지스트리 표시 이름 **"Microsoft Edge WebView2 런타임"**(한글)으로 했다. 그래서 영문 Windows("...Runtime")나 사용자 단위 설치는 미설치로 판단했고, 레지스트리 핸들도 닫지 않았다.
- Edge를 못 쓰면 `ControlWnd`로 가는데, 모드 선택 코드가 `k1`을 두 번 검사해서 **화면 안 IE 모드(`EMBEDE_IE`)로 갈 수 없었다.** `/k1`은 외부 브라우저 팝업이 뜨고 화면은 비었으며, `/k2`는 아무것도 하지 않았다.
- `BrowserWindowEdge`가 IB771000 수정 전 사본이었다. 컨트롤러 생성이 끝나기 전에 `Navigate`가 여러 번 오면 컨트롤러를 여러 번 만들었고, 실패하면 메시지박스만 띄웠다.
- `CMainWnd::GoBack/GoForward`는 몸통이 비어 있었고 `Seturl2`는 없었다.

## 2. 대상 화면

맵 옵션 `/k1`, `/k2`, `/k3`은 맵에 적혀 있지만, 수정 후에는 모드 선택에 쓰이지 않는다(4.2 참고).

| 옵션 | 화면 |
|---|---|
| `/k1` | IB201230, IB2023Y8, IB212800, IB498973, IB610900, IB774400, IB99996B, IB99996C, IB999987, IB999991 |
| `/k2` | IB201800, IB2023Y0, IB980002 |
| `/k3` | IBAI0000 |

스크립트에서 부르는 메서드는 `Navigate`(전체), `GoBack`/`GoForward`/`Seturl2`(IB212800), `BrowserPopup`(IB498973, IB610900)이다.

## 3. 생성 흐름

```
axCreate
 ├ CheckEdgeInstalled()                      WebView2 runtime present?
 ├ tab\BROWSERPOPUP.TXT exists?  → bInstalled=false, bForcepopup=true
 ├ bInstalled  → CMainWnd (Edge)
 │               OnCreate: BrowserWindowEdge Create → Init(about:blank)
 │               Create fail → PostMessage(WM_EDGE_FAILED, 6)
 │               any later failure → NotifyFail(why) → WM_EDGE_FAILED
 │                 → OnEdgeFailed: hide Edge, create CAxBrowser(IE), Navigate2(m_strurl)
 │                 → after that, Navigate / Seturl2 / GoBack / GoForward go to IE
 └ else        → ControlWnd
                 m_mode = bForcepopup ? BROWSER_POPUP : EMBEDE_IE
```

## 4. 수정 내용

### 4.1 WebView2 설치 확인

`CX_WEBEDGE.cpp` `CheckEdgeInstalled()`를 IB771000 `UploadEdgeEnv`와 같은 방식으로 바꿨다.

```cpp
wil::unique_cotaskmem_string version_info;
HRESULT hr = GetAvailableCoreWebView2BrowserVersionString(nullptr, &version_info);
bInstalled = (SUCCEEDED(hr) && version_info && version_info.get()[0] != L'\0') ? TRUE : FALSE;
```

- 로그: `[edge][CheckEdgeInstalled] hr=0x00000000 version=[157.0.4341.60] installed=1`
- IB771000은 결과를 axis.ini `[EDGE]`에 하루 한 번 저장하고 서버(`pidouini`)에 보고한다. CX는 매번 API를 직접 부른다. 프로세스를 띄우지 않는 가벼운 호출이고, 당일 설치나 제거도 바로 반영된다.
- 레지스트리 열거 코드가 빠지면서 이 파일의 한글이 모두 없어져 파일이 ASCII가 되었다.

### 4.2 Edge를 못 쓸 때 모드 선택 (ControlWnd)

```cpp
// axCreate: set before SetParam
pControlWnd->m_bforcepopup = bForcepopup;   // true only when tab\BROWSERPOPUP.TXT exists

// ControlWnd::SetParam
m_mode = m_bforcepopup ? BROWSER_POPUP : EMBEDE_IE;
```

- 기본은 화면 안 IE(`CAxBrowser`, CHtmlView)이고, `BROWSERPOPUP.TXT`가 있을 때만 외부 브라우저(`ShellExecute`)로 연다.
- `m_bScroll`은 초기값이 없어서 쓰레기값으로 분기했다. `{}`로 초기화해 항상 스크롤바 숨김 분기를 탄다.

### 4.3 BrowserWindowEdge 교체

`BrowserWindowEdge.cpp/.h`를 IB771000(11-10/11-16) 버전으로 복사했다. CX에만 있던 zoom 기능만 다시 넣었다.

| 들어온 기능 | 내용 |
|---|---|
| 컨트롤러 중복 생성 방지 | `m_bCreating` 플래그. 생성 중에 `Init`이 다시 오면 URI만 바꾸고, 생성이 끝나면 마지막 URI로 한 번만 이동 |
| env 생성 1회 | `m_bEnvCreating` 플래그. `InitInstance`를 여러 번 불러도 env는 한 번만 생성 |
| env 미준비 재시도 | 100ms 간격으로 최대 50회(약 5초) 재시도. 넘으면 `NotifyFail(2)` |
| 프로세스 장애 복구 | 렌더러가 종료되거나 멈추면 Reload(최대 3회). 브라우저 프로세스가 종료되면 env와 컨트롤러를 다시 생성 |
| 메시지박스 제거 | `CheckFailure`와 env 생성 실패 시 띄우던 `MessageBox`를 로그 출력으로 변경 |
| 실패 통지 | `NotifyFail(why)` → 부모 창에 `WM_EDGE_FAILED`(`WM_USER + 0x771`) Post |
| CX 유지분 | `m_dZoomFactor` + `Resize()`의 `SetBoundsAndZoomFactor(bounds, m_dZoomFactor)` |
| 추가 | `GoBack()` / `GoForward()`: `get_CanGoBack/Forward`를 먼저 확인. 이동할 곳이 없으면 `S_FALSE`를 돌려준다 |

### 4.4 Edge 실패 시 화면 안 IE로 전환 (CMainWnd)

- `ON_MESSAGE(WM_EDGE_FAILED, OnEdgeFailed)`
  - 처음 한 번만 처리한다(`m_bUseIE`).
  - Edge 창은 숨긴다.
  - `ControlWnd::OnCreate`와 같은 배치로 `CAxBrowser`를 만들고, 그때까지의 `m_strurl`로 이동한다.
- 전환 뒤에는 `Navigate`, `Seturl2`, `GoBack`, `GoForward`가 IE로 간다.
- `OnCreate`: Edge 창을 못 만들면 `AfxMessageBox` 대신 `PostMessage(WM_EDGE_FAILED, 6)`를 보내고 `return 0`.
- 생성자: 초기화하지 않은 `HINSTANCE`를 넘기던 코드를 `InitInstance(nullptr)`로 바꿨다(인자는 원래 쓰이지 않음).
- **Edge 창은 지우지 않고 숨기기만 한다.** 컨트롤러 생성 완료 콜백이 `this`를 잡고 있어서, 생성 중에 지우면 콜백이 해제된 메모리를 건드린다. IB771000도 같다.

### 4.5 스크립트 메서드 보강

| 메서드 | CMainWnd (Edge) | ControlWnd (IE/팝업) |
|---|---|---|
| `GoBack` / `GoForward` | 비어 있던 것을 구현 (Edge / IE 전환 후 IE) | 새로 추가 (dispid 3, 4) |
| `BrowserPopup` | 기존 그대로 | 새로 추가 (dispid 5) |
| `Seturl2` | 새로 추가 (dispid 8) → `Navigate` | 비어 있던 몸통 → `Navigate` |

MBCS 빌드에서는 MFC가 `VTS_BSTR` 인자를 `LPCSTR`로 바꿔 넘긴다. 그래서 `Seturl2(LPCTSTR)`에서 `Navigate((BSTR)url)`로 넘겨도 `Navigate` 안의 `Format("%s", url)`로 그대로 읽힌다. 반대로 `AllocSysString()`으로 진짜 BSTR을 만들어 넘기면 `%s`로 읽을 때 첫 글자만 남는다.

### 4.6 팝업 모드 중복 실행 방지 (BROWSERPOPUP.TXT)

팝업 모드는 `ShellExecute`로 **PC의 기본 브라우저**(이 PC는 크롬)를 띄운 뒤, 맵에 `evOnClick`을 보낸다. 대부분의 맵은 이 이벤트를 받으면 `SYSTEM.Push "DOYOUAGREE","YES"` + `SCREEN.CloseWindow()`로 화면을 닫는다. 외부 브라우저로 넘겼으니 빈 화면은 닫는다는 설계다. IB2023Y0과 IBAI0000은 닫지 않고 `lb_popup.Visible = True`로 안내만 띄운다.

수정 전 증상과 원인:

- 맵은 화면을 열 때 같은 URL로 `Navigate`를 여러 번 부른다(IB212800은 2번, IB2023Y0은 6번). 호출마다 `ShellExecute`가 실행돼 **브라우저 탭이 여러 개** 열렸다.
- `ShellExecute`는 실행되는 동안 내부에서 메시지를 처리한다. 그래서 첫 호출이 끝나기 전에 다음 `Navigate`가 **재진입**했다. 재진입한 호출이 `evOnClick`(`CloseWindow`)을 먼저 보내면, 첫 호출은 돌아온 뒤 이미 닫히는 화면에 `evOnClick`을 또 보냈다. 이것이 오동작의 원인으로 보인다.

수정(`ControlWnd::Browserpopup`):

```cpp
if (m_strurl == m_strLastPopup)      // same URL as last popup -> skip (no ShellExecute, no evOnClick)
	return;
m_strLastPopup = m_strurl;           // set BEFORE ShellExecute so a re-entrant call is filtered
ShellExecute(...);
m_pParent->SendMessage(... evOnClick ...);
```

- 로그: `[edge][ControlWnd::Browserpopup] popup ret=42 url=[...] -> evOnClick` / `same url -> skip popup url=[...]`
- IB212800 로그에서는 `skip`이 `popup ret`보다 먼저 찍혔다. 재진입이 실제로 일어나고 있었다는 증거다.
- URL이 다르면(예: IB2023Y0에서 탭 전환) 새로 연다.

## 5. 실패 코드 (why)

`[edge][NotifyFail] why=N -> IE fallback` 다음에 `[edge][CMainWnd::OnEdgeFailed] why=N -> switch to IE url=[...]`가 나온다.

| why | 의미 | 위치 |
|---|---|---|
| 1 | env 생성 실패(생성이 끝났는데 env 없음) | `InitWebView` |
| 2 | env가 5초 안에 준비되지 않음 | `InitWebView` 재시도 |
| 3 | 컨트롤러 생성 실패 또는 controller NULL (E_ABORT는 창 닫힘이라 제외) | 생성 완료 콜백 |
| 4 | `get_CoreWebView2` 실패 | 생성 완료 콜백 |
| 5 | `CreateCoreWebView2Controller` 요청 자체가 실패 | `InitWebView` |
| 6 | Edge 호스트 창(`BrowserWindowEdge::Create`) 생성 실패 (CX만 해당) | `CMainWnd::OnCreate` |

## 6. 테스트 결과

2026-11-23, 개발 PC(Win10 LTSC 2019, WebView2 157.0.4341.60)

| 시험 | 결과 |
|---|---|
| 정상 Edge (IB2023Y0) | 생성 전에 `Init` 6회 → `create controller request` 1회, `creating in progress` 5회, `controller completed ... old=00000000`, `Navigate` 1회, `NavCompleted success=1` |
| Edge 실패 강제 (`NotifyFail(1)` 임시 삽입) | `NotifyFail why=1` → `OnEdgeFailed why=1 -> switch to IE`, 화면 안에 IE 표시. 이후 조회도 IE로 감 |
| `bInstalled=FALSE` 강제 (WebView2 미설치 PC 흉내) | `ControlWnd` 화면 안 IE 표시 (디스패치 보강 후 재확인) |
| `tab\BROWSERPOPUP.TXT` 생성 | `ControlWnd` 외부 브라우저 팝업 정상 |
| 팝업 모드 IB212800 (중복 방지 후) | `Navigate` 2회 → 재진입한 호출 `skip`, `popup ret=42` 1회. 탭 1개 |
| 팝업 모드 IB2023Y0 (중복 방지 후) | `Navigate` 5회 → `popup` 1회 + `skip` 4회. 탭 1개, 안정 |
| IB212800 이전/다음 (Edge) | 정상 이동 |
| IB212800 탭 전환(`Seturl2`) | `Navigate`를 다시 타며 정상 이동 |

테스트용 코드(`NotifyFail(1)` 강제, `bInstalled=FALSE` 강제)는 제거 완료.

참고: 실패 강제 시험에서는 컨트롤러 요청을 보낸 뒤에 `NotifyFail`을 넣었다. 그래서 숨겨진 Edge도 생성과 이동을 끝까지 했다. 실제 실패(why 1~6)는 컨트롤러가 없는 경우라 이런 일이 생기지 않는다.

## 7. 빌드와 배포

| 항목 | 내용 |
|---|---|
| 수정 파일 | `BrowserWindowEdge.cpp/.h`, `CX_WEBEDGE.cpp`, `ControlWnd.cpp/.h`, `MainWnd.cpp/.h`, `CX_WEBEDGE.vcxproj`(Release PDB 생성) |
| 인코딩 | `MainWnd.cpp`, `BrowserWindowEdge.cpp`: CP949 / `ControlWnd.cpp`: UTF-8 BOM / `CX_WEBEDGE.cpp`, `.h`: ASCII |
| 오프라인 빌드 | `NuGet.Config`가 온라인 복원을 끈다. 필요한 `.lib/.dll/.h`는 `packages\` 안에 있다. **폴더째 복사하면 빌드된다** |
| git 주의 | `.gitignore:62 packages/` 때문에 `packages\...\x86\*.lib/.dll`이 git에 없다. git으로 받는 경우에만 `git add -f`가 필요하다 |
| 폴더 밖 의존 | `../../h`(`axisfire.h`, `AxStd.hpp`), Release 출력 `D:\util\HTS\IBK_SMART\dev\CX_WEBEDGE.DLL`. IB771000과 같은 구조 |
| 복사 제외 가능 | `Release\`, `Debug\`, `.vs\`, `*.ncb`, `*.APS`, `*.opt`, `*.plg` |
| 로더 | HTS `exe\WEBVIEW2LOADER.DLL`은 1.0.1587.40이고 IB771000과 같이 쓴다. CX `packages\...2151.40\x86\` 안의 바이너리는 실제로는 3595.46(IB771000 것과 MD5 같음)이다. 교체할 때는 더 새 버전으로만 바꾼다 |

## 8. 남은 일

- [ ] `bInstalled=FALSE` 경로에서 IB498973 `BrowserPopup`과 IB212800 이전/다음이 IE에서 오류 없이 되는지 확인
- [ ] IB212800 `edlog.Data = WebLink.strLog`(`WebLink1` 더블클릭): CX에 `strLog` 속성이 없다. 쓰는 기능인지 확인
- [ ] IE로 열었을 때 사이트가 깨지면 `FEATURE_BROWSER_EMULATION`(`cx_THtmlEx` 방식) 추가 검토
- [ ] 빌드 PC에서 폴더 복사 빌드 확인 후 배포, PDB symstore 등록
- [ ] 참고(범위 외): IB2023Y0이 화면을 열 때 같은 URL로 `Navigate`를 6번 부른다(맵 스크립트). CX가 흡수하므로 동작에는 문제없다. `axCreate`의 `#else` 블록에는 정의되지 않은 `result`가 있다(`DF_EDGE_MAINMODE`가 정의돼 있어 컴파일되지 않는 코드).

## 관련 문서

- [[CX_WebViewBidirectional.md]] — CX_WebView(WebView2) 양방향 통신 현황
- [[WorkLog.md]] — IB771000 하단 Edge 뷰어 방어 로직(11-10, 11-16) 기록
- [[_Index.md]] — ibks 문서 홈
