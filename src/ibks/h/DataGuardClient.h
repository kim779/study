// DataGuardClient.h - header-only wrapper of DataGuard.dll for the platform (axWizard).
//
// CDataGuard m_dg;            // member
// m_dg.Load();                // once at startup (DataGuard.dll next to the exe)
// m_dg.Add(DG_ACCOUNT, acc);  // session data the logged-in user owns
// if (m_dg.Check(svcd, body, len) == DG_BLOCK) ...   // before encryption
//
// Fail-open: when the DLL is missing every call is a no-op and Check() returns DG_PASS,
// so call sites need no "if (loaded)" guard. Needs MFC (CString).
#pragma once
#include <stddef.h>
#include "DataGuardApi.h"

//true if the loaded DLL's table contains this function (DG_API is append-only)
#define DG_HAS(fn)	(m_api && m_api->size >= (int)(offsetof(DG_API, fn) + sizeof(m_api->fn)) && m_api->fn)

class CDataGuard
{
public:
	CDataGuard() {}
	~CDataGuard() { Unload(); }

	// path: full DLL path, NULL = DataGuard.dll in the exe folder. true = loaded
	bool Load(LPCTSTR path = NULL)
	{
		Unload();
		m_path = path ? CString(path) : ExeFolder() + _T("\\DataGuard.dll");
		m_hDll = ::LoadLibrary(m_path);
		m_err = m_hDll ? 0 : ::GetLastError();
		DG_GETAPI getApi = m_hDll ? (DG_GETAPI)::GetProcAddress(m_hDll, DG_GETAPI_NAME) : NULL;
		m_api = getApi ? getApi(1) : NULL;	// base table; newer functions are checked by DG_HAS
		if (!m_api && m_hDll)
		{
			::FreeLibrary(m_hDll);
			m_hDll = NULL;
		}

		CString msg;
		if (m_api)
			msg.Format(_T("[DG] load OK path=%s ver=%d"), (LPCTSTR)m_path, m_api->version);
		else
			msg.Format(_T("[DG] load FAILED path=%s err=%lu -> fail-open"), (LPCTSTR)m_path, m_err);
		::OutputDebugString(msg);
		return m_api != NULL;
	}

	void  Unload()
	{
		m_api = NULL;
		if (m_hDll)
			::FreeLibrary(m_hDll);
		m_hDll = NULL;
	}

	bool	IsLoaded() const { return m_api != NULL; }
	int	Version() const { return m_api ? m_api->version : 0; }
	LPCTSTR	Path() const { return m_path; }
	DWORD	LoadError() const { return m_err; }

	// ---- session data: values owned by the logged-in user ----
	void Clear() { if (m_api) m_api->SessionClear(); }
	void ClearKind(int kind) { if (DG_HAS(SessionClearKind)) m_api->SessionClearKind(kind); }
	void SetUserType(int type) { if (DG_HAS(SetUserType)) m_api->SetUserType(type); }

	void Add(int kind, LPCTSTR value)
	{
		CString v(value);
		v.Trim();
		if (m_api && !v.IsEmpty())
			m_api->SessionAdd(kind, v);
	}

	void Remove(int kind, LPCTSTR value)
	{
		CString v(value);
		v.Trim();
		if (m_api && !v.IsEmpty())
			m_api->SessionRemove(kind, v);
	}

	// fixed-size field, NUL or space padded (ex: _signR.sign)
	void AddField(int kind, const char* p, int n) { Add(kind, Field(p, n)); }

	// index-th tab separated item of a fixed-size field (ex: _signR.infox)
	void AddTab(int kind, const char* p, int n, int index)
	{
		CString item;
		AfxExtractSubString(item, Field(p, n), index, '\t');
		Add(kind, item);
	}

	// ---- check: plaintext body including ledger, before encryption ----
	// svc: 8 bytes ledger svcd. returns DG_PASS / DG_LOG / DG_BLOCK
	int Check(const char* svc, const char* data, int len, int dir = DG_SEND)
	{
		return m_api ? m_api->Check(svc, data, len, dir) : DG_PASS;
	}

#define DG_SVCD_OFF	12		// ledger svcd offset (ledger.h not needed)
	// send data (ledger 384B + input data) before encryption.
	// svcd is read from the ledger header; checked fields are decided by DLL rules.
	int CheckSend(const char* data, int len)
	{
		if (!data || len < DG_SVCD_OFF + 8)
			return DG_PASS;
		return Check(data + DG_SVCD_OFF, data, len, DG_SEND);
	}
private:
	static CString Field(const char* p, int n)
	{
		CString s(p, n);
		int z = s.Find('\0');
		return (z != -1) ? s.Left(z) : s;
	}

	static CString ExeFolder()
	{
		TCHAR exe[MAX_PATH]{};
		::GetModuleFileName(NULL, exe, MAX_PATH);
		CString dir(exe);
		int pos = dir.ReverseFind('\\');
		return (pos != -1) ? dir.Left(pos) : dir;
	}

	CDataGuard(const CDataGuard&);			// no copy (owns the DLL handle)
	CDataGuard& operator=(const CDataGuard&);

	HMODULE		m_hDll = NULL;
	const DG_API* m_api = NULL;
	CString		m_path;
	DWORD		m_err = 0;
};