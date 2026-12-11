// EdgeWnd.cpp : implementation file
//

#include "stdafx.h"
#include "CX_WEBEDGE.h"
#include "EdgeWnd.h"

#include "ViewComponent.h"
#include "AxBrowser.h"

// [FnGuide Auth] RSA-OAEP-SHA256 (Windows CNG)
#include <bcrypt.h>
#include <wincrypt.h>
#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "crypt32.lib")

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEdgeWnd
#define TM_IB2023 9999
#define TM_FNAUTH 9998			// [FnGuide Auth] NavigateAuth 재시도 타이머
#define FN_AUTH_MAX_RETRY 10

#define ELOG(fmt, ...)			axlogc(m_log, LOG_WEB, fmt, ##__VA_ARGS__)
#define ELOG_EV(ev, seq, fmt, ...)	Output_DebugString("[edge][>> " ev ":%d]<#%d.E%d> " fmt, __LINE__, seq, ++m_stepNav, ##__VA_ARGS__)

static constexpr UINT s_runAsyncWindowMessage = WM_APP;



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

struct _web_mid
{
	char	gubn[1];	        // 구분
	char	scno[4];			// 화면번호
};
#define sz_WEBMID		sizeof(struct _web_mid) 

struct	_web_mod {
	char	gmsg[32];		//메세지
	char	grid_o[103];
	char	nrec[4];
	char	scno[4];		// 화면번호
	char	dumy[80];		// Dummy
	char	type[16];		// Type	
	//char	widt[5];		// width	
	//char	heig[5];		// height	
	char	url[600];		// URL	
};

// 멀티바이트(CP_ACP) -> UTF-16. 버퍼 크기 고정 없이 길이에 맞춰 변환
static CStringW ToWide(const CString& src, UINT codePage = CP_ACP)
{
	CStringW out;
	if (src.IsEmpty())
		return out;

	int nLen = MultiByteToWideChar(codePage, 0, (LPCSTR)src, src.GetLength(), NULL, 0);
	if (nLen <= 0)
		return out;

	wchar_t* p = out.GetBuffer(nLen);
	MultiByteToWideChar(codePage, 0, (LPCSTR)src, src.GetLength(), p, nLen);
	out.ReleaseBuffer(nLen);
	return out;
}

// "http://" 로 시작하면 "https://" 로 (이미 https 면 그대로)
static void ForceHttps(CString& url)
{
	if (url.Left(7).CompareNoCase("http://") == 0)
		url = "https://" + url.Mid(7);
}

// [FnGuide Auth] Auth 파라미터명 (ONLYBROWSER.INI [FNGUIDE] AuthParam) - 로그 마스킹용
static CString g_fnAuthParam;

// =====================================================================
//  [FnGuide Auth] CompanyWise 고객사별 Auth 인증
//   - 화면 스크립트 BROWSER0.NavigateAuth(url) -> NavigateAuth() -> NavigateCore()
//     (기존 BROWSER0.Navigate(url) 는 원본 그대로, Auth 없음)
//   - 대상 host 이면 이동 직전에 Auth 생성 후 URL 에 붙임 (Auth 는 생성 후 60초 이내 유효)
//   - 운영 전환일 2026.11.03 / 적용 기한 2026.12.30
//
//   ONLYBROWSER.INI
//   [FNGUIDE]
//   Enable=1        ; 0 이면 Auth 를 붙이지 않음 (기존 방식)
//   TestMode=1      ; 1 이면 comp -> testcomp, m.comp -> devmcomp 로 바꿔 호출
//   Cn=ibk
//   AuthParam=auth  ; AuthGuide 의 파라미터명
//   PublicKey=MIIBIjANBgkq...  ; 공개키 Base64 본문 (한 줄, BEGIN/END 줄 있어도 됨)
// =====================================================================

// URL 에서 host 만 소문자로 추출  scheme://[user@]host[:port]/...
static CString FnGetHost(const CString& url)
{
	CString s(url);
	s.Trim();
	const int sch = s.Find("://");
	if (sch < 0)
		return "";

	s = s.Mid(sch + 3);
	const int end = s.FindOneOf("/?#");
	if (end >= 0)
		s = s.Left(end);
	const int at = s.ReverseFind('@');
	if (at >= 0)
		s = s.Mid(at + 1);
	const int colon = s.Find(':');
	if (colon >= 0)
		s = s.Left(colon);

	s.MakeLower();
	return s;
}

// Auth 적용 대상 host (mglobaletf.wisereport.co.kr 등은 미대상 -> 기존 방식)
static BOOL IsFnAuthUrl(const CString& url)
{
	static const char* s_hosts[] = {
		"comp.wisereport.co.kr",
		"m.comp.wisereport.co.kr",
		"testcomp.wisereport.co.kr",
		"devmcomp.wisereport.co.kr",
	};

	const CString host = FnGetHost(url);
	for (int i = 0; i < (int)_countof(s_hosts); i++)
	{
		if (host == s_hosts[i])
			return TRUE;
	}
	return FALSE;
}

// 쿼리 파라미터 추가 (#fragment 가 있으면 그 앞에)
static CString FnAppendQuery(const CString& url, const CString& name, const CString& value)
{
	CString base(url), frag;
	const int hash = base.Find('#');
	if (hash >= 0)
	{
		frag = base.Mid(hash);
		base = base.Left(hash);
	}

	if (base.Find('?') < 0)
		base += "?";
	else if (base.Right(1) != "?" && base.Right(1) != "&")
		base += "&";

	base += name + "=" + value;
	return base + frag;
}

// URL 에 해당 쿼리 파라미터가 있는지 (대소문자 무시)
static BOOL FnHasParam(const CString& url, const CString& name)
{
	CString low(url), key(name + "=");
	low.MakeLower();
	key.MakeLower();
	return (low.Find("?" + key) >= 0 || low.Find("&" + key) >= 0);
}

static CString FnIniPath(const CString& root)
{
	CString p;
	p.Format("%s\\tab\\%s", (LPCSTR)root, "ONLYBROWSER.INI");
	return p;
}

// 공개키 길이 때문에 버퍼를 넉넉히 (ProfileStr 은 MAX_PATH 라 잘림)
static CString FnIniStr(const CString& root, const char* key, const char* def)
{
	char buf[4096] = { 0, };
	GetPrivateProfileString("FNGUIDE", key, def, buf, sizeof(buf), FnIniPath(root));
	CString s(buf);
	s.Trim();
	return s;
}

static int FnIniInt(const CString& root, const char* key, int def)
{
	return (int)GetPrivateProfileInt("FNGUIDE", key, def, FnIniPath(root));
}

// TestMode=1 이면 운영 host -> 테스트 host (화면 URL 은 그대로 둠)
static void FnApplyTestHost(const CString& root, CString& url)
{
	if (FnIniInt(root, "TestMode", 0) != 1)
		return;

	const CString host = FnGetHost(url);
	CString to;
	if (host == "comp.wisereport.co.kr")
		to = "testcomp.wisereport.co.kr";
	else if (host == "m.comp.wisereport.co.kr")
		to = "devmcomp.wisereport.co.kr";
	else
		return;

	CString low(url);
	low.MakeLower();
	const int p = low.Find("://" + host);
	if (p >= 0)
		url = url.Left(p + 3) + to + url.Mid(p + 3 + host.GetLength());
}

// 공개키(PEM 또는 Base64 본문) -> BCrypt 키 핸들. 사용 후 BCryptDestroyKey
static BCRYPT_KEY_HANDLE FnImportPublicKey(CString pem)
{
	pem.Replace("-----BEGIN PUBLIC KEY-----", "");
	pem.Replace("-----END PUBLIC KEY-----", "");
	pem.Remove('\r');
	pem.Remove('\n');
	pem.Remove(' ');
	pem.Remove('\t');
	if (pem.IsEmpty())
		return NULL;

	DWORD derLen = 0;
	if (!CryptStringToBinaryA(pem, 0, CRYPT_STRING_BASE64, NULL, &derLen, NULL, NULL) || derLen == 0)
		return NULL;

	CByteArray der;
	der.SetSize(derLen);
	if (!CryptStringToBinaryA(pem, 0, CRYPT_STRING_BASE64, der.GetData(), &derLen, NULL, NULL))
		return NULL;

	CERT_PUBLIC_KEY_INFO* info = NULL;
	DWORD infoLen = 0;
	if (!CryptDecodeObjectEx(X509_ASN_ENCODING, X509_PUBLIC_KEY_INFO, der.GetData(), derLen,
		CRYPT_DECODE_ALLOC_FLAG, NULL, &info, &infoLen))
		return NULL;

	BCRYPT_KEY_HANDLE hKey = NULL;
	if (!CryptImportPublicKeyInfoEx2(X509_ASN_ENCODING, info, 0, NULL, &hKey))
		hKey = NULL;

	LocalFree(info);
	return hKey;
}

// RSA-OAEP-SHA256 암호화 (2048비트 키 기준 평문 최대 190바이트)
static BOOL FnRsaOaepSha256(BCRYPT_KEY_HANDLE hKey, const CStringA& plain, CByteArray& out)
{
	BCRYPT_OAEP_PADDING_INFO pad = { BCRYPT_SHA256_ALGORITHM, NULL, 0 };
	ULONG cb = 0;

	NTSTATUS st = BCryptEncrypt(hKey, (PUCHAR)(LPCSTR)plain, (ULONG)plain.GetLength(), &pad,
		NULL, 0, NULL, 0, &cb, BCRYPT_PAD_OAEP);
	if (!BCRYPT_SUCCESS(st) || cb == 0)
	{
		return FALSE;
	}

	out.SetSize(cb);
	st = BCryptEncrypt(hKey, (PUCHAR)(LPCSTR)plain, (ULONG)plain.GetLength(), &pad,
		NULL, 0, out.GetData(), cb, &cb, BCRYPT_PAD_OAEP);
	if (!BCRYPT_SUCCESS(st))
	{
		return FALSE;
	}

	out.SetSize(cb);
	return TRUE;
}

// Base64 -> Base64URL ('+' -> '-', '/' -> '_', '=' 제거)
static CString FnBase64Url(const BYTE* p, DWORD n)
{
	DWORD len = 0;
	if (!CryptBinaryToStringA(p, n, CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF, NULL, &len) || len == 0)
		return "";

	CStringA s;
	char* buf = s.GetBuffer(len);
	if (!CryptBinaryToStringA(p, n, CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF, buf, &len))
	{
		s.ReleaseBuffer(0);
		return "";
	}
	s.ReleaseBuffer(len);

	s.Replace('+', '-');
	s.Replace('/', '_');
	s.TrimRight('=');
	return CString(s);
}

// payload (AuthGuide 형식: 필드 순서 고정, 공백/개행 없음)
//  {"p":"a","cn":"ibk","m":"cre","t":"yyyyMMddHHmmss","v":"r1"}
//  t : KST 기준 생성 시각. 현재는 PC 시계 기준 (UTC + 9시간, PC 시간대 설정과 무관)
//  TODO: 서버 시간 반영 (PC 시계가 60초 이상 틀리면 인증 실패)
static CStringA FnBuildPayload(const CString& cn)
{
	__time64_t now = _time64(NULL) + 9 * 60 * 60;
	struct tm kst = { 0, };
	_gmtime64_s(&kst, &now);

	CStringA s;
	s.Format("{\"p\":\"a\",\"cn\":\"%s\",\"m\":\"cre\",\"t\":\"%04d%02d%02d%02d%02d%02d\",\"v\":\"r1\"}",
		(LPCSTR)cn,
		kst.tm_year + 1900, kst.tm_mon + 1, kst.tm_mday,
		kst.tm_hour, kst.tm_min, kst.tm_sec);
	return s;
}

// Auth 생성 (값 자체는 로그에 남기지 않음)
static BOOL FnMakeAuth(const CString& root, CString& outAuth)
{
	outAuth.Empty();

	BCRYPT_KEY_HANDLE hKey = FnImportPublicKey(FnIniStr(root, "PublicKey", ""));
	if (!hKey)
	{
		return FALSE;
	}

	const CStringA payload = FnBuildPayload(FnIniStr(root, "Cn", "ibk"));
	CByteArray enc;
	const BOOL ok = FnRsaOaepSha256(hKey, payload, enc);
	BCryptDestroyKey(hKey);
	if (!ok)
	{
		return FALSE;
	}

	outAuth = FnBase64Url(enc.GetData(), (DWORD)enc.GetSize());
	return !outAuth.IsEmpty();
}

// [FnGuide Auth] same transform as CEdgeWnd::NavigateCore (used by CIEWnd::NavigateAuth)
CString CEdgeWnd::FnBuildAuthUrl(const CString& root, const CString& rawUrl, int* pAuth)
{
	CString url(rawUrl);
	url.Trim();
	if (pAuth)
		*pAuth = -1;

	if (!IsFnAuthUrl(url) || FnIniInt(root, "Enable", 1) != 1)
		return url;

	ForceHttps(url);
	FnApplyTestHost(root, url);

	const CString cn = FnIniStr(root, "Cn", "ibk");
	if (!FnHasParam(url, "cn"))
		url = FnAppendQuery(url, "cn", cn);

	g_fnAuthParam = FnIniStr(root, "AuthParam", "auth");

	CString auth;
	const BOOL bAuth = FnMakeAuth(root, auth);
	if (bAuth)
		url = FnAppendQuery(url, g_fnAuthParam, auth);
	if (pAuth)
		*pAuth = bAuth ? 1 : 0;
	return url;
}

CEdgeWnd::CEdgeWnd()
{
	EnableAutomation();
}

CEdgeWnd::~CEdgeWnd()
{
}

void CEdgeWnd::OnFinalRelease()
{
	// When the last reference for an automation object is released
	// OnFinalRelease is called.  The base class will automatically
	// deletes the object.  Add additional cleanup required for your
	// object before calling the base class.

	CWnd::OnFinalRelease();
}


BEGIN_MESSAGE_MAP(CEdgeWnd, CWnd)
	//{{AFX_MSG_MAP(CEdgeWnd)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_MESSAGE(WM_USER, OnMessage)
	ON_WM_PAINT()
	ON_MESSAGE(WM_EDGE_FAILED, OnEdgeFailed)
END_MESSAGE_MAP()


BEGIN_DISPATCH_MAP(CEdgeWnd, CWnd)
	//{{AFX_DISPATCH_MAP(CEdgeWnd)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_DISPATCH_MAP
	DISP_FUNCTION_ID(CEdgeWnd, "Navigate", dispidNavigate, Navigate, VT_EMPTY, VTS_BSTR)
	DISP_FUNCTION_ID(CEdgeWnd, "Navigate2", dispidNavigate2, Navigate2, VT_EMPTY, VTS_I2 VTS_BSTR)
	DISP_FUNCTION_ID(CEdgeWnd, "NavigateAuth", dispidNavigateAuth, NavigateAuth, VT_EMPTY, VTS_BSTR)
	DISP_FUNCTION_ID(CEdgeWnd, "GoBack", dispidGoBack, GoBack, VT_EMPTY, VTS_NONE)
	DISP_FUNCTION_ID(CEdgeWnd, "GoForward", dispidGoForward, GoForward, VT_EMPTY, VTS_NONE)
	DISP_FUNCTION_ID(CEdgeWnd, "BrowserPopup", dispidBrowserPopup, BrowserPopup, VT_EMPTY, VTS_BSTR)
	DISP_FUNCTION_ID(CEdgeWnd, "Seturl2", dispidSeturl2, Seturl2, VT_EMPTY, VTS_BSTR)
END_DISPATCH_MAP()

// Note: we add support for IID_IEdgeWnd to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .ODL file.

// {FA4AE7FB-92A9-4452-9C50-F08EDAB6E985}
static const IID IID_IEdgeWnd =
{ 0xfa4ae7fb, 0x92a9, 0x4452, { 0x9c, 0x50, 0xf0, 0x8e, 0xda, 0xb6, 0xe9, 0x85 } };

BEGIN_INTERFACE_MAP(CEdgeWnd, CWnd)
	INTERFACE_PART(CEdgeWnd, IID_IEdgeWnd, Dispatch)
END_INTERFACE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEdgeWnd message handlers

void CEdgeWnd::SetParam(_param* pParam)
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
			_sURL = sTmp;
		else
			_sURL = sTmp.Left(nPos);
	}

	sToken = _T("/s");
	nPos = m_Param.options.Find(sToken, 0);
	if (nPos >= 0)
	{
		_bScroll = true;
	}
	else
		_bScroll = false;
}

void CEdgeWnd::Navigate(BSTR sUrl)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	AXLOG_SCOPE(m_log);
	KillTimer(TM_IB2023);
	m_strurl.Format("%s", sUrl);
	m_strurl.Trim();

	AXLOG_BEGIN(m_log);
	ELOG("url=[%s] webView=%d IE=%d", (LPCTSTR)LogUrl(m_strurl), m_webView != nullptr, m_bUseIE);

	if ((m_webView != nullptr || m_bUseIE) && IsDupNavigate(m_strurl))
		return;

	if (NavigateIE(m_strurl))
		return;

	if (m_webView == nullptr)
	{
		ELOG("!!!! webView not ready -> wait (TM_IB2023)");
		m_nNavRetry = 0;
		SetTimer(TM_IB2023, 1000, nullptr);
		return;
	}

	HRESULT hresult = m_webView->Navigate(ToWide(m_strurl));
	ELOG("Edge Navigate hr=0x%08X", hresult);

	if (hresult == S_OK)
	{
		ResizeEverything();
	}
}

void CEdgeWnd::Navigate2(SHORT igubn, BSTR sUrl)
{
	AXLOG_SCOPE(m_log);
	AXLOG_BEGIN(m_log);
	ELOG("igubn=[%d] sUrl=[%s]", igubn, sUrl);

	if (igubn == 3)  //PC 기본 브라우저  팝업
	{
		CString strUrl;
		strUrl.Format("%s", sUrl);

		// 앞뒤 공백 제거
		strUrl.Trim();

		// http://로 시작하면 https://로 변경
		if (strUrl.Left(7).CompareNoCase("http://") == 0)
		{
			strUrl = "https://" + strUrl.Mid(7);
		}
		// https://가 없으면 앞에 https:// 추가

		if (strUrl.Left(8).CompareNoCase("https://") != 0)
		{
			strUrl = "https://" + strUrl;
		}


		// 기본 브라우저로 URL 실행
		ShellExecute(NULL, "open", strUrl, NULL, NULL, SW_SHOWNORMAL);
	}
	else if (igubn == 5)
	{
		CString strUrl;
		strUrl.Format("%s", (LPCSTR)sUrl);
		NavigateDirect(strUrl);
	}
	else
	{
		m_menu.Format("%s", sUrl);
		m_menu.TrimRight();
		SearchURL();
	}
}

void CEdgeWnd::Navigate_strUrl()
{
	AXLOG_SCOPE(m_log);
	KillTimer(TM_IB2023);
	if (NavigateIE(m_strurl))
		return;
	if (m_webView == nullptr)
	{
		if (++m_nNavRetry < FN_AUTH_MAX_RETRY)	// same limit as NavigateAuth (10 times, 1 s)
		{
ELOG("webView not ready -> retry %d/%d", m_nNavRetry, FN_AUTH_MAX_RETRY);
			SetTimer(TM_IB2023, 1000, nullptr);
		}
		else
			ELOG("webView not ready -> GIVE UP url=[%s]", (LPCTSTR)LogUrl(m_strurl));
		return;
	}

	if (IsDupNavigate(m_strurl))
		return;

	HRESULT hresult = m_webView->Navigate(ToWide(m_strurl));	// no fixed 256 buffer
ELOG("Edge Navigate (retry %d) hr=0x%08X", m_nNavRetry, hresult);

	if (hresult == S_OK)
	{
		ResizeEverything();
	}
	else
	{
	}
}

// =====================================================================
//  [FnGuide Auth] 화면 스크립트 BROWSER0.NavigateAuth(url)
//   - 기존 Navigate() 와 별개. 이 함수로 들어온 경우에만 Auth 를 붙인다.
//   - WebView 준비 전이면 TM_FNAUTH 타이머로 1초 뒤 재시도 (최대 FN_AUTH_MAX_RETRY 회)
//   - Auth 는 실제 이동 직전에 생성 (생성 후 60초 이내 유효)
// =====================================================================
void CEdgeWnd::NavigateAuth(BSTR sUrl)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	AXLOG_SCOPE(m_log);
	KillTimer(TM_FNAUTH);
	KillTimer(TM_IB2023);		// 대기 중인 기존 Navigate 재시도가 있으면 취소 (마지막 호출 우선)

	m_strAuthUrl.Format("%s", sUrl);	// 원본 URL 만 저장
	m_nAuthRetry = 0;

	AXLOG_BEGIN(m_log);
	ELOG("url=[%s] webView=%d IE=%d", (LPCTSTR)LogUrl(m_strAuthUrl), m_webView != nullptr, m_bUseIE);
	
	if (m_bUseIE)
	{
		NavigateCore(m_strAuthUrl);
		return;
	}

	if (m_webView == nullptr)
	{
		ELOG("webView not ready -> WAIT (timer, latest call wins)");
		SetTimer(TM_FNAUTH, 1000, nullptr);
		return;
	}

	NavigateCore(m_strAuthUrl);
}

void CEdgeWnd::NavigateAuth_strUrl()
{
	AXLOG_SCOPE(m_log);
	KillTimer(TM_FNAUTH);

	if (m_bUseIE)
	{
		NavigateCore(m_strAuthUrl);
		return;
	}

	if (m_webView == nullptr)
	{
		if (++m_nAuthRetry < FN_AUTH_MAX_RETRY)
		{
ELOG("webView not ready -> retry %d/%d", m_nAuthRetry, FN_AUTH_MAX_RETRY);
			SetTimer(TM_FNAUTH, 1000, nullptr);
		}
		else
		{
ELOG("webView not ready -> GIVE UP url=[%s]", (LPCTSTR)LogUrl(m_strAuthUrl));
		}
		return;
	}

	NavigateCore(m_strAuthUrl);
}

// =====================================================================
//  [FnGuide Auth] 실제 이동 (NavigateAuth 전용)
//   - FnGuide 대상 host 이면 테스트 host 전환 + cn 보정 + Auth 추가
//   - 대상 host 가 아니면 Auth 없이 그대로 이동
//   - 길이 제한 없는 ToWide 사용 (Auth 를 붙이면 URL 이 400자 이상)
// =====================================================================
void CEdgeWnd::NavigateCore(const CString& rawUrl)
{
	AXLOG_SCOPE(m_log);
	if (m_webView == nullptr && !m_bUseIE)
		return;

	// compare the raw url (auth contains a timestamp, so the final url always differs)
	if (IsDupNavigate(rawUrl))
		return;

	CString url(rawUrl);
	url.Trim();

ELOG("in=[%s] fnTarget=%d Enable=%d", 
(LPCTSTR)LogUrl(url), IsFnAuthUrl(url), FnIniInt(m_sRoot, "Enable", 1));

	if (IsFnAuthUrl(url) && FnIniInt(m_sRoot, "Enable", 1) == 1)
	{
		ForceHttps(url);
		FnApplyTestHost(m_sRoot, url);

		// AuthGuide: payload 와 URL 에 동일한 cn 사용 -> URL 에 cn 이 없으면 추가
		const CString cn = FnIniStr(m_sRoot, "Cn", "ibk");
		if (!FnHasParam(url, "cn"))
			url = FnAppendQuery(url, "cn", cn);

		g_fnAuthParam = FnIniStr(m_sRoot, "AuthParam", "auth");

		CString auth;
		const BOOL bAuth = FnMakeAuth(m_sRoot, auth);
ELOG("TestMode=%d cn=[%s] auth=%s len=%d", 
FnIniInt(m_sRoot, "TestMode", 0), (LPCTSTR)cn, bAuth ? "OK" : "FAIL(PublicKey?)", auth.GetLength());
		if (bAuth)
			url = FnAppendQuery(url, g_fnAuthParam, auth);	// Base64URL 이라 URL 인코딩 불필요
	}

ELOG("out=[%s]", (LPCTSTR)LogUrl(url));
	if (NavigateIE(url))	// IE fallback: same auth url, IE navigate
		return;

	const HRESULT hresult = m_webView->Navigate(ToWide(url));
ELOG("Edge Navigate hr=0x%08X", hresult);

	if (hresult == S_OK)
	{
		ResizeEverything();
	}
	else
	{
	}
}

int CEdgeWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	AXLOG_SCOPE(m_log);
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_sMapName = (LPCTSTR)m_pParent->SendMessage(WM_USER, MAKEWPARAM(mapDLL, 1));
	m_baseURL = "http://www.ibks.com/LoadService.jsp";
	m_sRoot.Format("%s", (char*)m_pParent->SendMessage(WM_USER, MAKEWPARAM(variantDLL, homeCC), 0));
	m_sRoot.TrimRight();

	CString sname;
	sname.Format("%s", (char*)m_pParent->SendMessage(WM_USER, MAKEWPARAM(variantDLL, nameCC), 0));

	int readL = 0;
	char readB[1024];
	CString userD;
	userD.Format("%s\\%s\\%s\\%s.ini", m_sRoot, "user", sname, sname);
	readL = GetPrivateProfileString("MODE", "main", "", readB, sizeof(readB), userD);

	if (readL > 0)
	{
		CString sWnd;
		sWnd.Format("%s", readB);
		int ddata = atoi(sWnd);
		HWND hWnd = (HWND)ddata;
		m_pMainFrame = CWnd::FromHandle(hWnd);
	}
	else
	{
		// No main hwnd in user ini: only password lookup (Navigate2 auth) is affected.
		// Same as IB771000: always try to create Edge.
		Output_DebugString("[edge][CEdgeWnd::OnCreate] [MODE] main not found -> m_pMainFrame=NULL, continue");
	}

	GetLocalIP();	//2013.08.12 KSJ IP구하기
	GetMAC();
	m_userID.Format("%s", (char*)m_pParent->SendMessage(WM_USER, MAKEWPARAM(variantDLL, userCC), 0));

m_dwCreateTick = GetTickCount();
ELOG("map=[%s] InitializeWebView start", (LPCTSTR)m_sMapName);

	InitializeWebView();
	return 0;
}

void CEdgeWnd::GetMAC()
{
	char	buff[20]{};
	CString file;
	file.Format("%s\\tab\\AXIS.INI", m_sRoot);
	GetPrivateProfileString("PCDATA", "sPhyMac", "", buff, sizeof(buff), file);
	m_MacAddr.Format("%s", buff);
	m_MacAddr.TrimRight();
	m_MacAddr.MakeLower();
}

void CEdgeWnd::GetLocalIP()
{
	char szHostName[64] = { 0 };

	::gethostname(szHostName, sizeof(szHostName));

	if (lstrcmp(szHostName, "") != 0)
	{
		HOSTENT FAR* lphostent = ::gethostbyname(szHostName);

		for (int ii = 0; lphostent; ii++)
		{
			if (!lphostent->h_addr_list[ii])
				break;

			sprintf(szHostName, "%u.%u.%u.%u",
				0xff & lphostent->h_addr_list[ii][0],
				0xff & lphostent->h_addr_list[ii][1],
				0xff & lphostent->h_addr_list[ii][2],
				0xff & lphostent->h_addr_list[ii][3]);
			m_ipAddr = szHostName;
		}
	}
}

void CEdgeWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (m_pHtml)
	{
		m_pHtml->SetWindowPos(NULL, -2, -2, cx + 2 + m_scrGap, cy + 2 + m_scrGap, SWP_NOZORDER);
		return;
	}
	ResizeEverything();
}

LRESULT CEdgeWnd::OnEdgeFailed(WPARAM wParam, LPARAM lParam)
{
	AXLOG_SCOPE(m_log);
	if (m_bUseIE)
		return 0;
	m_bUseIE = TRUE;

CString slog;
slog.Format("[edge][%s]<%d> why = %d hr=0x%08X -> switch to IE, url = [%s]",__FUNCTION__, __LINE__,  (int)wParam, (UINT)lParam, (LPCTSTR)m_strurl);
Output_DebugString(slog);
ELOG("elapsed=%u ms authUrl=%d", 
GetTickCount() - m_dwCreateTick, !m_strAuthUrl.IsEmpty());

	KillTimer(TM_IB2023);
	KillTimer(TM_FNAUTH);
	CloseWebView();

	std::unique_ptr<CWnd> pRefView = std::make_unique<CWnd>();
	pRefView->Create(NULL, NULL, WS_CHILD | WS_VSCROLL, CRect(0, 0, 50, 50), this, 0);
	CRect crc;
	pRefView->GetClientRect(&crc);
	pRefView.reset();
	m_scrGap = 50 - crc.Width();

	CRect rc;
	GetClientRect(&rc);
	m_pHtml = new CAxBrowser;
	m_pHtml->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(-2, -2, rc.Width() + 2 + m_scrGap, rc.Height() + 2 + m_scrGap), this, 0);
	m_pHtml->SetParentView(m_pParent);
	m_pHtml->m_scrGap = m_scrGap;
	m_pHtml->SetSilent(TRUE);

	// pending Navigate() url (webView never became ready)
	if (!m_strAuthUrl.IsEmpty())
		NavigateCore(m_strAuthUrl);		// FnGuide auth (IB2023Y*)
	else if (!m_strurl.IsEmpty())
		m_pHtml->Navigate2(m_strurl);

	// maps (IB201800, IB980002) wait for this event before calling Navigate2
	m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_Param.key, evOnDblClk)), (LPARAM)m_Param.name.GetString());

	return 0;
}

// Returns true when IE fallback is active; caller must not touch m_webView then.
bool CEdgeWnd::NavigateIE(const CString& url)
{
	if (!m_bUseIE)
		return false;

	if (m_pHtml && !url.IsEmpty())
	{
		CString slog;
		const int q = url.Find('?');
		slog.Format("[edge][%s]<%d> IE navigate url = [%s] len=%d", __FUNCTION__, __LINE__,
			(LPCTSTR)(q >= 0 ? url.Left(q) : url), url.GetLength());
		Output_DebugString(slog);
		m_pHtml->Navigate2(url);
	}
	return true;
}

// Same url again within 500 ms -> skip.
// Map scripts may call Navigate twice per event (ONCHANGE + r0.Checked -> r0 ONCLICK).
bool CEdgeWnd::IsDupNavigate(const CString& url)
{
	AXLOG_SCOPE(m_log);
	const DWORD now = GetTickCount();
	if (url == m_strLastNav && now - m_dwLastNav < 500)
	{
		ELOG("same url within %u ms -> SKIP", now - m_dwLastNav);
		return true;
	}
	m_strLastNav = url;
	m_dwLastNav = now;
	m_seqIssued = m_log.seq;	// this call's url goes to Edge
	return false;
}

void CEdgeWnd::OnTimer(UINT_PTR nIDEvent)
{
	AXLOG_SCOPE(m_log);
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch (nIDEvent)
	{
	case TM_IB2023:
	{
		AXLOG_TAG(m_log, 'T');
		KillTimer(nIDEvent);
		Navigate_strUrl();
	}
	break;
	case TM_FNAUTH:		// [FnGuide Auth]
	{
		AXLOG_TAG(m_log, 'T');
		KillTimer(nIDEvent);
		NavigateAuth_strUrl();
	}
	break;
	}
	CWnd::OnTimer(nIDEvent);
}

void CEdgeWnd::InitializeWebView()
{
	CloseWebView();
	m_dcompDevice = nullptr;

	HRESULT hr2 = DCompositionCreateDevice2(nullptr, IID_PPV_ARGS(&m_dcompDevice));
	
	//if(1)  //강제 실패
	if (!SUCCEEDED(hr2))
	{
		CString slog;
		slog.Format("[edge][CEdgeWnd::InitializeWebView] DCompositionCreateDevice2 failed hr=0x%08X", hr2);
		Output_DebugString(slog);
		PostMessage(WM_EDGE_FAILED, 6, hr2);
		return;
	}

#ifdef USE_WEBVIEW2_WIN10
	m_wincompCompositor = nullptr;
#endif
	LPCWSTR subFolder = nullptr;
	auto options = Microsoft::WRL::Make<CoreWebView2EnvironmentOptions>();
	options->put_AllowSingleSignOnUsingOSPrimaryAccount(FALSE);

	HRESULT hr = CreateCoreWebView2EnvironmentWithOptions(subFolder, nullptr, options.Get(), 
		Microsoft::WRL::Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(this, &CEdgeWnd::OnCreateEnvironmentCompleted).Get());

	if (FAILED(hr))
	{
		CString slog;
		slog.Format("[edge][CEdgeWnd::InitializeWebView] CreateCoreWebView2EnvironmentWithOptions failed hr=0x%08X", hr);
		Output_DebugString(slog);
		PostMessage(WM_EDGE_FAILED, 1, hr);
	}
}

HRESULT CEdgeWnd::OnCreateEnvironmentCompleted(
	HRESULT result,
	ICoreWebView2Environment* environment)
{
	if (FAILED(result) || !environment)
	{
		// 실패 시 아래에서 null 을 역참조하면 크래시가 나므로 여기서 중단 (원인: 런타임 미설치/손상, 데이터 폴더 쓰기 권한 등)
		CString slog;
		slog.Format("	[edge][CEdgeWnd::OnCreateEnvironmentCompleted] failed result=0x%08X env=%p", result, environment);
		Output_DebugString(slog);
		if (GetSafeHwnd())
			PostMessage(WM_EDGE_FAILED, 1, result);
		return S_OK;
	}

	m_webViewEnvironment = environment;

	DPI_AWARENESS_CONTEXT oldContext =
		SetThreadDpiAwarenessContext(
			DPI_AWARENESS_CONTEXT_SYSTEM_AWARE
		);

	HRESULT hrc = m_webViewEnvironment->CreateCoreWebView2Controller(
		this->GetSafeHwnd(),
		Microsoft::WRL::Callback<
		ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
			this,
			&CEdgeWnd::OnCreateCoreWebView2ControllerCompleted
			).Get()
	);

	// restore DPI context first (also on failure path)
	SetThreadDpiAwarenessContext(oldContext);

	if (FAILED(hrc))
	{
		CString slog;
		slog.Format("	[edge][CEdgeWnd::OnCreateEnvironmentCompleted] CreateCoreWebView2Controller failed hr=0x%08X", hrc);
		Output_DebugString(slog);
		PostMessage(WM_EDGE_FAILED, 5, hrc);
		return S_OK;
	}

	m_webViewEnvironment->add_NewBrowserVersionAvailable(
		Microsoft::WRL::Callback<
		ICoreWebView2NewBrowserVersionAvailableEventHandler>(
			[this](ICoreWebView2Environment* sender, IUnknown* args) -> HRESULT
			{
				Output_DebugString("		[edge][CEdgeWnd] NewBrowserVersionAvailable");
				return S_OK;
			}
			).Get(),
				nullptr
				);

	return S_OK;
}

HRESULT CEdgeWnd::DCompositionCreateDevice2(IUnknown* renderingDevice, REFIID riid, void** ppv)
{
	HRESULT hr = E_FAIL;
	static decltype(::DCompositionCreateDevice2)* fnCreateDCompDevice2 = nullptr;
	if (fnCreateDCompDevice2 == nullptr)
	{
		HMODULE hmod = ::LoadLibraryEx("dcomp.dll", nullptr, 0);
		if (hmod != nullptr)
		{
			fnCreateDCompDevice2 = reinterpret_cast<decltype(::DCompositionCreateDevice2)*>(
				::GetProcAddress(hmod, "DCompositionCreateDevice2"));
		}
	}
	if (fnCreateDCompDevice2 != nullptr)
	{
		hr = fnCreateDCompDevice2(renderingDevice, riid, ppv);
	}
	return hr;
}

HRESULT CEdgeWnd::OnCreateCoreWebView2ControllerCompleted(HRESULT result, ICoreWebView2Controller* controller)
{
	if (result == S_OK && controller)
	{
		m_controller = controller;
		wil::com_ptr<ICoreWebView2> coreWebView2;
		HRESULT hrw = m_controller->get_CoreWebView2(&coreWebView2);
		if (FAILED(hrw) || !coreWebView2)
		{
			CString slog;
			slog.Format("	[edge][CEdgeWnd::OnCreateCoreWebView2ControllerCompleted] get_CoreWebView2 failed hr=0x%08X", hrw);
			Output_DebugString(slog);
			PostMessage(WM_EDGE_FAILED, 4, hrw);
			return S_OK;
		}
		coreWebView2.query_to(&m_webView);

		wil::com_ptr<ICoreWebView2> webView = m_webView;
		webView->add_WebMessageReceived(Microsoft::WRL::Callback<ICoreWebView2WebMessageReceivedEventHandler>(
			[this](ICoreWebView2* sender, ICoreWebView2WebMessageReceivedEventArgs* args) -> HRESULT {
			wil::unique_bstr message;
			args->TryGetWebMessageAsString(&message);
			CString strMsg(message.get());
			//AxStd::_Msg("WebMessageReceived: %s", strMsg);

			// TODO: 응답 처리 로직 추가


			return S_OK;
		}).Get(), nullptr);




		m_webView->add_FrameNavigationCompleted(Microsoft::WRL::Callback<ICoreWebView2NavigationCompletedEventHandler>(
			[this](ICoreWebView2* sender, ICoreWebView2NavigationCompletedEventArgs* args) -> HRESULT
		{
			BOOL success = FALSE;
			if (SUCCEEDED(args->get_IsSuccess(&success)) && success)
			{

				// 웹페이지 로드 완료 후 메시지 전송
				/*LPCWSTR msg = L"{ \"type\": \"notify\", \"data\": \"Hello from native!\" }";
				HRESULT hr = m_webView->PostWebMessageAsString(msg);
				if (FAILED(hr))
				{
					TRACE(_T("PostWebMessageAsString 실패! hr=0x%08X\n"), hr);
				}*/
			}
			else
			{
				COREWEBVIEW2_WEB_ERROR_STATUS status;
				args->get_WebErrorStatus(&status);
				ELOG_EV("FrameNavigationCompleted", m_seqNav, "FAIL status=%d", (int)status);
			}
			return S_OK;
		}).Get(),
			nullptr);



		m_webView->add_NavigationStarting(
			Microsoft::WRL::Callback<ICoreWebView2NavigationStartingEventHandler>(
				[this](ICoreWebView2* sender, ICoreWebView2NavigationStartingEventArgs* args) -> HRESULT {
			wil::unique_cotaskmem_string uri;
			args->get_Uri(&uri);

			CString strUrl(uri.get());
			UINT64 navId = 0;
			BOOL redirected = FALSE;
			args->get_NavigationId(&navId);
			args->get_IsRedirected(&redirected);
			if (navId != m_navId)		// new top navigation -> bind it to the last issued request
			{
				m_navId = navId;
				m_seqNav = m_seqIssued;
				m_seqIssued = 0;	// later page-internal navigations show #0
				m_stepNav = 0;
			}
			ELOG_EV("NavigationStarting", m_seqNav, "id=%I64u redirect=%d url=[%s]", navId, redirected, (LPCTSTR)LogUrl(strUrl));

			// 특정 URL 차단 가능
			if (strUrl.Find(_T("blockme.com")) >= 0)
				args->put_Cancel(TRUE);

			return S_OK;
		}).Get(),
			nullptr);

		m_webView->add_FrameNavigationStarting(
			Microsoft::WRL::Callback<ICoreWebView2NavigationStartingEventHandler>(
				[this](ICoreWebView2* sender, ICoreWebView2NavigationStartingEventArgs* args) -> HRESULT {
					wil::unique_cotaskmem_string uri;
					args->get_Uri(&uri);
					CString strUrl(uri.get());	// real wide string -> MBCS conversion is correct here
					ELOG_EV("FrameNavigationStarting", m_seqNav, "url=[%s]", (LPCTSTR)LogUrl(strUrl));
					return S_OK;
				}).Get(), nullptr);

		m_webView->add_NavigationCompleted(
			Microsoft::WRL::Callback<ICoreWebView2NavigationCompletedEventHandler>(
				[this](ICoreWebView2* sender, ICoreWebView2NavigationCompletedEventArgs* args) -> HRESULT {
					BOOL success = FALSE;
					args->get_IsSuccess(&success);
					COREWEBVIEW2_WEB_ERROR_STATUS status = COREWEBVIEW2_WEB_ERROR_STATUS_UNKNOWN;
					if (!success)
						args->get_WebErrorStatus(&status);

					wil::unique_cotaskmem_string uri;
					sender->get_Source(&uri);
					CString strUrl(uri.get());
					UINT64 navId = 0;
					args->get_NavigationId(&navId);
					const int seq = (navId == m_navId) ? m_seqNav : 0;
					ELOG_EV("NavigationCompleted", seq, "id=%I64u success=%d status=%d url=[%s]",
						navId, success, (int)status, (LPCTSTR)LogUrl(strUrl));
					return S_OK;
				}).Get(), nullptr);
		//testcode

		NewComponent<ViewComponent>(
			this, m_dcompDevice.get(),
#ifdef USE_WEBVIEW2_WIN10
			m_wincompCompositor,
#endif
			m_creationModeId == IDM_CREATION_MODE_TARGET_DCOMP);

		ELOG_EV("Ready", 0, "elapsed=%u ms -> evOnDblClk", GetTickCount() - m_dwCreateTick);
		m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_Param.key, evOnDblClk)), (LPARAM)m_Param.name.GetString());
	}
	else
	{
		/*	char	buf[32]{};
			GetPrivateProfileString("cx_webEdge", "browser", _T(""), buf, sizeof(buf), m_sRoot);
			WritePrivateProfileString("cx_webEdge", "browser", "IE", m_sRoot);*/
		CString slog;
		slog.Format("	[edge][CEdgeWnd::OnCreateCoreWebView2ControllerCompleted] failed result=0x%08X controller=%p", result, controller);
		Output_DebugString(slog);
		if (result != E_ABORT && GetSafeHwnd())	// E_ABORT = window closing, not a real failure
			PostMessage(WM_EDGE_FAILED, 3, result);
	}


	return S_OK;
}

void CEdgeWnd::CloseWebView(bool cleanupUserDataFolder)
{
	if (m_controller)
	{
		m_controller->Close();
		m_controller = nullptr;
		m_webView = nullptr;
	}
	m_webViewEnvironment = nullptr;
	if (cleanupUserDataFolder)
	{
		//Clean user data        
	}
}

void CEdgeWnd::ResizeEverything()
{
	RECT availableBounds = { 0 };
	GetClientRect(&availableBounds);

	if (auto view = GetComponent<ViewComponent>())
	{
		view->SetBounds(availableBounds);
		wil::com_ptr<ICoreWebView2Controller> controller = view->getController();
		BOOL bvisiable{};
		controller->get_IsVisible(&bvisiable);
		if (!bvisiable)
			controller->put_IsVisible(TRUE);
	}
}

//void CEdgeWnd::RunAsync(std::function<void()> callback)
//{
//	auto* task = new std::function<void()>(callback);
//	PostMessage(s_runAsyncWindowMessage, reinterpret_cast<WPARAM>(task), 0);
//}

void CEdgeWnd::GoBack()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	AXLOG_SCOPE(m_log);
	ELOG("IE=%d webView=%d", m_pHtml != nullptr, m_webView != nullptr);	// GoBack, GoForward
	if (m_pHtml)
	{
		m_pHtml->GoBack();
		return;
	}
	if (m_webView)
		m_webView->GoBack();
}


void CEdgeWnd::GoForward()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	AXLOG_SCOPE(m_log);
	ELOG("IE=%d webView=%d", m_pHtml != nullptr, m_webView != nullptr);	// GoBack, GoForward
	if (m_pHtml)
	{
		m_pHtml->GoForward();
		return;
	}
	if (m_webView)
		m_webView->GoForward();
}

// Open the url in the PC default browser and notify the map (map closes itself on evOnClick).
void CEdgeWnd::BrowserPopup(BSTR sUrl)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	AXLOG_SCOPE(m_log);
	
	CString strUrl;
	strUrl.Format("%s", sUrl);
	strUrl.Trim();
	ELOG("url=[%s] -> ShellExecute + evOnClick", (LPCTSTR)LogUrl(strUrl));
	if (strUrl.IsEmpty())
		return;
	
	ShellExecute(NULL, _T("open"), strUrl, NULL, NULL, SW_SHOWNORMAL);
	m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_Param.key, evOnClick)), (LPARAM)m_Param.name.GetString());
}

#define df_test1
LRESULT CEdgeWnd::OnMessage(WPARAM wParam, LPARAM lParam)
{
	AXLOG_SCOPE(m_log);
	switch (LOBYTE(LOWORD(wParam)))
	{
	case DLL_OUBx:
	{
		AXLOG_TAG(m_log, 'R');
		struct _extTHx* exth = (struct _extTHx*)lParam;
		struct _web_mod* outweb = (_web_mod*)exth->data;

		m_type = CString(outweb->type, sizeof(outweb->type));
		m_url = CString(outweb->url, sizeof(outweb->url));
		m_strUrl = m_url;
		m_sUrl = m_url;

		m_description = "";
		m_url.TrimLeft(); m_url.TrimRight();
		m_url.Remove(0);
ELOG("PMHOWURL resp type=[%s] url=[%s]", (LPCTSTR)m_type, (LPCTSTR)LogUrl(m_url));

		m_bCertLogin = FALSE;		// reset per response (GetAuthParam sets it again)
		m_sCert.Empty();

		// Always BROWSER style. BrowserMode / ignoreWMAP are no longer read
		// (same result as BrowserMode=1, and works even if ONLYBROWSER.INI is missing).
		// MAP etc: relative path -> LoadService + auth (GetURL). BROWSER: url as is.
		if (m_type.CompareNoCase("BROWSER") != 0)
		{
			ELOG("type=[%s] -> BROWSER (LoadService)", (LPCTSTR)m_type);
			m_type = "BROWSER";
			m_url = GetURL();
		}
		// ---- 최종 URL 조립 ----
		m_finalurl = MakeFinalUrl(m_url);
ELOG("final=[%s] certLogin=%d", (LPCTSTR)LogUrl(m_finalurl), m_bCertLogin);

		// ---- WebView2 인터페이스 확인 ----
		if (!m_webView && !m_bUseIE)
		{
ELOG("webView not ready -> response DROPPED");
			break;
		}

		wil::com_ptr<ICoreWebView2_2> webView2;
		if (!m_bUseIE)
		{
			webView2 = m_webView.query<ICoreWebView2_2>();
			if (!webView2)
			{
				break;
			}
		}

		// ============ 공동인증 로그인 (POST) ============
		if (m_bCertLogin)
		{
			ForceHttps(m_baseURL);         // 'httpss' 방지

			const BOOL bCloude = CheckCloude();
			const char* certType = bCloude ? "cloud" : "";

			CString targetUrl = m_sUrl;
			if (m_sMapName == "IB831300")  // 온라인계좌개설
			{
				const int ifind = targetUrl.Find("&auth");
				if (ifind > 0)
					targetUrl = targetUrl.Left(ifind);
			}

			CString sParam;
			sParam.Format("url=%s&cflag=1&certType=%s&auth=%s",
				targetUrl, certType, (LPCSTR)m_sCert);   // 원본과 동일: url 값은 인코딩/https 변환 없이 그대로

			CString sFsd;
			if (m_sMapName != "IB831300")
			{
				sFsd = GetFSDValue();
				sParam += sFsd;
			}
ELOG("CERT POST map=[%s] certType=[%s] fds len=%d body len=%d", 
(LPCTSTR)m_sMapName, certType, sFsd.GetLength(), sParam.GetLength());

			if (m_bUseIE)
			{
				if (m_pHtml)
				{
					CString slog;
					slog.Format("[edge][%s]<%d> IE POST url = [%s] body len=%d", __FUNCTION__, __LINE__,
						(LPCTSTR)m_baseURL, sParam.GetLength());
					Output_DebugString(slog);
					m_pHtml->Navigate2(m_baseURL, 0, NULL,
						"Content-Type: application/x-www-form-urlencoded\r\n",
						(LPVOID)(LPCSTR)sParam, (DWORD)sParam.GetLength());
				}
				break;
			}

			// ---- POST 본문 스트림 ----
			CStringA ansiBody(sParam);
			ULONG bodySize = (ULONG)ansiBody.GetLength();

			CComPtr<IStream> postStream;
			if (bodySize > 0)
			{
				HGLOBAL hGlobal = GlobalAlloc(GMEM_MOVEABLE, bodySize);
				if (!hGlobal)
				{
					break;
				}

				void* pData = GlobalLock(hGlobal);
				if (!pData)
				{
					GlobalFree(hGlobal);
					break;
				}
				memcpy(pData, (LPCSTR)ansiBody, bodySize);
				GlobalUnlock(hGlobal);

				HRESULT hr = CreateStreamOnHGlobal(hGlobal, TRUE, &postStream);
				if (FAILED(hr))
				{
					GlobalFree(hGlobal);
					break;
				}
			}

			// ---- POST 요청 생성 및 이동 ----
			wil::com_ptr<ICoreWebView2Environment2> env2 =
				m_webViewEnvironment.query<ICoreWebView2Environment2>();
			if (!env2)
			{
				break;
			}

			CStringW wBaseUrl = ToWide(m_baseURL);
			wil::com_ptr<ICoreWebView2WebResourceRequest> request;
			HRESULT hr = env2->CreateWebResourceRequest(
				wBaseUrl,
				L"POST",
				postStream.p,   // bodySize==0 이면 nullptr
				L"Content-Type: application/x-www-form-urlencoded\r\n",
				&request);

			if (FAILED(hr) || !request)
			{
				break;
			}
			m_seqIssued = m_log.seq;
			hr = webView2->NavigateWithWebResourceRequest(request.get());
ELOG("Edge POST hr=0x%08X", hr);
		}
		// ============ 공동인증 아닐 때 (GET) ============
		else
		{
			NavigateFinalGet();
		}
	}
	break;
	}
	return 0;
}

CString CEdgeWnd::MakeFinalUrl(CString url)
{
	AXLOG_SCOPE(m_log);
ELOG("in=[%s] authval=[%d]", 
(LPCTSTR)LogUrl(url), url.Find("${authval}") != -1);
	if (url.Find("${authval}") != -1)          // 기존 '> 0' -> '!= -1'
	{
		CString auth = GetAuthParam();
		url.Replace("${authval}", (LPCSTR)auth);
	}

	if (url.Find("ibks.com") != -1)   // 우리쪽 url만 변경
	{
		if (url.Find("?") == -1)
			url += "?";

		url += SetNoParam();          // 방화벽,키보드,aos 해제
	}

	if (url.Find("ibks.com") > -1)
		url.Replace("http://", "https://");   // 원본 동작 복원: 문자열 '전체' 치환 (url= 파라미터 내부 포함)

ELOG("out=[%s]", (LPCTSTR)LogUrl(url));
	return url;
}

void CEdgeWnd::NavigateFinalGet()
{
	AXLOG_SCOPE(m_log);
	if (!m_webView && !m_bUseIE)
		return;

	m_finalurl += GetFSDValue();
ELOG("url=[%s] IE=%d", (LPCTSTR)LogUrl(m_finalurl), m_bUseIE);
	if (NavigateIE(m_finalurl))
		return;

	m_seqIssued = m_log.seq;
const HRESULT hr = m_webView->Navigate(ToWide(m_finalurl));
ELOG("Edge GET hr=0x%08X", hr);
}

void CEdgeWnd::NavigateDirect(const CString& sUrl)
{
	AXLOG_SCOPE(m_log);
	m_bNavigate2 = false;

	CString url(sUrl);
	url.Trim();
	url.Remove(0);
ELOG("url=[%s]", (LPCTSTR)LogUrl(url));
	if (url.IsEmpty())
		return;

	m_type = "BROWSER";
	m_url = url;
	m_strUrl = url;
	m_sUrl = url;
	m_description = "";

	m_finalurl = MakeFinalUrl(m_url);

	NavigateFinalGet();

	if (m_webView)
		ResizeEverything();
}

CString CEdgeWnd::SetNoParam()
{
	CString strReturn;
	strReturn.Format("&keyB_YN=Y&nPro_YN=N&aos_YN=N");

	//2017.01.02 KSJ 직원용이고 8712이면 ID를 넣어준다.
	//if (!m_menu.Compare("IB871200") && IsNumber(m_userID))
	//{
	//	strReturn += "&id=" + m_userID;
	//}

	return strReturn;
}

CString CEdgeWnd::GetURL()
{
	AXLOG_SCOPE(m_log);
	//예외처리 (LoadService.jsp 안타도록 하려면 주석을 해제하세요.
	CString temp(m_url);
	temp.MakeUpper();

	// dhttp 로 시작하면 바로 띄워라!
	if (temp.GetLength() > 5)
	{
		if (temp.Mid(0, 5) == "DHTTP")
		{
ELOG("DHTTP -> direct");
			return m_url.Mid(1);
		}
	}

	CString url(m_baseURL);
	url += "?";
	url += "url=";
	url += m_url;
	url += "&auth=";
	url += GetAuthParam();

	return url;
}

CString CEdgeWnd::GetAuthParam()
{
	AXLOG_SCOPE(m_log);
	CString auth = "ip=";

	SYSTEMTIME st, st1;
	CString strTime, strTime1;

	TRY
	{
		GetLocalTime(&st);
		strTime.Format("%04d%02d%02d%02d%02d%02d", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);

		//2013.08.08 KSJ 외국에서 로그인했을 경우 우리나라와 시간체계가 다르다.
		//그래서 GMT 시간에서 +9를 해준다.
		GetSystemTime(&st1);

		CTime time(st1);
		const	CTimeSpan span(0,9,0,0);
		time = time + span;

		strTime1.Format("%04d%02d%02d%02d%02d%02d", time.GetYear(), time.GetMonth(), time.GetDay(), time.GetHour(), time.GetMinute(), time.GetSecond());

		auth += URLEncode(m_ipAddr);
		auth += "&mac=" + URLEncode(m_MacAddr);
		auth += "&dt=" + URLEncode(strTime1);
		auth += "&id=" + URLEncode(m_userID);

		CString sPswd = GetUserPassword();
		CString sCertPw = GetCertPassword();

		// 기존 조건: 비밀번호가 비어있거나 CERTLOGIN 이면 공동인증
		BOOL bUseCert = (sPswd == "" || sPswd.Find("CERTLOGIN") > -1);

		// [실험 기능 - 기본 OFF] 인증서 비밀번호(certpw)가 존재하는데도 pw 모드로 분기되는 경우를 공동인증 경로로 보정.
		//        ONLYBROWSER.INI [MODE] PreferCertPw=1 로 두어야 동작 (기본 0 = 원본과 동일).
		//        ※ ID/PW 로그인 사용자도 certPwLen>0 일 수 있어, 로그로 확인 전에는 켜지 않는다.
		CString tvIni;
		tvIni.Format("%s\\tab\\%s", m_sRoot, "ONLYBROWSER.INI");
		const int nPreferCert = ProfileInt("MODE", "PreferCertPw", 0, tvIni).value;
		if (!bUseCert && nPreferCert == 1 && !sCertPw.IsEmpty())
			bUseCert = TRUE;

ELOG("id=[%s] ip=[%s] mac=[%s] pwLen=%d certPwLen=%d PreferCertPw=%d mainFrame=%d -> %s",
(LPCTSTR)m_userID, (LPCTSTR)m_ipAddr, (LPCTSTR)m_MacAddr,
sPswd.GetLength(), sCertPw.GetLength(), nPreferCert, m_pMainFrame != nullptr, bUseCert ? "CERT" : "PW");
		if (bUseCert)
		{
			m_bCertLogin = TRUE;
			auth += "&certpw=" + URLEncode(sCertPw);
			m_sCert = URLEncode(HTSEncode(auth, "ibkis"));
		}
		else
		{
			auth += "&pw=" + URLEncode(sPswd);
		}

		// 	auth += "&certpw=" + URLEncode(m_certpw);

		auth = URLEncode(HTSEncode(auth, "ibkis"));


	}
		CATCH(CMemoryException, e)
	{

	}
	END_CATCH

		return auth;
}

CString CEdgeWnd::URLEncode(const char* lpszURL)
{
	CString dest("");

	struct Encode
	{
	private:
		BOOL isexcept(char ch)
		{
			const char excepts[] = {
				'_', '.', 0x00
			};

			for (int i = 0; excepts[i]; i++)
				if (ch == excepts[i])
					return TRUE;
			return FALSE;
		}
	public:
		CString value;

		Encode(char ch)
		{
			// char 가 부호있는 형이라 0x80 이상 바이트는 음수 -> "%FFFFFFxx" 로 잘못 인코딩됐음. unsigned 로 처리.
			const unsigned char uc = (unsigned char)ch;
			if ((uc >= 'A' && uc <= 'Z') || (uc >= 'a' && uc <= 'z') || (uc >= '0' && uc <= '9') || isexcept(ch))
				value = ch;
			else
				value.Format("%%%02X", uc);
		}
	};

	for (int i = 0; i < (int)strlen(lpszURL); i++)
	{
		dest += Encode(lpszURL[i]).value;
	}


	return dest;
}

CString CEdgeWnd::GetUserPassword()
{
	//현재는 운용과 개발 두가지 모드만 존재하므로 해당 메인혹은 단위화면의 캡션으로 개발용인지 판단하도록 처리함
	//차후 모드가 어려가지로 분기되면 해당 로직도 변경 되어야함
	CWinApp* app = AfxGetApp();
	CString title;
	CString file;
	CString user;
	if (m_pMainFrame)
		m_pMainFrame->GetWindowText(title);

	if (m_pMainFrame)
	{
		LRESULT r1 = m_pMainFrame->SendMessage(WM_USER, MMSG_GETPASSWORD);
		CString s1((LPCTSTR)r1);
		return s1;
	}

	return "";
}

CString CEdgeWnd::GetCertPassword()
{
	CWinApp* app = AfxGetApp();
	CString title;
	if (m_pMainFrame)
		m_pMainFrame->GetWindowText(title);

	if (m_pMainFrame)
	{
		LRESULT r1 = m_pMainFrame->SendMessage(WM_USER, MMSG_GETCERTPASSWORD);
		CString s1((LPCTSTR)r1);
		return s1;
	}
	else
		return "";
}

CString CEdgeWnd::HTSEncode(const char* lpszSource, const char* key)
{
	const	int	lenKey = strlen(key);
	const	int	lenSource = strlen(lpszSource);

	if (lenSource == 0 || lenKey == 0)
		return "";

	std::unique_ptr<char[]> buffer = std::make_unique<char[]>(lenSource + 1);

	for (int i = 0; i < lenSource; i++)
	{
		buffer[i] = (lpszSource[i] ^ (0x0f & key[i % lenKey])) - 1;
	}
	buffer[lenSource] = 0x00;

	CString result = CString(buffer.get());

	/** Decoding test

	for (i = 0; i < lenSource; i++)
	{
		buffer[i] = (result[i] + 1) ^ (0x0f & key[i % lenKey]);
	}
	**/

	buffer.reset();
	return result;
}

void CEdgeWnd::GetInformation()
{
	AXLOG_SCOPE(m_log);
	const char* iniName = "WebInfo.ini";

	CString path;
	path.Format("%s\\tab\\%s", m_sRoot, iniName);

	m_width = ProfileInt(m_menu, "Width", 0, path).value;
	if (!m_width)
		m_width = ProfileInt("Common", "DefaultWidth", 0, path).value;

	m_height = ProfileInt(m_menu, "Height", 0, path).value;
	if (!m_height)
		m_height = ProfileInt("Common", "DefaultHeight", 0, path).value;

	m_type = ProfileStr(m_menu, "Type", "", path).value;
	m_description = ProfileStr(m_menu, "Description", "", path).value;
ELOG("menu=[%s] w=%d h=%d type=[%s] desc=[%s]", 
(LPCTSTR)m_menu, m_width, m_height, (LPCTSTR)m_type, (LPCTSTR)m_description);
}

void CEdgeWnd::SearchURL()
{
	AXLOG_SCOPE(m_log);
	m_bNavigate2 = false;

	if (m_menu.IsEmpty())
	{
		return;
	}
	if (m_sRoot.IsEmpty())
	{
		return;
	}

	GetInformation();
	//m_pWizard->SetWindowPos(NULL, 0, 0, m_width, m_height, SWP_NOMOVE | SWP_NOZORDER);  //!!!!
	MoveWindow(CRect(0, 0, m_width, m_height), TRUE);
	//ResizeToFitWindow();
	struct	_web_mid Mid;
	FillMemory(&Mid, sz_WEBMID, ' ');

	CopyMemory(Mid.gubn, "Q", 1);
	CopyMemory(Mid.scno, m_menu, m_menu.GetLength());
	CString strData((char*)&Mid, sz_WEBMID);
	const LRESULT lr = SendTR(_T("PMHOWURL"), NULL, strData, (BYTE)1);
	ELOG("SendTR PMHOWURL menu=[%s] ret=%d", (LPCTSTR)m_menu, (int)lr);
}

void CEdgeWnd::ResizeToFitWindow()
{
	CWnd* pParent = GetParent();
	if (pParent == NULL)
		return;

	CRect rc;
	pParent->GetClientRect(rc);

	MoveWindow(rc, TRUE);

	CRect src;
	this->GetClientRect(src);
	rc.bottom = rc.bottom - (src.Height() - rc.Height());

	//2013.10.31 KSJ 위,왼쪽에 border가 보여서 사이즈 조절해줌.
	src.top -= 2;
	src.left -= 2;
	src.bottom += 2;
	src.right += 2;

	//if (m_webView)   //!!!!!!????? 사이즈 조절 필요
	//	m_webView->MoveWindow(src, TRUE);
}

LRESULT CEdgeWnd::SendTR(CString strName, BYTE type, CString strData, BYTE key)
{
	char	buff[256]{};
	struct _userTH udat {};
	int	idx = m_Param.name.GetLength();

	// control name
	CopyMemory(buff, m_Param.name, idx);
	buff[idx++] = '\t';

	// userTH
	CopyMemory(udat.trc, strName, strName.GetLength());
	udat.stat = type;
	udat.key = m_Param.key;
	CopyMemory(&buff[idx], &udat, L_userTH);
	idx += L_userTH;

	// data	
	CopyMemory(&buff[idx], strData, strData.GetLength());

	return m_pParent->SendMessage(WM_USER, MAKEWPARAM(invokeTRx, strData.GetLength()), (LPARAM)buff);
}

BOOL CEdgeWnd::CheckCloude()
{
	HKEY hParentKey = NULL;
	CString stmp;
	LPCTSTR pszParentPath = _T("");

	// 1. 경로 결정 (Software\\ 접두사 확인 필수)
	if (IsRegistryKeyExist(HKEY_CURRENT_USER, _T("Software\\IBK")))
		pszParentPath = _T("Software\\IBK");
	else if (IsRegistryKeyExist(HKEY_CURRENT_USER, _T("Software\\IBK투자증권MAC")))
		pszParentPath = _T("Software\\IBK투자증권MAC");
	else if (IsRegistryKeyExist(HKEY_CURRENT_USER, _T("Software\\IBK투자증권MAC_STAFF")))
		pszParentPath = _T("Software\\IBK투자증권MAC_STAFF");
	else if (IsRegistryKeyExist(HKEY_CURRENT_USER, _T("Software\\IBK_STAFF")))
		pszParentPath = _T("Software\\IBK_STAFF");
	else
		pszParentPath = _T("Software\\IBK투자증권MAC");

	// 핵심: 부모 키를 실제로 열어야 합니다.
	if (RegOpenKeyEx(HKEY_CURRENT_USER, pszParentPath, 0, KEY_READ, &hParentKey) != ERROR_SUCCESS)
	{
		return FALSE;
	}

	TCHAR szSubKeyName[MAX_PATH];
	DWORD dwNameSize;
	BOOL bFoundValue = FALSE;
	// 1. 부모 키 오픈 및 실패 처리 (반드시 체크)
	LSTATUS lStatus = RegOpenKeyEx(HKEY_CURRENT_USER, pszParentPath, 0, KEY_READ, &hParentKey);
	if (lStatus != ERROR_SUCCESS)
		return FALSE;

	for (DWORD i = 0; ; i++)
	{
		DWORD dwNameSize = MAX_PATH;
		if (RegEnumKeyEx(hParentKey, i, szSubKeyName, &dwNameSize, NULL, NULL, NULL, NULL) != ERROR_SUCCESS)
			break;

		CString strFullKey;
		strFullKey.Format(_T("%s\\%s\\Workstation"), pszParentPath, szSubKeyName);

		HKEY hSubKey = NULL;
		if (RegOpenKeyEx(HKEY_CURRENT_USER, strFullKey, 0, KEY_READ, &hSubKey) == ERROR_SUCCESS)
		{
			DWORD dwType = 0;
			DWORD dwValue = 0;
			DWORD dwSize = sizeof(DWORD);

			// 2. 타입 체크 강화 (REG_DWORD인지 확인)
			lStatus = RegQueryValueEx(hSubKey, _T("CLOUDELOGIN"), NULL, &dwType, (LPBYTE)&dwValue, &dwSize);

			if (lStatus == ERROR_SUCCESS && dwType == REG_DWORD)
			{
				if (dwValue == 1) bFoundValue = TRUE;
			}
			// 3. 만약 문자열(REG_SZ)인 경우도 대응해야 한다면 별도 블록으로 처리

			RegCloseKey(hSubKey); // 사용 후 즉시 해제
		}

		if (bFoundValue) break;
	}

	// 4. 최종 자원 해제 보장
	if (hParentKey)
	{
		RegCloseKey(hParentKey);
		hParentKey = NULL;
	}

	return bFoundValue;
}

CString CEdgeWnd::GetFSDValue()
{
	AXLOG_SCOPE(m_log);
	if (m_description.Find("NOFDS") >= 0)
	{
ELOG("NOFDS -> skip");
		return "";
	}

	//URLEncode
	CString sFDS{}, sRes{};
	CString filename{}, sPath{}, stmp{};
	filename.Format("%s", m_sRoot);
	filename.Format("%s\\%s\\%s", m_sRoot, "tab", "AXISENC.INI");
	CFileFind   finder;

	int readL = 0;
	char readB[8]{};
	readL = GetPrivateProfileString("FDS", "weblink", "0", readB, sizeof(readB), filename);
	stmp.Format("%s", readB);
	stmp.TrimRight();
ELOG("AXISENC [FDS] weblink=[%s]", (LPCTSTR)stmp);
	if (stmp == "1")
	{
		int	nRet = 0;
		sPath.Format("%s\\dev\\I3GManager.dll", m_sRoot);

		HMODULE	hInfoDll = LoadLibrary(sPath);
		if (hInfoDll == nullptr)
		{
			ELOG("LoadLibrary I3GManager.dll FAIL err=%u", GetLastError());
			return sRes;
		}

		int nThreadTimeOut = 20;	// thread timeout
		char szWData[2048] = { 0, };
		typedef bool (*NPGetHtsWData_Func) (__in int nThreadTimeOut, __out char* szWData);
		// 데이터 수집
		if (hInfoDll) {
			FARPROC pF = GetProcAddress(hInfoDll, "NPGetHtsWData");
			if (pF)
			{

				std::unique_ptr<char[]> desB = std::make_unique<char[]>(2048);

				memset(desB.get(), ' ', 2048);
				NPGetHtsWData_Func npFunc = (NPGetHtsWData_Func)pF;

				bool bResult = npFunc(nThreadTimeOut, szWData);
				if (bResult) {
					CString sval;
					sval.Format("%s", szWData);
					sval.TrimRight();
					nRet = sval.GetLength();

					if (0)
					{
						int ilen{};
						if (nRet < 1024)
						{
							ilen = 1024;
						}
						else
							ilen = nRet;

						FillMemory(desB.get(), ilen, ' ');
						desB[ilen] = 0x00;
						CopyMemory(desB.get(), szWData, nRet);
						nRet = ilen;
					}
					else
					{
						FillMemory(desB.get(), nRet, ' ');
						desB[nRet] = 0x00;
						CopyMemory(desB.get(), szWData, nRet);
					}

					sFDS.Format("%s", desB.get());


					sFDS = URLEncode(sFDS);  //
					sFDS = "&FDS=" + sFDS;
					sRes += sFDS;

					if (hInfoDll)
					{
						FreeLibrary(hInfoDll);
						hInfoDll = NULL;
					}
				}
			}
		}
	}
	ELOG("FDS len=%d", sRes.GetLength());
	return sRes;
}

void CEdgeWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rc;
	GetClientRect(rc);
	dc.FillSolidRect(rc, RGB(255, 255, 255));
}

BOOL CEdgeWnd::IsRegistryKeyExist(HKEY hRootKey, LPCTSTR pszPath)
{
	HKEY hKey = NULL;

	LONG IResult = RegOpenKeyEx(hRootKey, pszPath, 0, KEY_READ, &hKey);

	if (IResult == ERROR_SUCCESS)
	{
		RegCloseKey(hKey);
		return TRUE;
	}

	return FALSE;
}

void CEdgeWnd::Seturl2(BSTR sUrl)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	AXLOG_SCOPE(m_log);
ELOG("-> Navigate");	// Seturl2
	Navigate(sUrl);
}