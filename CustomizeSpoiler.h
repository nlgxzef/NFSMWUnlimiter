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
        if ((TheSelectablePart->ThePart->GroupNumber_UpgradeLevel & 0x1F) == _CustomizeSpoiler->TheFilter || (TheSelectablePart->ThePart->GroupNumber_UpgradeLevel & 0x1F) == 4)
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
}