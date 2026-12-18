// ATON.h: interface for the CATON class.
//
//////////////////////////////////////////////////////////////////////
#pragma once

class CATON  
{
public:
	CATON();
	virtual ~CATON();

	ATPASS_CONTEXT ctx;

	bool ATON_Init();
	int ATON_getPubkey(PUCHAR pdata);
	int ATON_getModulus(PUCHAR pdata);
	int ATON_Sign(PCHAR psignHash, PUCHAR plainText);

	CString m_slog;
};