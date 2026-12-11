// BetaNetHTSBodyDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "BetaNetCloudHTS.h"
#include "BetaNetHTSBodyDlg.h"
#include "afxdialogex.h"


// BetaNetHTSBodyDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(BetaNetHTSBodyDlg, CDialogEx)

BetaNetHTSBodyDlg::BetaNetHTSBodyDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(BetaNetHTSBodyDlg::IDD, pParent)
{
	memset(&m_appContext, 0x00, sizeof(APP_CONTEXT));
	memset(&m_Context, 0x00, sizeof(SD_API_CONTEXT_NEW));
}

BetaNetHTSBodyDlg::~BetaNetHTSBodyDlg()
{
	memset(&m_appContext, 0x00, sizeof(APP_CONTEXT));
	memset(&m_Context, 0x00, sizeof(SD_API_CONTEXT_NEW));
}

void BetaNetHTSBodyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BUTTON_ORDER, OrderBt);
	DDX_Control(pDX, IDC_BUTTON_LOGOUT, LogOutBt);
	DDX_Control(pDX, IDC_BUTTON_TRANSFER, TransferBt);
}


BEGIN_MESSAGE_MAP(BetaNetHTSBodyDlg, CDialogEx)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BUTTON_ORDER, &BetaNetHTSBodyDlg::OnBnClickedButtonOrder)
	ON_BN_CLICKED(IDC_BUTTON_LOGOUT, &BetaNetHTSBodyDlg::OnBnClickedButtonLogout)
	ON_BN_CLICKED(IDC_BUTTON_TRANSFER, &BetaNetHTSBodyDlg::OnBnClickedButtonTransfer)
	ON_BN_CLICKED(IDC_BUTTON_GETUSERID, &BetaNetHTSBodyDlg::OnBnClickedButtonGetuserid)
END_MESSAGE_MAP()


// BetaNetHTSBodyDlg 메시지 처리기입니다.

void BetaNetHTSBodyDlg::SetAppContext(APP_CONTEXT *appContext, SD_API_CONTEXT_NEW * Context)
{
	memcpy(&m_appContext, appContext, sizeof(APP_CONTEXT));
	memcpy(&m_Context, Context, sizeof(SD_API_CONTEXT_NEW));
	sk_if_cert_preset_context(&m_appContext, &m_Context.sd);
}


BOOL BetaNetHTSBodyDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	sk_if_DialogModalMode(m_hWnd); //모달 모드

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void BetaNetHTSBodyDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.

}


void BetaNetHTSBodyDlg::OnBnClickedButtonOrder()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int rc = 0;
	CString plain,  strResult ;
	UString p1, p2, p3 ;

	plain = "abcdefghijklmnopqrstuvwxyz1234567890!@#$%^&*()-=" ;

	p1.value = (unsigned char *)LPCTSTR(plain) ;
	p1.length = plain.GetLength() ;

	//p1 = 원문 , p2 결과값 , p3 = R값 결과
	memset(&p2,0x00,sizeof(UString));
	memset(&p3,0x00,sizeof(UString));

	//클라우드 저장소에 저장된 인증서인데 임시 비밀번호가 없다면
	//다시 받는다
	if(m_Context.sd.bOldStorage == 7 && 
		(m_Context.sd.szOldPasswd[0] == NULL ||
		strlen(m_Context.sd.szOldPasswd) <= 0 )) 
	{
		SD_API_CONTEXT_NEW tContext; //구조체 선언(클라우드 인증서 정보를 담을)
		memset(&tContext, 0x00, sizeof(SD_API_CONTEXT_NEW)); 

		memcpy(&tContext, &m_Context, sizeof(SD_API_CONTEXT_NEW));
		memset(&tContext.sd.szOldPasswd, 0x00, sizeof(tContext.sd.szOldPasswd));		
		
		rc = sk_if_CloudCertSetSelectExt(&tContext, 1);
		if(rc == 0)
		{
			memset(&m_Context, 0x00, sizeof(SD_API_CONTEXT_NEW));
			memcpy(&m_Context, &tContext, sizeof(SD_API_CONTEXT_NEW));
			sk_if_cert_preset_context(&m_appContext,&m_Context.sd);
			memset(&tContext, 0x00, sizeof(SD_API_CONTEXT_NEW)); 
		}
		else
		{
			//실패시도 안에 내용이 업데이트 되기때문에 
			//원 구조체에 값을 업데이트 해준다
			memset(&m_Context, 0x00, sizeof(SD_API_CONTEXT_NEW));
			memcpy(&m_Context, &tContext, sizeof(SD_API_CONTEXT_NEW));

			int errorCode = sk_if_GetLastErrorCode();
			MessageBox(sk_if_GetLastErrorMsg(), "인증서 선택 오류", MB_OK) ; 	
			memset(&tContext, 0x00, sizeof(SD_API_CONTEXT_NEW)); 
			return ;
		}		
	}

	if (sk_if_cert_SignData_notEncode (&m_appContext, "", &p1, &p2, NULL))
	{
		MessageBox("sk_if_GetLastErrorMsg()","축약서명 오류" , MB_OK) ;	
		return ;
	}
	else
	{
		MessageBox("주문 성공", "축약 서명", MB_OK) ;
	}
		
}


void BetaNetHTSBodyDlg::OnBnClickedButtonTransfer()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SD_API_CONTEXT_NEW tContext; //구조체 선언(클라우드 인증서 정보를 담을)
	memset(&tContext, 0x00, sizeof(SD_API_CONTEXT_NEW)); 
	int rc = 0;

	CString plain, strResult;
	UString p1, p2, p3 ;	

	//간편비밀번호를 다시 입력 받고 싶다면
	if(m_Context.sd.bOldStorage == 7)
	{
		memcpy(&tContext, &m_Context, sizeof(SD_API_CONTEXT_NEW));
		memset(&tContext.sd.szOldPasswd, 0x00, sizeof(tContext.sd.szOldPasswd)); //비밀번호 부분만 초기화
	
		rc = sk_if_CloudCertSetSelectExt(&tContext, 1);

		if(rc == 0)
		{
			memset(&m_Context, 0x00, sizeof(SD_API_CONTEXT_NEW));
			memcpy(&m_Context, &tContext, sizeof(SD_API_CONTEXT_NEW));
			sk_if_cert_preset_context(&m_appContext, &m_Context.sd);	

		}
		else
		{
			//실패시도 안에 내용이 업데이트 되기때문에 
			//원 구조체에 값을 업데이트 해준다
			memset(&m_Context, 0x00, sizeof(SD_API_CONTEXT_NEW));
			memcpy(&m_Context, &tContext, sizeof(SD_API_CONTEXT_NEW));
			memset(&tContext, 0x00, sizeof(SD_API_CONTEXT_NEW)); 

			int errorCode = sk_if_GetLastErrorCode();
			MessageBox(sk_if_GetLastErrorMsg(), "인증서 선택 오류", MB_OK) ; 	

			return ;
		}

		memset(&tContext, 0x00, sizeof(SD_API_CONTEXT_NEW)); 

	}

	plain = "abcdefghijklmnopqrstuvwxyz1234567890!@#$%^&*()-=" ;

	p1.value = (unsigned char *)LPCTSTR(plain) ;
	p1.length = plain.GetLength() ;

	//p1 = 원문 , p2 결과값 , p3 = R값 결과
	memset(&p3,0x00,sizeof(UString));
	rc = sk_if_cert_SignDataWithR(&m_appContext, "", &p1, &p2, &p3) ; 

	if (rc) {
		MessageBox(sk_if_GetLastErrorMsg(), "전자서명 오류", MB_OK) ; 
		return ;
	}else
	{
		MessageBox("계좌이체 성공", "전자 서명", MB_OK) ; 

	}	
}


void BetaNetHTSBodyDlg::OnBnClickedButtonLogout()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	EndDialog(0);
}


void BetaNetHTSBodyDlg::OnBnClickedButtonGetuserid()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int rc =0 ;

	//UserID를 받을 65Byte 크기에 CHAR 배열을 준비합니다
	char UserID[65];
	//반드시 초기화 하여 넘겨줍니다
	memset(UserID,0x00,sizeof(UserID));

	SetDlgItemText(IDC_EDIT_USERID, "");

	rc = sk_if_Cloud_GetCurrentUserID(UserID, 0);

	if(rc)
		return ;

	MessageBox("사용자 UserID 추출 성공", "UserID 추출", MB_OK) ; 

	if(UserID[0] == NULL)
		SetDlgItemText(IDC_EDIT_USERID, "현재 연결된 사용자 정보가 없습니다.");
	else
		SetDlgItemText(IDC_EDIT_USERID, UserID);

}
