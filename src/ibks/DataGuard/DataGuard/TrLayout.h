#pragma once
// TrLayout.h - TR body layouts used by DataGuard rules.
// body = ledger 384B + map IO fields in IOORDER, fixed width (non-OOP map, GetDataNRM).
// Fields with FA_SKIP and OBJECT(sub map) items are not part of the body.
#include <stddef.h>

#pragma pack(push, 1)

#define DG_LEDGER_LEN	384

// ---------------------------------------------------------------------------
// SACMT289 - map IB820850 (credit info consent check), TRXH("31CSACMT289")
// ---------------------------------------------------------------------------
struct SACMT289_In {
	char ledger[DG_LEDGER_LEN];	//   0
	char ina[5];			// 384  INIT "00001"
	char trxTp[1];			// 389  INIT "3"
	char rmnno[24];			// 390  OnSend: Rmnno.Data = LOGIN.Juno (resident no.) -> DG_JUNO
	char acntNo[20];		// 414  account (not set by script)
	char pwd[8];			// 434
	char inb[200];			// 442
};					// 642

struct SACMT289_Out {
	char ledger[DG_LEDGER_LEN];
	char inout[58];			// map field named "inout" (IOORDER 7)
	char e1[1], e2[1], e3[1], e4[1];	// revcheck(): E1/E3 == "9" -> unconfirmed
	char f1[1];
	char f1_i[50];
	char f2[1];
	char f2_i[50];
	char f3[1], f4[1], f5[1], f6[1];
	char f6_i[50];
	char g2_g20[19];		// G2..G20, 1 byte each
	char temp[21];
	char out[5];
	char outputSum[40];
};

#pragma pack(pop)

// keep Rules.h offsets in sync with the layouts
static_assert(sizeof(SACMT289_In) == 642, "SACMT289_In size");
static_assert(offsetof(SACMT289_In, rmnno) == 390, "SACMT289_In rmnno offset");
