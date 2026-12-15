#pragma once

#include "stdio.h"
#include "InGameFunctions.h"
#include "ProfileFiles.h"
#include "Presitter.h"
#include "UnlimiterCarStableFile.h"

static injector::hook_back<bool(__fastcall*)(UserProfile*, void*, void*, int, bool, int)> hb_UserProfile_LoadFromBuffer;
bool __fastcall UserProfile_LoadFromBuffer(UserProfile* _UserProfile, void* EDX_Unused, void* Buffer, int unk0, bool unk1, int unk2) // UserProfile::LoadFromBuffer(void* buffer, int size, bool commit_changes, int player_id)
{
	bool result = hb_UserProfile_LoadFromBuffer.fun(_UserProfile, EDX_Unused, Buffer, unk0, unk1, unk2);
	BYTE IsProfileNamed = _UserProfile->m_bNamed;
	cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;

	if (Presitter && result && IsProfileNamed) // Profile loaded successfully and has a name
	{
		Presitter_Load(_UserProfile->m_aProfileName); // Do presitter stuff
	}

	if (StockCarsHook && FEDatabase && _UserProfile == FEDatabase->CurrentUserProfiles[0]) // The Unlimiter stable follows player 1's profile
	{
		UnlimiterCarStable_LoadHandleMap(result && IsProfileNamed ? _UserProfile->m_aProfileName : nullptr);
	}

	return result;
}

// Profile deleted (RealmcIface::MemcardInterfaceImpl::ProcessDelete): delete our files first, the folder can only be removed when it's empty
int ProfileFiles_Delete(char const* Path)
{
	Presitter_Delete(Path);
	UnlimiterCarStable_DeleteHandleMap(Path);

	return hb_rmdir.fun(Path);
}