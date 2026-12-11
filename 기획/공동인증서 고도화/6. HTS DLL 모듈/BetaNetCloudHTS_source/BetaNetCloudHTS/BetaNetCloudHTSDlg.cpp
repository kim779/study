
// BetaNetCloudHTSDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "BetaNetCloudHTS.h"
#include "BetaNetCloudHTSDlg.h"
#include "BetaNetHTSBodyDlg.h"
#include "SettingDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CBetaNetCloudHTSDlg 대화 상자




CBetaNetCloudHTSDlg::CBetaNetCloudHTSDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CBetaNetCloudHTSDlg::IDD, pParent)
{
	selectoption = 0;
	keypaduse = 0;
	cloundloginbtflag = 0;
	memset(&m_appContext, 0x00, sizeof(APP_CONTEXT));	
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

CBetaNetCloudHTSDlg::~CBetaNetCloudHTSDlg()
{
	memset(&m_appContext, 0x00, sizeof(APP_CONTEXT));
}

void CBetaNetCloudHTSDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);	
	DDX_Control(pDX, IDC_BUTTON_LOGINACTION, LoginActionBt);
	DDX_Control(pDX, IDC_BUTTON_ENDACTION, EndActionBt);
	DDX_Control(pDX, IDC_BUTTON_ISSUE, CertIssueBt);
	DDX_Control(pDX, IDC_BUTTON_CERTNEW, CertNewBt);
	DDX_Control(pDX, IDC_BUTTON_CHANGEPIN, ChangePinBt);
	DDX_Control(pDX, IDC_BUTTON_DELETECERT, CertDeleteBt);
	DDX_Control(pDX, IDC_BUTTON_UPLOAD, CertUploadBt);
	DDX_Control(pDX, IDC_BUTTON_DOWNLOAD, CertDownloadBt);
	DDX_Control(pDX, IDC_BUTTON_CONNECTEDCONFIRM, ConnectedConfirmBt);
	DDX_Control(pDX, IDC_BUTTON_SETTING, SettingBT);
}

BEGIN_MESSAGE_MAP(CBetaNetCloudHTSDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(IDC_BUTTON_ISSUE, &CBetaNetCloudHTSDlg::OnBnClickedButtonIssue)
	ON_BN_CLICKED(IDC_BUTTON_LOGINACTION, &CBetaNetCloudHTSDlg::OnBnClickedButtonLoginaction)
	ON_BN_CLICKED(IDC_BUTTON_CERTNEW, &CBetaNetCloudHTSDlg::OnBnClickedButtonCertnew)
	ON_BN_CLICKED(IDC_BUTTON_CHANGEPIN, &CBetaNetCloudHTSDlg::OnBnClickedButtonChangepin)
	ON_BN_CLICKED(IDC_BUTTON_DELETECERT, &CBetaNetCloudHTSDlg::OnBnClickedButtonDeletecert)
	ON_BN_CLICKED(IDC_BUTTON_UPLOAD, &CBetaNetCloudHTSDlg::OnBnClickedButtonUpload)
	ON_BN_CLICKED(IDC_BUTTON_DOWNLOAD, &CBetaNetCloudHTSDlg::OnBnClickedButtonDownload)
	ON_BN_CLICKED(IDC_BUTTON_CONNECTEDCONFIRM, &CBetaNetCloudHTSDlg::OnBnClickedButtonConnectedconfirm)
	ON_BN_CLICKED(IDC_BUTTON_ENDACTION, &CBetaNetCloudHTSDlg::OnBnClickedButtonEndaction)
	ON_BN_CLICKED(IDC_BUTTON_SETTING, &CBetaNetCloudHTSDlg::OnBnClickedButtonSetting)
	ON_BN_CLICKED(IDC_BUTTON_CLOUDCERTSELECTOPTION, &CBetaNetCloudHTSDlg::OnBnClickedButtonCloudcertselectoption)
	ON_BN_CLICKED(IDC_BUTTON_KEYSAFERSETTING, &CBetaNetCloudHTSDlg::OnBnClickedButtonKeysafersetting)
	ON_BN_CLICKED(IDC_BUTTON_KEYPADUSE, &CBetaNetCloudHTSDlg::OnBnClickedButtonKeypaduse)
	ON_BN_CLICKED(IDC_BUTTON_AUTOCONNECTED_DEVICE, &CBetaNetCloudHTSDlg::OnBnClickedButtonAutoconnectedDevice)
	ON_BN_CLICKED(IDC_BUTTON_CLoudAccountDelete, &CBetaNetCloudHTSDlg::OnBnClickedButtonCloudaccountdelete)
	ON_BN_CLICKED(IDC_BUTTON_LOCALCRETNEW, &CBetaNetCloudHTSDlg::OnBnClickedButtonLocalcretnew)
END_MESSAGE_MAP()


// CBetaNetCloudHTSDlg 메시지 처리기

BOOL CBetaNetCloudHTSDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	SetBackgroundColor(RGB(255,255,255));
	ModifyStyle(WS_EX_CLIENTEDGE, 0);	
	cloundloginbtflag = 1;

	// 클라우드 인증에 필요한 라인센스 값들을 설정합니다
	// 해당 라이센스 값은 SignKorea에 문의 하셔서 발급받으셔야 합니다
	CloudConfig config;
	memset(&config, 0x00, sizeof(CloudConfig)); //구조체 초기화를 반드시 해줘야 합니다.
	config.SITE_CODE[0] = "U0VDMDA5OTlfV0lOVDM=";
	config.SITE_CODE[1] = "RExMX1NhbXBsZQ=="; //SITECODE 배열 입력 예 
	config.CUSTOMER_ID = "SEC00999";	
	config.SERVER_HOST = "twas.signkorea.com";	
	config.AGREEMENT_URL = "https://tweb.signkorea.com:8700/notice/html/conditionsOfUse.txt";

	//14세미만 약관, 안내 URL 보호자 약관URL
	//14세만 클라우드 가입 가능 여부 디폴트는 0으로 설정 
	config.USE_MINOR = 1;

	//해외 14세미만 가입 가능 여부 디폴트는 0으로 설정 
	config.USE_MINOR_GLOBAL = 1;

	config.GUARDIAN_AGREEMENT_URL = "https://tweb.signkorea.com:8700/notice/html/guardianConditionsOfUse.txt"; /* 14세 미만 가입을 위한 보호자 인증을 위한 동의 약관 URL*/
	config.MINOR_GUIDE_URL = "https://tweb.signkorea.com:8700/cloud/notice/html/childrenGuide.html"; /* 14세 미만 어린이용 약관 URL */ /* 14세 미만 사용자 가입 시 어린이용 약관 페이지를 화면에 표시하기 위한 URL(옵션), 별도 구현 가능 */

	config.VERSION = "1.0.0";	
	config.SERVER_PORT = 8500;

	//타임아웃 기간을 설정합니다 1~10초 (msec 단위)
	config.TIMEOUT_MSEC = 3000;

	//라이센스 체크할 파일을 옵션적으로 지정합니다.
	//반드시 sk_if_Set_CloudConfig 앞에 호출되어야 합니다.
	//확장자까지 입력하여 줍니다.	
	//sk_if_Set_CloudLicenseCheckFileName("SKCommEM.dll");

	sk_if_Set_CloudConfig(config);

	//테스트 cmp 세팅
	sk_if_CMP_SetCmpConfig("211.175.81.101", 4099);

	//sk_if_SetEnvPath(폴더 경로,0); 
	//CloudNPKI.dll이 들어있는 폴더 경로를 지정할 수 있다.
	//예) C드라이브 test 폴더에 있는 경우 ->  sk_if_SetEnvPath("C:\\test",0); 

	//해외전화 ARS 인증버튼 0:비활성화 1:활성화
	sk_if_Cloud_AbroadPhoneAuthenticationOnOff(1);

	sk_if_DialogModalMode(m_hWnd); //모달 모드

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CBetaNetCloudHTSDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CBetaNetCloudHTSDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);

	}
	else
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CBetaNetCloudHTSDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CBetaNetCloudHTSDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialogEx::OnLButtonDown(nFlags, point);
}

bool CBetaNetCloudHTSDlg::ClickControl(int IDC_TARTGET, CPoint pt)
{
	CRect rcIdcTraget;
	GetDlgItem(IDC_TARTGET)->GetWindowRect(rcIdcTraget);
	ScreenToClient(rcIdcTraget);

	if(rcIdcTraget.left < pt.x && rcIdcTraget.top < pt.y 
		&& rcIdcTraget.right > pt.x &&rcIdcTraget.bottom > pt.y)
		return true;
	else
		return false;
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonLoginaction()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int rc = 0;
	SD_API_CONTEXT_NEW Context; //구조체 선언(클라우드 인증서 정보를 담을)
	memset(&Context, 0x00, sizeof(Context)); //구조체 선언

	memset(&m_appContext, 0, sizeof(APP_CONTEXT)) ; 
	sk_if_cert_InitContextApp(&m_appContext, NULL, (int)false) ; //초기화

	CString cstrDn;
	GetDlgItemText(IDC_EDIT_DN, cstrDn);

	if(cstrDn.GetLength() > 0 ) //인증서 Dn 필터시 사용
		strncpy(Context.sd.szUserId, cstrDn.GetBuffer(), cstrDn.GetLength());

	//sk_if_SetPolicyFilter(0, NULL); //인증서 OID 필터 기능 적용
	//sk_if_SetExipreCheckSkip(TRUE); //인증서 갱신안내 스킵옵션
	//sk_if_Set_Show_OnlyValidateCloudCert_flag(1); //클라우드 인증서 유효한것만 보이기(컴퓨터시간 기준)
	//sk_if_SetKeySaferMode(nflag); //키보드보안 모듈 연동
	//sk_if_Cloud_AutoConnectCheckBoxHide(1); // 클라우드 수동연결만 하게하는 옵션

	//클라우드 인증서 선택 기능
	//클라우드 인증서 선택을 성공하면 해당 구조체에
	//인증서 정보와 개인키, 임시 비밀번호가 담깁니다
	//사용 완료시까지 임시 비밀번호와 개인키 정보를 초기화 해서는 안됩니다
	//성공시 0, 실패시 0이와에 값이 반환됩니다

	//선택 옵션
	// SELECT_CLOUDCERT_OPTION_NOSEARCHLOCAL		 1	- Dn 입력한 인증서 로컬저장소에서 검색하지 않겠다   
    // SELECT_CLOUDCERT_OPTION_NOCERT_OUT			 4	- 클라우드에 인증서가 없으면 바로 에러 반환 (에러코드 2500)
	// SELECT_CLOUDCERT_OPTION_NOCERT_DISCONNECT	 8	- 클라우드에 인증서가 없으면 연결끊기 수행(옵션 4와 같이 사용)
	// SELECT_CLOUDCERT_OPTION_CERTNEW_ALARM		 16	- 클라우드에 인증서가 갱신 가능할때 알람메시지를 띄우는 옵션
	// SELECT_CLOUDCERT_OPTION_CERTLOCK_RETURN		 32 - 클라우드에 인증서가 잠겼을 때 바로 종료하는 옵션

	rc = sk_if_CloudCertSetSelectExt(&Context, selectoption);
	if(rc == 0)
	{
		MessageBox("성공", "클라우드 인증서 선택", MB_OK) ; 
	}
	else
	{
		if(rc == -3) //갱신안내 메시지에서 사용자가 갱신에 예를 눌렀다 
		{
			//Context.sd.szUserId에 선택한 인증서 Dn이 담깁니다
			//고객사에 갱신 프로세스를 실행하시면 됩니다
			return ;
		}

		int errorCode = sk_if_GetLastErrorCode();
		MessageBox(sk_if_GetLastErrorMsg(), "클라우드 인증서 선택 오류", MB_OK) ; 	

		return ;
	}

	//Context.sd.bOldStorage == 7 은 클라우드 저장소에 있는 인증서임을 표시합니다

	//이뒤로 서명
	sk_if_cert_preset_context(&m_appContext,&Context.sd);
	CString plain, strResult;
	UString p1, p2, p3 ;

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
		MessageBox("로그인 성공", "전자 서명", MB_OK) ; 

	}	

	ShowWindow(SW_HIDE);

	BetaNetHTSBodyDlg betanetbddlg;
	betanetbddlg.SetAppContext(&m_appContext, &Context);

	betanetbddlg.DoModal();

	ShowWindow(SW_SHOW);

}

void CBetaNetCloudHTSDlg::OnBnClickedButtonCloudcertselectoption()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	// 선택 옵션 값을 여기서 설정합니다
	CString csselect = "";
	GetDlgItemText(IDC_EDIT_CLOUDCERTSELECTOPTION, csselect);

	int nselectoption = 0;

	if(csselect.GetLength() > 0)
	{
		nselectoption = _ttoi(csselect);
	}	

	CString str = "";

	str.Format("선택옵션 : %d 설정 완료\n", nselectoption);

	MessageBox(str, "설정완료", MB_OK);

	selectoption = nselectoption;
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonKeysafersetting()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	// 키보드 보안 모듈 설정합니다
	int nkey = 0;

	CString cskey = "";
	GetDlgItemText(IDC_EDIT_KEYSAFER, cskey);

	if(cskey.GetLength() > 0)
	{
		nkey = _ttoi(cskey);
	}

	sk_if_SetKeySaferMode(nkey); //키보드보안 모듈 연동	

	CString str = "";

	str.Format("KEYSAFER : %d 설정 완료\n", nkey);

	MessageBox(str, "설정완료", MB_OK);
}

void CBetaNetCloudHTSDlg::OnBnClickedButtonKeypaduse()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.	
	// 클라우드 화면에서는 간편비밀번호 입력시 키패드 있는 화면을 사용하거나 안하거나 설정합니다
	if(keypaduse == 0)
	{
		keypaduse = 1;
		sk_if_Cloud_KeyPadUse(keypaduse); //키패드 사용 세팅
		MessageBox("간편번호 입력할 때 키패드 화면을 이용합니다.", "설정완료", MB_OK);
	}
	else
	{
		keypaduse = 0;
		sk_if_Cloud_KeyPadUse(keypaduse);
		MessageBox("간편번호 입력할 때 키패드 화면을 이용하지 않습니다.", "설정완료", MB_OK);
	}
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonIssue()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SD_API_CONTEXT_NEW Context;
	memset(&Context, 0x00, sizeof(Context));

	int rc = 0;
	rc = sk_if_IssueCert_toCloud(&Context, 0);
	if(rc == 0)
	{
		MessageBox("성공", "클라우드 인증서 발급", MB_OK) ; 
	}
	else
	{
		MessageBox(sk_if_GetLastErrorMsg(), "클라우드 인증서 발급 오류", MB_OK) ; 
		return ;
	}
}

void CBetaNetCloudHTSDlg::OnBnClickedButtonCertnew()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SD_API_CONTEXT_NEW Context;
	memset(&Context, 0x00, sizeof(Context));

	CString cstrDn;
	GetDlgItemText(IDC_EDIT_DN, cstrDn);

	if(cstrDn.GetLength() > 0 )
		strncpy(Context.sd.szUserId, cstrDn.GetBuffer(), cstrDn.GetLength());

	int rc = 0;
	rc = sk_if_CertNew_toCloud(&Context, 0);
	if(rc == 0)
	{
		MessageBox("성공", "클라우드 인증서 갱신", MB_OK) ; 
	}
	else
	{
		MessageBox(sk_if_GetLastErrorMsg(), "클라우드 인증서 갱신 오류", MB_OK) ; 
		return ;
	}
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonChangepin()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int rc = 0;
	SD_API_CONTEXT_NEW Context;
	memset(&Context, 0x00, sizeof(Context));

	CString cstrDn;
	GetDlgItemText(IDC_EDIT_DN, cstrDn);	

	if(cstrDn.GetLength() > 0 )
		strncpy(Context.sd.szUserId, cstrDn.GetBuffer(), cstrDn.GetLength());

	rc = sk_if_CertChangePin_inCloud(&Context, 0);
	if(rc == 0)
	{
		MessageBox("성공", "클라우드 인증서 간편비밀번호 변경", MB_OK) ; 
	}
	else
	{
		MessageBox(sk_if_GetLastErrorMsg(), "클라우드 인증서 간편비밀번호 변경 오류", MB_OK) ; 
		return ;
	}
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonDeletecert()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int rc = 0;
	rc = sk_if_DeleteCert_inCloud(0);
	if(rc == 0)
	{
		MessageBox("성공", "클라우드 인증서 삭제", MB_OK) ; 
	}
	else
	{
		MessageBox(sk_if_GetLastErrorMsg(), "클라우드 인증서 삭제 오류", MB_OK) ; 
		return ;
	}
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonUpload()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int rc = 0;
	SD_API_CONTEXT_NEW Context;
	memset(&Context, 0x00, sizeof(Context));

	CString cstrDn;
	GetDlgItemText(IDC_EDIT_DN, cstrDn);

	if(cstrDn.GetLength() > 0 )
		strncpy(Context.sd.szUserId, cstrDn.GetBuffer(), cstrDn.GetLength());

	rc = sk_if_UploadPCtoCloud(&Context, 0);
	if(rc == 0)
	{
		MessageBox("성공", "클라우드로 인증서 올리기", MB_OK) ; 
	}
	else
	{
		MessageBox(sk_if_GetLastErrorMsg(), "클라우드로 인증서 올리기 오류", MB_OK) ; 
		return ;
	}
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonDownload()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int rc = 0;
	rc = sk_if_DownloadCloudtoPC(0);
	if(rc == 0)
	{
		MessageBox("성공", "클라우드에서 인증서리 내려받기", MB_OK) ; 
	}
	else
	{
		MessageBox(sk_if_GetLastErrorMsg(), "클라우드에서 인증서리 내려받기 오류", MB_OK) ; 
		return ;
	}
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonConnectedconfirm()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int rc = 0;
	rc = sk_if_Connected_CloudUser_Confirm(0); //1 : 화면을 보지않고 연결확인 된 것만 알겠다
	if(rc == 1)
	{
		MessageBox("클라우드 연결 끊기 성공", "클라우드 연결 끊기", MB_OK) ; 
	}

	if(rc < 0)	
	{
		MessageBox(sk_if_GetLastErrorMsg(), "클라우드에 연결된 정보 확인", MB_OK) ; 
		return ;
	}
}

void CBetaNetCloudHTSDlg::OnBnClickedButtonAutoconnectedDevice()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int rc = 0;
	rc = sk_if_Cloud_AutoConnected_Device(0);
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonCloudaccountdelete()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int rc = 0;
	rc = sk_if_CloudUser_DeleteAccount(0);
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonSetting()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	ShowWindow(SW_HIDE);

	SettingDlg set;
	set.DoModal();

	ShowWindow(SW_SHOW);	
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonEndaction()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.	
	EndDialog(0);
}


void CBetaNetCloudHTSDlg::OnBnClickedButtonLocalcretnew()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	BOOL rc ;

	SD_API_CONTEXT Context ;
	//초기화 
	memset(&Context,0x00,sizeof(Context));

	rc = sk_if_CertManager_CertNew(&Context) ;

	if (rc == TRUE) {
		MessageBox("인증서 갱신성공", "인증서 갱신", MB_OK) ; 
	}
	else {
		MessageBox(sk_if_GetLastErrorMsg(), "인증서 갱신", MB_OK) ;
	}
}
