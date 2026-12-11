
// TEST_DLLDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "TEST_DLL.h"
#include "TEST_DLLDlg.h"
#include "afxdialogex.h"
#include <vector>
#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
	
END_MESSAGE_MAP()


// CTESTDLLDlg 대화 상자



CTESTDLLDlg::CTESTDLLDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_TEST_DLL_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CTESTDLLDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CTESTDLLDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_LOAD, &CTESTDLLDlg::OnBnClickedBtnLoad)
	ON_BN_CLICKED(IDC_BTN_UNLOAD, &CTESTDLLDlg::OnBnClickedBtnUnload)
	ON_BN_CLICKED(IDC_BTN_ADD, &CTESTDLLDlg::OnBnClickedBtnAdd)
	ON_BN_CLICKED(IDC_BTN_REMOVE, &CTESTDLLDlg::OnBnClickedBtnRemove)
	ON_BN_CLICKED(IDC_BTN_CLEARKIND, &CTESTDLLDlg::OnBnClickedBtnClearkind)
	ON_BN_CLICKED(IDC_BTN_CLEAR, &CTESTDLLDlg::OnBnClickedBtnClear)
	ON_BN_CLICKED(IDC_BTN_CHECK, &CTESTDLLDlg::OnBnClickedBtnCheck)
	ON_CBN_SELCHANGE(IDC_CMB_USERTYPE, &CTESTDLLDlg::OnCbnSelchangeCmbUsertype)
END_MESSAGE_MAP()


// CTESTDLLDlg 메시지 처리기
int CTESTDLLDlg::GetKind()
{
	CComboBox* cmb = (CComboBox*)GetDlgItem(IDC_CMB_KIND);
	int sel = cmb->GetCurSel();
	return (sel == CB_ERR) ? 0 : (int)cmb->GetItemData(sel);
}

void CTESTDLLDlg::AddLog(LPCTSTR text)
{
	CListBox* lb = (CListBox*)GetDlgItem(IDC_LIST_LOG);
	lb->SetCurSel(lb->AddString(text));
}

BOOL CTESTDLLDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	SetDlgItemText(IDC_EDIT_DLLPATH, _T(""));

	CComboBox* ut = (CComboBox*)GetDlgItem(IDC_CMB_USERTYPE);
	const struct { LPCTSTR name; int type; } types[] = {
		{ _T("0 자동"), DG_USER_AUTO },
		{ _T("1 고객"), DG_USER_CUSTOMER },
		{ _T("2 직원"), DG_USER_STAFF },
	};
	for (const auto& t : types)
		ut->SetItemData(ut->AddString(t.name), t.type);
	ut->SetCurSel(0);

	CComboBox* cmb = (CComboBox*)GetDlgItem(IDC_CMB_KIND);
	const struct { LPCTSTR name; int kind; } kinds[] = {
		{ _T("1 계좌"), DG_ACCOUNT },
		{ _T("2 아이디"),  DG_USERID },
		{ _T("3 주민번호"),    DG_JUNO },
	};
	for (const auto& k : kinds)
		cmb->SetItemData(cmb->AddString(k.name), k.kind);
	cmb->SetCurSel(0);

	SetDlgItemText(IDC_EDIT_SVCD, _T("SACMT289"));
	ShowStatus();
	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CTESTDLLDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CTESTDLLDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CTESTDLLDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

//직원/고객 직접 지정 (자동 판정보다 우선, Clear 하면 자동으로 복귀)
//ex) CGuard::Sign(...)  case signON:
//		RemoveRegistry();				// m_dg.Clear() -> type back to AUTO
//		m_dg.AddField(DG_USERID, signR->sign, sizeof(signR->sign));
//		m_dg.SetUserType(isStaff ? DG_USER_STAFF : DG_USER_CUSTOMER);	// optional, after Clear
void CTESTDLLDlg::OnCbnSelchangeCmbUsertype()
{
	CComboBox* ut = (CComboBox*)GetDlgItem(IDC_CMB_USERTYPE);
	int type = (int)ut->GetItemData(ut->GetCurSel());
	m_dg.SetUserType(type);
	CString s;
	s.Format(_T("SetUserType type=%d%s"), type, m_dg.Version() >= 3 ? _T("") : _T("  (dll < v3 -> ignored)"));
	AddLog(s);
}

void CTESTDLLDlg::OnBnClickedBtnLoad()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString path;
	GetDlgItemText(IDC_EDIT_DLLPATH, path);
	m_dg.Load(path.IsEmpty() ? NULL : (LPCTSTR)path);	//axis.exe, axWizard.ocx  와 같은 폴더
	ShowStatus();
}

void CTESTDLLDlg::OnBnClickedBtnUnload()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_dg.Unload();		//DLL 해제, DLL 안의 등록 값도 함께 사라짐
	ShowStatus();
}

void CTESTDLLDlg::ShowStatus()
{
	CString s;
	if (m_dg.IsLoaded())
		s.Format(_T("LOADED  ver=%d  path=%s"), m_dg.Version(), m_dg.Path());
	else if (m_dg.LoadError())
		s.Format(_T("NOT LOADED (fail-open)  err=%lu  path=%s"), m_dg.LoadError(), m_dg.Path());
	else
		s = _T("NOT LOADED (fail-open)");
	AddLog(s);
}




//계좌, 아이디, 주민번호, 전화번호 등 개별 값 추가
//
//ex) 로그인 시 계좌 - CGuard::AddRegistry(char* datB, int datL, CString& dns)
//		case regK_ACCNO:
//			...
//			m_accno.Add(name);
//			m_dg.Add(DG_ACCOUNT, name);
//
//ex) 계좌 설정 저장 시 추가 - CGuard::SetAccounts(CString entry)  (추가 분기)
//		m_account.SetAt(keys, tmps);
//		m_dg.Add(DG_ACCOUNT, keys);
//
//ex) 로그인 시 아이디/주민번호 - CGuard::Sign(int signK, char* signB, int signL, CString& dns, bool shop)
//		case signON:
//			m_status |= WS_SIGN;
//			RemoveRegistry();					// 이전 세션 값 삭제가 먼저
//			AddRegistry(&signB[idx], signL-idx, dns);
//			m_dg.AddField(DG_USERID, signR->sign, sizeof(signR->sign));		// sign[12] 필드 전체
//			m_dg.AddTab(DG_JUNO, signR->infox, sizeof(signR->infox), 7);		// infox 탭 구분 7번째
//			break;
void CTESTDLLDlg::OnBnClickedBtnAdd()
{
	CString v, s;
	GetDlgItemText(IDC_EDIT_VALUE, v);
	m_dg.Add(GetKind(), v);
	s.Format(_T("Add kind=%d val=[%s]%s"), GetKind(), (LPCTSTR)v, m_dg.IsLoaded() ? _T("") : _T("  (not loaded -> ignored)"));
	AddLog(s);
}

//계좌, 아이디, 주민번호, 전화번호 등 개별 값 제거
//ex) 계좌 설정 저장 시 삭제 - CGuard::SetAccounts(CString entry)  (삭제 분기)
//		m_account.RemoveKey(entry);
//		m_dg.Remove(DG_ACCOUNT, entry);
void CTESTDLLDlg::OnBnClickedBtnRemove()
{
	CString v, s;
	GetDlgItemText(IDC_EDIT_VALUE, v);
	m_dg.Remove(GetKind(), v);
	s.Format(_T("Remove kind=%d val=[%s]"), GetKind(), (LPCTSTR)v);
	AddLog(s);
}

//종류별로 전부 제거 (계좌 재조회 시 계좌만 지우고 다시 등록, 아이디/주민번호는 유지)
//ex) CGuard::AddRegistry(char* datB, int datL, bool cbonly)
//		m_accno.RemoveAll();
//		m_account.RemoveAll();
//		m_dg.ClearKind(DG_ACCOUNT);
//		AddRegistry(datB, datL, string);
void CTESTDLLDlg::OnBnClickedBtnClearkind()
{
	CString s;
	m_dg.ClearKind(GetKind());
	s.Format(_T("ClearKind kind=%d"), GetKind());
	AddLog(s);
}

//모든 종류 제거 (로그인/로그아웃 시 이전 세션 정리)
//ex) CGuard::RemoveRegistry()
//		m_combo.RemoveAll();
//		m_account.RemoveAll();
//		m_dg.Clear();
void CTESTDLLDlg::OnBnClickedBtnClear()
{
	m_dg.Clear();
	((CComboBox*)GetDlgItem(IDC_CMB_USERTYPE))->SetCurSel(0);	// DLL resets to AUTO on Clear
	AddLog(_T("Clear (all kinds, user type -> auto)"));
}


static const struct { const char* svc; int accOff, accLen, junoOff, junoLen; } s_layout[] = {
	{ "SACMT289",  414, 20,  390, 24 },		// IB820850: INA(5) TrxTp(1) Rmnno(24) AcntNo(20)
};

// write v into buf[off..off+n), space padded; grows buf if needed
static void PutField(std::vector<char>& buf, int off, int n, const CString& v)
{
	if (off < 0) return;
	if ((int)buf.size() < off + n) buf.resize(off + n, ' ');
	memcpy(&buf[off], (LPCSTR)v, min(v.GetLength(), n));
}

//Check send data (ledger 384B + input data, before encryption)
//svcd is read from the ledger header (offset 12) by the class; checked fields are decided by DLL rules (Rules.h)
//return: DG_PASS 0 (ok or not checked) / DG_LOG 1 (mismatch, log only) / DG_BLOCK 2 (mismatch, stop)
//
//ex) CStream::MakeStream(CScreen* screen, CString trx)  - between OP_CERTIFY block and OP_ENC block
// 
// 
//    !!!!!!!!!!!!!!  important!!!!!!!!    
//                        put right above:  if (!(m_guard->m_term & flagENX) && screen->m_mapH->options & OP_ENC)   
// 
// 
//		if (screen->m_mapH->typeH == TH_LEDGER
//			&& m_guard->m_dg.CheckSend(&m_sndB[m_sndL], axisL) == DG_BLOCK)
//		{
//			m_sndL -= L_axisH;				// drop this screen from the send buffer
//			SetGuide(screen, "Data verification failed.");
//			return;
//		}
void CTESTDLLDlg::OnBnClickedBtnCheck()
{
	CString svc, acc, usid, juno, s;
	GetDlgItemText(IDC_EDIT_SVCD, svc);	svc.Trim();
	GetDlgItemText(IDC_EDIT_ACCNO, acc);	acc.Trim();
	GetDlgItemText(IDC_EDIT_USID, usid);	usid.Trim();
	GetDlgItemText(IDC_EDIT_JUNO, juno);	juno.Trim();

	int accOff = -1, accLen = 0, junoOff = -1, junoLen = 0;	// unknown svc: no rule
	for (const auto& p : s_layout)
		if (svc == p.svc) { accOff = p.accOff; accLen = p.accLen; junoOff = p.junoOff; junoLen = p.junoLen; break; }

	std::vector<char> buf(384, ' ');		// fake ledger
	PutField(buf, 12, 8, svc);			// ledger svcd
	PutField(buf, 23, 16, usid);			// ledger usid
	PutField(buf, junoOff, junoLen, juno);
	PutField(buf, accOff, accLen, acc);

	int r = m_dg.CheckSend(buf.data(), (int)buf.size());
	LPCTSTR rs = (r == DG_PASS) ? _T("PASS") : (r == DG_LOG) ? _T("LOG") : (r == DG_BLOCK) ? _T("BLOCK") : _T("?");
	s.Format(_T("Check svc=[%s] acc=[%s] id=[%s] juno=[%s] len=%d -> %s(%d)"),
		(LPCTSTR)svc, (LPCTSTR)acc, (LPCTSTR)usid, (LPCTSTR)juno, (int)buf.size(), rs, r);
	AddLog(s);
}



