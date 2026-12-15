#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

void(__thiscall* UIQRCarSelect_RefreshHeader_Game)(UIQRCarSelect*) = (void(__thiscall*)(UIQRCarSelect*))0x7ADA50;
void(__thiscall* UIQRCarSelect_UpdateSliders_Game)(UIQRCarSelect*) = (void(__thiscall*)(UIQRCarSelect*))0x7AD7D0;

unsigned int __fastcall UIQRCarSelect_GetBonusUnlockText(UIQRCarSelect* carSelect, void* EDX_Unused, FECarRecord* carRecord)
{
    unsigned int PresetHash = GetOriginalCarHandle(carRecord->Handle); // Unlimiter stable cars are renumbered

	char* PresetName;
	DWORD CustomUnlockStringHash;

	int NumberOfBonusCars = BonusCars.size();

	// Check if any of our custom bonus cars are marked as CE only
	for (int i = 0; i < NumberOfBonusCars; i++)
	{
		if (BonusCars[i].Category == 0xF0008) // Is a bonus car
		{
			PresetName = BonusCars[i].PresetName;
			if (FEHashUpper(PresetName) == PresetHash) // If it's the preset we are checking
			{
				// Check if user has given a custom unlock condition string
				CustomUnlockStringHash = BonusCars[i].UnlockConditionStringHash;
				if (CustomUnlockStringHash != -1)
				{
					if (DoesStringExist(CustomUnlockStringHash))
						return CustomUnlockStringHash;
				}
				// or else...
				// Check if the car is CE only but the game is not CE
				if (BonusCars[i].CEOnly && (*(bool*)_IsCollectorsEdition == 0))
				{
					return CT_bStringHash("CARLOT_BONUSCAR_UNLOCK_MSG_05");
				}
				
				// Get and check the condition
				int UnlockConditionType = BonusCars[i].UnlockConditionType;

				switch (UnlockConditionType)
				{
				case 0: // Initially unlocked
					return CT_bStringHash("CARLOT_BONUSCAR_UNLOCK_MSG_06");
					break;
				case 1: // Beat Blacklist member
					return CT_bStringHash("CARLOT_UNLOCK_MSG_01");
					break;
				case 2: // Complete CS Event #68 (special flag)
					return CT_bStringHash("CARLOT_BONUSCAR_UNLOCK_MSG_01");
					break;
				case 3: // Enter "castrol" cheat code (special flag)
					return CT_bStringHash("CARLOT_BONUSCAR_UNLOCK_MSG_07");
					break;
				case 4: // Complete CS 100% (special flag)
					return CT_bStringHash("CARLOT_BONUSCAR_UNLOCK_MSG_02");
					break;
				case 5: // Complete Career mode at least once (special flag)
					return CT_bStringHash("CARLOT_BONUSCAR_UNLOCK_MSG_03");
					break;
				case 6: // Complete Game 100% (special flag, same as 5??)
					return CT_bStringHash("CARLOT_BONUSCAR_UNLOCK_MSG_04");
					break;
				case -1: // None (Use in game function for a hardcoded value instead)
				default:
					goto _InGameFunction;
					break;
				}
			}
		}
	}
	// If not found, check in game function
_InGameFunction:
	FECarRecord PresetRecord = *carRecord; // The game's function checks the preset handle
	PresetRecord.Handle = PresetHash;
	return UIQRCarSelect_GetBonusUnlockText_Game(carSelect, &PresetRecord);
}

int __fastcall UIQRCarSelect_GetBonusUnlockBinNumber(UIQRCarSelect* carSelect, void* EDX_Unused, FECarRecord* carRecord)
{
    unsigned int PresetHash = GetOriginalCarHandle(carRecord->Handle); // Unlimiter stable cars are renumbered
    char* PresetName;

    int NumberOfBonusCars = BonusCars.size();

    for (int i = 0; i < NumberOfBonusCars; i++)
    {
		if (BonusCars[i].Category == 0xF0008) // Is a bonus car
        {
			PresetName = BonusCars[i].PresetName;
            if (FEHashUpper(PresetName) == PresetHash) // If it's the preset we are checking
            {
                // Get and check if the condition is met
                int UnlockConditionType = BonusCars[i].UnlockConditionType;

				if (UnlockConditionType == 1)
					return BonusCars[i].Blacklist;
                else break;
            }
        }
    }

    FECarRecord PresetRecord = *carRecord; // The game's function checks the preset handle
    PresetRecord.Handle = PresetHash;
    return UIQRCarSelect_GetBonusUnlockBinNumber_Game(carSelect, &PresetRecord);
}

// Group of a car in the Unlimiter stable, or -1 for any other car
int GetUnlimiterStableCarGroup(FECarRecord* car)
{
    if (!car || !UnlimiterCarStable || car < UnlimiterCarStable->CarTable || car >= UnlimiterCarStable->CarTable + NumFECarRecords) return -1;
    return UnlimiterStableCarGroups[car - UnlimiterCarStable->CarTable];
}

// Car without a model, listed by ListCarsWithoutModel
bool IsUnlimiterStableCarWithoutModel(FECarRecord* car)
{
    return GetUnlimiterStableCarGroup(car) == UnlimiterStableCarGroup_WithoutModel;
}

// Stock list (StockCarsHook): the groups in order (stock player usable, debug player usable, non player usable, without a model), each as listed by its [StockCars] option.
// Each group is sorted as the vanilla game does (SortCarsByUnlock). bList::Sort calls this with two cars and keeps their order if it returns nonzero.
int SortStockCars(SelectableCar* before, SelectableCar* after)
{
    FECarRecord* before_car = UnlimiterCarStable->FindCarRecordByHandle(before->mHandle);
    FECarRecord* after_car = UnlimiterCarStable->FindCarRecordByHandle(after->mHandle);
    int before_group = before_car ? UnlimiterStableCarGroups[before_car - UnlimiterCarStable->CarTable] : 0;
    int after_group = after_car ? UnlimiterStableCarGroups[after_car - UnlimiterCarStable->CarTable] : 0;

    if (before_group != after_group) return before_group < after_group;
    return SortCarsByUnlock(before, after);
}

void __fastcall UIQRCarSelect_RefreshCarList(UIQRCarSelect* carSelect, void* EDX_Unused)
{
	bTList<SelectableCar>& FilteredCarsList = carSelect->FilteredCarsList;
    SelectableCar* ASelectableCar;

    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
	FEPlayerCarDB* stable;
    int unlock_filter;

    bool UseBonusCarsHooks = BonusCarsHook && BonusCars.size();

	// Free all the cars in the list
	while (!FilteredCarsList.IsEmpty())
	{
		j_free(FilteredCarsList.RemoveHead());
	}

	int filter = carSelect->filter;

	if ((filter & FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_BONUS) != 0 && !UseBonusCarsHooks)
	{
		UIQRCarSelect_RefreshBonusCarList(carSelect);
	}
	else
	{
        int iPlayerNum = carSelect->iPlayerNum;
        int CarIndex = 0;
        if (iPlayerNum > 1)
        {
            stable = 0;
        }
        else
        {
            stable = FEDatabase->CurrentUserProfiles[iPlayerNum]->GetPlayersCarStable();

            // Use the stable we created at boot for stock cars instead
            if (StockCarsHook && ((filter & FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_STOCK) != 0)) stable = UnlimiterCarStable;
        }

        int FEGameMode = FEDatabase->FEGameMode;

        if ((FEGameMode & eFEGameModes::eFE_GAME_MODE_CAREER) != 0)
        {
            unlock_filter = 2;
        }
        else
        {
            if ((FEGameMode & eFEGameModes::eFE_GAME_MODE_QUICK_RACE) != 0)
            {
                unlock_filter = 1;
            }
            else
            {
                if ((FEGameMode & eFEGameModes::eFE_GAME_MODE_ONLINE) != 0)
                    goto UnlockFilter7;
                unlock_filter = 1;
                if ((FEGameMode & eFEGameModes::eFE_GAME_MODE_LAN) != 0)
                    UnlockFilter7:
                unlock_filter = 7;
            }
        }
        if (stable) do // no stable for iPlayerNum > 1
        {
            FECarRecord* record = stable->GetCarByIndex(CarIndex);
            if (record->Handle != -1)
            {
                if (record->MatchesFilter(filter))
                {
                    bool IsCarUnlocked = UnlockSystem_IsCarUnlocked(unlock_filter, record->Handle, iPlayerNum);
                    int Group = GetUnlimiterStableCarGroup(record);
                    if (Group >= 0)
                    {
                        if (StockCarsListOptions[Group] == 2) IsCarUnlocked = true; // Listed unlocked
                        else if (Group == UnlimiterStableCarGroup_WithoutModel) IsCarUnlocked = false; // Crash guard: the game can't create a vehicle for them
                    }
                    if (!GetMikeMannBuild() || IsValidMikeMannCar(record, filter))
                    {
                        ASelectableCar = (SelectableCar*)j_malloc(sizeof(SelectableCar));
                        if (ASelectableCar)
                        {
                            ASelectableCar->mHandle = record->Handle;
                            ASelectableCar->bLocked = !IsCarUnlocked;
                        }
                        else
                        {
                            ASelectableCar = 0;
                        }
                        FilteredCarsList.AddTail(ASelectableCar);
                    }
                }
            }
            ++CarIndex;
        } while (CarIndex < NumFECarRecords);
        switch ((WORD)filter)// filter
        {
        //
        case FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_CAREER:
        case FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_PRESET:
            Sort:
            bTList_AllocationHeader_Sort(&FilteredCarsList, SortCarsByUnlock);
            break;
        case FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_STOCK:
            if (stable != UnlimiterCarStable) goto Sort;
            bTList_AllocationHeader_Sort(&FilteredCarsList, SortStockCars);
            break;
        case FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_BONUS:
            if (!UseBonusCarsHooks) goto Sort;
            break;
        default:
            break;
        }
        UIQRCarSelect_SetupForPlayer(carSelect, iPlayerNum);
	}
}

struct Performance
{
    float TopSpeed;
    float Handling;
    float Acceleration;

    void Default()
    {
        TopSpeed = 0.0f;
        Handling = 0.0f;
        Acceleration = 0.0f;
    }
};

// UIQRBrief::Setup (Quick Play) picks a random car from the profile's stock cars, which are in the Unlimiter stable with StockCarsHook.
// Only the cars the vanilla game lists are used; any other slot comes back empty (Handle -1) so it's skipped.
FECarRecord* __fastcall UIQRBrief_Setup_GetCarByIndex(FEPlayerCarDB* stable, void* EDX_Unused, int CarIndex)
{
    static FECarRecord EmptyRecord = { (unsigned int)-1 };

    if (!UnlimiterCarStable) return stable->GetCarByIndex(CarIndex);
    FECarRecord* car = UnlimiterCarStable->GetCarByIndex(CarIndex);
    unsigned __int8 Group = UnlimiterStableCarGroups[CarIndex];
    if (!StockCarsListOptions[Group] || Group == UnlimiterStableCarGroup_WithoutModel) return &EmptyRecord; // Not listed, or can't be raced
    // With ListStockCars = 0, the other listed groups are used
    if (StockCarsListOptions[UnlimiterStableCarGroup_StockPlayerUsable] && Group != UnlimiterStableCarGroup_StockPlayerUsable) return &EmptyRecord;
    return car;
}

// Failsafe for selected cars that aren't listed anymore (a [StockCars] list option was turned off after choosing one)
bool IsSelectedCarAvailable(FEPlayerCarDB* ProfileStable, unsigned int Handle)
{
    if (Handle == 0x12345678) return true; // Career start car
    if (ProfileStable && ProfileStable->FindCarRecordByHandle(Handle)) return true; // Profile cars are handled by the game
    if (!UnlimiterCarStable) return false;
    FECarRecord* car = UnlimiterCarStable->FindCarRecordByHandle(Handle);
    int Group = GetUnlimiterStableCarGroup(car);
    return Group >= 0 && StockCarsListOptions[Group] != 0;
}

// First car of the Stock list: the first listed group, unlocked cars first
unsigned int GetFirstAvailableStockCar(int UnlockFilter, int PlayerNum)
{
    if (!UnlimiterCarStable) return 0;
    for (int Pass = 0; Pass < 2; Pass++)
    {
        for (int Group = 0; Group < UnlimiterStableCarGroup_Count; Group++)
        {
            if (!StockCarsListOptions[Group]) continue;
            for (int i = 0; i < NumFECarRecords; i++)
            {
                FECarRecord* car = UnlimiterCarStable->GetCarByIndex(i);
                if (!car || car->Handle == -1 || car->Handle == 0x12345678 || UnlimiterStableCarGroups[i] != Group) continue;
                if (Pass == 0 && (Group == UnlimiterStableCarGroup_WithoutModel && StockCarsListOptions[Group] == 1)) continue; // Locked
                if (Pass == 0 && StockCarsListOptions[Group] != 2 && !UnlockSystem_IsCarUnlocked(UnlockFilter, car->Handle, PlayerNum)) continue;
                return car->Handle;
            }
        }
    }
    return 0;
}

void ValidateSelectedCars()
{
    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
    if (!StockCarsHook || !UnlimiterCarStable || !FEDatabase) return;

    // Quick Race: every race type has its own selected cars for both players
    for (int p = 0; p < 2; p++)
    {
        UserProfile* Profile = FEDatabase->CurrentUserProfiles[p];
        FEPlayerCarDB* ProfileStable = Profile ? Profile->GetPlayersCarStable() : nullptr;
        unsigned int FirstCar = 0;

        for (int r = 0; r < 11; r++)
        {
            unsigned int& SelectedCar = FEDatabase->TheQuickRaceSettings[r].SelectedCar[p];
            if (IsSelectedCarAvailable(ProfileStable, SelectedCar)) continue;
            if (!FirstCar) FirstCar = GetFirstAvailableStockCar(1, p);
            if (FirstCar) SelectedCar = FirstCar;
        }
    }

    // Career
    UserProfile* Profile = FEDatabase->CurrentUserProfiles[0];
    if (!Profile) return;
    FEPlayerCarDB* ProfileStable = Profile->GetPlayersCarStable();
    unsigned int& CurrentCar = Profile->TheCareerSettings.CurrentCar;
    if (IsSelectedCarAvailable(ProfileStable, CurrentCar)) return;

    for (int i = 0; i < NumFECarRecords; i++) // First career car, if the career has started
    {
        FECarRecord* car = ProfileStable->GetCarByIndex(i);
        if (car && car->Handle != -1 && car->MatchesFilter(0xF0002))
        {
            CurrentCar = car->Handle;
            return;
        }
    }
    CurrentCar = cFrontendDatabase_GetDefaultCar(FEDatabase); // Not started yet: the default car the game gives a new profile
}

void __fastcall UIQRCarSelect_Setup_Hook(UIQRCarSelect* carSelect, void* EDX_Unused)
{
    ValidateSelectedCars();
    UIQRCarSelect_Setup(carSelect);
}

void __fastcall UIQRCarSelect_UpdateSliders(UIQRCarSelect* carSelect, void* EDX_Unused)
{
    // The game's function finds Unlimiter stable cars through the hooked FEPlayerCarDB::GetCarRecordByHandle
    UIQRCarSelect_UpdateSliders_Game(carSelect);
}

void __fastcall UIQRCarSelect_SetListNameAndTexture(UIQRCarSelect* carSelect, void* EDX_Unused)
{
    DWORD NameHash, TextureHash;

    switch ((WORD)carSelect->filter)
    {
    case FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_STOCK: // Stock
        NameHash = CT_bStringHash("CARLIST_STOCK");
        TextureHash = CT_bStringHash("CARBUCKET_STOCKCARS");
        break;
    case FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_CAREER: // Career
        NameHash = CT_bStringHash("CARLIST_CAREER");
        TextureHash = CT_bStringHash("MAIN_ICON_CAREER");
        break;
    case FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_QUICK_RACE: // My Cars
        NameHash = CT_bStringHash("CARLIST_QUICKRACE");
        TextureHash = CT_bStringHash("CARBUCKET_CUSTOMIZECARS");
        break;
    case FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_BONUS: // Bonus
        NameHash = CT_bStringHash("CARLIST_BONUS");
        TextureHash = CT_bStringHash("CARBUCKET_BONUSCARS");
        break;
    case FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_PRESET: // Preset
        NameHash = CT_bStringHash("CARLIST_PRESET");
        TextureHash = CT_bStringHash("MAIN_ICON_CAREER");
        break;
    case FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_DEBUG: // Debug
        NameHash = CT_bStringHash("DEBUG_OPT");
        TextureHash = CT_bStringHash("MAIN_ICON_CAREER");
        break;
    default:
        NameHash = 0;
        TextureHash = 0;
        break;
    }

    char const* PackageFilename = carSelect->PackageFilename;

    FEngSetLanguageHash(PackageFilename, 0xAA9834BC, NameHash);
    FEImage* Image = FEngFindImage(PackageFilename, 0xE3B271B8);
    FEngSetTextureHash_obj(Image, TextureHash);
}

void __fastcall UIQRCarSelect_RefreshHeader(UIQRCarSelect* carSelect, void* EDX_Unused)
{
    UIQRCarSelect_UpdateSliders(carSelect, EDX_Unused);
    UIQRCarSelect_SetListNameAndTexture(carSelect, EDX_Unused);

    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
    int FEGameMode = FEDatabase->FEGameMode;
    char buf[128];
    Attrib_Instance Attrib; // Attrib::Gen::frontend

    char const* PackageFilename = carSelect->PackageFilename;

    if ((FEGameMode & 0x8000) != 0 || (FEGameMode & 1) == 0) // eFE_GAME_MODE_CAR_LOT or not eFE_GAME_MODE_CAREER (disabled for fun)
    {
        FEngSetInvisible(FEngFindObject(PackageFilename, CT_bStringHash("MARKER_APPEAR")));
        FEngSetInvisible(FEngFindObject(PackageFilename, 0xE998FE99));
    }

    FEngSetScript(PackageFilename, 0xD0F7C7CC, CT_bStringHash("HIDE"), 1);

    SelectableCar* pSelectedCar = carSelect->pSelectedCar;
    int filter = (WORD)carSelect->filter;
    FEPlayerCarDB* stable = 0;

    int iPlayerNum = carSelect->iPlayerNum;
    UserProfile* TheUserProfile = iPlayerNum <= 1 ? FEDatabase->CurrentUserProfiles[iPlayerNum] : 0;

    if (!pSelectedCar || pSelectedCar->bLocked)
    {
        FEngSetInvisible(FEngFindObject(PackageFilename, CT_bStringHash("ACCEPT_GROUP")));
    }

    if (pSelectedCar)
    {
        if ((FEGameMode & 8) == 0 && (FEGameMode & 0x40) == 0)
        {
            FEngSetVisible(FEngFindObject(PackageFilename, CT_bStringHash("SHOWCASE_REP")));
            FEngSetVisible(FEngFindObject(PackageFilename, 0x18A4384F));
        }

        FEngSetVisible(FEngFindObject(PackageFilename, CT_bStringHash("ACCEPT_GROUP")));
        cFEng_QueuePackageMessage(*(int**)cFEng_mInstance, 0x7C4583DC, PackageFilename, 0);

        int SelCarPos = bList_TraversebList(&carSelect->FilteredCarsList, pSelectedCar);
        FEPrintf(PackageFilename, CT_bStringHash("NUMBER"), "%d", SelCarPos);
        int NumCars = bList_TraversebList(&carSelect->FilteredCarsList, 0);
        FEPrintf(PackageFilename, CT_bStringHash("NUMBER_OF"), "%d", NumCars);


        if (iPlayerNum > 1) stable = 0;
        else
        {
            stable = TheUserProfile->GetPlayersCarStable();
        }

        // Use the stable we created at boot for stock cars instead
        if (StockCarsHook && ((filter & FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_STOCK) != 0)) stable = UnlimiterCarStable;

        FECarRecord* CarRecordByHandle = stable ? stable->GetCarRecordByHandle(pSelectedCar->mHandle) : 0;

        if (CarRecordByHandle && pSelectedCar->bLocked)
        {
            FEngSetScript(PackageFilename, 0xD0F7C7CC, CT_bStringHash("SHOW"), 1);
            if (IsUnlimiterStableCarWithoutModel(CarRecordByHandle))
            {
                // Locked by ListCarsWithoutModel = 1
                DWORD NoModelText = CT_bStringHash("NOT_APPLICABLE");
                FEngSetLanguageHash(PackageFilename, 0x2D25B2C4, NoModelText);
            }
            else if (CarRecordByHandle->MatchesFilter(0xF0008))
            {
                DWORD BonusUnlockText = UIQRCarSelect_GetBonusUnlockText(carSelect, EDX_Unused, CarRecordByHandle);
                if (BonusUnlockText == CT_bStringHash("CARLOT_UNLOCK_MSG_01"))
                {
                    int BonusUnlockBinNumber = UIQRCarSelect_GetBonusUnlockBinNumber(carSelect, EDX_Unused, CarRecordByHandle);
                    FEngSNPrintf(buf, 128, "blacklist_rival_%02d_aka", BonusUnlockBinNumber);
                    char* rivalname = GetLocalizedString(FEHashUpper(buf));
                    char* unlockmsg = GetLocalizedString(CT_bStringHash("CARLOT_UNLOCK_MSG_01"));
                    FEPrintf(PackageFilename, 0x2D25B2C4, unlockmsg, rivalname, BonusUnlockBinNumber);
                }
                else
                {
                    FEngSetLanguageHash(PackageFilename, 0x2D25B2C4, BonusUnlockText);
                }
            }
            else
            {
                Attrib_Gen_frontend_frontend(&Attrib, CarRecordByHandle->FEKey, 0, 0);
                int UnlockedAt = *((unsigned __int8*)Attrib.mLayoutPtr + 89) + 1; // UnlockedAt?? (frontend layout +0x59)
                //v76 = 0;
                FEngSNPrintf(buf, 128, "blacklist_rival_%02d_aka", UnlockedAt);
                char* rivalname = GetLocalizedString(FEHashUpper(buf));
                char* unlockmsg = GetLocalizedString(CT_bStringHash("CARLOT_UNLOCK_MSG_01"));
                FEPrintf(PackageFilename, 0x2D25B2C4, unlockmsg, rivalname, UnlockedAt);
                //v76 = -1;
                Attrib_Instance_dtInstance(&Attrib);
            }
        }

        if (StockCarsShowDebugName && CarRecordByHandle) // Debug text ("911 Turbo" in the FNG): pvehicle name of the car
        {
            FEString* DebugNameObj = (FEString*)FEngFindObject(PackageFilename, 0xD6D32016);
            if (DebugNameObj)
            {
                if (DebugNameObj->string.mulBufferLength < 64) FEWideString_SetLength(&DebugNameObj->string, 64); // Its buffer is 15 characters in the FNG
                FEPrintf(PackageFilename, 0xD6D32016, "%s", GetCarCollectionName(CarRecordByHandle));
                FEngSetVisible(DebugNameObj);
            }
        }
        else FEngSetInvisible(FEngFindObject(PackageFilename, 0xD6D32016));
        FEngSetInvisible(FEngFindObject(PackageFilename, 0x79D6E45C));

        if (CarRecordByHandle)
        {
        
            FEngSetTextureHash_obj(carSelect->pManuLogo, CarRecordByHandle->GetManuLogoHash());
            FEngSetTextureHash_obj(carSelect->pCarBadge, CarRecordByHandle->GetLogoHash());

    #ifdef _DEBUG
            FEObject* CarNameObj = FEngFindObject(PackageFilename, CT_bStringHash("CAR_NAME"));
            FEngSetVisible(CarNameObj);
            FEngSetColor_obj(CarNameObj, 0xFFFFFFFF);
            FEPrintf(PackageFilename, CT_bStringHash("CAR_NAME"), GetLocalizedString(CarRecordByHandle->GetNameHash()));
#endif
        }

        if (CarRecordByHandle && ((FEGameMode & 0x8000) != 0)) // eFEGameModes::eFE_GAME_MODE_CAR_LOT
        {
            FEPrintf(PackageFilename, 0x1930B057, "%$d", FEDatabase->CurrentUserProfiles[0]->TheCareerSettings.CurrentCash);

            FEPrintf(PackageFilename, 0x20C83C31, "%$d", CarRecordByHandle->GetCost());
            FEngSetLanguageHash(PackageFilename, 0xDC18C4D4, 0xA9950B93);
            FEngSetLanguageHash(PackageFilename, 0xB94139F4, 0x7010BBF2);
        }
        if ((FEGameMode & 1) == 0 || (FEGameMode & 0x8000) != 0) // eFEGameModes::eFE_GAME_MODE_CAREER || eFEGameModes::eFE_GAME_MODE_CAR_LOT
            FEngSetInvisible(carSelect->TheHeatMeter.pMeterGroup); // HeatMeter
        else
            FEngSetVisible(carSelect->TheHeatMeter.pMeterGroup); // HeatMeter
        if (CarRecordByHandle && CarRecordByHandle->CareerHandle == 0xFF)
        {
            FEngSetInvisible(carSelect->TheHeatMeter.pMeterGroup); // HeatMeter;
        }
        else if (CarRecordByHandle)
        {
            FEngSetInvisible(FEngFindObject(PackageFilename, CT_bStringHash("MARKER_APPEAR")));
            FEngSetInvisible(FEngFindObject(PackageFilename, 0xE998FE99));

            FECareerRecord* CareerRecordByHandle = stable->GetCareerRecordByHandle(CarRecordByHandle->CareerHandle);
            if (FEMarkerManager_GetNumMarkers(gFEMarkerManager, 20, 0) > 0 // FEMarkerManager::ePossibleMarker::MARKER_ADD_IMPOUND_BOX
                || *(bool*)CheatCanAddImpoundBox && !CareerRecordByHandle->TheImpoundData.ImpoundedState)
            {
                int NumMarkers = FEMarkerManager_GetNumMarkers(gFEMarkerManager, 20, 0); // FEMarkerManager::ePossibleMarker::MARKER_ADD_IMPOUND_BOX
                FEngSetVisible(FEngFindObject(PackageFilename, CT_bStringHash("MARKER_APPEAR")));
                FEPrintf(PackageFilename, 0x5B875870, "%2d", NumMarkers);
                FEPrintf(PackageFilename, CT_bStringHash("MARKER_BLOOM"), "%2d", NumMarkers);
            }
            else
            {
                FEngSetInvisible(FEngFindObject(PackageFilename, CT_bStringHash("MARKER_APPEAR")));
            }

            char ImpoundedState = CareerRecordByHandle->TheImpoundData.ImpoundedState;
            if (ImpoundedState == 4) // FEImpoundData::eImpoundReasons::IMPOUND_RELEASED
            {
                FEngSetLanguageHash(PackageFilename, CT_bStringHash("BOUNTY_HEADER"), CT_bStringHash("CS_RELEASE_HEADER"));
                FEngSetLanguageHash(PackageFilename, CT_bStringHash("UNSERVED_HEADER"), CT_bStringHash("PLAYER_FUND_HEADER"));

                FEPrintf(PackageFilename, CT_bStringHash("BOUNTY_DATA"), "%$0.0f", CarRecordByHandle->GetReleaseFromImpoundCost());
                FEPrintf(PackageFilename, CT_bStringHash("UNSERVED_DATA"), "%$d", FEDatabase->CurrentUserProfiles[0]->TheCareerSettings.CurrentCash);
                FEngSetInvisible(FEngFindObject(PackageFilename, CT_bStringHash("SHOWCASE_REP")));
            }
            else
            {
                if (ImpoundedState)
                {
                    FEngSetLanguageHash(PackageFilename, CT_bStringHash("BOUNTY_HEADER"), CT_bStringHash("CS_RELEASE_HEADER"));
                    FEngSetLanguageHash(PackageFilename, CT_bStringHash("UNSERVED_HEADER"), CT_bStringHash("PLAYER_FUND_HEADER"));
                    FEngSetLanguageHash(PackageFilename, CT_bStringHash("BOUNTY_DATA"), CT_bStringHash("CS_PENDING"));

                    FEPrintf(PackageFilename, CT_bStringHash("UNSERVED_DATA"), "%$d", FEDatabase->CurrentUserProfiles[0]->TheCareerSettings.CurrentCash);
                    FEngSetInvisible(FEngFindObject(PackageFilename, CT_bStringHash("SHOWCASE_REP")));

                    if (FEMarkerManager_GetNumMarkers(gFEMarkerManager, 21, 0) > 0 || *(bool*)CheatReleaseFromImpoundMarker)
                    {
                        int NumMarkers = FEMarkerManager_GetNumMarkers(gFEMarkerManager, 21, 0);
                        FEngSetVisible(FEngFindObject(PackageFilename, 0xE998FE99));
                        FEPrintf(PackageFilename, 0xCC59B910, "%2d", NumMarkers);
                        FEPrintf(PackageFilename, CT_bStringHash("MARKER_BLOOM2"), "%2d", NumMarkers);
                        FEngSetInvisible(FEngFindObject(PackageFilename, CT_bStringHash("MARKER_APPEAR")));
                    }
                }
                else
                {
                    FEngSetLanguageHash(PackageFilename, CT_bStringHash("BOUNTY_HEADER"), 0x17574B0E);
                    FEngSetLanguageHash(PackageFilename, CT_bStringHash("UNSERVED_HEADER"), 0x915F4D26);

                    if ((FEGameMode & 8) == 0 && (FEGameMode & 0x40) == 0) // !eFEGameModes::eFE_GAME_MODE_ONLINE && eFEGameModes::eFE_GAME_MODE_LAN
                        FEngSetVisible(FEngFindObject(PackageFilename, CT_bStringHash("SHOWCASE_REP")));

                    CareerRecordByHandle = stable->GetCareerRecordByHandle(CarRecordByHandle->CareerHandle);
                    if (CareerRecordByHandle)
                    {
                        FEPrintf(PackageFilename, CT_bStringHash("BOUNTY_DATA"), "%$d", CareerRecordByHandle->Bounty);
                        int FineValue = CareerRecordByHandle->UnservedInfractions.GetFineValue();
                        FEPrintf(PackageFilename, CT_bStringHash("UNSERVED_DATA"), "%$d", FineValue);
                    }
                }
            }

            CustomizeMeter_SetCurrent(&carSelect->TheHeatMeter, CareerRecordByHandle->GetVehicleHeat());
            CustomizeMeter_SetPreview(&carSelect->TheHeatMeter, CareerRecordByHandle->GetVehicleHeat());
            CustomizeMeter_Draw(&carSelect->TheHeatMeter);
        }
    }
    else
    {
        FEngSetLanguageHash(PackageFilename, 0x2D25B2C4, CT_bStringHash("CS_NO_CARS_IN_LIST"));
        cFEng_QueuePackageMessage(*(int**)cFEng_mInstance, 0xD9420CD5, PackageFilename, 0);
        if ((filter & FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_QUICK_RACE) != 0)
            FEngSetLanguageHash(PackageFilename, 0x36C1E04D, CT_bStringHash("CS_NO_CARS_IN_LIST_ADD_IN_MY_CAR_SCREEN"));
        else
            FEngSetLanguageHash(PackageFilename, 0x36C1E04D, CT_bStringHash("CS_NO_CARS_IN_LIST"));

        FEngSetInvisible(FEngFindObject(PackageFilename, CT_bStringHash("SHOWCASE_REP")));
        FEngSetInvisible(FEngFindObject(PackageFilename, 0x18A4384F));

        CarViewer_CancelCarLoad();

        GarageMainScreen_DisableCarRendering(GarageMainScreen_GetInstance());

        cFEng_QueuePackageMessage(*(int**)cFEng_mInstance, 0x913FA282, PackageFilename, 0);
        carSelect->bLoadingBarActive = 0;
        carSelect->tLastEventTimer.PackedTime = 0;
    }

}

void __fastcall UIQRCarSelect_ScrollLists(UIQRCarSelect* carSelect, void *EDX_Unused, int direction)
{
    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
    int FEGameMode = FEDatabase->FEGameMode;

	DWORD region = carSelect->filter & 0xFFFF0000; // reg
	DWORD list = (WORD)carSelect->filter; // Filter

    switch (direction)
    {
    case -1:
        if (list == 1) list = 64;
		else list /= 2;
        break;
    case 1:
        if (list == 64) list = 1;
        else list *=2;
        break;
    }

    carSelect->filter = region | list;
    UIQRCarSelect_RefreshCarList(carSelect, EDX_Unused);
    UIQRCarSelect_RefreshHeader(carSelect, EDX_Unused);
}

void __fastcall UIQRCarSelect_ScrollRegions(UIQRCarSelect* carSelect, void* EDX_Unused, int direction)
{
    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
    int FEGameMode = FEDatabase->FEGameMode;

    DWORD region = carSelect->filter & 0xFFFF0000; // reg
    DWORD list = (WORD)carSelect->filter; // Filter

    switch (direction)
    {
    case -1:
        if (region == 65536) region = 983040;
        else if (region == 983040) region = 524288;
        else region /= 2;
        break;
    case 1:
        if (region == 983040) region = 65536;
        else if (region == 524288) region = 983040;
        else region *= 2;
        break;
    }

    carSelect->filter = region | list;
    UIQRCarSelect_RefreshCarList(carSelect, EDX_Unused);
    UIQRCarSelect_RefreshHeader(carSelect, EDX_Unused);
}

// Get stable with player number??
FEPlayerCarDB* __fastcall sub_4061B0_Hook(cFrontendDatabase* FEDB, void* EDX_Unused, int iPlayerNum)  
{  
    if (StockCarsHook && iPlayerNum < 2)  
        return UnlimiterCarStable;  
    else  
        return reinterpret_cast<FEPlayerCarDB*(__thiscall*)(DWORD*, int)>(0x4061B0)((DWORD*)FEDB, iPlayerNum);  
}

