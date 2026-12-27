// EasySession.cpp - see EasySession.h
#include "stdafx.h"
#include "EasySession.h"

#define SLOG(...)	do { CString _s; _s.Format(__VA_ARGS__); OutputDebugString("[QRCODE][SESSION] " + _s); } while (0)

CEasySession& CEasySession::Get()
{
	static CEasySession s;		// one per process, lives while the DLL is loaded
	return s;
}

int CEasySession::NewKey(char* pubHex, int cap)
{
	CSingleLock lock(&m_lock, TRUE);

	// new 0801 = new login attempt -> drop old key and result
	m_ready = false;
	m_custNo.Empty(); m_srvPubKey.Empty(); m_trdNo.Empty(); m_easyNo.Empty(); m_authNo.Empty();
	delete m_aton;				// ~CATON -> ATPASS_CleanUp
	m_aton = new CATON;

	m_aton->ATON_Init();

	char hex[4096] = { 0, };			// RSA 2048 public key ASN.1 = 270 bytes -> 540 chars
	const int size = m_aton->ATON_getPubkey((PUCHAR)hex);
	if (size <= 0 || size * 2 >= cap)
	{
		SLOG("NewKey FAIL size=%d cap=%d", size, cap);
		delete m_aton;
		m_aton = nullptr;
		return -1;
	}
	memcpy(pubHex, hex, size * 2);
	pubHex[size * 2] = 0;
	SLOG("NewKey OK pubLen=%d (key kept until Clear)", size);
	return size;
}

void CEasySession::SetLogin(LPCTSTR custNo, LPCTSTR srvPubKey, LPCTSTR trdNo, LPCTSTR easyNo, LPCTSTR authNo)
{
	CSingleLock lock(&m_lock, TRUE);
	if (!m_aton)
	{
		SLOG("SetLogin ignored - no key (NewKey not called or cleared)");
		return;
	}
	m_custNo = custNo;
	m_srvPubKey = srvPubKey;
	m_trdNo = trdNo;
	m_easyNo = easyNo;
	m_authNo = authNo;
	m_ready = true;
	SLOG("SetLogin READY custLen=%d srvKeyLen=%d", m_custNo.GetLength(), m_srvPubKey.GetLength());	// no values (personal data)
}

void CEasySession::Clear()
{
	CSingleLock lock(&m_lock, TRUE);
	if (m_aton || m_ready)
		SLOG("Clear (ready=%d)", m_ready ? 1 : 0);
	m_ready = false;
	m_custNo.Empty(); m_srvPubKey.Empty(); m_trdNo.Empty(); m_easyNo.Empty(); m_authNo.Empty();
	delete m_aton;
	m_aton = nullptr;
}

bool CEasySession::IsReady()
{
	CSingleLock lock(&m_lock, TRUE);
	return m_ready && m_aton;
}

int CEasySession::Sign(const char* plain, char* outHex, int cap)
{
	CSingleLock lock(&m_lock, TRUE);
	if (!m_ready || !m_aton || !plain)
	{
		SLOG("Sign FAIL not ready");
		return -1;
	}

	char hex[2048 + 1] = { 0, };		// ATON_Sign writes up to 1024 bytes as HEX, no NUL
	const int size = m_aton->ATON_Sign(hex, (PUCHAR)plain);
	if (size <= 0)
	{
		SLOG("Sign FAIL ATPASS_GetSignHash plainLen=%d", (int)strlen(plain));
		return -3;
	}
	if (size * 2 >= cap)
	{
		SLOG("Sign FAIL buffer small need=%d cap=%d", size * 2 + 1, cap);
		return -2;
	}
	memcpy(outHex, hex, size * 2);
	outHex[size * 2] = 0;
	SLOG("Sign OK plainLen=%d signLen=%d", (int)strlen(plain), size);
	return size * 2;
}

int CEasySession::GetCustNo(char* out, int cap)
{
	CSingleLock lock(&m_lock, TRUE);
	if (!m_ready || cap <= m_custNo.GetLength())
		return -1;
	strcpy_s(out, cap, m_custNo);
	return m_custNo.GetLength();
}
