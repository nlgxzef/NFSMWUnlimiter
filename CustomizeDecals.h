#include "stdio.h"
#include "InGameFunctions.h"

int __fastcall CustomizeDecals_GetSlotIDFromCategory(CustomizeDecals* _CustomizeDecals, void* EDX_Unused)
{
    int result; // eax

    switch (*(int*)CustomizeDecals_CurrentDecalLocation)
    {
    case MenuID::Customize_Decals_Windshield:
    default:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX5;
            break;
        case MenuID::Customize_Decals_Slot7:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX6;
            break;
        case MenuID::Customize_Decals_Slot8:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX7;
            break;
        }
        break;
    case MenuID::Customize_Decals_RearWindow:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX5;
            break;
        case MenuID::Customize_Decals_Slot7:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX6;
            break;
        case MenuID::Customize_Decals_Slot8:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX7;
            break;
        }
        break;
    case MenuID::Customize_Decals_LeftDoor:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX5;
            break;
        }
        break;
    case MenuID::Customize_Decals_RightDoor:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX5;
            break;
        }
        break;
    case MenuID::Customize_Decals_LeftQuarter:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX5;
            break;
        case MenuID::Customize_Decals_Slot7:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX6;
            break;
        case MenuID::Customize_Decals_Slot8:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX7;
            break;
        }
        break;
    case MenuID::Customize_Decals_RightQuarter:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX5;
            break;
        case MenuID::Customize_Decals_Slot7:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX6;
            break;
        case MenuID::Customize_Decals_Slot8:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX7;
            break;
        }
        break;
    }
    return result;
}

// 0x7B8556
void __declspec(naked) CustomizeDecals_BuildDecalList_GetUnlockHashCodeCave()
{
    _asm
    {
        mov edx, esi // SelectablePart
        //mov edx, dword ptr ds : [edx + 0x0C] // SelectablePart->CarPart
        call CarCustomizeManager_GetUnlockHash_CarPart

        push 0x7B855B
        retn
    }
}

// Decal initials (as in NFSU2Unlimiter): L1/R1 pick the first letter of the decals listed, PAD_BUTTON4 switches between black and white ones
#define DECAL_INITIAL_ALL PART_INITIAL_ALL
#define DECAL_INITIAL_START PART_INITIAL_START
#define DECAL_INITIAL_END PART_INITIAL_END

BYTE DecalInitial = DECAL_INITIAL_START;

void ScrollDecalInitial(int direction)
{
    ScrollPartInitial(DecalInitial, FilterDecalsByInitials, direction);
}

bool IsDecalInitial(CarPart* part)
{
    return IsPartInitial(part, DecalInitial, FilterDecalsByInitials);
}

// CustomizeDecals::BuildDecalList (0x7B83A0), with the decals filtered by colour (bIsBlack) and initial
void __fastcall CustomizeDecals_BuildDecalList(CustomizeDecals* _CustomizeDecals, void* EDX_Unused, unsigned int selected_name_hash)
{
    IconScroller* TheIconScroller = &_CustomizeDecals->Options;
    _CustomizeDecals->ScrollTime.PackedTime = 0;
    _CustomizeDecals->bNeedsRefresh = 1;
    ((void(__thiscall**)(IconScroller*))TheIconScroller->vtable)[3](TheIconScroller); // +12 RemoveAll
    ((void(__thiscall**)(IconScroller*))TheIconScroller->vtable)[15](TheIconScroller); // +60 AddInitialBookEnds

    int CarSlotID = CustomizeDecals_GetSlotIDFromCategory(_CustomizeDecals, EDX_Unused);

    // "None" first, the empty slot
    SelectablePart* NonePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
    if (NonePart)
    {
        *(DWORD*)NonePart = SelectablePart_vtable; // vptr
        NonePart->ThePart = 0;
        NonePart->CarSlotID = CarSlotID;
        NonePart->UpgradeLevel = 0;
        NonePart->PhysicsType = PUT_MAX;
        NonePart->PerformancePkg = 0;
        NonePart->PartState = CPS_AVAILABLE;
        NonePart->Price = 0;
        NonePart->JunkmanPart = 0;

        int PartState = CPS_AVAILABLE;
        if (CarCustomizeManager_IsPartInstalled(gCarCustomizeManager, NonePart)) PartState |= CPS_INSTALLED;
        else if (CarCustomizeManager_IsPartInCart(gCarCustomizeManager, NonePart)) PartState |= CPS_IN_CART;
        NonePart->PartState = (eCustomizePartState)PartState;
        CustomizationScreen_AddPartOption(_CustomizeDecals, NonePart, 0x697B4AD4, 0x60A662F5, 0, 0, 0); // CO_RETURN_TO_STOCK
    }

    bTList<SelectablePart> PartList;
    CarCustomizeManager_GetCarPartList_Game(gCarCustomizeManager, CarSlotID, &PartList, 0);

    int UnlockLevel = MapCarPartToUnlockable(CarSlotID);
    switch (UnlockLevel)
    {
    case ',': UnlockLevel = 1; break;
    case '.': UnlockLevel = 2; break;
    case '0': UnlockLevel = 3; break;
    }

    int InitialOption = 1;
    int OptionIndex = 2; // After "None"
    while (!PartList.IsEmpty())
    {
        SelectablePart* TheSelectablePart = PartList.RemoveHead();
        CarPart* ThePart = TheSelectablePart->ThePart;

        // Black decals have NAME == BRAND_NAME, white ones NAME == BRAND_NAME + "_WHITE"
        DWORD NameHash = CarPart_GetAppliedAttributeUParam(ThePart, 0xEBB03E66, 0); // BRAND_NAME
        if (!_CustomizeDecals->bIsBlack) NameHash = bStringHash2((char*)"_WHITE", NameHash);

        if (NameHash != CarPart_GetAppliedAttributeUParam(ThePart, CT_bStringHash("NAME"), 0) || !IsDecalInitial(ThePart))
        {
            delete TheSelectablePart; // game's virtual deleting destructor
            continue;
        }

        DWORD UnlockHash = CarCustomizeManager_GetUnlockHash_CarPart(gCarCustomizeManager, ThePart, _CustomizeDecals->Category, UnlockLevel);
        bool IsLocked = CarCustomizeManager_IsPartLocked(gCarCustomizeManager, EDX_Unused, TheSelectablePart, 0);
        CustomizationScreen_AddPartOption(_CustomizeDecals, TheSelectablePart, 0x697B4AD4, NameHash, 0, UnlockHash, IsLocked);

        if (CarPart_GetAppliedAttributeUParam(ThePart, 0xEBB03E66, 0) == selected_name_hash) InitialOption = OptionIndex;
        OptionIndex++;
    }

    if (*(int*)_Showcase_FromIndex)
    {
        InitialOption = *(int*)_Showcase_FromIndex;
        *(int*)_Showcase_FromIndex = 0;
    }
    if (_CustomizeDecals->bFadeInIconsImmediately)
    {
        TheIconScroller->bDelayUpdate = 0;
        TheIconScroller->bFadingIn = 1;
        TheIconScroller->bFadingOut = 0;
        TheIconScroller->fCurFadeTime = 0.0f;
    }
    ((void(__thiscall**)(IconScroller*, DWORD))TheIconScroller->vtable)[16](TheIconScroller, InitialOption); // +64 SetInitialPosIndex
    PartList.DeleteAllElements();
}

void(__thiscall* CustomizeDecals_RefreshHeader_Game)(CustomizeDecals* _CustomizeDecals) = (void(__thiscall*)(CustomizeDecals*))0x7B2A80;

// The letter goes in INITIAL and in front of the colour in DECAL_COLOR; INITIAL's group (INITIAL_GROUP) is hidden with the filter off, when the package has them
void __fastcall CustomizeDecals_RefreshHeader(CustomizeDecals* _CustomizeDecals, void* EDX_Unused)
{
    CustomizeDecals_RefreshHeader_Game(_CustomizeDecals);

    const char* FEPackage = _CustomizeDecals->PackageFilename;
    if (FilterDecalsByInitials)
    {
        FEString* InitialText = FEngFindString(FEPackage, CT_bStringHash("INITIAL"));
        if (InitialText)
        {
            if (DecalInitial != DECAL_INITIAL_ALL) FEPrintf_obj(InitialText, "%c", DecalInitial);
            else FEPrintf_obj(InitialText, "*");
        }

        // The black/white switcher reads "A / Black" (the game sets the colour alone, as a language hash)
        FEString* ColorText = FEngFindString(FEPackage, CT_bStringHash("DECAL_COLOR"));
        char* ColorName = GetLocalizedString(_CustomizeDecals->bIsBlack ? 0x41F0A3A5 : 0x436A98E9); // The game's black and white labels (CustomizeDecals::RefreshHeader)
        if (ColorText && ColorName)
        {
            if (DecalInitial != DECAL_INITIAL_ALL) FEPrintf_obj(ColorText, "%c / %s", DecalInitial, ColorName);
            else FEPrintf_obj(ColorText, "* / %s", ColorName);
        }
    }
    else
    {
        FEObject* InitialGroup = FEngFindObject(FEPackage, CT_bStringHash("INITIAL_GROUP"));
        if (InitialGroup) FEngSetInvisible(InitialGroup);
    }
}

// Rebuilds the list for the current colour and initial, keeping the selected decal's brand selected
void CustomizeDecals_RebuildDecalList(CustomizeDecals* _CustomizeDecals)
{
    SelectablePart* SelectedPart = ((SelectablePart * (__thiscall**)(CustomizeDecals*))_CustomizeDecals->vtable)[5](_CustomizeDecals); // GetSelectedPart
    CustomizeDecals_BuildDecalList(_CustomizeDecals, 0, (SelectedPart && SelectedPart->ThePart) ? CarPart_GetAppliedAttributeUParam(SelectedPart->ThePart, 0xEBB03E66, 0) : 0); // BRAND_NAME

    // IconScrollerMenu::RefreshHeader dims the arrow groups at the ends of the list, but only PAD_LEFT/PAD_RIGHT bring them back:
    // set both to normal first, so the new list's ends are the only ones dimmed
    const char* FEPackage = _CustomizeDecals->PackageFilename;
    FEObject* ArrowGroup = FEngFindObject(FEPackage, 0x3DF39A82); // ARROW GROUP LEFT
    if (ArrowGroup) FEngSetScript_obj(ArrowGroup, 0x6EBBFB68, 1); // NORMAL
    ArrowGroup = FEngFindObject(FEPackage, 0xFCD5B255); // ARROW GROUP RIGHT
    if (ArrowGroup) FEngSetScript_obj(ArrowGroup, 0x6EBBFB68, 1); // NORMAL

    ((void(__thiscall**)(CustomizeDecals*))_CustomizeDecals->vtable)[3](_CustomizeDecals); // +12 RefreshHeader
}

// CustomizeDecals::NotificationMessage (0x7BE040), with PAD_BUTTON4 switching black/white and L1/R1 changing the initial when FilterDecalsByInitials is on
void __fastcall CustomizeDecals_NotificationMessage(CustomizeDecals* _CustomizeDecals, void* EDX_Unused, DWORD MessageHash, FEObject* FEObject, DWORD param1, DWORD param2)
{
    CustomizationScreen_NotificationMessage(_CustomizeDecals, MessageHash, FEObject, param1, param2);

    switch (MessageHash)
    {
    case 0xC519BFBF: // PAD_BUTTON0, Showcase
        *(int*)_Showcase_FromFilter = _CustomizeDecals->bIsBlack;
        break;

    case 0x911AB364: // Back
        cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizeSubTopPkg, _CustomizeDecals->FromCategory | (_CustomizeDecals->Category << 16), 0, 0);
        break;

    case 0x5A928018:
    {
        SelectablePart* PartInCart = ((SelectablePart * (__thiscall**)(CustomizeDecals*))_CustomizeDecals->vtable)[6](_CustomizeDecals); // +24 FindInCartPart
        if (PartInCart && !CarCustomizeManager_IsPartInCart(gCarCustomizeManager, PartInCart))
        {
            PartInCart->PartState = (eCustomizePartState)(PartInCart->PartState & 0xF);
            ((void(__thiscall**)(CustomizeDecals*))_CustomizeDecals->vtable)[3](_CustomizeDecals); // +12 RefreshHeader
        }
        break;
    }

    case 0x5073EF13: // PAD_LTRIGGER
    case 0xD9FEEC59: // PAD_RTRIGGER
        if (FilterDecalsByInitials) ScrollDecalInitial(MessageHash == 0x5073EF13 ? -1 : 1);
        else _CustomizeDecals->bIsBlack = !_CustomizeDecals->bIsBlack;
        CustomizeDecals_RebuildDecalList(_CustomizeDecals);
        break;

    case CT_bStringHash("PAD_BUTTON4"): // Black/white
        if (FilterDecalsByInitials)
        {
            _CustomizeDecals->bIsBlack = !_CustomizeDecals->bIsBlack;
            CustomizeDecals_RebuildDecalList(_CustomizeDecals);
        }
        break;
    }
}
