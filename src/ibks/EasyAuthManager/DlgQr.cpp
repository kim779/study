// DlgQr.cpp : implementation file
//

#include "stdafx.h"
#include "cx_SimpleEasy.h"
#include "DlgQr.h"
#include "socket.h"
#include "EasySession.h"
#include "../h/axlog.h"

static CString QrLogDir()
{
	TCHAR exePath[MAX_PATH] = { 0, };
	GetModuleFileName(NULL, exePath, MAX_PATH);	// host exe (TestDlg.exe / axis.exe)
	CString dir(exePath);
	int pos = dir.ReverseFind('\\');
	if (pos != -1)
		dir = dir.Left(pos);
	dir += _T("\\ping");
	CreateDirectory(dir, NULL);
	return dir;
}

static void QrLogImpl(const char* func, int line, const char* fmt, ...)
{
	char buf[1024];
	va_list ap;
	va_start(ap, fmt);
	_vsnprintf_s(buf, sizeof(buf), _TRUNCATE, fmt, ap);
	va_end(ap);

	CString s;
	s.Format("[QRCODE][%s:%d] t=%lu %s", func, line, GetTickCount(), buf);
	OutputDebugString(s);
	axDiagLogImpl((LPCTSTR)QrLogDir(), (LPCTSTR)CTime::GetCurrentTime().Format(_T("easyauth_%Y%m%d.log")),
		func, line, _T("t=%lu %s"), GetTickCount(), buf);
}
#define QLOG(...)	QrLogImpl(__FUNCTION__, __LINE__, __VA_ARGS__)

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgQr dialog

#define DF_HEIGHT 405
#define DF_WEIGHT 540

#define DF_TYPE_LOGIN 1
#define DF_TYPE_ORDER 2

#define TM_QR		9876
#define	TM_CONNECT	9875
#define	TM_RECEIVE	9874
#define TM_CHECKREG 9873

#define TM_CHECKTIME 2000

#define REMAIN_TIME 180

#define DF_BTN_CLOSE 9001
#define DF_BTN_INIT 9002
#define DF_BTN_OTHER 9003

DlgQr::DlgQr(CWnd* pParent /*=NULL*/)
: CDialog(DlgQr::IDD, pParent)
{
	EnableAutomation();
	
	//{{AFX_DATA_INIT(DlgQr)
	// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_pParent = pParent;
	m_btnClose = NULL;
	m_btnInit =  NULL;
	m_btnOther = NULL;
	m_pPubkey =  NULL;
	m_sock    =  NULL;
	m_bChecking = false;
	m_pBmpMain = NULL;

	m_iMheight = (int)(DF_HEIGHT / 9);
	m_iMwidth  = (int)(DF_WEIGHT / 9);
	
	m_slog.Format("[QRCODE] constructor [%d][%d]", m_iMheight, m_iMwidth);
//	OutputDebugString(m_slog);
}

DlgQr::DlgQr(int type,CWnd* pParent /*=NULL*/)
	: CDialog(DlgQr::IDD, pParent)
{
	EnableAutomation();

	//{{AFX_DATA_INIT(DlgQr)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_pParent = pParent;
	m_btnClose = NULL;
	m_btnInit =  NULL;
	m_btnOther = NULL;
	m_pPubkey =  NULL;
	m_sock    =  NULL;
	m_bChecking = false;
	m_iType = type;
	
	m_iMheight = (int)(DF_HEIGHT / 9);
	m_iMwidth  = (int)(DF_WEIGHT / 9);
	
	m_slog.Format("[QRCODE] constructor1 [%d][%d]", m_iMheight, m_iMwidth);
//	OutputDebugString(m_slog);
}


void DlgQr::OnFinalRelease()
{
	// When the last reference for an automation object is released
	// OnFinalRelease is called.  The base class will automatically
	// deletes the object.  Add additional cleanup required for your
	// object before calling the base class.

	CDialog::OnFinalRelease();
}

void DlgQr::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgQr)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgQr, CDialog)
	//{{AFX_MSG_MAP(DlgQr)
	ON_WM_CLOSE()
	ON_WM_PAINT()
	ON_BN_CLICKED(DF_BTN_CLOSE, OnExit)
	ON_BN_CLICKED(DF_BTN_INIT, OnQRInit)  
	ON_BN_CLICKED(DF_BTN_OTHER, OnQROther)
	ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_USER + 12, OnSockManage)
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(DlgQr, CDialog)
	//{{AFX_DISPATCH_MAP(DlgQr)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_DISPATCH_MAP
END_DISPATCH_MAP()

// Note: we add support for IID_IDlgQr to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .ODL file.

// {D3BD38F3-216F-477C-8BC7-EB07412CB9B9}
static const IID IID_IDlgQr =
{ 0xd3bd38f3, 0x216f, 0x477c, { 0x8b, 0xc7, 0xeb, 0x7, 0x41, 0x2c, 0xb9, 0xb9 } };

BEGIN_INTERFACE_MAP(DlgQr, CDialog)
	INTERFACE_PART(DlgQr, IID_IDlgQr, Dispatch)
END_INTERFACE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgQr message handlers

BOOL DlgQr::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_slog.Format("[QRCODE] -------- [%d]", m_iType);
//		OutputDebugString(m_slog);
	if(m_iType == DF_TYPE_LOGIN)  //로그인창에서 띄울경우 위치 보정
	{
		CRect rec;
		m_pParent->GetWindowRect(rec);
		m_slog.Format("[QRCODE] -------- [%d][%d][%d][%d]", rec.left, rec.top, rec.right, rec.bottom);
//		OutputDebugString(m_slog);
		//	ClientToScreen(rec);
		m_slog.Format("[QRCODE] -------- [%d][%d][%d][%d]", rec.left, rec.top, rec.right, rec.bottom);
//		OutputDebugString(m_slog);
		::SetWindowPos(m_hWnd, HWND_TOPMOST, rec.left + 50, rec.top, 0, 0, SWP_SHOWWINDOW);
	}

	((CWnd*)GetDlgItem(IDOK))->ShowWindow(SW_HIDE);
	((CWnd*)GetDlgItem(IDCANCEL))->ShowWindow(SW_HIDE);
	// TODO: Add extra initialization here
	CRuntimeClass *pRClass = RUNTIME_CLASS(CAxBrowser);
	m_pBrowser = (CAxBrowser*)pRClass->CreateObject();
	memset(m_pdata, 0x00, 2048);

	if(m_sock)
	{
		m_sock->Close();
		delete m_sock;
		m_sock = NULL;
	}
	
	CString sip, sport, slog;
	m_sock = new Csocket(this);
	m_sIP.Trim();
	m_sPort.Trim();

	m_bChecking = false;

	if (m_sIP.IsEmpty() || m_sPort.IsEmpty() || atoi(m_sPort) <= 0)
	{
		m_sIP = "211.255.204.104";			 //BP서버에서 한다.   <- keep existing value
		m_sPort = "15201";                      // <- keep existing value
		QLOG("STEP0 ip/port not given, use default BP");
	}

	if (m_sock->Open(m_sIP, atoi(m_sPort)))
	{
		QLOG("STEP0 connecting [%s][%s] root=[%s]", (LPCTSTR)m_sIP, (LPCTSTR)m_sPort, (LPCTSTR)m_strpath);
		SetTimer(TM_CONNECT, 2000, NULL);
	}
	else
	{
		QLOG("STEP0 FAIL socket open err=[%d]", GetLastError());
		delete m_sock;
		m_sock = NULL;
		CDialog::OnCancel();
	}

	m_rcQR = CRect(50, m_iMheight*3, 180, m_iMheight*3 + 130);
	m_rcEnum = m_rcQR;
	m_rcEnum.OffsetRect(DF_WEIGHT/2 + m_iMwidth/2, -(m_iMheight/2));
	if(m_pBrowser->Create(NULL, NULL, WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS, m_rcQR, this, 9753))
	{
		CRect wrec, crec;
		GetWindowRect(wrec);
		MoveWindow(CRect(wrec.left, wrec.top, wrec.left + DF_WEIGHT, wrec.top + DF_HEIGHT), false);
		m_pBrowser->ShowWindow(SW_HIDE);
		initFont();
		initbutton();
		initBitmap();
		
		SetTimer(TM_QR, 1000, NULL);
		m_iRemainTime = REMAIN_TIME;
		m_strRemainTime = "3:00";
		
		if(!m_pPubkey)
			m_pPubkey = new PUCHAR[1024];
		
	}	
	else
	{
		m_slog.Format("[QRCODE] OnInitDialog m_pBrowser create fail\n");
		OutputDebugString(m_slog);
	}

	Invalidate();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DlgQr::OnClose() 
{
	if (m_pPubkey)
	{
		delete[] m_pPubkey;
		m_pPubkey = NULL;
	}
	if (m_sock)
		delete m_sock; m_sock = NULL;

	if (m_pBrowser)
	{
		if (m_pBrowser->GetSafeHwnd())
			m_pBrowser->DestroyWindow();	// CHtmlView deletes itself in PostNcDestroy
		else
			delete m_pBrowser;
		m_pBrowser = NULL;
	}
	CDialog::OnClose();
}

CShapeButton* DlgQr::CreateShapeButton(UINT buttonID, const char* bmpFileName, CRect rc)
{
	CShapeButton* btn = new CShapeButton;
	btn->Create("", WS_CHILD | WS_VISIBLE, rc, this, buttonID);
	btn->SetImgBitmap(bmpFileName, 2);
	
	return btn;
}
//	dc.DrawText("다른인증방법선택 >", CRect(m_iMwidth * 6, m_iMheight * 8, m_iMwidth * 9, m_iMheight * 9), DT_CENTER);
void DlgQr::initbutton()
{
	CString imagepath;
	imagepath.Format("%s\\%s\\%s", m_strpath, "image", "NEW_LOGIN_BTN_CANCEL.bmp");
	m_btnClose = CreateShapeButton(DF_BTN_CLOSE,  imagepath , CRect(DF_WEIGHT - 26 , 5, DF_WEIGHT - 5, 16));

	imagepath.Format("%s\\%s\\%s", m_strpath, "image", "NEW_QR_INIT.bmp");
	m_btnInit = CreateShapeButton(DF_BTN_INIT,  imagepath , CRect(DF_WEIGHT / 3, m_iMheight * 7 + (m_iMheight/4), DF_WEIGHT / 3 + (m_iMwidth * 3), m_iMheight * 8 + (m_iMheight/4)));

	imagepath.Format("%s\\%s\\%s", m_strpath, "image", "NEW_QR_OTHER.bmp");
//	m_btnOther = CreateShapeButton(DF_BTN_OTHER,  imagepath , CRect(m_iMwidth * 6 + (m_iMwidth/3), m_iMheight * 8, m_iMwidth * 9 + (m_iMwidth/3) - 105, m_iMheight * 9));
	m_btnOther = CreateShapeButton(DF_BTN_OTHER,  imagepath , CRect(m_iMwidth * 5 + (m_iMwidth/2) + 25, m_iMheight * 8 + 5, m_iMwidth * 5 + (m_iMwidth/2) + 100, m_iMheight * 9 + 5));
//	m_btnOther->ShowWindow(SW_HIDE);

	m_slog.Format("[QRCODE] initbutton [%d][%d]", DF_WEIGHT / 3, DF_WEIGHT / 3 + (m_iMwidth * 3));
	OutputDebugString(m_slog);
}

void DlgQr::initBitmap()
{
	m_pBmpMain = LoadBitmapFromFile("EVENT09.BMP");
}

CBitmap* DlgQr::LoadBitmapFromFile(const char* bmpName)
{
	HBITMAP hBitmap;
	CString fileName;
	
	
	CString path(bmpName);
	path.MakeUpper();
	fileName.Format("%s\\%s\\%s", m_strpath, "image", path);
	
	CString stmp;
	stmp.Format("[CTestInfoDlg] LoadFileBitmap %s", fileName);
	OutputDebugString(stmp);	
	
	hBitmap = (HBITMAP)::LoadImage(AfxGetInstanceHandle(), fileName, 
		IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION);
	if (hBitmap)
	{
		//TRACE("Loaded File Bitmap NAME = %s\n", bmpName);
		TRACE("SUCCESS !!!!! = %s\n", bmpName);
		CBitmap* bmp = new CBitmap;
		bmp->Attach(hBitmap);
		
		return bmp;
	}
	else
	{
		//TRACE("Load Failed Bitmap NAME = %s\n", bmpName);
		TRACE("FAIL!!!!! = %s\n", bmpName);
		OutputDebugString("[CTestInfoDlg] LoadFileBitmap fail");
	}
	return NULL;
}

void DlgQr::initFont()
{
	CString fontName;
	fontName = "고딕";
	
	lbFont.CreateFont(35, 0, 0, 0, FW_BOLD, FALSE,
		false, false, HANGEUL_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
		DEFAULT_PITCH | FF_DONTCARE, fontName);
	
	bFont.CreateFont(14, 0, 0, 0, FW_BOLD, FALSE,
		false, false, HANGEUL_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
		DEFAULT_PITCH | FF_DONTCARE, fontName);
	
	mFont.CreateFont(25, 0, 0, 0, FW_BOLD, FALSE,
		false, false, HANGEUL_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
		DEFAULT_PITCH | FF_DONTCARE, fontName);
	
	int fontS = 90;
	sFont.CreatePointFont(fontS, fontName);
}

void DlgQr::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	CRect rec;
	GetClientRect(&rec);
	dc.FillSolidRect(rec, RGB(255,255,255));  //바탕
	
	CFont *pOldFont;
	
	pOldFont = (CFont*)dc.SelectObject(&bFont);
	dc.DrawText("\r\n\r\nIBK FARM앱을 통해 간편인증 진행해 주십시요.", CRect(0, 0, DF_WEIGHT, m_iMheight), DT_CENTER);

	/*	
	dc.DrawText("\r\n\r\nIBK FARM앱을 통해 QR코드스캔 또는 인증번호를 입력해 주세요.", CRect(0, 0, DF_WEIGHT, m_iMheight), DT_CENTER);
	dc.DrawText("\r\n    QR스캔", CRect(0, m_iMheight * 2, m_iMwidth * 3, m_iMheight * 3), DT_CENTER);
	dc.DrawText("\r\n    인증번호", CRect(m_iMwidth * 6, m_iMheight * 2, m_iMwidth * 9, m_iMheight * 3), DT_LEFT);
	dc.DrawText("\r\nOR", CRect(m_iMwidth * 3, m_iMheight * 4, m_iMwidth * 6, m_iMheight * 5), DT_CENTER);	
	
	if(m_strEasyTrdNum.GetLength() >= 6)
	{
		dc.SelectObject(&lbFont);
		dc.DrawText("\r\n" + m_strEasyTrdNum.Left(3) + "\r\n" + m_strEasyTrdNum.Mid(3, m_strEasyTrdNum.GetLength() - 3), m_rcEnum, DT_CENTER);	
	}
	
	dc.SelectObject(&sFont);
	dc.DrawText("\r\n(IBK FARM -> 인증센터 -> PC인증)", CRect(0, m_iMheight , DF_WEIGHT, m_iMheight * 2), DT_CENTER);
	*/
	dc.DrawText("\r\n\r\n인증유효시간", CRect(m_iMwidth * 3 , m_iMheight * 6 - (m_iMheight/2), m_iMwidth * 6, m_iMheight * 7 - (m_iMheight/3)), DT_CENTER);
	
	
	dc.SelectObject(mFont);
	dc.DrawText("\r\n" + m_strRemainTime, CRect(m_iMwidth * 3, m_iMheight * 6 , m_iMwidth * 6, m_iMheight * 7 + (m_iMheight/4)), DT_CENTER);	
	//	dc.DrawText("다른인증방법선택 >", CRect(m_iMwidth * 6, m_iMheight * 8, m_iMwidth * 9, m_iMheight * 9), DT_CENTER);
	
	// Do not call CDialog::OnPaint() for painting messages
	
	dc.SelectObject(pOldFont);

	if (m_pBmpMain)		// image\EVENT09.BMP missing -> skip, do not crash
	{
		CDC mdc;
		mdc.CreateCompatibleDC(&dc);
		BITMAP bm;
		m_pBmpMain->GetBitmap(&bm);
		CBitmap* oldBmp = mdc.SelectObject(m_pBmpMain);
		dc.StretchBlt(rec.Width() / 6, m_iMheight, rec.Width() - (rec.Width() / 6 * 2), m_iMheight * 6 - (m_iMheight / 2), &mdc, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);
		mdc.SelectObject(oldBmp);
	}

	CPen	*sPen;
	CPen	cPen(PS_SOLID, 2, RGB(0,0,0));
	sPen = dc.SelectObject(&cPen);
	
	dc.MoveTo(rec.left, rec.top);
	dc.LineTo(rec.left, rec.bottom);

	dc.MoveTo(rec.left, rec.bottom);
	dc.LineTo(rec.right, rec.bottom);

	dc.MoveTo(rec.right, rec.bottom);
	dc.LineTo(rec.right, rec.top);

	dc.MoveTo(rec.right, rec.top);
	dc.LineTo(rec.left, rec.top);

	dc.SelectObject(sPen);

	// Do not call CDialog::OnPaint() for painting messages
}

void DlgQr::OnQROther()
{
	if(IDOK == MessageBox("PC인증이 실행중입니다 \r\nPC인증을 취소하시겠습니까?", "확인", MB_OKCANCEL | MB_ICONQUESTION))
	{
//		memset(m_pdata, 0x00, 2048);
//		memcpy((char*)&m_pdata[0], "0" , 1);
m_slog.Format("[QRCODE] OnQROther [%100s]", m_pdata);
OutputDebugString(m_slog);
		EndDialog(IDCANCEL);
//		OnExit();
	}
}

void DlgQr::OnQRInit()
{
	QLOG("OnQRInit (init button)");
	RestartAuth();

}

void DlgQr::OnExit() 
{
	//m_pdata

//	memset(m_pdata, 0x00, 2048);
//	memcpy((char*)&m_pdata[0], "0" , 1);

m_slog.Format("[QRCODE] OnExit [%100s]", m_pdata);
OutputDebugString(m_slog);

	OnCancel();
	//PostMessage(WM_CLOSE, 0,0);
}

void DlgQr::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	switch(nIDEvent)
	{
	case TM_QR:
		{
			m_iRemainTime -= 1;
			m_strRemainTime.Format("%d:%02d", m_iRemainTime/60,m_iRemainTime%60);
			InvalidateRect(CRect(m_iMwidth * 3, m_iMheight * 6, m_iMwidth * 6, m_iMheight * 7 + (m_iMheight/4)));
			if (m_iRemainTime <= 0)
				FailAuth("인증유효시간이 초과하였습니다.");

		}
		break;
	case TM_CONNECT:
		{
			KillTimer(nIDEvent);
			
			if (m_sock)
			{
				m_sock->Close();
				delete m_sock;
				m_sock = NULL;
			}
			
			QLOG("STEP0 FAIL connect timeout 2s (no sm_CONNECT)");
			FailAuth("서버에 연결할 수 없습니다.");

		}
		break;
	case TM_RECEIVE:
		{
			KillTimer(nIDEvent);
			if (m_sock)
			{
				m_sock->Close();
				delete m_sock;
				m_sock = NULL;
			}
			
			QLOG("FAIL no reply in 2s (TM_RECEIVE)");
			FailAuth("서버 응답이 없습니다.");

		}
		break;
	case TM_CHECKREG:
		{
			QLOG("STEP3 poll timer");
			SendtagINQUIRYREG();
		}
		break;





	}
	CDialog::OnTimer(nIDEvent);
}

int DlgQr::getPubkey(PUCHAR* pdata)
{
	// key pair is kept in CEasySession (not cleaned up here) for later signing
	// pdata buffer = m_pPubkey = new PUCHAR[1024] -> 4096 bytes on 32bit
	const int size = CEasySession::Get().NewKey((char*)pdata, 1024 * sizeof(PUCHAR));
	if (size <= 0)
		QLOG("STEP1 getPubkey FAIL");
	return size > 0 ? size : 0;
}

void DlgQr::dispatch(char* pBytes, int nBytes)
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
		case DF_ST_TAGREG:   //서명원문등록
		{
			st_OUT_tagREG_PRE* pout = (st_OUT_tagREG_PRE*)&pBytes[80];
			ecode.Format("%s", pout->ERR_CD); ecode.TrimRight();
			QLOG("STEP1 0801 reply ecode=[%s]", (LPCTSTR)ecode);

			m_slog.Format("[QRCODE] dispatch DF_ST_TAGREG(서명원문등록) ecode=[%s] ", ecode);
			OutputDebugString(m_slog);
			
			if (ecode == "000000")
			{
				m_strTrdNum.Format("%s", pout->REL_TRAN_NO); m_strTrdNum.TrimRight();
				m_strEasyTrdNum.Format("%s", pout->REL_TRAN_EASY_NO); m_strEasyTrdNum.TrimRight();
				m_slog.Format("[QRCODE] dispatch(서명원문등록) DF_ST_TAGREG [%s][%s] ", m_strTrdNum, m_strEasyTrdNum);
				OutputDebugString(m_slog);
				QLOG("STEP2 QR show trdNo=[%s] easyNo=[%s]", (LPCTSTR)m_strTrdNum, (LPCTSTR)m_strEasyTrdNum);
				ShowQRcode(m_strEasyTrdNum);

				SendtagINQUIRYREG();
				Invalidate();
			}
			else
				QLOG("STEP1 0801 FAIL ecode=[%s]", (LPCTSTR)ecode);
		}
		break;

		case DF_ST_CHKREG:
		{
			tagINQUIRY_REG_TRAN_BY_RELAY_RES* pout = (tagINQUIRY_REG_TRAN_BY_RELAY_RES*)&pBytes[80];
			ecode.Format("%s", pout->ERR_CD); ecode.TrimRight();
		
			CString regYB;  //서명메시지 등록여부
			if(ecode == "000000")
			{
					regYB.Format("%s", pout->REG_TRAN_YN); regYB.TrimRight();
m_slog.Format("[QRCODE] dispatch DF_ST_CHKREG(서명메시지 등록여부) [%s]",regYB);
OutputDebugString(m_slog);
QLOG("STEP3 0805 reply regYN=[%s] type=[%.2s] bio=[%.2s]/[%.1s]", (LPCTSTR)regYB,
	pout->CRTC_PTRN_DCD, pout->BIO_CRTC_DCD, pout->BIO_CRTC_SUCC_YN);
					if(regYB == "Y")  //test
					{	
						KillTimer(TM_CHECKREG);
						SendSrhAuthTrdnum();   //인증거래번호조회
					}
			}
			else
			{
				QLOG("STEP3 0805 FAIL ecode=[%s] lastErr=[%.6s]", (LPCTSTR)ecode, pout->LAST_ERR_CD);
				CString why;
				why.Format("인증 상태 조회 중 오류가 발생했습니다. (%s)", (LPCTSTR)ecode);
				FailAuth(why);
			}

		}
		break;
		case DF_ST_SEARCHTRDNUM:  //인증거래번호조회 
			{
				CString ecode;
				CString CRTCtypecode;
				INQUIRY_AUTH_TRAN_NO_BY_RELAY_RES* pout = (INQUIRY_AUTH_TRAN_NO_BY_RELAY_RES*)&pBytes[80];
				ecode.Format("%s", pout->ERR_CD);

m_slog.Format("[QRCODE] 인증거래번호조회 ecod=[%s]", ecode);
OutputDebugString(m_slog);
			//	SendLoginconfirm();  //test
				if(ecode == "000000")
				{
					m_strAutTrdNum.Format("%s", pout->AUTH_TRAN_NO); m_strAutTrdNum.TrimRight();
m_slog.Format("[QRCODE] 인증거래번호조회 [%s]", m_strAutTrdNum);
OutputDebugString(m_slog);
QLOG("STEP4 0806 reply authNo=[%s]", (LPCTSTR)m_strAutTrdNum);

					SendLoginconfirm();
				}
				else
				{
					QLOG("STEP4 0806 FAIL ecode=[%s]", (LPCTSTR)ecode);
					CString why;
					why.Format("인증번호 조회 중 오류가 발생했습니다. (%s)", (LPCTSTR)ecode);
					FailAuth(why);
				}


			}
		break;
		case DF_ST_VEFYLOGIN:  //로그인거래검증 
			{
				CString ecode;
				CString checkYB;
				VERIFY_LOGIN_TRAN_BY_RELAY_RES* pout = (VERIFY_LOGIN_TRAN_BY_RELAY_RES*)&pBytes[80];
				ecode.Format("%s", pout->ERR_CD); ecode.TrimRight();
				checkYB.Format("%s", pout->VRFC_SUCC_YN); checkYB.TrimRight();
				QLOG("STEP5 0807 reply ecode=[%s] succYN=[%s] custLen=%d keyLen=%d", (LPCTSTR)ecode, (LPCTSTR)checkYB,
					(int)strnlen(pout->CUST_NO, sizeof(pout->CUST_NO)), (int)strnlen(pout->CPRS_PUB_KEY, sizeof(pout->CPRS_PUB_KEY)));
m_slog.Format("[QRCODE]로그인거래검증 [%s][%s][%s]", ecode, m_strClientNum, m_strPbuKey);
OutputDebugString(m_slog);

				if(ecode == "000000" && checkYB == "Y")
				{
					m_strClientNum.Format("%s", pout->CUST_NO); m_strClientNum.TrimRight();	
					m_strPbuKey.Format("%s", pout->CPRS_PUB_KEY); m_strPbuKey.TrimRight();
					CEasySession::Get().SetLogin(m_strClientNum, m_strPbuKey, m_strTrdNum, m_strEasyTrdNum, m_strAutTrdNum);
                    //축약서명로그인거래검증까지 끝난뒤 로그인 
					OnOK();
				}
				else
				{
					QLOG("STEP5 0807 FAIL ecode=[%s] succYN=[%s]", (LPCTSTR)ecode, (LPCTSTR)checkYB);
					CString why;
					why.Format("로그인 인증 검증에 실패했습니다. (%s)", (LPCTSTR)ecode);
					FailAuth(why);
				}
			}
		break;
		case DF_ST_VEFYTRADE:  //금융거래검증 
			{
				CString ecode;
				CString checkYB;
				VERIFY_TRAN_BY_RELAY_RES* pout = (VERIFY_TRAN_BY_RELAY_RES*)&pBytes[80];
				ecode.Format("%s", pout->ERR_CD); ecode.TrimRight();	
				checkYB.Format("%s", pout->VRFC_SUCC_YN); checkYB.TrimRight();
				if(ecode == "000000" && checkYB == "Y")
				{
					m_strClientNum.Format("%s", pout->CUST_NO); m_strClientNum.TrimRight();	
m_slog.Format("[QRCODE]금융거래검증 [%s]", m_strClientNum);
OutputDebugString(m_slog);
					OnOK();
				}
				else
					memset(m_pdata, 0x00, 2048);  //test
			}
		break;
	}
}

void DlgQr::ShowQRcode(CString strEnum) 
{
	//QRCODE 파일에 등록시 내려받은 거래번호입력
	CString spath;
	//	spath = "test.html"; 
	//spath.Format("%s\\%s\\%s", Axis::home, "TAB", "QRCODE_TEST.HTML"); m_strpath
	spath.Format("%s\\%s\\%s", m_strpath, "TAB", "QRCODE_TEST.HTML");
	
	m_slog.Format("[QRCODE] ShowQRcode spath [%s] ", spath);
	OutputDebugString(m_slog);

	CFile fileB;
	if(!fileB.Open(spath, CFile::modeRead))
	{
		int ierr = GetLastError();
		m_slog.Format("[QRCODE]ShowQRcode.1  [%s] open error [%d] ", spath, GetLastError());
		OutputDebugString(m_slog);
		return ;
	}
				
	int len = fileB.GetLength();
	
	char* pdata = new char[len+ 1];
	memset(pdata, 0x00, len + 1);
	fileB.Read(pdata, len);
	
	CString strdata;
	strdata.Format("%s", pdata);
	delete[] pdata;

	fileB.Close();
	
	strdata.Replace("replacenum", strEnum);
	
	CFile file;
	CString szFile;
	//szFile.Format("%s\\%s\\%s", Axis::home, "TAB", "QRCODE.html");
	szFile.Format("%s\\%s\\%s", m_strpath, "TAB", "QRCODE.html");

	if(!file.Open(szFile, CFile::modeWrite|CFile::modeCreate))
	{
		m_slog.Format("[QRCODE]ShowQRcode.2  [%s] open error [%d] ", szFile, GetLastError());
		OutputDebugString(m_slog);
		return ;
	}					
	file.Write((LPSTR)(LPCTSTR)strdata, strdata.GetLength());
	file.Close();
	
	m_pBrowser->Navigate2("file:///" + szFile);
	m_pBrowser->ShowScrollBar(SB_BOTH, FALSE);
	m_pBrowser->ShowWindow(SW_SHOW);
	m_slog.Format("[QRCODE]ShowQRcode.3  navigate [%s]", "file:///" + szFile);
	OutputDebugString(m_slog);
}

LONG DlgQr::OnSockManage(WPARAM wParam, LPARAM lParam)
{
	CString slog;
	LONG ret = 0;
	switch (LOWORD(wParam))
	{
		case sm_CLOSE:
			m_slog.Format("[QRCODE] OnSockManage sm_CLOSE ");
			OutputDebugString(m_slog);
			if (m_sock)
			{
				m_sock->Close();
				delete m_sock;
				m_sock = NULL;
			}
			break;	
		case sm_CONNECT:
			{
				KillTimer(TM_CONNECT);
				m_slog.Format("[QRCODE] OnSockManage sm_CONNECT ");
		//		OutputDebugString(m_slog);
				SendRegTranByRelay();  //서명원문등록
			}
			break;
		case sm_RECEIVE:
			KillTimer(TM_CONNECT);
			KillTimer(TM_RECEIVE);
			m_slog.Format("[QRCODE] OnSockManage sm_RECEIVE ");
	//		OutputDebugString(m_slog);
			dispatch((char *)lParam, (int)HIWORD(wParam));
			break;
	}
	
	return ret;	
}



CString DlgQr::GetMacAddr()
{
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

void DlgQr::SendRegTranByRelay()   //서명메시지등록 
{
	m_strTrdNum.Empty();
	m_strEasyTrdNum.Empty();

	struct st_comheader* pst_header = new st_comheader;	
	memset(pst_header, ' ' , sizeof(struct st_comheader));
	memcpy(pst_header->msgid, "0801", 4);

	if(GetMacAddr().IsEmpty())
	{
		m_slog.Format("[QRCODE] SendRegTranByRelay mac 추출 실패 ");
		OutputDebugString(m_slog);
	}

m_slog.Format("[QRCODE] SendRegTranByRelay mac=[%s]", m_macaddr);
OutputDebugString(m_slog);

	memcpy(pst_header->uvalue, m_macaddr, m_macaddr.GetLength());
	struct st_tagREG_PRE* pst_midatca = new struct st_tagREG_PRE;
	memset(pst_midatca, ' ' , sizeof(struct st_tagREG_PRE));

	memcpy(pst_midatca->rqst_CHNL_DCD, "HTS", 3);   //채널구분(임의로)
	memcpy(pst_midatca->tran_LGN_YN, "Y", 1);       //로그인 여부(주문 , 로그인)

	memset(m_pPubkey, NULL, 1024);
	int ipkeysize = getPubkey(m_pPubkey);           //공개키
	QLOG("STEP1 0801 pubkeyLen=%d mac=[%s]", ipkeysize, (LPCTSTR)m_macaddr);

	memcpy(pst_midatca->cprs_pubkey, m_pPubkey, ipkeysize * 2);  //공개키
	memcpy(pst_midatca->tran_elsg_ontt_con, "IBKs", 4);			 //서명원문(임의로)

	char* pdata = new char[SZ_COMHEADER + SZ_TAGREGPRE];
	memset(pdata, NULL, SZ_COMHEADER + SZ_TAGREGPRE);

	memcpy(pdata, pst_header, SZ_COMHEADER);
	memcpy((char*)&pdata[SZ_COMHEADER], pst_midatca, SZ_TAGREGPRE);

	BOOL	rc;
	char*	sndB;
	int	size, sndL;

	size = SZ_TAGREGPRE + SZ_COMHEADER;
	sndL = L_fmH + L_axisH + SZ_TAGREGPRE + SZ_COMHEADER;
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
	axisH->trxK = DF_ST_TAGREG;
	CopyMemory(axisH->trxC, "piborely", sizeof(axisH->trxC));

	sprintf(axisH->datL, "%05d", size);
	
	CopyMemory(&sndB[L_fmH+L_axisH], pdata, size);
	rc = SendRelay(sndB, sndL, DF_ST_TAGREG, "STEP1 0801");


	if(rc)
		SetTimer(TM_RECEIVE, 2000, NULL);

	delete[] sndB;
	delete pst_header;
	delete pst_midatca;
	delete[] pdata;

	m_slog.Format("[QRCODE] SendRegTranByRelay socket write[%d]", rc);
OutputDebugString(m_slog);
}	

void DlgQr::SendtagINQUIRYREG() //서명등록여부조회 //주기적으로 계속조회한다
{
	struct st_comheader* pst_header = new st_comheader;
	memset(pst_header, ' ' , sizeof(struct st_comheader));
	memcpy(pst_header->msgid, "0805", 4);
	
	if(GetMacAddr().IsEmpty())
	{
		m_slog.Format("[QRCODE] SendRegTranByRelay mac 추출 실패 ");
		OutputDebugString(m_slog);
	}
	memcpy(pst_header->uvalue, m_macaddr, m_macaddr.GetLength());
	
	int isize = sizeof(INQUIRY_REG_TRAN_BY_RELAY_REQ);
	INQUIRY_REG_TRAN_BY_RELAY_REQ* pst_midatca = new INQUIRY_REG_TRAN_BY_RELAY_REQ;
	memset(pst_midatca, ' ' , sizeof(INQUIRY_REG_TRAN_BY_RELAY_REQ));
	
	memcpy(pst_midatca->RQST_CHNL_DCD, "HTS", 3);											//m_strTrdNum m_strEasyTrdNum
	memcpy(pst_midatca->REL_TRAN_NO, m_strTrdNum, m_strTrdNum.GetLength());					//연계거래번호
	memcpy(pst_midatca->REL_TRAN_EASY_NO, m_strEasyTrdNum, m_strEasyTrdNum.GetLength());    //연계간편인증번호
	
	char* pdata = new char[SZ_COMHEADER + SZ_INQUIRY_REG_TRAN_BY_RELAY_REQ ];
	memset(pdata, 0x00, SZ_COMHEADER + SZ_INQUIRY_REG_TRAN_BY_RELAY_REQ );
	
	memcpy(pdata, pst_header, SZ_COMHEADER);
	memcpy((char*)&pdata[SZ_COMHEADER], pst_midatca, SZ_INQUIRY_REG_TRAN_BY_RELAY_REQ);
	
	BOOL	rc;
	char*	sndB;
	int	size, sndL;
	
	size = SZ_INQUIRY_REG_TRAN_BY_RELAY_REQ + SZ_COMHEADER;
	sndL = L_fmH + L_axisH + SZ_INQUIRY_REG_TRAN_BY_RELAY_REQ + SZ_COMHEADER;
	sndB = new char[sndL];
	
	ZeroMemory(sndB, sndL);
	//memset(sndB, ' ', sndL);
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
	axisH->trxK = DF_ST_CHKREG;
	CopyMemory(axisH->trxC, "piborely", sizeof(axisH->trxC));
	
	sprintf(axisH->datL, "%05d", size);
	
	CopyMemory(&sndB[L_fmH+L_axisH], pdata, size);
	rc = SendRelay(sndB, sndL, DF_ST_CHKREG, "STEP3 0805");

m_slog.Format("[QRCODE] SendtagINQUIRYREG send [%d]", sndL);
OutputDebugString(m_slog);
	if(!m_bChecking && rc)
	{
m_slog.Format("[QRCODE] SendtagINQUIRYREG settimer");
OutputDebugString(m_slog);
		m_bChecking = true;
		KillTimer(TM_CHECKREG);
		SetTimer(TM_CHECKREG, TM_CHECKTIME, NULL);
	}
	
	delete[] sndB;
	delete pst_header;
	delete pst_midatca;
	delete[] pdata;

}

void DlgQr::SendSrhAuthTrdnum()  //직전 인증 성공한 인증거래번호를 조회
{
m_slog.Format("[QRCODE] SendSrhAuthTrdnum ");
OutputDebugString(m_slog);

	struct st_comheader* pst_header = new st_comheader;
	memset(pst_header, ' ' , sizeof(struct st_comheader));
	memcpy(pst_header->msgid, "0806", 4);
	
	if(GetMacAddr().IsEmpty())
	{
		m_slog.Format("[QRCODE] SendRegTranByRelay mac 추출 실패 ");
		OutputDebugString(m_slog);
	}
	memcpy(pst_header->uvalue, m_macaddr, m_macaddr.GetLength());
	
	//	int isize = sizeof(INQUIRY_AUTH_TRAN_NO_BY_RELAY_REQ);
	INQUIRY_AUTH_TRAN_NO_BY_RELAY_REQ* pst_midatca = new INQUIRY_AUTH_TRAN_NO_BY_RELAY_REQ;
	memset(pst_midatca, ' ' , sizeof(INQUIRY_AUTH_TRAN_NO_BY_RELAY_REQ));
	
	memcpy(pst_midatca->RQST_CHNL_DCD, "HTS", 3);
	memcpy(pst_midatca->REL_TRAN_NO, m_strTrdNum, m_strTrdNum.GetLength());
	memcpy(pst_midatca->REL_TRAN_EASY_NO, m_strEasyTrdNum, m_strEasyTrdNum.GetLength());  //연계간편인증번호
	
	char* pdata = new char[SZ_COMHEADER + SZ_INQUIRY_AUTH_TRAN_NO_BY_RELAY_REQ ];
	memset(pdata, 0x00, SZ_COMHEADER + SZ_INQUIRY_AUTH_TRAN_NO_BY_RELAY_REQ );

	memcpy(pdata, pst_header, SZ_COMHEADER);
	memcpy((char*)&pdata[SZ_COMHEADER], pst_midatca, SZ_INQUIRY_AUTH_TRAN_NO_BY_RELAY_REQ);
	
	BOOL	rc;
	char*	sndB;
	int	size, sndL;

	size = SZ_INQUIRY_AUTH_TRAN_NO_BY_RELAY_REQ + SZ_COMHEADER;
	sndL = L_fmH + L_axisH + SZ_INQUIRY_AUTH_TRAN_NO_BY_RELAY_REQ + SZ_COMHEADER;
	sndB = new char[sndL];
	
	ZeroMemory(sndB, sndL);
	//memset(sndB, ' ', sndL);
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
	axisH->trxK = DF_ST_SEARCHTRDNUM;
	CopyMemory(axisH->trxC, "piborely", sizeof(axisH->trxC));
	
	sprintf(axisH->datL, "%05d", size);
	
	CopyMemory(&sndB[L_fmH+L_axisH], pdata, size);
	rc = SendRelay(sndB, sndL, DF_ST_SEARCHTRDNUM, "STEP4 0806");

	delete[] sndB;
	delete pst_header;
	delete pst_midatca;
	delete[] pdata;
}

void DlgQr::SendLoginconfirm()  //로그인 거래 검증
{
	struct st_comheader* pst_header = new st_comheader;
	memset(pst_header, ' ' , sizeof(struct st_comheader));
	memcpy(pst_header->msgid, "0807", 4);
	
	if(GetMacAddr().IsEmpty())
	{
		m_slog.Format("[QRCODE] SendRegTranByRelay mac 추출 실패 ");
		OutputDebugString(m_slog);
	}
	memcpy(pst_header->uvalue, m_macaddr, m_macaddr.GetLength());
	
	VERIFY_LOGIN_TRAN_BY_RELAY_REQ* pst_midatca = new VERIFY_LOGIN_TRAN_BY_RELAY_REQ;
	memset(pst_midatca, ' ' , sizeof(VERIFY_LOGIN_TRAN_BY_RELAY_REQ));
	
	memcpy(pst_midatca->RQST_CHNL_DCD, "HTS", 3);
	memcpy(pst_midatca->REL_TRAN_NO, m_strTrdNum, m_strTrdNum.GetLength());
	memcpy(pst_midatca->REL_TRAN_EASY_NO, m_strEasyTrdNum, m_strEasyTrdNum.GetLength()); 
	memcpy(pst_midatca->AUTH_TRAN_NO, m_strAutTrdNum, m_strAutTrdNum.GetLength());
	
	char* pdata = new char[SZ_COMHEADER + SZ_VERIFY_LOGIN_TRAN_BY_RELAY_REQ ];
	memset(pdata, NULL, SZ_COMHEADER + SZ_VERIFY_LOGIN_TRAN_BY_RELAY_REQ );
	
	memcpy(pdata, pst_header, SZ_COMHEADER);
	memcpy((char*)&pdata[SZ_COMHEADER], pst_midatca, SZ_VERIFY_LOGIN_TRAN_BY_RELAY_REQ);
	
	memset(m_pdata, 0x00, 2048);
	memcpy((char*)&m_pdata[0], pst_midatca, SZ_VERIFY_LOGIN_TRAN_BY_RELAY_REQ);

m_slog.Format("[QRCODE] SendLoginconfirm(로그인거래검증) [%.100s]", m_pdata);
OutputDebugString(m_slog);

	BOOL	rc;
	char*	sndB;
	int	size, sndL;
	
	//Sleep(m_write);
	size = SZ_VERIFY_LOGIN_TRAN_BY_RELAY_REQ + SZ_COMHEADER;
	sndL = L_fmH + L_axisH + SZ_VERIFY_LOGIN_TRAN_BY_RELAY_REQ + SZ_COMHEADER;
	sndB = new char[sndL];
	
	ZeroMemory(sndB, sndL);
	//memset(sndB, ' ', sndL);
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
	axisH->trxK = DF_ST_VEFYLOGIN;
	CopyMemory(axisH->trxC, "piborely", sizeof(axisH->trxC));
	
	sprintf(axisH->datL, "%05d", size);
	
	CopyMemory(&sndB[L_fmH+L_axisH], pdata, size);
	rc = SendRelay(sndB, sndL, DF_ST_VEFYLOGIN, "STEP5 0807");

	delete[] sndB;
	delete pst_header;
	delete pst_midatca;
	delete[] pdata;

}

void DlgQr::SendTradeconfirm()  //금융거래검증
{
	struct st_comheader* pst_header = new st_comheader;
	memset(pst_header, ' ' , sizeof(struct st_comheader));
	memcpy(pst_header->msgid, "0808", 4);
	
	if(GetMacAddr().IsEmpty())
	{
		m_slog.Format("[QRCODE] SendRegTranByRelay mac 추출 실패 ");
		OutputDebugString(m_slog);
	}
	memcpy(pst_header->uvalue, m_macaddr, m_macaddr.GetLength());
	
	VERIFY_TRAN_BY_RELAY_REQ* pst_midatca = new VERIFY_TRAN_BY_RELAY_REQ;
	memset(pst_midatca, ' ' , sizeof(VERIFY_TRAN_BY_RELAY_REQ));
	
	memcpy(pst_midatca->RQST_CHNL_DCD, "HTS", 3);
	memcpy(pst_midatca->REL_TRAN_NO, m_strTrdNum, m_strTrdNum.GetLength());
	memcpy(pst_midatca->REL_TRAN_EASY_NO, m_strEasyTrdNum, m_strEasyTrdNum.GetLength()); 
	memcpy(pst_midatca->AUTH_TRAN_NO, m_strAutTrdNum, m_strAutTrdNum.GetLength());
	
	char* pdata = new char[SZ_COMHEADER + SZ_VERIFY_TRAN_BY_RELAY_REQ ];
	memset(pdata, NULL, SZ_COMHEADER + SZ_VERIFY_TRAN_BY_RELAY_REQ );
	
	memcpy(pdata, pst_header, SZ_COMHEADER);
	memcpy((char*)&pdata[SZ_COMHEADER], pst_midatca, SZ_VERIFY_TRAN_BY_RELAY_REQ);

	memset(m_pdata, 0x00, 2048);
	memcpy((char*)&m_pdata[0], pst_midatca, SZ_VERIFY_TRAN_BY_RELAY_REQ);
	
	BOOL	rc;
	char*	sndB;
	int	size, sndL;
	
//	Sleep(m_write);
	size = SZ_VERIFY_TRAN_BY_RELAY_REQ + SZ_COMHEADER;
	sndL = L_fmH + L_axisH + SZ_VERIFY_TRAN_BY_RELAY_REQ + SZ_COMHEADER;
	sndB = new char[sndL];
	
	ZeroMemory(sndB, sndL);
	//memset(sndB, ' ', sndL);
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
	axisH->trxK = DF_ST_VEFYTRADE;
	CopyMemory(axisH->trxC, "piborely", sizeof(axisH->trxC));
	
	sprintf(axisH->datL, "%05d", size);
	
	CopyMemory(&sndB[L_fmH+L_axisH], pdata, size);
	rc = SendRelay(sndB, sndL, DF_ST_VEFYTRADE, "STEP5 0808");

	delete[] sndB;
	delete pst_header;
	delete pst_midatca;
	delete[] pdata;

}

void DlgQr::OnCancel() 
{
	// TODO: Add extra cleanup here
	CEasySession::Get().Clear();
	QLOG("STEP9 OnCancel -> ShowQrCode returns 0");
	if (m_pPubkey)
	{
		delete[] m_pPubkey; 
		m_pPubkey = NULL;
	}

	if(m_sock)
		delete m_sock; m_sock = NULL;
	
	if (m_pBrowser)
	{
		if (m_pBrowser->GetSafeHwnd())
			m_pBrowser->DestroyWindow();	// CHtmlView deletes itself in PostNcDestroy
		else
			delete m_pBrowser;		// Create failed -> no window, delete manually
		m_pBrowser = NULL;
	}
	CDialog::OnCancel();
}

void DlgQr::OnOK() 
{
	// TODO: Add extra validation here
	QLOG("STEP9 OnOK -> ShowQrCode returns 1");
	if (m_pPubkey)
	{
		delete[] m_pPubkey; 
		m_pPubkey = NULL;
	}
	if(m_sock)
		delete m_sock; m_sock = NULL;
	
	if(m_pBrowser)
	{
		if (m_pBrowser->GetSafeHwnd())
			m_pBrowser->DestroyWindow();	// CHtmlView deletes itself in PostNcDestroy
		else
			delete m_pBrowser;		// Create failed -> no window, delete manually
		m_pBrowser = NULL;
	}
	CDialog::OnOK();
}

void DlgQr::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
		PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(point.x, point.y));
	CDialog::OnLButtonDown(nFlags, point);
}

// every relay send goes through here: log + guard against NULL socket (connect failed/closed)
BOOL DlgQr::SendRelay(char* sndB, int sndL, int trxK, const char* step)
{
	if (!m_sock)
	{
		QLOG("%s send FAIL no socket (connect failed/closed) trxK=%d", step, trxK);
		return FALSE;
	}
	BOOL rc = m_sock->Write(sndB, sndL);
	QLOG("%s send trxK=%d len=%d rc=%d", step, trxK, sndL, rc);
	return rc;
}

void DlgQr::RestartAuth()
{
	QLOG("RESTART from 0801");
	KillTimer(TM_CHECKREG);
	KillTimer(TM_RECEIVE);
	m_bChecking = false;
	memset(m_pdata, 0x00, sizeof(m_pdata));
	m_strTrdNum.Empty();
	m_strEasyTrdNum.Empty();
	m_strAutTrdNum.Empty();

	if (m_pBrowser && m_pBrowser->GetSafeHwnd())
		m_pBrowser->ShowWindow(SW_HIDE);		// hide old (expired) QR until new number arrives

	m_iRemainTime = REMAIN_TIME;
	m_strRemainTime = "3:00";
	KillTimer(TM_QR);
	SetTimer(TM_QR, 1000, NULL);
	Invalidate();

	if (m_sock)
	{
		SendRegTranByRelay();
		return;
	}

	// socket was closed (timeout / server close) -> reconnect, sm_CONNECT sends 0801
	m_sock = new Csocket(this);
	if (m_sock->Open(m_sIP, atoi(m_sPort)))
	{
		QLOG("RESTART reconnect [%s][%s]", (LPCTSTR)m_sIP, (LPCTSTR)m_sPort);
		SetTimer(TM_CONNECT, 2000, NULL);
	}
	else
	{
		QLOG("RESTART FAIL socket open err=[%d]", GetLastError());
		delete m_sock;
		m_sock = NULL;
		FailAuth("서버에 연결할 수 없습니다.");
	}

}

void DlgQr::FailAuth(LPCTSTR why)
{
	if (m_bFailing)
		return;						// already asking (late reply while MessageBox is up)
	m_bFailing = true;

	KillTimer(TM_CHECKREG);
	KillTimer(TM_RECEIVE);
	KillTimer(TM_QR);
	m_bChecking = false;
	memset(m_pdata, 0x00, sizeof(m_pdata));
	QLOG("FAIL [%s] -> ask retry", why);

	CString msg;
	msg.Format("%s\r\n재시도 하시겠습니까?", why);
	const int ret = MessageBox(msg, "확인", MB_OKCANCEL | MB_ICONQUESTION);
	m_bFailing = false;

	if (ret == IDOK)
		RestartAuth();
	else
	{
		QLOG("FAIL -> user closed");
		OnExit();
	}

}