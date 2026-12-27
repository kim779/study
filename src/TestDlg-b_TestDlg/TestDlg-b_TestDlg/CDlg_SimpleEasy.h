#pragma once


// CDlg_SimpleEasy 대화 상자

class CDlg_SimpleEasy : public CDialog
{
	DECLARE_DYNAMIC(CDlg_SimpleEasy)

public:
	CDlg_SimpleEasy(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CDlg_SimpleEasy();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_SIMPLE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

	afx_msg void OnBnClickedLoadIni();
	afx_msg void OnBnClickedSaveIni();
	afx_msg void OnBnClickedQrLogin();
	afx_msg void OnBnClickedClear();

private:
	// ShowQrCode export of cx_SimpleAuth.dll (same signature AXIS CertLogin.cpp uses)
	typedef char* (__stdcall* PFN_ShowQrCode)(CWnd*, char*, char*, int, CString, CString);
	typedef int(__stdcall* PFN_EA_Sign)(const char*, char*, int);
	typedef int(__stdcall* PFN_EA_IsReady)();
	typedef void(__stdcall* PFN_EA_Clear)();
	HMODULE	m_hEasy = NULL;			// kept loaded after login success (session lives in the DLL)
	void	ReleaseEasy();

	CString	m_sDll;		// full path of cx_SimpleAuth.dll
	CString	m_sRoot;	// HTS root (DlgQr loads images from here)
	CString	m_sIP;
	CString	m_sPort;
	CEdit	m_edtLog;

	CString	GetIniPath() const;
	void	LoadIni();
	void	SaveIni();
	void	AddLog(LPCTSTR fmt, ...);
	CString	ToHex(const char* p, int len) const;
public:
	afx_msg void OnBnClickedBtnFind();
	afx_msg void OnDestroy();
};
