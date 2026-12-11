
// TEST_DLLDlg.h: 헤더 파일
//

#pragma once
#include "../../h/DataGuardClient.h"


// CTESTDLLDlg 대화 상자
class CTESTDLLDlg : public CDialogEx
{
// 생성입니다.
public:
	CTESTDLLDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TEST_DLL_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	CDataGuard		m_dg;
	void	ShowStatus();

	int	GetKind();
	void	AddLog(LPCTSTR text);

	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnLoad();
	afx_msg void OnBnClickedBtnUnload();
	afx_msg void OnBnClickedBtnAdd();
	afx_msg void OnBnClickedBtnRemove();
	afx_msg void OnBnClickedBtnClearkind();
	afx_msg void OnBnClickedBtnClear();
	afx_msg void OnBnClickedBtnCheck();
	afx_msg void OnCbnSelchangeCmbUsertype();
};
