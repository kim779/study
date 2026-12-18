// ATON.cpp: implementation of the CATON class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "cx_SimpleEasy.h"
#include "ATON.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CATON::CATON()
{
	memset((ATPASS_CONTEXT *)&ctx, 0x00, sizeof(ATPASS_CONTEXT));
}

CATON::~CATON()
{
	ATPASS_CleanUp(&ctx);
}

bool CATON::ATON_Init()
{
	ATPASS_InitContext(&ctx);   
	//ATPASS_InitContext
	//return 
	//S_OK - 성공
	//E_INVALIDARG  - ctx파라미터가 NULL인 경우 반환됨
	ATPASS_Initialize(&ctx, TRUE);

	return true;
}

int CATON::ATON_getPubkey(PUCHAR pdata)
{
	int rsakeyBlobSize = ATPASS_GetPublicKeyBlobSize(&ctx);
	
	ULONG pubKeySize = 0;
	
	if(rsakeyBlobSize < 0) 
	{
		return -1;
	}
	
	PUCHAR pubKey = (PUCHAR)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, rsakeyBlobSize);
	HRESULT hr = ATPASS_GetPublicAsn1Primitive(&ctx, pubKey, rsakeyBlobSize, &pubKeySize);
	
	if(!SUCCEEDED(hr))
	{
		AfxMessageBox("[ATPASS] ATPASS_GetPublicAsn1Primitive fail");
		return -1;
	}
	
	CString strSend, stmp;
	strSend.Empty();
	for(int ii = 0 ; ii < (int)pubKeySize; ii++)
	{
		stmp.Format("%02X", pubKey[ii]);
		strSend += stmp;
	}
	
	//	memcpy(pdata, pubKey, pubKeySize);
	m_slog.Format("[QRCODE] CATON  getPubkey last adding data = [%s]\n", strSend.Right(10));
	OutputDebugString(m_slog);
	memcpy(pdata, (LPSTR)(LPCTSTR)strSend, strSend.GetLength());
	HeapFree(GetProcessHeap(), 0, pubKey);
	
	return pubKeySize;
}

int CATON::ATON_Sign(PCHAR psignHash, PUCHAR plainText)
{
	ULONG plainSize = (ULONG)strlen((char*)plainText);

	PUCHAR signHash = (PUCHAR)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, 1024);
	ULONG signHashSize = 1024;
	ULONG signLength = 0;

		/**
ATPASS_GetSignHash
 * 축약서명을 한다.
 *
 * @param {input}   ctx CONTEXT 구조체 포인터
 * @param {input}   plainText 서명원문
 * @param {input}   plainTextLength 서명원문의 길이
 * @param {output}  signHash 서명결과
 * @param {input}   signHashSize 서명결과의 버퍼사이즈
 * @param {output}  signLength 실제 서명결과의 길이
 *
 * @return HRESULT
 */

	HRESULT hr = ATPASS_GetSignHash(&ctx, plainText, plainSize, signHash, signHashSize, &signLength);

	if(!SUCCEEDED(hr))
	{
		AfxMessageBox("[ATPASS] ATPASS_GetSignHash fail");
		return - 1;
	}
	else
	{
		CString strSend, stmp;
		strSend.Empty();	
		
		for(int ii = 0 ; ii < (int)signLength; ii++)
		{
			stmp.Format("%02X", signHash[ii]);
			strSend += stmp;
		}

		memcpy(psignHash, (PCHAR)(LPSTR)(LPCTSTR)strSend, strSend.GetLength());
		HeapFree(GetProcessHeap(), 0, signHash);
		
		return (int)signLength;
	}
}

int CATON::ATON_getModulus(PUCHAR pdata)
{
	int rsakeyBlobSize = ATPASS_GetPublicKeyBlobSize(&ctx);
	ULONG modulusSize = 0;

/**
ATPASS_GetModulus
 * RSA키의 모듈러스를 가져온다.
 *
 * @param {input}   ctx CONTEXT 구조체 포인터
 * @param {output}  modulus 모듈러스
 * @param {input}   blobSize modulus의 버퍼사이즈 (키BLOB의 길이)
 * @param {output}  mosulusSize 모듈러스의 실제 사이즈
 *
 * @return HRESULT
 S_OK 성공
 E_FAIL (0x8004005) 실패
 E_INVALIDARG(0x80070057)
*/

	PUCHAR modulus = (PUCHAR)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, rsakeyBlobSize);
	HRESULT hr = ATPASS_GetModulus(&ctx, modulus, rsakeyBlobSize, &modulusSize);

	if(!SUCCEEDED(hr))
	{
		AfxMessageBox("[ATPASS] ATPASS_GetModulus fail");
		return -1;
	}
	else
	{
		m_slog.Format("[ATPASS] CATON getModulus size =[%d]\n", modulusSize);
		OutputDebugString(m_slog);

		CString strSend, stmp;
		strSend.Empty();
		for(int ii = 0 ; ii < (int)modulusSize; ii++)
		{
			stmp.Format("%02X", modulus[ii]);
			strSend += stmp;
		}

		memcpy(pdata, (LPSTR)(LPCTSTR)strSend, strSend.GetLength());
		HeapFree(GetProcessHeap(), 0, modulus);
		
		return (int)modulusSize;
	}
}