#include "stdio.h"
#include "InGameFunctions.h"
#include "CarCustomizeManager.h"
#include "CustomizeShoppingCart.h"
#include "SetStockRimOption.h"
#include "Helpers.h"
#include "UnlimiterData.h"
#include "IconScroller.h"

int CustomizeSub_GetNumDecals(FECustomizationRecord* CustomizationRecord, int CarTypeID, int DecalLocation)
{
    int NumDecals = 0;
    RideInfo TheRideInfo;

    RideInfo_Init(&TheRideInfo, CarTypeID, 0, 0, 0);
    FECustomizationRecord_WriteRecordIntoRide(CustomizationRecord, &TheRideInfo);

    CarPart* DecalPart = RideInfo_GetPart(&TheRideInfo, DecalLocation);
        //FECustomizationRecord_GetInstalledPart(CustomizationRecord, CarTypeID, DecalLocation);
    
    if (DecalPart) // look for the NUM_DECALS attribute
    {
        NumDecals = CarPart_GetAppliedAttributeIParam(DecalPart, CT_bStringHash("NUM_DECALS"), GetDefaultNumDecals(DecalLocation));
        if (NumDecals < 0 || NumDecals >= 8) NumDecals = 1;
    }

    return NumDecals;
}

bool CustomizeSub_HasDecals(FECustomizationRecord* CustomizationRecord, int CarTypeID)
{
    bool result = false;

    for (int i = CARSLOTID_DECAL_MODEL_FIRST; i <= CARSLOTID_DECAL_MODEL_LAST; i++)
    {
        if (CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, i))
        {
            result = true;
            break;
        }
    }

    return result;
}

void __fastcall CustomizeSub_AddAttachmentsToMenu(CustomizeSub* _CustomizeSub, void* EDX_Unused)
{
    CustomizeCategoryScreen* _CustomizeCategoryScreen = _CustomizeSub; // esi

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    int CurrAttachment = 1;
    int NumAttachments = CarConfigs[CarTypeID].Parts.Attachments;

    if (CurrAttachment <= NumAttachments)
    {
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsAttachment0,
            CarConfigs[CarTypeID].Names.PartsAttachment0,
            MenuID::Customize_Parts_Attachments + CurrAttachment++);
    }
    if (CurrAttachment <= NumAttachments)
    {
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsAttachment1,
            CarConfigs[CarTypeID].Names.PartsAttachment1,
            MenuID::Customize_Parts_Attachments + CurrAttachment++);
    }
    if (CurrAttachment <= NumAttachments)
    {
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsAttachment2,
            CarConfigs[CarTypeID].Names.PartsAttachment2,
            MenuID::Customize_Parts_Attachments + CurrAttachment++);
    }
    if (CurrAttachment <= NumAttachments)
    {
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsAttachment3,
            CarConfigs[CarTypeID].Names.PartsAttachment3,
            MenuID::Customize_Parts_Attachments + CurrAttachment++);
    }
    if (CurrAttachment <= NumAttachments)
    {
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsAttachment4,
            CarConfigs[CarTypeID].Names.PartsAttachment4,
            MenuID::Customize_Parts_Attachments + CurrAttachment++);
    }
    if (CurrAttachment <= NumAttachments)
    {
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsAttachment5,
            CarConfigs[CarTypeID].Names.PartsAttachment5,
            MenuID::Customize_Parts_Attachments + CurrAttachment++);
    }
    if (CurrAttachment <= NumAttachments)
    {
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsAttachment6,
            CarConfigs[CarTypeID].Names.PartsAttachment6,
            MenuID::Customize_Parts_Attachments + CurrAttachment++);
    }
    if (CurrAttachment <= NumAttachments)
    {
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsAttachment7,
            CarConfigs[CarTypeID].Names.PartsAttachment7,
            MenuID::Customize_Parts_Attachments + CurrAttachment++);
    }
    if (CurrAttachment <= NumAttachments)
    {
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsAttachment8,
            CarConfigs[CarTypeID].Names.PartsAttachment8,
            MenuID::Customize_Parts_Attachments + CurrAttachment++);
    }
    if (CurrAttachment <= NumAttachments)
    {
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsAttachment9,
            CarConfigs[CarTypeID].Names.PartsAttachment9,
            MenuID::Customize_Parts_Attachments + CurrAttachment++);
    }
}

// Damage part menus ([CarRenderInfo] UseDamageSlotsForCustomization, [Parts] Damage<Key>)
void __fastcall CustomizeSub_AddDamagePartsToMenu(CustomizeSub* _CustomizeSub, void* EDX_Unused)
{
    CustomizeCategoryScreen* _CustomizeCategoryScreen = _CustomizeSub;

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    if (CarConfigs[CarTypeID].Parts.DamageFrontWindow)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageFrontWindow,
            CarConfigs[CarTypeID].Names.PartsDamageFrontWindow,
            MenuID::Customize_Parts_DamageFrontWindow);
    if (CarConfigs[CarTypeID].Parts.DamageBody)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageBody,
            CarConfigs[CarTypeID].Names.PartsDamageBody,
            MenuID::Customize_Parts_DamageBody);
    if (CarConfigs[CarTypeID].Parts.DamageCopLights)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageCopLights,
            CarConfigs[CarTypeID].Names.PartsDamageCopLights,
            MenuID::Customize_Parts_DamageCopLights);
    if (CarConfigs[CarTypeID].Parts.DamageCopSpoiler)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageCopSpoiler,
            CarConfigs[CarTypeID].Names.PartsDamageCopSpoiler,
            MenuID::Customize_Parts_DamageCopSpoiler);
    if (CarConfigs[CarTypeID].Parts.DamageFrontWheel)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageFrontWheel,
            CarConfigs[CarTypeID].Names.PartsDamageFrontWheel,
            MenuID::Customize_Parts_DamageFrontWheel);
    if (CarConfigs[CarTypeID].Parts.DamageLeftBrakelight)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageLeftBrakelight,
            CarConfigs[CarTypeID].Names.PartsDamageLeftBrakelight,
            MenuID::Customize_Parts_DamageLeftBrakelight);
    if (CarConfigs[CarTypeID].Parts.DamageRightBrakelight)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageRightBrakelight,
            CarConfigs[CarTypeID].Names.PartsDamageRightBrakelight,
            MenuID::Customize_Parts_DamageRightBrakelight);
    if (CarConfigs[CarTypeID].Parts.DamageLeftHeadlight)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageLeftHeadlight,
            CarConfigs[CarTypeID].Names.PartsDamageLeftHeadlight,
            MenuID::Customize_Parts_DamageLeftHeadlight);
    if (CarConfigs[CarTypeID].Parts.DamageRightHeadlight)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageRightHeadlight,
            CarConfigs[CarTypeID].Names.PartsDamageRightHeadlight,
            MenuID::Customize_Parts_DamageRightHeadlight);
    if (CarConfigs[CarTypeID].Parts.DamageHood)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageHood,
            CarConfigs[CarTypeID].Names.PartsDamageHood,
            MenuID::Customize_Parts_DamageHood);
    if (CarConfigs[CarTypeID].Parts.DamageBushguard)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageBushguard,
            CarConfigs[CarTypeID].Names.PartsDamageBushguard,
            MenuID::Customize_Parts_DamageBushguard);
    if (CarConfigs[CarTypeID].Parts.DamageFrontBumper)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageFrontBumper,
            CarConfigs[CarTypeID].Names.PartsDamageFrontBumper,
            MenuID::Customize_Parts_DamageFrontBumper);
    if (CarConfigs[CarTypeID].Parts.DamageRightDoor)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageRightDoor,
            CarConfigs[CarTypeID].Names.PartsDamageRightDoor,
            MenuID::Customize_Parts_DamageRightDoor);
    if (CarConfigs[CarTypeID].Parts.DamageRightRearDoor)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageRightRearDoor,
            CarConfigs[CarTypeID].Names.PartsDamageRightRearDoor,
            MenuID::Customize_Parts_DamageRightRearDoor);
    if (CarConfigs[CarTypeID].Parts.DamageTrunk)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageTrunk,
            CarConfigs[CarTypeID].Names.PartsDamageTrunk,
            MenuID::Customize_Parts_DamageTrunk);
    if (CarConfigs[CarTypeID].Parts.DamageRearBumper)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageRearBumper,
            CarConfigs[CarTypeID].Names.PartsDamageRearBumper,
            MenuID::Customize_Parts_DamageRearBumper);
    if (CarConfigs[CarTypeID].Parts.DamageRearLeftWindow)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageRearLeftWindow,
            CarConfigs[CarTypeID].Names.PartsDamageRearLeftWindow,
            MenuID::Customize_Parts_DamageRearLeftWindow);
    if (CarConfigs[CarTypeID].Parts.DamageFrontLeftWindow)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageFrontLeftWindow,
            CarConfigs[CarTypeID].Names.PartsDamageFrontLeftWindow,
            MenuID::Customize_Parts_DamageFrontLeftWindow);
    if (CarConfigs[CarTypeID].Parts.DamageFrontRightWindow)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageFrontRightWindow,
            CarConfigs[CarTypeID].Names.PartsDamageFrontRightWindow,
            MenuID::Customize_Parts_DamageFrontRightWindow);
    if (CarConfigs[CarTypeID].Parts.DamageRearRightWindow)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageRearRightWindow,
            CarConfigs[CarTypeID].Names.PartsDamageRearRightWindow,
            MenuID::Customize_Parts_DamageRearRightWindow);
    if (CarConfigs[CarTypeID].Parts.DamageLeftDoor)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageLeftDoor,
            CarConfigs[CarTypeID].Names.PartsDamageLeftDoor,
            MenuID::Customize_Parts_DamageLeftDoor);
    if (CarConfigs[CarTypeID].Parts.DamageLeftRearDoor)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsDamageLeftRearDoor,
            CarConfigs[CarTypeID].Names.PartsDamageLeftRearDoor,
            MenuID::Customize_Parts_DamageLeftRearDoor);
}

int __fastcall CustomizeSub_SetupParts(CustomizeSub* _CustomizeSub, void* EDX_Unused)
{
    CustomizeCategoryScreen* _CustomizeCategoryScreen; // esi
    unsigned int InitialPosition; // eax
    
    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    _CustomizeCategoryScreen = _CustomizeSub;
    _CustomizeSub->TitleHash = CustomizeIsInBackRoom() != 0
        ? CarConfigs[CarTypeID].Names.BackroomParts
        : CarConfigs[CarTypeID].Names.Parts;
    CustomizeSetInParts(1);
    _CustomizeCategoryScreen->BackToPkg = *(char**)g_pCustomizeMainPkg;

    if (CustomizeIsInBackRoom())
    {
        if (CarConfigs[CarTypeID].Parts.BodyKits)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.BackroomPartsBodyKits,
            CarConfigs[CarTypeID].Names.PartsBodyKits,
            MenuID::Customize_Parts_Bodykits);
        if (CarConfigs[CarTypeID].Parts.Spoilers)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizeSpoilerPkg,
            CarConfigs[CarTypeID].Icons.BackroomPartsSpoilers,
            CarConfigs[CarTypeID].Names.PartsSpoilers,
            MenuID::Customize_Parts_Spoilers);
        if (CarConfigs[CarTypeID].Parts.Rims)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizeSubTopPkg,
            CarConfigs[CarTypeID].Icons.BackroomPartsRims,
            CarConfigs[CarTypeID].Names.PartsRims,
            MenuID::Customize_Parts_Rims);
        if (CarConfigs[CarTypeID].Parts.Hoods)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.BackroomPartsHoods,
            CarConfigs[CarTypeID].Names.PartsHoods,
            MenuID::Customize_Parts_Hoods);
        if (CarConfigs[CarTypeID].Parts.RoofScoops)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.BackroomPartsRoofScoops,
            CarConfigs[CarTypeID].Names.PartsRoofScoops,
            MenuID::Customize_Parts_RoofScoops);
        if (BETACompatibility && CarConfigs[CarTypeID].Visual.CustomGauges)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizeHudPkg,
            CarConfigs[CarTypeID].Icons.BackroomVisualCustomGauges,
            CarConfigs[CarTypeID].Names.VisualCustomGauges,
            MenuID::Customize_Visual_CustomGauges);
    }
    else
    {
        if (CarConfigs[CarTypeID].Parts.BodyKits)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsBodyKits,
            CarConfigs[CarTypeID].Names.PartsBodyKits,
            MenuID::Customize_Parts_Bodykits);
        if (CarConfigs[CarTypeID].Parts.Spoilers)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizeSpoilerPkg,
            CarConfigs[CarTypeID].Icons.PartsSpoilers,
            CarConfigs[CarTypeID].Names.PartsSpoilers,
            MenuID::Customize_Parts_Spoilers);
        if (CarConfigs[CarTypeID].Parts.Rims)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizeSubTopPkg,
            CarConfigs[CarTypeID].Icons.PartsRims,
            CarConfigs[CarTypeID].Names.PartsRims,
            MenuID::Customize_Parts_Rims);
        if (CarConfigs[CarTypeID].Parts.Hoods)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsHoods,
            CarConfigs[CarTypeID].Names.PartsHoods,
            MenuID::Customize_Parts_Hoods);
        if (CarConfigs[CarTypeID].Parts.RoofScoops)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsRoofScoops,
            CarConfigs[CarTypeID].Names.PartsRoofScoops,
            MenuID::Customize_Parts_RoofScoops);
        // New options
        if (CarConfigs[CarTypeID].Parts.Interior)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsInterior,
            CarConfigs[CarTypeID].Names.PartsInterior,
            MenuID::Customize_Parts_Interior);
        if (CarConfigs[CarTypeID].Parts.Roof)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsRoof,
            CarConfigs[CarTypeID].Names.PartsRoof,
            MenuID::Customize_Parts_Roof);
        if (CarConfigs[CarTypeID].Parts.Brakes)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsBrakes,
            CarConfigs[CarTypeID].Names.PartsBrakes,
            MenuID::Customize_Parts_Brakes);
        if (CarConfigs[CarTypeID].Parts.Headlights)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsHeadlights,
            CarConfigs[CarTypeID].Names.PartsHeadlights,
            MenuID::Customize_Parts_Headlights);
        if (CarConfigs[CarTypeID].Parts.Taillights)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsTaillights,
            CarConfigs[CarTypeID].Names.PartsTaillights,
            MenuID::Customize_Parts_Taillights);
        if (CarConfigs[CarTypeID].Parts.Mirrors)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePartsPkg,
            CarConfigs[CarTypeID].Icons.PartsMirrors,
            CarConfigs[CarTypeID].Names.PartsMirrors,
            MenuID::Customize_Parts_Mirrors);
        if (CarConfigs[CarTypeID].Parts.Attachments >= 1)
        {
            if (CarConfigs[CarTypeID].Main.ListAttachmentsUnderParts) CustomizeSub_AddAttachmentsToMenu(_CustomizeSub, EDX_Unused);
            else CustomizeCategoryScreen_AddCustomOption(
                _CustomizeCategoryScreen,
                *(char**)g_pCustomizeSubTopPkg,
                CarConfigs[CarTypeID].Icons.PartsAttachments,
                CarConfigs[CarTypeID].Names.PartsAttachments,
                MenuID::Customize_Parts_Attachments);
        }
        if (HasDamagePartMenus(CarTypeID))
        {
            if (CarConfigs[CarTypeID].Main.ListDamageUnderParts) CustomizeSub_AddDamagePartsToMenu(_CustomizeSub, EDX_Unused);
            else CustomizeCategoryScreen_AddCustomOption(
                _CustomizeCategoryScreen,
                *(char**)g_pCustomizeSubTopPkg,
                CarConfigs[CarTypeID].Icons.PartsDamage,
                CarConfigs[CarTypeID].Names.PartsDamage,
                MenuID::Customize_Parts_Damage);
        }
        if (BETACompatibility && CarConfigs[CarTypeID].Visual.CustomGauges)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizeHudPkg,
            CarConfigs[CarTypeID].Icons.VisualCustomGauges,
            CarConfigs[CarTypeID].Names.VisualCustomGauges,
            MenuID::Customize_Visual_CustomGauges);
    }
    InitialPosition = IconScroller_GetOptionIndexWithID(&_CustomizeCategoryScreen->Options, EDX_Unused, _CustomizeCategoryScreen->FromCategory);

    if (_CustomizeCategoryScreen->bFadeInIconsImmediately)
    {
        _CustomizeCategoryScreen->Options.bDelayUpdate = 0;
        _CustomizeCategoryScreen->Options.bFadingIn = 1;
        _CustomizeCategoryScreen->Options.bFadingOut = 0;
        _CustomizeCategoryScreen->Options.fCurFadeTime = 0.0f;
    }
    return (*(int(__thiscall**)(DWORD*, unsigned int))((BYTE*)_CustomizeCategoryScreen->Options.vtable + 0x40))( // IconScroller::SetInitialPos(int)
        (DWORD*)&_CustomizeCategoryScreen->Options,
        InitialPosition);
}

int __fastcall CustomizeSub_SetupAttachments(CustomizeSub* _CustomizeSub, void* EDX_Unused)
{
    CustomizeCategoryScreen* _CustomizeCategoryScreen; // esi
    unsigned int InitialPosition; // eax
    int result;

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    _CustomizeCategoryScreen = _CustomizeSub;
    _CustomizeSub->TitleHash = CarConfigs[CarTypeID].Names.PartsAttachments;
    _CustomizeCategoryScreen->BackToPkg = *(char**)g_pCustomizeSubPkg;

    CustomizeSub_AddAttachmentsToMenu(_CustomizeSub, EDX_Unused);

    if (_CustomizeCategoryScreen->FromCategory == MenuID::CustomizeCategory_Parts)
    {
        result = (*(int(__thiscall**)(DWORD*, unsigned int))((BYTE*)_CustomizeCategoryScreen->Options.vtable + 0x40))( // IconScroller::SetInitialPos(int)
            (DWORD*)&_CustomizeCategoryScreen->Options,
            1);
    }
    else
    {
        InitialPosition = IconScroller_GetOptionIndexWithID(&_CustomizeCategoryScreen->Options, EDX_Unused, _CustomizeCategoryScreen->FromCategory);
        result = (*(int(__thiscall**)(DWORD*, unsigned int))((BYTE*)_CustomizeCategoryScreen->Options.vtable + 0x40))( // IconScroller::SetInitialPos(int)
            (DWORD*)&_CustomizeCategoryScreen->Options,
            InitialPosition);
        _CustomizeCategoryScreen->FromCategory = MenuID::CustomizeCategory_Parts;
    }

    if (_CustomizeCategoryScreen->bFadeInIconsImmediately)
    {
        _CustomizeCategoryScreen->Options.bDelayUpdate = 0;
        _CustomizeCategoryScreen->Options.bFadingIn = 1;
        _CustomizeCategoryScreen->Options.bFadingOut = 0;
        _CustomizeCategoryScreen->Options.fCurFadeTime = 0.0f;
    }

    return result;
}

int __fastcall CustomizeSub_SetupDamageParts(CustomizeSub* _CustomizeSub, void* EDX_Unused)
{
    CustomizeCategoryScreen* _CustomizeCategoryScreen; // esi
    unsigned int InitialPosition; // eax
    int result;

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    _CustomizeCategoryScreen = _CustomizeSub;
    _CustomizeSub->TitleHash = CarConfigs[CarTypeID].Names.PartsDamage;
    _CustomizeCategoryScreen->BackToPkg = *(char**)g_pCustomizeSubPkg;

    CustomizeSub_AddDamagePartsToMenu(_CustomizeSub, EDX_Unused);

    if (_CustomizeCategoryScreen->FromCategory == MenuID::CustomizeCategory_Parts)
    {
        result = (*(int(__thiscall**)(DWORD*, unsigned int))((BYTE*)_CustomizeCategoryScreen->Options.vtable + 0x40))( // IconScroller::SetInitialPos(int)
            (DWORD*)&_CustomizeCategoryScreen->Options,
            1);
    }
    else
    {
        InitialPosition = IconScroller_GetOptionIndexWithID(&_CustomizeCategoryScreen->Options, EDX_Unused, _CustomizeCategoryScreen->FromCategory);
        result = (*(int(__thiscall**)(DWORD*, unsigned int))((BYTE*)_CustomizeCategoryScreen->Options.vtable + 0x40))( // IconScroller::SetInitialPos(int)
            (DWORD*)&_CustomizeCategoryScreen->Options,
            InitialPosition);
        _CustomizeCategoryScreen->FromCategory = MenuID::CustomizeCategory_Parts;
    }

    if (_CustomizeCategoryScreen->bFadeInIconsImmediately)
    {
        _CustomizeCategoryScreen->Options.bDelayUpdate = 0;
        _CustomizeCategoryScreen->Options.bFadingIn = 1;
        _CustomizeCategoryScreen->Options.bFadingOut = 0;
        _CustomizeCategoryScreen->Options.fCurFadeTime = 0.0f;
    }

    return result;
}

int SameAsRimOptionCount = 0; // 1 while the rim brand list has a "Same as front/rear" option after Stock, which moves every brand one place

// The rim a side has now: the cart's, or the installed one
CarPart* CustomizeSub_GetCurrentRim(int CarSlotID)
{
    ShoppingCartItem* TheCartItem = (ShoppingCartItem*)CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, CarSlotID);
    if (TheCartItem && TheCartItem->ToBuy) return TheCartItem->ToBuy->ThePart;
    return (CarPart*)CarCustomizeManager_GetInstalledCarPart(gCarCustomizeManager, CarSlotID);
}

// "Same as front" when customizing the rear rims, "Same as rear" when customizing the front ones (nothing for all rims)
SetStockPartOption* CustomizeSub_CreateSameAsRimOption(int CarTypeID)
{
    if (RimsToCustomize == 0) return nullptr;

    int CarSlotID = RimsToCustomize == -1 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL;
    CarPart* OtherRim = CustomizeSub_GetCurrentRim(RimsToCustomize == -1 ? CARSLOTID_FRONT_WHEEL : CARSLOTID_REAR_WHEEL);
    if (!OtherRim) return nullptr;

    // Rear: <rim>_REAR when the rim has one, as RideInfo::SetPart picks it. Front: a rear-only <rim>_REAR goes back to <rim>.
    CarPart* Rim = CarPartDatabase_NewGetCarPart(gCarPartDB, CarTypeID, CarSlotID,
        CarSlotID == CARSLOTID_REAR_WHEEL ? bStringHash2((char*)"_REAR", OtherRim->PartNameHash) : bStringUnhash(OtherRim->PartNameHash, "_REAR"), 0, -1);
    if (!Rim) Rim = OtherRim;

    SelectablePart* RimSelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
    if (!RimSelectablePart) return nullptr;
    *(DWORD*)RimSelectablePart = SelectablePart_vtable;
    RimSelectablePart->ThePart = Rim;
    RimSelectablePart->CarSlotID = CarSlotID;
    RimSelectablePart->UpgradeLevel = Rim->GroupNumber_UpgradeLevel >> 5;
    RimSelectablePart->PhysicsType = (Physics_Upgrades_Type)7;
    RimSelectablePart->PerformancePkg = 0;
    RimSelectablePart->PartState = (eCustomizePartState)1;
    RimSelectablePart->Price = 0;
    RimSelectablePart->JunkmanPart = 0;
    RimSelectablePart->Price = CarCustomizeManager_GetPartPrice(gCarCustomizeManager, 0, RimSelectablePart);
    if (CarCustomizeManager_IsPartInstalled(gCarCustomizeManager, RimSelectablePart)) RimSelectablePart->PartState = (eCustomizePartState)16;

    SetStockPartOption* SameAsRimOption = (SetStockPartOption*)j_malloc(sizeof(SetStockPartOption));
    if (!SameAsRimOption)
    {
        j_free(RimSelectablePart);
        return nullptr;
    }
    IconOption_Create(SameAsRimOption, 0xF3990B6, CarSlotID == CARSLOTID_REAR_WHEEL ? CT_bStringHash("RIMS_BRAND_SAME_AS_FRONT") : CT_bStringHash("RIMS_BRAND_SAME_AS_REAR"), 0); // VISUAL_RIMS_BRAND_STOCK
    SameAsRimOption->ToPkg = (const char*)_nullString;
    SameAsRimOption->UnlockStatus = (eCustomizePartState)1;
    SameAsRimOption->Category = 0x7010701; // As the stock option: the rim brand screen treats it as one
    *(DWORD*)SameAsRimOption = (DWORD)SameAsRimOption_vTable;
    SameAsRimOption->StockPart = RimSelectablePart;
    SameAsRimOption->bReactImmediately = 1;
    return SameAsRimOption;
}

int __fastcall CustomizeSub_GetRimBrandIndex(CustomizeSub* _CustomizeSub, void* EDX_Unused, unsigned int WheelManufacturerHash)
{
    int RimBrandsCount = RimBrands.size();

    for (int i = 0; i < RimBrandsCount; i++)
    {
        if (RimBrands[i].BrandNameHash == WheelManufacturerHash) return i + 2 + SameAsRimOptionCount;
    }

    return 1;
}

int __fastcall CustomizeSub_SetupRimBrands(CustomizeSub* _CustomizeSub, void* EDX_Unused)
{
    CarPart* StockPart;
    SelectablePart* RimSelectablePart; // eax
    SelectablePart* InstalledRim; // ebp
    SetStockPartOption* StockRimIconOption; // eax MAPDST
    ShoppingCartItem* TheRimShoppingCartItem; // eax
    unsigned int RimBrandName;
    FECustomizationRecord* CustomizationRecord; // edi
    int CarType; // eax
    CarPart* InstalledPart; // eax
    DWORD PreviousMenu; // eax
    unsigned int InitialPosition; // eax
    int result; // eax
    DWORD ARimPartBuf[11]; // [esp+10h] [ebp-38h] BYREF
    SelectablePart* ARimPart = (SelectablePart*)ARimPartBuf; // stack SelectablePart, built by hand (no ctor/dtor)
    //int v16; // [esp+44h] [ebp-4h]

    int RimBrandsCount = RimBrands.size();

    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    _CustomizeSub->TitleHash = CarConfigs[CarTypeID].Names.PartsRimsBrand;
    _CustomizeSub->BackToPkg = *(char**)g_pCustomizeSubPkg;

    StockPart = CarCustomizeManager_GetRealStockCarPart(gCarCustomizeManager, EDX_Unused, RimsToCustomize == -1 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL);

    RimSelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
    if (RimSelectablePart)
    {
        *(DWORD*)RimSelectablePart = SelectablePart_vtable;
        RimSelectablePart->ThePart = (CarPart*)StockPart;
        RimSelectablePart->CarSlotID = RimsToCustomize == -1 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL;
        RimSelectablePart->UpgradeLevel = 0;
        RimSelectablePart->PhysicsType = (Physics_Upgrades_Type)7;
        RimSelectablePart->PerformancePkg = 0;
        RimSelectablePart->PartState = (eCustomizePartState)1;
        RimSelectablePart->Price = 0;
        RimSelectablePart->JunkmanPart = 0;
        InstalledRim = RimSelectablePart;
    }
    else
    {
        InstalledRim = 0;
    }
    
    if (CarCustomizeManager_IsPartInstalled(gCarCustomizeManager, InstalledRim)) InstalledRim->PartState = (eCustomizePartState)16; // For some reason, this breaks stock rim option

    StockRimIconOption = (SetStockPartOption*)j_malloc(sizeof(SetStockPartOption));
    //v16 = 0;
    if (StockRimIconOption)
    {
        IconOption_Create(StockRimIconOption, 0xF3990B6, 0x60A662F5, 0); // VISUAL_RIMS_BRAND_STOCK, CO_RETURN_TO_STOCK
        StockRimIconOption->ToPkg = (const char*)_nullString;
        StockRimIconOption->UnlockStatus = (eCustomizePartState)1;
        StockRimIconOption->Category = 0x7010701;
        *(DWORD*)StockRimIconOption = (DWORD)SetStockRimOption_vTable;
        StockRimIconOption->StockPart = InstalledRim;
        StockRimIconOption->bReactImmediately = 1;
    }
    else
    {
        StockRimIconOption = 0;
    }
    //v16 = -1;

    // Add stock rims option
    IconScrollerMenu_AddOption(_CustomizeSub, StockRimIconOption);

    // Add same as front/rear option
    SetStockPartOption* SameAsRimOption = CustomizeSub_CreateSameAsRimOption(CarTypeID);
    SameAsRimOptionCount = SameAsRimOption ? 1 : 0;
    if (SameAsRimOption) IconScrollerMenu_AddOption(_CustomizeSub, SameAsRimOption);

    // Check if the car has OEM rims
    bool HasNoCustomRims = CarConfigs[CarTypeID].Parts.RimsCustom == 0;

    DWORD RimBrandIconHash = -1;
    DWORD RimBrandNameHash = -1;

    // Add the brands from ini
    for (int i = 0; i < RimBrandsCount; i++)
    {
        if (i == 0)
        {
            if (HasNoCustomRims) continue;

            RimBrandIconHash = CarConfigs[CarTypeID].Icons.PartsRimsCustom;
            RimBrandNameHash = CarConfigs[CarTypeID].Names.PartsRimsCustom;

            if (RimBrandIconHash == -1) RimBrandIconHash = RimBrands[i].TextureHash;
            if (RimBrandNameHash == -1) RimBrandNameHash = RimBrands[i].StringHash;
        }
        else
        {
            RimBrandIconHash = RimBrands[i].TextureHash;
            RimBrandNameHash = RimBrands[i].StringHash;
        }

        CustomizeCategoryScreen_AddCustomOption(_CustomizeSub, *(char**)g_pCustomizeRimsPkg, RimBrandIconHash, RimBrandNameHash, 0x702 + i);
    }

    *(DWORD*)ARimPart = SelectablePart_vtable;
    ARimPart->ThePart = 0;
    ARimPart->CarSlotID = RimsToCustomize == -1 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL;
    ARimPart->UpgradeLevel = 0;
    ARimPart->PhysicsType = (Physics_Upgrades_Type)7;
    ARimPart->PerformancePkg = 0;
    ARimPart->PartState = (eCustomizePartState)1;
    ARimPart->Price = 0;
    ARimPart->JunkmanPart = 0;

    TheRimShoppingCartItem = (ShoppingCartItem*)CarCustomizeManager_IsPartTypeInCart(gCarCustomizeManager, ARimPart);

    if (TheRimShoppingCartItem)
    {
        RimBrandName = CarPart_GetAppliedAttributeUParam(TheRimShoppingCartItem->ToBuy->ThePart, 0xEBB03E66, 0);
        _CustomizeSub->InCartPartOptionIndex = CustomizeSub_GetRimBrandIndex(_CustomizeSub, 0, RimBrandName) - HasNoCustomRims;
    }
    CustomizationRecord = FEPlayerCarDB_GetCustomizationRecordByHandle(FEDatabase->CurrentUserProfiles[0]->GetPlayersCarStable(), TheFECarRecord->Customization);
    CarType = FECarRecord_GetType(TheFECarRecord);
    InstalledPart = (CarPart*)FECustomizationRecord_GetInstalledPart(CustomizationRecord, CarType, RimsToCustomize == -1 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL);
    if (InstalledPart)
    {
        RimBrandName = CarPart_GetAppliedAttributeUParam(InstalledPart, 0xEBB03E66, 0);
        _CustomizeSub->InstalledPartOptionIndex = CustomizeSub_GetRimBrandIndex(_CustomizeSub, 0, RimBrandName) - HasNoCustomRims;
    }
    PreviousMenu = _CustomizeSub->FromCategory;
    if (PreviousMenu == MenuID::CustomizeCategory_Parts)
    {
        InitialPosition = _CustomizeSub->InCartPartOptionIndex;
        if (!InitialPosition)
        {
            if (_CustomizeSub->InstalledPartOptionIndex)
                IconScrollerMenu_SetInitialOption(_CustomizeSub, _CustomizeSub->InstalledPartOptionIndex);
            else
                IconScrollerMenu_SetInitialOption(_CustomizeSub, 1);
            goto LABEL_26;
        }
    }
    else
    {
        InitialPosition = IconScroller_GetOptionIndexWithID(&_CustomizeSub->Options, EDX_Unused, PreviousMenu);
    }
    if (_CustomizeSub->bFadeInIconsImmediately)
    {
        _CustomizeSub->Options.fCurFadeTime = 0.0f;
        _CustomizeSub->Options.bDelayUpdate = 0;
        _CustomizeSub->Options.bFadingIn = 1;
        _CustomizeSub->Options.bFadingOut = 0;
    }
    (*(void(__thiscall**)(DWORD*, unsigned int))((BYTE*)_CustomizeSub->Options.vtable + 64))((DWORD*)&_CustomizeSub->Options, InitialPosition);
LABEL_26:
    result = _CustomizeSub->FromCategory;
    if (result >= MenuID::Customize_Rims_Min && result <= MenuID::Customize_Rims_First + RimBrandsCount)
        _CustomizeSub->FromCategory = MenuID::CustomizeCategory_Parts;
    return result;
}

int __fastcall CustomizeSub_SetupPerformance(CustomizeSub* _CustomizeSub, void* EDX_Unused)
{
    CustomizeCategoryScreen* _CustomizeCategoryScreen; // esi
    unsigned int InitialPosition; // eax

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    _CustomizeCategoryScreen = _CustomizeSub;
    _CustomizeSub->TitleHash = CustomizeIsInBackRoom() != 0
        ? CarConfigs[CarTypeID].Names.BackroomPerformance
        : CarConfigs[CarTypeID].Names.Performance;

    _CustomizeSub->BackToPkg = *(char**)g_pCustomizeMainPkg;
    CustomizeSetInPerformance(1);

    if (CustomizeIsInBackRoom())
    {
        if (CarConfigs[CarTypeID].Performance.Engine)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.BackroomPerformanceEngine,
                CarConfigs[CarTypeID].Names.PerformanceEngine,
                MenuID::Customize_Performance_Engine);

        if (CarConfigs[CarTypeID].Performance.Transmission)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.BackroomPerformanceTransmission,
                CarConfigs[CarTypeID].Names.PerformanceTransmission,
                MenuID::Customize_Performance_Transmission);

        if (CarConfigs[CarTypeID].Performance.Chassis)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.BackroomPerformanceChassis,
                CarConfigs[CarTypeID].Names.PerformanceChassis,
                MenuID::Customize_Performance_Chassis);

        if (CarConfigs[CarTypeID].Performance.Nitrous)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.BackroomPerformanceNitrous,
                CarConfigs[CarTypeID].Names.PerformanceNitrous,
                MenuID::Customize_Performance_Nitrous);

        if (CarConfigs[CarTypeID].Performance.Tires)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.BackroomPerformanceTires,
                CarConfigs[CarTypeID].Names.PerformanceTires,
                MenuID::Customize_Performance_Tires);

        if (CarConfigs[CarTypeID].Performance.Brakes)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.BackroomPerformanceBrakes,
                CarConfigs[CarTypeID].Names.PerformanceBrakes,
                MenuID::Customize_Performance_Brakes);

        if (CarConfigs[CarTypeID].Performance.Induction)
        {
            if (CarCustomizeManager_IsTurbo(gCarCustomizeManager))
            {
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeSub,
                    *(char**)g_pCustomizePerfPkg,
                    CarConfigs[CarTypeID].Icons.BackroomPerformanceTurbo,
                    CarConfigs[CarTypeID].Names.PerformanceTurbo,
                    MenuID::Customize_Performance_Induction);
            }
            else
            {
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeSub,
                    *(char**)g_pCustomizePerfPkg,
                    CarConfigs[CarTypeID].Icons.BackroomPerformanceSupercharger,
                    CarConfigs[CarTypeID].Names.PerformanceSupercharger,
                    MenuID::Customize_Performance_Induction);
            }
        }
    }

    else
    {
        if (CarConfigs[CarTypeID].Performance.Engine)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.PerformanceEngine,
                CarConfigs[CarTypeID].Names.PerformanceEngine,
                MenuID::Customize_Performance_Engine);

        if (CarConfigs[CarTypeID].Performance.Transmission)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.PerformanceTransmission,
                CarConfigs[CarTypeID].Names.PerformanceTransmission,
                MenuID::Customize_Performance_Transmission);

        if (CarConfigs[CarTypeID].Performance.Chassis)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.PerformanceChassis,
                CarConfigs[CarTypeID].Names.PerformanceChassis,
                MenuID::Customize_Performance_Chassis);

        if (CarConfigs[CarTypeID].Performance.Nitrous)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.PerformanceNitrous,
                CarConfigs[CarTypeID].Names.PerformanceNitrous,
                MenuID::Customize_Performance_Nitrous);

        if (CarConfigs[CarTypeID].Performance.Tires)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.PerformanceTires,
                CarConfigs[CarTypeID].Names.PerformanceTires,
                MenuID::Customize_Performance_Tires);

        if (CarConfigs[CarTypeID].Performance.Brakes)
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizePerfPkg,
                CarConfigs[CarTypeID].Icons.PerformanceBrakes,
                CarConfigs[CarTypeID].Names.PerformanceBrakes,
                MenuID::Customize_Performance_Brakes);

        if (CarConfigs[CarTypeID].Performance.Induction)
        {
            if (CarCustomizeManager_IsTurbo(gCarCustomizeManager))
            {
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeSub,
                    *(char**)g_pCustomizePerfPkg,
                    CarConfigs[CarTypeID].Icons.PerformanceTurbo,
                    CarConfigs[CarTypeID].Names.PerformanceTurbo,
                    MenuID::Customize_Performance_Induction);
            }
            else
            {
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeSub,
                    *(char**)g_pCustomizePerfPkg,
                    CarConfigs[CarTypeID].Icons.PerformanceSupercharger,
                    CarConfigs[CarTypeID].Names.PerformanceSupercharger,
                    MenuID::Customize_Performance_Induction);
            }
        }
    }

    InitialPosition = IconScroller_GetOptionIndexWithID(&_CustomizeCategoryScreen->Options, EDX_Unused, _CustomizeCategoryScreen->FromCategory);
    if (_CustomizeCategoryScreen->bFadeInIconsImmediately)
    {
        _CustomizeCategoryScreen->Options.bDelayUpdate = 0;
        _CustomizeCategoryScreen->Options.bFadingIn = 1;
        _CustomizeCategoryScreen->Options.bFadingOut = 0;
        _CustomizeCategoryScreen->Options.fCurFadeTime = 0.0f;
    }
    return (*(int(__thiscall**)(DWORD*, unsigned int))((BYTE*)_CustomizeCategoryScreen->Options.vtable + 0x40))(
        (DWORD*)&_CustomizeCategoryScreen->Options,
        InitialPosition);
}

int __fastcall CustomizeSub_SetupVisual(CustomizeSub* _CustomizeSub, void *EDX_Unused)
{
    CustomizeCategoryScreen* _CustomizeCategoryScreen; // esi
    unsigned int InitialPosition; // eax

    // Get CarType Info
    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);
    FECustomizationRecord* CustomizationRecord = FEPlayerCarDB_GetCustomizationRecordByHandle(FEDatabase->CurrentUserProfiles[0]->GetPlayersCarStable(), TheFECarRecord->Customization);

    _CustomizeCategoryScreen = _CustomizeSub;
    _CustomizeSub->TitleHash = CustomizeIsInBackRoom() != 0
        ? CarConfigs[CarTypeID].Names.BackroomVisual
        : CarConfigs[CarTypeID].Names.Visual;

    _CustomizeCategoryScreen->BackToPkg = *(char**)g_pCustomizeMainPkg;

    if (CustomizeIsInBackRoom())
    {
        if (CarConfigs[CarTypeID].Visual.Paint)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePaintPkg,
            CarConfigs[CarTypeID].Icons.BackroomVisualPaint,
            CarConfigs[CarTypeID].Names.VisualPaint,
            MenuID::Customize_Visual_Paint);
        if (!HPCCompatibility)
        {
            if (ChloeCompatibility)
            {
                for (int i = 0; i < 4; i++)
                {
                    CustomizeCategoryScreen_AddCustomOption(
                        _CustomizeCategoryScreen,
                        *(char**)g_pCustomizeSubTopPkg,
                        CarConfigs[CarTypeID].Icons.BackroomVisualVinyls, 
                        FEngHashString("VINYL_LAYER_%d", i),
                        MenuID::Customize_Visual_Vinyls);
                }
            }
            else
            {
                if (CarConfigs[CarTypeID].Visual.Vinyls)
                    CustomizeCategoryScreen_AddCustomOption(
                        _CustomizeCategoryScreen,
                        *(char**)g_pCustomizeSubTopPkg,
                        CarConfigs[CarTypeID].Icons.BackroomVisualVinyls,
                        CarConfigs[CarTypeID].Names.VisualVinyls,
                        MenuID::Customize_Visual_Vinyls);
            }
            if (CarConfigs[CarTypeID].Visual.Decals && CustomizeSub_HasDecals(CustomizationRecord, CarTypeID))
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeCategoryScreen,
                    *(char**)g_pCustomizeSubTopPkg,
                    CarConfigs[CarTypeID].Icons.BackroomVisualDecals,
                    CarConfigs[CarTypeID].Names.VisualDecals,
                    MenuID::Customize_Visual_Decals);
            if (!BETACompatibility && CarConfigs[CarTypeID].Visual.CustomGauges)
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeCategoryScreen,
                    *(char**)g_pCustomizeHudPkg,
                    CarConfigs[CarTypeID].Icons.BackroomVisualCustomGauges,
                    CarConfigs[CarTypeID].Names.VisualCustomGauges,
                    MenuID::Customize_Visual_CustomGauges);
        }
    }
    else
    {
        if (CarConfigs[CarTypeID].Visual.Paint)
        CustomizeCategoryScreen_AddCustomOption(
            _CustomizeCategoryScreen,
            *(char**)g_pCustomizePaintPkg,
            CarConfigs[CarTypeID].Icons.VisualPaint,
            CarConfigs[CarTypeID].Names.VisualPaint,
            MenuID::Customize_Visual_Paint);
        if (!HPCCompatibility)
        {
            if (ChloeCompatibility)
            {
                for (int i = 0; i < 4; i++)
                {
                    CustomizeCategoryScreen_AddCustomOption(
                        _CustomizeCategoryScreen,
                        *(char**)g_pCustomizeSubTopPkg,
                        CarConfigs[CarTypeID].Icons.VisualVinyls,
                        FEngHashString("VINYL_LAYER_%d", i),
                        MenuID::Customize_Visual_Vinyls);
                }
            }
            else
            {
                if (CarConfigs[CarTypeID].Visual.Vinyls)
                    CustomizeCategoryScreen_AddCustomOption(
                        _CustomizeCategoryScreen,
                        *(char**)g_pCustomizeSubTopPkg,
                        CarConfigs[CarTypeID].Icons.VisualVinyls,
                        CarConfigs[CarTypeID].Names.VisualVinyls,
                        MenuID::Customize_Visual_Vinyls);
            }
            
            if (CarConfigs[CarTypeID].Visual.RimPaint)
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeCategoryScreen,
                    *(char**)g_pCustomizePaintPkg,
                    CarConfigs[CarTypeID].Icons.VisualRimPaint,
                    CarConfigs[CarTypeID].Names.VisualRimPaint,
                    MenuID::Customize_Visual_RimPaint);
            if (CarConfigs[CarTypeID].Visual.WindowTint)
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeCategoryScreen,
                    *(char**)g_pCustomizePartsPkg,
                    CarConfigs[CarTypeID].Icons.VisualWindowTint,
                    CarConfigs[CarTypeID].Names.VisualWindowTint,
                    MenuID::Customize_Visual_WindowTint);
            if (CarConfigs[CarTypeID].Visual.Decals && CustomizeSub_HasDecals(CustomizationRecord, CarTypeID))
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeCategoryScreen,
                    *(char**)g_pCustomizeSubTopPkg,
                    CarConfigs[CarTypeID].Icons.VisualDecals,
                    CarConfigs[CarTypeID].Names.VisualDecals,
                    MenuID::Customize_Visual_Decals);
            if (CarConfigs[CarTypeID].Visual.Numbers)
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeCategoryScreen,
                    "Numbers.fng",
                    CarConfigs[CarTypeID].Icons.VisualNumbers,
                    CarConfigs[CarTypeID].Names.VisualNumbers,
                    MenuID::Customize_Visual_Numbers);
            if (!BETACompatibility && CarConfigs[CarTypeID].Visual.CustomGauges)
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeCategoryScreen,
                    *(char**)g_pCustomizeHudPkg,
                    CarConfigs[CarTypeID].Icons.VisualCustomGauges,
                    CarConfigs[CarTypeID].Names.VisualCustomGauges,
                    MenuID::Customize_Visual_CustomGauges);
            if (CarConfigs[CarTypeID].Visual.Driver)
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeCategoryScreen,
                    *(char**)g_pCustomizePartsPkg,
                    CarConfigs[CarTypeID].Icons.VisualDriver,
                    CarConfigs[CarTypeID].Names.VisualDriver,
                    MenuID::Customize_Visual_Driver);
            if (CarConfigs[CarTypeID].Visual.LicensePlate)
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeCategoryScreen,
                    *(char**)g_pCustomizePartsPkg,
                    CarConfigs[CarTypeID].Icons.VisualLicensePlate,
                    CarConfigs[CarTypeID].Names.VisualLicensePlate,
                    MenuID::Customize_Visual_LicensePlate);
            if (CarConfigs[CarTypeID].Visual.Tires)
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeCategoryScreen,
                    *(char**)g_pCustomizePartsPkg,
                    CarConfigs[CarTypeID].Icons.VisualTires,
                    CarConfigs[CarTypeID].Names.VisualTires,
                    MenuID::Customize_Visual_Tires);
            if (CarConfigs[CarTypeID].Visual.Neon)
                CustomizeCategoryScreen_AddCustomOption(
                    _CustomizeCategoryScreen,
                    *(char**)g_pCustomizePartsPkg,
                    CarConfigs[CarTypeID].Icons.VisualNeon,
                    CarConfigs[CarTypeID].Names.VisualNeon,
                    MenuID::Customize_Visual_Neon);
        }
    }
    InitialPosition = IconScroller_GetOptionIndexWithID(&_CustomizeCategoryScreen->Options, EDX_Unused, _CustomizeCategoryScreen->FromCategory);
    if (_CustomizeCategoryScreen->bFadeInIconsImmediately)
    {
        _CustomizeCategoryScreen->Options.bDelayUpdate = 0;
        _CustomizeCategoryScreen->Options.bFadingIn = 1;
        _CustomizeCategoryScreen->Options.bFadingOut = 0;
        _CustomizeCategoryScreen->Options.fCurFadeTime = 0.0f;
    }
    return (*(int(__thiscall**)(DWORD*, unsigned int))((BYTE*)_CustomizeCategoryScreen->Options.vtable + 0x40))(
        (DWORD*)&_CustomizeCategoryScreen->Options,
        InitialPosition);
}

void __fastcall CustomizeSub_SetupDecalLocations(CustomizeSub* _CustomizeSub, void* EDX_Unused)
{
    DWORD PreviousMenu; // eax
    unsigned int InitialPosition; // eax

    // Get CarType Info
    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);
    FECustomizationRecord* CustomizationRecord = FEPlayerCarDB_GetCustomizationRecordByHandle(FEDatabase->CurrentUserProfiles[0]->GetPlayersCarStable(), TheFECarRecord->Customization);

    _CustomizeSub->TitleHash = CarConfigs[CarTypeID].Names.VisualDecalsLocation;
    _CustomizeSub->BackToPkg = *(char**)g_pCustomizeSubPkg;

    if (CarConfigs[CarTypeID].Visual.DecalsWindshield && CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_FRONT_WINDOW))
        CustomizeCategoryScreen_AddCustomOption(_CustomizeSub, *(char**)g_pCustomizeSubTopPkg,
            CarConfigs[CarTypeID].Icons.VisualDecalsWindshield,
            CarConfigs[CarTypeID].Names.VisualDecalsWindshield,
            MenuID::Customize_Decals_Windshield);
    if (CarConfigs[CarTypeID].Visual.DecalsRearWindow && CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_REAR_WINDOW))
        CustomizeCategoryScreen_AddCustomOption(_CustomizeSub, *(char**)g_pCustomizeSubTopPkg,
            CarConfigs[CarTypeID].Icons.VisualDecalsRearWindow,
            CarConfigs[CarTypeID].Names.VisualDecalsRearWindow,
            MenuID::Customize_Decals_RearWindow);
    if (CarConfigs[CarTypeID].Visual.DecalsLeftDoor && CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_LEFT_DOOR))
        CustomizeCategoryScreen_AddCustomOption(_CustomizeSub, *(char**)g_pCustomizeSubTopPkg,
            CarConfigs[CarTypeID].Icons.VisualDecalsLeftDoor,
            CarConfigs[CarTypeID].Names.VisualDecalsLeftDoor,
            MenuID::Customize_Decals_LeftDoor);
    if (CarConfigs[CarTypeID].Visual.DecalsRightDoor && CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_RIGHT_DOOR))
        CustomizeCategoryScreen_AddCustomOption(_CustomizeSub, *(char**)g_pCustomizeSubTopPkg,
            CarConfigs[CarTypeID].Icons.VisualDecalsRightDoor,
            CarConfigs[CarTypeID].Names.VisualDecalsRightDoor,
            MenuID::Customize_Decals_RightDoor);
    if (CarConfigs[CarTypeID].Visual.DecalsLeftQuarter && CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_LEFT_QUARTER))
        CustomizeCategoryScreen_AddCustomOption(_CustomizeSub, *(char**)g_pCustomizeSubTopPkg,
            CarConfigs[CarTypeID].Icons.VisualDecalsLeftQuarter,
            CarConfigs[CarTypeID].Names.VisualDecalsLeftQuarter,
            MenuID::Customize_Decals_LeftQuarter);
    if (CarConfigs[CarTypeID].Visual.DecalsRightQuarter && CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_RIGHT_QUARTER))
        CustomizeCategoryScreen_AddCustomOption(_CustomizeSub, *(char**)g_pCustomizeSubTopPkg,
            CarConfigs[CarTypeID].Icons.VisualDecalsRightQuarter,
            CarConfigs[CarTypeID].Names.VisualDecalsRightQuarter,
            MenuID::Customize_Decals_RightQuarter);
    
    PreviousMenu = _CustomizeSub->FromCategory;
    if (PreviousMenu == MenuID::CustomizeCategory_Visual)
    {
        if (_CustomizeSub->bFadeInIconsImmediately)
        {
            _CustomizeSub->Options.bDelayUpdate = 0;
            _CustomizeSub->Options.bFadingIn = 1;
            _CustomizeSub->Options.bFadingOut = 0;
            _CustomizeSub->Options.fCurFadeTime = 0.0f;
        }
        (*(void(__thiscall**)(DWORD*, int))((BYTE*)_CustomizeSub->Options.vtable + 64))((DWORD*)&_CustomizeSub->Options, 1);
    }
    else
    {
        InitialPosition = IconScroller_GetOptionIndexWithID(&_CustomizeSub->Options, EDX_Unused, PreviousMenu);
        if (_CustomizeSub->bFadeInIconsImmediately)
        {
            _CustomizeSub->Options.bDelayUpdate = 0;
            _CustomizeSub->Options.bFadingIn = 1;
            _CustomizeSub->Options.bFadingOut = 0;
            _CustomizeSub->Options.fCurFadeTime = 0.0f;
        }
        (*(void(__thiscall**)(DWORD*, unsigned int))((BYTE*)_CustomizeSub->Options.vtable + 64))((DWORD*)&_CustomizeSub->Options, InitialPosition);
    }

    if (PreviousMenu >= MenuID::Customize_Decals_Windshield && PreviousMenu <= MenuID::Customize_Decals_RightQuarter)
        _CustomizeSub->FromCategory = MenuID::CustomizeCategory_Visual;
}

void __fastcall CustomizeSub_SetupDecalPositions(CustomizeSub* _CustomizeSub, void* EDX_Unused)
{
    DWORD PreviousMenu; // eax
    unsigned int InitialPosition; // eax
    CarPart* DecalPart;
    int NumDecals;
    int CurrDecal = 1;

    // Get car and customization record
    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    FECustomizationRecord* CustomizationRecord = FEPlayerCarDB_GetCustomizationRecordByHandle(FEDatabase->CurrentUserProfiles[0]->GetPlayersCarStable(), TheFECarRecord->Customization);

    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    _CustomizeSub->TitleHash = CarConfigs[CarTypeID].Names.VisualDecalsPosition;
    _CustomizeSub->BackToPkg = *(char**)g_pCustomizeSubTopPkg;
    
    switch (_CustomizeSub->Category)
    {
    case MenuID::Customize_Decals_Windshield: // Windshield
        NumDecals = CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_FRONT_WINDOW);

        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsWindshield1,
                CarConfigs[CarTypeID].Names.VisualDecalsWindshield1,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsWindshield2,
                CarConfigs[CarTypeID].Names.VisualDecalsWindshield2,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsWindshield3,
                CarConfigs[CarTypeID].Names.VisualDecalsWindshield3,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsWindshield4,
                CarConfigs[CarTypeID].Names.VisualDecalsWindshield4,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsWindshield5,
                CarConfigs[CarTypeID].Names.VisualDecalsWindshield5,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsWindshield6,
                CarConfigs[CarTypeID].Names.VisualDecalsWindshield6,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsWindshield7,
                CarConfigs[CarTypeID].Names.VisualDecalsWindshield7,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsWindshield8,
                CarConfigs[CarTypeID].Names.VisualDecalsWindshield8,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        break;
    case MenuID::Customize_Decals_RearWindow: // Rear Window
        NumDecals = CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_REAR_WINDOW);

        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRearWindow1,
                CarConfigs[CarTypeID].Names.VisualDecalsRearWindow1,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRearWindow2,
                CarConfigs[CarTypeID].Names.VisualDecalsRearWindow2,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRearWindow3,
                CarConfigs[CarTypeID].Names.VisualDecalsRearWindow3,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRearWindow4,
                CarConfigs[CarTypeID].Names.VisualDecalsRearWindow4,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRearWindow5,
                CarConfigs[CarTypeID].Names.VisualDecalsRearWindow5,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRearWindow6,
                CarConfigs[CarTypeID].Names.VisualDecalsRearWindow6,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRearWindow7,
                CarConfigs[CarTypeID].Names.VisualDecalsRearWindow7,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRearWindow8,
                CarConfigs[CarTypeID].Names.VisualDecalsRearWindow8,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        break;
    case MenuID::Customize_Decals_LeftDoor: // Left Door
        NumDecals = CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_LEFT_DOOR);

        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftDoor1,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftDoor1,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftDoor2,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftDoor2,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftDoor3,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftDoor3,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftDoor4,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftDoor4,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftDoor5,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftDoor5,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftDoor6,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftDoor6,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }

        break;
    case MenuID::Customize_Decals_RightDoor: // Right Door
        NumDecals = CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_RIGHT_DOOR);

        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightDoor1,
                CarConfigs[CarTypeID].Names.VisualDecalsRightDoor1,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightDoor2,
                CarConfigs[CarTypeID].Names.VisualDecalsRightDoor2,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightDoor3,
                CarConfigs[CarTypeID].Names.VisualDecalsRightDoor3,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightDoor4,
                CarConfigs[CarTypeID].Names.VisualDecalsRightDoor4,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightDoor5,
                CarConfigs[CarTypeID].Names.VisualDecalsRightDoor5,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightDoor6,
                CarConfigs[CarTypeID].Names.VisualDecalsRightDoor6,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }

        break;
    case MenuID::Customize_Decals_LeftQuarter: // Left Quarter
        NumDecals = CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_LEFT_QUARTER);

        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftQuarter1,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftQuarter1,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftQuarter2,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftQuarter2,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftQuarter3,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftQuarter3,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftQuarter4,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftQuarter4,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftQuarter5,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftQuarter5,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftQuarter6,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftQuarter6,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftQuarter7,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftQuarter7,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsLeftQuarter8,
                CarConfigs[CarTypeID].Names.VisualDecalsLeftQuarter8,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        break;
    case MenuID::Customize_Decals_RightQuarter: // Right Quarter
        NumDecals = CustomizeSub_GetNumDecals(CustomizationRecord, CarTypeID, CARSLOTID_DECAL_RIGHT_QUARTER);

        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightQuarter1,
                CarConfigs[CarTypeID].Names.VisualDecalsRightQuarter1,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightQuarter2,
                CarConfigs[CarTypeID].Names.VisualDecalsRightQuarter2,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightQuarter3,
                CarConfigs[CarTypeID].Names.VisualDecalsRightQuarter3,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightQuarter4,
                CarConfigs[CarTypeID].Names.VisualDecalsRightQuarter4,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightQuarter5,
                CarConfigs[CarTypeID].Names.VisualDecalsRightQuarter5,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightQuarter6,
                CarConfigs[CarTypeID].Names.VisualDecalsRightQuarter6,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightQuarter7,
                CarConfigs[CarTypeID].Names.VisualDecalsRightQuarter7,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        if (CurrDecal <= NumDecals)
        {
            CustomizeCategoryScreen_AddCustomOption(
                _CustomizeSub,
                *(char**)g_pCustomizeDecalsPkg,
                CarConfigs[CarTypeID].Icons.VisualDecalsRightQuarter8,
                CarConfigs[CarTypeID].Names.VisualDecalsRightQuarter8,
                MenuID::Customize_Decals_Slots_Min + CurrDecal++);
        }
        break;
    }

    PreviousMenu = _CustomizeSub->FromCategory;
    if (PreviousMenu == MenuID::Customize_Visual_Decals)
    {
        if (_CustomizeSub->bFadeInIconsImmediately)
        {
            _CustomizeSub->Options.bDelayUpdate = 0;
            _CustomizeSub->Options.bFadingIn = 1;
            _CustomizeSub->Options.bFadingOut = 0;
            _CustomizeSub->Options.fCurFadeTime = 0.0f;
        }
        (*(void(__thiscall**)(DWORD*, int))((BYTE*)_CustomizeSub->Options.vtable + 64))((DWORD*)&_CustomizeSub->Options, 1);
    }
    else
    {
        InitialPosition = IconScroller_GetOptionIndexWithID(&_CustomizeSub->Options, EDX_Unused, PreviousMenu);
        if (_CustomizeSub->bFadeInIconsImmediately)
        {
            _CustomizeSub->Options.bDelayUpdate = 0;
            _CustomizeSub->Options.bFadingIn = 1;
            _CustomizeSub->Options.bFadingOut = 0;
            _CustomizeSub->Options.fCurFadeTime = 0.0f;
        }
        (*(void(__thiscall**)(DWORD*, unsigned int))((BYTE*)_CustomizeSub->Options.vtable + 64))((DWORD*)&_CustomizeSub->Options, InitialPosition);
        _CustomizeSub->FromCategory = MenuID::Customize_Visual_Decals;
    }
}

int CustomizeSub_GetVinylGroupIndex(int group)
{
    int VinylGroupsCount = VinylGroups.size();

    for (int i = 0; i < VinylGroupsCount; i++)
    {
        if (VinylGroups[i].Index == group) return i + 2;
    }

    return 1;
}

int __fastcall CustomizeSub_SetupVinylGroups(CustomizeSub* _CustomizeSub, void* EDX_Unused)
{
    SelectablePart* VinylSelectablePart; // eax
    SelectablePart* InstalledVinyl; // ebp
    SetStockPartOption* StockVinylIconOption; // eax MAPDST
    ShoppingCartItem* VinylShoppingCartItem; // eax
    SelectablePart* SelectablePartInCart; // eax
    CarPart* TheVinylPart; // eax
    FECustomizationRecord* CustomizationRecord; // edi
    int CarType; // eax
    CarPart* InstalledPart; // eax
    DWORD PreviousMenu; // eax
    unsigned int InitialPosition; // eax
    int result; // eax
    DWORD AVinylPartBuf[11]; // [esp+10h] [ebp-38h] BYREF
    SelectablePart* AVinylPart = (SelectablePart*)AVinylPartBuf; // stack SelectablePart, built by hand (no ctor/dtor)
    //int v16; // [esp+44h] [ebp-4h]

    int VinylGroupsCount = VinylGroups.size();

    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    _CustomizeSub->TitleHash = CarConfigs[CarTypeID].Names.VisualVinylsGroup;
    _CustomizeSub->BackToPkg = *(char**)g_pCustomizeSubPkg;

    VinylSelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
    if (VinylSelectablePart)
    {
        *(DWORD*)VinylSelectablePart = SelectablePart_vtable;
        VinylSelectablePart->ThePart = 0;
        VinylSelectablePart->CarSlotID = CARSLOTID_VINYL_LAYER0;
        VinylSelectablePart->UpgradeLevel = 0;
        VinylSelectablePart->PhysicsType = (Physics_Upgrades_Type)7;
        VinylSelectablePart->PerformancePkg = 0;
        VinylSelectablePart->PartState = (eCustomizePartState)1;
        VinylSelectablePart->Price = 0;
        VinylSelectablePart->JunkmanPart = 0;
        InstalledVinyl = VinylSelectablePart;
    }
    else
    {
        InstalledVinyl = 0;
    }
    //if (CarCustomizeManager_IsPartInstalled(gCarCustomizeManager, (DWORD*)InstalledVinyl)) InstalledVinyl->PartState = (eCustomizePartState)16;

    StockVinylIconOption = (SetStockPartOption*)j_malloc(sizeof(SetStockPartOption));
    //v16 = 0;
    if (StockVinylIconOption)
    {
        IconOption_Create(StockVinylIconOption, 0x21F3D114, 0x60A662F5, 0); // VINYL_STOCK, CO_RETURN_TO_STOCK
        StockVinylIconOption->ToPkg = (const char*)_nullString;
        StockVinylIconOption->UnlockStatus = (eCustomizePartState)1;
        StockVinylIconOption->Category = 0x4010401;
        *(DWORD*)StockVinylIconOption = SetStockPartOption_vtable;
        StockVinylIconOption->StockPart = InstalledVinyl;
        StockVinylIconOption->bReactImmediately = 1;
    }
    else
    {
        StockVinylIconOption = 0;
    }
    //v16 = -1;

    // Stock vinyl
    IconScrollerMenu_AddOption(_CustomizeSub, StockVinylIconOption);

    // Check if the car has OEM vinyls
    bool HasNoCustomVinyls = CarConfigs[CarTypeID].Visual.VinylsCustom == 0;

    DWORD VinylBrandIconHash = -1;
    DWORD VinylBrandNameHash = -1;

    // Add the brands from ini
    for (int i = 0; i < VinylGroupsCount; i++)
    {
        if (i == 0)
        {
            if (HasNoCustomVinyls) continue;

            VinylBrandIconHash = CarConfigs[CarTypeID].Icons.VisualVinylsCustom;
            VinylBrandNameHash = CarConfigs[CarTypeID].Names.VisualVinylsCustom;

            if (VinylBrandIconHash == -1) VinylBrandIconHash = VinylGroups[i].TextureHash;
            if (VinylBrandNameHash == -1) VinylBrandNameHash = VinylGroups[i].StringHash;
        }
        else
        {
            VinylBrandIconHash = VinylGroups[i].TextureHash;
            VinylBrandNameHash = VinylGroups[i].StringHash;
        }

        CustomizeCategoryScreen_AddCustomOption(_CustomizeSub, *(char**)g_pCustomizePartsPkg, VinylBrandIconHash, VinylBrandNameHash, MenuID::Customize_Vinyls_First + i);
    }

    *(DWORD*)AVinylPart = SelectablePart_vtable;
    AVinylPart->ThePart = 0;
    AVinylPart->CarSlotID = CARSLOTID_VINYL_LAYER0; // VINYL_LAYER0
    AVinylPart->UpgradeLevel = 0;
    AVinylPart->PhysicsType = (Physics_Upgrades_Type)7;
    AVinylPart->PerformancePkg = 0;
    AVinylPart->PartState = (eCustomizePartState)1;
    AVinylPart->Price = 0;
    AVinylPart->JunkmanPart = 0;

    VinylShoppingCartItem = (ShoppingCartItem*)CarCustomizeManager_IsPartTypeInCart(gCarCustomizeManager, AVinylPart); // ShoppingCartItem

    if (VinylShoppingCartItem)
    {
        SelectablePartInCart = VinylShoppingCartItem->ToBuy; // SelectablePart
        if (SelectablePartInCart)
        {
            TheVinylPart = SelectablePartInCart->ThePart; // CarPart
            if (TheVinylPart)
                _CustomizeSub->InCartPartOptionIndex = CustomizeSub_GetVinylGroupIndex(TheVinylPart->GroupNumber_UpgradeLevel & 0x1F) - HasNoCustomVinyls;
            else
                _CustomizeSub->InCartPartOptionIndex = 1;
        }
    }
    CustomizationRecord = FEPlayerCarDB_GetCustomizationRecordByHandle(FEDatabase->CurrentUserProfiles[0]->GetPlayersCarStable(), TheFECarRecord->Customization);
    CarType = FECarRecord_GetType(TheFECarRecord);
    InstalledPart = (CarPart*)FECustomizationRecord_GetInstalledPart(CustomizationRecord, CarType, CARSLOTID_VINYL_LAYER0); // VINYL_LAYER0
    if (InstalledPart)
        _CustomizeSub->InstalledPartOptionIndex = CustomizeSub_GetVinylGroupIndex(InstalledPart->GroupNumber_UpgradeLevel & 0x1F) - HasNoCustomVinyls;
    else
        _CustomizeSub->InstalledPartOptionIndex = 1;
    PreviousMenu = _CustomizeSub->FromCategory;
    if (PreviousMenu == MenuID::CustomizeCategory_Visual)
    {
        InitialPosition = _CustomizeSub->InCartPartOptionIndex;
        if (!InitialPosition)
        {
            if (_CustomizeSub->InstalledPartOptionIndex)
                IconScrollerMenu_SetInitialOption(_CustomizeSub, _CustomizeSub->InstalledPartOptionIndex);
            else
                IconScrollerMenu_SetInitialOption(_CustomizeSub, 1);
            goto LABEL_26;
        }
    }
    else
    {
        InitialPosition = IconScroller_GetOptionIndexWithID(&_CustomizeSub->Options, EDX_Unused, PreviousMenu);
    }
    if (_CustomizeSub->bFadeInIconsImmediately)
    {
        _CustomizeSub->Options.fCurFadeTime = 0.0f;
        _CustomizeSub->Options.bDelayUpdate = 0;
        _CustomizeSub->Options.bFadingIn = 1;
        _CustomizeSub->Options.bFadingOut = 0;
    }
    (*(void(__thiscall**)(DWORD*, unsigned int))((BYTE*)_CustomizeSub->Options.vtable + 64))((DWORD*)&_CustomizeSub->Options, InitialPosition);
LABEL_26:
    result = _CustomizeSub->FromCategory;
    if (result >= MenuID::Customize_Vinyls_Min && result <= VinylGroupsCount + MenuID::Customize_Vinyls_First)
        _CustomizeSub->FromCategory = MenuID::CustomizeCategory_Visual;
    return result;
}

int __fastcall CustomizeSub_Setup(CustomizeSub* _CustomizeSub, void* EDX_Unused)
{
    unsigned int MenuID;

    MenuID = _CustomizeSub->Category;

    switch (MenuID)
    {
        // Main Categories
    case MenuID::CustomizeCategory_Parts:
        CustomizeSub_SetupParts(_CustomizeSub, EDX_Unused);
        break;
    case MenuID::CustomizeCategory_Performance:
        CustomizeSub_SetupPerformance(_CustomizeSub, EDX_Unused);
        break;
    case MenuID::CustomizeCategory_Visual:
        CustomizeSub_SetupVisual(_CustomizeSub, EDX_Unused);
        break;

        // Decal Slots
    case MenuID::Customize_Decals_Windshield:
    case MenuID::Customize_Decals_RearWindow:
    case MenuID::Customize_Decals_LeftDoor:
    case MenuID::Customize_Decals_RightDoor:
    case MenuID::Customize_Decals_LeftQuarter:
    case MenuID::Customize_Decals_RightQuarter:
        CustomizeSub_SetupDecalPositions(_CustomizeSub, EDX_Unused);
        break;

        // Rims
    case MenuID::Customize_Parts_Rims:
        CustomizeSub_SetupRimBrands(_CustomizeSub, EDX_Unused);
        break;

        // Attachments
    case MenuID::Customize_Parts_Attachments:
        CustomizeSub_SetupAttachments(_CustomizeSub, EDX_Unused);
        break;

        // Damage parts
    case MenuID::Customize_Parts_Damage:
        CustomizeSub_SetupDamageParts(_CustomizeSub, EDX_Unused);
        break;

        // Vinyl Groups
    case MenuID::Customize_Visual_Vinyls:
        CustomizeSub_SetupVinylGroups(_CustomizeSub, EDX_Unused);
        break;

        // Decal Locations
    case MenuID::Customize_Visual_Decals:
        CustomizeSub_SetupDecalLocations(_CustomizeSub, EDX_Unused);
        break;
    }

    return CustomizeSub_RefreshHeader(_CustomizeSub);
}

void __fastcall CustomizeSub_NotificationMessage(CustomizeSub* _CustomizeSub, void* EDX_Unused, DWORD MessageHash, FEObject* FEObject, DWORD param1, DWORD param2)
{
    CustomizeMainOption* TheOption;
    ShoppingCartItem* TheCartItem; // IsPartTypeInCart returns the cart item
    CarPart* TheCarPart;
    unsigned int RimBrand;
    int OptionMenuID, CarSlotID;

    SetStockPartOption* _PartOption = (SetStockPartOption*)_CustomizeSub->Options.pCurrentNode; // CustomizeMainOption (SetStockPartOption for the stock option)
    short PartMenuID = _PartOption->Category;
    int CurrentMenuID = _CustomizeSub->Category;

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    if (((CurrentMenuID == MenuID::CustomizeCategory_Parts && PartMenuID == MenuID::Customize_Parts_Rims)
        || (CurrentMenuID == MenuID::CustomizeCategory_Visual && (PartMenuID == MenuID::Customize_Visual_RimPaint || PartMenuID == MenuID::Customize_Visual_Tires)))
        && MessageHash == 0xC407210)
    {
        // do nothing (A dialog is open, wait till there is a button press)
    }
    else CustomizeCategoryScreen_NotificationMessage(_CustomizeSub, MessageHash, FEObject, param1, param2);

    switch (MessageHash)
    {
    case 0xCF91AACD:
        CustomizeShoppingCart_ExitShoppingCart();
        break;

    case 0xC519BFC3: // PAD_BUTTON4
        if (/*(*((BYTE*)FEDatabase + 300) & 1) == 0 && !*(bool*)g_bTestCareerCustomization && */CurrentMenuID == MenuID::CustomizeCategory_Performance) // Career Mode (canceled) & Performance Menu
        {
            DialogInterface_ShowTwoButtons(_CustomizeSub->PackageFilename, "", 3, 0x70E01038, 0x417B25E4, 0x6820E23E, 0xB4EDEB6D, 0, 0x892CB612); // COMMON_YES, COMMON_NO, YesButton, NoButton, CD_MAX_PERFORMANCE_DLG
            (*(void(__thiscall**)(DWORD*))((BYTE*)_CustomizeSub->vtable + 12))((DWORD*)_CustomizeSub); // RefreshHeader
        }
        break;

    case 0xB4EDEB6D: // NoButton
    LABEL_59:
        _CustomizeSub->Options.bReactToInput = 1;
        (*(void(__thiscall**)(DWORD*))((BYTE*)_CustomizeSub->vtable + 12))((DWORD*)_CustomizeSub); // RefreshHeader
        break;

    case 0xC407210: // BUTTON_PRESSED
        if (PartMenuID >= MenuID::Customize_Decals_Windshield && PartMenuID <= MenuID::Customize_Decals_RightQuarter)
            *(int*)CustomizeDecals_CurrentDecalLocation = PartMenuID;
        (*(void(__thiscall**)(DWORD*))(*(DWORD*)_PartOption + 8))((DWORD*)_PartOption);// IsStockOption (dunno why called here)
        if (!(*(bool(__thiscall**)(DWORD*))(*(DWORD*)_PartOption + 8))((DWORD*)_PartOption) // IsStockOption
            || (_PartOption->StockPart->PartState & 0xF0) != 16
            || !_CustomizeSub->InCartPartOptionIndex)
        {
            goto LABEL_34;
        }

        if (PartMenuID == MenuID::Customize_Vinyls_Min) // Stock vinyl
        {
            CarSlotID = CARSLOTID_VINYL_LAYER0;
            for (int i = 0; i < 4; ++i)
            {
                TheCartItem = (ShoppingCartItem*)CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, i + CARSLOTID_VINYL_COLOUR0_0);
                if (TheCartItem)
                    CarCustomizeManager_RemoveFromCart(gCarCustomizeManager, TheCartItem);
            }
        }
        else
        {
            if (PartMenuID != MenuID::Customize_Rims_Min)
            {
            LABEL_34:
                if (bStrICmp((char*)_CustomizeSub->PackageFilename, *(char**)g_pCustomizeSubTopPkg)
                    && bStrICmp((char*)_CustomizeSub->PackageFilename, *(char**)g_pCustomizeSubPkg))
                {
                    return;
                }
                CurrentMenuID = _CustomizeSub->Category;
                if (CurrentMenuID != MenuID::Customize_Parts_Rims)
                {
                    if (CurrentMenuID == MenuID::Customize_Visual_Vinyls)
                    {
                        if (sub_50E780((DWORD*)&_CustomizeSub->Options) == 1) // IconPanel_GetIndex??
                        {
                            TheCartItem = (ShoppingCartItem*)CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, CARSLOTID_VINYL_LAYER0);
                            if (TheCartItem)
                            {
                                TheCarPart = TheCartItem->ToBuy->ThePart;
                                if (TheCarPart)
                                    _CustomizeSub->InCartPartOptionIndex = CustomizeSub_GetVinylGroupIndex(TheCarPart->GroupNumber_UpgradeLevel & 0x1F);
                                else
                                    _CustomizeSub->InCartPartOptionIndex = 1;
                            }
                            TheCarPart = (CarPart*)CarCustomizeManager_GetInstalledCarPart(gCarCustomizeManager, CARSLOTID_VINYL_LAYER0);
                            if (TheCarPart)
                            {
                                _CustomizeSub->InstalledPartOptionIndex = CustomizeSub_GetVinylGroupIndex(TheCarPart->GroupNumber_UpgradeLevel & 0x1F);
                            }
                            else
                            {
                                _CustomizeSub->InstalledPartOptionIndex = 1;
                            }
                            goto LABEL_59;
                        }
                    }
                    else if (CurrentMenuID == MenuID::CustomizeCategory_Visual) // Visual
                    {
                        switch (PartMenuID)
                        {
                        case MenuID::Customize_Visual_RimPaint: // Rim paint
                            if (CarCustomizeManager_AreAllRimsStock(gCarCustomizeManager, EDX_Unused) && !(CarConfigs[CarTypeID].Textures.TireInnerMask)) // If both rims are stock and no tire inner mask
                            {
                                DialogInterface_ShowOneButton(_CustomizeSub->PackageFilename, "", 1, 0x417B2601, 0xB4EDEB6D, 0xBDB19A9F); // COMMON_OK, NoButton, CUSTOMIZE_CANT_PAINT_STOCK_RIMS
                                return;
                            }
                            cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, _PartOption->ToPkg, _PartOption->Category, 0, 0);
                            break;
                            
                        case MenuID::Customize_Visual_Tires: // Tires
                            if (CarCustomizeManager_AreAllRimsStock(gCarCustomizeManager, EDX_Unused)) // If both rims are stock
                            {
                                DialogInterface_ShowOneButton(_CustomizeSub->PackageFilename, "", 1, 0x417B2601, 0xB4EDEB6D, 0x6EAD8563); // COMMON_OK, NoButton, CUSTOMIZE_CANT_CHANGE_TIRES_OF_STOCK_RIMS
                                return;
                            }

                            SwitchPackage:
                            cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, _PartOption->ToPkg, _PartOption->Category, 0, 0);
                            break;
                            
                        default:
                            return;
                        }
                    }
                    else if (CurrentMenuID == MenuID::CustomizeCategory_Parts) // Parts
                    {
                        switch (PartMenuID)
                        {
                        case MenuID::Customize_Parts_Rims: // Rims
                            if (SeparateRims)
                            {
                                DialogInterface_ShowThreeButtons(_CustomizeSub->PackageFilename, "", 3,
                                    CT_bStringHash("CUSTOMIZE_FRONT_WHEEL"),
                                    CT_bStringHash("CUSTOMIZE_REAR_WHEEL"),
                                    CT_bStringHash("CUSTOMIZE_ALL_WHEELS"),
                                    CT_bStringHash("CUSTOMIZE_FRONT_WHEEL"),
                                    CT_bStringHash("CUSTOMIZE_REAR_WHEEL"),
                                    CT_bStringHash("CUSTOMIZE_ALL_WHEELS"),
                                    0xB4EDEB6D,
                                    2,
                                    CT_bStringHash("CUSTOMIZE_CHOOSE_FRONT_REAR_WHEEL"));
                                return;
                            }
                            else
                            {
                                RimsToCustomize = 0;
                                goto SwitchPackage;
                            }
                            
                        default:
                            return;
                        }
                    }
                LABEL_44:
                    cFEng_QueuePackageMessage((int*)*(DWORD**)cFEng_mInstance, 0x587C018B, _CustomizeSub->PackageFilename, 0);
                    return;
                }
                if (!_PartOption || ((*(int(__thiscall**)(DWORD*, DWORD*))((BYTE*)_CustomizeSub->Options.vtable + 36))((DWORD*)&_CustomizeSub->Options, (DWORD*)_PartOption) != 1 // IconPanel_GetOptionIndex: stock
                    && *(DWORD*)_PartOption != (DWORD)SameAsRimOption_vTable)) // Same as front/rear
                {
                    goto LABEL_44;
                }
                TheCartItem = (ShoppingCartItem*)CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, RimsToCustomize < 0 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL);
                if (TheCartItem)
                {
                    RimBrand = CarPart_GetAppliedAttributeUParam(TheCartItem->ToBuy->ThePart, 0xEBB03E66, 0);
                    _CustomizeSub->InCartPartOptionIndex = CustomizeSub_GetRimBrandIndex(_CustomizeSub, EDX_Unused, RimBrand);
                }
                TheCarPart = (CarPart*)CarCustomizeManager_GetInstalledCarPart(gCarCustomizeManager, RimsToCustomize < 0 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL);
                if (TheCarPart)
                {
                    RimBrand = CarPart_GetAppliedAttributeUParam(TheCarPart, 0xEBB03E66, 0);
                    _CustomizeSub->InstalledPartOptionIndex = CustomizeSub_GetRimBrandIndex(_CustomizeSub, EDX_Unused, RimBrand);
                }
                goto LABEL_59;
            }
            CarSlotID = RimsToCustomize < 0 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL;
        }
        TheCartItem = (ShoppingCartItem*)CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, CarSlotID);
        if (TheCartItem)
        {
            CarCustomizeManager_RemoveFromCart(gCarCustomizeManager, TheCartItem);
            _CustomizeSub->InCartPartOptionIndex = 0;
            (*(void(__thiscall**)(DWORD*))((BYTE*)_CustomizeSub->vtable + 12))((DWORD*)_CustomizeSub); // RefreshHeader
        }
        goto LABEL_34;
    case 0x5A928018:
        if (_CustomizeSub->InCartPartOptionIndex)
        {
            TheOption = (CustomizeMainOption*)IconPanel_GetOption(&_CustomizeSub->Options, _CustomizeSub->InCartPartOptionIndex);
            if (TheOption)
            {
                OptionMenuID = TheOption->Category;
                if (OptionMenuID == MenuID::Customize_Parts_Rims)
                {
                    CarSlotID = RimsToCustomize < 0 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL;
                }
                else
                {
                    if (OptionMenuID != MenuID::Customize_Visual_Vinyls)
                        return;
                    CarSlotID = CARSLOTID_VINYL_LAYER0; // VINYL_LAYER0
                }
                if (!CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, CarSlotID))
                {
                    _CustomizeSub->InCartPartOptionIndex = 0;
                    (*(void(__thiscall**)(DWORD*))((BYTE*)_CustomizeSub->vtable + 12))((DWORD*)_CustomizeSub); // RefreshHeader
                }
            }
        }
        break;
    
	case 0x6820E23E: // YesButton
        CarCustomizeManager_MaxOutPerformance(gCarCustomizeManager);
        (*(void(__thiscall**)(DWORD*))((BYTE*)_CustomizeSub->vtable + 12))((DWORD*)_CustomizeSub); // RefreshHeader
        break;

    case 0xCA1DB6BE: // CUSTOMIZE_FRONT_WHEEL
        RimsToCustomize = 1;
        goto SwitchPackage;
        break;

    case 0xCCB3C3DF: // CUSTOMIZE_REAR_WHEEL
        RimsToCustomize = -1;
        goto SwitchPackage;
        break;

    case 0xB3361A61: // CUSTOMIZE_ALL_WHEELS
        RimsToCustomize = 0;
        goto SwitchPackage;
        break;
    }
}