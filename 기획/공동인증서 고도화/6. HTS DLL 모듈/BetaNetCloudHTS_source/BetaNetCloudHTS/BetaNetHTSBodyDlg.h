#pragma once
#include "afxwin.h"

#include "../include/InterfaceDLL.h"

// BetaNetHTSBodyDlg 대화 상자입니다.

class BetaNetHTSBodyDlg : public CDialogEx
{
	DECLARE_DYNAMIC(BetaNetHTSBodyDlg)

public:
	BetaNetHTSBodyDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~BetaNetHTSBodyDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_BETANETHTSBODY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.	

	DECLARE_MESSAGE_MAP()

	APP_CONTEXT m_appContext ;
	SD_API_CONTEXT_NEW m_Context;

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	CBitmapButton OrderBt;
	CBitmapButton LogOutBt;
	CBitmapButton TransferBt;
	afx_msg void OnBnClickedButtonOrder();
	afx_msg void OnBnClickedButtonLogout();

	void SetAppContext(APP_CONTEXT *appContext, SD_API_CONTEXT_NEW * Context);
	
	afx_msg void OnBnClickedButtonTransfer();
	afx_msg void OnBnClickedButtonGetuserid();
};
