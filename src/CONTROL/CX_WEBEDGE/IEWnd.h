#if !defined(AFX_IEWND_H__928980D6_5A89_4367_B8F3_24FC6B6AC566__INCLUDED_)
#define AFX_IEWND_H__928980D6_5A89_4367_B8F3_24FC6B6AC566__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// IEWnd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CIEWnd window

#ifndef AXLOG_MODULE_TAG
#define AXLOG_MODULE_TAG "edge"
#endif
#include "../../ibks/h/axlog.h"

#define WM_IE_READY	(WM_USER + 0x772)

class CIEWnd : public CWnd
{
// Construction
public:
	CIEWnd();
	CWnd* m_pParent{};
	CString m_strurl;
	

	void	SetParam(struct _param* pParam);
	BOOL	IsDev();
	class CAxBrowser* m_pHtml;
	CString Variant(int comm, CString data);
	struct _param m_Param;
	CFont* m_pNFont, * m_pBFont;
	CRect	m_Htmlrc;
	CString	m_sURL;
	CString m_sRoot{};
	bool	m_bScroll;
	int	m_scrGap;
	bool	m_bForcePopup{};		// BROWSERPOPUP.TXT mode
	CString	m_strLastPopup;			// last url opened in popup mode (duplicate guard)
	CString	m_strLastAuthRaw;
	void	PopupUrl(const CString& url);
	axLogCtx	m_log;			// correlation log state <#seq.step> (axlog.h)
	CString	m_menu;				// Navigate2 screen no (PMHOWURL key)
	LRESULT	SendTR(CString strName, BYTE type, CString strData, BYTE key);

	// auth (same as CEdgeWnd)
	CWnd* m_pMainFrame{};
	BOOL	m_bCertLogin{};
	CString	m_sCert, m_ipAddr, m_MacAddr, m_userID, m_baseURL;
	CString	GetURL(const CString& path);
	CString	GetAuthParam();
	CString	MakeFinalUrl(CString url);
	CString	GetUserPassword();
	CString	GetCertPassword();
	CString	URLEncode(const char* lpszURL);
	CString	HTSEncode(const char* lpszSource, const char* key);
	void	GetLocalIP();
	void	GetMAC();
	void	PopupCertPost(const CString& rawUrl);
	CString	m_sMapName;			// IB831300 exception in cert POST
	CString	m_description;		// WebInfo.ini Description (NOFDS)
	CString	GetFSDValue();
	void	EmbedGet(const CString& url, BOOL bFds);
// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CIEWnd)
	public:
	virtual void OnFinalRelease();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CIEWnd();

	// Generated message map functions
protected:
	//{{AFX_MSG(CIEWnd)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(CIEWnd)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
	void Navigate(BSTR sUrl);
	void Navigate2(SHORT igubn, BSTR sUrl);
	void NavigateAuth(BSTR sUrl);
	void GoBack();
	void GoForward();
	void BrowserPopup(BSTR sUrl);
	void Seturl2(BSTR sUrl);
	enum
	{
		dispidSeturl2 = 7L,			// same ids as CEdgeWnd
		dispidBrowserPopup = 6L,
		dispidNavigateAuth = 5L,
		dispidNavigate2 = 4L,
		dispidGoForward = 3L,
		dispidGoBack = 2L,
		dispidNavigate = 1L
	};
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg LRESULT OnIEMsg(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMessage(WPARAM wParam, LPARAM lParam);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_IEWND_H__928980D6_5A89_4367_B8F3_24FC6B6AC566__INCLUDED_)
