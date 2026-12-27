// cx_SimpleEasy.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "cx_SimpleEasy.h"
#include "EasySession.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//
//	Note!
//
//		If this DLL is dynamically linked against the MFC
//		DLLs, any functions exported from this DLL which
//		call into MFC must have the AFX_MANAGE_STATE macro
//		added at the very beginning of the function.
//
//		For example:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// normal function body here
//		}
//
//		It is very important that this macro appear in each
//		function, prior to any calls into MFC.  This means that
//		it must appear as the first statement within the 
//		function, even before any object variable declarations
//		as their constructors may generate calls into the MFC
//		DLL.
//
//		Please see MFC Technical Notes 33 and 58 for additional
//		details.
//

/////////////////////////////////////////////////////////////////////////////
// CCx_SimpleEasyApp

BEGIN_MESSAGE_MAP(CCx_SimpleEasyApp, CWinApp)
	//{{AFX_MSG_MAP(CCx_SimpleEasyApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCx_SimpleEasyApp construction

CCx_SimpleEasyApp::CCx_SimpleEasyApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCx_SimpleEasyApp object

CCx_SimpleEasyApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CCx_SimpleEasyApp initialization

BOOL CCx_SimpleEasyApp::InitInstance()
{
	// Register all OLE server (factories) as running.  This enables the
	//  OLE libraries to create objects from other applications.
	COleObjectFactory::RegisterAll();

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// Special entry points required for inproc servers

STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	return AfxDllGetClassObject(rclsid, riid, ppv);
}

STDAPI DllCanUnloadNow(void)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	return AfxDllCanUnloadNow();
}

// by exporting DllRegisterServer, you can use regsvr.exe
STDAPI DllRegisterServer(void)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	COleObjectFactory::UpdateRegistryAll();
	return S_OK;
}


#include "MainWnd.h"
#include "DlgQr.h"
//HTS 로그인창에서 간편인증로그인 할때 호출
__declspec(dllexport) char* APIENTRY ShowQrCode(CWnd* pParent, char* proot, char* pdata, int itype, CString ip, CString port)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	
	DlgQr dlg(DF_TYPE_LOGIN, pParent);
	dlg.m_strpath.Format("%s", proot);
	dlg.m_iType = itype;
	dlg.m_sIP = ip;
	dlg.m_sPort = port;

	CString slog;
	char* pResult = new char[100];
	memset(pResult, 0x00, 100);
	if(dlg.DoModal() == IDOK)
	{
		memcpy(pdata, dlg.m_pdata, 2048);
		pResult[0] = '1';
slog.Format("[QRCODE] ShowQrCode [%c] [%.20s]", pResult[0], dlg.m_pdata);
OutputDebugString(slog);
	}
	else
	{
		memcpy(pdata, dlg.m_pdata, 2048);
		pResult[0] = '0';
slog.Format("[QRCODE] ShowQrCode [%c] [%.20s]", pResult[0], dlg.m_pdata);
OutputDebugString(slog);
	}
	
	return pResult;
}

__declspec(dllexport) CWnd* APIENTRY axCreate(CWnd* parent, _param* param)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	
	CMainWnd* pMain = new CMainWnd;
	pMain->m_pParent = parent;
	pMain->SetParam(param);

	if (!pMain->Create(NULL, NULL, WS_CHILD | WS_VISIBLE , param->rect, parent, 9001))
	{
		delete pMain;
		return NULL;
	}
	
	return pMain;
}

// session API for AXIS (abbreviated signature). The DLL must stay loaded after login.
extern "C" __declspec(dllexport) int APIENTRY EA_IsReady()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	return CEasySession::Get().IsReady() ? 1 : 0;
}

// return: HEX length, -1 not ready, -2 buffer too small, -3 sign failed
extern "C" __declspec(dllexport) int APIENTRY EA_Sign(const char* plain, char* outHex, int cap)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	return CEasySession::Get().Sign(plain, outHex, cap);
}

extern "C" __declspec(dllexport) int APIENTRY EA_GetCustNo(char* out, int cap)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	return CEasySession::Get().GetCustNo(out, cap);
}

// logout / HTS exit: call before FreeLibrary
extern "C" __declspec(dllexport) void APIENTRY EA_Clear()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	CEasySession::Get().Clear();
}
