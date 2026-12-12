---
project: HTS 고도화
category: 분석문서 소스 대조
status: 진행중
updated: 2026-11-29
---

# axis-protocol-master 소스 대조 기록

[axis-protocol-master.html](axis-protocol-master.html)(AXIS 송수신 프레임 통합 명세)을 현행 HTS 클라이언트 소스와 장별로 대조한 기록입니다. 장이 끝날 때마다 아래에 추가합니다.

## 목차

- [대조 기준](#대조-기준)
- [진행 현황](#진행-현황)
- [1장 전체 구조](#1장-전체-구조)
- [2장 G/W HEADER (12 byte)](#2장-gw-header-12-byte)
- [문서에 반영할 보충 사항](#문서에-반영할-보충-사항)
- [소스에서 발견한 참고 사항](#소스에서-발견한-참고-사항)
- [다음 장에서 확인할 것](#다음-장에서-확인할-것)
- [변경 이력](#변경-이력)

---

## 대조 기준

- **HTML 문서의 시점**: 서버 쪽 시각입니다. IN은 클라이언트 → 서버, OUT은 서버 → 클라이언트입니다. 근거는 패킷 로그(P), 서버 소스(S), 서버 헤더(H), AS-IS 명세서(D)입니다.
- **우리 소스의 시점**: 클라이언트 쪽입니다. 소켓 OCX(`src/ibks/sock`)가 G/W 프레임을 만들고 해석합니다.
  - 구조체·상수: [h/axisfm.h](../../../src/ibks/h/axisfm.h)
  - 수신·송신: [sock/Stream.cpp](../../../src/ibks/sock/Stream.cpp)
  - 세션 시작: [sock/SockCtrl.cpp](../../../src/ibks/sock/SockCtrl.cpp), 수신 분배: [sock/Wsh.cpp](../../../src/ibks/sock/Wsh.cpp)
- **판정 표기**
  - **일치**: 문서와 소스가 같습니다.
  - **보충**: 문서에 "미관측", "형식 미상"으로 남은 부분을 소스로 확인했습니다.
  - **차이**: 문서와 소스가 다릅니다.
  - **확인 필요**: 소스만으로는 결론을 낼 수 없습니다.
- 소스 줄 번호는 2026-11-29 기준입니다. 소스는 수정하지 않았습니다.

## 진행 현황

| 장 | 내용 | 상태 |
|---|---|---|
| 1 | 전체 구조 | 완료 (2026-11-26 1차, 2026-11-29 재대조·기록) |
| 2 | G/W HEADER | 완료 (2026-11-26 1차, 2026-11-29 재대조·기록) |
| 3 | AXIS HEADER (24 byte), `h/axis.h` `_axisH` | **다음** |
| 4~13 | 압축·암호화, 연속, 실시간, FMS, 세션 흐름 등 | 대기 |

> 11-26에 회사 PC에서 1차 대조를 했지만 결과가 문서로 남지 않아, 11-29에 노트북에서 다시 대조하고 이 파일에 기록했습니다.

---

## 1장 전체 구조

### 1.1 계층

문서의 구조: TCP 스트림을 `fe fe` + DLEN으로 G/W 프레임 단위로 자르고, 본문은 SESS에 따라 TR(AXIS HEADER + TRAN-DATA) 또는 RTS 묶음입니다.

클라이언트 수신 흐름:

```mermaid
flowchart TD
    A["OnReceive<br/>Stream.cpp:127<br/>최대 4,096 byte씩 수신"] --> B{"상태 m_flow"}
    B -->|"_frameF_"| C["fe 2개 확인<br/>:156-166"]
    C --> D["_frameH_ 12 byte 수집<br/>DLEN atoi → m_rcvL<br/>:169-186"]
    D -->|"DLEN 0"| F
    D -->|"DLEN > 0"| E["_frameD_ 본문 DLEN byte<br/>:188-192"]
    E --> F["ParseFrame<br/>:224"]
    F -->|"CTRL 0x01"| G["stat_PACK이면 LZW 해제<br/>m_chain에 이어 붙임"]
    G -->|"CHCK 0x08 있음"| A
    G -->|"CHCK 0x08 없음"| H{"SESS"}
    H -->|"0x02 / 0x06"| I["m_rsm 리소스 처리"]
    H -->|"그 외"| J["m_wsh->Dispatch<br/>0x08 → ParseRTM(실시간)"]
    F -->|"CTRL 0x04"| K["POLL 응답 송신"]
    F -->|"CTRL 0x90 / 0x99"| L["오류 표시<br/>0x99면 연결 종료"]
```

| 문서 내용 | 소스 | 판정 |
|---|---|---|
| G/W 프레임 = HEADER 12 + 본문 DLEN | `L_fmH = sizeof(_fmH)` = 12, 본문은 `datL` 길이만큼 수집 ([Stream.cpp:169-192](../../../src/ibks/sock/Stream.cpp#L169-L192)) | 일치 |
| 압축(CHCK 0x02)이면 G/W 뒤 전체가 LZW (AXIS HEADER 포함) | G/W 본문 전체를 먼저 해제하고 그 결과를 이어 붙임 ([:228-247](../../../src/ibks/sock/Stream.cpp#L228-L247)). AXIS HEADER는 해제 뒤 상위(Wsh)에서 해석 | 일치 |
| 분할 시 첫 조각만 AXIS HEADER, 이후 조각은 데이터만 | CHCK 0x08이 있으면 `m_chain`에 계속 붙이고, 0x08이 빠진 조각에서 한 번에 넘김 ([:249-306](../../../src/ibks/sock/Stream.cpp#L249-L306)). G/W 단계에서는 AXIS HEADER를 보지 않음 | 일치 |
| 프레임당 트랜잭션은 항상 1개 (AS-IS의 N개 구조 미사용) | G/W 단계에서는 묶음 전체를 한 번에 넘김. 안에서 N개를 나누는지는 Wsh(3장 범위) | 3장에서 확인 |
| RTS = SESS 0x08, 본문 = (R-HEADER 6 + R-DATA) × n | `ssM_SM 0x08` "shared memory manager (ticker, sise)" → `CWsh::ParseRTM` ([Wsh.cpp:153-171](../../../src/ibks/sock/Wsh.cpp#L153-L171)) | 일치 (R-HEADER는 6장 범위) |
| 접속 직후 리소스 다운로드(RSC) 레코드는 G/W 프레임이 아님 (8.1) | 클라이언트는 리소스 단계도 `WriteData`(G/W, SESS 0x02)로 보냄 ([:330-354](../../../src/ibks/sock/Stream.cpp#L330-L354)) | **확인 필요** (8장에서) |

### 1.2 송신 처리 순서

문서의 서버 송신 순서는 ① 업무 데이터 → ② 업무 연속 → ③ 암호화 → ④ AXIS 부착 → ⑤ 전송 분할 → ⑥ 압축 → ⑦ G/W 부착입니다. 클라이언트(IN)는 ②·⑤가 없고, ⑥은 "압축 결과가 원본보다 작을 때만" 적용한다고 되어 있습니다.

소켓 OCX는 ⑥·⑦만 담당합니다(①~④는 Wizard 쪽, 3·4장 범위).

| 문서 내용 (클라이언트 IN) | 소스 `CStream::WriteData` ([:376-416](../../../src/ibks/sock/Stream.cpp#L376-L416)) | 판정 |
|---|---|---|
| ⑤ 전송 분할 없음 | 받은 데이터를 프레임 하나로 보냄. CHCK 0x08을 세우는 코드 없음 | 일치 |
| ⑥ 압축 결과가 작을 때만 압축 | 항상 압축을 시도하고, `nBytes >= ndat`(안 줄었음)이거나 실패(`<= 0`)면 원문을 보냄. 줄었을 때만 `stat_PACK` | 일치 |
| (문서에 없음) 압축 구현 | `lzwcodec.dll`이 로드되면 `LZW_Compress`, 없으면 내장 `CCompress`로 대체 ([:38-46](../../../src/ibks/sock/Stream.cpp#L38-L46), [:391-394](../../../src/ibks/sock/Stream.cpp#L391-L394)) | 보충 |
| ⑦ G/W 부착, DLEN = 실제 본문 byte 수 | 압축 후 길이를 `%05d`로 기록 ([:404-405](../../../src/ibks/sock/Stream.cpp#L404-L405)) | 일치 |

---

## 2장 G/W HEADER (12 byte)

### 2.1 배치

| offset | 문서 이름 | 소스 `_fmH` ([axisfm.h:24-32](../../../src/ibks/h/axisfm.h#L24-L32)) | 크기 | 판정 |
|---|---|---|---|---|
| 0~1 | SOF | `fmF[2]` frame flag | 2 | 일치 |
| 2 | CTRL | `fmC` frame control | 1 | 일치 |
| 3 | SESS | `ssM` session manager | 1 | 일치 |
| 4 | CHCK | `stat` state | 1 | 일치 |
| 5~6 | RSVD | `rsvB[2]` reserved | 2 | 일치 |
| 7~11 | DLEN | `datL[5]` following data length | 5 | 일치 |

모든 멤버가 char 계열이라 구조체 패딩이 없고, 크기는 정확히 12 byte입니다.

### 2.2 필드별 대조

#### SOF (offset 0~1)

- 문서: `0xfe 0xfe`. 모든 프레임에서 관측됐습니다.
- 소스: `fmF_FS 0xfe` ([axisfm.h:39](../../../src/ibks/h/axisfm.h#L39)). 송신은 항상 `fe fe`로 채웁니다.
- 수신 동작 ([Stream.cpp:156-166](../../../src/ibks/sock/Stream.cpp#L156-L166)): `0xfe`를 받을 때마다 `m_flow = m_idx`로 바꿉니다. 첫 `fe`는 `_frameF_` 상태를 유지하고, 두 번째 `fe`에서 `_frameH_`로 넘어갑니다. `fe` 외의 값이 오면 처음부터 다시 찾습니다.
- **판정: 일치.**

#### CTRL (offset 2)

| 값 | 문서 (AS-IS / 실측) | 소스 상수 ([axisfm.h:46-54](../../../src/ibks/h/axisfm.h#L46-L54)) | 클라이언트 동작 | 판정 |
|---|---|---|---|---|
| 0x01 | normal / 관측 | `fmC_NRM` | 본문 처리, 송신 데이터 프레임도 0x01 | 일치 |
| 0x02 | 문서에 없음 | `fmC_ACK` | 받으면 무시. 서버가 ACK를 요청하면 보냄 (아래 CHCK 0x01) | **보충** |
| 0x03 | 문서에 없음 | `fmC_NAK` | 받으면 "AXIS/NAK ERROR" 오류 표시. 모르는 CTRL을 받으면 NAK 송신 ([:282](../../../src/ibks/sock/Stream.cpp#L282)) | **보충** |
| 0x04 | POLL, 수신하면 응답 필수 / 관측 | `fmC_PLL` | 즉시 POLL 응답 ([:279-280](../../../src/ibks/sock/Stream.cpp#L279-L280)) | 일치 |
| 0x05 | 리소스 다운로드 스킵(구두 확인) / 미관측 | `fmC_SSM` session manager | **클라이언트가 접속 직후 보내는 세션 선택 프레임**. 아래 별도 설명 | **보충** |
| 0x90 | error message display / 미관측 | `fmC_ERR` | 본문을 오류로 표시하고 ACK 요청에 응답 ([:264-271](../../../src/ibks/sock/Stream.cpp#L264-L271)) | 일치 (미관측) |
| 0x99 | error display & stop / 미관측 | `fmC_ERR2` | 오류 표시 후 `false` 반환 → 연결 종료 | 일치 (미관측) |

**CTRL 0x05 = 세션 선택.** `CStream::RunStream(ssm)`([:314-328](../../../src/ibks/sock/Stream.cpp#L314-L328))이 본문 없는 12 byte 프레임 `fe fe 05 <SESS> 00 20 20 30 30 30 30 30`을 보냅니다. SESS에 원하는 세션을 담습니다. 호출 위치는 [SockCtrl.cpp:278-297](../../../src/ibks/sock/SockCtrl.cpp#L278-L297)입니다.

| 접속 모드 | 보내는 SESS | 의미 |
|---|---|---|
| `modeRM` / `modeRMx` | 0x02 `ssM_RM` | 리소스 매니저로 시작 (파일 버전 확인·다운로드) |
| `modeWS` | 0x01 `ssM_WS` | 리소스 단계 없이 바로 TR 세션 = 문서의 "리소스 다운로드 스킵" |
| `modeWM` | 0x04 `ssM_WM` | workshop manager |
| 그 외 | 0x02 + 버전 요청 | 외부 플랫폼 버전 매니저 |

문서에서 "구두 확인, 미관측"으로 남은 0x05는 클라이언트 송신(IN) 프레임입니다. 로그 앞부분(접속 직후)의 IN 방향에서 `fe fe 05`를 찾으면 실측으로 확정할 수 있습니다.

#### SESS (offset 3)

| 값 | 문서 실측 | 소스 상수 ([axisfm.h:59-68](../../../src/ibks/h/axisfm.h#L59-L68)) | 판정 |
|---|---|---|---|
| 0x01 | TR, POLL 응답 | `ssM_WS` workstation transaction. POLL 응답도 0x01로 보냄 ([:365](../../../src/ibks/sock/Stream.cpp#L365)) | 일치 |
| 0x08 | RTS | `ssM_SM` shared memory manager (ticker, sise) | 일치 |
| 0x00 | 서버 POLL (AS-IS에 없는 값) | 상수 없음. POLL은 CTRL만 보고 처리해서 SESS 값은 쓰지 않음 | 일치 |
| 0x02 | 문서에 없음 | `ssM_RM` resource manager. 접속 직후 리소스 단계 | **보충** (8장과 연결) |
| 0x04~0x07, 0x09, 0x0a, 0x99 | 문서에 없음 | `ssM_WM`, `ssM_PR`, `ssM_SN`(화면 맵), `ssM_UD`, `ssM_FTP`, `ssM_AP`(승인), `ssM_END` | 보충 (현행 사용 여부는 확인 필요) |

수신 분배 ([Stream.cpp:288-305](../../../src/ibks/sock/Stream.cpp#L288-L305), [Wsh.cpp:153-](../../../src/ibks/sock/Wsh.cpp#L153)): 0x02·0x06은 리소스 처리(`m_rsm`)로, 나머지는 `m_wsh`로 갑니다. Wsh에서 0x08은 `ParseRTM`(실시간), 0x07은 `WFM_PUSH`, 0x01은 TR 처리입니다.

#### CHCK (offset 4)

| 비트 | 문서 | 소스 상수 ([axisfm.h:77-82](../../../src/ibks/h/axisfm.h#L77-L82)) | 클라이언트 동작 | 판정 |
|---|---|---|---|---|
| 0x01 | ACK 요청, 미관측, ACK Frame 형식 미상 | `stat_RSP` request response | 받은 프레임에 있으면 ACK를 보냄. 송신 시에는 `WriteData(…, wait=true)`일 때만 세우는데 **호출하는 곳이 없음** | **보충** (ACK 형식은 아래) |
| 0x02 | LZW 압축 (AS-IS에 없음) | `stat_PACK` compress frame | 수신 시 해제, 송신 시 압축이 줄었을 때만 | 일치 |
| 0x04 | 문서에 없음 ("-") | `stat_BCC` xor BCC include | 있으면 본문 뒤 1 byte BCC(XOR \| 0x20)를 검사. 클라이언트는 송신 시 안 세움 | **보충** (미사용) |
| 0x08 | 뒤 조각 있음 (전송 분할) | `stat_CONF` continuous frame | 0x08이 빠질 때까지 이어 붙임 | 일치 |
| 0x20 | 항상 set, POLL 응답만 0x00 | `stat_WS` workstation frame indicator | 데이터 송신은 항상 0x20. POLL·ACK 응답과 세션 선택(0x05)은 0x00 | 일치 |
| 0x40 | 문서에 없음 | `stat_COM` COM# async | 소스에서 쓰는 곳 없음 | 보충 (미사용) |

**ACK Frame 형식 (문서의 "형식 미상" 보충).** `CStream::ResponseFM(fmC)`([:356-374](../../../src/ibks/sock/Stream.cpp#L356-L374))가 POLL 응답과 ACK/NAK를 같은 모양으로 만듭니다.

```text
fe fe <CTRL> 01 00 20 20 30 30 30 30 30
      CTRL: 04 POLL 응답 / 02 ACK / 03 NAK
      SESS 01, CHCK 00, RSVD "  ", DLEN "00000"
```

- POLL 응답은 항상 보냅니다.
- ACK/NAK는 받은 프레임에 CHCK 0x01이 있을 때만 보냅니다. 서버가 0x01을 안 세우니 실측에 나오지 않는 것과 맞습니다.
- 코드에 `stat = stat_WS;` 다음 줄 `stat = 0;`이 있어 결과는 0x00입니다. 문서의 "POLL 응답만 CHCK 0x00"과 일치합니다.

#### RSVD (offset 5~6)

- 문서: IN `20 20`, OUT `02 00` (방향별 고정).
- 소스: 송신은 모든 프레임에서 공백 2개(`20 20`)로 채웁니다(`FillMemory(rsvB, 2, ' ')`). 수신 시에는 값을 보지 않습니다.
- **판정: 일치.** OUT의 `02 00`이 무슨 뜻인지는 서버 쪽에서 확인해야 합니다. 클라이언트에는 근거가 없습니다.

#### DLEN (offset 7~11)

- 문서: 자기 자신을 뺀 본문 길이, ASCII 5자리. 압축이면 압축 후 길이입니다.
- 소스 송신: 압축 후 길이를 `%05d`로 기록합니다.
- 소스 수신: 5자리를 복사해서 `atoi`로 읽고, 그 길이만큼 본문을 모읍니다([:175-178](../../../src/ibks/sock/Stream.cpp#L175-L178)). BCC는 DLEN에 포함되지 않습니다(`axisfm.h` 주석 "does not include BCC").
- **판정: 일치.**

### 2.3 관측값 해석

문서의 관측값을 소스 상수로 읽으면 다음과 같습니다.

| 문서 예시 | 해석 |
|---|---|
| `fe fe 04 00 20 02 00 30 30 30 30 30` (서버 POLL) | CTRL `fmC_PLL`, SESS 0x00, CHCK `stat_WS`, RSVD OUT `02 00`, DLEN 0 |
| `fe fe 01 01 22 20 20 30 30 30 39 34` (TR 요청 압축) | CTRL `fmC_NRM`, SESS `ssM_WS`, CHCK `stat_WS\|stat_PACK`, RSVD IN `20 20`, DLEN 94 → 클라이언트 `WriteData`가 만든 프레임 그대로 |
| CHCK 0x2a | `stat_WS\|stat_CONF\|stat_PACK`, 압축 + 뒤 조각 있음 |

---

## 문서에 반영할 보충 사항

HTML 문서를 고칠 때 넣을 내용입니다. 클라이언트 소스가 근거이니 판정 근거에 "C(클라이언트 소스)"를 추가하는 방안을 제안합니다.

1. **CTRL 0x05**: "리소스 다운로드 스킵"이 아니라 **클라이언트의 세션 선택 프레임**이고, SESS에 0x01(WS)을 담으면 리소스 단계를 건너뜁니다. 로그 IN 방향 접속 직후에서 `fe fe 05`로 실측 확인을 권합니다.
2. **CTRL 0x02 ACK / 0x03 NAK**: AS-IS 표에 없는 값을 추가합니다.
3. **ACK Frame 형식**: `fe fe 02 01 00 20 20 "00000"`. CHCK 0x01을 받은 경우에만 보냅니다.
4. **CHCK 0x04 BCC, 0x40 COM**: 정의는 있으나 현행 클라이언트 송신에서 쓰지 않습니다.
5. **SESS 0x02 등**: 리소스 단계는 SESS 0x02로 G/W 프레임을 씁니다. 8.1절의 "RSC 레코드는 G/W 프레임이 아님"과 충돌하는지 8장 대조 때 확인합니다.

## 소스에서 발견한 참고 사항

프로토콜 대조 범위 밖이지만 고도화 때 참고할 기존 코드의 약점입니다. 모두 현행 동작이고 이번에 고친 것은 없습니다.

| 위치 | 내용 | 현재 영향 |
|---|---|---|
| [Stream.cpp:178-192](../../../src/ibks/sock/Stream.cpp#L178-L192) | DLEN 상한 검사가 없음. 수신 버퍼는 `12 + 32K + 1`(`maxIOs`)인데 DLEN은 최대 99,999까지 들어올 수 있음 | 서버가 8,192 단위로 나눠 보내서 정상 운영에서는 안 넘음. 비정상 프레임이면 버퍼를 넘어 씀 |
| [Stream.cpp:178](../../../src/ibks/sock/Stream.cpp#L178) | DLEN을 `atoi`로만 읽고 숫자인지 검사하지 않음 | 깨진 헤더면 0 또는 잘못된 길이로 처리돼 다음 프레임까지 어긋남 |
| [Stream.cpp:195-206](../../../src/ibks/sock/Stream.cpp#L195-L206) | BCC 오류 시 메시지를 버퍼에 쓰기만 하고 알리지 않음 | BCC를 안 쓰니 실제로는 안 탐 |
| [Stream.cpp:249-260](../../../src/ibks/sock/Stream.cpp#L249-L260) | 분할 조각마다 `m_chain`을 새로 할당하고 전체를 복사 | 조각이 많은 대용량 응답에서 복사량이 커짐 (기능 문제는 아님) |
| [Stream.cpp:376-416](../../../src/ibks/sock/Stream.cpp#L376-L416) | 송신 크기 검사 없음. 출력 버퍼는 `12 + 32K + 1` | 32K 넘는 송신이 있으면 넘어 씀. 클라이언트 송신은 보통 작음 |
| [Wsh.cpp:155](../../../src/ibks/sock/Wsh.cpp#L155) | 데이터 프레임의 SESS 값 0은 `ssM_OPEN`(접속 이벤트)과 같은 값 | 서버가 SESS 0x00은 POLL에만 쓰고 POLL은 G/W 단계에서 끝나므로 지금은 문제없음 |

## 다음 장에서 확인할 것

- **3장 AXIS HEADER 24 byte**: [h/axis.h](../../../src/ibks/h/axis.h) `_axisH` 필드와 문서 필드를 맞춥니다(msgK/stat/auxs/winK/unit ↔ MSGK/ACTF/CHKF/XWIN/YWIN). 해석 위치는 Wsh의 TR 처리(`ssM_WS`)부터 따라갑니다.
- 1장에서 넘긴 "프레임당 트랜잭션 1개": Wsh가 이어 붙인 본문 안에서 AXIS HEADER를 몇 번 읽는지 확인합니다.
- 8장 대조 때: 리소스 단계(SESS 0x02)와 8.1절 RSC 레코드 설명의 관계를 확인합니다.

## 변경 이력

| 날짜 | 내용 |
|---|---|
| 2026-11-26 | 회사 PC에서 1~2장 1차 대조 (결과 기록 없음, WorkLog에 완료만 기록) |
| 2026-11-29 | 1~2장 재대조, 이 문서 작성 |
