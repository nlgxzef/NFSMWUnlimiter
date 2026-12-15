#include "stdio.h"
#include "InGameFunctions.h"

char StringBuffer[64];

int __fastcall PursuitBoard_SetNumCopsDestroyed(IPursuitBoard* _IPursuitBoard, int EDX_Unused, int NumberOfCopsDestroyed, unsigned int PVehicleHash, int ComboMultiplier, int BountyAward)
{
	int CopDestroyedStringCount = CopDestroyedStrings.size();
	PursuitBoard* _PursuitBoard = static_cast<PursuitBoard*>(_IPursuitBoard); // hooked this is the IPursuitBoard base (PursuitBoard + 0x30)

	int result = _PursuitBoard->mNumCopsDestroyed;
	const char* CopDestroyedString = 0;
	DWORD* LocalPlayerPtr = 0, * HudPtr, * GenericMessageHandle;

	if (NumberOfCopsDestroyed != result)
	{
		if (NumberOfCopsDestroyed > result)
		{
			for (int i = 1; i < CopDestroyedStringCount; i++)
			{
				if (CopDestroyedStrings[i].PVehicle == PVehicleHash)
				{
					CopDestroyedString = GetLocalizedString(CopDestroyedStrings[i].StringHash);
					break;
				}
			}

			if (!CopDestroyedString) // if doesn't exist
			{
				CopDestroyedString = GetLocalizedString(CopDestroyedStrings[0].StringHash); // use default one instead
			}

			if (CopDestroyedString)
			{
				if (BETACompatibility) bSNPrintf(StringBuffer, 63, CopDestroyedString, BountyAward, ComboMultiplier); // Bounty x Multiplier (500 x 2)
				else bSNPrintf(StringBuffer, 63, CopDestroyedString, BountyAward * ComboMultiplier); // Bounty*Multiplier (1000)

				// create onscreen message
				if (*(DWORD*)0x92D884) LocalPlayerPtr = *(DWORD**)0x92D87C;
				if (LocalPlayerPtr)
				{
					HudPtr = LocalPlayer_GetHud(*(DWORD**)LocalPlayerPtr);
					if (HudPtr)
					{
						GenericMessageHandle = UTL_COM_Object__IList_Find((DWORD*)((UTL_IUnknown*)HudPtr)->_mCOMObject, IGenericMessage_IHandle);
						if (GenericMessageHandle) result = GenericMessage_RequestGenericMessage(GenericMessageHandle, (char const*)StringBuffer, 0, 0x8AB83EDB, CT_bStringHash("COPS_TAKENOUT_ICON"), CT_bStringHash("COPS"), 2);
					}
				}
			}
		}
		_PursuitBoard->mNumCopsDestroyed = NumberOfCopsDestroyed;
	}
	return result;
}