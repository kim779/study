// IEWnd.cpp : implementation file
//

#include "stdafx.h"
#include "CX_WEBEDGE.h"
#include "IEWnd.h"
#include "AxBrowser.h"
#include "EdgeWnd.h"		// CEdgeWnd::CheckCloude (static)

#define ILOG(fmt, ...)	axlogc(m_log, LOG_WEB, fmt, ##__VA_ARGS__)

// PMHOWURL in/out (same as EdgeWnd.cpp / CX_WebLink)
struct _web_mid
{
	char	gubn[1];
	char	scno[4];
};
#define sz_WEBMID	sizeof(struct _web_mid)

struct _web_mod
{
	char	gmsg[32];
	char	grid_o[103];
	char	nrec[4];
	char	scno[4];
	char	dumy[80];
	char	type[16];
	char	url[600];
};

#define MMSG_GETPASSWORD		0x01
#define MMSG_GETCERTPASSWORD	0x02

class ProfileStr
{
public:
	CString value;
	ProfileStr(const char* section, const char* item, const char* defaultValue, const char* iniFile)
	{
		char buffer[MAX_PATH];
		GetPrivateProfileString(section, item, defaultValue, buffer, MAX_PATH, iniFile);
		value = buffer;
	}
};

class ProfileInt
{
public:
	int value;
	ProfileInt(const char* section, const char* item, int defaultValue, const char* iniFile)
	{
		CString s;
		s.Format("%d", defaultValue);
		value = atoi(ProfileStr(section, item, s, iniFile).value);
	}
};

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIEWnd

CIEWnd::CIEWnd()
{
	EnableAutomation();
	m_pHtml = nullptr;
	m_sURL = _T("");
	//m_pApp = (Ccx_THtmlExApp*)AfxGetApp();
	m_bScroll = true;
	m_scrGap = 0;
}

CIEWnd::~CIEWnd()
{
}

void CIEWnd::OnFinalRelease()
{
	// When the last reference for an automation object is released
	// OnFinalRelease is called.  The base class will automatically
	// deletes the object.  Add additional cleanup required for your
	// object before calling the base class.

	CWnd::OnFinalRelease();
}


BEGIN_MESSAGE_MAP(CIEWnd, CWnd)
	//{{AFX_MSG_MAP(CIEWnd)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_MESSAGE(WM_IE_READY, OnIEMsg)
	ON_MESSAGE(WM_USER, OnMessage)
END_MESSAGE_MAP()


BEGIN_DISPATCH_MAP(CIEWnd, CWnd)
	//{{AFX_DISPATCH_MAP(CIEWnd)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_DISPATCH_MAP
	DISP_FUNCTION_ID(CIEWnd, "Navigate", dispidNavigate, Navigate, VT_EMPTY, VTS_BSTR)
	DISP_FUNCTION_ID(CIEWnd, "GoBack", dispidGoBack, GoBack, VT_EMPTY, VTS_NONE)
	DISP_FUNCTION_ID(CIEWnd, "GoForward", dispidGoForward, GoForward, VT_EMPTY, VTS_NONE)
	DISP_FUNCTION_ID(CIEWnd, "BrowserPopup", dispidBrowserPopup, BrowserPopup, VT_EMPTY, VTS_BSTR)
	DISP_FUNCTION_ID(CIEWnd, "Seturl2", dispidSeturl2, Seturl2, VT_EMPTY, VTS_BSTR)
	DISP_FUNCTION_ID(CIEWnd, "Navigate2", dispidNavigate2, Navigate2, VT_EMPTY, VTS_I2 VTS_BSTR)
	DISP_FUNCTION_ID(CIEWnd, "NavigateAuth", dispidNavigateAuth, NavigateAuth, VT_EMPTY, VTS_BSTR)
END_DISPATCH_MAP()

// Note: we add support for IID_IIEWnd to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .ODL file.

// {B8018BF3-6CFA-460A-BA46-591A5C5D28E8}
static const IID IID_IIEWnd =
{ 0xb8018bf3, 0x6cfa, 0x460a, { 0xba, 0x46, 0x59, 0x1a, 0x5c, 0x5d, 0x28, 0xe8 } };

BEGIN_INTERFACE_MAP(CIEWnd, CWnd)
	INTERFACE_PART(CIEWnd, IID_IIEWnd, Dispatch)
END_INTERFACE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CIEWnd message handlers

LRESULT CIEWnd::OnIEMsg(WPARAM, LPARAM)
{
	CString slog;
	slog.Format("[edge][CIEWnd::OnIEReady] popup=%d -> evOnDblClk", m_bForcePopup ? 1 : 0);
	Output_DebugString(slog);
	m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_Param.key, evOnDblClk)), (LPARAM)m_Param.name.GetString());
	return 0;
}

void CIEWnd::SetParam(_param* pParam)
{
	m_Param.key = pParam->key;
	m_Param.name = CString(pParam->name, pParam->name.GetLength());
	m_Param.rect = CRect(pParam->rect.left, pParam->rect.top, pParam->rect.right, pParam->rect.bottom);
	m_Param.fonts = CString(pParam->fonts, pParam->fonts.GetLength());
	m_Param.point = pParam->point;
	m_Param.style = pParam->style;
	m_Param.tRGB = pParam->tRGB;
	m_Param.pRGB = pParam->pRGB;
	m_Param.options = CString(pParam->options, pParam->options.GetLength());

	CString	sToken;
	sToken = _T("/wurl");
	int nPos = m_Param.options.Find(sToken, 0);
	if (nPos >= 0)
	{
		CString sTmp = m_Param.options.Mid(nPos + sToken.GetLength());
		nPos = sTmp.Find("/");
		if (nPos < 0)
			m_sURL = sTmp;
		else
			m_sURL = sTmp.Left(nPos);
	}

	sToken = _T("/d");
	nPos = m_Param.options.Find(sToken, 0);
	if (nPos >= 0)
	{
		CString sTmp = m_Param.options.Mid(nPos + sToken.GetLength());
		if (sTmp == "1")
			m_bScroll = true;
		else
			m_bScroll = false;
	}
	else
		m_bScroll = false;
}

void CIEWnd::Navigate(BSTR sUrl)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	if (m_bForcePopup)
	{
		CString url;
		url.Format("%s", sUrl);
		url.Trim();
		PopupUrl(url);
		return;
	}
	if (m_pHtml)
	{
		CString url;
		m_pHtml->SetSilent(TRUE);
		url.Format("%s", sUrl);
		url.TrimRight();
		url.TrimLeft();
		m_pHtml->Navigate2(url);
	}
}

// Same as CEdgeWnd::NavigateAuth: FnGuide auth url, then embed or popup.
void CIEWnd::NavigateAuth(BSTR sUrl)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	AXLOG_SCOPE(m_log);
	AXLOG_BEGIN(m_log);

	CString raw;
	raw.Format("%s", sUrl);
	raw.Trim();
	if (raw.IsEmpty())
		return;

	int authState = -1;
	const CString url = CEdgeWnd::FnBuildAuthUrl(m_sRoot, raw, &authState);
	ILOG("in=[%s] fnTarget=%d auth=%d popup=%d urlLen=%d",
		(LPCTSTR)raw, authState >= 0, authState, m_bForcePopup, url.GetLength());

	if (m_bForcePopup)
	{
		// auth contains a timestamp -> final url always differs, so guard on raw url
		if (raw == m_strLastAuthRaw)
			return;
		m_strLastAuthRaw = raw;		// set before ShellExecute (re-entry)
		PopupUrl(url);
		return;
	}

	if (m_pHtml)
	{
		m_pHtml->SetSilent(TRUE);
		m_pHtml->Navigate2(url);
	}
}

void CIEWnd::PopupUrl(const CString& url)
{
	if (url.IsEmpty() || url == m_strLastPopup)
		return;

	m_strLastPopup = url;	// set before ShellExecute: it pumps messages and Navigate can re-enter
	HINSTANCE hRet = ShellExecute(NULL, _T("open"), url, NULL, NULL, SW_SHOWNORMAL);

	m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_Param.key, evOnClick)), (LPARAM)m_Param.name.GetString());
}

void CIEWnd::GoBack()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	if (m_pHtml && !m_bForcePopup)
		m_pHtml->GoBack();
}

void CIEWnd::GoForward()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	if (m_pHtml && !m_bForcePopup)
		m_pHtml->GoForward();
}

// Same as CEdgeWnd::BrowserPopup: default browser, then evOnClick.
void CIEWnd::BrowserPopup(BSTR sUrl)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	CString strUrl;
	strUrl.Format("%s", sUrl);
	strUrl.Trim();
	if (strUrl.IsEmpty())
		return;

	ShellExecute(NULL, _T("open"), strUrl, NULL, NULL, SW_SHOWNORMAL);
	m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_Param.key, evOnClick)), (LPARAM)m_Param.name.GetString());
}

// Same as Navigate (popup mode included).
void CIEWnd::Seturl2(BSTR sUrl)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	Navigate(sUrl);
}

// Same igubn as CEdgeWnd::Navigate2:
//   3 = default browser, 5 = direct url, else = screen no -> PMHOWURL -> OnMessage
void CIEWnd::Navigate2(SHORT igubn, BSTR sUrl)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	AXLOG_SCOPE(m_log);
	AXLOG_BEGIN(m_log);

	CString arg;
	arg.Format("%s", sUrl);
	arg.Trim();
	ILOG("in igubn=[%d] arg=[%s] popup=%d", igubn, (LPCTSTR)arg, m_bForcePopup);

	if (arg.IsEmpty())
	{
		ILOG("SKIP why=[empty arg]");
		return;
	}

	if (igubn == 3)
	{
		ILOG("-> BrowserPopup");
		BrowserPopup(sUrl);
		return;
	}
	if (igubn == 5)
	{
		if (m_bForcePopup)
		{
			ILOG("-> Navigate (popup)");
			Navigate(sUrl);
			return;
		}
		m_bCertLogin = FALSE;
		m_sCert.Empty();
		ILOG("-> direct url (same as CEdgeWnd::NavigateDirect)");
		EmbedGet(MakeFinalUrl(arg), TRUE);
		return;
	}

	m_menu = arg;

	CString ini;
	ini.Format("%s\\tab\\WebInfo.ini", m_sRoot);
	m_description = ProfileStr(m_menu, "Description", "", ini).value;

	struct _web_mid Mid;
	FillMemory(&Mid, sz_WEBMID, ' ');
	CopyMemory(Mid.gubn, "Q", 1);
	CopyMemory(Mid.scno, m_menu, min(m_menu.GetLength(), (int)sizeof(Mid.scno)));
	CString strData((char*)&Mid, sz_WEBMID);
	const LRESULT lr = SendTR(_T("PMHOWURL"), NULL, strData, (BYTE)1);
	ILOG("-> PMHOWURL send menu=[%s] ret=%d", (LPCTSTR)m_menu, (int)lr);
}

// Same as CEdgeWnd::SendTR.
LRESULT CIEWnd::SendTR(CString strName, BYTE type, CString strData, BYTE key)
{
	char	buff[256]{};
	struct _userTH udat {};
	int	idx = m_Param.name.GetLength();

	CopyMemory(buff, m_Param.name, idx);
	buff[idx++] = '\t';

	CopyMemory(udat.trc, strName, strName.GetLength());
	udat.stat = type;
	udat.key = m_Param.key;
	CopyMemory(&buff[idx], &udat, L_userTH);
	idx += L_userTH;

	CopyMemory(&buff[idx], strData, strData.GetLength());

	return m_pParent->SendMessage(WM_USER, MAKEWPARAM(invokeTRx, strData.GetLength()), (LPARAM)buff);
}

// PMHOWURL response. Always BROWSER style (non-BROWSER -> LoadService + auth via GetURL).
//   popup : default browser (cert login -> PopupCertPost form, else GET)
//   embed : same as CEdgeWnd (cert POST or GET+FDS)
LRESULT CIEWnd::OnMessage(WPARAM wParam, LPARAM lParam)
{
	if (LOBYTE(LOWORD(wParam)) != DLL_OUBx)
		return 0;

	AXLOG_SCOPE(m_log);
	AXLOG_TAG(m_log, 'R');

	struct _extTHx* exth = (struct _extTHx*)lParam;
	struct _web_mod* outweb = (struct _web_mod*)exth->data;

	CString type(outweb->type, sizeof(outweb->type));
	CString url(outweb->url, sizeof(outweb->url));
	type.Trim();
	url.Remove(0);
	url.Trim();

	const int q = url.Find('?');
	ILOG("<< PMHOWURL menu=[%s] type=[%s] url=[%s] len=%d",
		(LPCTSTR)m_menu, (LPCTSTR)type, (LPCTSTR)(q >= 0 ? url.Left(q) : url), url.GetLength());

	if (url.IsEmpty())
	{
		ILOG("SKIP why=[empty url]");
		return 0;
	}

	m_bCertLogin = FALSE;
	m_sCert.Empty();
	const CString rawUrl = url;		// TR value, used as 'url' field of cert POST

	// Always BROWSER style (same as CEdgeWnd). BrowserMode / ignoreWMAP are no longer read.
	// MAP etc: relative path -> LoadService + auth (GetURL). BROWSER: url as is.
	if (type.CompareNoCase("BROWSER") != 0)
	{
		ILOG("type=[%s] -> BROWSER (LoadService)", (LPCTSTR)type);
		type = "BROWSER";
		url = GetURL(rawUrl);
	}

	if (m_bForcePopup)
	{
		url = MakeFinalUrl(url);

		if (m_bCertLogin)
			PopupCertPost(rawUrl);			// POST needs a form page
		else
			PopupUrl(url);
		return 0;
	}

	// ---- embed, BROWSER: same as CEdgeWnd IE branch (cert POST / GET+FDS) ----
	if (type.CompareNoCase("BROWSER") == 0)
	{
		if (!m_pHtml)
		{
			ILOG("SKIP why=[no CAxBrowser]");
			return 0;
		}

		const CString finalUrl = MakeFinalUrl(url);

		if (m_bCertLogin)
		{
			CString base(m_baseURL);
			if (base.Left(7).CompareNoCase("http://") == 0)
				base = "https://" + base.Mid(7);

			const BOOL bCloud = CEdgeWnd::CheckCloude();
			CString target = rawUrl;		// url value as is (same as CEdgeWnd m_sUrl)
			if (m_sMapName == "IB831300")	// online account opening
			{
				const int ifind = target.Find("&auth");
				if (ifind > 0)
					target = target.Left(ifind);
			}

			CString body;
			body.Format("url=%s&cflag=1&certType=%s&auth=%s", (LPCTSTR)target, bCloud ? "cloud" : "", (LPCTSTR)m_sCert);
			CString fds;
			if (m_sMapName != "IB831300")
			{
				fds = GetFSDValue();
				body += fds;
			}

			ILOG("-> CERT POST map=[%s] certType=[%s] fds len=%d body len=%d",
				(LPCTSTR)m_sMapName, bCloud ? "cloud" : "", fds.GetLength(), body.GetLength());
			m_pHtml->Navigate2(base, 0, NULL,
				"Content-Type: application/x-www-form-urlencoded\r\n",
				(LPVOID)(LPCSTR)body, (DWORD)body.GetLength());
		}
		else
			EmbedGet(finalUrl, TRUE);
		return 0;
	}

	return 0;
}

// Same as CEdgeWnd::GetURL (path from PMHOWURL).
CString CIEWnd::GetURL(const CString& path)
{
	AXLOG_SCOPE(m_log);
	CString temp(path);
	temp.MakeUpper();
	if (temp.GetLength() > 5 && temp.Left(5) == "DHTTP")
		return path.Mid(1);				// dhttp -> direct

	return m_baseURL + "?url=" + path + "&auth=" + GetAuthParam();
}

// Same as CEdgeWnd::MakeFinalUrl.
CString CIEWnd::MakeFinalUrl(CString url)
{
	AXLOG_SCOPE(m_log);
	ILOG("url=[%s]", LogUrl(url));
	if (url.Find("${authval}") != -1)
		url.Replace("${authval}", (LPCTSTR)GetAuthParam());
	
	if (url.Find("ibks.com") != -1)
	{
		if (url.Find("?") == -1)
			url += "?";
		url += "&keyB_YN=Y&nPro_YN=N&aos_YN=N";	// firewall/keyboard/aos off (SetNoParam)
		url.Replace("http://", "https://");
	}
	return url;
}

// Embedded GET (same as CEdgeWnd::NavigateFinalGet). FDS only for BROWSER/direct url.
void CIEWnd::EmbedGet(const CString& url, BOOL bFds)
{
	AXLOG_SCOPE(m_log);
	if (!m_pHtml)
	{
		ILOG("SKIP why=[no CAxBrowser]");
		return;
	}

	const CString fds = bFds ? GetFSDValue() : CString();
	const CString navUrl = url + fds;
	const int q = navUrl.Find('?');
	ILOG("-> GET url=[%s] len=%d fds len=%d",
		(LPCTSTR)(q >= 0 ? navUrl.Left(q) : navUrl), navUrl.GetLength(), fds.GetLength());
	m_pHtml->Navigate2(navUrl);
}

// Same as CEdgeWnd::GetAuthParam. Sets m_bCertLogin / m_sCert.
CString CIEWnd::GetAuthParam()
{
	AXLOG_SCOPE(m_log);
	CString auth = "ip=";

	SYSTEMTIME st1;
	GetSystemTime(&st1);
	CTime time(st1);
	time += CTimeSpan(0, 9, 0, 0);		// KST
	CString strTime;
	strTime.Format("%04d%02d%02d%02d%02d%02d", time.GetYear(), time.GetMonth(), time.GetDay(), time.GetHour(), time.GetMinute(), time.GetSecond());

	auth += URLEncode(m_ipAddr);
	auth += "&mac=" + URLEncode(m_MacAddr);
	auth += "&dt=" + URLEncode(strTime);
	auth += "&id=" + URLEncode(m_userID);

	const CString sPswd = GetUserPassword();
	const CString sCertPw = GetCertPassword();
	const BOOL bUseCert = (sPswd == "" || sPswd.Find("CERTLOGIN") > -1);

	if (bUseCert)
	{
		m_bCertLogin = TRUE;
		auth += "&certpw=" + URLEncode(sCertPw);
		m_sCert = URLEncode(HTSEncode(auth, "ibkis"));
	}
	else
		auth += "&pw=" + URLEncode(sPswd);

	auth = URLEncode(HTSEncode(auth, "ibkis"));
	ILOG("mode=[%s] pwLen=%d certPwLen=%d mainFrame=%d authLen=%d",
		bUseCert ? "CERT" : "PW", sPswd.GetLength(), sCertPw.GetLength(), m_pMainFrame != nullptr, auth.GetLength());
	return auth;
}

CString CIEWnd::GetUserPassword()
{
	if (m_pMainFrame)
		return CString((LPCTSTR)m_pMainFrame->SendMessage(WM_USER, MMSG_GETPASSWORD));
	return "";
}

CString CIEWnd::GetCertPassword()
{
	if (m_pMainFrame)
		return CString((LPCTSTR)m_pMainFrame->SendMessage(WM_USER, MMSG_GETCERTPASSWORD));
	return "";
}

// Same as CEdgeWnd::URLEncode (unsigned fix for bytes >= 0x80).
CString CIEWnd::URLEncode(const char* lpszURL)
{
	CString dest, v;
	for (const unsigned char* p = (const unsigned char*)lpszURL; *p; p++)
	{
		const unsigned char uc = *p;
		if ((uc >= 'A' && uc <= 'Z') || (uc >= 'a' && uc <= 'z') || (uc >= '0' && uc <= '9') || uc == '_' || uc == '.')
			dest += (char)uc;
		else
		{
			v.Format("%%%02X", uc);
			dest += v;
		}
	}
	return dest;
}

// Same as CEdgeWnd::HTSEncode.
CString CIEWnd::HTSEncode(const char* lpszSource, const char* key)
{
	const int lenKey = (int)strlen(key);
	const int lenSource = (int)strlen(lpszSource);
	if (lenSource == 0 || lenKey == 0)
		return "";

	std::unique_ptr<char[]> buffer = std::make_unique<char[]>(lenSource + 1);
	for (int i = 0; i < lenSource; i++)
		buffer[i] = (lpszSource[i] ^ (0x0f & key[i % lenKey])) - 1;
	buffer[lenSource] = 0x00;
	return CString(buffer.get());
}

// Same as CEdgeWnd::GetLocalIP.
void CIEWnd::GetLocalIP()
{
	char szHostName[64] = { 0 };
	::gethostname(szHostName, sizeof(szHostName));
	if (lstrcmp(szHostName, "") == 0)
		return;

	HOSTENT FAR* lphostent = ::gethostbyname(szHostName);
	for (int ii = 0; lphostent; ii++)
	{
		if (!lphostent->h_addr_list[ii])
			break;
		sprintf(szHostName, "%u.%u.%u.%u",
			0xff & lphostent->h_addr_list[ii][0], 0xff & lphostent->h_addr_list[ii][1],
			0xff & lphostent->h_addr_list[ii][2], 0xff & lphostent->h_addr_list[ii][3]);
		m_ipAddr = szHostName;
	}
}

// Same as CEdgeWnd::GetMAC.
void CIEWnd::GetMAC()
{
	char buff[20]{};
	CString file;
	file.Format("%s\\tab\\AXIS.INI", m_sRoot);
	GetPrivateProfileString("PCDATA", "sPhyMac", "", buff, sizeof(buff), file);
	m_MacAddr.Format("%s", buff);
	m_MacAddr.TrimRight();
	m_MacAddr.MakeLower();
}

// Same as CEdgeWnd::GetFSDValue: "&FDS=<encoded>" or "".
CString CIEWnd::GetFSDValue()
{
	AXLOG_SCOPE(m_log);
	if (m_description.Find("NOFDS") >= 0)
	{
		ILOG("NOFDS -> skip");
		return "";
	}

	CString filename;
	filename.Format("%s\\tab\\AXISENC.INI", m_sRoot);
	char readB[8]{};
	GetPrivateProfileString("FDS", "weblink", "0", readB, sizeof(readB), filename);
	CString weblink(readB);
	weblink.TrimRight();
	ILOG("AXISENC [FDS] weblink=[%s]", (LPCTSTR)weblink);
	if (weblink != "1")
		return "";

	CString sPath;
	sPath.Format("%s\\dev\\I3GManager.dll", m_sRoot);
	HMODULE hInfoDll = LoadLibrary(sPath);
	if (hInfoDll == nullptr)
	{
		ILOG("LoadLibrary I3GManager.dll FAIL err=%u", GetLastError());
		return "";
	}

	CString sRes;
	typedef bool (*NPGetHtsWData_Func)(__in int nThreadTimeOut, __out char* szWData);
	NPGetHtsWData_Func npFunc = (NPGetHtsWData_Func)GetProcAddress(hInfoDll, "NPGetHtsWData");
	if (npFunc)
	{
		char szWData[2048] = { 0, };
		if (npFunc(20, szWData))
		{
			CString sval(szWData);
			sval.TrimRight();
			sRes = "&FDS=" + URLEncode(sval);
		}
	}
	FreeLibrary(hInfoDll);

	ILOG("FDS len=%d", sRes.GetLength());
	return sRes;
}

// Same as CX_WebLink::openhtml(cert): fill tab\edge.html -> tab\edgeRP.html (auto POST) -> open.
void CIEWnd::PopupCertPost(const CString& rawUrl)
{
	AXLOG_SCOPE(m_log);
	CString tpl, out;
	tpl.Format("%s\\tab\\edge.html", m_sRoot);
	out.Format("%s\\tab\\edgeRP.html", m_sRoot);

	CFile f;
	if (!f.Open(tpl, CFile::modeRead | CFile::shareDenyNone))
	{
		ILOG("FAIL why=[no template tab\\edge.html]");
		return;
	}
	const int len = (int)f.GetLength();
	CString data;
	f.Read(data.GetBuffer(len), len);
	data.ReleaseBuffer(len);
	f.Close();

	data.Replace("replace", m_sCert);
	data.Replace("tmpurl", rawUrl);

	if (!f.Open(out, CFile::modeCreate | CFile::modeWrite | CFile::shareDenyNone))
	{
		ILOG("FAIL why=[cannot write tab\\edgeRP.html]");
		return;
	}
	f.Write((LPCTSTR)data, data.GetLength());
	f.Close();

	const HINSTANCE hRet = ShellExecute(NULL, _T("open"), out, NULL, NULL, SW_SHOWNORMAL);
	ILOG("-> cert POST page ret=%d certLen=%d", (int)(INT_PTR)hRet, m_sCert.GetLength());
	m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_Param.key, evOnClick)), (LPARAM)m_Param.name.GetString());
}

int CIEWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	m_sRoot.Format("%s", (char*)m_pParent->SendMessage(WM_USER, MAKEWPARAM(variantDLL, homeCC), 0));
	m_sRoot.TrimRight();

	m_baseURL = "http://www.ibks.com/LoadService.jsp";
	m_sMapName = (LPCTSTR)m_pParent->SendMessage(WM_USER, MAKEWPARAM(mapDLL, 1));
	m_userID.Format("%s", (char*)m_pParent->SendMessage(WM_USER, MAKEWPARAM(variantDLL, userCC), 0));

	// main frame hwnd for password lookup (same as CEdgeWnd::OnCreate)
	CString sname, userD;
	sname.Format("%s", (char*)m_pParent->SendMessage(WM_USER, MAKEWPARAM(variantDLL, nameCC), 0));
	userD.Format("%s\\user\\%s\\%s.ini", m_sRoot, sname, sname);
	char readB[64]{};
	if (GetPrivateProfileString("MODE", "main", "", readB, sizeof(readB), userD) > 0)
		m_pMainFrame = CWnd::FromHandle((HWND)(INT_PTR)atoi(readB));

	GetLocalIP();
	GetMAC();

	if (m_bScroll)
	{
		m_Htmlrc.SetRect(-2, -2, m_Param.rect.Width() + 2, m_Param.rect.Height() + 2);
		m_pHtml = new CAxBrowser;
		m_pHtml->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, m_Htmlrc, this, 0);
	}
	else
	{
		std::unique_ptr<CWnd> pRefView = std::make_unique<CWnd>();
		pRefView->Create(NULL, NULL, WS_CHILD | WS_VSCROLL, CRect(0, 0, 50, 50), this, 0);

		CRect	crc;
		pRefView->GetClientRect(&crc);
		pRefView.reset();

		m_scrGap = 50 - crc.Width();

		m_Htmlrc.SetRect(-2, -2, m_Param.rect.Width() + 2 + m_scrGap, m_Param.rect.Height() + 2 + m_scrGap);
		m_pHtml = new CAxBrowser;
		m_pHtml->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, m_Htmlrc, this, 0);
		m_pHtml->SetParentView(m_pParent);
		m_pHtml->m_scrGap = m_scrGap;
	}
	if (IsDev())
	{
		m_sURL.Replace("www.ibks.com", "test.ibks.com");
	}

	if (!m_sURL.IsEmpty())
		m_pHtml->Navigate2(m_sURL);

		PostMessage(WM_IE_READY);

	return 0;
}

BOOL CIEWnd::IsDev()
{
	CString strdata, name;
	name = Variant(nameCC, "");

	int readL = 0;
	char readB[1024];
	CString userD;
	userD.Format("%s\\%s\\%s\\%s.ini", m_sRoot, "user", name, name);
	readL = GetPrivateProfileString("MODE", "DEV", "", readB, sizeof(readB), userD);

	if (readL <= 0)
		return 0;

	CString sDEV;
	sDEV.Format("%s", readB);
	if (sDEV == "1")
		return TRUE;
	else
		return FALSE;
}

void CIEWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	if (!m_pHtml)
		return;

	CRect	rc;
	GetWindowRect(&rc);

	m_pHtml->SetWindowPos(NULL, -2, -2, rc.Width() + 2 + m_scrGap, rc.Height() + 2 + m_scrGap, NULL);
	Invalidate();
}

CString CIEWnd::Variant(int comm, CString data)
{
	CString retvalue;
	char* dta = (char*)m_pParent->SendMessage(WM_USER, MAKEWPARAM(variantDLL, comm), (LPARAM)(LPCTSTR)data);

	if ((long)dta > 1)
		retvalue = dta;
	else
		return "";

	return retvalue;
}