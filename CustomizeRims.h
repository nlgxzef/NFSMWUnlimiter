#include "stdio.h"
#include "InGameFunctions.h"

unsigned int __fastcall CustomizeRims_GetCategoryBrandHash(CustomizeRims* _CustomizeRims, int EDX_Unused)
{
    int CurrCategoryID = (_CustomizeRims->Category - MenuID::Customize_Rims_First);

    int RimBrandsCount = RimBrands.size();
    if (RimBrandsCount <= CurrCategoryID) return -1;
    
    return RimBrands[CurrCategoryID].BrandNameHash;
}

bool IsNoRimSize(int BrandID)
{
    int CurrCategoryID = (BrandID - MenuID::Customize_Rims_First);

    int RimBrandsCount = RimBrands.size();
    if (RimBrandsCount <= CurrCategoryID) return 0;

    return RimBrands[CurrCategoryID].NoRimSize;
}

void __fastcall CustomizeRims_RefreshHeader(CustomizeRims* _CustomizeRims, void* EDX_Unused)
{
    char RimNameBuffer[64]; // [esp+4h] [ebp-40h] BYREF

    CustomizationScreen_RefreshHeader(_CustomizeRims);
    if (bList_TraversebList(&_CustomizeRims->Options.Options, 0) == _CustomizeRims->Options.iNumBookEnds) // No rims in brand??
    {
        FEObject* SomeObj1 = FEngFindObject(_CustomizeRims->PackageFilename, 0x8D1559A4);
        FEngSetInvisible(SomeObj1);
        FEObject* RimNameObj = FEngFindObject(_CustomizeRims->PackageFilename, 0x5E7B09C9);
        FEngSetInvisible(RimNameObj);
        FEObject* SomeObj2 = FEngFindObject(_CustomizeRims->PackageFilename, 0xF2492598);
        FEngSetInvisible(SomeObj2);
    }
    else
    {
        SelectablePart* SelectedPart = ((SelectablePart * (__thiscall**)(CustomizeRims*))_CustomizeRims->vtable)[5](_CustomizeRims); // +0x14 CustomizationScreen::GetSelectedPart
        switch (RimsToCustomize)
        {
        case -1:
            CarCustomizeManager_PreviewPart(gCarCustomizeManager, CARSLOTID_REAR_WHEEL, SelectedPart->ThePart); // Rear
            break;
        case 0:
        default:
            CarCustomizeManager_PreviewPart(gCarCustomizeManager, SelectedPart->CarSlotID, SelectedPart->ThePart); // All
            CarCustomizeManager_PreviewPart(gCarCustomizeManager, CARSLOTID_REAR_WHEEL, SelectedPart->ThePart);
            break;
        case 1:
            CarCustomizeManager_PreviewPart(gCarCustomizeManager, SelectedPart->CarSlotID, SelectedPart->ThePart); // Front
            break;
        }
        FEPrintf(_CustomizeRims->PackageFilename, 0xE6782841, "%$d\"", _CustomizeRims->InnerRadius); // inch
        
        DWORD LanguageHash = CarPart_GetAppliedAttributeUParam(SelectedPart->ThePart, CT_bStringHash("LANGUAGEHASH"), 0);
        if (LanguageHash)
        {
            FEngSetLanguageHash(_CustomizeRims->PackageFilename, 0x5E7B09C9, LanguageHash);
        }
        else
        {
            bSNPrintf(RimNameBuffer, 64, "%s", CarPart_GetName(SelectedPart->ThePart)); // Get part debug name
            if ((strlen(RimNameBuffer) > 6) && !IsNoRimSize(_CustomizeRims->Category)) RimNameBuffer[strlen(RimNameBuffer) - 6] = '\0'; // Trim last 6 characters if the rim has size
            FEPrintf(_CustomizeRims->PackageFilename, 0x5E7B09C9, "%s", RimNameBuffer);
        }

        // Fix cost and trade in display
        if (CarCustomizeManager_IsCareerMode())
        {
            if (!CustomizeIsInBackRoom())
            {
                // Recalculate cost and trade in values
                CarPart* InstalledFrontRim = (CarPart*)CarCustomizeManager_GetInstalledCarPart(gCarCustomizeManager, CARSLOTID_FRONT_WHEEL);
                CarPart* InstalledRearRim = (CarPart*)CarCustomizeManager_GetInstalledCarPart(gCarCustomizeManager, CARSLOTID_REAR_WHEEL);
                int UnlockFilter = CarCustomizeManager_GetUnlockFilter();
                int TradeIn = 0;
                //int CartTotal = CarCustomizeManager_GetCartTotal(gCarCustomizeManager, 2);
                int Cost = UnlockSystem_GetCarPartCost(UnlockFilter, CARSLOTID_FRONT_WHEEL, SelectedPart->ThePart, 0);

                if (InstalledFrontRim && RimsToCustomize != -1)
                {
                    TradeIn += UnlockSystem_GetCarPartCost(UnlockFilter, CARSLOTID_FRONT_WHEEL, InstalledFrontRim, 0);
                }

                if (InstalledRearRim && RimsToCustomize != 1)
                {
                    TradeIn += UnlockSystem_GetCarPartCost(UnlockFilter, CARSLOTID_REAR_WHEEL, InstalledRearRim, 0);
                }

                if (RimsToCustomize == 0) Cost *= 2;

                TradeIn = TradeIn * *(float*)_gTradeInFactor;

                FEPrintf(_CustomizeRims->PackageFilename, 0xDBB80EDD, "%$d", Cost); // Total cost amount
                FEPrintf(_CustomizeRims->PackageFilename, 0xA91EDA8A, "%$d", TradeIn); // Trade in amount
                //FEPrintf(_CustomizeRims->PackageFilename, 0x7A6D2F71, "%$d", CartTotal); // Total
            }
        }
    }

    if (IsNoRimSize(_CustomizeRims->Category))
    {
        FEObject* Inch = FEngFindObject(_CustomizeRims->PackageFilename, 0x4BF687BF); // Customize Rims
        if (!Inch) Inch = FEngFindObject(_CustomizeRims->PackageFilename, 0x4BF5F2DC); // Backroom
        FEngSetInvisible(Inch);
    }
}

void __fastcall CustomizeRims_NotificationMessage(CustomizeRims* _CustomizeRims, void* EDX_Unused, DWORD MessageHash, FEObject* FEObject, DWORD param1, DWORD param2)
{
    SelectablePart* ASelectablePart; // eax
    CustomizePartOption* v7; // eax

    if (MessageHash != 0x91DFDF84) // Adds to cart, we will do it our way
        CustomizationScreen_NotificationMessage(_CustomizeRims, MessageHash, FEObject, param1, param2);

    switch (MessageHash)
    {
    case 0x5073EF13: // PAD_LTRIGGER
        if (!IsNoRimSize(_CustomizeRims->Category)) CustomizeRims_ScrollRimSizes(_CustomizeRims, -1);
        break;

    case 0xD9FEEC59:  // PAD_RTRIGGER
        if (!IsNoRimSize(_CustomizeRims->Category)) CustomizeRims_ScrollRimSizes(_CustomizeRims, 1);
        break;

    case 0xC519BFBF: // PAD_BUTTON0
        *(int*)_Showcase_FromFilter = _CustomizeRims->InnerRadius;
        break;

    case 0x911AB364: // PAD_BACK
        cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizeSubTopPkg, _CustomizeRims->FromCategory | (_CustomizeRims->Category << 16), 0, 0);
        break;

    case 0x5A928018: // Unk (Remove from cart??)
        ASelectablePart = ((SelectablePart * (__thiscall**)(CustomizeRims*))_CustomizeRims->vtable)[6](_CustomizeRims); // +24 CustomizationScreen::FindInCartPart
        if (ASelectablePart)
        {
            if (!CarCustomizeManager_IsPartInCart(gCarCustomizeManager, ASelectablePart))
            {
                ASelectablePart->PartState = (eCustomizePartState)(ASelectablePart->PartState & 0xFu);
                ((void(__thiscall**)(CustomizeRims*))_CustomizeRims->vtable)[3](_CustomizeRims); // +12 RefreshHeader
            }
        }
        break;

    case 0x91DFDF84: // AddToCart thing, copied from CustomizationScreen_NotificationMessage
        v7 = _CustomizeRims->pReplacingOption;
        if (v7)
        {
            v7->ThePart->PartState = (eCustomizePartState)(v7->ThePart->PartState & 0xFu);
            _CustomizeRims->pReplacingOption = 0;
        }
        ASelectablePart = ((SelectablePart * (__thiscall**)(CustomizeRims*))_CustomizeRims->vtable)[5](_CustomizeRims); // +20 CustomizationScreen::GetSelectedPart

        switch (RimsToCustomize)
        {
        case -1: // Rear
            ASelectablePart->CarSlotID = CARSLOTID_REAR_WHEEL;
            CarCustomizeManager_AddToCart(gCarCustomizeManager, ASelectablePart);
            break;
        case 0: // All
        default:
            CarCustomizeManager_AddToCart(gCarCustomizeManager, ASelectablePart);
            ASelectablePart->CarSlotID = CARSLOTID_REAR_WHEEL;
            CarCustomizeManager_AddToCart(gCarCustomizeManager, ASelectablePart);
            break;
        case 1: // Front
            CarCustomizeManager_AddToCart(gCarCustomizeManager, ASelectablePart);
            break;
        }

        ASelectablePart = ((SelectablePart * (__thiscall**)(CustomizeRims*))_CustomizeRims->vtable)[5](_CustomizeRims); // +20 CustomizationScreen::GetSelectedPart
        ASelectablePart->PartState = (eCustomizePartState)(ASelectablePart->PartState & 0xF | 0x20);
        ((void(__thiscall**)(CustomizeRims*))_CustomizeRims->vtable)[3](_CustomizeRims); // +12 RefreshHeader
        break;
    }
}

void __fastcall CustomizeRims_BuildRimsList(CustomizeRims* _CustomizeRims, void* EDX_Unused, int Index)
{
    IconScroller* TheIconScroller; // ebx MAPDST
    SelectablePart* TheSelectablePart; // esi
    DWORD PartIcon; // ebp
    char PartName; // bl
    bool IsLocked; // al
    DWORD CategoryBrandHash; // edx
    DWORD InitialOption; // eax MAPDST
    DWORD i; // [esp+Ch] [ebp-20h]
    unsigned int UnlockHash; // [esp+14h] [ebp-18h]
    bTList<SelectablePart> PartList; // [esp+18h] [ebp-14h] BYREF

    TheIconScroller = &_CustomizeRims->Options;
    ((void(__thiscall**)(IconScroller*))TheIconScroller->vtable)[3](TheIconScroller); // +12
    ((void(__thiscall**)(IconScroller*))TheIconScroller->vtable)[15](TheIconScroller); // +60
    CategoryBrandHash = CustomizeRims_GetCategoryBrandHash(_CustomizeRims, (int)EDX_Unused);
    CarCustomizeManager_GetCarPartList_Game(gCarCustomizeManager, CARSLOTID_FRONT_WHEEL, &PartList, CategoryBrandHash); // 67 doesn't filter by brand
    int IndexActive = 0;
    CarPart* TheActivePart = 0;
    if (Index == -1) TheActivePart = (CarPart*)CarCustomizeManager_GetActivePartFromSlot(gCarCustomizeManager, RimsToCustomize == -1 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL); // REAR/FRONT_WHEEL

    for (i = 1; !PartList.IsEmpty(); )
    {
        TheSelectablePart = PartList.RemoveHead();
        if ((IsNoRimSize(_CustomizeRims->Category) || (_CustomizeRims->InnerRadius == (int)CarPart_GetAppliedAttributeIParam(TheSelectablePart->ThePart, 0xEB0101E2, 0))) // Inner Radius matches || IsNoRimSize 
            && (!CarPart_GetAppliedAttributeIParam(TheSelectablePart->ThePart, CT_bStringHash("REAR"), 0))) // && Has no rear attribute applied
        {
            UnlockHash = CarCustomizeManager_GetUnlockHash_CarPart(gCarCustomizeManager, TheSelectablePart->ThePart, _CustomizeRims->Category, TheSelectablePart->UpgradeLevel);
            PartIcon = CarPart_GetAppliedAttributeIParam(TheSelectablePart->ThePart, CT_bStringHash("TEXTUREHASH"), 0x294D2A3);
            PartName = TheSelectablePart->ThePart->GroupNumber_UpgradeLevel >> 5;
            IsLocked = CarCustomizeManager_IsPartLocked(gCarCustomizeManager, EDX_Unused, TheSelectablePart, 0);
            CustomizationScreen_AddPartOption(_CustomizeRims, TheSelectablePart, PartIcon, PartName, 0, UnlockHash, IsLocked);
            if (TheActivePart && TheSelectablePart->ThePart == TheActivePart) IndexActive = i;
            ++i;
        }
        else
        {
            delete TheSelectablePart; // game's virtual deleting destructor
        }
    }

    if (Index == -1) Index = TheActivePart ? IndexActive : 1;
    InitialOption = *(int*)_Showcase_FromIndex;
    if (*(int*)_Showcase_FromIndex)
    {
        if (_CustomizeRims->bFadeInIconsImmediately)
        {
            TheIconScroller->bDelayUpdate = 0;
            TheIconScroller->bFadingIn = 1;
            TheIconScroller->bFadingOut = 0;
            TheIconScroller->fCurFadeTime = 0;
        }
        ((void(__thiscall**)(IconScroller*, DWORD))TheIconScroller->vtable)[16](TheIconScroller, InitialOption); // +64
        *(int*)_Showcase_FromIndex = 0;
    }
    else
    {
        if (_CustomizeRims->bFadeInIconsImmediately)
        {
            TheIconScroller->bDelayUpdate = 0;
            TheIconScroller->bFadingIn = 1;
            TheIconScroller->bFadingOut = 0;
            TheIconScroller->fCurFadeTime = 0;
        }
        ((void(__thiscall**)(IconScroller*, DWORD))TheIconScroller->vtable)[16](TheIconScroller, Index); // +64
    }
    PartList.DeleteAllElements(); // was bTList_SelectablePart_dtor (0x7B3F00), same behaviour
}

void __fastcall CustomizeRims_Setup(CustomizeRims* _CustomizeRims, void* EDX_Unused)
{
    const char* FEPackage; // eax
    FEImage* ArrowL; // eax
    FEImage* ArrowR; // eax
    CarPart* TheActivePart; // eax

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    int CurrCategoryID = (_CustomizeRims->Category - MenuID::Customize_Rims_First);

    // Add the brands from ini
    if (CurrCategoryID < RimBrands.size())
    {
        if (CurrCategoryID == 0)
        {
            _CustomizeRims->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsRimsCustom;

            if (_CustomizeRims->DisplayHelper.TitleHash == -1) _CustomizeRims->DisplayHelper.TitleHash = RimBrands[CurrCategoryID].StringHash;
        }
        else
        {
            _CustomizeRims->DisplayHelper.TitleHash = RimBrands[CurrCategoryID].StringHash;
        }
    }
    else _CustomizeRims->DisplayHelper.TitleHash = 0xE167F7C8; // CO_RIM_STYLE

    FEPackage = _CustomizeRims->PackageFilename;
    ArrowL = FEngFindImage(FEPackage, 0x91C4A50u);
    FEngSetButtonTexture(ArrowL, 0x5BC); // L1
    ArrowR = FEngFindImage(FEPackage, 0x2D145BE3u);
    FEngSetButtonTexture(ArrowR, 0x682); // R1

    int MinInnerRadius = CarCustomizeManager_GetMinInnerRadius(gCarCustomizeManager);
    int MaxInnerRadius = CarCustomizeManager_GetMaxInnerRadius(gCarCustomizeManager);

    _CustomizeRims->InnerRadius = MinInnerRadius;
    _CustomizeRims->MinRadius = MinInnerRadius;
    _CustomizeRims->MaxRadius = MaxInnerRadius;

    TheActivePart = (CarPart*)CarCustomizeManager_GetActivePartFromSlot(gCarCustomizeManager, RimsToCustomize == -1 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL); // REAR/FRONT_WHEEL
    if (*(int*)_Showcase_FromFilter == -1)
    {
        if (TheActivePart)
            _CustomizeRims->InnerRadius = CarPart_GetAppliedAttributeIParam(TheActivePart, 0xEB0101E2, 0);
    }
    else
    {
        _CustomizeRims->InnerRadius = *(int*)_Showcase_FromFilter;
        *(int*)_Showcase_FromFilter = -1;
    }
    CustomizeRims_BuildRimsList(_CustomizeRims, EDX_Unused, -1);
    ((void(__thiscall**)(CustomizeRims*))_CustomizeRims->vtable)[3](_CustomizeRims); // +12 RefreshHeader
}