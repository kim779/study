# axislogin.dll — 로그인 정보와 원장(Ledger) 헤더 구조

## 목차

- [1. 한 줄 요약](#1-한-줄-요약)
- [2. 소스 위치와 두 트리](#2-소스-위치와-두-트리)
- [3. Export 함수](#3-export-함수)
- [4. 데이터는 두 층: 전역 로그인 정보 / 맵별 원장 헤더](#4-데이터는-두-층-전역-로그인-정보--맵별-원장-헤더)
- [5. 원장 헤더 생애주기 (맵 하나 기준)](#5-원장-헤더-생애주기-맵-하나-기준)
- [6. 맵 스크립트가 헤더를 고치는 경로](#6-맵-스크립트가-헤더를-고치는-경로)
- [7. GetLogin(id) — 로그인 정보 조회 경로](#7-getloginid--로그인-정보-조회-경로)
- [8. 원장 헤더 레이아웃 (HTS 정의 vs 서버 pbhdr)](#8-원장-헤더-레이아웃-hts-정의-vs-서버-pbhdr)
- [9. 진단 로그 (2026-12-08 추가)](#9-진단-로그-2026-12-08-추가)
- [10. 실측 결과 (잔고조회 IB12010B, 2026-12-08)](#10-실측-결과-잔고조회-ib12010b-2026-12-08)
- [11. 원장헤더 strm 추가 요청과 검토안 (보류)](#11-원장헤더-strm-추가-요청과-검토안-보류)
- [12. 남은 확인 사항](#12-남은-확인-사항)

---

## 1. 한 줄 요약

로그인 응답을 **전역(앱) 변수에 한 번 저장**하고, 원장(TH_LEDGER) 맵이 열릴 때마다 그 값으로 **맵 전용 원장 헤더(384바이트) 객체를 따로 만든다.** Wizard는 송신 직전 그 맵의 헤더를 통째로 복사해 전문 앞에 붙이고, 응답이 오면 응답 헤더로 그 맵의 헤더를 통째로 덮어쓴다. **맵끼리는 헤더를 공유하지 않는다.**

## 2. 소스 위치와 두 트리

| 트리 | 참조 솔루션 | 비고 |
|---|---|---|
| `src/DLL/login` | `AXIS/axis.sln` | 2026-12-08 진단 로그 추가한 쪽. 옛 `OutputDebugString` 로그(`[LEDGER] axGetLedgerEx…`) 남아 있음 |
| `src/ibks/dll/login` | `ibks/platform.sln`, `ibks/Wizard/Wizard.sln` | 02-19 수정본. 옛 로그 주석 처리, `GetLogin(3)` = `m_juno` 추가 |

두 트리 차이는 **로그 + `GetLogin` case 3 + vcxproj 출력 경로**뿐이고 `ledger.h` 포함 나머지는 동일하다(2026-12-08 diff).

| 파일 | 역할 |
|---|---|
| `libLogin.cpp` / `.def` | Export 함수 (C 인터페이스) |
| `login.cpp` (`CLogin`) | 로그인 응답(`_signR`) 파싱, 로그인 정보 보관 |
| `ledgerx.cpp` (`CLedger`) | 맵별 원장 헤더 객체 (`m_ledger[L_ledgerH]`), 스크립트용 IDispatch 프로퍼티 |
| `ledger.h` | `_ledgerH` 정의 (384바이트, 끝에 `epwd[44]`) |
| `axislogin.h` (`CAxisloginApp`) | 전역 `m_user/m_host/m_term/m_brno/m_cogb`, `m_login` |

## 3. Export 함수

Wizard `CGuard`가 `GetProcAddress`로 로드한다 (`ibks/Wizard/Guard.cpp:419-436`).

| Export | 호출측 (Wizard) | 동작 |
|---|---|---|
| `axLogin(NULL)` | 초기화 | `CLogin` 생성 |
| `axLogin(data)` | 로그인 응답 수신 | `CLogin::SetLogin` → 전역 저장 |
| `axLoginLedger(ledger)` | `Guard.cpp:5684` | 주어진 헤더 버퍼에 usid/pcip/brno/cogb/rcnt 채움 |
| `axLedger(mapH)` | `CGuard::GetLedger(mapH)` ← `Screen.cpp:207` | **`new CLedger`** (맵 전용 헤더) |
| `axGetLedger(ledger,pos,len)` | 송신(`Stream.cpp:338`), `SCREEN.GetLedger` | 헤더 일부/전체 읽기 (`len<=0` = 전체) |
| `axSetLedger(ledger,pos,len,data)` | 수신(`Stream.cpp:2545`), `SCREEN.SetLedger` | 헤더 일부/전체 쓰기 (`len<=0` = 전체) |
| `axGetLedgerEx(ledger,id)` | 크기/에러 조회 | getOK/getSIZE/getMsg/getEtype/getEcode |
| `axGetLedgerData(ledger,data,id)` | 수신 데이터 검사 | 위와 같되 외부 버퍼 기준 |
| `axLoginData(id)` | `CGuard::GetLoginData` | `CLogin::GetLogin(id)` (7장) |

### 3.1 함수별 용도와 실제 사용 예 (2026-12-08 소스 확인)

Wizard는 각 Export를 `CGuard` 래퍼로 감싸서 쓴다 (`Guard.cpp:5636~5700`).

| Export | CGuard 래퍼 | 실제 호출 위치 | 언제 / 무엇 |
|---|---|---|---|
| `axLogin(NULL)` | (직접) | `Guard.cpp:439` | Wizard 초기화 시 `CLogin` 객체 생성 |
| `axLogin("")` | (직접) | `Guard.cpp:1736` | 로그오프(`signOX`) 시 로그인 정보 초기화 |
| `axLogin(signB)` | (직접) | `Guard.cpp:1744` (`CGuard::Sign`, `signON`) | 로그인 응답 전체(`_signR`) 전달 → `SetLogin` 파싱, 전역 `m_user/m_term/m_brno/m_cogb` 저장. ID·공동인증·클라우드 공통 |
| `axLedger(mapH)` | `GetLedger(void* mapH)` | `Screen.cpp:207` (`CScreen::Attach`) | TH_LEDGER 맵이 열릴 때 맵 전용 `CLedger` 생성 (`parseParam`) |
| `axGetLedgerEx(ledger, id)` | `GetLedger(ledger, id)` | `Screen.cpp:208` (`getSIZE` → 384), `Screen.cpp:2117~2121` (`GuideLedger`: `getEtype`/`getEcode`/`getMsg` → 상태바 메시지·색), `Stream.cpp:2546` (`getOK`) | 헤더 크기·응답 에러정보 조회. id: `getOK`=-1, `getSIZE`=0, `getMsg`=1, `getEtype`=2, `getEcode`=3 (`axisvar.h:214`) |
| `axGetLedgerData(ledger, data, id)` | `GetLedger(ledger, data, id)` | `Screen.cpp:2698` (`OnFile`) | 파일 송수신 응답 버퍼(`datB`)의 헤더로 `getOK` 판정 |
| `axGetLedger(ledger, pos, len)` | `GetLedger(ledger, pos, len)` | `Screen.cpp:2150` (`CScreen::GetLedger(char*)` ← `Stream.cpp:338` 송신), `Screen.cpp:2164` (`SCREEN.GetLedger` 스크립트) | `len<=0` = 헤더 전체 → **송신 직전 복사 (strm 주입 지점)**. 부분 읽기는 스크립트용 |
| `axSetLedger(ledger, pos, len, data)` | `SetLedger(ledger, pos, len, data)` | `Screen.cpp:2141` (← `Stream.cpp:2545` 수신: 응답 헤더로 전체 덮어씀), `Screen.cpp:2158` (`SCREEN.SetLedger` 스크립트), `Screen.cpp:257` (pos=-1 → 무동작) | 헤더 쓰기. `len<=0` = 전체 |
| `axLedgerEx(ledger, data)` | `SetLedger(ledger, CString)` | `Client.cpp:3339` (`CClient::SetLedger`) ← `WizardCtrl.cpp:500` `axWizard(setSCN)` (AXIS가 화면번호 전달) | 본문(`LedgerEx`)이 주석 처리돼 **현재 무동작** (원래 헤더에 화면번호 기록용) |
| `axLoginLedger(ledger)` | `Ledger(char*)` | `Dll.cpp:274`, `Event.cpp:522` (`ledgerDLL` 메시지) | DLL 화면·컨트롤이 자체 `_ledgerH` 버퍼를 넘기면 usid/pcip/brno/cogb/rcnt 채움 → **DLL 경로 strm 주입 지점** |
| `axLoginData(id)` | `GetLoginData(id)` | `Dll.cpp:175/198/201`, `Event.cpp:430/453/456`, `WizardCtrl.cpp:547/616` | 로그인 정보 조회 (7장) |

**DLL 화면 사용 예** (`IB100300 SendOrder.cpp:77-100`):
```cpp
struct _ledgerH ledger;
FillMemory(&ledger, L_ledgerH, ' ');
m_pParent->SendMessage(WM_USER, ledgerDLL, (LPARAM)&ledger);   // -> axLoginLedger
CopyMemory(&ledger.svcd, (LPCTSTR)sSvcn, sizeof(ledger.svcd));  // DLL fills its own fields
...
return CString((char*)&ledger, L_ledgerH);                       // prepended to TR body
```

**맵 스크립트 사용 예**:
```vb
SCREEN.SetLedger 131, 2, "  "          ' -> axSetLedger (partial)
v = SCREEN.GetLedger(137, 1)           ' -> axGetLedger (partial)
If SCREEN.CreateObject("Ledger") Then  ' CLedger IDispatch
    LEDGER.Fkey = "7"                  ' -> CLedger::_setFkey
    LEDGER.Rcnt = "0025"
    GUIDE.Text = LEDGER.Emsg
End If
```

## 4. 데이터는 두 층: 전역 로그인 정보 / 맵별 원장 헤더

```
login DLL global (CAxisloginApp)  -- written only in SetLogin (login time)
  m_user, m_host, m_term, m_brno, m_cogb
        |
        | copied when each ledger map opens (CLedger::parseParam)
        v
  Map A : CLedger @addrA  [384 bytes]  <- Map A send/receive only
  Map B : CLedger @addrB  [384 bytes]  <- Map B send/receive only
```

- 전역값을 쓰는 곳은 `SetLogin`뿐이다. `CLedger` setter(`_setBrno` 등)는 **자기 `m_ledger`만** 고친다.
- 따라서 **한 맵이 헤더를 바꿔도 다른 맵에는 영향이 없다.** 영향은 **같은 맵의 다음 요청**에만 남는다.

## 5. 원장 헤더 생애주기 (맵 하나 기준)

| 단계 | 코드 | 내용 |
|---|---|---|
| ① 생성 | `Screen.cpp:207` → `axLedger` → `CLedger(mapH)` | 384바이트 공백 초기화 → `parseParam`: svcd(`trxH[3..]`), mkty/odrf/fkey(`trxH[0..2]`), usid/pcip/brno/cogb(전역), rcnt="0000" |
| ② 스크립트 수정 | `SCREEN.SetLedger`, `LEDGER.Xxx = …` | 6장 |
| ③ 송신 | `Stream.cpp:338` `screen->GetLedger(sysB)` → `GetLedger(m_ledger,0,-1)` | 헤더 전체를 송신 버퍼에 복사 |
| ④ 수신 | `Stream.cpp:2545` `screen->SetLedger(datB)` → `SetLedger(m_ledger,0,-1,datB)` | **응답 헤더로 전체 덮어씀** (연속키 next/nkey 유지 목적) |
| ⑤ 다음 송신 | ③ 반복 | ④에서 받은 서버 헤더 값이 그대로 다시 나간다 |

- `Screen.cpp:257` `SetLedger(m_ledger, -1, key, mapN)`은 pos=-1이라 범위검사에서 거부된다 → **무동작** (실측 `REJECT pos=-1 len=36`).

## 6. 맵 스크립트가 헤더를 고치는 경로

| 스크립트 | 경로 | 비고 |
|---|---|---|
| `SCREEN.SetLedger pos, len, data` | `CxScreen::_SetLedger` → `CScreen::SetLedger` → `axSetLedger` | `len<=0`이면 **헤더 전체** 덮어씀 |
| `SCREEN.GetLedger(pos, len)` | 같은 경로 읽기 | |
| `SCREEN.CreateObject("Ledger")` 후 `LEDGER.Svcd/Brno/Fkey/Rcnt/Next/Nkey/Odrf/Hsiz/Mkty/Skip/Epwd = …` | `xscreen.cpp:501` → `CLedger` IDispatch 직접 | 읽기전용: Type/Cono/Usid/Cogb/Puip/Pcip/Dept/Lang/Time/Ecod/Eknd/Svrm/Eact/Emsg/Term |

- 예: `SCREEN.SetLedger 131,2,"   "` → 131~132 두 바이트 공백 (HTS 정의 `fil1` 앞 2바이트 = 서버 `pbhdr.extr` 예외처리).
- 맵 VBScript는 `axWizard`/`GetLoginData`를 직접 부를 수 없다 (`SYSTEM` 객체에 해당 메서드 없음).

## 7. GetLogin(id) — 로그인 정보 조회 경로

`axLoginData(id)` → `CLogin::GetLogin(id)`. 호출자는 Wizard `CGuard::GetLoginData`뿐.

| id | 값 | Wizard 사용처 |
|---|---|---|
| 0 | `m_brno` | `deptCC`(Dll.cpp/Event.cpp), `getDEPT`(WizardCtrl.cpp:547) |
| 1 | 빈 값 | `dateCC` |
| 2 | `m_cani` (계좌입력 가능) | `orderCCx` |
| 3 | `m_juno` (`ibks/dll/login`만) | `axWizard(0x26 | id<<16)` 범용 경로로만 도달, 소스상 호출처 미발견 |

로그인 응답 `infox`(탭 구분) 순서: cogb, cani, brno, utyp, ctyp, otpf, misf, juno, name, lcog, lpci, lpui, litm, lotm, day0, day1, day2, nick. 별도로 `signR->sign` → `m_user`, **`signR->termN[8]` → `m_term`** (DLL 안에서는 저장만 하고 미사용).

## 8. 원장 헤더 레이아웃 (HTS 정의 vs 서버 pbhdr)

0~161 기본 헤더는 같다. 162 이후 구간이 다르게 나뉘어 있다.

| 위치 | HTS `_ledgerH` | 서버 `pbhdr` (2026-12 문서) |
|---|---|---|
| 131~136 | `fil1[6]` | `extr[2]`(131) + `smsf`(133) + `fil2[3]` |
| 162~171 | `fep3[10]` | `wcod[4]`, `fil1`, `sndf`, `fil2[4]` |
| 172 / 173 | `mkty` / `odrf` | `mkty` / `odty` |
| 174~190 | `evid[4]`, `svrm[12]`, `skip` | 같음 |
| 191~239 | `fil2[49]` | `sjmf`, `csym[8]`, `htsb[8]`, `mtsc~rmsi`, `puip[12]`, **`strm[8]`(228)**, **`fil3[4]`(236)** |
| 240~339 | `eact`, `emsg[99]` | 같음 |
| 340~383 | `epwd[44]` (암호화 헤더) | ENCRYPT 44 |

서버 228~239 = HTS `fil2[37..48]`.

## 9. 진단 로그 (2026-12-08 추가)

`src/DLL/login`에 `axlog.h`(모듈 태그 `LOGINX`), Wizard `Screen.cpp`에 추가. DebugView 필터 `*LEDGER*`.

| 키워드 | 모듈 | 시점 | 볼 것 |
|---|---|---|---|
| `[OnSign-response]` | WIZARD | 로그인 응답 | `termN=` |
| `[LEDGER-LOGIN]` | LOGINX | `SetLogin` 끝 | term/brno/cogb (중간 return 경로에서는 안 찍힘) |
| `[LEDGER-BIND]` | WIZARD | `Screen::Attach` | 맵 ↔ `ledger=%p` |
| `[LEDGER-NEW]` | LOGINX | `parseParam` | 초기 svcd/mkty/odrf/fkey/brno |
| `[LEDGER-SCRIPT]` | WIZARD | `SCREEN.SetLedger` | 맵, pos, len |
| `[LEDGER-PROP]` | LOGINX | `LEDGER.Xxx =` | 이전값 → 새값 (`epwd`는 길이만) |
| `[LEDGER-GET]` | LOGINX | 전체 읽기(송신 직전) | `fil1`, `fil2tail`(228~239) |
| `[LEDGER-SET]` | LOGINX | 부분 / `FULL`(응답) / `REJECT` | `fil2tail` |
| `[LEDGERCHK]` | WIZARD | `MakeStream` 송신 버퍼 | 최종 헤더 |
| `[SetDataH-ledger]` | WIZARD | 수신 | 응답 헤더 |

주의: `[LEDGER-BIND]`의 `map=`은 `m_client->m_mapN`(본화면)이라 내장 맵이면 실제 맵과 다르다. 정확히 하려면 `m_mapH->mapN`.

## 10. 실측 결과 (잔고조회 IB12010B, 2026-12-08)

1. `NEW` svcd=SONAQ411 mkty=1 odrf=1 fkey=C brno=000 → `BIND` size=384
2. `SET REJECT pos=-1 len=36` (Screen.cpp:257 무동작 확인)
3. `PROP` rcnt 0000→0001, fkey →C, rcnt 0001→0008 (맵 스크립트가 직접 대입)
4. `GET` fil1=[공백6] **fil2tail=[공백12]** → `LEDGERCHK` fil2=[공백49]
5. 응답 `SET FULL` fil2tail=[공백12] — 서버도 이 영역을 공백으로 돌려줌
6. `LEDGERCHK`의 `term`(99~106 매체코드)·`pbid`가 Wizard 단계에서는 공백 → 이후 단계(axSock 등)에서 채우는 것으로 추정, 미확인

결론: 이 화면은 228~239를 쓰지 않는다. 응답마다 헤더가 덮어써지므로 헤더에 값을 유지하려면 **송신 직전(`GetLedger` 전체 읽기)에 매번** 넣어야 한다.

## 11. 원장헤더 strm 추가 요청과 검토안 (보류)

요청(디지털개발부, 2026-12-07, `D:\src\IBKS\기획\원장헤더변경`): `uibk.ui.xxxx[12]`(228~239) → `strm[8]` + `fil3[4]`. 모든 원장 요청에 **로그인 때 받은 자기 세션 term**을 ASCII 왼쪽정렬·공백채움으로 넣는다. 목적은 다른 세션에서 만든 전문을 복사해 재전송하는 요청 식별. 서버 1차는 기록만, 2차에 불일치·미전송 차단 검토.

검토안 (코드 미적용):
- 세션 term 후보: 로그인 응답 `termN[8]` → `app->m_term` (확인 필요).
- `ledger.h`: `fil2[49]` → `fil2[37]` + `strm[8]` + `fil3[4]` (크기 불변).
- `CLedger::GetLedger`의 `length <= 0` 블록에서 매 송신마다 `strm`=공백 후 `m_term` 복사, `fil3`=공백.

**2026-12-08 상태: 헤더 메모리를 건드리는 방식 대신 다른 솔루션 도입 이야기가 있어 보류.**

도입 검토 중인 솔루션(전해 들은 내용, 미확정): 로그인 시 서버가 **토큰**을 내려주고, 클라이언트는 **SAFEBOX**(메모리 보안 공간)에 보관, 원장 송신 시 토큰으로 **데이터 서명** → 서버가 검증. 세션 바인딩 + 메시지 인증(HMAC 계열) 방식. 붙는 지점 후보:

| 시점 | 후보 위치 | 비고 |
|---|---|---|
| 토큰 수신·보관 | 로그인 응답 처리 (`WizardCtrl` OnSign / `CLogin::SetLogin`) | SAFEBOX 저장 |
| 서명 | Wizard `CStream::MakeStream` (헤더+본문 조립 후, `[LEDGERCHK]`·DataGuard `CheckSend` 부근) | 본문까지 서명하려면 login DLL `GetLedger`가 아니라 여기 |
| 재로그인·재접속 | 토큰 재발급 시 교체 | |

상세 검토(용어, 토큰 수명, 확인 질문)는 [LedgerSign_Token.md](LedgerSign_Token.md).

### 회신 항목 조사 (2026-12-08)

**① 228~239에 값을 넣는 화면·모듈**
- 맵 소스 `SetLedger` 사용처는 2종뿐: `131, 2`(9건: IB594016, IB810122 계열)과 **`228, 12` 1건**.
- `228, 12`는 `map_src/IB/IB8/IB170900` (`MAPDESC("CDD대상확인")`, TRXH `…SAMFQ014`, `SCREEN.SetLedger 228, 12, "123456789012"`) — 더미값을 넣는 **테스트 맵**으로 보임.
  - 같은 이름의 정식 `IB1/IB170900`은 `[1709]전제`(종합잔고)이고, 배포본 `C:\IBKS\…\map\IB\IB1\IB170900`에는 `SAMFQ014`/`123456789012`가 없음 → **운영 미배포**. 같은 MAPNAME이라 빌드 시 덮어쓸 위험은 있음.
- C++ 소스에서 228~239(`fil2[37..]`)에 쓰는 코드 없음.

**② DLL 화면은 `CLedger`를 거치지 않는다 (중요)**
- `CONTROL`/`APPL`/`IBK_DRFN` 등 86개 파일이 `_ledgerH`를 **자체 버퍼로 직접 조립**한다. 예: `IB100300 주식클릭주문 SendOrder.cpp:77-100` — 공백 채움 → `SendMessage(WM_USER, ledgerDLL, &ledger)` → Wizard `Dll.cpp:274` → `CGuard::Ledger` → **`axLoginLedger`**(usid/pcip/brno/cogb/rcnt) → svcd/usid/brno/mkty/odrf 직접 덮어씀 → 데이터 앞에 붙여 송신.
- 따라서 원장 헤더를 만드는 경로는 두 갈래:

| 경로 | 헤더 생성 | strm을 넣을 수 있는 지점 |
|---|---|---|
| 맵(TH_LEDGER) | `CLedger` (`parseParam` → `GetLedger`) | `CLedger::GetLedger` 전체 읽기 |
| DLL 화면·컨트롤 | 자체 `_ledgerH` + `ledgerDLL`→`axLoginLedger` | `axLoginLedger` (단, 이후 DLL이 덮어쓰거나 `ledgerDLL`을 안 부르면 누락) |

- 헤더 값으로 보안 기능을 구현하면 두 경로 + 별도 프로세스(OpenAPI 등)를 모두 챙겨야 함 → Wizard 송신부 한 곳에서 처리하는 토큰 서명 방식이 구조상 유리.

### strm 적용·검증 (2026-12-08, `src/DLL/login`)

적용: `ledger.h` `fil2[49]` → `fil2[37]`+`strm[8]`+`fil3[4]`, 공통 함수 `StampSessionTerm()`(ledgerx.cpp, 선언 ledgerx.h 클래스 밖) — `app->m_term`(=`termN`)을 `strm`에 왼쪽정렬·공백채움, `fil3` 공백. 호출: `CLedger::GetLedger` 전체읽기(맵 경로), `axLoginLedger` 끝(DLL 경로). Wizard는 진단 로그만 추가(`[LEDGER-DLLSEND]`, Guard.cpp `Write(1)`).

| 경로 | 로그 | 결과 |
|---|---|---|
| 로그인 | `[LEDGER-LOGIN] term=[CH005797]` | 8자리 ASCII |
| 맵 (SAMFQ014/SACMQ913/SFCAT006/SACMT289) | `[LEDGER-GET]`·`[LEDGERCHK]` fil2 뒤 12 = `CH005797    ` | 정상, 연속조회(응답 덮어쓰기 후)도 재주입 |
| DLL (IB100300 SACMT238, PIHOSCHG / IBXXXX01 SONAQ452) | `[LEDGER-DLL]`·`[LEDGER-DLLSEND]` `strm=[CH005800    ]` | 정상 |
| 재로그인 | CH005797 → CH005800 | 새 세션 값으로 교체됨 |

부수 확인: 기존 `term`(매체코드)·`pbid`는 첫 요청엔 공백, 서버 응답 헤더에 채워져 다음 요청부터 실림 → 클라이언트 작업 불필요. 서버 응답에도 `strm` 값이 그대로 돌아옴.

## 12. 남은 확인 사항

- [ ] 로그인부터 로그 캡처: `[OnSign-response] termN` = `[LEDGER-LOGIN] term` 인지
- [ ] `termN`이 서버가 말하는 세션 term인지 (디지털개발부)
- [ ] 재접속 시 `SetLogin` 재호출 여부
- [ ] 로그인 DLL을 거치지 않는 원장 경로: OpenAPI(`ibkconnector`), 차트(`IBK_DRFN`) — 자체 `ledger.h`/`IO.h` 사본 사용
- [ ] 운영 배포 DLL 빌드 트리 (`DLL/login` vs `ibks/dll/login`)
- [ ] 맵 소스에서 `SetLedger` pos≥191 또는 len≤0 사용처 검색
