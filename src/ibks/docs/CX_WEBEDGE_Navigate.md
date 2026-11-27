---
project: ibks
category: control
status: 작성중
updated: 2026-11-25
---

# CX_WEBEDGE Navigate 함수 정리 (CEdgeWnd)

## 목차

- [1. 개요](#1-개요)
- [2. 한눈에 보는 호출 흐름](#2-한눈에-보는-호출-흐름)
- [3. 맵에서 부르는 함수 (dispatch)](#3-맵에서-부르는-함수-dispatch)
- [4. 내부 함수](#4-내부-함수)
  - [4.1 대기·재시도](#41-대기재시도)
  - [4.2 URL 조립](#42-url-조립)
  - [4.3 실제 이동](#43-실제-이동)
  - [4.4 Edge 생성과 IE 전환](#44-edge-생성과-ie-전환)
- [5. 경로별 상세](#5-경로별-상세)
  - [5.1 Navigate / Seturl2](#51-navigate--seturl2)
  - [5.2 NavigateAuth (FnGuide)](#52-navigateauth-fnguide)
  - [5.3 Navigate2 (TR 방식)](#53-navigate2-tr-방식)
  - [5.4 OnMessage — TR 응답 처리](#54-onmessage--tr-응답-처리)
- [6. 상태 변수](#6-상태-변수)
- [7. 설정 파일](#7-설정-파일)
- [8. 현재 로그](#8-현재-로그)
- [9. 소스에서 눈에 띈 점 (확인 대상)](#9-소스에서-눈에-띈-점-확인-대상)
- [10. 학습용 로그 추가 후보](#10-학습용-로그-추가-후보)
- [11. 테스트 현황](#11-테스트-현황)
- [관련 문서](#관련-문서)

---

## 1. 개요

| 항목 | 내용 |
|---|---|
| 소스 | `src/CONTROL/CX_WEBEDGE/EdgeWnd.cpp`, `EdgeWnd.h` (CP949) |
| 클래스 | `CEdgeWnd` — 맵에 올리는 WebView2 브라우저 컨트롤 (`CX_WEBEDGE.dll`) |
| 기준 시점 | 2026-11-25, 3단계(IE 전환) 반영 후 |
| 목적 | 이름이 비슷한 Navigate 계열 함수가 10개가 넘어서 **누가 누구를 부르는지, 어떤 URL 변수를 쓰는지**를 한곳에 정리. 로그를 넣어 가며 확인할 때의 기준 문서 |

용어
- **Edge 경로**: WebView2(`m_webView`)로 이동
- **IE 경로**: Edge 생성 실패 후 화면 안 `CAxBrowser`(`m_pHtml`, CHtmlView)로 이동
- **대기**: `m_webView`가 아직 없어서(생성 중) 타이머로 1초마다 다시 시도하는 상태

---

## 2. 한눈에 보는 호출 흐름

```
[맵 스크립트]
 BROWSER0.Navigate(url) ─────┐
 BROWSER0.Seturl2(url) ──────┤→ Navigate ─┬ IE 모드 → NavigateIE
                             │            ├ webView 없음 → TM_IB2023 → Navigate_strUrl (최대 10회)
                             │            └ m_webView->Navigate
 BROWSER0.NavigateAuth(url) ──→ NavigateAuth ─┬ IE 모드 → NavigateCore
                                              ├ webView 없음 → TM_FNAUTH → NavigateAuth_strUrl (최대 10회)
                                              └ NavigateCore ── (auth 붙임) ─┬ NavigateIE
                                                                            └ m_webView->Navigate
 BROWSER0.Navigate2(gubn, s) ─→ Navigate2 ─┬ gubn 3 → ShellExecute (PC 기본 브라우저)
                                           ├ gubn 5 → NavigateDirect → MakeFinalUrl → NavigateFinalGet
                                           └ 그 외 → SearchURL → SendTR("PMHOWURL")
                                                         │ (서버 응답)
                                                         ▼
                                             OnMessage(DLL_OUBx) → MakeFinalUrl
                                                ├ 인증서 로그인 → POST LoadService.jsp (Edge / IE)
                                                └ 그 외        → NavigateFinalGet ─┬ NavigateIE
                                                                                  └ m_webView->Navigate
 BROWSER0.BrowserPopup(url) ─→ ShellExecute + evOnClick (맵이 스스로 닫음)
 BROWSER0.GoBack / GoForward ─→ m_pHtml 있으면 IE, 아니면 m_webView

[생성]
 OnCreate → InitializeWebView → (비동기) OnCreateEnvironmentCompleted
          → (비동기) OnCreateCoreWebView2ControllerCompleted → m_webView 설정 + evOnDblClk
 실패 시 어디서든 PostMessage(WM_EDGE_FAILED, why) → OnEdgeFailed → IE 생성 + 받아 둔 URL 이동 + evOnDblClk
```

---

## 3. 맵에서 부르는 함수 (dispatch)

`.h` enum, `.cpp` `DISP_FUNCTION_ID`, `.odl` id 세 곳이 같아야 한다.

| id | 함수 | 인자 | 하는 일 | 쓰는 화면(확인된 것) |
|---|---|---|---|---|
| 1 | `Navigate` | url | URL 그대로 이동. auth 없음 | IB2023Y0 등 대부분 |
| 2 | `GoBack` | — | 뒤로 | |
| 3 | `GoForward` | — | 앞으로 | |
| 4 | `Navigate2` | gubn, s | gubn에 따라 3가지 (5.3 참고) | IB201800, IB980002 |
| 5 | `NavigateAuth` | url | FnGuide 대상 host면 `cn`·`auth` 붙여 이동 | IB2023Y0~Y6 예정 (기한 12-30) |
| 6 | `BrowserPopup` | url | PC 기본 브라우저로 열고 evOnClick | IB610900, IB498973 |
| 7 | `Seturl2` | url | `Navigate`와 같음 | IB212800 (탭 변경) |

CIEWnd(`browser=IE` 또는 `BROWSERPOPUP.TXT` 모드)는 1·2·3·6·7만 있다.

---

## 4. 내부 함수

### 4.1 대기·재시도

| 함수 | 불리는 곳 | 하는 일 |
|---|---|---|
| `Navigate_strUrl` | `OnTimer(TM_IB2023)` | `m_strurl`로 다시 시도. `m_nNavRetry` 10회까지 |
| `NavigateAuth_strUrl` | `OnTimer(TM_FNAUTH)` | `m_strAuthUrl`로 다시 시도. `m_nAuthRetry` 10회까지 |

타이머: `TM_IB2023`(Navigate용), `TM_FNAUTH = 9998`(NavigateAuth용), 간격 1초, 최대 `FN_AUTH_MAX_RETRY = 10`.

### 4.2 URL 조립

| 함수 | 하는 일 |
|---|---|
| `NavigateCore(raw)` | FnGuide 대상 host이면 https 강제 → TestMode host 변경 → `cn` 보충 → `auth`(RSA) 붙임. 대상이 아니면 그대로 |
| `MakeFinalUrl(url)` | `${authval}` → `GetAuthParam()` 치환, ibks.com이면 `SetNoParam()` 붙이고 `http://` → `https://` |
| `GetURL()` | `LoadService.jsp?url=<m_url>&auth=<GetAuthParam()>`로 감쌈. `DHTTP`로 시작하면 앞 `D`만 떼고 그대로 |
| `GetAuthParam()` | ip·mac·dt(KST)·id + pw 또는 certpw → `HTSEncode("ibkis")` → URLEncode. **여기서 `m_bCertLogin`·`m_sCert`가 정해짐** |
| `SetNoParam()` | `&keyB_YN=Y&nPro_YN=N&aos_YN=N` (키보드보안·방화벽·AOS 해제) |
| `GetFSDValue()` | `AXISENC.INI [FDS] weblink=1`이면 `dev\I3GManager.dll` `NPGetHtsWData`로 단말정보 수집 → `&FDS=...`. WebInfo.ini Description에 `NOFDS`면 생략 |
| `SearchURL()` | WebInfo.ini에서 메뉴별 크기·Type·Description 읽고 창 크기 변경 후 `PMHOWURL` TR 송신 |
| `GetInformation()` | `tab\WebInfo.ini [메뉴]` Width/Height/Type/Description |

### 4.3 실제 이동

| 함수 | 하는 일 |
|---|---|
| `NavigateIE(url)` | IE 모드이면 `m_pHtml->Navigate2(url)` 하고 TRUE. 아니면 FALSE (호출한 쪽이 Edge로 이동) |
| `NavigateFinalGet()` | `m_finalurl += GetFSDValue()` → IE 또는 Edge로 GET |
| `NavigateDirect(url)` | `Navigate2(5, url)`용. `m_url` 등 세팅 → `MakeFinalUrl` → `NavigateFinalGet` |
| (OnMessage 안) POST | 인증서 로그인 시 `LoadService.jsp`로 POST. Edge는 `NavigateWithWebResourceRequest`, IE는 `CHtmlView::Navigate2(url, 0, NULL, header, body, len)` |

### 4.4 Edge 생성과 IE 전환

| 함수 | 하는 일 |
|---|---|
| `InitializeWebView` | DComp 장치 → env 생성 요청 (실패: why 6 / 1) |
| `OnCreateEnvironmentCompleted` | env 저장 → controller 생성 요청 (실패: why 1 / 5) |
| `OnCreateCoreWebView2ControllerCompleted` | `m_webView` 설정, 이벤트 등록, `ViewComponent`, **evOnDblClk** (실패: why 3 / 4) |
| `OnEdgeFailed` | 한 번만 실행. 타이머 정지, `CloseWebView`, `CAxBrowser` 생성, 받아 둔 URL 이동(`m_strAuthUrl` 우선, 없으면 `m_strurl`), **evOnDblClk** |

why 번호는 IB771000과 맞춤: 1 env, 3 controller 결과, 4 CoreWebView2, 5 controller 호출, 6 DComp (2는 env 공유 대기 — CX_WEBEDGE엔 없음). 자세한 흐름은 [CX_WEBEDGE_EdgeFallback.md](CX_WEBEDGE_EdgeFallback.md).

---

## 5. 경로별 상세

### 5.1 Navigate / Seturl2

1. `KillTimer(TM_IB2023)` → `m_strurl` 저장
2. IE 모드 → `NavigateIE` 끝
3. `m_webView` 없음 → `m_nNavRetry = 0`, 1초 타이머 → `Navigate_strUrl`이 10회까지 재시도
4. 있으면 `m_webView->Navigate(ToWide(m_strurl))`

대기 중 Edge가 실패하면 `OnEdgeFailed`가 `m_strurl`을 IE로 넘긴다.

### 5.2 NavigateAuth (FnGuide)

1. `TM_FNAUTH`, `TM_IB2023` 둘 다 정지 → `m_strAuthUrl` 저장
2. IE 모드 → `NavigateCore` (auth 붙여 IE로)
3. 대기 / 바로 `NavigateCore`
4. `NavigateCore`는 **이동 직전에** auth를 만든다 (60초 유효이므로 대기 후에도 새로 생성)

FnGuide auth 생성 요약 (설정은 7절):
payload `{"p":"a","cn":"ibk","m":"cre","t":"KST yyyyMMddHHmmss","v":"r1"}` → ini `PublicKey`로 RSA-OAEP-SHA256 → Base64URL → `&auth=`.

### 5.3 Navigate2 (TR 방식)

| gubn | 동작 |
|---|---|
| 3 | URL을 https로 맞춰 `ShellExecute` (화면 안에는 아무것도 안 뜸) |
| 5 | `NavigateDirect(url)` — TR 없이 URL 직접. `MakeFinalUrl` + FSD 적용 |
| 그 외(1 등) | `m_menu = s`(메뉴번호, 예 `8414`) → `SearchURL` → `PMHOWURL` TR |

IB201800·IB980002는 **evOnDblClk를 받은 뒤** `Navigate2`를 부른다. 그래서 Edge 생성 성공 때와 IE 전환 때 모두 evOnDblClk를 보낸다.

### 5.4 OnMessage — TR 응답 처리

`DLL_OUBx` (`PMHOWURL` 응답 `_web_mod`):

1. `m_type`(BROWSER 등), `m_url` 받음 (`m_strUrl`, `m_sUrl`에도 복사)
2. 강제 BROWSER: `exe\ignoreWMAP` 파일이 있거나 `ONLYBROWSER.INI [MODE] BrowserMode=1`이면 `m_type="BROWSER"`, `m_url = GetURL()`(LoadService로 감쌈)
3. `m_type`이 BROWSER가 아니면 `AfxMessageBox("확인필요!!")` 후 끝
4. `m_finalurl = MakeFinalUrl(m_url)` — `${authval}`이 있으면 여기서 `GetAuthParam()`이 불림. 2번(BROWSER 강제)을 탔으면 `GetURL()` 안에서 이미 불렸음. **`m_bCertLogin`은 `GetAuthParam`이 정함**
5. `m_webView`도 IE도 없으면 끝 (아직 생성 중)
6. `m_bCertLogin`이면 POST: body = `url=<m_sUrl>&cflag=1&certType=<cloud|>&auth=<m_sCert>` + FSD(IB831300 제외)
7. 아니면 `NavigateFinalGet` (GET)

---

## 6. 상태 변수

URL 변수가 6개라 헷갈리기 쉽다.

| 변수 | 들어가는 값 | 쓰는 곳 |
|---|---|---|
| `m_strurl` | `Navigate`/`Seturl2` 인자 그대로 | `Navigate_strUrl`, `OnEdgeFailed` |
| `m_strAuthUrl` | `NavigateAuth` 인자 (auth 붙기 전 원본) | `NavigateAuth_strUrl`, `OnEdgeFailed` |
| `m_menu` | `Navigate2` 메뉴번호 | `SearchURL`, `GetInformation` |
| `m_url` | TR 응답 URL (또는 `GetURL()` 결과) | `MakeFinalUrl` 입력 |
| `m_strUrl`, `m_sUrl` | TR 응답 URL 원본 복사 | `m_sUrl`은 POST body의 `url=` 값 |
| `m_finalurl` | `MakeFinalUrl` 결과 (+FSD) | `NavigateFinalGet` |
| `m_baseURL` | `http://www.ibks.com/LoadService.jsp` (`OnCreate`) | `GetURL`, POST 대상 |

그 밖의 상태

| 변수 | 의미 |
|---|---|
| `m_webView` | NULL이면 Edge 생성 중이거나 실패 |
| `m_bUseIE`, `m_pHtml`, `m_scrGap` | IE 전환 여부·IE 창·스크롤바 여백 |
| `m_bCertLogin`, `m_sCert` | 공동인증 로그인 여부·POST용 인증값 (`GetAuthParam`이 설정) |
| `m_nNavRetry`, `m_nAuthRetry` | 대기 재시도 횟수 |
| `m_pMainFrame` | `[MODE] main` 창. 비밀번호 조회용 (없으면 NULL로 진행) |

---

## 7. 설정 파일

| 파일 | 섹션/키 | 의미 |
|---|---|---|
| `tab\WebInfo.ini` | `[메뉴] Width/Height/Type/Description`, `[Common] DefaultWidth/Height` | Navigate2 화면 크기·유형·옵션(`NOFDS`) |
| `tab\ONLYBROWSER.INI` | `[MODE] BrowserMode=1` | TR 응답 type 무시하고 BROWSER 강제 |
| | `[MODE] PreferCertPw=1` | certpw가 있으면 공동인증 경로로 보정 (실험, 기본 0) |
| | `[FNGUIDE] Enable/TestMode/Cn/AuthParam/PublicKey` | FnGuide auth (Enable 기본 1) |
| `tab\AXISENC.INI` | `[FDS] weblink=1` | FSD(단말정보) 붙임 |
| `tab\BROWSERPOPUP.TXT` | 파일 존재 | CIEWnd 팝업 모드 (axCreate에서 판단) |
| `exe\ignoreWMAP` | 파일 존재 | BROWSER 강제 |
| `user\<id>\<id>.ini` | `[MODE] main` | 메인 창 핸들 |

---

## 8. 현재 로그

| 위치 | 로그 |
|---|---|
| `axCreate` | `[edge][axCreate] version= browser= popup=` |
| `OnCreate` | `[MODE] main not found` (값 없을 때만) |
| `Navigate2` | `igubn= sUrl=` |
| `InitializeWebView` 외 실패 지점 5곳 | `... failed hr=` |
| `OnEdgeFailed` | `why = hr= -> switch to IE, url =` |
| `NavigateIE` | `IE navigate url = [? 앞까지] len=` |
| OnMessage IE POST | `IE POST url = body len=` |

Edge 경로(`Navigate`, `NavigateCore`, `NavigateFinalGet`, POST)와 `OnMessage` 입구에는 로그가 없다.

---

## 9. 소스에서 눈에 띈 점 (확인 대상)

동작에 바로 문제가 되지는 않지만 이해·정리할 때 확인할 것.

1. **`m_bCertLogin`이 한 번 TRUE가 되면 다시 FALSE가 안 됨.** `GetAuthParam`에서만 TRUE로 바꾸고 초기화하는 곳이 없음. 같은 화면에서 `Navigate2`를 여러 번 부를 때 영향 있는지 확인
2. ~~`m_bCertLogin`은 `${authval}`이 있을 때만 정해짐~~ → **정정(11-25 로그):** `GetAuthParam`이 정하고, `GetAuthParam`은 `MakeFinalUrl`(`${authval}`)과 `GetURL`(BROWSER 강제) 두 곳에서 불림. IB980002(8414, BrowserMode=1)는 `GetURL` 경로로 `-> PW`, `certLogin=0`, GET 확인. 공동인증 로그인이면 `-> CERT`, `certLogin=1`, `CERT POST`가 나와야 함(집에서 확인)
3. **`Navigate`는 `TM_FNAUTH`를 끄지 않음** (`NavigateAuth`는 둘 다 끔). 한 화면에서 둘을 섞으면 늦게 끝난 쪽이 덮어씀
4. **`ForceHttps(m_baseURL)`가 멤버를 직접 바꿈** — 한 번 POST하면 이후 `GetURL()`도 https. 문제는 없지만 의도인지 확인
5. **`GetFSDValue`가 실패 경로에서 `FreeLibrary`를 안 함** (`NPGetHtsWData` 없음·실패 시) — 참조 카운트만 남음, 실제 피해는 적음
6. **`m_bNavigate2`는 FALSE로만 세팅되고 읽는 곳 없음** (예전 흔적)
7. `m_strUrl`과 `m_sUrl`은 항상 같은 값 — 둘 중 하나는 예전 흔적으로 보임
8. FnGuide: `PublicKey` 없으면 auth 없이 조용히 이동(로그 없음), PC 시계 60초 이상 틀리면 인증 실패(TODO 서버시간)
9. 맵이 아직 `comp.wisereport.co.kr`을 `Navigate`로 부름(11-25 IB2023Y0 로그) → `NavigateAuth`로 바꿔야 auth가 붙음
10. **`NavigateDirect`(gubn 5)는 공동인증 사용자도 항상 GET** — `OnMessage`(gubn 1)는 `m_bCertLogin`이면 POST인데, gubn 5는 `${authval}`이 있으면 certpw가 든 암호문을 URL에 붙여 GET. 의도인지 전 개발자에게 확인
11. **`NOFDS`가 동작하지 않음** — `GetInformation`이 WebInfo.ini `Description`을 읽어도 `OnMessage`(1128행)·`NavigateDirect`(1340행)가 `m_description = ""`로 지운 뒤 `GetFSDValue()`가 불림. 운영 `CX_WebLink(운영)/WebLinkCtrl.cpp:1055`도 같음(원래 TR `dumy`에서 받으려던 흔적) → 현재 운영 동작과 동일하므로 그대로 둠
12. 공동인증 POST도 FSD는 본문 끝에 붙음(`url=…&cflag=1&certType=…&auth=…&FDS=…`), **IB831300만 제외** — 운영 WebLinkCtrl.cpp:1724~1747과 같음

---

## 10. 학습용 로그 추가 후보

소스를 하나씩 물어보며 넣을 로그. URL은 `?` 앞까지만(auth·비밀번호 노출 방지), 값 대신 길이를 찍는다.

| # | 위치 | 찍을 것 | 확인하려는 것 |
|---|---|---|---|
| L-1 | `Navigate` | url(? 앞), webView 유무, IE 여부 | 맵이 언제 어떤 URL로 부르는지 |
| L-2 | `Navigate_strUrl` / `NavigateAuth_strUrl` | 재시도 횟수 | Edge 생성에 보통 몇 초 걸리는지 |
| L-3 | `OnCreateCoreWebView2ControllerCompleted` 성공 끝 | "ready" + OnCreate부터 걸린 ms | 생성 소요 시간 |
| L-4 | `NavigateCore` | FnGuide 대상 여부, TestMode, auth 생성 성공/실패 | PublicKey 배포 누락 감지 |
| L-5 | `OnMessage` 입구 | `m_type`, `m_url`(? 앞), BROWSER 강제 여부 | TR 응답 내용 |
| L-6 | `OnMessage` 분기 | `m_bCertLogin`, certType(cloud), GET/POST | 인증 경로 판단 |
| L-7 | `NavigateFinalGet` (Edge) | url(? 앞), len, FSD 붙었는지 | Edge GET 최종 URL |
| L-8 | `NavigationStarting` / `FrameNavigationCompleted` | uri(? 앞), 성공 여부·WebErrorStatus | 페이지 로드 실패 원인 |

---

## 11. 테스트 현황

| 항목 | 결과 |
|---|---|
| Edge 정상: Navigate, Seturl2(IB212800), BrowserPopup(IB610900), 팝업 모드 | OK (11-24~25) |
| IE 전환(강제 실패 why 6): Navigate 받아 둔 URL(IB2023Y0) | OK |
| IE 전환: GoBack/GoForward | OK |
| IE 전환: Navigate2 GET(메뉴 8414 → LoadService.jsp, len 752) | OK |
| IE 전환: **공동인증서 로그인 POST** | **미확인 — 사무실 환경에서 불가, 집에서 테스트** |
| IE 전환: NavigateAuth(FnGuide) | 미확인 — 테스트 맵 개발자에게 받아야 함 |
| 실제 환경 실패(why 1/3/4/5) | 미확인 (재현 환경 없음) |
| 로그 추적: IB2023Y0 Edge 정상 (Navigate x5 → READY 360ms → 타이머 → 1회 이동) | OK (11-25). READY 뒤 타이머(1초)까지 약 640ms 대기 → READY 시 바로 이동하면 개선 여지 |
| 로그 추적: IB980002 Edge 정상 (READY 657ms → Navigate2 8414 → PMHOWURL MAP → BrowserMode=1 → GetURL → MakeFinalUrl → FDS 528 → GET len 748) | OK (11-25). `FrameNavigationCompleted FAIL status=9`(CONNECTION_ABORTED)는 하위 iframe 하나, 본문은 success=1 |
| 프레임 추적: IB980002 Edge/IE 비교 (FrameNavigationStarting / IE BeforeNavigate2) | **Edge·IE 동일**: LoadService.jsp(frameset: viewFrame·tickerFrame·hiddenFrame·mainFrame) → mainFrame serviceWrapper.jsp → ISR00070_00.jsp(POST 66B) → **/member/login/regular.jsp**(로그인 페이지) → signkorea library.html → 127.0.0.1:14098(인증 프로그램 확인용 iframe 추정). Edge의 `FrameNavigationCompleted FAIL status=9`는 ISR00070이 regular.jsp로 넘어가며 끊긴 것. 브라우저 문제 아님 — 웹 자동로그인/메뉴 권한 확인 필요(기존 배포 DLL에서도 같은지 비교) |
| 중복 방지 `IsDupNavigate` (11-26) | OK. IB2023Y0 `NavigateAuth` 종목 변경 시 같은 URL 2번째 호출(31ms 뒤) skip → 실제 이동 1번. 검사는 `NavigateCore`의 rawUrl(auth 전) 기준. 준비 전 호출(webView=0)은 기존처럼 타이머가 1번으로 합침 |

---

## 관련 문서

- [CX_WEBEDGE_EdgeFallback.md](CX_WEBEDGE_EdgeFallback.md) — Edge 방어 로직·IE 전환 설계 (CX_EDGEWnd 기준으로 작성됨, 4단계에서 경로 갱신 예정)
- [WorkLog.md](WorkLog.md) — CX_WEBEDGE 진행 목록
