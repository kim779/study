// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__C4F152DE_E9BE_45DF_956A_37575EEC1600__INCLUDED_)
#define AFX_STDAFX_H__C4F152DE_E9BE_45DF_956A_37575EEC1600__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxole.h>         // MFC OLE classes
#include <afxodlgs.h>       // MFC OLE dialog classes
#include <afxdisp.h>        // MFC Automation classes
#endif // _AFX_NO_OLE_SUPPORT


#ifndef _AFX_NO_DB_SUPPORT
#include <afxdb.h>			// MFC ODBC database classes
#endif // _AFX_NO_DB_SUPPORT

#ifndef _AFX_NO_DAO_SUPPORT
#include <afxdao.h>			// MFC DAO database classes
#endif // _AFX_NO_DAO_SUPPORT

#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT
#include <wil/com.h>
#include <wrl.h>
#include "WebView2EnvironmentOptions.h"
#include "WebView2.h"


#include "../../H/axisfire.h"
#include <AxStd.hpp>

class CParam
{
public:
	int		key = 0;			// screen key
	CString		name;			// control symbol name
	CRect		rect;			// control rect
	CString		fonts;			// font name
	int		point = 0;		// font point
	int		style = 0;		// font style
	DWORD		tRGB = 0;			// text color index
	DWORD		pRGB = 0;			// paint color index
	CString		options;		// properties
};

static void Output_DebugString(LPCTSTR fmt, ...)
{
	CString str;
	va_list args;
	va_start(args, fmt);
	str.FormatV(fmt, args);
	va_end(args);
	OutputDebugString(str);
}

// Debug-log form of a url: path + param names, values masked as '*'.
// Values shown as-is: cmp_cd, menuType, cn (not sensitive, needed to compare urls).
// url= : shows the inner path only, its own query (encoded '?' = %3F, may hold FDS/auth) is masked.
static CString LogUrl(const CString& url)
{
	const int q = url.Find('?');
	if (q < 0)
		return url;

	CString out = url.Left(q) + "?";
	const CString query = url.Mid(q + 1);
	int pos = 0;
	CString tok = query.Tokenize("&", pos);
	while (!tok.IsEmpty())
	{
		const int eq = tok.Find('=');
		const CString key = (eq >= 0) ? tok.Left(eq) : tok;
		if (key.CompareNoCase("url") == 0)
		{
			CString val = tok;
			int p = val.Find("%3F");
			if (p < 0)
				p = val.Find("%3f");
			if (p >= 0)
				val = val.Left(p) + "%3F*";
			out += val + "&";
		}
		else if (key.CompareNoCase("cmp_cd") == 0 || key.CompareNoCase("menuType") == 0 ||
			key.CompareNoCase("cn") == 0)
			out += tok + "&";
		else
			out += key + "=*&";
		tok = query.Tokenize("&", pos);
	}
	out.TrimRight('&');
	out.AppendFormat(" (len=%d)", url.GetLength());
	return out;
}
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__C4F152DE_E9BE_45DF_956A_37575EEC1600__INCLUDED_)
