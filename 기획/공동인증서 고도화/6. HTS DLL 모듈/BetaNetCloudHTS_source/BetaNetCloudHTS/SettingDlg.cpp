// SettingDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "BetaNetCloudHTS.h"
#include "SettingDlg.h"
#include "afxdialogex.h"

#include "../include/InterfaceDLL.h"


// SettingDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(SettingDlg, CDialogEx)

SettingDlg::SettingDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(SettingDlg::IDD, pParent)
{

}

SettingDlg::~SettingDlg()
{
}

void SettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(SettingDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_CMPSETTING, &SettingDlg::OnBnClickedButtonCmpsetting)
	ON_BN_CLICKED(IDC_BUTTON_SETTINGCLOSE, &SettingDlg::OnBnClickedButtonSettingclose)	
END_MESSAGE_MAP()


// SettingDlg 메시지 처리기입니다.


void SettingDlg::OnBnClickedButtonCmpsetting()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString cscmpip = "";
	GetDlgItemText(IDC_EDIT_CMPIP, cscmpip);

	char ip[300];
	memset(ip, 0x00, sizeof(ip));

	if(cscmpip.GetLength() <= 0)
		return ;

	strncpy(ip, cscmpip.GetBuffer(), cscmpip.GetLength());

	CString csport = "";
	GetDlgItemText(IDC_EDIT_CMPPORT, csport);

	int nport = 4099;

	if(csport.GetLength() > 0)
	{
		nport = _ttoi(csport);
	}

	//테스트 cmp 세팅
	//sk_if_CMP_SetCmpConfig(ip, nport);
	sk_if_CMP_SetCmpConfigNflag(ip, nport, 1); //testca 세팅

	CString str = "";

	str.Format("CMP IP : %s\nCMP PORT : %d 설정 완료\n", ip, nport);

	MessageBox(str, "설정완료", MB_OK);
	
}

void SettingDlg::OnBnClickedButtonSettingclose()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	EndDialog(0);
}


