#pragma once

#include "stdafx.h"
#include "stdio.h"
#include "UnlockSystem.h"
#include "InGameFunctions.h"
#include "Helpers.h"

#include "CarPart.h"

bool __fastcall CarCustomizeManager_IsCastrolCar(CarCustomizeManager* _CarCustomizeManager, int edx_unused)
{
    bool result; // al

    int CarType; // eax
    CarType = FECarRecord_GetType(*(FECarRecord**)_FECarRecord);

    int EngineType = CarConfigs[CarType].Main.EngineType;

    if ((EngineType == -1 && CarType == 52) || EngineType == 1) // FORDGT
        result = EasterEggs_IsEasterEggUnlocked((DWORD*)gEasterEggs, 4);
    else
        result = 0;
    return result;
}

bool __fastcall CarCustomizeManager_IsRotaryCar(CarCustomizeManager* _CarCustomizeManager, int edx_unused)
{
    int CarType; // eax
    CarType = FECarRecord_GetType(*(FECarRecord**)_FECarRecord);

    int EngineType = CarConfigs[CarType].Main.EngineType;

    if (EngineType == -1) return CarType == 5 || CarType == 56; // RX7, RX8
    else return EngineType == 2;
}

int __fastcall CarCustomizeManager_GetPartPrice(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused, SelectablePart* TheSelectablePart)
{
    int PerfPartType; // ebx MAPDST
    int MaxLevel; // eax MAPDST
    int MaxPackages; // eax
    int PerfPartLevel; // edx
    int UnlockFilter; // eax MAPDST
    int CarSlotID; // [esp-Ch] [ebp-18h]
    int UpgradeLevel; // [esp-8h] [ebp-14h] MAPDST

    int Cost = 0;
    if (TheSelectablePart && !CustomizeIsInBackRoom())
    {
        if (TheSelectablePart->PerformancePkg)   // Performance Parts
        {
            PerfPartType = TheSelectablePart->PhysicsType;
            MaxLevel = Physics_Upgrades_GetMaxLevel(&_CarCustomizeManager->ThePVehicle, PerfPartType);
            PerfPartLevel = TheSelectablePart->UpgradeLevel;
            MaxPackages = CarCustomizeManager_GetMaxPackages(_CarCustomizeManager, PerfPartType);
            UpgradeLevel = PerfPartLevel - MaxLevel + MaxPackages;
            UnlockFilter = CarCustomizeManager_GetUnlockFilter();
            return UnlockSystem_GetPerfPackageCost(UnlockFilter, PerfPartType, UpgradeLevel, 0);
        }
        else
        {
            CarPart* TheCarPart = TheSelectablePart->ThePart;
            CarSlotID = TheSelectablePart->CarSlotID;

            switch (CarSlotID)// Body and Visual Parts
            {
			case CARSLOTID_VINYL_COLOUR0_0:
            case CARSLOTID_VINYL_COLOUR0_1:
            case CARSLOTID_VINYL_COLOUR0_2:
            case CARSLOTID_VINYL_COLOUR0_3:
			case CARSLOTID_HUD_BACKING_COLOUR:
			case CARSLOTID_HUD_NEEDLE_COLOUR:
			case CARSLOTID_HUD_CHARACTER_COLOUR:
                break;
            default:
                UnlockFilter = CarCustomizeManager_GetUnlockFilter();
                Cost = UnlockSystem_GetCarPartCost(UnlockFilter, CarSlotID, TheCarPart, 0);
                break;
            }
        }
    }
    return Cost;
}

// CarCustomizeManager::CanTradeIn leaves paint slots out (no trade-in for paints). The rear rim paint slot (CV) isn't one of them to the game,
// so buying or removing a rear rim paint would trade the old one in like a body part.
bool(__thiscall* CarCustomizeManager_CanTradeIn_Game)(CarCustomizeManager* _CarCustomizeManager, SelectablePart* TheSelectablePart) = (bool(__thiscall*)(CarCustomizeManager*, SelectablePart*))0x7A4A40;

bool __fastcall CarCustomizeManager_CanTradeIn(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused, SelectablePart* TheSelectablePart)
{
    if (TheSelectablePart && !TheSelectablePart->PerformancePkg && TheSelectablePart->CarSlotID == CARSLOTID_UL_PAINT_RIM_REAR) return false;
    return CarCustomizeManager_CanTradeIn_Game(_CarCustomizeManager, TheSelectablePart);
}

void __declspec(naked) CarCustomizeManager_IsCategoryNew_PartsCodeCave()
{
    _asm
    {
        ja IsNotNew
        push 0x7A50FF
        retn

        IsNotNew:
            xor al,al
            pop edi
            pop esi
            retn 4
    }
}

void __declspec(naked) CarCustomizeManager_IsCategoryNew_RimsCodeCave()
{
    _asm
    {
        xor al, al
        pop edi
        pop esi
        retn 4
    }
}

void __declspec(naked) CarCustomizeManager_IsCategoryNew_VisualCodeCave()
{
    _asm
    {
        ja IsNotNew
        push 0x7A51DF
        retn

        IsNotNew :
            xor al, al
            pop edi
            pop esi
            retn 4
    }
}

void __declspec(naked) CarCustomizeManager_IsCategoryLocked_PartsCodeCave()
{
    _asm
    {
        ja IsNotLocked
        push 0x7BAD3A
        retn

        IsNotLocked :
            xor al, al
            pop edi
            pop esi
            pop ebx
            retn 8
    }
}

void __declspec(naked) CarCustomizeManager_IsCategoryLocked_VisualCodeCave()
{
    _asm
    {
        ja IsNotLocked
        push 0x7BAEE6
        retn

        IsNotLocked :
            xor al, al
            pop edi
            pop esi
            pop ebx
            retn 8
    }
}

CarPart* __fastcall CarCustomizeManager_GetRealStockCarPart(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused, int CarSlotID)
{
	int CarType = FECarRecord_GetType(*(FECarRecord**)_FECarRecord);
	return FindPartWithLevel(CarType, CarSlotID, 0);
}

bool __fastcall CarCustomizeManager_IsFrontRimStock(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused)
{
	CarPart* StockFrontWheel = CarCustomizeManager_GetRealStockCarPart(gCarCustomizeManager, EDX_Unused, CARSLOTID_FRONT_WHEEL);
	CarPart* InstalledFrontWheel = CarCustomizeManager_GetInstalledCarPart(gCarCustomizeManager, CARSLOTID_FRONT_WHEEL);
	return StockFrontWheel == InstalledFrontWheel;
}

bool __fastcall CarCustomizeManager_IsRearRimStock(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused)
{
	CarPart* StockRearWheel = CarCustomizeManager_GetRealStockCarPart(gCarCustomizeManager, EDX_Unused, CARSLOTID_REAR_WHEEL);
	CarPart* InstalledRearWheel = CarCustomizeManager_GetInstalledCarPart(gCarCustomizeManager, CARSLOTID_REAR_WHEEL);
	return StockRearWheel == InstalledRearWheel;
}

bool __fastcall CarCustomizeManager_IsRearRimInstalled(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused)
{
	CarPart* InstalledRearWheel = CarCustomizeManager_GetInstalledCarPart(gCarCustomizeManager, CARSLOTID_REAR_WHEEL);
	return InstalledRearWheel;
}

bool __fastcall CarCustomizeManager_AreAllRimsStock(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused)
{
    return CarCustomizeManager_IsFrontRimStock(_CarCustomizeManager, 0) && 
		(!CarCustomizeManager_IsRearRimInstalled(_CarCustomizeManager, 0) || CarCustomizeManager_IsRearRimStock(_CarCustomizeManager, 0));
}

bool CarCustomizeManager_IsCareerMode_CheckTCC()
{
    bool result = 1;
    bool Test = !*(bool*)g_bTestCareerCustomization;
    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;

    if (TestCareerCustomization) Test = 1;

    if ((*(BYTE*)&FEDatabase->FEGameMode & 1) == 0 && Test) result = 0;
    return result;
}

bool CarCustomizeManager_CanEnterBackroom()
{
	cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
	int NumMarkers;

	if (CustomizeIsInBackRoom()) return 0; // Already in backroom
	if ((*(BYTE*)&FEDatabase->FEGameMode & 1)) // Career mode
	{
		// If in career mode, check number of markers
		NumMarkers = FEMarkerManager_GetNumCustomizeMarkers(gFEMarkerManager);
		if (!NumMarkers) return 0;
	}
	else // My Cars
	{
		if (!MyCarsBackroom) return 0;
	}

	return 1;
}

void __fastcall CarCustomizeManager_UpdateHeatOnVehicle(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused, SelectablePart* TheSelectablePart, FECareerRecord* TheCareerRecord)
{
    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;

    int CarType; // eax
    CarType = FECarRecord_GetType(*(FECarRecord**)_FECarRecord);

    if (TheSelectablePart && TheCareerRecord
        && !TheSelectablePart->PerformancePkg // Is not performance part
        && ((*(BYTE*)&FEDatabase->FEGameMode & 1) != 0 || *(bool*)g_bTestCareerCustomization)) // Career mode
    {
        float HeatAdjustMultiplier = CustomizeIsInBackRoom() ? 0.75f : 1.0f;
        float CustomFECoolingValue = 0.0f;

        switch (TheSelectablePart->CarSlotID) // CarSlotID
        {
		case CARSLOTID_BODY:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.BodyKits;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            else FECareerRecord_AdjustHeatOnBodyKitApplied(TheCareerRecord, HeatAdjustMultiplier);
            break;
		case CARSLOTID_SPOILER:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Spoilers;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            else FECareerRecord_AdjustHeatOnSpoilerApplied(TheCareerRecord, HeatAdjustMultiplier);
            break;
		case CARSLOTID_ROOF:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.RoofScoops;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            else FECareerRecord_AdjustHeatOnRoofScoopApplied(TheCareerRecord, HeatAdjustMultiplier);
            break;
		case CARSLOTID_HOOD:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Hoods;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            else FECareerRecord_AdjustHeatOnHoodApplied(TheCareerRecord, HeatAdjustMultiplier);
            break;
		case CARSLOTID_FRONT_WHEEL:
		case CARSLOTID_REAR_WHEEL:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Rims;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            else FECareerRecord_AdjustHeatOnRimApplied(TheCareerRecord, HeatAdjustMultiplier);
            break;
		case CARSLOTID_BASE_PAINT:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Paint;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            else FECareerRecord_AdjustHeatOnPaintApplied(TheCareerRecord, HeatAdjustMultiplier);
            break;
		case CARSLOTID_VINYL_LAYER0:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Vinyls;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            else FECareerRecord_AdjustHeatOnVinylApplied(TheCareerRecord, HeatAdjustMultiplier);
            break;
		case CARSLOTID_PAINT_RIM:
		case CARSLOTID_UL_PAINT_RIM_REAR:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.RimPaint;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            else FECareerRecord_AdjustHeatOnRimPaintApplied(TheCareerRecord, HeatAdjustMultiplier);
            break;
        case CARSLOTID_DECAL_FRONT_WINDOW_TEX0:
        case CARSLOTID_DECAL_FRONT_WINDOW_TEX1:
        case CARSLOTID_DECAL_FRONT_WINDOW_TEX2:
        case CARSLOTID_DECAL_FRONT_WINDOW_TEX3:
        case CARSLOTID_DECAL_FRONT_WINDOW_TEX4:
        case CARSLOTID_DECAL_FRONT_WINDOW_TEX5:
        case CARSLOTID_DECAL_FRONT_WINDOW_TEX6:
        case CARSLOTID_DECAL_FRONT_WINDOW_TEX7:
        case CARSLOTID_DECAL_REAR_WINDOW_TEX0:
        case CARSLOTID_DECAL_REAR_WINDOW_TEX1:
        case CARSLOTID_DECAL_REAR_WINDOW_TEX2:
        case CARSLOTID_DECAL_REAR_WINDOW_TEX3:
        case CARSLOTID_DECAL_REAR_WINDOW_TEX4:
        case CARSLOTID_DECAL_REAR_WINDOW_TEX5:
        case CARSLOTID_DECAL_REAR_WINDOW_TEX6:
        case CARSLOTID_DECAL_REAR_WINDOW_TEX7:
        case CARSLOTID_DECAL_LEFT_DOOR_TEX0:
        case CARSLOTID_DECAL_LEFT_DOOR_TEX1:
        case CARSLOTID_DECAL_LEFT_DOOR_TEX2:
        case CARSLOTID_DECAL_LEFT_DOOR_TEX3:
        case CARSLOTID_DECAL_LEFT_DOOR_TEX4:
        case CARSLOTID_DECAL_LEFT_DOOR_TEX5:
        case CARSLOTID_DECAL_LEFT_DOOR_TEX6:
        case CARSLOTID_DECAL_LEFT_DOOR_TEX7:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX0:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX1:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX2:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX3:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX4:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX5:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX6:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX7:
        case CARSLOTID_DECAL_LEFT_QUARTER_TEX0:
        case CARSLOTID_DECAL_LEFT_QUARTER_TEX1:
        case CARSLOTID_DECAL_LEFT_QUARTER_TEX2:
        case CARSLOTID_DECAL_LEFT_QUARTER_TEX3:
        case CARSLOTID_DECAL_LEFT_QUARTER_TEX4:
        case CARSLOTID_DECAL_LEFT_QUARTER_TEX5:
        case CARSLOTID_DECAL_LEFT_QUARTER_TEX6:
        case CARSLOTID_DECAL_LEFT_QUARTER_TEX7:
        case CARSLOTID_DECAL_RIGHT_QUARTER_TEX0:
        case CARSLOTID_DECAL_RIGHT_QUARTER_TEX1:
        case CARSLOTID_DECAL_RIGHT_QUARTER_TEX2:
        case CARSLOTID_DECAL_RIGHT_QUARTER_TEX3:
        case CARSLOTID_DECAL_RIGHT_QUARTER_TEX4:
        case CARSLOTID_DECAL_RIGHT_QUARTER_TEX5:
        case CARSLOTID_DECAL_RIGHT_QUARTER_TEX6:
        case CARSLOTID_DECAL_RIGHT_QUARTER_TEX7:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Decals;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            else FECareerRecord_AdjustHeatOnDecalApplied(TheCareerRecord, HeatAdjustMultiplier);
            break;
		case CARSLOTID_WINDOW_TINT:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.WindowTint;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            else FECareerRecord_AdjustHeatOnWindowTintApplied(TheCareerRecord, HeatAdjustMultiplier);
            break;
		case CARSLOTID_INTERIOR:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Interior;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_BASE:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Roof;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_FRONT_BRAKE:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Brakes;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_LEFT_HEADLIGHT:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Headlights;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_LEFT_BRAKELIGHT:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Taillights;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_LEFT_SIDE_MIRROR:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Mirrors;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_ATTACHMENT0:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Attachment0;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_ATTACHMENT1:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Attachment1;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_ATTACHMENT2:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Attachment2;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_ATTACHMENT3:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Attachment3;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_ATTACHMENT4:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Attachment4;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_ATTACHMENT5:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Attachment5;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_ATTACHMENT6:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Attachment6;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_ATTACHMENT7:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Attachment7;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_ATTACHMENT8:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Attachment8;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_ATTACHMENT9:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Attachment9;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_DRIVER:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Driver;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_LICENSE_PLATE:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.LicensePlate;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_UL_TIRE_TEXTURE:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Tires;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
		case CARSLOTID_UL_NEON:
            CustomFECoolingValue = CarConfigs[CarType].FECooling.Neon;
            if (CustomFECoolingValue != 0.0f) TheCareerRecord->VehicleHeat *= CustomFECoolingValue * HeatAdjustMultiplier;
            break;
        default:
            return;
        }
    }
}

bool __fastcall CarCustomizeManager_IsCategoryNew(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused, int MenuID)
{
	int UnlockableID = -1; // esi
	bool result = 0; // al
	int SubMenuID = -1; // esi MAPDST
	int SubMenuIDMax = -1; // esi MAPDST
	char UnlockFilter; // al

	if (*(bool*)_UnlockAllThings) return 0;

	// submenus
	switch (MenuID)
	{
	case MenuID::CustomizeCategory_Parts:
		SubMenuID = MenuID::Customize_Parts_Bodykits;
		SubMenuIDMax = MenuID::Customize_Parts_Attachments;
		break;

	case MenuID::CustomizeCategory_Performance:
		SubMenuID = MenuID::Customize_Performance_Engine;
		SubMenuIDMax = MenuID::Customize_Performance_Induction;
		break;

	case MenuID::CustomizeCategory_Visual:
		SubMenuID = MenuID::Customize_Visual_Paint;
		SubMenuIDMax = MenuID::Customize_Visual_Neon;
		break;

	case MenuID::Customize_Parts_Rims: // Rims
		SubMenuID = MenuID::Customize_Rims_First;
		SubMenuIDMax = MenuID::Customize_Rims_Min + RimBrands.size();
		break;

	case MenuID::Customize_Parts_Attachments: // Attachments
		SubMenuID = MenuID::Customize_Parts_Attachment0;
		SubMenuIDMax = MenuID::Customize_Parts_Attachment9;
		break;

	case MenuID::Customize_Parts_Damage: // Damage parts
		SubMenuID = MenuID::Customize_Parts_DamageFirst;
		SubMenuIDMax = MenuID::Customize_Parts_DamageLast;
		break;

	case MenuID::Customize_Visual_Vinyls: // Vinyls
		SubMenuID = MenuID::Customize_Vinyls_First;
		SubMenuIDMax = MenuID::Customize_Vinyls_Min + VinylGroups.size();
		break;

	case MenuID::Customize_Visual_Decals: // Decals
		SubMenuID = MenuID::Customize_Decals_Windshield;
		SubMenuIDMax = MenuID::Customize_Decals_RightQuarter;
		break;
	}

	if (SubMenuID != -1 && SubMenuIDMax != -1)
	{
		while (1)
		{
			result = CarCustomizeManager_IsCategoryNew(_CarCustomizeManager, EDX_Unused, SubMenuID);
			if (result)
				break;
			if ((int)++SubMenuID > SubMenuIDMax)
				return result;
		}
		return 1;
	}
	else
	{
		if (MenuID >= MenuID::Customize_Rims_First && MenuID <= MenuID::Customize_Rims_Last) // Rims
		{
			UnlockableID = 25;
		}
		else if (MenuID >= MenuID::Customize_Vinyls_First && MenuID <= MenuID::Customize_Vinyls_Last) // Vinyls
		{
			UnlockableID = 35;
		}
		else // Part Menus
		{
			switch (MenuID)
			{
				// Body Parts
			case MenuID::Customize_Parts_Bodykits: // Body kits
				UnlockableID = 11;
				break;
			case MenuID::Customize_Parts_Spoilers: // Spoilers
				UnlockableID = 12;
				break;
			case MenuID::Customize_Parts_Hoods: // Hoods
				UnlockableID = 14;
				break;
			case MenuID::Customize_Parts_RoofScoops: // Roof Scoops
				UnlockableID = 15;
				break;
				// unlimiter parts??

			// Performance Parts
			case MenuID::Customize_Performance_Engine: // Engine
				UnlockableID = 8;
				break;
			case MenuID::Customize_Performance_Transmission: // Transmission
				UnlockableID = 7;
				break;
			case MenuID::Customize_Performance_Chassis: // Chassis
				UnlockableID = 6;
				break;
			case MenuID::Customize_Performance_Nitrous: // Nitrous
				UnlockableID = 10;
				break;
			case MenuID::Customize_Performance_Tires: // Tires
				UnlockableID = 4;
				break;
			case MenuID::Customize_Performance_Brakes: // Brakes
				UnlockableID = 5;
				break;
			case MenuID::Customize_Performance_Induction: // Induction
				UnlockableID = 9;
				break;

				// Visual Parts
			case MenuID::Customize_Visual_Paint:
				UnlockableID = 23; // Paint
				break;
			case MenuID::Customize_Visual_RimPaint: // Rim Paint
				UnlockableID = 24;
				break;
			case MenuID::Customize_Visual_WindowTint: // Window Tint
				UnlockableID = 18;
				break;
			case MenuID::Customize_Visual_Numbers: // Numbers
				UnlockableID = 43;
				break;
			case MenuID::Customize_Visual_CustomGauges: // Custom Gauges
				UnlockableID = 17;
				break;
				// unlimiter parts??

			// Decals
			case MenuID::Customize_Decals_Windshield:
			case MenuID::Customize_Decals_RearWindow:
				UnlockableID = 44;
				break;
			case MenuID::Customize_Decals_LeftQuarter:
			case MenuID::Customize_Decals_RightQuarter:
				UnlockableID = 48;
				break;
			case MenuID::Customize_Decals_LeftDoor:
			case MenuID::Customize_Decals_RightDoor:
			case MenuID::Customize_Decals_Slot1:
			case MenuID::Customize_Decals_Slot2:
			case MenuID::Customize_Decals_Slot3:
			case MenuID::Customize_Decals_Slot4:
			case MenuID::Customize_Decals_Slot5:
			case MenuID::Customize_Decals_Slot6:
			case MenuID::Customize_Decals_Slot7:
			case MenuID::Customize_Decals_Slot8:
				UnlockableID = 46;
				break;

			default:
				UnlockableID = 0;
				break;
			}
		}

		if (UnlockableID != -1)
		{
			UnlockFilter = CarCustomizeManager_GetUnlockFilter();
			result = UnlockSystem_IsUnlockableNew(UnlockFilter, UnlockableID, -2);
		}
	}

	return result;
}

bool __fastcall CarCustomizeManager_IsPartNew(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused, SelectablePart* TheSelectablePart, int PackageLevel)
{
	int UnlockableID; // esi MAPDST
	bool result; // eax
	char UnlockFilter; // al MAPDST
	int UpgradeLevel; // esi

	if (*(bool*)_UnlockAllThings) return 0;

	if (TheSelectablePart->PerformancePkg) // Performance Part
	{
		UnlockableID = MapPerfPkgToUnlockable(TheSelectablePart->PhysicsType);
		UnlockFilter = CarCustomizeManager_GetUnlockFilter();
		result = UnlockSystem_IsUnlockableNew(UnlockFilter, UnlockableID, PackageLevel);
	}
	else // Visual Part
	{
		UnlockableID = MapCarPartToUnlockable(TheSelectablePart->CarSlotID);
		UpgradeLevel = TheSelectablePart->UpgradeLevel;
		UnlockFilter = CarCustomizeManager_GetUnlockFilter();
		result = UnlockSystem_IsUnlockableNew(UnlockFilter, UnlockableID, UpgradeLevel);
	}
	return result;
}

bool __fastcall CarCustomizeManager_IsPartLocked(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused, SelectablePart* TheSelectablePart, int PackageLevel)
{
	int PerformancePartType; // edi
	int UnlockFilter; // esi MAPDST
	bool IsInBackroom; // al MAPDST
	bool result; // eax
	int CarSlotID; // ebx
	CarPart* TheCarPart; // edi

	if (*(bool*)_UnlockAllThings) return 0;

	if (TheSelectablePart->PerformancePkg) // Performance Part
	{
		PerformancePartType = TheSelectablePart->PhysicsType;
		UnlockFilter = CarCustomizeManager_GetUnlockFilter();
		IsInBackroom = CustomizeIsInBackRoom();
		result = UnlockSystem_IsPerfPackageUnlocked(UnlockFilter, PerformancePartType, PackageLevel, 0, IsInBackroom) == 0;
	}
	else // Visual Part
	{
		CarSlotID = TheSelectablePart->CarSlotID;
		switch (CarSlotID)
		{
		case CARSLOTID_DECAL_FRONT_WINDOW_TEX0: // Window Decals
		case CARSLOTID_DECAL_FRONT_WINDOW_TEX1:
		case CARSLOTID_DECAL_FRONT_WINDOW_TEX2:
		case CARSLOTID_DECAL_FRONT_WINDOW_TEX3:
		case CARSLOTID_DECAL_FRONT_WINDOW_TEX4:
		case CARSLOTID_DECAL_FRONT_WINDOW_TEX5:
		case CARSLOTID_DECAL_FRONT_WINDOW_TEX6:
		case CARSLOTID_DECAL_FRONT_WINDOW_TEX7:
		case CARSLOTID_DECAL_REAR_WINDOW_TEX0:
		case CARSLOTID_DECAL_REAR_WINDOW_TEX1:
		case CARSLOTID_DECAL_REAR_WINDOW_TEX2:
		case CARSLOTID_DECAL_REAR_WINDOW_TEX3:
		case CARSLOTID_DECAL_REAR_WINDOW_TEX4:
		case CARSLOTID_DECAL_REAR_WINDOW_TEX5:
		case CARSLOTID_DECAL_REAR_WINDOW_TEX6:
		case CARSLOTID_DECAL_REAR_WINDOW_TEX7:
			IsInBackroom = CustomizeIsInBackRoom();
			UnlockFilter = CarCustomizeManager_GetUnlockFilter();
			result = UnlockSystem_IsUnlockableUnlocked(UnlockFilter, 44, 1, 0, IsInBackroom) == 0;
			break;
		case CARSLOTID_DECAL_LEFT_DOOR_TEX0: // Door Decals
		case CARSLOTID_DECAL_LEFT_DOOR_TEX1:
		case CARSLOTID_DECAL_LEFT_DOOR_TEX2:
		case CARSLOTID_DECAL_LEFT_DOOR_TEX3:
		case CARSLOTID_DECAL_LEFT_DOOR_TEX4:
		case CARSLOTID_DECAL_LEFT_DOOR_TEX5:
		case CARSLOTID_DECAL_RIGHT_DOOR_TEX0:
		case CARSLOTID_DECAL_RIGHT_DOOR_TEX1:
		case CARSLOTID_DECAL_RIGHT_DOOR_TEX2:
		case CARSLOTID_DECAL_RIGHT_DOOR_TEX3:
		case CARSLOTID_DECAL_RIGHT_DOOR_TEX4:
		case CARSLOTID_DECAL_RIGHT_DOOR_TEX5:
			IsInBackroom = CustomizeIsInBackRoom();
			UnlockFilter = CarCustomizeManager_GetUnlockFilter();
			result = UnlockSystem_IsUnlockableUnlocked(UnlockFilter, 46, 2, 0, IsInBackroom) == 0;
			break;
		case CARSLOTID_DECAL_LEFT_QUARTER_TEX0: // Quarter decals
		case CARSLOTID_DECAL_LEFT_QUARTER_TEX1:
		case CARSLOTID_DECAL_LEFT_QUARTER_TEX2:
		case CARSLOTID_DECAL_LEFT_QUARTER_TEX3:
		case CARSLOTID_DECAL_LEFT_QUARTER_TEX4:
		case CARSLOTID_DECAL_LEFT_QUARTER_TEX5:
		case CARSLOTID_DECAL_LEFT_QUARTER_TEX6:
		case CARSLOTID_DECAL_LEFT_QUARTER_TEX7:
		case CARSLOTID_DECAL_RIGHT_QUARTER_TEX0:
		case CARSLOTID_DECAL_RIGHT_QUARTER_TEX1:
		case CARSLOTID_DECAL_RIGHT_QUARTER_TEX2:
		case CARSLOTID_DECAL_RIGHT_QUARTER_TEX3:
		case CARSLOTID_DECAL_RIGHT_QUARTER_TEX4:
		case CARSLOTID_DECAL_RIGHT_QUARTER_TEX5:
		case CARSLOTID_DECAL_RIGHT_QUARTER_TEX6:
		case CARSLOTID_DECAL_RIGHT_QUARTER_TEX7:
			IsInBackroom = CustomizeIsInBackRoom();
			UnlockFilter = CarCustomizeManager_GetUnlockFilter();
			result = UnlockSystem_IsUnlockableUnlocked(UnlockFilter, 48, 3, 0, IsInBackroom) == 0;
			break;
		default: // Anything else
			TheCarPart = TheSelectablePart->ThePart;
			UnlockFilter = CarCustomizeManager_GetUnlockFilter();
			IsInBackroom = CustomizeIsInBackRoom();
			result = UnlockSystem_IsCarPartUnlocked(UnlockFilter, CarSlotID, TheCarPart, 0, IsInBackroom) == 0;
			break;
		}
	}
	return result;
}

bool __fastcall CarCustomizeManager_IsRimCategoryLocked(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused, unsigned int MenuID, bool Backroom)
{
	DWORD RimBrandHash = 0;
	if (*(bool*)_UnlockAllThings) return 0;

	int CurrCategoryID = MenuID - MenuID::Customize_Rims_First; 

	int RimBrandsCount = RimBrands.size();
	if (RimBrandsCount <= CurrCategoryID) return 1;

	RimBrandHash = RimBrands[CurrCategoryID].BrandNameHash;

	bTList<SelectablePart> list;
	CarCustomizeManager_GetCarPartList_Game(_CarCustomizeManager, CARSLOTID_FRONT_WHEEL, &list, RimBrandHash);
	bool result = 1;
	SelectablePart* part = list.GetHead();

	while (part != list.EndOfList())
	{
		if (CarPart_GetAppliedAttributeUParam(part->ThePart, 0xEBB03E66, 0) == RimBrandHash
			&& !CarCustomizeManager_IsPartLocked(_CarCustomizeManager, EDX_Unused, part, 0))
		{
			result = 0;
			break;
		}
		part = part->GetNext();
	}
	list.DeleteAllElements(); // same as the game's bTList<SelectablePart> cleanup (0x7B3F30 / ~bTList 0x7B3F00)

	if (Backroom && !result) result = FEMarkerManager_GetNumMarkers(gFEMarkerManager, 11, 0) <= 0;

	return result;
}

bool __fastcall CarCustomizeManager_IsVinylCategoryLocked(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused, unsigned int MenuID, bool Backroom)
{
	int VinylGroupIndex = 0;
	if (*(bool*)_UnlockAllThings) return 0;

	int CurrCategoryID = MenuID - MenuID::Customize_Vinyls_First;

	int VinylGroupsCount = VinylGroups.size();
	if (VinylGroupsCount <= CurrCategoryID) return 1;

	VinylGroupIndex = VinylGroups[CurrCategoryID].Index;

	bTList<SelectablePart> list;
	CarCustomizeManager_GetCarPartList_Game(_CarCustomizeManager, CARSLOTID_VINYL_LAYER0, &list, VinylGroupIndex);
	bool result = 1;
	SelectablePart* part = list.GetHead();

	while (part != list.EndOfList())
	{
		if ((part->ThePart->GroupNumber_UpgradeLevel & 0x1F) == VinylGroupIndex
			&& !CarCustomizeManager_IsPartLocked(_CarCustomizeManager, EDX_Unused, part, 0))
		{
			result = 0;
			break;
		}
		part = part->GetNext();
	}
	list.DeleteAllElements(); // same as the game's bTList<SelectablePart> cleanup (0x7B3F30 / ~bTList 0x7B3F00)

	if (Backroom && !result) result = FEMarkerManager_GetNumMarkers(gFEMarkerManager, 14, 0) <= 0;

	return result;
}

int CarCustomizeManager_GetNextSubMenuID(int SubMenuID, bool Backroom)
{
	int NewID = SubMenuID;

	switch (SubMenuID)
	{
		// Parts Backroom w/ BETA Compatibility
		case MenuID::Customize_Parts_RoofScoops:
			if (BETACompatibility) NewID = MenuID::Customize_Visual_CustomGauges;
			else goto DefaultNext;
			break;

		// Visual Backroom Parts
		case MenuID::Customize_Visual_Vinyls:
			if (Backroom) NewID = MenuID::Customize_Visual_Decals;
			else goto DefaultNext;
			break;
		case MenuID::Customize_Visual_Decals:
			if (Backroom) NewID = BETACompatibility ? MenuID::Customize_Visual_Driver : MenuID::Customize_Visual_CustomGauges;
			else goto DefaultNext;
			break;
		default:
		DefaultNext:
			NewID = SubMenuID + 1;
			break;
	}

	return NewID;
}

bool __fastcall CarCustomizeManager_IsCategoryLocked(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused, int MenuID, bool Backroom)
{
	int UnlockableID = -1; // esi
	bool result = 1; // al
	int SubMenuID = -1; // esi MAPDST
	int SubMenuIDMax = -1; // esi MAPDST
	char UnlockFilter; // al
	int UpgradeLevel = 0;

	if (*(bool*)_UnlockAllThings) return 0;

	// submenus
	switch (MenuID)
	{
	case MenuID::CustomizeCategory_Parts:
		SubMenuID = HPCCompatibility ? -1 : MenuID::Customize_Parts_Bodykits;
		SubMenuIDMax = HPCCompatibility ? -1 : (BETACompatibility ? MenuID::Customize_Visual_CustomGauges : MenuID::Customize_Parts_RoofScoops);
		break;

	case MenuID::CustomizeCategory_Performance:
		SubMenuID = HPCCompatibility ? -1 : MenuID::Customize_Performance_Engine;
		SubMenuIDMax = HPCCompatibility ? -1 : MenuID::Customize_Performance_Induction;
		break;

	case MenuID::CustomizeCategory_Visual:
		SubMenuID = MenuID::Customize_Visual_Paint;
		SubMenuIDMax = HPCCompatibility ? MenuID::Customize_Visual_Paint : MenuID::Customize_Visual_CustomGauges;
		break;

	case MenuID::Customize_Parts_Rims: // Rims
		SubMenuID = MenuID::Customize_Rims_First;
		SubMenuIDMax = MenuID::Customize_Rims_Min + RimBrands.size();
		break;

	case MenuID::Customize_Parts_Attachments: // Attachments
		SubMenuID = MenuID::Customize_Parts_Attachment0;
		SubMenuIDMax = MenuID::Customize_Parts_Attachment9;
		break;

	case MenuID::Customize_Parts_Damage: // Damage parts
		SubMenuID = MenuID::Customize_Parts_DamageFirst;
		SubMenuIDMax = MenuID::Customize_Parts_DamageLast;
		break;

	case MenuID::Customize_Visual_Vinyls: // Vinyls
		SubMenuID = MenuID::Customize_Vinyls_First;
		SubMenuIDMax = MenuID::Customize_Vinyls_Min + VinylGroups.size();
		break;

	case MenuID::Customize_Visual_Decals: // Decals
		SubMenuID = MenuID::Customize_Decals_Windshield;
		SubMenuIDMax = MenuID::Customize_Decals_RightQuarter;
		break;
	}

	if (SubMenuID != -1 && SubMenuIDMax != -1)
	{
		while (CarCustomizeManager_IsCategoryLocked(_CarCustomizeManager, EDX_Unused, SubMenuID, Backroom))
		{
			SubMenuID = CarCustomizeManager_GetNextSubMenuID(SubMenuID, Backroom);
			if (SubMenuID > SubMenuIDMax) return 1;
		}
		return 0;
	}
	else
	{
		if (MenuID >= MenuID::Customize_Rims_First && MenuID <= MenuID::Customize_Rims_Last) // Rims
		{
			return CarCustomizeManager_IsRimCategoryLocked(_CarCustomizeManager, EDX_Unused, MenuID, Backroom);
		}
		else if (MenuID >= MenuID::Customize_Vinyls_First && MenuID <= MenuID::Customize_Vinyls_Last) // Vinyls
		{
			return CarCustomizeManager_IsVinylCategoryLocked(_CarCustomizeManager, EDX_Unused, MenuID, Backroom);
		}
		else // Part Menus
		{
			switch (MenuID)
			{
				// Body Parts
			case MenuID::Customize_Parts_Bodykits: // Body kits
				UnlockableID = 11;
				break;
			case MenuID::Customize_Parts_Spoilers: // Spoilers
				UnlockableID = 12;
				break;
			case MenuID::Customize_Parts_Hoods: // Hoods
				UnlockableID = 14;
				break;
			case MenuID::Customize_Parts_RoofScoops: // Roof Scoops
				UnlockableID = 15;
				break;
				// unlimiter parts??

			// Performance Parts
			case MenuID::Customize_Performance_Engine: // Engine
				if (Backroom && !Physics_Upgrades_CanInstallJunkman(&_CarCustomizeManager->ThePVehicle, 4)) return 1;
				UnlockableID = 8;
				break;
			case MenuID::Customize_Performance_Transmission: // Transmission
				if (Backroom && !Physics_Upgrades_CanInstallJunkman(&_CarCustomizeManager->ThePVehicle, 3)) return 1;
				UnlockableID = 7;
				break;
			case MenuID::Customize_Performance_Chassis: // Chassis
				if (Backroom && !Physics_Upgrades_CanInstallJunkman(&_CarCustomizeManager->ThePVehicle, 2)) return 1;
				UnlockableID = 6;
				break;
			case MenuID::Customize_Performance_Nitrous: // Nitrous
				if (Backroom && !Physics_Upgrades_CanInstallJunkman(&_CarCustomizeManager->ThePVehicle, 6)) return 1;
				UnlockableID = 10;
				break;
			case MenuID::Customize_Performance_Tires: // Tires
				if (Backroom && !Physics_Upgrades_CanInstallJunkman(&_CarCustomizeManager->ThePVehicle, 0)) return 1;
				UnlockableID = 4;
				break;
			case MenuID::Customize_Performance_Brakes: // Brakes
				if (Backroom && !Physics_Upgrades_CanInstallJunkman(&_CarCustomizeManager->ThePVehicle, 1)) return 1;
				UnlockableID = 5;
				break;
			case MenuID::Customize_Performance_Induction: // Induction
				if (Backroom && !Physics_Upgrades_CanInstallJunkman(&_CarCustomizeManager->ThePVehicle, 5)) return 1;
				UnlockableID = 9;
				break;

				// Visual Parts
			case MenuID::Customize_Visual_Paint:
				UnlockableID = 23; // Paint
				break;
			case MenuID::Customize_Visual_RimPaint: // Rim Paint
				UnlockableID = 24;
				break;
			case MenuID::Customize_Visual_WindowTint: // Window Tint
				UnlockableID = 18;
				break;
			case MenuID::Customize_Visual_Numbers: // Numbers
				UnlockableID = 43;
				break;
			case MenuID::Customize_Visual_CustomGauges: // Custom Gauges
				UnlockableID = 17;
				break;
				// unlimiter parts??

			// Decals
			case MenuID::Customize_Decals_Windshield:
			case MenuID::Customize_Decals_RearWindow:
				UpgradeLevel = 1;
				UnlockableID = 44;
				break;
			case MenuID::Customize_Decals_LeftQuarter:
			case MenuID::Customize_Decals_RightQuarter:
				UpgradeLevel = 3;
				UnlockableID = 48;
				break;
			case MenuID::Customize_Decals_LeftDoor:
			case MenuID::Customize_Decals_RightDoor:
				UpgradeLevel = 2;
				UnlockableID = 46;
				break;

			case MenuID::Customize_Decals_Slot1:
			case MenuID::Customize_Decals_Slot2:
			case MenuID::Customize_Decals_Slot3:
			case MenuID::Customize_Decals_Slot4:
			case MenuID::Customize_Decals_Slot5:
			case MenuID::Customize_Decals_Slot6:
			case MenuID::Customize_Decals_Slot7:
			case MenuID::Customize_Decals_Slot8:
				switch (*(int*)CustomizeDecals_CurrentDecalLocation)
				{
				case MenuID::Customize_Decals_Windshield:
				case MenuID::Customize_Decals_RearWindow:
					UpgradeLevel = 1;
					UnlockableID = 44;
					break;
				case MenuID::Customize_Decals_LeftQuarter:
				case MenuID::Customize_Decals_RightQuarter:
					UpgradeLevel = 3;
					UnlockableID = 48;
					break;
				case MenuID::Customize_Decals_LeftDoor:
				case MenuID::Customize_Decals_RightDoor:
				default:
					UpgradeLevel = 2;
					UnlockableID = 46;
					break;
				}
				break;

			default:
				UnlockableID = 0;
				break;
			}
		}

		if (UnlockableID != -1)
		{
			UnlockFilter = CarCustomizeManager_GetUnlockFilter();
			result = Backroom
				? !UnlockSystem_IsBackroomAvailable(UnlockFilter, UnlockableID, UpgradeLevel)
				: !UnlockSystem_IsUnlockableUnlocked(UnlockFilter, UnlockableID, UpgradeLevel, 0, 0);
		}
	}

	return result;
}

DWORD __fastcall CarCustomizeManager_GetUnlockHash_CarPart(CarCustomizeManager* _CarCustomizeManager, CarPart* CarPart, int MenuID, int UpgradeLevel)
{
	bool UAT = *(bool*)_UnlockAllThings;
	DWORD UnlockHash = 0x9BB9CCC3; // ERROR_DEFAULT_STRING
	int BinToBeat;
	char UnlockStringBuf[100];
	const char* UnlockString;

	if (UAT || !CarPart) return UnlockHash;

	// Check for a custom string hash
	UnlockHash = CarPart_GetAppliedAttributeUParam(CarPart, CT_bStringHash("UNLOCK_HASH"), -1);
	if (UnlockHash != -1)
	{
		if (DoesStringExist(UnlockHash)) return UnlockHash;
	}
	// Or get the unlock string according to the unlock condition type
	// Get and check if the condition is met
	int UnlockConditionType = CarPart_GetAppliedAttributeIParam(CarPart, CT_bStringHash("UNLOCK_TYPE"), -1);

	switch (UnlockConditionType)
	{
	case 0: // Initially unlocked
		return CT_bStringHash("CUSTOMIZATION_PART_UNLOCK_MSG_06");
	case 1: // Beat Blacklist member
		BinToBeat = CarPart_GetAppliedAttributeIParam(CarPart, CT_bStringHash("UNLOCK_AT"), 17);
		if (BinToBeat < 2 || BinToBeat > 17) BinToBeat = 17;
		if (BinToBeat == 17) return CT_bStringHash("CUSTOMIZATION_PART_UNLOCK_MSG_06");
		sprintf(UnlockStringBuf, "CUSTOMIZATION_PART_UNLOCK_MSG_BL_%02d", BinToBeat);
		return bStringHash(UnlockStringBuf);
	case 2: // Complete CS Event #68 (special flag)
		return CT_bStringHash("CUSTOMIZATION_PART_UNLOCK_MSG_01");
	case 3: // Enter "castrol" cheat code (special flag)
		return CT_bStringHash("CUSTOMIZATION_PART_UNLOCK_MSG_07");
	case 4: // Complete CS 100% (special flag)
		return CT_bStringHash("CUSTOMIZATION_PART_UNLOCK_MSG_02");
	case 5: // Complete Career mode at least once  (special flag)
		return CT_bStringHash("CUSTOMIZATION_PART_UNLOCK_MSG_03");
	case 6: // Complete Game 100% (same as 5??)
		return CT_bStringHash("CUSTOMIZATION_PART_UNLOCK_MSG_04");
	case -1: // None (Use in game function instead)
	default:
		break;
	}

	//return CarCustomizeManager_GetUnlockHash(_CarCustomizeManager, MenuID, UpgradeLevel);
	if (MenuID >= MenuID::Customize_Rims_Min && MenuID <= MenuID::Customize_Rims_Last) UnlockString = "PARTS_RIMS";
	else if (MenuID >= MenuID::Customize_Vinyls_Min && MenuID <= MenuID::Customize_Vinyls_Last) UnlockString = "VISUAL_VINYLS";
	else
	{
		switch (MenuID)
		{
			// Parts
		case MenuID::Customize_Parts_Bodykits:
			UnlockString = "PARTS_BODYKITS";
			break;
		case MenuID::Customize_Parts_Spoilers:
			UnlockString = "PARTS_SPOILERS";
			break;
		case MenuID::Customize_Parts_Hoods:
			UnlockString = "PARTS_HOODS";
			break;
		case MenuID::Customize_Parts_RoofScoops:
			UnlockString = "PARTS_ROOFSCOOPS";
			break;

			// Performance
		case MenuID::Customize_Performance_Engine:
			UnlockString = "PERF_ENGINE";
			break;
		case MenuID::Customize_Performance_Transmission:
			UnlockString = "PERF_TRANSMISSION";
			break;
		case MenuID::Customize_Performance_Chassis:
			UnlockString = "PERF_SUSPENSION";
			break;
		case MenuID::Customize_Performance_Nitrous:
			UnlockString = "PERF_NITROUS";
			break;
		case MenuID::Customize_Performance_Tires:
			UnlockString = "PERF_TIRES";
			break;
		case MenuID::Customize_Performance_Brakes:
			UnlockString = "PERF_BRAKES";
			break;
		case MenuID::Customize_Performance_Induction:
			UnlockString = CarCustomizeManager_IsTurbo(_CarCustomizeManager)
				? "PERF_TURBO"
				: "PERF_SUPERCHARGER";
			break;

			// Visual
		case MenuID::Customize_Visual_Paint:
		case MenuID::Customize_Visual_RimPaint:
			UnlockString = "VISUAL_PAINT"; // Rim paints use the same Unlock ID as body paints
			break;
		case MenuID::Customize_Visual_WindowTint:
			UnlockString = "VISUAL_WINDOWTINT";
			break;
		case MenuID::Customize_Visual_Numbers:
			UnlockString = "VISUAL_NUMBERS";
			break;
		case MenuID::Customize_Visual_CustomGauges:
			UnlockString = "VISUAL_HUDS";
			break;

			// Decals
		case MenuID::Customize_Decals_Windshield:
		case MenuID::Customize_Decals_RearWindow:
			UnlockString = "VISUAL_DECALS";
			UpgradeLevel = 1;
			break;
		case MenuID::Customize_Decals_LeftQuarter:
		case MenuID::Customize_Decals_RightQuarter:
			UnlockString = "VISUAL_DECALS";
			UpgradeLevel = 3;
			break;
		case MenuID::Customize_Decals_LeftDoor:
		case MenuID::Customize_Decals_RightDoor:
			UnlockString = "VISUAL_DECALS";
			UpgradeLevel = 2;
			break;

		case MenuID::Customize_Decals_Slot1:
		case MenuID::Customize_Decals_Slot2:
		case MenuID::Customize_Decals_Slot3:
		case MenuID::Customize_Decals_Slot4:
		case MenuID::Customize_Decals_Slot5:
		case MenuID::Customize_Decals_Slot6:
		case MenuID::Customize_Decals_Slot7:
		case MenuID::Customize_Decals_Slot8:
			switch (*(int*)CustomizeDecals_CurrentDecalLocation)
			{
			case MenuID::Customize_Decals_Windshield:
			case MenuID::Customize_Decals_RearWindow:
				UnlockString = "VISUAL_DECALS";
				UpgradeLevel = 1;
				break;
			case MenuID::Customize_Decals_LeftQuarter:
			case MenuID::Customize_Decals_RightQuarter:
				UnlockString = "VISUAL_DECALS";
				UpgradeLevel = 3;
				break;
			case MenuID::Customize_Decals_LeftDoor:
			case MenuID::Customize_Decals_RightDoor:
			default:
				UnlockString = "VISUAL_DECALS";
				UpgradeLevel = 2;
				break;
			}
			break;

		default:
			return 0x9BB9CCC3;
		}
	}

	if (!UpgradeLevel) return 0x9BB9CCC3;

	snprintf(UnlockStringBuf, 100, "CUSTOMIZATION_%s_%d", UnlockString, UpgradeLevel);
	UnlockHash = bStringHash(UnlockStringBuf);

	if (DoesStringExist(UnlockHash)) return UnlockHash;

	return 0x9BB9CCC3;
}

int __fastcall CarPart_GetModelNameHash(CarPart* carPart, int edx_unused, int a5, int LOD); // shut up compiler

// Adds one part to the list, as CarCustomizeManager::GetCarPartList (0x7AF4F0) does
void CarCustomizeManager_GetCarPartList_AddPart(CarCustomizeManager* _CarCustomizeManager, void* EDX_Unused, cFrontendDatabase* FEDatabase, CarPart* part, int car_slot, int UnlockableID, bTList<SelectablePart>* the_list)
{
	int UpgradeLevel;

	if (UnlockableID == 44 || UnlockableID == 46 || UnlockableID == 48) // Unlockables with a fixed level
	{
		switch (UnlockableID)
		{
		case 44:
			UpgradeLevel = 1;
			break;
		case 46:
			UpgradeLevel = 2;
			break;
		case 48:
		default:
			UpgradeLevel = 3;
			break;
		}

		if (CustomizeIsInBackRoom() && !UnlockSystem_IsUnlockableUnlocked(2, UnlockableID, UpgradeLevel, 0, 1)) return;
	}
	else
	{
		if (CustomizeIsInBackRoom())
		{
			if (!UnlockSystem_IsCarPartUnlocked(2, car_slot, part, 0, 1)) return;
		}
		else if ((FEDatabase->CurrentUserProfiles[0]->TheCareerSettings.SpecialFlags & 0x4000) == 0
			&& (part->GroupNumber_UpgradeLevel & 0xE0) == 0xE0) return;

		UpgradeLevel = part->GroupNumber_UpgradeLevel >> 5; // The unlock string is picked by this level
	}

	SelectablePart* TheSelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
	if (!TheSelectablePart) return;

	*(DWORD*)TheSelectablePart = SelectablePart_vtable; // vptr
	TheSelectablePart->ThePart = part;
	TheSelectablePart->CarSlotID = car_slot;
	TheSelectablePart->UpgradeLevel = UpgradeLevel;
	TheSelectablePart->PhysicsType = PUT_MAX;
	TheSelectablePart->PerformancePkg = 0;
	TheSelectablePart->PartState = CPS_AVAILABLE;
	TheSelectablePart->Price = 0;
	TheSelectablePart->JunkmanPart = 0;

	int PartFlags = 1;

	if (CarCustomizeManager_IsPartLocked(_CarCustomizeManager, EDX_Unused, TheSelectablePart, 0)) PartFlags = 2;
	else if (CarCustomizeManager_IsPartNew(_CarCustomizeManager, EDX_Unused, TheSelectablePart, 0)) PartFlags = 3;

	// The game also handles performance parts here, but they never come through this list (PerformancePkg is always 0)
	FECustomizationRecord* CustRec = FEPlayerCarDB_GetCustomizationRecordByHandle(FEDatabase->CurrentUserProfiles[0]->GetPlayersCarStable(), _CarCustomizeManager->TuningCar->Customization);
	CarPart* InstalledPart = (CarPart*)FECustomizationRecord_GetInstalledPart(CustRec, FECarRecord_GetType(_CarCustomizeManager->TuningCar), car_slot);

	if (InstalledPart == TheSelectablePart->ThePart) PartFlags |= CPS_INSTALLED;
	else if (CarCustomizeManager_IsPartInCart(_CarCustomizeManager, TheSelectablePart)) PartFlags |= CPS_IN_CART;

	TheSelectablePart->PartState = (eCustomizePartState)PartFlags;
	TheSelectablePart->Price = CarCustomizeManager_GetPartPrice(_CarCustomizeManager, EDX_Unused, TheSelectablePart);

	the_list->AddTail(TheSelectablePart);
}

void __fastcall CarCustomizeManager_GetCarPartList(CarCustomizeManager* _CarCustomizeManager, void *EDX_Unused, int car_slot, bTList<SelectablePart>* the_list, unsigned int param)
{
	cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
	
	int car_type = -1;
	if (*(FECarRecord**)_FECarRecord) car_type = FECarRecord_GetType(*(FECarRecord**)_FECarRecord);

	CarPart* part = (CarPart*)CarPartDatabase_NewGetCarPart(gCarPartDB, car_type, car_slot, 0, 0, -1);
	int UnlockableID = MapCarPartToUnlockable(car_slot);

	DWORD* off_905E9C = *(DWORD**)0x905E9C;

	while (((DWORD)part & off_905E9C[3]) != 0)
	{
		bool AddThisPart;

		switch (car_slot)
		{
		case CARSLOTID_BODY:
		{
			// Only list body kits that have a LOD B model
			DWORD ModelNameHash = CarPart_GetModelNameHash(part, (int)EDX_Unused, 0, 1);
			AddThisPart = ModelNameHash && eStreamPackLoader_GetStreamingEntry((DWORD*)_StreamingSolidPackLoader, ModelNameHash);
			break;
		}

		case CARSLOTID_FRONT_WHEEL:
			AddThisPart = !param || CarPart_GetAppliedAttributeUParam(part, CT_bStringHash("BRAND_NAME"), 0) == param;
			break;

		case CARSLOTID_VINYL_LAYER0:
		{
			DWORD VinylLayerHash = GetVinylLayerHash_CarPart(part, car_type, 1);
			bool has_texture_entry = eStreamPackLoader_GetStreamingEntry((DWORD*)_StreamingTexturePackLoader, VinylLayerHash) != 0;
			bool IsCEOnly = CarPart_GetAppliedAttributeUParam(part, CT_bStringHash("BRAND_NAME"), 0) == CT_bStringHash("CEO");
			AddThisPart = has_texture_entry && (part->GroupNumber_UpgradeLevel & 0x1F) == param && (!IsCEOnly || *(bool*)_IsCollectorsEdition);
			break;
		}

		default:
			AddThisPart = true;
			break;
		}

		if (AddThisPart) CarCustomizeManager_GetCarPartList_AddPart(_CarCustomizeManager, EDX_Unused, FEDatabase, part, car_slot, UnlockableID, the_list);

		part = (CarPart*)CarPartDatabase_NewGetCarPart(gCarPartDB, car_type, car_slot, 0, part, -1);
	}
}
