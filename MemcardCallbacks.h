#pragma once

#include "stdio.h"
#include "InGameFunctions.h"
#include "UserProfile.h"

static injector::hook_back<int(__fastcall*)(DWORD*, void*, char const*)> hb_MemcardCallbacks_SaveDone;
int __fastcall MemcardCallbacks_SaveDone(DWORD* MemcardCallbacks, void* EDX_Unused, char const* ProfileName)
{
	if (Presitter) Presitter_Save(ProfileName);
	if (StockCarsHook) UnlimiterCarStable_SaveHandleMap(ProfileName);
	
	return hb_MemcardCallbacks_SaveDone.fun(MemcardCallbacks, EDX_Unused, ProfileName);
}