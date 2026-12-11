
// BetaNetCloudHTSDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"

#include "../include/InterfaceDLL.h"

// CBetaNetCloudHTSDlg 대화 상자
class CBetaNetCloudHTSDlg : public CDialogEx
{
// 생성입니다.
public:
	CBetaNetCloudHTSDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.
	~CBetaNetCloudHTSDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_BETANETCLOUDHTS_DIALOG };
	

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

	int cloundloginbtflag;
	APP_CONTEXT m_appContext ;	

public:	
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	bool ClickControl(int IDC_TARTGET, CPoint pt);
	CBitmapButton LoginActionBt;
	CBitmapButton EndActionBt;
	CBitmapButton CertIssueBt;
	CBitmapButton CertNewBt;
	CBitmapButton ChangePinBt;
	CBitmapButton CertDeleteBt;
	CBitmapButton CertUploadBt;
	CBitmapButton CertDownloadBt;
	CBitmapButton ConnectedConfirmBt;
	CBitmapButton SettingBT;
	afx_msg void OnBnClickedButtonIssue();
	afx_msg void OnBnClickedButtonLoginaction();
	afx_msg void OnBnClickedButtonCertnew();
	afx_msg void OnBnClickedButtonChangepin();
	afx_msg void OnBnClickedButtonDeletecert();
	afx_msg void OnBnClickedButtonUpload();
	afx_msg void OnBnClickedButtonDownload();
	afx_msg void OnBnClickedButtonConnectedconfirm();
	afx_msg void OnBnClickedButtonEndaction();	
	afx_msg void OnBnClickedButtonSetting();
	afx_msg void OnBnClickedButtonCloudcertselectoption();
	afx_msg void OnBnClickedButtonKeysafersetting();
	afx_msg void OnBnClickedButtonKeypaduse();
	afx_msg void OnBnClickedButtonAutoconnectedDevice();
	afx_msg void OnBnClickedButtonCloudaccountdelete();

	int selectoption;
	int keypaduse;
	afx_msg void OnBnClickedButtonLocalcretnew();
};
