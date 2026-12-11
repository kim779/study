#if !defined(AFX_EDGEWND_H__A7FDE7B1_BFD4_496C_A464_C07136FC4420__INCLUDED_)
#define AFX_EDGEWND_H__A7FDE7B1_BFD4_496C_A464_C07136FC4420__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// EdgeWnd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CEdgeWnd window
#include "ComponentBase.h"
#ifndef AXLOG_MODULE_TAG
#define AXLOG_MODULE_TAG "edge"
#endif
#include "../../ibks/h/axlog.h"
#include <dcomp.h>
#include <functional>
#include <memory>
#include <ole2.h>
#include <string>
#include <vector>
#include <winnt.h>

#define WM_EDGE_FAILED	(WM_USER + 0x771)	// same value as CX_EDGEWnd / IB771000
class CAxBrowser;

class CEdgeWnd : public CWnd
{
// Construction
public:
	CEdgeWnd();
	CWnd* m_pParent{};
	CParam m_Param;
	CString m_strurl;
	CString m_strAuthUrl;		// [FnGuide Auth] NavigateAuth 원본 URL (Auth 없음)
	int		m_nAuthRetry{};	// [FnGuide Auth] WebView 준비 대기 재시도 횟수
	int		m_nNavRetry{};
	CString _sURL;
	bool	_bScroll{};

	void	SetParam(struct _param* pParam);
// Attributes
public:
	void InitializeWebView();
	HRESULT OnCreateEnvironmentCompleted(HRESULT result, ICoreWebView2Environment* environment);
	HRESULT OnCreateCoreWebView2ControllerCompleted(HRESULT result, ICoreWebView2Controller* controller);
	void RunAsync(std::function<void(void)> callback);
	void ResizeEverything();
	HRESULT DCompositionCreateDevice2(IUnknown* renderingDevice, REFIID riid, void** ppv);

	void CloseWebView(bool cleanupUserDataFolder = false);

	ICoreWebView2Controller* GetWebViewController()
	{
		return m_controller.get();
	}
	ICoreWebView2* GetWebView()
	{
		return m_webView.get();
	}
	ICoreWebView2Environment* GetWebViewEnvironment()
	{
		return m_webViewEnvironment.get();
	}
	HWND GetMainWindow()
	{
		return this->GetSafeHwnd();
	}
protected:
	HICON m_hIcon;
	DWORD m_creationModeId = 0;
	wil::com_ptr<ICoreWebView2Environment> m_webViewEnvironment;
	wil::com_ptr<IDCompositionDevice> m_dcompDevice;
	wil::com_ptr<ICoreWebView2Controller> m_controller;
	wil::com_ptr<ICoreWebView2> m_webView;
	std::vector<std::unique_ptr<ComponentBase>> m_components;
	HWND m_mainWindow = nullptr;
	HINSTANCE g_hInstance;
	static constexpr size_t s_maxLoadString = 100;
	template <class ComponentType, class... Args> void NewComponent(Args&&... args);

	template <class ComponentType> ComponentType* GetComponent();
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEdgeWnd)
	public:
	virtual void OnFinalRelease();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CEdgeWnd();

	// Generated message map functions
protected:
	//{{AFX_MSG(CEdgeWnd)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(CEdgeWnd)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
	void Navigate(BSTR sUrl);
	void Navigate_strUrl();
	void Navigate2(SHORT igubn, BSTR sUrl);
	void NavigateAuth(BSTR sUrl);				// [FnGuide Auth] 화면 BROWSER0.NavigateAuth(url)
	void NavigateAuth_strUrl();
	CString MakeFinalUrl(CString url);
	void    NavigateFinalGet();
	void    NavigateDirect(const CString& sUrl);
	void NavigateCore(const CString& rawUrl);
	void BrowserPopup(BSTR sUrl);
	void Seturl2(BSTR sUrl);				// same as Navigate (IB212800 tab change)
	enum
	{
		dispidSeturl2 = 7L,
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
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg long OnMessage(WPARAM wParam, LPARAM lParam);
protected:
	void GoBack();
	void GoForward();
	
private:
	
	static BOOL IsRegistryKeyExist(HKEY hRootKey, LPCTSTR pszPath);

public:  //weblink 방식 추가
	static BOOL CheckCloude();
	static CString FnBuildAuthUrl(const CString& root, const CString& rawUrl, int* pAuth = nullptr);
	CWnd* m_pMainFrame{};

	int	m_width, m_height;					// web page's size information
	bool m_bNavigate2;
	BOOL	m_bCertLogin{};

	CString m_sMapName;
	CString m_slog;
	CString m_sCert;
	CString m_ipAddr;
	CString m_MacAddr;
	CString m_sRoot{};
	CString m_strUrl, m_sUrl,m_sUrl_Success;
	CString m_userID, m_baseURL, m_itemCode, m_home, m_menu;
	CString m_type, m_description, m_url, m_finalurl;		// web parameters & information

	void SearchURL();
	void GetInformation();

	CString CEdgeWnd::HTSEncode(const char* lpszSource, const char* key);
	CString URLEncode(const char* lpszURL);
	CString GetUserPassword();
	CString GetCertPassword();
	CString GetAuthParam();
	CString GetURL();
	CString SetNoParam();
	CString GetFSDValue();
	void GetMAC();
	void GetLocalIP();
	LRESULT SendTR(CString strName, BYTE type, CString strData, BYTE key);
	void ResizeToFitWindow();
	
	afx_msg void OnPaint();
	afx_msg LRESULT OnEdgeFailed(WPARAM wParam, LPARAM lParam);

	// IE fallback (Edge creation failed)
	CAxBrowser* m_pHtml{};		// CHtmlView deletes itself on destroy (PostNcDestroy)
	BOOL	m_bUseIE{};
	int	m_scrGap{};
	DWORD	m_dwCreateTick{};
	bool	NavigateIE(const CString& url);
	CString	m_strLastNav;			// last navigated url (duplicate guard)
	DWORD	m_dwLastNav{};
	bool	IsDupNavigate(const CString& url);

	axLogCtx	m_log;		// correlation log state <#seq.step> (axlog.h)
	int	m_seqIssued{};		// #N of the url last sent to Edge
	UINT64	m_navId{};		// Edge NavigationId of the current top navigation
	int	m_seqNav{};		// #N bound to m_navId
	int	m_stepNav{};		// n-th Edge event of navigation #m_seqNav -> <#seq.En>
};


template <class ComponentType, class... Args> void CEdgeWnd::NewComponent(Args&&... args)
{
	m_components.emplace_back(new ComponentType(std::forward<Args>(args)...));
}

template <class ComponentType> ComponentType* CEdgeWnd::GetComponent()
{
	for (auto& component : m_components)
	{
		if (auto wanted = dynamic_cast<ComponentType*>(component.get()))
		{
			return wanted;
		}
	}
	return nullptr;
}
/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EDGEWND_H__A7FDE7B1_BFD4_496C_A464_C07136FC4420__INCLUDED_)
