#pragma once

#include "stdio.h"
#include "InGameFunctions.h"
#include "CarPart.h"

bool UnlockSystem_IsBonusCarCEOnly(int PresetNameHash)
{
	char* PresetName;

	int NumberOfBonusCars = BonusCars.size();

	// Check if any of our custom bonus cars are marked as CE only
	for (int i = 0; i < NumberOfBonusCars; i++)
	{
		if (BonusCars[i].Category == 0xF0008)
		{
			PresetName = BonusCars[i].PresetName;
			if (FEHashUpper(PresetName) == PresetNameHash)
			{
				return BonusCars[i].CEOnly;
			}
		}
	}

	// If the bonus car preset isn't in the custom list, also try the in-game function
	return UnlockSystem_IsBonusCarCEOnly_Game(PresetNameHash);
}

int UnlockSystem_GetPerfPackageCost(int UnlockFilter, int PackageType, int PackageLevel, int UpgradeLevel)
{
	return UnlockSystem_GetPerfPackageCost_Game(UnlockFilter, PackageType, PackageLevel, UpgradeLevel);
}

int UnlockSystem_GetCarPartCost(int UnlockFilter, int CarSlotID, CarPart* part, int UpgradeLevel)
{
	if (CarSlotID == CARSLOTID_UL_PAINT_RIM_REAR) CarSlotID = CARSLOTID_PAINT_RIM; // Rear rim paints cost as much as front ones (the game has no unlockable for the rear slot)
	int Unlockable = MapCarPartToUnlockable(CarSlotID);
	float Cost = 0.0f;

	if (!part) return 0;

	if (Unlockable)
	{
		FECarPartInfo* FEPartInfo = LookupFEPartInfo(Unlockable, (int)(part->GroupNumber_UpgradeLevel >> 5));
		if (FEPartInfo) Cost = FEPartInfo->Cost;
	}
	
	return CarPart_GetAppliedAttributeIParam(part, CT_bStringHash("COST"), (int)Cost);
}

bool UnlockSystem_IsCarPartUnlocked(int eUnlockFilters, int CarSlotID, CarPart* part, int UpgradeLevel, bool IsInBackroom)
{
	bool UAT = *(bool*)_UnlockAllThings;
	cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
	int BinToBeat;

	if (UAT) return 1;

	UserProfile* profile = FEDatabase->CurrentUserProfiles[0];
	BYTE CurrentBin = profile->TheCareerSettings.CurrentBin;   // UserProfile->CareerSettings->CurrentBin

	if (!IsInBackroom) // If not in backroom
	{
        // Get and check if the condition is met
        int UnlockConditionType = CarPart_GetAppliedAttributeIParam(part, CT_bStringHash("UNLOCK_TYPE"), -1);

		switch (UnlockConditionType)
		{
		case 0: // Initially unlocked
			return 1;
		case 1: // Beat Blacklist member
			BinToBeat = CarPart_GetAppliedAttributeIParam(part, CT_bStringHash("UNLOCK_AT"), 17);
			if (BinToBeat < 2 || BinToBeat > 17) BinToBeat = 17;
			if (CurrentBin < BinToBeat) return 1;
			return 0;
		case 2: // Complete CS Event #68 (special flag)
			if (profile->TheCareerSettings.SpecialFlags & 0x8000) return 1;
			return 0;
		case 3: // Enter "castrol" cheat code (special flag)
			if (profile->TheCareerSettings.SpecialFlags & 0x40000) return 1;
			return 0;
		case 4: // Complete CS 100% (special flag)
			if (*((BYTE*)&profile->TheCareerSettings.SpecialFlags + 2) & 1) return 1;
			return 0;
		case 5: // Complete Career mode at least once  (special flag)
		case 6: // Complete Game 100% (same as 5??)
			if (profile->TheCareerSettings.SpecialFlags & 0x4000) return 1;
			return 0;
		case -1: // None (Use in game function instead)
		default:
			break;
		}
	}

	return UnlockSystem_IsCarPartUnlocked_Game(eUnlockFilters, CarSlotID, part, UpgradeLevel, IsInBackroom);
}