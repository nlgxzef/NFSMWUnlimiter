#include "stdio.h"
#include "InGameFunctions.h"


// CustomizationScreen::GetSelectedPart (vtable +0x14)
__forceinline SelectablePart* CustomizePaint_GetSelectedPart(CustomizePaint* _CustomizePaint)
{
	return ((SelectablePart * (__thiscall**)(CustomizePaint*))_CustomizePaint->vtable)[5](_CustomizePaint);
}

DWORD __fastcall CustomizePaint_CalcNameHash(CustomizePaint* _CustomizePaint, void* EDX_Unused)
{
	DWORD result = -1;

	int MenuID = _CustomizePaint->Category;
	int PaintScrollerIndex = _CustomizePaint->TheFilter;
	int VinylColorCount = _CustomizePaint->NumRemapColors;

	// Get CarType Info
	FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
	int CarTypeID = FECarRecord_GetType(TheFECarRecord);

	CarPart* ActiveVinyl;

	switch (MenuID)
	{
	case MenuID::Customize_Visual_Paint:
	case MenuID::Customize_Visual_RimPaint:
		if (!PaintScrollerIndex)
		{
			result = CarConfigs[CarTypeID].Names.VisualPaintCustom;
			if (result == -1) result = PaintGroups[PaintScrollerIndex].StringHash;
		}
		else if (PaintScrollerIndex >= PaintGroups.size()) result = -1;
		else result = PaintGroups[PaintScrollerIndex].StringHash;
		break;

	//case MenuID::Customize_Visual_RimPaint:
		//result = 0xB3100A3E; // CP_FILTER_RIM
		//break;

	default: // Vinyls
		ActiveVinyl = (CarPart*)CarCustomizeManager_GetActivePartFromSlot(gCarCustomizeManager, CARSLOTID_VINYL_LAYER0); // VINYL_LAYER0

		switch (PaintScrollerIndex)
		{
		case 0:
			switch (VinylColorCount)
			{
			case 1:
				result = ActiveVinyl 
					? CarPart_GetAppliedAttributeUParam(ActiveVinyl, CT_bStringHash("COLOR0LANGUAGEHASH"), 0xD8EE1A80) 
					: 0xD8EE1A80; // CO_VINYL_COLOR
				break;
			case 2:
				result = ActiveVinyl 
					? CarPart_GetAppliedAttributeUParam(ActiveVinyl, CT_bStringHash("COLOR0LANGUAGEHASH"), 0x5198BA16) 
					: 0x5198BA16; // CP_FILTER_COLOR_1_2
				break;
			case 3:
				result = ActiveVinyl 
					? CarPart_GetAppliedAttributeUParam(ActiveVinyl, CT_bStringHash("COLOR0LANGUAGEHASH"), 0x5198BA17) 
					: 0x5198BA17; // CP_FILTER_COLOR_1_3
				break;
			case 4:
				result = ActiveVinyl 
					? CarPart_GetAppliedAttributeUParam(ActiveVinyl, CT_bStringHash("COLOR0LANGUAGEHASH"), 0x5198BA18) 
					: 0x5198BA18; // CP_FILTER_COLOR_1_4
				break;
			}
			break;
		case 1:
			switch (VinylColorCount)
			{
			case 2:
				result = ActiveVinyl
					? CarPart_GetAppliedAttributeUParam(ActiveVinyl, CT_bStringHash("COLOR1LANGUAGEHASH"), 0x5198BE57)
					: 0x5198BE57; // CP_FILTER_COLOR_2_2
				break;
			case 3:
				result = ActiveVinyl
					? CarPart_GetAppliedAttributeUParam(ActiveVinyl, CT_bStringHash("COLOR1LANGUAGEHASH"), 0x5198BE58)
					: 0x5198BE58; // CP_FILTER_COLOR_2_3
				break;
			case 4:
				result = ActiveVinyl
					? CarPart_GetAppliedAttributeUParam(ActiveVinyl, CT_bStringHash("COLOR1LANGUAGEHASH"), 0x5198BE59)
					: 0x5198BE59; // CP_FILTER_COLOR_2_4
				break;
			}
			break;
		case 2:
			switch (VinylColorCount)
			{
			case 3:
				result = ActiveVinyl
					? CarPart_GetAppliedAttributeUParam(ActiveVinyl, CT_bStringHash("COLOR2LANGUAGEHASH"), 0x5198C299)
					: 0x5198C299; // CP_FILTER_COLOR_3_3
				break;
			case 4:
				result = ActiveVinyl
					? CarPart_GetAppliedAttributeUParam(ActiveVinyl, CT_bStringHash("COLOR2LANGUAGEHASH"), 0x5198C29A)
					: 0x5198C29A; // CP_FILTER_COLOR_3_4
				break;
			}
			break;
		case 3:
			result = ActiveVinyl
				? CarPart_GetAppliedAttributeUParam(ActiveVinyl, CT_bStringHash("COLOR3LANGUAGEHASH"), 0x5198C6DB)
				: 0x5198C6DB; // CP_FILTER_COLOR_4_4
			break;
		}
	}

	return result;
}

void __fastcall CustomizePaint_RefreshHeader(CustomizePaint* _CustomizePaint, void* EDX_Unused)
{
    FEObject* PaintCostCareerGroup; // eax
    FEObject* PaintCategoryNameObject; // eax
    FEObject* PaintHeatLevelCareerGroup; // eax
    DWORD CurrColorSelectorID; // eax
    int PaintCategoryNameHash; // ecx
    DWORD CurrColorSelectorIDMinus1; // eax
    FEObject* PaintCategoryArrows; // eax MAPDST
    int CurrVinylColorID; // ebx
    SelectablePart** CurrVinylColorSelectablePart; // edi
    CarPart* PaintPart; // edi MAPDST
    SelectablePart* SelectedPaintSelectablePart; // eax MAPDST
    CustomizePaintDatum* CurrentPaintDatum; // eax
    bNode* CurrentPaintDatumNode; // eax
    int SelectedItemNumber; // eax
    unsigned int PaintUnlockData; // ebx
    int LastItemNumber; // [esp-Ch] [ebp-18h]
	BYTE r, g, b;

    CustomizationScreenHelper* ScreenHelper = &_CustomizePaint->DisplayHelper;
    CustomizationScreenHelper_DrawTitle(ScreenHelper);

	int MenuCategoryID = _CustomizePaint->Category;
	int VinylColorCount = _CustomizePaint->NumRemapColors;

	char const* CustomizePaintPackage = _CustomizePaint->PackageFilename;

    if (bList_TraversebList(&_CustomizePaint->ThePaints.data, 0) > 0)
    {
        ((void(__thiscall**)(ArrayScroller*))_CustomizePaint->ThePaints.vtable)[2](&_CustomizePaint->ThePaints); // +8 ArrayScroller::RefreshHeader
        CurrColorSelectorID = _CustomizePaint->TheFilter;

		PaintCategoryNameHash = CustomizePaint_CalcNameHash(_CustomizePaint, EDX_Unused);

		switch (MenuCategoryID)
		{
		case MenuID::Customize_Visual_Paint: // Body Paint
			PaintPart = CustomizePaint_GetSelectedPart(_CustomizePaint)->ThePart;
			SelectedPaintSelectablePart = CustomizePaint_GetSelectedPart(_CustomizePaint); // GetSelectedPart
			CarCustomizeManager_PreviewPart(gCarCustomizeManager, UnifyPaints ? CARSLOTID_BASE_PAINT : SelectedPaintSelectablePart->CarSlotID, PaintPart);
			break;
		case MenuID::Customize_Visual_RimPaint: // Rim Paint
			PaintPart = CustomizePaint_GetSelectedPart(_CustomizePaint)->ThePart;
			SelectedPaintSelectablePart = CustomizePaint_GetSelectedPart(_CustomizePaint); // GetSelectedPart
			CarCustomizeManager_PreviewPart(gCarCustomizeManager, UnifyPaints ? CARSLOTID_PAINT_RIM : SelectedPaintSelectablePart->CarSlotID, PaintPart);
			/*
			PaintCategoryArrows = FEngFindObject(CustomizePaintPackage, 0x2C526172);
			FEngSetInvisible(PaintCategoryArrows);*/
			break;
		default: // Vinyls
			CarCustomizeManager_PreviewPart(gCarCustomizeManager, gCarCustomizeManager->TheTempColoredPart->CarSlotID, gCarCustomizeManager->TheTempColoredPart->ThePart);

			if (VinylColorCount == 1)
			{
				PaintCategoryArrows = FEngFindObject(CustomizePaintPackage, 0x2C526172);
				FEngSetInvisible(PaintCategoryArrows);
			}
			CurrVinylColorID = 0;
			CurrVinylColorSelectablePart = SelectedPaintParts;
			do
			{
				if (CurrVinylColorID < VinylColorCount && *CurrVinylColorSelectablePart) CarCustomizeManager_PreviewPart(gCarCustomizeManager, (*CurrVinylColorSelectablePart)->CarSlotID, (*CurrVinylColorSelectablePart)->ThePart);
				++CurrVinylColorID;
				++CurrVinylColorSelectablePart;
			} while (CurrVinylColorID < 4);
			PaintPart = CustomizePaint_GetSelectedPart(_CustomizePaint)->ThePart;
			SelectedPaintSelectablePart = CustomizePaint_GetSelectedPart(_CustomizePaint); // GetSelectedPart
			CarCustomizeManager_PreviewPart(gCarCustomizeManager, SelectedPaintSelectablePart->CarSlotID, PaintPart);
			break;
		}

		FEngSetLanguageHash(CustomizePaintPackage, 0x78008599, PaintCategoryNameHash);

        SelectedPaintSelectablePart = CustomizePaint_GetSelectedPart(_CustomizePaint);
        CustomizationScreenHelper_SetCareerStuff(ScreenHelper, SelectedPaintSelectablePart, MenuCategoryID, 0);
        CurrentPaintDatum = (CustomizePaintDatum*)_CustomizePaint->ThePaints.currentDatum;
		if (CurrentPaintDatum)
		{
			CurrentPaintDatumNode = (bNode*)CurrentPaintDatum;
			PaintUnlockData = CurrentPaintDatum->UnlockBlurb;
		}
		else
		{
			CurrentPaintDatumNode = 0;
			PaintUnlockData = 0;
		}

        SelectedItemNumber = bList_TraversebList(&_CustomizePaint->ThePaints.data, CurrentPaintDatumNode);
        LastItemNumber = bList_TraversebList(&_CustomizePaint->ThePaints.data, 0);
        SelectedPaintSelectablePart = CustomizePaint_GetSelectedPart(_CustomizePaint);
        CustomizationScreenHelper_SetPartStatus(ScreenHelper, SelectedPaintSelectablePart, PaintUnlockData, SelectedItemNumber, LastItemNumber);
    }
    else
    {
        PaintCostCareerGroup = FEngFindObject(CustomizePaintPackage, 0x8D1559A4);
        FEngSetInvisible(PaintCostCareerGroup);
        //PaintCategoryNameObject = FEngFindObject(CustomizePaintPackage, 0x78008599);
        //FEngSetInvisible(PaintCategoryNameObject);
        PaintHeatLevelCareerGroup = FEngFindObject(CustomizePaintPackage, 0xF2492598);
        FEngSetInvisible(PaintHeatLevelCareerGroup);

		PaintCategoryNameHash = CustomizePaint_CalcNameHash(_CustomizePaint, EDX_Unused);
		FEngSetLanguageHash(CustomizePaintPackage, 0x78008599, PaintCategoryNameHash);
    }

	// refresh paints
	for (int i = 0; i < 80; i++)
	{
		ArraySlot* PaintSlot = (ArraySlot*)ArrayScroller_GetSlotAt(&_CustomizePaint->ThePaints, i);
		int j = i + _CustomizePaint->ThePaints.startDatum; // StartDatumID

		if (PaintSlot)
		{
			CustomizePaintDatum* PaintDatum = (CustomizePaintDatum*)ArrayScroller_GetDatumAt(&_CustomizePaint->ThePaints, j);
			if (PaintDatum)
			{
				PaintPart = PaintDatum->ThePart->ThePart;
				if (PaintPart)
				{
					r = CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("DISPRED"), CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("RED"), 0));
					g = CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("DISPGREEN"), CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("GREEN"), 0));
					b = CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("DISPBLUE"), CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("BLUE"), 0));
				}
				else
				{
					r = 0x80;
					g = 0x80;
					b = 0x80;
				}
				FEngSetColor_obj(PaintSlot->FEngObject, b | ((g | ((r | 0xFFFFFF00) << 8)) << 8));
			}
		}
	}
}

int GetSlotFromMenuID(int MenuID)
{
	int result = CARSLOTID_BASE_PAINT;

	switch (MenuID)
	{
	case MenuID::Customize_Visual_Paint:
		result = CARSLOTID_BASE_PAINT;
		break;
	case MenuID::Customize_Visual_RimPaint:
		result = CARSLOTID_PAINT_RIM;
		break;
	default:
		result = CARSLOTID_VINYL_COLOUR0_0;
		break;
	}

	return result;
}

int GetFirstAvailablePaintIDFromType(int CarSlotID); // forward declaration
DWORD __fastcall CustomizePaint_CalcBrandHash(CustomizePaint* _CustomizePaint, void* EDX_Unused, CarPart* ActivePaint)
{
	DWORD result = 0x2DAAB07;

	int MenuID = _CustomizePaint->Category;
	int PaintScrollerIndex = _CustomizePaint->TheFilter;

	int first = GetFirstAvailablePaintIDFromType(GetSlotFromMenuID(MenuID));

	switch (MenuID)
	{
	case MenuID::Customize_Visual_Paint:
		if (PaintScrollerIndex < 0 || PaintScrollerIndex >= PaintGroups.size())
		{
			if (ActivePaint) result = CarPart_GetAppliedAttributeUParam(ActivePaint, 0xEBB03E66, 0); // BRAND_NAME
			else result = first != -1 ? PaintGroups[first].BrandNameHash : CT_bStringHash("GLOSS");
		}
		else result = PaintGroups[PaintScrollerIndex].BrandNameHash;
		break;

	case MenuID::Customize_Visual_RimPaint:
		if (PaintScrollerIndex < 0 || PaintScrollerIndex >= PaintGroups.size())
		{
			if (ActivePaint) result = CarPart_GetAppliedAttributeUParam(ActivePaint, 0xEBB03E66, 0); // BRAND_NAME
			else result = first != -1 ? PaintGroups[first].BrandNameHash : CT_bStringHash("RIM");
		}
		else result = PaintGroups[PaintScrollerIndex].BrandNameHash;
		break;

	default:
		result = CT_bStringHash("VINYL");
		break;
	}

	return result;
}

DWORD __fastcall CustomizePaint_CalcIndexFromBrandHash(CustomizePaint* _CustomizePaint, void* EDX_Unused, DWORD BrandHash)
{
	DWORD result = 0;

	for (int i = 0; i < PaintGroups.size(); i++)
	{
		if (PaintGroups[i].BrandNameHash == BrandHash)
		{
			result = i;
			break;
		}
	}

	_CustomizePaint->TheFilter = result;
	return result;
}

bool CustomizePaint_MatchesFilter(CarPart* part, unsigned int BrandName, unsigned int CarSlotID)
{
	bool result = 0;

	if (UnifyPaints)
	{
		if (CarSlotID < CARSLOTID_VINYL_COLOUR0_0 || CarSlotID > CARSLOTID_VINYL_COLOUR0_3)
			goto NoVinyl;

		result = true; // Ignore brand name filtering for vinyl colors
	}
	else
	{
	NoVinyl:
		if (!part) return false;
		result = CarPart_GetAppliedAttributeUParam(part, 0xEBB03E66, 0) == BrandName;
	}

	return result;
}

void __fastcall CustomizePaint_BuildSwatchList(CustomizePaint* _CustomizePaint, void* EDX_Unused, unsigned int CarSlotID)
{
	int VinylColorLayer; // eax
	SelectablePart* ShowcasePaintPart; // ecx
	unsigned int BrandHash; // eax MAPDST
	bool IsIndexInvalid; // zf
	SelectablePart* PaintSelectablePart; // eax
	SelectablePart* NextPaintSelectablePart; // eax
	int Unlockhash; // ebp
	CustomizePaintDatum* PaintDatum; // esi
	SelectablePart* SelectablePartFromDatum; // edi
	DWORD* pItemIndex; // eax
	ArraySlot* TheArraySlot; // ebp
	CarPart* PaintPart; // edi MAPDST
	int AttrNameHash; // eax MAPDST
	unsigned __int8 r; // al MAPDST
	unsigned __int8 g; // [esp+34h] [ebp+4h]
	unsigned __int8 b; // al
	DWORD InitialPosition; // eax
	int i; // [esp+Ch] [ebp-24h]
	CarPart* ActivePaint; // [esp+10h] [ebp-20h] MAPDST
	bTList<SelectablePart> PartList; // [esp+1Ch] [ebp-14h] BYREF


	ArrayScroller_ClearData(&_CustomizePaint->ThePaints);
	if (CarSlotID < CARSLOTID_VINYL_COLOUR0_0 || CarSlotID > CARSLOTID_VINYL_COLOUR0_3)
		goto LABEL_11;
	VinylColorLayer = CarSlotID - CARSLOTID_VINYL_COLOUR0_0;
	ShowcasePaintPart = Showcase_FromColor[VinylColorLayer];
	if (!ShowcasePaintPart)
		goto LABEL_11;
	if (SelectedPaintParts[VinylColorLayer])
		goto LABEL_11;
	ActivePaint = ShowcasePaintPart->ThePart;
	if (!ActivePaint)
		LABEL_11:
	ActivePaint = (CarPart*)CarCustomizeManager_GetActivePartFromSlot(gCarCustomizeManager, CarSlotID);
	BrandHash = CustomizePaint_CalcBrandHash(_CustomizePaint, EDX_Unused, ActivePaint);
	IsIndexInvalid = _CustomizePaint->TheFilter == -1;
	if (IsIndexInvalid) CustomizePaint_CalcIndexFromBrandHash(_CustomizePaint, EDX_Unused, BrandHash);

	if (UnifyPaints)
	{
		for (int i = 0; i < 4; i++) CarCustomizeManager_GetCarPartList_Game(gCarCustomizeManager, PaintCarSlotIDsToLookFor[i], &PartList, 0);
	}
	else CarCustomizeManager_GetCarPartList_Game(gCarCustomizeManager, CarSlotID, &PartList, 0);

	for (i = 0; !PartList.IsEmpty(); )
	{
		PaintSelectablePart = PartList.GetHead();
		if (PaintSelectablePart->ThePart
			&& CustomizePaint_MatchesFilter(PaintSelectablePart->ThePart, BrandHash, CarSlotID))
		{
			// Fix car slot ID for unified paints
			PaintSelectablePart->CarSlotID = CarSlotID;

			NextPaintSelectablePart = PartList.GetHead();
			Unlockhash = CarCustomizeManager_GetUnlockHash_CarPart(gCarCustomizeManager, NextPaintSelectablePart->ThePart, _CustomizePaint->Category, NextPaintSelectablePart->ThePart->GroupNumber_UpgradeLevel >> 5);
			PaintDatum = (CustomizePaintDatum*)j_malloc(sizeof(CustomizePaintDatum));
			if (PaintDatum)
			{
				SelectablePartFromDatum = PartList.RemoveHead();
				ArrayDatum_ArrayDatum(PaintDatum, 0xC6AFDD7E, 0);
				*(void**)PaintDatum = (void*)_CustomizePaintDatum_vtable;
				PaintDatum->ThePart = SelectablePartFromDatum;
				PaintDatum->UnlockBlurb = Unlockhash;
			}
			else
			{
				PaintDatum = 0;
			}
			pItemIndex = &SelectedPaints[_CustomizePaint->TheFilter];
			IsIndexInvalid = *pItemIndex == -1;
			if (IsIndexInvalid && ActivePaint == PaintDatum->ThePart->ThePart)
				*pItemIndex = i;
			ArrayScroller_AddDatum(&_CustomizePaint->ThePaints, PaintDatum);
			TheArraySlot = (ArraySlot*)ArrayScroller_GetSlotAt(&_CustomizePaint->ThePaints, i);
			if (TheArraySlot)
			{
				PaintPart = PaintDatum->ThePart->ThePart;
				if (PaintPart)
				{
					r = CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("DISPRED"), CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("RED"), 0));
					g = CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("DISPGREEN"), CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("GREEN"), 0));
					b = CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("DISPBLUE"), CarPart_GetAppliedAttributeIParam(PaintPart, CT_bStringHash("BLUE"), 0));
				}
				else
				{
					r = 0x80;
					g = 0x80;
					b = 0x80;
				}
				FEngSetColor_obj(TheArraySlot->FEngObject, b | ((g | ((r | 0xFFFFFF00) << 8)) << 8));
			}
			++i;
		}
		else                                        // remove from list
		{
			delete PartList.RemoveHead(); // game's virtual deleting destructor
		}
	}
	if (*(int*)_Showcase_FromIndex)
	{
		SelectedPaints[_CustomizePaint->TheFilter] = *(int*)_Showcase_FromIndex - 1;
		ArrayScroller_SetInitialPosition(&_CustomizePaint->ThePaints, *(int*)_Showcase_FromIndex - 1);
		*(int*)_Showcase_FromIndex = 0;
	}
	else
	{
		InitialPosition = (DWORD)&SelectedPaints[_CustomizePaint->TheFilter];
		if (*(DWORD*)InitialPosition == -1)
			*(DWORD*)InitialPosition = 0;
		ArrayScroller_SetInitialPosition(
			&_CustomizePaint->ThePaints,
			SelectedPaints[_CustomizePaint->TheFilter]);
	}
	((void(__thiscall**)(CustomizePaint*))_CustomizePaint->vtable)[3](_CustomizePaint);// +12 RefreshHeader
	PartList.DeleteAllElements(); // was bTList_SelectablePart_dtor (0x7B3F00), same behaviour
}

int GetPaintIDFromType(DWORD PaintTypeHash)
{
	for (int i = 0; i < PaintGroups.size(); i++)
	{
		if (PaintTypeHash == PaintGroups[i].BrandNameHash) return i;
	}

	return 0;
}

DWORD GetPaintBrandNameHashFromType(DWORD PaintTypeHash)
{
	for (int i = 0; i < PaintGroups.size(); i++)
	{
		if (PaintTypeHash == PaintGroups[i].BrandNameHash) return PaintGroups[i].StringHash;
	}

	return 0;
}

int GetNumAvailablePaintIDFromType(int MinID, int CarSlotID)
{
	int result = 0;

	for (int i = MinID; i < PaintGroups.size(); i++)
	{
		if (UnifyPaints)
		{
			result++;
		}
		else switch (CarSlotID)
		{
		case CARSLOTID_BASE_PAINT:
			if (PaintGroups[i].AvailableForBody) result++;
			break;
		case CARSLOTID_PAINT_RIM:
		case CARSLOTID_VINYL_COLOUR0_3:
			if (PaintGroups[i].AvailableForRims) result++;
			break;
		case CARSLOTID_VINYL_COLOUR0_0:
		case CARSLOTID_VINYL_COLOUR0_1:
		case CARSLOTID_VINYL_COLOUR0_2:
			if (PaintGroups[i].AvailableForVinyl) result++;
			break;
		}
	}

	return result;
}

int GetFirstAvailablePaintIDFromType(int CarSlotID)
{
	int result = -1;

	for (int i = 0; i < PaintGroups.size(); i++)
	{
		switch (CarSlotID)
		{
		case CARSLOTID_BASE_PAINT:
			if (PaintGroups[i].AvailableForBody) return i;
			break;
		case CARSLOTID_PAINT_RIM:
			if (PaintGroups[i].AvailableForRims) return i;
			break;
		default:
			if (PaintGroups[i].AvailableForVinyl) return i;
			break;
		}
	}

	return result;
}

int GetNextAvailablePaintIDFromType(int CurrID, int MinID, int CarSlotID, int Direction)
{
	int num = 0;
	int* AvailableGroups = (int*)j_malloc(sizeof(int) * PaintGroups.size());

	// Get all available paint groups for the current car slot
	for (int i = MinID; i < PaintGroups.size(); i++)
	{
		if (UnifyPaints)
		{
			AvailableGroups[num++] = i;
		}
		else switch (CarSlotID)
		{
		case CARSLOTID_BASE_PAINT:
			if (PaintGroups[i].AvailableForBody) AvailableGroups[num++] = i;
			break;
		case CARSLOTID_PAINT_RIM:
			if (PaintGroups[i].AvailableForRims) AvailableGroups[num++] = i;
			break;
		case CARSLOTID_VINYL_COLOUR0_0:
		case CARSLOTID_VINYL_COLOUR0_1:
		case CARSLOTID_VINYL_COLOUR0_2:
		case CARSLOTID_VINYL_COLOUR0_3:
			if (PaintGroups[i].AvailableForVinyl) AvailableGroups[num++] = i;
			break;
		}
	}

	// Locate the current paint group ID in the available groups
	int loc = 0;

	for (int i = 0; i < num; i++)
	{
		if (AvailableGroups[i] == CurrID)
		{
			// If found, set the current ID to the index in the available groups
			loc = i;
			break;
		}
	}

	// Move to the next paint group in the specified direction
	loc += Direction;
	if (loc < 0) loc = num - 1;
	if (loc >= num) loc = 0;

	loc = AvailableGroups[loc];

	j_free(AvailableGroups);

	return loc;
}

void __fastcall CustomizePaint_ScrollFilters(CustomizePaint* _CustomizePaint, void* EDX_Unused, int direction)
{
	int Min = 0; // ebx
	int Max = 0; // ebx
	SelectablePart* CurrentPaintSelectablePart; // edi
	SelectablePart* NewSelectablePart; // edi
	SelectablePart* SelectedPart; // eax MAPDST
	int PaintScrollerIndex; // edi
	CustomizePaintDatum* CurrentPaintDatum; // eax
	bNode* CurrentPaintDatumNode; // eax
	DWORD PaintLocation; // eax
	unsigned int CarSlotID; // [esp-4h] [ebp-20h]

	// Get CarType Info
	FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
	int CarTypeID = FECarRecord_GetType(TheFECarRecord);

	// Get CarSlotID
	switch (_CustomizePaint->Category)
	{
		case MenuID::Customize_Visual_Paint:
				CarSlotID = CARSLOTID_BASE_PAINT;
				break;
		case MenuID::Customize_Visual_RimPaint:
				CarSlotID = CARSLOTID_PAINT_RIM;
				break;
	}

	if (_CustomizePaint->Category == MenuID::Customize_Visual_Paint || _CustomizePaint->Category == MenuID::Customize_Visual_RimPaint) // Body & Rim Paint
	{
		Min = (UnifyPaints || CarConfigs[CarTypeID].Visual.PaintCustom) ? 0 : 1;
		Max = PaintGroups.size() - 1;

		PaintScrollerIndex = _CustomizePaint->TheFilter;

		if (GetNumAvailablePaintIDFromType(Min, CarSlotID) > 1)
		{
			PaintScrollerIndex = GetNextAvailablePaintIDFromType(PaintScrollerIndex, Min, CarSlotID, direction);
		}
	}
	else
	{
		//if (_CustomizePaint[82] == MenuID::Customize_Visual_RimPaint) return; // Rim Paint (has only one category)

		// Vinyl Paint
		Min = 0;
		Max = _CustomizePaint->NumRemapColors - 1;
		if (_CustomizePaint->NumRemapColors != 1)
		{
			CurrentPaintSelectablePart = SelectedPaintParts[_CustomizePaint->TheFilter];
			if (CustomizePaint_GetSelectedPart(_CustomizePaint) != CurrentPaintSelectablePart)
			{
				if (CurrentPaintSelectablePart)
					delete CurrentPaintSelectablePart; // game's virtual deleting destructor
				NewSelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
				if (NewSelectablePart)
				{
					SelectedPart = CustomizePaint_GetSelectedPart(_CustomizePaint);
					SelectablePart_copy(NewSelectablePart, SelectedPart);
				}
				else
				{
					NewSelectablePart = 0;
				}
				SelectedPaintParts[_CustomizePaint->TheFilter] = NewSelectablePart;
			}

			PaintScrollerIndex = _CustomizePaint->TheFilter;

			if (direction == -1)
			{
				if (--PaintScrollerIndex < Min) PaintScrollerIndex = Max;
			}
			else if (direction == 1)
			{
				if (++PaintScrollerIndex > Max) PaintScrollerIndex = Min;
			}
		}
	}

	if (PaintScrollerIndex != _CustomizePaint->TheFilter)
	{
		CurrentPaintDatum = (CustomizePaintDatum*)_CustomizePaint->ThePaints.currentDatum;
		if (CurrentPaintDatum)
			CurrentPaintDatumNode = (bNode*)CurrentPaintDatum;
		else
			CurrentPaintDatumNode = 0;
		SelectedPaints[_CustomizePaint->TheFilter] = bList_TraversebList(&_CustomizePaint->ThePaints.data, CurrentPaintDatumNode) - 1;
		PaintLocation = _CustomizePaint->Category - MenuID::Customize_Visual_Paint;
		_CustomizePaint->TheFilter = PaintScrollerIndex;
		if (!PaintLocation || PaintLocation == 2) // Body or Rim Paint
		{
			//CarSlotID = *(DWORD*)((*(int(__thiscall**)(DWORD*))(*_CustomizePaint + 20))(_CustomizePaint) + 16); // GetSelectedPart
			CustomizePaint_BuildSwatchList(_CustomizePaint, EDX_Unused, PaintLocation + CARSLOTID_BASE_PAINT);
		}
		else                                        // Vinyl paint
		{
			CustomizePaint_BuildSwatchList(_CustomizePaint, EDX_Unused, PaintScrollerIndex + 79);
		}
		((void(__thiscall**)(CustomizePaint*))_CustomizePaint->vtable)[3](_CustomizePaint); // +12 RefreshHeader
	}
}

void __fastcall CustomizePaint_AddVinylAndColorsToCart(CustomizePaint* _CustomizePaint, void* EDX_Unused)
{
	int CurrLayer = 0; // edi
	SelectablePart** VinylSelectablePartRef; // esi

	CarCustomizeManager_AddToCart(gCarCustomizeManager, gCarCustomizeManager->TheTempColoredPart);

	VinylSelectablePartRef = SelectedPaintParts;
	do
	{
		if (CurrLayer < _CustomizePaint->NumRemapColors && *VinylSelectablePartRef)
			CarCustomizeManager_AddToCart(gCarCustomizeManager, *VinylSelectablePartRef);
		if (*VinylSelectablePartRef)
			delete *VinylSelectablePartRef; // game's virtual deleting destructor
		*VinylSelectablePartRef = 0;
		Showcase_FromColor[CurrLayer++] = 0;
		++VinylSelectablePartRef;
	} while (CurrLayer < 4);
}

void __fastcall CustomizePaint_NotificationMessage(CustomizePaint* _CustomizePaint, void* EDX_Unused, DWORD MessageHash, FEObject* FEObject, DWORD param1, DWORD param2)
{
	SelectablePart* CurrentPaintSelectablePart; // ecx
	SelectablePart* NewSelectablePart; // edi
	SelectablePart* SelectedPart; // eax MAPDST
	int CurrVinylLayer; // edi
	SelectablePart** i; // ebx
	CarPart* ActivePart; // eax
	SelectablePart* PartInCart; // eax MAPDST
	SelectablePart** ShowcaseFromColorRef; // edi
	CustomizePaintDatum* CurrentPaintDatum; // eax
	bNode* CurrentPaintDatumNode; // eax
	SelectablePart** SelectedPartRef; // esi MAPDST
	int num; // edi

	int MenuID = _CustomizePaint->Category; // eax MAPDST

	if (MessageHash != 0x9120409E && MessageHash != 0xB5971BF1) // !PAD_LEFT && !PAD_RIGHT
	{
		CustomizationScreen_NotificationMessage(_CustomizePaint, MessageHash, FEObject, param1, param2);
	}

	((void(__thiscall**)(ArrayScroller*, DWORD, struct FEObject*, DWORD, DWORD))_CustomizePaint->ThePaints.vtable)[1](&_CustomizePaint->ThePaints, MessageHash, FEObject, param1, param2); // +4 ArrayScroller::NotificationMessage

	switch (MessageHash)
	{
	case 0x5A928018: // Unk (Remove from cart??)
		PartInCart = ((SelectablePart * (__thiscall**)(CustomizePaint*))_CustomizePaint->vtable)[6](_CustomizePaint); // +24 CustomizationScreen::FindInCartPart
		if (PartInCart && !CarCustomizeManager_IsPartInCart(gCarCustomizeManager, PartInCart))
		{
			PartInCart->PartState = (eCustomizePartState)(PartInCart->PartState & 0xFu);
		}
		((void(__thiscall**)(CustomizePaint*))_CustomizePaint->vtable)[3](_CustomizePaint); // +12 RefreshHeader
		break;

	case 0x406415E3: // PAD_ACCEPT
		if (bList_TraversebList(&_CustomizePaint->ThePaints.data, 0) <= 0) return;
		if (MenuID == MenuID::Customize_Visual_Paint || MenuID == MenuID::Customize_Visual_RimPaint)
			CustomizationScreen_NotificationMessage(_CustomizePaint, MessageHash, FEObject, param1, param2);
		else // Vinyl paint
		{
			CurrentPaintSelectablePart = SelectedPaintParts[_CustomizePaint->TheFilter];
			if (CurrentPaintSelectablePart)
				delete CurrentPaintSelectablePart; // game's virtual deleting destructor
			NewSelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
			if (NewSelectablePart)
			{
				SelectedPart = CustomizePaint_GetSelectedPart(_CustomizePaint);
				SelectablePart_copy(NewSelectablePart, SelectedPart);
			}
			else
			{
				NewSelectablePart = 0;
			}
			SelectedPaintParts[_CustomizePaint->TheFilter] = NewSelectablePart;
			if ((CarPart*)CarCustomizeManager_GetActivePartFromSlot(gCarCustomizeManager, CARSLOTID_VINYL_LAYER0) == gCarCustomizeManager->TheTempColoredPart->ThePart)
			{
				CurrVinylLayer = 0;
				if (_CustomizePaint->NumRemapColors <= 0)
					return;
				for (i = SelectedPaintParts; ; ++i)
				{
					ActivePart = CarCustomizeManager_GetActivePartFromSlot(gCarCustomizeManager, CurrVinylLayer + CARSLOTID_VINYL_COLOUR0_0);
					if (*i)
					{
						if (ActivePart != (*i)->ThePart)
							break;
					}
					if ((DWORD)++CurrVinylLayer >= (DWORD)_CustomizePaint->NumRemapColors)
						return;
				}
			}
			CustomizePaint_AddVinylAndColorsToCart(_CustomizePaint, EDX_Unused);
			cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizePartsPkg, MenuID | (_CustomizePaint->FromCategory << 16), 0, 0);
		}
		break;

	case 0x5073EF13: // PAD_LTRIGGER
		CustomizePaint_ScrollFilters(_CustomizePaint, EDX_Unused, -1);
		break;

	case 0xD9FEEC59: // PAD_RTRIGGER
		CustomizePaint_ScrollFilters(_CustomizePaint, EDX_Unused, 1);
		break;

	case 0x911C0A4B: // PAD_DOWN
	case 0x72619778: // PAD_UP
	case 0x9120409E: // PAD_LEFT
	case 0xB5971BF1: // PAD_RIGHT
		((void(__thiscall**)(CustomizePaint*))_CustomizePaint->vtable)[3](_CustomizePaint); // +12 RefreshHeader
		break;

	case 0xC519BFBF: // PAD_BUTTON0
		*(int*)_Showcase_FromFilter = _CustomizePaint->TheFilter;
		CurrentPaintDatum = (CustomizePaintDatum*)_CustomizePaint->ThePaints.currentDatum;
		if (CurrentPaintDatum)
			CurrentPaintDatumNode = (bNode*)CurrentPaintDatum;
		else
			CurrentPaintDatumNode = 0;
		*(int*)_Showcase_FromIndex = bList_TraversebList(&_CustomizePaint->ThePaints.data, CurrentPaintDatumNode);
		for (int i = 0; i < MaximumPaintBrandCount; i++) Showcase_FromColor[i] = SelectedPaintParts[i];
		break;

	case 0xCF91AACD:
		SelectedPartRef = SelectedPaintParts;

		for (int i = 0; i < 4; i++)
		{
			if (*SelectedPartRef) delete *SelectedPartRef; // game's virtual deleting destructor
			*SelectedPartRef = 0;
			++SelectedPartRef;
		}
		break;

	case 0x911AB364: // PAD_BACK
		if (MenuID == MenuID::Customize_Visual_Paint || MenuID == MenuID::Customize_Visual_RimPaint) // Body or rim paint
		{
			cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizeSubPkg, _CustomizePaint->FromCategory | (MenuID << 16), 0, 0);
		}
		else // Vinyl
		{
			ShowcaseFromColorRef = Showcase_FromColor;
			SelectedPartRef = SelectedPaintParts;

			for (int i = 0; i < 4; i++)
			{
				if (*SelectedPartRef) delete *SelectedPartRef; // game's virtual deleting destructor
				*SelectedPartRef = 0;
				*ShowcaseFromColorRef++ = 0;
				++SelectedPartRef;
			}

			CarCustomizeManager_ResetPreview(gCarCustomizeManager);
			cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizePartsPkg, MenuID | (_CustomizePaint->FromCategory << 16), 0, 0);
		}
		break;
	}
}

void __fastcall CustomizePaint_SetupVinylColor(CustomizePaint* _CustomizePaint, void* EDX_Unused)
{
	int CarSlotID; // eax MAPDST
	signed int NumRemapColors; // eax
	FEObject* ArrowL; // eax
	FEObject* ArrowR; // eax
	SelectablePart** ShowcaseFromColorRef; // ecx
	SelectablePart** SelectedPartRef; // ebp
	ShoppingCartItem* PartInCart; // eax
	CarPart* InstalledPart; // esi
	FECustomizationRecord* CustomizationRecord; // esi
	int CarTypeID; // eax
	SelectablePart* TheSelectablePart; // eax
	char UpgradeLevel; // cl
	bool v15; // zf
	int num; // [esp+14h] [ebp-30h]
	DWORD ASelectablePart[11]; // [esp+18h] [ebp-2Ch] BYREF
	SelectablePart* TempSelectablePart = (SelectablePart*)ASelectablePart; // raw storage, no C++ ctor/dtor

	CarSlotID = CARSLOTID_VINYL_COLOUR0_0;

	cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
	FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;

	if (*(int*)_Showcase_FromFilter != -1)
	{
		CarSlotID = CARSLOTID_VINYL_COLOUR0_0 + *(int*)_Showcase_FromFilter;

		*(int*)_Showcase_FromFilter = -1;
	}

	CustomizePaint_BuildSwatchList(_CustomizePaint, EDX_Unused, CarSlotID);
	NumRemapColors = CarPart_GetAppliedAttributeUParam(gCarCustomizeManager->TheTempColoredPart->ThePart, 0x6212682B, 0); // NUMREMAPCOLOURS
	_CustomizePaint->NumRemapColors = NumRemapColors;
	if (NumRemapColors > 1)
	{
		cFEng_QueuePackageMessage(*(DWORD**)cFEng_mInstance, 0x1A7240F3, _CustomizePaint->PackageFilename, 0);
	}
	else
	{
		ArrowL = FEngFindObject(_CustomizePaint->PackageFilename, 0x2C3CC2D3);
		FEngSetInvisible(ArrowL);
		ArrowR = FEngFindObject(_CustomizePaint->PackageFilename, 0x53639A10);
		FEngSetInvisible(ArrowR);
	}
	ShowcaseFromColorRef = Showcase_FromColor;
	CarSlotID = CARSLOTID_VINYL_COLOUR0_0;
	SelectedPartRef = SelectedPaintParts;
	num = 4;
	do
	{
		if (*ShowcaseFromColorRef)
		{
			*SelectedPartRef = *ShowcaseFromColorRef;
			*ShowcaseFromColorRef = 0;
		}
		else
		{
			*(void**)TempSelectablePart = (void*)SelectablePart_vtable;
			TempSelectablePart->ThePart = 0;
			TempSelectablePart->CarSlotID = CarSlotID;
			TempSelectablePart->UpgradeLevel = 0;
			TempSelectablePart->PhysicsType = PUT_MAX;
			TempSelectablePart->PerformancePkg = 0;
			TempSelectablePart->PartState = CPS_AVAILABLE;
			TempSelectablePart->Price = 0;
			TempSelectablePart->JunkmanPart = 0;
			PartInCart = (ShoppingCartItem*)CarCustomizeManager_IsPartTypeInCart(gCarCustomizeManager, TempSelectablePart);

			if (PartInCart)
			{
				InstalledPart = PartInCart->ToBuy->ThePart;
			}
			else
			{
				CustomizationRecord = FEPlayerCarDB_GetCustomizationRecordByHandle(FEDatabase->CurrentUserProfiles[0]->GetPlayersCarStable(), TheFECarRecord->Customization);
				CarTypeID = FECarRecord_GetType(TheFECarRecord);
				InstalledPart = (CarPart*)FECustomizationRecord_GetInstalledPart(CustomizationRecord, CarTypeID, CarSlotID);
			}
			if (InstalledPart)
			{
				TheSelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
				if (TheSelectablePart)
				{
					UpgradeLevel = InstalledPart->GroupNumber_UpgradeLevel >> 5;
					*(void**)TheSelectablePart = (void*)SelectablePart_vtable;
					TheSelectablePart->ThePart = InstalledPart;
					TheSelectablePart->CarSlotID = CarSlotID;
					TheSelectablePart->UpgradeLevel = UpgradeLevel;
					TheSelectablePart->PhysicsType = PUT_MAX;
					TheSelectablePart->PerformancePkg = 0;
					TheSelectablePart->PartState = CPS_AVAILABLE;
					TheSelectablePart->Price = 0;
					TheSelectablePart->JunkmanPart = 0;
					*SelectedPartRef = TheSelectablePart;
				}
				else
				{
					*SelectedPartRef = 0;
				}
			}
			else
			{
				*SelectedPartRef = 0;
			}
		}
		++ShowcaseFromColorRef;
		++CarSlotID;
		++SelectedPartRef;
		v15 = num == 1;
		--num;
	}

	while (!v15);
}



void __fastcall CustomizePaint_Setup(CustomizePaint* _CustomizePaint, void* EDX_Unused)
{
	FEImage* L1Btn; // eax
	FEImage* R1Btn; // eax
	ArraySlot* NewArraySlot; // ebp
	ArraySlot* PaintSlot; // eax
	const char* FEPackageName = _CustomizePaint->PackageFilename;
	DWORD ColorObjHash; // eax
	FEImage* ColorObj; // eax
	DWORD MenuID = _CustomizePaint->Category;
	FEObject* ArrowL; // eax
	FEObject* ArrowR; // eax

	// Get CarType Info
	FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
	int CarTypeID = FECarRecord_GetType(TheFECarRecord);

	L1Btn = FEngFindImage(FEPackageName, 0x91C4A50u);
	FEngSetButtonTexture(L1Btn, 0x5BC);
	R1Btn = FEngFindImage(FEPackageName, 0x2D145BE3u);
	FEngSetButtonTexture(R1Btn, 0x682);

	for (int i = 1; i <= 80; ++i)
	{
		NewArraySlot = (ArraySlot*)j_malloc(sizeof(ArraySlot));
		PaintSlot = 0;
		if (NewArraySlot)
		{
			ColorObjHash = FEngHashString("COLOR_%d", i);
			ColorObj = FEngFindImage(FEPackageName, ColorObjHash);
			PaintSlot = (ArraySlot*)ArraySlot_ArraySlot(NewArraySlot, ColorObj);
		}
		ArrayScroller_AddSlot(&_CustomizePaint->ThePaints, PaintSlot);
	}

	/*
	_CustomizePaint[112] = -1;
	_CustomizePaint[113] = -1;
	_CustomizePaint[114] = -1;*/

	for (int i = 0; i < MaximumPaintBrandCount; i++)
	{
		SelectedPaints[i] = -1;
		SelectedPaintParts[i] = 0;
	}

	if (*(int*)_Showcase_FromFilter != -1)
		_CustomizePaint->TheFilter = *(int*)_Showcase_FromFilter;

	if (MenuID > MenuID::Customize_Visual_RimPaint) // Vinyls
	{
		if (MenuID >= MenuID::Customize_Vinyls_First && MenuID <= MenuID::Customize_Vinyls_Last)
		{
			_CustomizePaint->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.VisualVinylsColor;         // CO_VINYL_COLOR
			CustomizePaint_SetupVinylColor(_CustomizePaint, EDX_Unused);
		}
	}
	else if (MenuID == MenuID::Customize_Visual_RimPaint) // Rim Paint
	{
		cFEng_QueuePackageMessage(*(DWORD**)cFEng_mInstance, 0x1A7240F3, FEPackageName, 0);
		_CustomizePaint->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.VisualRimPaint;           // CO_RIM_PAINT
		/*ArrowL = FEngFindObject(FEPackageName, 0x2C3CC2D3);
		FEngSetInvisible(ArrowL);
		ArrowR = FEngFindObject(FEPackageName, 0x53639A10);
		FEngSetInvisible(ArrowR);*/
		CustomizePaint_BuildSwatchList(_CustomizePaint, EDX_Unused, CARSLOTID_PAINT_RIM);
	}
	else if (MenuID == MenuID::Customize_Visual_Paint) // Body Paint
	{
		cFEng_QueuePackageMessage(*(DWORD**)cFEng_mInstance, 0x1A7240F3, FEPackageName, 0);
		_CustomizePaint->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.VisualPaint;            // CO_PAINT
		CustomizePaint_BuildSwatchList(_CustomizePaint, EDX_Unused, CARSLOTID_BASE_PAINT);
	}
	*(int*)_Showcase_FromFilter = -1;
	_CustomizePaint->Options.bInitialized = 1;
	((int(__thiscall**)(CustomizePaint*))_CustomizePaint->vtable)[3](_CustomizePaint); // +12 RefreshHeader
}
