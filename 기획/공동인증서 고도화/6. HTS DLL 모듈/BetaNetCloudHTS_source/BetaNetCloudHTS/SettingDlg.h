#pragma once


// SettingDlg 대화 상자입니다.

class SettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(SettingDlg)

public:
	SettingDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~SettingDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedButtonCmpsetting();	
	afx_msg void OnBnClickedButtonSettingclose();	

};
