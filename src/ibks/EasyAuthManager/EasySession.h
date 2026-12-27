
// EasySession.h - simple-auth (QR) login result kept for the whole HTS session.
// The RSA key pair made at 0801 stays in m_aton until Clear(), so the matching
// private key can sign later (abbreviated signature, ATPASS_GetSignHash).
// The DLL must stay loaded (no FreeLibrary) while the session is in use.
#pragma once
#include <afxmt.h>
#include "ATON.h"

class CEasySession
{
public:
	static CEasySession& Get();

	// 0801: make a new key pair (old session is dropped), write public key HEX to pubHex
	// return: public key size in bytes (HEX length = x2), <= 0 on error
	int		NewKey(char* pubHex, int cap);

	// 0807 success: remember login result
	void	SetLogin(LPCTSTR custNo, LPCTSTR srvPubKey, LPCTSTR trdNo, LPCTSTR easyNo, LPCTSTR authNo);

	// cancel / failure / logout / HTS exit: drop key and data
	void	Clear();

	bool	IsReady();
	// abbreviated signature of plain (NUL terminated text), HEX into outHex
	// return: HEX length, -1 not ready, -2 buffer too small, -3 sign failed
	int		Sign(const char* plain, char* outHex, int cap);
	int		GetCustNo(char* out, int cap);

private:
	CEasySession() {}
	~CEasySession() { Clear(); }
	CEasySession(const CEasySession&) = delete;
	CEasySession& operator=(const CEasySession&) = delete;

	CCriticalSection m_lock;
	CATON* m_aton = nullptr;		// holds ATPASS ctx (private key)
	bool	m_ready = false;		// true only after 0807 success
	CString	m_custNo, m_srvPubKey, m_trdNo, m_easyNo, m_authNo;
};
