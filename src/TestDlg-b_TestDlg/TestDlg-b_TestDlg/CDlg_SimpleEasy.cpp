// CDlg_SimpleEasy.cpp: 구현 파일
//

#include "pch.h"
#include "TestDlg.h"
#include "CDlg_SimpleEasy.h"
#include "afxdialogex.h"


// CDlg_SimpleEasy 대화 상자

IMPLEMENT_DYNAMIC(CDlg_SimpleEasy, CDialog)

CDlg_SimpleEasy::CDlg_SimpleEasy(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DLG_SIMPLE, pParent)
{

}

CDlg_SimpleEasy::~CDlg_SimpleEasy()
{
}

void CDlg_SimpleEasy::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDT_SE_DLL, m_sDll);
	DDX_Text(pDX, IDC_EDT_SE_ROOT, m_sRoot);
	DDX_Text(pDX, IDC_EDT_SE_IP, m_sIP);
	DDX_Text(pDX, IDC_EDT_SE_PORT, m_sPort);
	DDX_Control(pDX, IDC_EDT_SE_LOG, m_edtLog);
}


BEGIN_MESSAGE_MAP(CDlg_SimpleEasy, CDialog)
	ON_BN_CLICKED(IDC_BTN_SE_LOADINI, &CDlg_SimpleEasy::OnBnClickedLoadIni)
	ON_BN_CLICKED(IDC_BTN_SE_SAVEINI, &CDlg_SimpleEasy::OnBnClickedSaveIni)
	ON_BN_CLICKED(IDC_BTN_SE_QRLOGIN, &CDlg_SimpleEasy::OnBnClickedQrLogin)
	ON_BN_CLICKED(IDC_BTN_SE_CLEAR, &CDlg_SimpleEasy::OnBnClickedClear)
	ON_BN_CLICKED(IDC_BTN_FIND, &CDlg_SimpleEasy::OnBnClickedBtnFind)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CDlg_SimpleEasy 메시지 처리기

BOOL CDlg_SimpleEasy::OnInitDialog()
{
	CDialog::OnInitDialog();
	LoadIni();
	AddLog("ini: %s", (LPCTSTR)GetIniPath());
	return TRUE;
}

// <exe folder>\SimpleAuthTest.ini  (keeps server address out of source)
CString CDlg_SimpleEasy::GetIniPath() const
{
	char path[MAX_PATH] = { 0 };
	::GetModuleFileName(NULL, path, MAX_PATH);
	CString s(path);
	s = s.Left(s.ReverseFind('\\'));
	return s + "\\SimpleAuthTest.ini";
}

void CDlg_SimpleEasy::LoadIni()
{
	const CString ini = GetIniPath();
	char buf[MAX_PATH] = { 0 };

	::GetPrivateProfileString("SimpleAuth", "DLL", "", buf, MAX_PATH, ini);  m_sDll = buf;
	::GetPrivateProfileString("SimpleAuth", "ROOT", "", buf, MAX_PATH, ini); m_sRoot = buf;
	::GetPrivateProfileString("SimpleAuth", "IP", "", buf, MAX_PATH, ini);   m_sIP = buf;
	::GetPrivateProfileString("SimpleAuth", "PORT", "", buf, MAX_PATH, ini); m_sPort = buf;
	UpdateData(FALSE);
}

void CDlg_SimpleEasy::SaveIni()
{
	UpdateData(TRUE);
	const CString ini = GetIniPath();
	::WritePrivateProfileString("SimpleAuth", "DLL", m_sDll, ini);
	::WritePrivateProfileString("SimpleAuth", "ROOT", m_sRoot, ini);
	::WritePrivateProfileString("SimpleAuth", "IP", m_sIP, ini);
	::WritePrivateProfileString("SimpleAuth", "PORT", m_sPort, ini);
}

void CDlg_SimpleEasy::OnBnClickedLoadIni()
{
	LoadIni();
	AddLog("ini loaded");
}

void CDlg_SimpleEasy::OnBnClickedSaveIni()
{
	SaveIni();
	AddLog("ini saved");
}

void CDlg_SimpleEasy::OnBnClickedClear()
{
	m_edtLog.SetWindowText("");
}

// Same call flow as AXIS CCertLogin::ShowQRDlg (itype = 1)
void CDlg_SimpleEasy::OnBnClickedQrLogin()
{
	UpdateData(TRUE);
	if (m_sDll.IsEmpty() || m_sRoot.IsEmpty() || m_sIP.IsEmpty() || m_sPort.IsEmpty())
	{
		AddLog("fill DLL / ROOT / IP / PORT first");
		return;
	}

	// search dependencies (AtPassRsaMD*.dll) in the DLL's own folder first
	HMODULE hModule = ::LoadLibraryEx(m_sDll, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
	if (hModule == NULL)
	{
		AddLog("LoadLibraryEx failed err=%lu", ::GetLastError());
		return;
	}

	PFN_ShowQrCode pfn = (PFN_ShowQrCode)::GetProcAddress(hModule, "ShowQrCode");
	if (pfn == NULL)
	{
		AddLog("GetProcAddress(ShowQrCode) failed err=%lu", ::GetLastError());
		::FreeLibrary(hModule);
		return;
	}

	char qrdata[2048] = { 0 };
	CString root = m_sRoot;
	AddLog("ShowQrCode call");

	// The returned buffer is allocated by the DLL (new char[100]) and never freed
	// by AXIS either; do not delete it here (different module heap). Module TODO.
	const char* pResult = pfn(this, root.GetBuffer(), qrdata, 1, m_sIP, m_sPort);
	root.ReleaseBuffer();

	const char rc = pResult ? pResult[0] : '?';
	AddLog("result=[%c] (%s)", rc, rc == '1' ? "OK -> AXIS would send qrdata as 5101" : "cancel/fail");

	int len = 0;
	while (len < (int)sizeof(qrdata) && qrdata[len] != 0)
		len++;
	AddLog("qrdata len(to first NUL)=%d", len);
	AddLog("qrdata hex(64)=%s", (LPCTSTR)ToHex(qrdata, 64));

	if (rc != '1')
	{
		::FreeLibrary(hModule);
		return;
	}

	// success: keep DLL loaded (key pair lives there), try one abbreviated signature
	ReleaseEasy();				// previous session, if any
	m_hEasy = hModule;
	PFN_EA_IsReady pReady = (PFN_EA_IsReady)::GetProcAddress(m_hEasy, "EA_IsReady");
	PFN_EA_Sign    pSign = (PFN_EA_Sign)::GetProcAddress(m_hEasy, "EA_Sign");
	AddLog("EA_IsReady=%d", pReady ? pReady() : -9);
	if (pSign)
	{
		char sig[4096] = { 0 };
		const int n = pSign("IBKs sign test", sig, sizeof(sig));
		AddLog("EA_Sign ret=%d sig(32)=%.32s", n, sig);
	}

}

CString CDlg_SimpleEasy::ToHex(const char* p, int len) const
{
	CString s, t;
	for (int i = 0; i < len; i++)
	{
		t.Format("%02X", (unsigned char)p[i]);
		s += t;
		if ((i + 1) % 16 == 0 && i + 1 < len)
			s += " ";
	}
	return s;
}

void CDlg_SimpleEasy::AddLog(LPCTSTR fmt, ...)
{
	CString body;
	va_list args;
	va_start(args, fmt);
	body.FormatV(fmt, args);
	va_end(args);

	const CTime now = CTime::GetCurrentTime();
	CString line;
	line.Format("[%s] %s\r\n", (LPCTSTR)now.Format("%H:%M:%S"), (LPCTSTR)body);

	::OutputDebugString("[SimpleEasyTest] " + line);

	const int end = m_edtLog.GetWindowTextLength();
	m_edtLog.SetSel(end, end);
	m_edtLog.ReplaceSel(line);
}


void CDlg_SimpleEasy::OnBnClickedBtnFind()
{
	UpdateData(TRUE);

	CFileDialog dlg(TRUE, "dll", NULL, OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY,
		"DLL (*.dll)|*.dll|All Files (*.*)|*.*||", this);

	// start from the folder of the current DLL path, if any
	CString initDir;
	if (!m_sDll.IsEmpty())
		initDir = m_sDll.Left(m_sDll.ReverseFind('\\'));
	if (!initDir.IsEmpty())
		dlg.m_ofn.lpstrInitialDir = initDir;

	if (dlg.DoModal() != IDOK)
		return;

	m_sDll = dlg.GetPathName();

	// ROOT = parent of the DLL folder (AXIS: "<root>\exe\cx_SimpleAuth.dll" -> "<root>")
	CString folder = m_sDll.Left(m_sDll.ReverseFind('\\'));
	const int pos = folder.ReverseFind('\\');
	if (pos > 0)
		m_sRoot = folder.Left(pos);

	UpdateData(FALSE);
	AddLog("DLL=%s", (LPCTSTR)m_sDll);
	AddLog("ROOT=%s", (LPCTSTR)m_sRoot);
}

void CDlg_SimpleEasy::ReleaseEasy()
{
	if (!m_hEasy)
		return;
	PFN_EA_Clear pClear = (PFN_EA_Clear)::GetProcAddress(m_hEasy, "EA_Clear");
	if (pClear)
		pClear();
	::FreeLibrary(m_hEasy);
	m_hEasy = NULL;
	AddLog("EasyAuth session cleared, DLL released");
}

void CDlg_SimpleEasy::OnDestroy()
{
	ReleaseEasy();
	CDialog::OnDestroy();
}
