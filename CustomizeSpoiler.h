#include "stdio.h"
#include "InGameFunctions.h"

void __fastcall CustomizeSpoiler_BuildPartOptionListFromFilter(CustomizeSpoiler* _CustomizeSpoiler, void* EDX_Unused, CarPart* TheActiveCarPart)
{
    IconScroller* TheIconScroller; // ebx MAPDST
    SelectablePart* TheSelectablePart; // esi
    char IsInBackroom; // al
    DWORD PartIcon; // ebp
    char PartName; // bl
    bool IsLocked; // al
    DWORD v16; // edx
    DWORD InitialOption; // eax MAPDST
    DWORD i; // [esp+Ch] [ebp-20h]
    unsigned int UnlockHash; // [esp+14h] [ebp-18h]
    bTList<SelectablePart> PartList; // [esp+18h] [ebp-14h] BYREF

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    TheIconScroller = &_CustomizeSpoiler->Options;
    ((void(__thiscall**)(IconScroller*))TheIconScroller->vtable)[3](TheIconScroller); // +12
    ((void(__thiscall**)(IconScroller*))TheIconScroller->vtable)[15](TheIconScroller); // +60
    CarCustomizeManager_GetCarPartList_Game(gCarCustomizeManager, CARSLOTID_SPOILER, &PartList, 0);
    for (i = 1; !PartList.IsEmpty(); )
    {
        TheSelectablePart = PartList.RemoveHead();
        if (((TheSelectablePart->ThePart->GroupNumber_UpgradeLevel & 0x1F) == _CustomizeSpoiler->TheFilter || (TheSelectablePart->ThePart->GroupNumber_UpgradeLevel & 0x1F) == 4)
            && !FrontEndCar_PartMissesMarker(CARSLOTID_SPOILER, TheSelectablePart->ThePart)) // An upgraded spoiler without its marker isn't drawn ([CarRenderInfo] HideNoMarkerSpoiler)
        {
            UnlockHash = CarCustomizeManager_GetUnlockHash_CarPart(gCarCustomizeManager, TheSelectablePart->ThePart, _CustomizeSpoiler->Category, TheSelectablePart->UpgradeLevel);
            IsInBackroom = CustomizeIsInBackRoom();
            PartIcon = IsInBackroom != 0 ? CarConfigs[CarTypeID].Icons.BackroomPartsSpoilers : CarConfigs[CarTypeID].Icons.PartsSpoilers;
            if (CarPart_GetAppliedAttributeIParam(TheSelectablePart->ThePart, CT_bStringHash("CARBONFIBRE"), 0))
                PartIcon = IsInBackroom != 0 ? CarConfigs[CarTypeID].Icons.BackroomPartsSpoilersCF : CarConfigs[CarTypeID].Icons.PartsSpoilersCF;
            PartName = TheSelectablePart->ThePart->GroupNumber_UpgradeLevel >> 5;
            IsLocked = CarCustomizeManager_IsPartLocked(gCarCustomizeManager, EDX_Unused, TheSelectablePart, 0);
            PartIcon = CarPart_GetAppliedAttributeIParam(TheSelectablePart->ThePart, CT_bStringHash("TEXTUREHASH"), PartIcon);
            CustomizationScreen_AddPartOption(_CustomizeSpoiler, TheSelectablePart, PartIcon, PartName, 0, UnlockHash, IsLocked);
            v16 = _CustomizeSpoiler->TheFilter;
            if (_CustomizeSpoiler->SelectedIndex[v16] == 1)
            {
                if (TheActiveCarPart && TheSelectablePart->ThePart == TheActiveCarPart)
                    _CustomizeSpoiler->SelectedIndex[v16] = i;
                ++i;
            }
        }
        else
        {
            delete TheSelectablePart; // game's virtual deleting destructor
        }
    }
    if (*(int*)_Showcase_FromIndex)
    {
        _CustomizeSpoiler->SelectedIndex[_CustomizeSpoiler->TheFilter] = *(int*)_Showcase_FromIndex;
        InitialOption = *(int*)_Showcase_FromIndex;
        if (_CustomizeSpoiler->bFadeInIconsImmediately)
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
        InitialOption = _CustomizeSpoiler->SelectedIndex[_CustomizeSpoiler->TheFilter];
        if (_CustomizeSpoiler->bFadeInIconsImmediately)
        {
            TheIconScroller->bDelayUpdate = 0;
            TheIconScroller->bFadingIn = 1;
            TheIconScroller->bFadingOut = 0;
            TheIconScroller->fCurFadeTime = 0;
        }
        ((void(__thiscall**)(IconScroller*, DWORD))TheIconScroller->vtable)[16](TheIconScroller, InitialOption); // +64
    }
    PartList.DeleteAllElements(); // was bTList_SelectablePart_dtor (0x7B3F00), same behaviour
}

void __fastcall CustomizeSpoiler_Setup(CustomizeSpoiler* _CustomizeSpoiler, void* EDX_Unused)
{
    const char* FEPackage; // eax
    FEImage* ArrowL; // eax
    FEImage* ArrowR; // eax
    CarPart* TheActivePart; // eax

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    CustomizationScreen_ResetEmptyList();

    FEPackage = _CustomizeSpoiler->PackageFilename;
    _CustomizeSpoiler->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsSpoilers;
    ArrowL = FEngFindImage(FEPackage, 0x91C4A50u);
    FEngSetButtonTexture(ArrowL, 0x5BC); // L1
    ArrowR = FEngFindImage(FEPackage, 0x2D145BE3u);
    FEngSetButtonTexture(ArrowR, 0x682); // R1
    TheActivePart = (CarPart*)CarCustomizeManager_GetActivePartFromSlot(gCarCustomizeManager, CARSLOTID_SPOILER); // SPOILER
    if (*(int*)_Showcase_FromFilter == -1)
    {
        if (TheActivePart && (TheActivePart->GroupNumber_UpgradeLevel & 0x1F) != 4)
            _CustomizeSpoiler->TheFilter = TheActivePart->GroupNumber_UpgradeLevel & 0x1F;
    }
    else
    {
        _CustomizeSpoiler->TheFilter = *(int*)_Showcase_FromFilter;
        *(int*)_Showcase_FromFilter = -1;
    }
    CustomizeSpoiler_BuildPartOptionListFromFilter(_CustomizeSpoiler, EDX_Unused, TheActivePart);
    ((void(__thiscall**)(CustomizeSpoiler*))_CustomizeSpoiler->vtable)[3](_CustomizeSpoiler); // +12 RefreshHeader

    // Only stock spoilers are left when the car has no spoiler marker: no groups to switch between
    if (FrontEndCar_PartMissesMarker(CARSLOTID_SPOILER, nullptr))
    {
        if (ArrowL) FEngSetInvisible((FEObject*)ArrowL);
        if (ArrowR) FEngSetInvisible((FEObject*)ArrowR);
        FEObject* GroupObject = FEngFindObject(FEPackage, 0x2C3CC2D3);
        if (GroupObject) FEngSetInvisible(GroupObject);
        FEObject* RegionGroup = FEngFindObject(FEPackage, CT_bStringHash("REGION GROUP")); // The whole group switcher in Spoilers(_BACKROOM).fng, the group's name (0x78008599) included
        if (RegionGroup) FEngSetInvisible(RegionGroup);
    }
}

void(__thiscall* CustomizeSpoiler_RefreshHeader_Game)(CustomizeSpoiler* _CustomizeSpoiler) = (void(__thiscall*)(CustomizeSpoiler*))0x7B1F30;

// An empty group: 0/0 and no part details (CustomizationScreen_RefreshEmptyList). The game's RefreshHeader hides the price, name and heat groups
// itself on an empty list and never shows them again, so the helper goes first there to see what was visible.
void __fastcall CustomizeSpoiler_RefreshHeader(CustomizeSpoiler* _CustomizeSpoiler, void* EDX_Unused)
{
    bool IsEmpty = bList_TraversebList(&_CustomizeSpoiler->Options.Options, 0) == _CustomizeSpoiler->Options.iNumBookEnds;
    if (IsEmpty) CustomizationScreen_RefreshEmptyList(_CustomizeSpoiler, PartListEmptyObjects, sizeof(PartListEmptyObjects) / sizeof(PartListEmptyObjects[0]));
    CustomizeSpoiler_RefreshHeader_Game(_CustomizeSpoiler);
    if (!IsEmpty) CustomizationScreen_RefreshEmptyList(_CustomizeSpoiler, PartListEmptyObjects, sizeof(PartListEmptyObjects) / sizeof(PartListEmptyObjects[0]));
}

void(__thiscall* CustomizeSpoiler_NotificationMessage_Game)(CustomizeSpoiler* _CustomizeSpoiler, DWORD MessageHash, FEObject* FEObject, DWORD param1, DWORD param2) = (void(__thiscall*)(CustomizeSpoiler*, DWORD, FEObject*, DWORD, DWORD))0x7BD560;

void __fastcall CustomizeSpoiler_NotificationMessage(CustomizeSpoiler* _CustomizeSpoiler, void* EDX_Unused, DWORD MessageHash, FEObject* FEObject, DWORD param1, DWORD param2)
{
    // L1/R1 switch the spoiler group: hidden with the switcher when the car has no spoiler marker
    if ((MessageHash == 0x5073EF13 || MessageHash == 0xD9FEEC59) && FrontEndCar_PartMissesMarker(CARSLOTID_SPOILER, nullptr)) return;
    CustomizeSpoiler_NotificationMessage_Game(_CustomizeSpoiler, MessageHash, FEObject, param1, param2);
}