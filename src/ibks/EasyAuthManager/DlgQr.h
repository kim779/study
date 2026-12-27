#pragma once
// DlgQr.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgQr dialog

#include "ShapeButton.h"
#include "AxBrowser.h"
#include "SimpleAuth.h"

class DlgQr : public CDialog
{
// Construction
public:
	DlgQr(CWnd* pParent = NULL); 
	DlgQr(int type, CWnd* pParent = NULL);   // standard constructor
	CWnd* m_pParent;
	class Csocket* m_sock;
	CAxBrowser* m_pBrowser;
	int m_iType;  //0:QRCODE(로그인) 1:QRCODE(주문) 2:OTP(수동) 3:OTP(자동)
	CString m_sIP, m_sPort;

	CString m_strTrdNum;		//연계거래번호
	CString m_strEasyTrdNum;    //연계간편인증번호
	CString m_strAutTrdNum;     //인증거래번호
	CString m_strClientNum;	    //고객번호
	CString m_strPbuKey;	    //축약서명검증용공개키

	CString m_macaddr;  
	CString m_slog;
	CString m_strpath;

	CRect m_rcQR, m_rcEnum;
	
	int	m_iMheight, m_iMwidth;
	CFont	bFont, mFont, sFont, lbFont;
	CBitmap*	m_pBmpMain;   //
	CBitmap*	LoadBitmapFromFile(const char* bmpName);
	void initFont();
	void initbutton();
	void initBitmap();
	CShapeButton* CreateShapeButton(UINT buttonID, const char* bmpFileName, CRect rc);
	CShapeButton* m_btnClose, *m_btnInit, *m_btnOther;
	int	m_iRemainTime;
	CString m_strRemainTime;

	bool	m_bChecking;
	
	char    m_pdata[2048];
	PUCHAR* m_pPubkey;
	int getPubkey(PUCHAR* pdata);
	
	CString  GetMacAddr();
	
	void	SendRegTranByRelay();				//서명원문등록
	void	SendtagINQUIRYREG();				//서명등록여부조회 
	void	SendSrhAuthTrdnum();				//인증거래번호조회(서명등록조회확인후)
	void	SendLoginconfirm();					//인증서로그인서명메시지검증
	void SendTradeconfirm();

	void	ShowQRcode(CString strEnum);
	void	dispatch(char* pBytes, int nBytes);

	BOOL SendRelay(char* sndB, int sndL, int trxK, const char* step);	// log + NULL socket guard
	void RestartAuth();
	void FailAuth(LPCTSTR why);
	bool m_bFailing{};
	// Dialog Data
	//{{AFX_DATA(DlgQr)
	enum { IDD = IDD_DLG_QRCODE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgQr)
	public:
	virtual void OnFinalRelease();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgQr)
	virtual BOOL OnInitDialog();
	afx_msg void OnClose();
	afx_msg void OnPaint();
	afx_msg void OnExit();
	afx_msg	void OnQRInit();
	afx_msg void OnQROther();
	afx_msg void OnTimer(UINT nIDEvent);
	virtual void OnCancel();
	virtual void OnOK();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG
	afx_msg LONG OnSockManage(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(DlgQr)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
};