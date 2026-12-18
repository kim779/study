#pragma once
// MainWnd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMainWnd window

#include "resource.h"
#include "DlgQr.h"

class CMainWnd : public CWnd
{
// Construction
public:
	CMainWnd();
	CWnd* m_pParent;
	DlgQr m_DlgQr;
	_param m_param;

	CString m_root;
	class Csocket* m_sock;

	CString m_strTrdNum;		//연계거래번호
	CString m_strEasyTrdNum;    //연계간편인증번호
	CString m_strAutTrdNum;     //인증거래번호
	CString m_strClientNum;	    //고객번호
	CString m_strPbuKey;	    //축약서명검증용공개키
	CString m_strPinNumber;     //고객인 입력한 pin번호

	CString m_macaddr;  
	CString m_slog;
	CString m_strpath;
	CString m_sIP, m_sPort;
// Attributes
public:
	void setSERVERIP();
	void connectRandom();
	BOOL SendTR(CString strName, BYTE type, CString strData, BYTE key);
	void SearchOTP_MP(CString sUserNum);
	void CertOTP_MP(CString sOTPNum, CString strCOTPNum);

	void CertOTP_BP(CString sCustNum, CString spinNum);
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainWnd)
	public:
	virtual void OnFinalRelease();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMainWnd();

	// Generated message map functions
	LPCTSTR Variant( int cmd, LPCTSTR data );
	void SetParam(_param *pParam);
	CString GetMacAddr();
	void	dispatch(char* pBytes, int nBytes);
	int m_iType;  //0 금융거래 1:OTP(수동) 2:OTP(자동)
protected:
	//{{AFX_MSG(CMainWnd)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	afx_msg LONG OnSockManage(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMessage(WPARAM wParam, LPARAM lParam);
	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(CMainWnd)
	CString m_eRRcode;
	afx_msg void OnERRcodeChanged();
	CString m_oTPsuccYN;
	afx_msg void OnOTPsuccYNChanged();
	CString m_oTPMaxErrCnt;
	afx_msg void OnOTPMaxErrCntChanged();
	CString m_oTPErrCnt;
	afx_msg void OnOTPErrCntChanged();
	short m_oTPState;
	afx_msg void OnOTPStateChanged();
	CString m_oTPSeqNo;
	afx_msg void OnOTPSeqNoChanged();
	CString m_eRRMsg;
	afx_msg void OnERRMsgChanged();
	afx_msg void SetIPandPORT(LPCTSTR ip, LPCTSTR port);
	afx_msg void ShowQRcode();
	afx_msg void testmethod(LPCTSTR sdata);
	afx_msg short CertOTP(LPCTSTR sCustNum, LPCTSTR spinNum);
	afx_msg BSTR GetCustNumber();
	afx_msg short SearchOTP(LPCTSTR custnum);
	afx_msg void CertOTPMP(LPCTSTR sCustNum, LPCTSTR sPinNum);
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
};