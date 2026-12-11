#pragma once
// Rules.h - DataGuard rule table.
// To add/remove/change a service edit THIS FILE ONLY, rebuild and redeploy DataGuard.dll.
//
// svc : ledger svcd, exactly 8 chars (pad with spaces)
// off : offset from data start, ledger 384B included
//       = 384 + sum of LEN of the input fields before it (verify with [Xecure] nBytesIn)
// len : field length
// kind: DG_ACCOUNT / DG_USERID / DG_JUNO / DG_PHONE (h/DataGuardApi.h)
// mode: DG_LOG or DG_BLOCK. field mode 0 = use the rule's mode
// opt : DGF_* flags

		//--rule table (built-in, edit and redeploy DLL to chagne) -- 
		//off: offset from data start (ledger include), len : field length
		//data offset 0                 384                                    384 + body
		//	| <----------ledger 384B----------> | <----body(map IO fields in IOORDER)----> |
#pragma once
#include <vector>
#include "../../h/DataGuardApi.h"

#define DGF_EMPTY_OK	0x01		// empty field passes (optional input field)

struct Field { int off; int len; int kind; int mode = 0; int opt = 0; };
struct Rule { const char* svc; int mode; std::vector<Field> f; };

static const Rule g_rules[] = {
	// svc          mode      { {off, len, kind [, mode, opt]}, ... }
	{ "SACMT289",   DG_LOG,   { {390, 24, DG_JUNO}, {414, 20, DG_ACCOUNT} } },
};

// applied to every service listed in g_rules (services not in g_rules are not checked at all)
static const Field g_common[] = {
	{ 23, 16, DG_USERID },		// ledger usid = login sign id
};
static const int g_commonMode = DG_LOG;
// staff login (login id all digits = employee no., same rule as CX_Account m_staff)
// staff legitimately handles other customers' data -> every check is skipped
static const bool g_staffExempt = true;