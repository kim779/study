// MainWnd.cpp : implementation file
//

#include "stdafx.h"
#include "cx_SimpleEasy.h"
#include "MainWnd.h"
#include "socket.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainWnd
#define	TM_CONNECT	9875
#define	TM_RECEIVE	9874

#define DF_OTPSTATE_SEARCH_OTP 1
#define DF_OTPSTATE_CERT_OTP 2

CMainWnd::CMainWnd()
{
	EnableAutomation();
	m_sock    =  NULL;
}

CMainWnd::~CMainWnd()
{
	
}

void CMainWnd::OnFinalRelease()
{
	// When the last reference for an automation object is released
	// OnFinalRelease is called.  The base class will automatically
	// deletes the object.  Add additional cleanup required for your
	// object before calling the base class.

	CWnd::OnFinalRelease();
}


BEGIN_MESSAGE_MAP(CMainWnd, CWnd)
	//{{AFX_MSG_MAP(CMainWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_LBUTTONUP()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_USER, OnMessage)
	ON_MESSAGE(WM_USER + 12, OnSockManage)
END_MESSAGE_MAP()


BEGIN_DISPATCH_MAP(CMainWnd, CWnd)
	//{{AFX_DISPATCH_MAP(CMainWnd)
	DISP_PROPERTY_NOTIFY(CMainWnd, "ERRcode", m_eRRcode, OnERRcodeChanged, VT_BSTR)
	DISP_PROPERTY_NOTIFY(CMainWnd, "OTPsuccYN", m_oTPsuccYN, OnOTPsuccYNChanged, VT_BSTR)
	DISP_PROPERTY_NOTIFY(CMainWnd, "OTPMaxErrCnt", m_oTPMaxErrCnt, OnOTPMaxErrCntChanged, VT_BSTR)
	DISP_PROPERTY_NOTIFY(CMainWnd, "OTPErrCnt", m_oTPErrCnt, OnOTPErrCntChanged, VT_BSTR)
	DISP_PROPERTY_NOTIFY(CMainWnd, "OTPState", m_oTPState, OnOTPStateChanged, VT_I2)
	DISP_PROPERTY_NOTIFY(CMainWnd, "OTPSeqNo", m_oTPSeqNo, OnOTPSeqNoChanged, VT_BSTR)
	DISP_PROPERTY_NOTIFY(CMainWnd, "ERRMsg", m_eRRMsg, OnERRMsgChanged, VT_BSTR)
	DISP_FUNCTION(CMainWnd, "SetIPandPORT", SetIPandPORT, VT_EMPTY, VTS_BSTR VTS_BSTR)
	DISP_FUNCTION(CMainWnd, "ShowQRcode", ShowQRcode, VT_EMPTY, VTS_NONE)
	DISP_FUNCTION(CMainWnd, "testmethod", testmethod, VT_EMPTY, VTS_BSTR)
	DISP_FUNCTION(CMainWnd, "CertOTP", CertOTP, VT_I2, VTS_BSTR VTS_BSTR)
	DISP_FUNCTION(CMainWnd, "GetCustNumber", GetCustNumber, VT_BSTR, VTS_NONE)
	DISP_FUNCTION(CMainWnd, "SearchOTP", SearchOTP, VT_I2, VTS_BSTR)
	DISP_FUNCTION(CMainWnd, "CertOTPMP", CertOTPMP, VT_EMPTY, VTS_BSTR VTS_BSTR)
	//}}AFX_DISPATCH_MAP
END_DISPATCH_MAP()

// Note: we add support for IID_IMainWnd to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .ODL file.

// {E046FA1A-7D7E-48A9-88D9-DCF317AC1C76}
static const IID IID_IMainWnd =
{ 0xe046fa1a, 0x7d7e, 0x48a9, { 0x88, 0xd9, 0xdc, 0xf3, 0x17, 0xac, 0x1c, 0x76 } };

BEGIN_INTERFACE_MAP(CMainWnd, CWnd)
	INTERFACE_PART(CMainWnd, IID_IMainWnd, Dispatch)
END_INTERFACE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMainWnd message handlers


int CMainWnd::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	m_root = Variant(homeCC, "");

	if(m_sock)
	{
		m_sock->Close();
		delete m_sock;
		m_sock = NULL;
	}

	CString sip, sport, slog;
//	m_sock = new Csocket(this);
//	setSERVERIP();

	return 0;
}


void CMainWnd::connectRandom()
{
	int rndkey;
	srand( (unsigned)time( NULL ) );
	rndkey = rand() % 19;

	if(rndkey == 0)
		m_sIP = "211.255.204.70";
	else if(rndkey == 1)
		m_sIP = "211.255.204.71";
	else if(rndkey == 2)
		m_sIP = "211.255.204.72";
	else if(rndkey == 3)
		m_sIP = "211.255.204.73";
	else if(rndkey == 4)
		m_sIP = "211.255.204.74";
	else if(rndkey == 5)
		m_sIP = "211.255.204.75";
	else if(rndkey == 6)
		m_sIP = "211.255.204.76";
	else if(rndkey == 7)
		m_sIP = "211.255.204.77";
	else if(rndkey == 8)
		m_sIP = "211.255.204.78";
	else if(rndkey == 9)
		m_sIP = "211.255.204.79";
	else if(rndkey == 10)
		m_sIP = "172.16.222.34";
	else if(rndkey == 11)
		m_sIP = "172.16.222.35";
	else if(rndkey == 12)
		m_sIP = "172.16.222.36";
	else if(rndkey == 13)
		m_sIP = "172.16.222.37";
	else if(rndkey == 14)
		m_sIP = "172.16.222.38";
	else if(rndkey == 15)
		m_sIP = "172.16.222.39";
	else if(rndkey == 16)
		m_sIP = "172.16.222.57";
	else if(rndkey == 17)
		m_sIP = "172.16.222.58";
	else if(rndkey == 18)
		m_sIP = "172.16.222.59";
	else if(rndkey == 19)
		m_sIP = "172.16.222.30";
	else if(rndkey == 20)
		m_sIP = "172.16.202.106";
	else if(rndkey == 21)
		m_sIP = "172.16.202.150";
	else if(rndkey == 22)
		m_sIP = "172.16.202.27";
	else if(rndkey == 23)
		m_sIP = "172.16.202.171";

	m_sPort = "15201";
	
	m_slog.Format("[QRCODE] RONDOM setSERVERIP  m_sIP=[%s] ",m_sIP);
	OutputDebugString(m_slog);
	
	if (m_sock->Open(m_sIP, atoi(m_sPort)))
	{
		m_slog.Format("[QRCODE] OnInitDialog connecting BP [%s][%s]", m_sIP, m_sPort);
		OutputDebugString(m_slog);
		SetTimer(TM_CONNECT, 2000, NULL);
	}
	else
	{
		m_slog.Format("[QRCODE] OnInitDialog  fail err=[%d]", GetLastError());
		OutputDebugString(m_slog);
		delete m_sock;
		m_sock = NULL;
	}

}

void CMainWnd::setSERVERIP()
{
	CString root, user, path, regkey, sid, stmp;
	user = Variant(nameCC, "");
	sid.Format("%s", user);
	
	char buff[MAX_PATH];
	sprintf(buff, "%08u", HashKey((LPCSTR)sid));
	sid.Format("%s", buff);

	path.Format("%s\\user\\%s\\%s.ini", m_root, sid, sid);

	char	wb[32];
	GetPrivateProfileString("MODE", "reg", "", wb, sizeof(wb), path);
	regkey.Format("%s", wb); regkey.TrimRight();

	if(regkey.IsEmpty())
	{
m_slog.Format("[QRCODE] setSERVERIP[1]  regkey not found ");
OutputDebugString(m_slog);
		connectRandom();
		return;
	}

	LONG lResult;
	HKEY hKey;
	TCHAR keyValue[10]; 
	memset(keyValue, 0, sizeof(keyValue));
	DWORD dwType = REG_SZ; 
	DWORD dwSize = sizeof(keyValue);
	
	stmp.Format("SOFTWARE\\%s\\AXIS Workstation V03.00\\Workstation", regkey);
	lResult = RegOpenKeyEx(HKEY_CURRENT_USER, stmp, 0, KEY_QUERY_VALUE, &hKey);

	if(lResult != ERROR_SUCCESS)
	{
m_slog.Format("[QRCODE] setSERVERIP[2]  RegOpenKeyEx error ");
OutputDebugString(m_slog);	
		connectRandom();	
		return;
	}
	
	lResult = RegQueryValueEx(hKey, _T("ServiceID"), 0, &dwType, (LPBYTE)keyValue, &dwSize);

	if(lResult != ERROR_SUCCESS)
	{
m_slog.Format("[QRCODE] setSERVERIP[3]  RegQueryValueEx error ");
OutputDebugString(m_slog);
		connectRandom();
		return;
	}

	regkey.Format("%s", keyValue);

	if(regkey == "070")
		m_sIP = "211.255.204.70";
	else if(regkey == "071")
		m_sIP = "211.255.204.71";
	else if(regkey == "072")
		m_sIP = "211.255.204.72";
	else if(regkey == "073")
		m_sIP = "211.255.204.73";
	else if(regkey == "074")
		m_sIP = "211.255.204.74";
	else if(regkey == "075")
		m_sIP = "211.255.204.75";
	else if(regkey == "076")
		m_sIP = "211.255.204.76";
	else if(regkey == "077")
		m_sIP = "211.255.204.77";
	else if(regkey == "078")
		m_sIP = "211.255.204.78";
	else if(regkey == "079")
		m_sIP = "211.255.204.79";
	else if(regkey == "034")
		m_sIP = "172.16.222.34";
	else if(regkey == "035")
		m_sIP = "172.16.222.35";
	else if(regkey == "036")
		m_sIP = "172.16.222.36";
	else if(regkey == "037")
		m_sIP = "172.16.222.37";
	else if(regkey == "038")
		m_sIP = "172.16.222.38";
	else if(regkey == "039")
		m_sIP = "172.16.222.39";
	else if(regkey == "057")
		m_sIP = "172.16.222.57";
	else if(regkey == "058")
		m_sIP = "172.16.222.58";
	else if(regkey == "059")
		m_sIP = "172.16.222.59";
	else if(regkey == "030")
		m_sIP = "172.16.222.30";
	else if(regkey == "106")
		m_sIP = "172.16.202.106";
	else if(regkey == "085")
		m_sIP = "172.16.202.150";
	else if(regkey == "025")
		m_sIP = "172.16.202.27";
	else if(regkey == "171")
		m_sIP = "172.16.202.171";
	else 
		m_sIP = "211.255.204.70";

	m_sPort = "15201";

m_slog.Format("[QRCODE] setSERVERIP  regkey=[%s] m_ip=[%s] ", regkey, m_sIP);
OutputDebugString(m_slog);

	if (m_sock->Open(m_sIP, atoi(m_sPort)))
	{
		m_slog.Format("[QRCODE] OnInitDialog connecting BP [%s][%s]", m_sIP, m_sPort);
		OutputDebugString(m_slog);
		SetTimer(TM_CONNECT, 2000, NULL);
	}
	else
	{
		m_slog.Format("[QRCODE] OnInitDialog  fail err=[%d]", GetLastError());
		OutputDebugString(m_slog);
		delete m_sock;
		m_sock = NULL;
	}
}

void CMainWnd::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	CRect rec;
	GetClientRect(rec);
	dc.FillSolidRect(rec, RGB(255,255,255));
	// TODO: Add your message handler code here
	
	// Do not call CWnd::OnPaint() for painting messages
}


void CMainWnd::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default

//	m_pathPhone = dlg.GetPathName();

	CWnd::OnLButtonUp(nFlags, point);
}

void CMainWnd::SetIPandPORT(LPCTSTR ip, LPCTSTR port) 
{
	// TODO: Add your dispatch handler code here

}

LPCTSTR CMainWnd::Variant( int cmd, LPCTSTR data )
{
	return (LPCTSTR)m_pParent->SendMessage(WM_USER, MAKEWPARAM(variantDLL, cmd), (LPARAM)data);
}

void CMainWnd::SetParam(_param *pParam)
{
	m_param.key = pParam->key;
	m_param.name = CString(pParam->name, pParam->name.GetLength());
	m_param.rect = CRect(pParam->rect.left, pParam->rect.top, pParam->rect.right, pParam->rect.bottom);
	m_param.fonts = CString(pParam->fonts, pParam->fonts.GetLength());
	m_param.point = pParam->point;
	m_param.style = pParam->style;
	m_param.options = CString(pParam->options, pParam->options.GetLength());

	if(m_param.options == "/k1")
		m_iType = DF_TYPE_TRD; //금융거래
	else if(m_param.options == "/k2")
		m_iType = DF_TYPE_OTP; //OTP 수동
	else if(m_param.options == "/k3")
		m_iType = DF_TYPE_AUTO_OTP; //OTP 자동

//	m_DlgQr.m_iType = m_iType;
}

void CMainWnd::ShowQRcode() 
{
	// TODO: Add your dispatch handler code here
	m_DlgQr.m_iType = m_iType;
	m_DlgQr.m_strpath = m_root;
	
	if(m_DlgQr.DoModal() == IDOK)
	{
		CString str;
	}
	else
	{
		CString str;
	}	
}

void CMainWnd::testmethod(LPCTSTR sdata) 
{
	// TODO: Add your dispatch handler code here

}

CString CMainWnd::GetMacAddr()
{
	m_macaddr.Empty();
	IP_ADAPTER_INFO AdapterInfo[16];
	DWORD dwBufLen = sizeof(AdapterInfo);
	DWORD dwStatus = GetAdaptersInfo(AdapterInfo, &dwBufLen);
    if (dwStatus == ERROR_SUCCESS)
	{
		for (int ii = 0; ii < 16; ii++)
		{
			m_macaddr.Format("%.2X-%.2X-%.2X-%.2X-%.2X-%.2X",
				AdapterInfo[ii].Address[0], 
				AdapterInfo[ii].Address[1], 
				AdapterInfo[ii].Address[2], 
				AdapterInfo[ii].Address[3], 
				AdapterInfo[ii].Address[4], 
				AdapterInfo[ii].Address[5]);
			break;
		}
		return m_macaddr;
	}
	return "";
}

void CMainWnd::SearchOTP_MP(CString sUserNum)
{
	m_oTPState = DF_OTPSTATE_SEARCH_OTP;
	m_eRRcode.Empty();
	CString strUserNum;
	strUserNum.Format("%s", sUserNum);  //고객번호
	strUserNum.TrimRight();
	
	struct st_comheader* pst_header = new st_comheader;
	memset(pst_header, ' ' , sizeof(struct st_comheader));
	memcpy(pst_header->msgid, "0203", 4);
	
	if(GetMacAddr().IsEmpty())
	{
		m_slog.Format("[QRCODE] SendRegTranByRelay mac 추출 실패 ");
		OutputDebugString(m_slog);
	}
	memcpy(pst_header->uvalue, (LPSTR)(LPCTSTR)m_macaddr, sizeof(pst_header->uvalue));
	
	struct tagOTP_SEARCH* pst_midatca = new struct tagOTP_SEARCH;
	memset(pst_midatca, ' ' , sizeof(struct tagOTP_SEARCH));
	
	memcpy(pst_midatca->RQST_CHNL_DCD, "HTS", 3);
	memcpy(pst_midatca->CUST_NO, strUserNum, strUserNum.GetLength());					//고객번호
	
	char* pdata = new char[SZ_COMHEADER + SZ_tagOTP_SEARCH + 1];
	memset(pdata, NULL, SZ_COMHEADER + SZ_tagOTP_SEARCH + 1);
	
	memcpy(pdata, pst_header, SZ_COMHEADER);
	memcpy((char*)&pdata[SZ_COMHEADER], pst_midatca, SZ_tagOTP_SEARCH);
    

	BOOL	rc;
	char*	sndB;
	int	size, sndL;
	
	size = SZ_tagOTP_SEARCH + SZ_COMHEADER;
	sndL = L_fmH + L_axisH + SZ_tagOTP_SEARCH + SZ_COMHEADER;
	sndB = new char[sndL];
	
	ZeroMemory(sndB, sndL);
	struct _fmH* fmH = (struct _fmH *)sndB;
	fmH->fmF[0] = fmF_FS;
	fmH->fmF[1] = fmF_FS;
	fmH->fmC  = fmC_SSM;
	fmH->ssM  = ssM_WS;
	fmH->stat = stat_WS;
	sprintf(fmH->datL, "%05d", L_axisH + size);
	
	struct _axisH* axisH = (struct _axisH *)&sndB[L_fmH];
	axisH->msgK = msgK_AXIS;
	axisH->winK = winK_NORM;
	axisH->trxK = TRKEY_OPTSEARCH;
	CopyMemory(axisH->trxC, "piboatca", sizeof(axisH->trxC));
	
	sprintf(axisH->datL, "%05d", size);
	
	CopyMemory(&sndB[L_fmH+L_axisH], pdata, size);
	if(m_sock == NULL)
	{
		AfxMessageBox("socket close 화면 다시 실행해주세요");
		return;
	}

	rc = m_sock->Write(sndB, sndL);
	
	if(rc)
		SetTimer(TM_RECEIVE, 2000, NULL);
	
	delete[] sndB;
	
	m_slog.Format("[QRCODE] SearchOTP_MP socket write[%d]", rc);
OutputDebugString(m_slog);
}

void CMainWnd::CertOTPMP(LPCTSTR sCustNum, LPCTSTR sPinNum) 
{
	// TODO: Add your dispatch handler code here
	CString stmp;
	stmp.Format("%s", sCustNum);
	m_strPinNumber.Format("%s", sPinNum);
    SearchOTP_MP(stmp);   //고객번호로 OTP일련번호조회
}

//맵에서 호출하지 않는 함수이다
void CMainWnd::CertOTP_MP(CString sOTPNum, CString strCOTPNum)  //OTP일련번호 , 고객에게 입력받은 넘버
{
	m_oTPState = DF_OTPSTATE_CERT_OTP;
	m_eRRcode.Empty();
	m_oTPsuccYN.Empty();
	m_oTPMaxErrCnt.Empty();
	m_oTPErrCnt.Empty();

	struct st_comheader* pst_header = new st_comheader;
	memset(pst_header, ' ' , sizeof(struct st_comheader));
	memcpy(pst_header->msgid, "0208", 4);
	
	if(GetMacAddr().IsEmpty())
	{
		m_slog.Format("[QRCODE] SendRegTranByRelay mac 추출 실패 ");
		OutputDebugString(m_slog);
	}
	memcpy(pst_header->uvalue, (LPSTR)(LPCTSTR)m_macaddr, sizeof(pst_header->uvalue));
	
	struct tagOTP_CERTREG* pst_midatca = new struct tagOTP_CERTREG;
	memset(pst_midatca, ' ' , sizeof(struct tagOTP_CERTREG));
	
	memcpy(pst_midatca->RQST_CHNL_DCD, "HTS", 3);
	memcpy(pst_midatca->MSB_VRSN_VL, "*****", 5);								    //라이브러리 버전정보
//	memcpy(pst_midatca->MSB_VRSN_VL, "25c0f526b71a4ea22", 17);						//라이브러리 버전정보

	memcpy(pst_midatca->CUST_NO, m_strClientNum, m_strClientNum.GetLength());		//고객번호
	memcpy(pst_midatca->OTP_SEQ_NO, sOTPNum, sOTPNum.GetLength());					//otp일련번호  
	memcpy(pst_midatca->OTP_TRAN_NO, strCOTPNum, strCOTPNum.GetLength());			//otp거래번호 
	//memcpy(pst_midatca->PIN_DATA_CON, , );										//핀데이터내용	
	memcpy(pst_midatca->PRE_TRAN_USE_YN, "N", 1);									//사전거래사용여부
	memcpy(pst_midatca->OTP_CLI_VL, strCOTPNum, strCOTPNum.GetLength());			//고객입력OTP값 (모바일에서 조회해서 보여준다) //수동일때는 손가락입력	
	
	char* pdata = new char[SZ_COMHEADER + SZ_tagOTP_CERTREG + 1];
	memset(pdata, NULL, SZ_COMHEADER + SZ_tagOTP_CERTREG + 1);
	
	memcpy(pdata, pst_header, SZ_COMHEADER);
	memcpy((char*)&pdata[SZ_COMHEADER], pst_midatca, SZ_tagOTP_CERTREG);

	BOOL	rc;
	char*	sndB;
	int	size, sndL;
	
	size = SZ_tagOTP_CERTREG + SZ_COMHEADER;
	sndL = L_fmH + L_axisH + SZ_tagOTP_CERTREG + SZ_COMHEADER;
	sndB = new char[sndL];
	
	ZeroMemory(sndB, sndL);
	struct _fmH* fmH = (struct _fmH *)sndB;
	fmH->fmF[0] = fmF_FS;
	fmH->fmF[1] = fmF_FS;
	fmH->fmC  = fmC_SSM;
	fmH->ssM  = ssM_WS;
	fmH->stat = stat_WS;
	sprintf(fmH->datL, "%05d", L_axisH + size);
	
	struct _axisH* axisH = (struct _axisH *)&sndB[L_fmH];
	axisH->msgK = msgK_AXIS;
	axisH->winK = winK_NORM;
	axisH->trxK = TRKEY_OPTCERT;
	CopyMemory(axisH->trxC, "pmhoatca", sizeof(axisH->trxC));
	
	sprintf(axisH->datL, "%05d", size);
	
	CopyMemory(&sndB[L_fmH+L_axisH], pdata, size);

	if(m_sock == NULL)
	{
		AfxMessageBox("socket close 화면 다시 실행해주세요");
		return;
	}

	rc = m_sock->Write(sndB, sndL);
	
	if(rc)
		SetTimer(TM_RECEIVE, 2000, NULL);
	
	delete[] sndB;
	
	m_slog.Format("[QRCODE] SearchOTP_MP socket write[%d]", rc);
OutputDebugString(m_slog);
   
}


//MAP 호출
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
short CMainWnd::SearchOTP(LPCTSTR custnum) 
{
	m_oTPState = DF_OTPSTATE_SEARCH_OTP;
	CString custnumber;
	custnumber.Format("%s", custnum);  //고객번호
	custnumber.TrimRight();
	struct st_comheader* pst_header = new st_comheader;
	memset(pst_header, ' ' , sizeof(struct st_comheader));
	memcpy(pst_header->msgid, "0203", 4);
	
	if(GetMacAddr().IsEmpty())
	{
		m_slog.Format("[QRCODE] SendRegTranByRelay mac 추출 실패 ");
		OutputDebugString(m_slog);
	}
	memcpy(pst_header->uvalue, (LPSTR)(LPCTSTR)m_macaddr, sizeof(pst_header->uvalue));
	
	struct tagOTP_SEARCH* pst_midatca = new struct tagOTP_SEARCH;
	memset(pst_midatca, ' ' , sizeof(struct tagOTP_SEARCH));
	
	memcpy(pst_midatca->RQST_CHNL_DCD, "HTS", 3);
	memcpy(pst_midatca->CUST_NO, custnumber, custnumber.GetLength());					//고객번호
	
	char* pdata = new char[SZ_COMHEADER + SZ_tagOTP_SEARCH + 1];
	memset(pdata, NULL, SZ_COMHEADER + SZ_tagOTP_SEARCH + 1);
	
	memcpy(pdata, pst_header, SZ_COMHEADER);
	memcpy((char*)&pdata[SZ_COMHEADER], pst_midatca, SZ_tagOTP_SEARCH);
   
	//	CString strData(pdata, SZ_COMHEADER + SZ_tagOTP_SEARCH + 1);
	CString strData(pdata, SZ_COMHEADER + SZ_tagOTP_SEARCH );
	
	int nRet =SendTR(_T("piboatca"), NULL, strData , (BYTE)TRKEY_OPTSEARCH);
	delete pdata;
	
	return nRet;
}

short CMainWnd::CertOTP(LPCTSTR sCustNum, LPCTSTR spinNum)   //고객번호 , 고객인입력한pnumber
{
	m_strPinNumber.Format("%s", spinNum); m_strPinNumber.TrimRight();
	SearchOTP(sCustNum);
	return 1;
}

void CMainWnd::CertOTP_BP(CString sCustNum, CString spinNum)
{
	m_eRRcode.Empty();
	m_oTPsuccYN.Empty();
	m_oTPMaxErrCnt.Empty();
	m_oTPErrCnt.Empty();

	// TODO: Add your dispatch handler code here
	m_oTPState = DF_OTPSTATE_CERT_OTP;
	CString strCOTPNum;
	strCOTPNum.Format("%s", spinNum);  //사용자가 입력한 거래번호
	
	struct st_comheader* pst_header = new st_comheader;
	memset(pst_header, ' ' , sizeof(struct st_comheader));
	memcpy(pst_header->msgid, "0208", 4);
	
	if(GetMacAddr().IsEmpty())
	{
		m_slog.Format("[QRCODE] SendRegTranByRelay mac 추출 실패 ");
		OutputDebugString(m_slog);
	}
	memcpy(pst_header->uvalue, (LPSTR)(LPCTSTR)m_macaddr, sizeof(pst_header->uvalue));
	
	struct tagOTP_CERTREG* pst_midatca = new struct tagOTP_CERTREG;
	memset(pst_midatca, ' ' , sizeof(struct tagOTP_CERTREG));
	
	memcpy(pst_midatca->RQST_CHNL_DCD, "HTS", 3);
	memcpy(pst_midatca->MSB_VRSN_VL, "*****", 5);								    //라이브러리 버전정보
	memcpy(pst_midatca->CUST_NO, sCustNum, sCustNum.GetLength());			        //고객번호
	memcpy(pst_midatca->OTP_SEQ_NO, m_oTPSeqNo, m_oTPSeqNo.GetLength());			//otp일련번호  
	memcpy(pst_midatca->OTP_TRAN_NO, strCOTPNum, strCOTPNum.GetLength());			//otp거래번호 (모바일에서 조회해서 보여준다) //수동일때는 손가락입력	
	//memcpy(pst_midatca->PIN_DATA_CON, , );										//핀데이터내용	
	memcpy(pst_midatca->PRE_TRAN_USE_YN, "N", 1);									//사전거래사용여부
	memcpy(pst_midatca->OTP_CLI_VL, strCOTPNum, strCOTPNum.GetLength());			//고객입력OTP값
	
	char* pdata = new char[SZ_COMHEADER + SZ_tagOTP_CERTREG];
	memset(pdata, NULL, SZ_COMHEADER + SZ_tagOTP_CERTREG);
	
	memcpy(pdata, pst_header, SZ_COMHEADER);
	memcpy((char*)&pdata[SZ_COMHEADER], pst_midatca, SZ_tagOTP_CERTREG);
    
	CString strData(pdata, SZ_COMHEADER + SZ_tagOTP_CERTREG);
	
	int nRet =SendTR(_T("piboatca"), NULL, strData , (BYTE)TRKEY_OPTCERT);
	delete pdata;
	
	return ;
}

BOOL CMainWnd::SendTR(CString strName, BYTE type, CString strData, BYTE key)
{
	CString trData = "";
	
	struct _userTH udat;
	
	memset((void*)&udat, 0, sizeof(udat));	
	strcpy(udat.trc, strName);
	udat.stat = type | US_KEY;
	
//	if (m_bDLL)
	{
//		udat.key = (BYTE)key;//*/TRKEY_GROUP;
	}
//	else
	{
		udat.key = m_param.key;
		trData = (char)key;//*/TRKEY_GROUP;
		trData += m_param.name;
		trData += _T("\t");
	}

	trData += CString((char *)&udat, L_userTH);
	trData += strData;
	
	int nRet = m_pParent->SendMessage(WM_USER, MAKEWPARAM(invokeTRx, strData.GetLength()), (LPARAM)(LPCTSTR)trData);
	return nRet;
}

LRESULT CMainWnd::OnMessage(WPARAM wParam, LPARAM lParam)
{
	int len = 0;
	int key = 0;
	CString strlParam, strNameData;
	//TRACE("OnMessage: [%d]\n", LOBYTE(LOWORD(wParam)));
	switch(LOBYTE(LOWORD(wParam))) 
	{
		case DLL_INIT:
			{

			}
			break;
		case DLL_INB:
			{
			
			}
			break;

		case DLL_OUB:
			key = HIBYTE(LOWORD(wParam));
			
			if (HIWORD(wParam))
			{	
				len = HIWORD(wParam);
				strlParam = (char *)lParam;

				int key = HIBYTE(LOWORD(wParam));
			
			//	if (len >= 80 + SZ_tagOTP_RES_CERTREG) //OTP검증
				if(m_oTPState == DF_OTPSTATE_CERT_OTP)
				{

					CString ecode, certYN, errMaxcnt, errcnt;
					CString sResult;
					sResult.Format("%s", (char*)lParam);
					m_eRRcode.Format("%s", sResult.Left(6)); m_eRRcode.TrimRight();
					
					char* pdata = (char*)lParam;
					tagOTP_RES_CERTREG* pout = (tagOTP_RES_CERTREG*)&pdata[80];

					if(m_eRRcode == "000000")
					{
						m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_param.key, evOnClick)), (long)m_param.name.operator LPCTSTR());
					}
					else
					{
						CString strdata(pdata, 80);
						ecode.Format("%s", pout->ERR_CD); ecode.TrimRight();
						m_eRRMsg.Format("%s",  strdata.Left(80)); m_eRRMsg.TrimRight();
						m_oTPMaxErrCnt.Format("%s", pout->OTP_VRFC_MAX_EROR_ALWN_CNT); m_oTPMaxErrCnt.TrimRight();
						m_oTPErrCnt.Format("%s", pout->OTP_VRFC_EROR_CNT); m_oTPErrCnt.TrimRight();
						m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_param.key, evOnChange)), (long)m_param.name.operator LPCTSTR());
					}
				}
				else //OTP조회
				{	
					//tagOTP_RES_SEARCH* pout = (tagOTP_RES_SEARCH*)lParam;
					/*
					char        ERR_CD                    [6 + 1];     // 에러코드					 (필수       )  오류코드                         
					char        OTP_SEQ_NO		          [12 + 1];    // OTP일련번호                (필수       )                                   
					char        CUST_NO					  [20 + 1];    // 고객번호					 (필수       )                                   
					char        OTP_STTS_DCD	          [2 + 1];     // 10 : 발급,  30 : 폐기      (필수       )  (yyyyMMddHHmmsssss)              
					char        OTP_ISNC_TS		          [17 + 1];     // OTP발급일시               (필수       )  (yyyyMMddHHmmsssss)              
					char        OTP_LOCK_TS		          [17 + 1];     // OTP잠김일시               (필수       )  (yyyyMMddHHmmsssss)              
					char        OTP_DCRD_TS		          [17 + 1];     // OTP폐기일시               (필수       )  (yyyyMMddHHmmsssss)              
					char        VLTE_STTG_YMD	          [8  + 1];     // 유효기간시작년월일        (필수       )                
					char        VLTE_EXPY_YMD	          [8  + 1];     // 유효기간만료년월일        (필수       )                
					char        OTP_EXPY_GDNC_YN          [1  + 1];     // OTP만료공지여부           (필수       )                
					char        USR_CCTN_MCTL_ID          [200  + 1];   // 이용자접속기기ID          (필수       )                
					char        OTP_PIN_MAX_EROR_ALWN_CNT [3  + 1];     // OTP PIN최대오류허용횟수   (필수       )                
					char        OTP_PIN_EROR_CNT          [3  + 1];     // OTP PIN오류횟수           (필수       )                
					char        OTP_LOCK_YN               [1  + 1];     // OTP잠김여부               (필수       )                
					char        OTP_LAST_VRFC_TS          [17  + 1];     // OTP최종검증일시          (필수       )                
					char        VRFC_EROR_CNT             [3  + 1];     //검증오류횟수              (필수       )                
					*/

					CString sResult;
					sResult.Format("%s", (char*)lParam);
					m_eRRcode.Format("%s", sResult.Left(6)); m_eRRcode.TrimRight();

					char* pdata = (char*)lParam;
					tagOTP_RES_SEARCH* pout = (tagOTP_RES_SEARCH*)&pdata[80];
					if(m_eRRcode == "000000")
					{
						m_oTPSeqNo.Format("%s", pout->OTP_SEQ_NO); m_oTPSeqNo.TrimRight(); //OTP일련번호  //m_strClientNum
						m_strClientNum.Format("%s", pout->CUST_NO); m_strClientNum.TrimRight(); //고객번호
						m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_param.key, evOnClick)), (long)m_param.name.operator LPCTSTR());
						CertOTP_BP(m_strClientNum, m_strPinNumber);
					}	
					else
					{
						m_eRRMsg.Format("%s",  sResult.Left(80)); m_eRRMsg.TrimRight();
						m_eRRcode.Format("%s", pout->ERR_CD); m_eRRcode.TrimRight();
						m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_param.key, evOnChange)), (long)m_param.name.operator LPCTSTR());
					}					
				}
				
			}
			
			break;
		case DLL_ALERT:
			break;
		case DLL_TRIGGER:
			{
			

			}
			break;
		case DLL_DOMINO:
			{
			

			}
			break;
		case DLL_SETPAL:
			break;
		case DLL_GUIDE:
								
			break;
		case DLL_SETFONT:
		{
		
		}
		break;
	}
	return FALSE;
}

BSTR CMainWnd::GetCustNumber() 
{
	CString strResult;
	// TODO: Add your dispatch handler code here
	CWinApp* app = AfxGetApp();
	strResult = CString((LPCTSTR)(app->GetMainWnd())->SendMessage(WM_USER, 0x08));
	return strResult.AllocSysString();
}

void CMainWnd::dispatch(char* pBytes, int nBytes)
{
	struct	_axisH*	axisH;

	int isize = L_fmH;
	pBytes += L_fmH;
	nBytes -= L_fmH;
	axisH = (struct _axisH *)pBytes;
	pBytes += L_axisH;
	nBytes -= L_axisH;
	nBytes = min(nBytes, atoi(CString(axisH->datL, sizeof(axisH->datL))));
	CString ecode;

	switch(axisH->trxK)
	{
		case TRKEY_OPTSEARCH:   //OTP조회
		{
			/*
			char        ERR_CD                    [6 + 1];     // 에러코드					 (필수       )  오류코드                         
			char        OTP_SEQ_NO		          [12 + 1];    // OTP일련번호                (필수       )                                   
			char        CUST_NO					  [20 + 1];    // 고객번호					 (필수       )                                   
			char        OTP_STTS_DCD	          [2 + 1];     // 10 : 발급,  30 : 폐기      (필수       )  (yyyyMMddHHmmsssss)              
			char        OTP_ISNC_TS		          [17 + 1];     // OTP발급일시               (필수       )  (yyyyMMddHHmmsssss)              
			char        OTP_LOCK_TS		          [17 + 1];     // OTP잠김일시               (필수       )  (yyyyMMddHHmmsssss)              
			char        OTP_DCRD_TS		          [17 + 1];     // OTP폐기일시               (필수       )  (yyyyMMddHHmmsssss)              
			char        VLTE_STTG_YMD	          [8  + 1];     // 유효기간시작년월일        (필수       )                
			char        VLTE_EXPY_YMD	          [8  + 1];     // 유효기간만료년월일        (필수       )                
			char        OTP_EXPY_GDNC_YN          [1  + 1];     // OTP만료공지여부           (필수       )                
			char        USR_CCTN_MCTL_ID          [200  + 1];   // 이용자접속기기ID          (필수       )                
			char        OTP_PIN_MAX_EROR_ALWN_CNT [3  + 1];     // OTP PIN최대오류허용횟수   (필수       )                
			char        OTP_PIN_EROR_CNT          [3  + 1];     // OTP PIN오류횟수           (필수       )                
			char        OTP_LOCK_YN               [1  + 1];     // OTP잠김여부               (필수       )                
			char        OTP_LAST_VRFC_TS          [17  + 1];    // OTP최종검증일시           (필수       )                
	        char        VRFC_EROR_CNT             [3  + 1];     /* 검증오류횟수              (필수       )                
			*/
			tagOTP_RES_SEARCH* pout = (tagOTP_RES_SEARCH*)&pBytes[80];	
			m_eRRcode.Format("%s", pout->ERR_CD); m_eRRcode.TrimRight();
			if(m_eRRcode == "000000")
			{
				m_oTPSeqNo.Format("%s", pout->OTP_SEQ_NO); m_oTPSeqNo.TrimRight(); //OTP일련번호  //m_strClientNum
				m_strClientNum.Format("%s", pout->CUST_NO); m_strClientNum.TrimRight(); //고객번호
				m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_param.key, evOnClick)), (long)m_param.name.operator LPCTSTR());
				CertOTP_MP(m_oTPSeqNo, m_strPinNumber);
			}
			else
			{
				ecode.Format("OTP조회 오류 ecode = [%s]", pout->ERR_CD); ecode.TrimRight();
				m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_param.key, evOnChange)), (long)m_param.name.operator LPCTSTR());
			}
		}
		break;

		case TRKEY_OPTCERT:  //OTP검증
		{	
			tagOTP_RES_CERTREG* pout = (tagOTP_RES_CERTREG*)&pBytes[80];	
			m_eRRcode.Format("%s", pout->ERR_CD); m_eRRcode.TrimRight();
			m_oTPsuccYN.Format("%s", pout->OTP_VRFC_SUCC_YN); m_oTPsuccYN.TrimRight();
		
			if(m_eRRcode == "000000")
			{
				m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_param.key, evOnClick)), (long)m_param.name.operator LPCTSTR());
			}
			else
			{
				CString strdata(pBytes, 80);
				m_eRRMsg.Format("%s",  strdata.Left(80)); m_eRRMsg.TrimRight();
				m_oTPMaxErrCnt.Format("%s", pout->OTP_VRFC_MAX_EROR_ALWN_CNT); m_oTPMaxErrCnt.TrimRight();
				m_oTPErrCnt.Format("%s", pout->OTP_VRFC_EROR_CNT); m_oTPErrCnt.TrimRight();
				m_pParent->SendMessage(WM_USER, MAKEWPARAM(eventDLL, MAKEWORD(m_param.key, evOnChange)), (long)m_param.name.operator LPCTSTR());
			}

		}
		break;
		case DF_ST_SEARCHTRDNUM:  //인증거래번호조회 
			{
			
			}
		break;
		case DF_ST_VEFYLOGIN:  //로그인거래검증 
			{
				
			}
		break;
		case DF_ST_VEFYTRADE:  //금융거래검증 
			{
				
			}
		break;
	}
}

LONG CMainWnd::OnSockManage(WPARAM wParam, LPARAM lParam)
{
	CString slog;
	LONG ret = 0;
	switch (LOWORD(wParam))
	{
	case sm_CLOSE:
		m_slog.Format("[QRCODE][ctrl] OnSockManage sm_CLOSE ");
		OutputDebugString(m_slog);
		if (m_sock)
		{
			m_sock->Close();
			delete m_sock;
			m_sock = NULL;

			m_sock = new Csocket(this);
			if (m_sock->Open(m_sIP, atoi(m_sPort)))
			{
				m_slog.Format("[QRCODE] OnInitDialog connecting BP [%s][%s]", m_sIP, m_sPort);
				OutputDebugString(m_slog);
				SetTimer(TM_CONNECT, 2000, NULL);
			}	
		}
		break;	
	case sm_CONNECT:
		{
			KillTimer(TM_CONNECT);
			m_slog.Format("[QRCODE][ctrl] OnSockManage sm_CONNECT ");
			OutputDebugString(m_slog);
		}
		break;
	case sm_RECEIVE:
		KillTimer(TM_CONNECT);
		KillTimer(TM_RECEIVE);
		m_slog.Format("[QRCODE] OnSockManage sm_RECEIVE ");
		OutputDebugString(m_slog);
		dispatch((char *)lParam, (int)HIWORD(wParam));
		break;
	}
	
	return ret;	
}

void CMainWnd::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	switch(nIDEvent)
	{
		case TM_CONNECT:
			{
				KillTimer(nIDEvent);
				
				if (m_sock)
				{
					m_slog.Format("[QRCODE][ctrl] OnTimer TM_CONNECT ");
					OutputDebugString(m_slog);
					m_sock->Close();
					delete m_sock;
					m_sock = NULL;
				}
				
				m_slog.Format("[QRCODE][ctrl] 소켓생성이 안됨");
				OutputDebugString(m_slog);			
			}
			break;
		case TM_RECEIVE:
			{
				KillTimer(nIDEvent);
				if (m_sock)
				{
					m_slog.Format("[QRCODE][ctrl] OnTimer TM_RECEIVE ");
					OutputDebugString(m_slog);
					m_sock->Close();
					delete m_sock;
					m_sock = NULL;
				}
				
				m_slog.Format("[QRCODE][ctrl] tr응답이 안옴 %d초");
				OutputDebugString(m_slog);
			}
			break;
	}
	CWnd::OnTimer(nIDEvent);
}

void CMainWnd::OnDestroy() 
{
	CWnd::OnDestroy();
	
	// TODO: Add your message handler code here
	if (m_sock)
	{
		m_sock->Close();
		delete m_sock;
		m_sock = NULL;
	}
}

void CMainWnd::OnERRcodeChanged() 
{
	// TODO: Add notification handler code

}

void CMainWnd::OnOTPsuccYNChanged() 
{
	// TODO: Add notification handler code

}

void CMainWnd::OnOTPMaxErrCntChanged() 
{
	// TODO: Add notification handler code

}

void CMainWnd::OnOTPErrCntChanged() 
{
	// TODO: Add notification handler code

}

void CMainWnd::OnOTPStateChanged() 
{
	// TODO: Add notification handler code

}

void CMainWnd::OnOTPSeqNoChanged() 
{
	// TODO: Add notification handler code

}

void CMainWnd::OnERRMsgChanged() 
{
	// TODO: Add notification handler code

}


