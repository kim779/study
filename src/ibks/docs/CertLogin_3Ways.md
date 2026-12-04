# HTS 로그인 3방식 — ID / 공동인증서(PC) / 클라우드

## 목차

- [1. 한눈에 보기](#1-한눈에-보기)
- [2. 로그인 화면 — 방식 결정 (CertLogin.cpp)](#2-로그인-화면--방식-결정-certlogincpp)
- [3. 서버와 주고받는 흐름](#3-서버와-주고받는-흐름)
- [4. 무엇을 서명하나](#4-무엇을-서명하나)
- [5. DN의 쓰임](#5-dn의-쓰임)
- [6. 웹 컨트롤(CX_WEBEDGE)로 가는 값](#6-웹-컨트롤cx_webedge로-가는-값)
- [7. 확인 필요 · 보안 메모](#7-확인-필요--보안-메모)

> 2026-12-02 소스 대조로 정리. 기준: `AXIS/CertLogin.cpp`, `AXIS/MainFrm.cpp`, `ibks/Wizard/WizardCtrl.cpp`, `ibks/Wizard/Guard.cpp`(`DF_MD_CERTSIGN` 신규 엔진 켜짐, 실패 시 벤더 OCX), `CONTROL/CX_FDS(운영)/libctr.cpp`.

## 1. 한눈에 보기

| | ① ID 로그인 | ② 공동인증서(PC) | ③ 클라우드 인증서 |
|---|---|---|---|
| 화면 | "ID" 탭 `OnGen` | "인증서" 탭 `OnCert` + PC 버튼 | "인증서" 탭 + 클라우드 버튼 |
| 저장 설정 | `tab\axisENC.ini [LOGINTYPE] TYPE=1` | `TYPE=0`, 레지스트리 `CLOUDELOGIN=0` | `TYPE=0`, `CLOUDELOGIN=1` |
| 입력 | 아이디 + 접속비번 + (고객) 인증서비번 | 인증서 선택창 + 인증서비번 | 클라우드 창 + 비번 |
| `m_bCertLogin` | FALSE (직원은 항상) | TRUE | TRUE |
| MainFrm | `signOn()` → `signUSER` | `signOnCert()` → `signUSERc` | 같음 (`caCLOUD 11`로 모듈 전환) |
| 서명 대상 | **아이디** | 공백 1바이트 | 고정 문자열(신규 엔진) / 공백(벤더) |
| 서명 시점 | 서버가 DN 내려준 **뒤** | 로그인 버튼 때 **먼저** | 같음 |
| 서명 전송 | `AXISENCA` ("key\t"+PKCS#7) | `signUSERc` (PKCS#7 HEX) | 같음 |
| `m_pass` | 접속비번 | `"CERTLOGIN"` 표시 | 같음 |
| `m_cpass` | 인증서 **비번** (짧음) | 서명 **HEX** (~3858자) | 같음 |
| `m_strDN` | **비어 있음** | 고른 인증서 DN | 같음 |
| 웹 판정 | `PW` (짧음, GET 가능) | `CERT` (auth ~6300자 → POST) | `CERT` + `certType=cloud` |

## 2. 로그인 화면 — 방식 결정 (CertLogin.cpp)

- `OnInitDialog` 288~305: `LOGINTYPE TYPE==1 || m_staff` → `m_bCertLogin=FALSE` (+ CLOUDELOGIN 0), 아니면 TRUE
- `OnCert` 1379: TYPE=0 저장, ID/비번 칸 숨김, 인증서 시작 버튼만
- `OnGen` 1451: TYPE=1, CLOUDELOGIN=0 저장
- `OnBnClickedCloude` 3105 / `OnBnClickedCloudePcbtn` 3118: 레지스트리 CLOUDELOGIN 1/0 + `MainFrm::CludeUSE` → 위저드 `caCLOUD 11/12`
- `GetPassword` 925: 인증서 로그인이면 `m_pass = "CERTLOGIN"`
- MainFrm `axSIGNON` 3740: `m_bCertLogin ? signOnCert() : signOn()`

## 3. 서버와 주고받는 흐름

```
ID login
  signUSER(id, enc pw, ip, mac) --> server: id/pw check, sends registered cert DN
  wizard OnCertify: select cert by DN (no popup), open with typed cert pw, sign id
  AXISENCA("key\t"+PKCS#7(id)) --> server: verify --> login OK
  MainFrm m_strDN = (empty)

Cert login (PC / cloud)
  select popup + cert pw  (checked LOCALLY by cert module; wrong=2417 -> pibfenca E + DN, stop)
  sign + DN taken locally --> signUSERc(signature HEX, ip, mac; user/pass empty)
  server: verify signature/cert, find id by DN --> login OK (id|name -> SIGNONID, Guard.cpp:1870)
  runAXIS: pibfenca S + DN  (MainFrm.cpp:5414)
  MainFrm m_strDN = DN
```

- **로그인 판정은 `signUSERc`**. `pibfenca`는 보조 TR: E=PC에서 비번 틀림(서버는 모르므로 DN별 오류횟수를 서버에 맡김 → `ParseEnca` → `CCertErrDialog`), S=성공 후 통보.
- 클라우드도 클라우드가 주는 것은 **서명값**이고, 성공 여부는 우리 서버가 판정.
- 인증서 로그인 전에 ID 로그인 1회가 필요한 이유(추정): 서버에 **DN(또는 일련번호) → HTS 아이디** 연결이 있어야 인증서만으로 아이디를 찾음. 흔적: ID 로그인 때 서버가 DN을 내려줌, 오류 `[4259] 타기관 인증서 등록이 필요합니다`.

## 4. 무엇을 서명하나

| 경로 | 서명 내용 | 위치 |
|---|---|---|
| ID 로그인 | 로그인 아이디 | `Guard::SendCertLoginSign` `m_pCSSignFull(m_csLoginId)` |
| PC 인증서 | MainFrm이 넘긴 공백 1바이트 (`memset(ca,' ')`, `MAKELONG(caFULL,1)`) | MainFrm 8006 → WizardCtrl 564 → `Guard::CertifyFull` |
| 클라우드(신규 엔진) | `"abcdefghijklmnopqrstuvwxyz1234567890!@#$%^&*()-="` | `Guard::CertifyFull` 클라우드 분기 |
| 벤더 OCX | 공백 1바이트 | `DI_CAFULL` |

- 인증서 로그인은 내용이 경로마다 달라도 통하므로 서버는 **내용이 아니라 서명·인증서 유효성**만 보는 것으로 판단. ID 로그인은 기대값(아이디)이 있음.
- 3858자 = PKCS#7(서명 + **인증서 전체** ≈1.9KB)을 HEX로 바꿔 2배.

## 5. DN의 쓰임

| 쓰임 | ID 로그인 | 인증서 로그인 |
|---|---|---|
| 인증서 자동 선택 (서버가 DN 내려줌, `Guard::OnCertify` `m_pCSSelect`) | ✅ 위저드 안에서만 | – |
| `CertifyName` → MainFrm `m_strDN` (8019~8024) | – | ✅ |
| `pibfenca` (오류횟수 E / 성공 S) | – | ✅ |
| FDS `MMSG_GETDN_CERTIFY`(0x16) → `"|"+DN` (CX_FDS libctr.cpp 59) | **빈 값** (대체 `AXISENC.INI [FDS] DN`도 없음) | ✅ |

## 6. 웹 컨트롤(CX_WEBEDGE)로 가는 값

- `MainFrm::GetUserPassword` (25035): 인증서 로그인이면 `""`, 아니면 `m_pass`
- `MainFrm::GetCertPassword` (25045): `m_cpass` (ID=비번, 인증서=서명 HEX)
- `GetAuthParam`: `pw==""` 또는 `CERTLOGIN` → `CERT`(`&certpw=`), 아니면 `PW`(`&pw=`)
- 웹 `certpw`는 이름과 달리 **서명값**. IE는 URL 2083자 한도라 인증서 로그인은 반드시 POST (12-01 실측)
- 클라우드: `CEdgeWnd::CheckCloude()`(레지스트리 CLOUDELOGIN) → POST `certType=cloud`

## 7. 확인 필요 · 보안 메모

**서버 담당 확인**
- DN↔아이디 연결은 첫 ID 로그인 때 자동 등록인지, 인증서 등록 화면에서만인지 / 갱신 인증서는 유지되는지 / 기준이 DN인지 일련번호인지
- 인증서 로그인 서명은 고정 내용(재전송 방지 값 없음) → PKCS#7 서명시각 검사 여부. 웹 `certpw`도 동일
- `pibfenca S`의 의미(오류횟수 초기화?)
- ID 로그인 시 FDS DN 빈 값이 의도인지 (필요하면 `Guard::m_csDN` → MainFrm 전달 경로 추가)

**잠복 이슈**
- 팝업 인증서 POST 템플릿 `tab\edge.html`에 `certType` 없음 → 클라우드 사용자 팝업 웹로그인 실패 가능

**배포 전 로그 정리 (평문 노출)**
- `CertLogin.cpp` `SetPassword`(1000) / `GetCPass` / `SetCPass` 비번 `OutputDebugString`
- `MainFrm::GetUserPassword` `m_pass`, 6828/6891/6921 `m_pass`/`m_cpass`
- `MainFrm.cpp` 8021 `CERT DN [...]`, 4421 `[FDS] m_strDN` — DN에 실명 포함
