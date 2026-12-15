#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

// CareerUnlocker::IsCarUnlocked (0x58A5F0), using the hooked car record lookup so Unlimiter stable cars are found too
bool __cdecl CareerUnlocker_IsCarUnlocked(int eUnlockFilters, unsigned int Handle)
{
    bool UAT = *(bool*)_UnlockAllThings;
    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
    UserProfile* TheUserProfile = FEDatabase->CurrentUserProfiles[0];

    FECarRecord* carRecord = (FECarRecord*)FEPlayerCarDB_GetCarRecordByHandle(TheUserProfile->GetPlayersCarStable(), Handle);
    if (!carRecord) return UAT;

    Attrib_Instance Attrib; // Attrib::Gen::frontend
    Attrib_Gen_frontend_frontend(&Attrib, carRecord->FEKey, 0, 0);
    bool IsUnlocked = UAT || *((BYTE*)Attrib.mLayoutPtr + 89) >= TheUserProfile->TheCareerSettings.CurrentBin; // frontend layout +0x59
    Attrib_Instance_dtInstance(&Attrib);

    return IsUnlocked;
}

bool __cdecl QuickRaceUnlocker_IsCarUnlocked(int eUnlockFilters, unsigned int Handle, int a3)
{
    char UAT; // bl
    FEPlayerCarDB* PlayerCarDB; // edx MAPDST
    int CarTypeID; // eax
    FECarRecord* carRecord; // esi
    UserProfile* TheUserProfile; // edi
    BYTE CurrentBin; // dl
    bool InitiallyUnlocked;
    char IsUnlocked; // bl
    bool IsStockCareerOrMyCars; // al
    unsigned int PresetHash; // esi
    bool IsNA; // zf
    bool IsUnlockConditionNotMet; // zf
    Attrib_Instance Attrib; // [esp+Ch] [ebp-20h] BYREF, Attrib::Gen::frontend
    int v17; // [esp+28h] [ebp-4h]

    UAT = *(bool*)_UnlockAllThings;
    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;

    if (a3 < 0 || a3 >= 2)
        PlayerCarDB = 0;
    else
        PlayerCarDB = FEDatabase->CurrentUserProfiles[a3]->GetPlayersCarStable();
    carRecord = (FECarRecord*)FEPlayerCarDB_GetCarRecordByHandle(PlayerCarDB, Handle);
    if (!carRecord) return UAT;

    Attrib_Gen_frontend_frontend(&Attrib, carRecord->FEKey, 0, 0);

    TheUserProfile = FEDatabase->CurrentUserProfiles[0];
    CurrentBin = TheUserProfile->TheCareerSettings.CurrentBin;

    IsUnlocked = (*((BYTE*)Attrib.mLayoutPtr + 89) >= CurrentBin) | UAT; // frontend layout +0x59
    IsStockCareerOrMyCars = (carRecord->FilterBits & 7) != 0;
    IsNA = (carRecord->FilterBits & 0xF0000) == 0;
    v17 = 0;

    if (!IsNA && IsStockCareerOrMyCars)
    {
        CarTypeID = FECarRecord_GetType(carRecord);

        switch (CarConfigs[CarTypeID].Main.InitiallyUnlocked)
        {
        case 0:
            InitiallyUnlocked = 0;
            break;
        case 1:
            InitiallyUnlocked = 1;
            break;
        case -1:
        default:
            switch (CarTypeID)
            {
            case 5:                                   // RX8
            case 6:                                   // IMPREZAWRX
            case 8:                                   // MUSTANGGT
            case 23:                                  // SL500
            case 24:                                  // 997S
            case 47:                                  // IS300
            case 62:                                  // GTI
            case 67:                                  // GALLARDO
            case 68:                                  // COBALTSS
            case 74:                                  // PUNTO
                InitiallyUnlocked = 1;
                break;
            default:
                InitiallyUnlocked = 0;
                break;
            }
            break;
        }
        
    _ReturnIfUnlocked:
        v17 = -1;
        Attrib_Instance_dtInstance(&Attrib);
        return IsUnlocked || InitiallyUnlocked;
    }
    if ((carRecord->FilterBits & 0xF0000) == 0 || (carRecord->FilterBits & 8) == 0) // If N/A or not a bonus car
        goto _ReturnIfUnlocked;

    PresetHash = GetOriginalCarHandle(carRecord->Handle); // Unlimiter stable cars are renumbered

    // ToDo: Check unlock condition from _BonusCars.ini.
    // First, find preset in ini
    // If found, check the unlock condition type
    // If the required data for the condition is valid, go ahead.
    // If not, return the value from in-game function instead

    char* PresetName;
    int BinToBeat;

    int NumberOfBonusCars = BonusCars.size();

    // Check if any of our custom bonus cars are marked as CE only
    for (int i = 0; i < NumberOfBonusCars; i++)
    {
        if (BonusCars[i].Category == 0xF0008) // Is a bonus car
        {
            PresetName = BonusCars[i].PresetName;
            if (FEHashUpper(PresetName) == PresetHash) // If it's the preset we are checking
            {
                // If the car is marked as CE only, do CE check instead.
                if (BonusCars[i].CEOnly) goto _CEONLY;

                // Get and check if the condition is met
                int UnlockConditionType = BonusCars[i].UnlockConditionType;

                switch (UnlockConditionType)
                {
                case 0: // Initially unlocked
                    goto _Unlocked;
                    break;
                case 1: // Beat Blacklist member
                    BinToBeat = BonusCars[i].Blacklist;
                    if (CurrentBin < BinToBeat) goto _Unlocked;
                    else goto _Locked;
                    break;
                case 2: // Complete CS Event #68 (special flag)
                    if (TheUserProfile->TheCareerSettings.SpecialFlags & 0x8000) goto _Unlocked;
                    else goto _Locked;
                    break;
                case 3: // Enter "castrol" cheat code (special flag)
                    if (TheUserProfile->TheCareerSettings.SpecialFlags & 0x40000) goto _Unlocked;
                    else goto _Locked;
                    break;
                case 4: // Complete CS 100% (special flag)
                    if (*((BYTE*)&TheUserProfile->TheCareerSettings.SpecialFlags + 2) & 1) goto _Unlocked; // SpecialFlags & 0x10000 (byte read)
                    else goto _Locked;
                    break;
                case 5: // Complete Career mode at least once  (special flag)
                case 6: // Complete Game 100% (same as 5??)
                    if (TheUserProfile->TheCareerSettings.SpecialFlags & 0x4000) goto _Unlocked;
                    else goto _Locked;
                    break;
                case -1: // None (Use in game function for a hardcoded value instead)
                default:
                    goto _InGameFunction;
                    break;

                }
            }
        }
    }
    // If the preset cannot be found in the ini
    goto _InGameFunction;

_CEONLY:
    IsUnlockConditionNotMet = *(bool*)_IsCollectorsEdition == 0;
    if (IsUnlockConditionNotMet)
        goto _Locked;

_Unlocked:
    v17 = -1;
    Attrib_Instance_dtInstance(&Attrib);
    return 1;

_Locked:
    v17 = -1;
    Attrib_Instance_dtInstance(&Attrib);
    return 0;

    // If the bonus car preset isn't in the custom list, also try the in-game function
_InGameFunction:
    v17 = -1;
    Attrib_Instance_dtInstance(&Attrib);
    // The game's function looks the car up by its preset handle in the player's own stable; it can't find Unlimiter stable cars
    if (PlayerCarDB && PlayerCarDB->FindCarRecordByHandle(PresetHash))
        return QuickRaceUnlocker_IsCarUnlocked_Game(eUnlockFilters, PresetHash, a3);
    return IsUnlocked;
}