#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#include "FECarRecordStruct.h"


char const* __fastcall FECarRecord_GetManufacturerName(FECarRecord* _this, void* EDX_Unused)
{
	if (!_this) return (char const*)_nullString;
	
	Attrib_Instance Attrib, AttribParent; // Attrib::Gen::frontend

	Attrib_Gen_frontend_frontend(&Attrib, _this->FEKey, 0, 0);
	DWORD Parent = Attrib_Instance_GetParent(&Attrib);
	Attrib_Gen_frontend_frontend(&AttribParent, Parent, 0, 0);
	char const* ManufacturerName = *(const char**)((BYTE*)AttribParent.mLayoutPtr + 24); // frontend layout +0x18
	Attrib_Instance_dtInstance(&AttribParent);
	Attrib_Instance_dtInstance(&Attrib);
	return ManufacturerName;
}