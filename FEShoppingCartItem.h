#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

int __fastcall FEShoppingCartItem_GetCarPartCatHash(FEShoppingCartItem* _this, int EDX_Unused, int CarSlotID)
{
    int result;

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    switch (CarSlotID)
    {
    case CARSLOTID_BASE:
        result = CarConfigs[CarTypeID].Names.PartsRoof;
        break;
    case CARSLOTID_BODY:
        result = CarConfigs[CarTypeID].Names.PartsBodyKits;
        break;
    case CARSLOTID_FRONT_BRAKE:
        result = CarConfigs[CarTypeID].Names.PartsBrakes;
        break;
    case CARSLOTID_INTERIOR:
        result = CarConfigs[CarTypeID].Names.PartsInterior;
        break;
    case CARSLOTID_LEFT_BRAKELIGHT:
        result = CarConfigs[CarTypeID].Names.PartsTaillights;
        break;
    case CARSLOTID_LEFT_HEADLIGHT:
        result = CarConfigs[CarTypeID].Names.PartsHeadlights;
        break;
    case CARSLOTID_LEFT_SIDE_MIRROR:
        result = CarConfigs[CarTypeID].Names.PartsMirrors;
        break;
    case CARSLOTID_DRIVER:
        result = CarConfigs[CarTypeID].Names.VisualDriver;
        break;
    case CARSLOTID_SPOILER:
        result = CarConfigs[CarTypeID].Names.PartsSpoilers;
        break;
    case CARSLOTID_ATTACHMENT0:
        result = CarConfigs[CarTypeID].Names.PartsAttachment0;
        break;
    case CARSLOTID_ATTACHMENT1:
        result = CarConfigs[CarTypeID].Names.PartsAttachment1;
        break;
    case CARSLOTID_ATTACHMENT2:
        result = CarConfigs[CarTypeID].Names.PartsAttachment2;
        break;
    case CARSLOTID_ATTACHMENT3:
        result = CarConfigs[CarTypeID].Names.PartsAttachment3;
        break;
    case CARSLOTID_ATTACHMENT4:
        result = CarConfigs[CarTypeID].Names.PartsAttachment4;
        break;
    case CARSLOTID_ATTACHMENT5:
        result = CarConfigs[CarTypeID].Names.PartsAttachment5;
        break;
    case CARSLOTID_ATTACHMENT6:
        result = CarConfigs[CarTypeID].Names.PartsAttachment6;
        break;
    case CARSLOTID_ATTACHMENT7:
        result = CarConfigs[CarTypeID].Names.PartsAttachment7;
        break;
    case CARSLOTID_ATTACHMENT8:
        result = CarConfigs[CarTypeID].Names.PartsAttachment8;
        break;
    case CARSLOTID_ATTACHMENT9:
        result = CarConfigs[CarTypeID].Names.PartsAttachment9;
        break;
    case CARSLOTID_ROOF:
        result = CarConfigs[CarTypeID].Names.PartsRoofScoops;
        break;
    case CARSLOTID_HOOD:
        result = CarConfigs[CarTypeID].Names.PartsHoods;
        break;
    case CARSLOTID_UL_TIRE_TEXTURE: // HEADLIGHT
        result = CarConfigs[CarTypeID].Names.VisualTires;
        break;
    case CARSLOTID_UL_NEON: // BRAKELIGHT
        result = CarConfigs[CarTypeID].Names.VisualNeon;
        break;
    case CARSLOTID_FRONT_WHEEL:
        result = CarConfigs[CarTypeID].Names.PartsRims;
        break;
    case CARSLOTID_REAR_WHEEL:
        result = CarConfigs[CarTypeID].Names.PartsRims;
        break;
    case CARSLOTID_LICENSE_PLATE:
        result = CarConfigs[CarTypeID].Names.VisualLicensePlate;
        break;
    case CARSLOTID_BASE_PAINT:
        result = CarConfigs[CarTypeID].Names.VisualPaint;
        break;
    case CARSLOTID_VINYL_LAYER0:
        result = CarConfigs[CarTypeID].Names.VisualVinyls;
        break;
    case CARSLOTID_PAINT_RIM:
    case CARSLOTID_UL_PAINT_RIM_REAR:
        result = CarConfigs[CarTypeID].Names.VisualRimPaint;
        break;
    case CARSLOTID_DECAL_FRONT_WINDOW_TEX0:
    case CARSLOTID_DECAL_FRONT_WINDOW_TEX1:
    case CARSLOTID_DECAL_FRONT_WINDOW_TEX2:
    case CARSLOTID_DECAL_FRONT_WINDOW_TEX3:
    case CARSLOTID_DECAL_FRONT_WINDOW_TEX4:
    case CARSLOTID_DECAL_FRONT_WINDOW_TEX5:
    case CARSLOTID_DECAL_FRONT_WINDOW_TEX6:
    case CARSLOTID_DECAL_FRONT_WINDOW_TEX7:
        result = CarConfigs[CarTypeID].Names.VisualDecalsWindshield;
        break;
    case CARSLOTID_DECAL_REAR_WINDOW_TEX0:
    case CARSLOTID_DECAL_REAR_WINDOW_TEX1:
    case CARSLOTID_DECAL_REAR_WINDOW_TEX2:
    case CARSLOTID_DECAL_REAR_WINDOW_TEX3:
    case CARSLOTID_DECAL_REAR_WINDOW_TEX4:
    case CARSLOTID_DECAL_REAR_WINDOW_TEX5:
    case CARSLOTID_DECAL_REAR_WINDOW_TEX6:
    case CARSLOTID_DECAL_REAR_WINDOW_TEX7:
        result = CarConfigs[CarTypeID].Names.VisualDecalsRearWindow;
        break;
    case CARSLOTID_DECAL_LEFT_DOOR_TEX0:
    case CARSLOTID_DECAL_LEFT_DOOR_TEX1:
    case CARSLOTID_DECAL_LEFT_DOOR_TEX2:
    case CARSLOTID_DECAL_LEFT_DOOR_TEX3:
    case CARSLOTID_DECAL_LEFT_DOOR_TEX4:
    case CARSLOTID_DECAL_LEFT_DOOR_TEX5:
        result = CarConfigs[CarTypeID].Names.VisualDecalsLeftDoor;
        break;
    case CARSLOTID_DECAL_RIGHT_DOOR_TEX0:
    case CARSLOTID_DECAL_RIGHT_DOOR_TEX1:
    case CARSLOTID_DECAL_RIGHT_DOOR_TEX2:
    case CARSLOTID_DECAL_RIGHT_DOOR_TEX3:
    case CARSLOTID_DECAL_RIGHT_DOOR_TEX4:
    case CARSLOTID_DECAL_RIGHT_DOOR_TEX5:
        result = CarConfigs[CarTypeID].Names.VisualDecalsRightDoor;
        break;
    case CARSLOTID_DECAL_RIGHT_DOOR_TEX6: // DECAL_RIGHT_DOOR_TEX6
        result = CarConfigs[CarTypeID].Names.VisualNumbers;
        break;
    case CARSLOTID_DECAL_LEFT_QUARTER_TEX0:
    case CARSLOTID_DECAL_LEFT_QUARTER_TEX1:
    case CARSLOTID_DECAL_LEFT_QUARTER_TEX2:
    case CARSLOTID_DECAL_LEFT_QUARTER_TEX3:
    case CARSLOTID_DECAL_LEFT_QUARTER_TEX4:
    case CARSLOTID_DECAL_LEFT_QUARTER_TEX5:
    case CARSLOTID_DECAL_LEFT_QUARTER_TEX6:
    case CARSLOTID_DECAL_LEFT_QUARTER_TEX7:
        result = CarConfigs[CarTypeID].Names.VisualDecalsLeftQuarter;
        break;
    case CARSLOTID_DECAL_RIGHT_QUARTER_TEX0:
    case CARSLOTID_DECAL_RIGHT_QUARTER_TEX1:
    case CARSLOTID_DECAL_RIGHT_QUARTER_TEX2:
    case CARSLOTID_DECAL_RIGHT_QUARTER_TEX3:
    case CARSLOTID_DECAL_RIGHT_QUARTER_TEX4:
    case CARSLOTID_DECAL_RIGHT_QUARTER_TEX5:
    case CARSLOTID_DECAL_RIGHT_QUARTER_TEX6:
    case CARSLOTID_DECAL_RIGHT_QUARTER_TEX7:
        result = CarConfigs[CarTypeID].Names.VisualDecalsRightQuarter;
        break;
    case CARSLOTID_WINDOW_TINT:
        result = CarConfigs[CarTypeID].Names.VisualWindowTint;
        break;
    case CARSLOTID_CUSTOM_HUD:
        result = CarConfigs[CarTypeID].Names.VisualCustomGauges;
        break;
    case CARSLOTID_DAMAGE_FRONT_WINDOW:
        result = CarConfigs[CarTypeID].Names.PartsDamageFrontWindow;
        break;
    case CARSLOTID_DAMAGE_BODY:
        result = CarConfigs[CarTypeID].Names.PartsDamageBody;
        break;
    case CARSLOTID_DAMAGE_COP_LIGHTS:
        result = CarConfigs[CarTypeID].Names.PartsDamageCopLights;
        break;
    case CARSLOTID_DAMAGE_COP_SPOILER:
        result = CarConfigs[CarTypeID].Names.PartsDamageCopSpoiler;
        break;
    case CARSLOTID_DAMAGE_FRONT_WHEEL:
        result = CarConfigs[CarTypeID].Names.PartsDamageFrontWheel;
        break;
    case CARSLOTID_DAMAGE_LEFT_BRAKELIGHT:
        result = CarConfigs[CarTypeID].Names.PartsDamageLeftBrakelight;
        break;
    case CARSLOTID_DAMAGE_RIGHT_BRAKELIGHT:
        result = CarConfigs[CarTypeID].Names.PartsDamageRightBrakelight;
        break;
    case CARSLOTID_DAMAGE_LEFT_HEADLIGHT:
        result = CarConfigs[CarTypeID].Names.PartsDamageLeftHeadlight;
        break;
    case CARSLOTID_DAMAGE_RIGHT_HEADLIGHT:
        result = CarConfigs[CarTypeID].Names.PartsDamageRightHeadlight;
        break;
    case CARSLOTID_DAMAGE_HOOD:
        result = CarConfigs[CarTypeID].Names.PartsDamageHood;
        break;
    case CARSLOTID_DAMAGE_BUSHGUARD:
        result = CarConfigs[CarTypeID].Names.PartsDamageBushguard;
        break;
    case CARSLOTID_DAMAGE_FRONT_BUMPER:
        result = CarConfigs[CarTypeID].Names.PartsDamageFrontBumper;
        break;
    case CARSLOTID_DAMAGE_RIGHT_DOOR:
        result = CarConfigs[CarTypeID].Names.PartsDamageRightDoor;
        break;
    case CARSLOTID_DAMAGE_RIGHT_REAR_DOOR:
        result = CarConfigs[CarTypeID].Names.PartsDamageRightRearDoor;
        break;
    case CARSLOTID_DAMAGE_TRUNK:
        result = CarConfigs[CarTypeID].Names.PartsDamageTrunk;
        break;
    case CARSLOTID_DAMAGE_REAR_BUMPER:
        result = CarConfigs[CarTypeID].Names.PartsDamageRearBumper;
        break;
    case CARSLOTID_DAMAGE_REAR_LEFT_WINDOW:
        result = CarConfigs[CarTypeID].Names.PartsDamageRearLeftWindow;
        break;
    case CARSLOTID_DAMAGE_FRONT_LEFT_WINDOW:
        result = CarConfigs[CarTypeID].Names.PartsDamageFrontLeftWindow;
        break;
    case CARSLOTID_DAMAGE_FRONT_RIGHT_WINDOW:
        result = CarConfigs[CarTypeID].Names.PartsDamageFrontRightWindow;
        break;
    case CARSLOTID_DAMAGE_REAR_RIGHT_WINDOW:
        result = CarConfigs[CarTypeID].Names.PartsDamageRearRightWindow;
        break;
    case CARSLOTID_DAMAGE_LEFT_DOOR:
        result = CarConfigs[CarTypeID].Names.PartsDamageLeftDoor;
        break;
    case CARSLOTID_DAMAGE_LEFT_REAR_DOOR:
        result = CarConfigs[CarTypeID].Names.PartsDamageLeftRearDoor;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

unsigned int FEShoppingCartItem_GetPerfPkgCatHash(int PerfPkgType)
{
    unsigned int result; // eax

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    result = 0;
    switch (PerfPkgType)
    {
    case 0:
        result = CarConfigs[CarTypeID].Names.PerformanceTires;
        break;
    case 1:
        result = CarConfigs[CarTypeID].Names.PerformanceBrakes;
        break;
    case 2:
        result = CarConfigs[CarTypeID].Names.PerformanceChassis;
        break;
    case 3:
        result = CarConfigs[CarTypeID].Names.PerformanceTransmission;
        break;
    case 4:
        result = CarConfigs[CarTypeID].Names.PerformanceEngine;
        break;
    case 5:
        result = CarCustomizeManager_IsTurbo(gCarCustomizeManager)
            ? CarConfigs[CarTypeID].Names.PerformanceTurbo
            : CarConfigs[CarTypeID].Names.PerformanceSupercharger;
        break;
    case 6:
        result = CarConfigs[CarTypeID].Names.PerformanceNitrous;
        break;
    default:
        return result;
    }
    return result;
}

unsigned int FEShoppingCartItem_GetPerfPkgLevelHash(int PerfPkgType, int PerfPkgLevel)
{
    unsigned int result; // eax

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    switch (PerfPkgType)
    {
    case 0: // Tires
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Names.PerformanceTiresStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceTiresStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceTiresSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceTiresRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Names.PerformanceTiresPro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Names.PerformanceTiresSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Names.PerformanceTiresUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Names.PerformanceTiresJunkman;
            break;
        }
        break;
    case 1: // Brakes
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesPro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesJunkman;
            break;
        }
        break;
    case 2: // Suspension
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Names.PerformanceChassisStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceChassisStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceChassisSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceChassisRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Names.PerformanceChassisPro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Names.PerformanceChassisSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Names.PerformanceChassisUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Names.PerformanceChassisJunkman;
            break;
        }
        break;
    case 3: // Transmission
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionPro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionJunkman;
            break;
        }
        break;
    case 4: // Engine
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Names.PerformanceEngineStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceEngineStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceEngineSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceEngineRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Names.PerformanceEnginePro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Names.PerformanceEngineSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Names.PerformanceEngineUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Names.PerformanceEngineJunkman;
            break;
        }
        break;
    case 5: // Turbo/Supercharger
        if (CarCustomizeManager_IsTurbo(gCarCustomizeManager))
        {
            switch (PerfPkgLevel)
            {
            case 0:
            default:
                result = CarConfigs[CarTypeID].Names.PerformanceTurboStock;
                break;
            case 1:
                result = CarConfigs[CarTypeID].Names.PerformanceTurboStreet;
                break;
            case 2:
                result = CarConfigs[CarTypeID].Names.PerformanceTurboSuperStreet;
                break;
            case 3:
                result = CarConfigs[CarTypeID].Names.PerformanceTurboRace;
                break;
            case 4:
                result = CarConfigs[CarTypeID].Names.PerformanceTurboPro;
                break;
            case 5:
                result = CarConfigs[CarTypeID].Names.PerformanceTurboSuperPro;
                break;
            case 6:
                result = CarConfigs[CarTypeID].Names.PerformanceTurboUltimate;
                break;
            case 7:
                result = CarConfigs[CarTypeID].Names.PerformanceTurboJunkman;
                break;
            }
        }
        else
        {
            switch (PerfPkgLevel)
            {
            case 0:
            default:
                result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerStock;
                break;
            case 1:
                result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerStreet;
                break;
            case 2:
                result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerSuperStreet;
                break;
            case 3:
                result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerRace;
                break;
            case 4:
                result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerPro;
                break;
            case 5:
                result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerSuperPro;
                break;
            case 6:
                result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerUltimate;
                break;
            case 7:
                result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerJunkman;
                break;
            }
        }
        break;
    case 6: // Nitrous
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousPro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousJunkman;
            break;
        }
        break;
    }

    return result;
}

void __fastcall FEShoppingCartItem_DrawPartName(FEShoppingCartItem* cartItem, void* EDX_Unused)
{
    SelectablePart* TheSelectablePart; // esi
    int PerfPkgType; // ebx
    int PerfPkgLevel; // esi
    int PerfPkgRealLevel; // esi
    const char* PartMaterialName; // eax MAPDST
    DWORD PaintTypeNameHash; // ebp
    DWORD PaintBrandNameHash; // eax
    DWORD SpeechColourNameHash; // eax MAPDST
    ShoppingCartItem* RightDoorNumberLeft; // ebx
    ShoppingCartItem* RightDoorNumberRight; // eax
    CarPart* RightDoorNumberLeftPart; // ebp
    CarPart* RightDoorNumberRightPart; // ebx
    DWORD SlotNameHash; // ebx
    const char* Decals; // eax MAPDST
    int PartNameBufLen; // eax
    FEString* CartItemName; // ebx MAPDST
    DWORD CarSlotID; // esi MAPDST
    DWORD PartCategoryNameHash; // eax MAPDST
    const char* PartCategoryName; // eax MAPDST
    CarPart* ThePartInCart; // ebx MAPDST
    int CurrLanguage; // eax MAPDST
    DWORD PartNameHash; // eax MAPDST
    const char* PaintTypeName; // [esp-8h] [ebp-5Ch] MAPDST
    const char* LeftNumberName; // [esp-8h] [ebp-5Ch] MAPDST
    const char* SlotName; // [esp-8h] [ebp-5Ch] MAPDST
    const char* Junkman; // [esp-4h] [ebp-58h] MAPDST
    const char* PartName; // [esp-4h] [ebp-58h] MAPDST
    const char* SpeechColourName; // [esp-4h] [ebp-58h] MAPDST
    const char* RightNumberName; // [esp-4h] [ebp-58h] MAPDST
    DWORD StockHash; // [esp-4h] [ebp-58h]
    const char* RemoveDecal; // [esp-4h] [ebp-58h] MAPDST
    int InnerRadius; // [esp-4h] [ebp-58h] MAPDST
    char PartNameBuf[64]; // [esp+14h] [ebp-40h] BYREF

    TheSelectablePart = cartItem->TheItem->ToBuy;
    if (!TheSelectablePart->PerformancePkg)
    {
        switch ((DWORD)TheSelectablePart->CarSlotID)
        {
        case CARSLOTID_SPOILER:
        case CARSLOTID_ROOF:
        case CARSLOTID_HOOD:
            ThePartInCart = TheSelectablePart->ThePart;
            if (!CarPart_HasAppliedAttribute(ThePartInCart, CT_bStringHash("CARBONFIBRE")))
                goto LABEL_68;
            ThePartInCart = TheSelectablePart->ThePart;
            if (!CarPart_GetAppliedAttributeIParam(ThePartInCart, CT_bStringHash("CARBONFIBRE"), 0))
                goto LABEL_68;
            CurrLanguage = GetCurrentLanguage();
            ThePartInCart = TheSelectablePart->ThePart;
            CartItemName = cartItem->pTitle;
            CarSlotID = TheSelectablePart->CarSlotID;
            if (CurrLanguage == 1)
            {
                PartNameHash = CarPart_GetAppliedAttributeUParam(ThePartInCart, CT_bStringHash("LANGUAGEHASH"), 0);
                PartName = GetLocalizedString(PartNameHash);
                PartMaterialName = GetLocalizedString(0x5415B874);// CARBON
                PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                FEPrintf_obj(CartItemName, "%s : %s %s", PartCategoryName, PartMaterialName, PartName);
            }
            else
            {
                PartNameHash = CarPart_GetAppliedAttributeUParam(ThePartInCart, CT_bStringHash("LANGUAGEHASH"), 0);
                PartName = GetLocalizedString(PartNameHash);
                PartMaterialName = GetLocalizedString(0x5415B874);// CARBON
                PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                FEPrintf_obj(CartItemName, "%s: %s %s", PartCategoryName, PartMaterialName, PartName);
            }
            return;
        case CARSLOTID_FRONT_WHEEL:
        case CARSLOTID_REAR_WHEEL:
            ThePartInCart = TheSelectablePart->ThePart;
            if (ThePartInCart == CarCustomizeManager_GetRealStockCarPart(gCarCustomizeManager, EDX_Unused, CARSLOTID_FRONT_WHEEL))
                goto LABEL_66;
            PartNameHash = CarPart_GetAppliedAttributeUParam(ThePartInCart, CT_bStringHash("LANGUAGEHASH"), 0);
            if (PartNameHash) PartName = GetLocalizedString(PartNameHash);
            else PartName = CarPart_GetName(TheSelectablePart->ThePart);

            CarSlotID = TheSelectablePart->CarSlotID;
            SlotNameHash = CarSlotID == CARSLOTID_REAR_WHEEL ? CT_bStringHash("CUSTOMIZE_REAR_WHEEL") : CT_bStringHash("CUSTOMIZE_FRONT_WHEEL");
            SlotName = GetLocalizedString(SlotNameHash);

            bSNPrintf(PartNameBuf, 64, "%s", PartName);
            PartNameBufLen = strlen(PartNameBuf);
            if (PartNameBufLen > 0)
            {
                if (PartNameBufLen > 6 && !PartNameHash) // Cut last 6 chars if it doesn't use LANGUAGEHASH attribute
                {
                    PartNameBufLen -= 6;
                    PartNameBuf[PartNameBufLen] = '\0';
                }

                CurrLanguage = GetCurrentLanguage();
                ThePartInCart = TheSelectablePart->ThePart;
                CartItemName = cartItem->pTitle;
                
                if (CurrLanguage == 1)
                {
                    InnerRadius = (char)CarPart_GetAppliedAttributeIParam(ThePartInCart, 0xEB0101E2, 0);// INNER_RADIUS
                    PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                    PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                    FEPrintf_obj(CartItemName, "%s - %s : %s %$d\"", PartCategoryName, SlotName, PartNameBuf, InnerRadius);
                }
                else
                {
                    InnerRadius = (char)CarPart_GetAppliedAttributeIParam(ThePartInCart, 0xEB0101E2, 0);// INNER_RADIUS
                    PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                    PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                    FEPrintf_obj(CartItemName, "%s - %s: %s %$d\"", PartCategoryName, SlotName, PartNameBuf, InnerRadius);
                }
            }
            return;
        case CARSLOTID_BASE_PAINT:
        case CARSLOTID_PAINT_RIM:
        case CARSLOTID_UL_PAINT_RIM_REAR:
            if (!TheSelectablePart->ThePart) goto LABEL_66; // Rim paint Stock swatch (CustomizePaint_CreateRimPaintStockSwatch): "Return to stock"
            PaintTypeNameHash = 0xB6763CDE;         // CP_FILTER_GLOSS
            PaintBrandNameHash = CarPart_GetAppliedAttributeUParam(TheSelectablePart->ThePart, 0xEBB03E66, 0);// BRAND_NAME
            
            for (int b = 0; b < PaintGroups.size(); b++)
            {
                if (PaintGroups[b].BrandNameHash == PaintBrandNameHash)
                {
                    PaintTypeNameHash = PaintGroups[b].StringHash;
                    break;
                }
            }

            CurrLanguage = GetCurrentLanguage();
            ThePartInCart = TheSelectablePart->ThePart;
            CarSlotID = TheSelectablePart->CarSlotID;
            CartItemName = cartItem->pTitle;
            if (CurrLanguage == 1)
            {
                SpeechColourNameHash = CarPart_GetAppliedAttributeUParam(ThePartInCart, CT_bStringHash("SPEECHCOLOUR"), 0);
                SpeechColourName = GetLocalizedString(SpeechColourNameHash);
                PaintTypeName = GetLocalizedString(PaintTypeNameHash);
                PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                FEPrintf_obj(CartItemName, "%s : %s %s", PartCategoryName, PaintTypeName, SpeechColourName);
            }
            else
            {
                SpeechColourNameHash = CarPart_GetAppliedAttributeUParam(ThePartInCart, CT_bStringHash("SPEECHCOLOUR"), 0);
                SpeechColourName = GetLocalizedString(SpeechColourNameHash);
                PaintTypeName = GetLocalizedString(PaintTypeNameHash);
                PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                FEPrintf_obj(CartItemName, "%s: %s %s", PartCategoryName, PaintTypeName, SpeechColourName);
            }
            return;
        case CARSLOTID_VINYL_LAYER0:
            ThePartInCart = TheSelectablePart->ThePart;
            if (ThePartInCart)
                goto LABEL_69;
        LABEL_66:
            CurrLanguage = GetCurrentLanguage();
            CartItemName = cartItem->pTitle;
            CarSlotID = TheSelectablePart->CarSlotID;
            StockHash = 0x60A662F5;                 // CO_RETURN_TO_STOCK
            if (CurrLanguage != 1)
                goto LABEL_67;
            goto LABEL_33;
            /*
        case CARSLOTID_PAINT_RIM:                                  // PAINT_RIM
            CurrLanguage = GetCurrentLanguage();
            ThePartInCart = TheSelectablePart->ThePart;
            CartItemName = cartItem->pTitle;
            CarSlotID = TheSelectablePart->CarSlotID;
            if (CurrLanguage == 1)
            {
                SpeechColourNameHash = CarPart_GetAppliedAttributeUParam(ThePartInCart, CT_bStringHash("SPEECHCOLOUR"), 0);
                PartName = GetLocalizedString(SpeechColourNameHash);
                PartMaterialName = GetLocalizedString(0xB3100A3E);// CP_FILTER_RIM
            LABEL_62:
                PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                FEPrintf_obj(CartItemName, "%s : %s %s", PartCategoryName, PartMaterialName, PartName);
            }
            else
            {
                SpeechColourNameHash = CarPart_GetAppliedAttributeUParam(ThePartInCart, CT_bStringHash("SPEECHCOLOUR"), 0);
                PartName = GetLocalizedString(SpeechColourNameHash);
                PartMaterialName = GetLocalizedString(0xB3100A3E);
            LABEL_64:
                PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                FEPrintf_obj(CartItemName, "%s: %s %s", PartCategoryName, PartMaterialName, PartName);
            }
            return;
            */
        case CARSLOTID_DECAL_FRONT_WINDOW_TEX0:                                  // DECALS (83-130)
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
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX0:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX1:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX2:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX3:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX4:
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX5:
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
            ThePartInCart = TheSelectablePart->ThePart;
            if (ThePartInCart)
            {
                CarPart_GetAppliedAttributeUParam(ThePartInCart, 0xEBB03E66, 0);// BRAND_NAME
                ThePartInCart = TheSelectablePart->ThePart;
                CarPart_GetAppliedAttributeUParam(ThePartInCart, CT_bStringHash("NAME"), 0);
                switch ((DWORD)TheSelectablePart->CarSlotID)
                {
                case CARSLOTID_DECAL_FRONT_WINDOW_TEX0:
                case CARSLOTID_DECAL_REAR_WINDOW_TEX0:
                case CARSLOTID_DECAL_LEFT_DOOR_TEX0:
                case CARSLOTID_DECAL_RIGHT_DOOR_TEX0:
                case CARSLOTID_DECAL_LEFT_QUARTER_TEX0:
                case CARSLOTID_DECAL_RIGHT_QUARTER_TEX0:
                    SlotNameHash = CT_bStringHash("CO_DECAL_SLOT_1");
                    goto LABEL_45;
                case CARSLOTID_DECAL_FRONT_WINDOW_TEX1:
                case CARSLOTID_DECAL_REAR_WINDOW_TEX1:
                case CARSLOTID_DECAL_LEFT_DOOR_TEX1:
                case CARSLOTID_DECAL_RIGHT_DOOR_TEX1:
                case CARSLOTID_DECAL_LEFT_QUARTER_TEX1:
                case CARSLOTID_DECAL_RIGHT_QUARTER_TEX1:
                    SlotNameHash = CT_bStringHash("CO_DECAL_SLOT_2");
                    goto LABEL_45;
                case CARSLOTID_DECAL_FRONT_WINDOW_TEX2:
                case CARSLOTID_DECAL_REAR_WINDOW_TEX2:
                case CARSLOTID_DECAL_LEFT_DOOR_TEX2:
                case CARSLOTID_DECAL_RIGHT_DOOR_TEX2:
                case CARSLOTID_DECAL_LEFT_QUARTER_TEX2:
                case CARSLOTID_DECAL_RIGHT_QUARTER_TEX2:
                    SlotNameHash = CT_bStringHash("CO_DECAL_SLOT_3");
                    goto LABEL_45;
                case CARSLOTID_DECAL_FRONT_WINDOW_TEX3:
                case CARSLOTID_DECAL_REAR_WINDOW_TEX3:
                case CARSLOTID_DECAL_LEFT_DOOR_TEX3:
                case CARSLOTID_DECAL_RIGHT_DOOR_TEX3:
                case CARSLOTID_DECAL_LEFT_QUARTER_TEX3:
                case CARSLOTID_DECAL_RIGHT_QUARTER_TEX3:
                    SlotNameHash = CT_bStringHash("CO_DECAL_SLOT_4");
                    goto LABEL_45;
                case CARSLOTID_DECAL_FRONT_WINDOW_TEX4:
                case CARSLOTID_DECAL_REAR_WINDOW_TEX4:
                case CARSLOTID_DECAL_LEFT_DOOR_TEX4:
                case CARSLOTID_DECAL_RIGHT_DOOR_TEX4:
                case CARSLOTID_DECAL_LEFT_QUARTER_TEX4:
                case CARSLOTID_DECAL_RIGHT_QUARTER_TEX4:
                    SlotNameHash = CT_bStringHash("CO_DECAL_SLOT_5");
                    goto LABEL_45;
                case CARSLOTID_DECAL_FRONT_WINDOW_TEX5:
                case CARSLOTID_DECAL_REAR_WINDOW_TEX5:
                case CARSLOTID_DECAL_LEFT_DOOR_TEX5:
                case CARSLOTID_DECAL_RIGHT_DOOR_TEX5:
                case CARSLOTID_DECAL_LEFT_QUARTER_TEX5:
                case CARSLOTID_DECAL_RIGHT_QUARTER_TEX5:
                    SlotNameHash = CT_bStringHash("CO_DECAL_SLOT_6");
                    goto LABEL_45;
                case CARSLOTID_DECAL_FRONT_WINDOW_TEX6:
                case CARSLOTID_DECAL_REAR_WINDOW_TEX6:
                case CARSLOTID_DECAL_LEFT_QUARTER_TEX6:
                case CARSLOTID_DECAL_RIGHT_QUARTER_TEX6:
                    SlotNameHash = CT_bStringHash("CO_DECAL_SLOT_7");
                    goto LABEL_45;
                case CARSLOTID_DECAL_FRONT_WINDOW_TEX7:
                case CARSLOTID_DECAL_REAR_WINDOW_TEX7:
                case CARSLOTID_DECAL_LEFT_QUARTER_TEX7:
                case CARSLOTID_DECAL_RIGHT_QUARTER_TEX7:
                    SlotNameHash = CT_bStringHash("CO_DECAL_SLOT_8");
                    //goto LABEL_45;
                LABEL_45:
                    CurrLanguage = GetCurrentLanguage();
                    ThePartInCart = TheSelectablePart->ThePart;
                    CartItemName = cartItem->pTitle;
                    CarSlotID = TheSelectablePart->CarSlotID;
                    if (CurrLanguage == 1)
                    {
                        PartName = CarPart_GetName(ThePartInCart);
                        SlotName = GetLocalizedString(SlotNameHash);
                        PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                        PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                        Decals = GetLocalizedString(0x955980BC);// CO_DECALS
                        FEPrintf_obj(CartItemName, "%s : %s %s %s", Decals, PartCategoryName, SlotName, PartName);
                    }
                    else
                    {
                        PartName = CarPart_GetName(ThePartInCart);
                        SlotName = GetLocalizedString(SlotNameHash);
                        PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                        PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                        Decals = GetLocalizedString(0x955980BC);
                        FEPrintf_obj(CartItemName, "%s: %s %s %s", Decals, PartCategoryName, SlotName, PartName);
                    }
                    break;
                default:
                    CurrLanguage = GetCurrentLanguage();
                    ThePartInCart = TheSelectablePart->ThePart;
                    CartItemName = cartItem->pTitle;
                    CarSlotID = TheSelectablePart->CarSlotID;
                    if (CurrLanguage == 1)
                    {
                        PartName = CarPart_GetName(ThePartInCart);
                        PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                        PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                        Decals = GetLocalizedString(0x955980BC);
                        FEPrintf_obj(CartItemName, "%s : %s %s", Decals, PartCategoryName, PartName);
                    }
                    else
                    {
                        PartName = CarPart_GetName(ThePartInCart);
                        PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                        PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                        Decals = GetLocalizedString(0x955980BC);
                        FEPrintf_obj(CartItemName, "%s: %s %s", Decals, PartCategoryName, PartName);
                    }
                    break;
                }
            }
            else
            {
                CurrLanguage = GetCurrentLanguage();
                CartItemName = cartItem->pTitle;
                CarSlotID = TheSelectablePart->CarSlotID;
                if (CurrLanguage == 1)
                {
                    RemoveDecal = GetLocalizedString(0x7177DC17);
                    PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                    PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                    Decals = GetLocalizedString(0x955980BC);
                    FEPrintf_obj(CartItemName, "%s : %s - %s", Decals, PartCategoryName, RemoveDecal);
                }
                else
                {
                    RemoveDecal = GetLocalizedString(0x7177DC17);
                    PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                    PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                    Decals = GetLocalizedString(0x955980BC);
                    FEPrintf_obj(CartItemName, "%s: %s - %s", Decals, PartCategoryName, RemoveDecal);
                }
            }
            return;
        case CARSLOTID_DECAL_RIGHT_DOOR_TEX6:
            RightDoorNumberLeft = CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, CARSLOTID_DECAL_RIGHT_DOOR_TEX6);
            RightDoorNumberRight = CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, CARSLOTID_DECAL_RIGHT_DOOR_TEX7);
            if (!RightDoorNumberLeft || !RightDoorNumberRight)
                return;
            RightDoorNumberLeftPart = RightDoorNumberLeft->ToBuy->ThePart;
            RightDoorNumberRightPart = RightDoorNumberRight->ToBuy->ThePart;
            if (RightDoorNumberLeftPart && RightDoorNumberRightPart)
            {
                CurrLanguage = GetCurrentLanguage();
                CarSlotID = TheSelectablePart->CarSlotID;
                CartItemName = cartItem->pTitle;
                if (CurrLanguage == 1)
                {
                    RightNumberName = CarPart_GetName(RightDoorNumberRightPart);
                    LeftNumberName = CarPart_GetName(RightDoorNumberLeftPart);
                    PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                    PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                    FEPrintf_obj(CartItemName, "%s : %s%s", PartCategoryName, LeftNumberName, RightNumberName);
                }
                else
                {
                    RightNumberName = CarPart_GetName(RightDoorNumberRightPart);
                    LeftNumberName = CarPart_GetName(RightDoorNumberLeftPart);
                    PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                    PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                    FEPrintf_obj(CartItemName, "%s: %s%s", PartCategoryName, LeftNumberName, RightNumberName);
                }
                return;
            }
            CurrLanguage = GetCurrentLanguage();
            CartItemName = cartItem->pTitle;
            CarSlotID = TheSelectablePart->CarSlotID;
            StockHash = 0xBE434A38;                 // CN_REMOVE_NUMBERS
            if (CurrLanguage == 1)
            {
            LABEL_33:
                PartName = GetLocalizedString(StockHash);
                goto LABEL_76;
            }
        LABEL_67:
            PartName = GetLocalizedString(StockHash);
            goto LABEL_78;
        default:
        LABEL_68:
            ThePartInCart = TheSelectablePart->ThePart;
        LABEL_69:
            if (!CarPart_HasAppliedAttribute(ThePartInCart, CT_bStringHash("LANGUAGEHASH")))
            {
                CurrLanguage = GetCurrentLanguage();
                ThePartInCart = TheSelectablePart->ThePart;
                CartItemName = cartItem->pTitle;
                CarSlotID = TheSelectablePart->CarSlotID;
                if (CurrLanguage == 1)
                {
                    PartName = CarPart_GetName(ThePartInCart);
                LABEL_76:
                    PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                    PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                    FEPrintf_obj(CartItemName, "%s : %s", PartCategoryName, PartName);
                }
                else
                {
                    PartName = CarPart_GetName(ThePartInCart);
                LABEL_78:
                    PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                    PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                    FEPrintf_obj(CartItemName, "%s: %s", PartCategoryName, PartName);
                }
                return;
            }
            CurrLanguage = GetCurrentLanguage();
            ThePartInCart = TheSelectablePart->ThePart;
            CartItemName = cartItem->pTitle;
            CarSlotID = TheSelectablePart->CarSlotID;
            if (CurrLanguage == 1)
            {
                PartNameHash = CarPart_GetAppliedAttributeUParam(ThePartInCart, CT_bStringHash("LANGUAGEHASH"), 0);
                PartName = GetLocalizedString(PartNameHash);
                PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
                PartCategoryName = GetLocalizedString(PartCategoryNameHash);
                FEPrintf_obj(CartItemName, "%s : %s", PartCategoryName, PartName);
                return;
            }
            PartNameHash = CarPart_GetAppliedAttributeUParam(ThePartInCart, CT_bStringHash("LANGUAGEHASH"), 0);
            PartName = GetLocalizedString(PartNameHash);
            PartCategoryNameHash = FEShoppingCartItem_GetCarPartCatHash(cartItem, 0, CarSlotID);
            break;
        }

        PartCategoryName = GetLocalizedString(PartCategoryNameHash);
        FEPrintf_obj(CartItemName, "%s: %s", PartCategoryName, PartName);
        return;
    }
    PerfPkgType = TheSelectablePart->PhysicsType;
    PerfPkgLevel = TheSelectablePart->UpgradeLevel;
    
    switch (PerfPkgLevel)
    {
    case 0:
        PerfPkgRealLevel = 0; // stock
        break;
    case 7:
        PerfPkgRealLevel = 7; // junkman
        break;
    default:
        PerfPkgRealLevel = PerfPkgLevel
            - Physics_Upgrades_GetMaxLevel(&gCarCustomizeManager->ThePVehicle, PerfPkgType)
            + 6;
        break;
    }

    CurrLanguage = GetCurrentLanguage();
    CartItemName = cartItem->pTitle;
    if (CurrLanguage == 1)
    {
        PartNameHash = FEShoppingCartItem_GetPerfPkgLevelHash(PerfPkgType, PerfPkgRealLevel);
        PartName = GetLocalizedString(PartNameHash);
        PartCategoryNameHash = FEShoppingCartItem_GetPerfPkgCatHash(PerfPkgType);

        PartCategoryName = GetLocalizedString(PartCategoryNameHash);
        FEPrintf_obj(CartItemName, "%s : %s", PartCategoryName, PartName);
        return;
    }
    PartNameHash = FEShoppingCartItem_GetPerfPkgLevelHash(PerfPkgType, PerfPkgRealLevel);
    PartName = GetLocalizedString(PartNameHash);
    PartCategoryNameHash = FEShoppingCartItem_GetPerfPkgCatHash(PerfPkgType);

    PartCategoryName = GetLocalizedString(PartCategoryNameHash);
    FEPrintf_obj(CartItemName, "%s: %s", PartCategoryName, PartName);
    return;
}