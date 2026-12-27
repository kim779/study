# ibks 프로젝트 문서 인덱스

분석/수정 내역은 `docs/` 폴더에 파일로 관리합니다.

---

## 문서 목록

| 날짜 | 파일 | 내용 | 상태 |
|------|------|------|------|
| 2026-06-08 | @docs/python_engine_260608.md | VBScript -> Python Engine 전환 프로젝트 상세 기록 | ✓ 완료 |
| 2026-07-15 | @docs/Architecture.md | ibks 모듈 구조, 계층, DLL 관계, 인터페이스 | ✓ 완료 |
| 2026-07-15 | @docs/Dependency.md | Header/DLL/Library 의존성 분석, 배포 체크리스트 | ✓ 완료 |
| 2026-07-15 | @docs/SourceIndex.md | 소스 파일 색인, 클래스/함수, 호출 관계 | ✓ 완료 |
| 2026-07-15 | @docs/CallGraph.md | 함수 호출 흐름도 (Mermaid), 초기화/이벤트 흐름 | ✓ 완료 |
| 2026-07-15 | @docs/KnowledgeBase.md | 설계 의도, 트러블슈팅, 버그 해결, 성능 팁 | ✓ 완료 |
| 2026-07-15 | @docs/Build.md | 빌드 환경, 프로세스, vcxproj 설정, 트러블슈팅 | ✓ 완료 |
| 2026-07-15 | @docs/ProjectReport.md | 프로젝트 전체 요약, 기술 분석, 위험 평가 | ✓ 완료 |
| 2026-07-15 | @docs/Todo.md | 진행 과제, 테스트 계획, 마일스톤, 리스크 관리 | ✓ 완료 |
| 2026-07-13 | @docs/WizardArchitecture.md | axwizard 클래스 계층, 이벤트→프로시저 매핑, 스크립트엔진 초기화 순서, 전체 클래스 레퍼런스(7절) | ✓ 2차 완료 (57개 파일 전수 확인) |
| 2026-07-19 | @docs/RealtimeCodeIndex_Investigation.md | RTM DoRTM 전체순회 개선(종목코드 역인덱스) 조사, PR_CODE 필드 쓰기경로 추적 | 🔍 조사 중 (목표 07-22) |
| 2026-07-24 | @docs/AxisformArchitecture.md | axisform.dll(dll/form) 클래스 계층, 컨트롤 생명주기, DLL 경계 vtable 위험성 | ✓ 1차 완료 |
| 2026-07-31 | @docs/MigrationSpec_SocketToDrawing.md | **연말 플랫폼 마이그레이션용 명세서** — 소켓 프로토콜(_axisH), 패킷재조립, winK/unit 화면식별, 필드파싱(SetDataNRM/그리드/원장), 암호화(Xecure, 8.9절), msgK 전체 목록(1절), 실측+패킷캡처 3중검증 | 🔍 작성 중 (SetDataOOP/TAB류, ARM/AUX/DIAL/MAPX msgK 남음) |
| 2026-07-31 | @docs/DebugLogGuide.md | axlog 중앙로깅 인프라 및 전체 로그 태그 카탈로그(화면열기/스크립트엔진/입력이벤트/소켓파이프라인/CDll/암호화Xecure/NOENC.TXT 개발스위치) — DebugView 검색용 | ✓ 완료 |
| 2026-08-28 | @docs/FilePatchProtocol.md | 로그인시 파일 패치 프로토콜 — MakeUpdateList() AXIS/RSC 브랜치 판정로직, infoAXIS/infoRSC/updateAXIS/updateRSC/updateX 파일 카탈로그, m_runDown/defer-rsc 지연패치 메커니즘, LOG_FILEPATCH 태그+실측 로그 해설 | 🔍 1차 완료 (vers 필드/m_runDown 트리거 시나리오 미확인) |
| 2026-08-28 | @docs/LoginSequence.md | 로그인 시퀀스 송신/수신 전체 카탈로그 — OnFireEvent 전체 분기(FEV_ANM/PUSH/VERS/CA 등), _signR 응답 필드 카탈로그, 송신측 7단계(AXLOGONE~LoadHistory), axlog 태그 카탈로그, IBKSConnector 로그인흐름 참고 | 🔍 1차 완료 (OnAlert/OnPush/OnCertify/UpdateVers 로그 방금 추가, 실측 전) |
| 2026-09-04 | @docs/WizardDependency.md | axWizard.ocx 의존성 4계층(①빌드타임 MFC확장DLL/②COM컨트롤/③고정이름 LoadLibrary/④.map·스크립트가 이름지정하는 가변 플러그인 DLL) — CONTROL/CX_*·C_* 전체가 Wizard에 꽂히는 공통 진입점(GetControl/CreateObject 3중구현) 정리 | ✓ 1차 완료 |
| 2026-09-04 | @docs/CX_WebViewBidirectional.md | CX_WebView(EdgeView/WebView2) 양방향 통신 현황 — add_WebMessageReceived 훅은 있으나 TODO뿐, PostWebMessageAsString은 주석처리, 스크립트 노출 API는 Navigate류뿐; Gap분석+구현방향 제안 | ✓ 1차 현황조사 완료 (구현 미착수) |
| 2026-10-04 | @docs/ModuleSplit.md | HTS 기능 모듈 분리 프로젝트 — lzwcodec(패킷압축)/securesession(패킷암호화, Xecure 직접호출)/certsign(공동인증서 선택·서명, SignKorea 직접호출) API, HTS 연결지점, 빌드(x86 필수), 미해결 이슈 목록 | 🔍 진행 중 (certsign ID/공동인증서 로그인·TR 서명·이체 스크립트 서명 완료, 클라우드 로그인 다음 — 문서 맨 위 "인계 메모"부터 읽을 것, 2026-10-11) |
| 2026-09-04 | @docs/CertifyArchitecture.md | 공동인증서(CertifyCtrl, ibks/certify_cloude) 전체 흐름 — Wizard↔CertifyCtrl 양방향 디스패치 카탈로그, 로그인시 CA활성화/DN수신/CertifyFull, 일반vs클라우드서명, OP_CERTIFY 자동서명, Python OpenAPI 활용범위 비교(모달UI 전제라 헤드리스봇 이식 불가 결론) | ✓ 1차 완료 |
| 2026-12-27 | @docs/MFC_Pitfalls.md | MFC/C++ 오류 사례집 — 증상→원인→수정→규칙: CHtmlView 직접 delete 이중 해제, 같은 이름 구조체 ODR(엉뚱한 소멸자), new[]/delete, OnPaint NULL 비트맵, 덤프 처리기 메시지 상자 착시, DLL d 접미사; 빠른 진단표 + cdb 없는 PC 덤프 분석법 | 누적 중 |
