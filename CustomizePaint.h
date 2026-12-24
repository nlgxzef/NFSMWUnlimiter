#include "stdio.h"
#include "InGameFunctions.h"


// CustomizationScreen::GetSelectedPart (vtable +0x14)
__forceinline SelectablePart* CustomizePaint_GetSelectedPart(CustomizePaint* _CustomizePaint)
{
	return ((SelectablePart * (__thiscall**)(CustomizePaint*))_CustomizePaint->vtable)[5](_CustomizePaint);
}

#define RIM_PAINT_PC_LOC_GRAY 0xFF808080 // ARGB

// Rims that can be painted: customized ones (not the stock rim), or any when the car has TireInnerMask. A missing rear rim is the front one.
bool CustomizePaint_IsFrontRimPaintable()
{
	int CarTypeID = FECarRecord_GetType(*(FECarRecord**)_FECarRecord);
	return CarConfigs[CarTypeID].Textures.TireInnerMask || !CarCustomizeManager_IsFrontRimStock(gCarCustomizeManager, 0);
}

bool CustomizePaint_IsRearRimPaintable()
{
	int CarTypeID = FECarRecord_GetType(*(FECarRecord**)_FECarRecord);
	if (!CarCustomizeManager_IsRearRimInstalled(gCarCustomizeManager, 0)) return CustomizePaint_IsFrontRimPaintable();
	return CarConfigs[CarTypeID].Textures.TireInnerMask || !CarCustomizeManager_IsRearRimStock(gCarCustomizeManager, 0);
}

// Whether a RimsToCustomize choice (1 front, -1 rear, 0 all) only paints rims that can be painted
bool CustomizePaint_CanCustomizeRims(int Rims)
{
	switch (Rims)
	{
	case 1: return CustomizePaint_IsFrontRimPaintable();
	case -1: return CustomizePaint_IsRearRimPaintable();
	default: return CustomizePaint_IsFrontRimPaintable() && CustomizePaint_IsRearRimPaintable();
	}
}

// All when both rims can be painted, else the one that can
int CustomizePaint_GetFirstRimsToCustomize()
{
	if (CustomizePaint_CanCustomizeRims(0)) return 0;
	if (CustomizePaint_CanCustomizeRims(1)) return 1;
	if (CustomizePaint_CanCustomizeRims(-1)) return -1;
	return 0;
}

// The next choice in the All > Front > Rear cycle that can be painted (the current one when it's the only one)
int CustomizePaint_GetNextRimsToCustomize(int Rims)
{
	for (int i = 0; i < 3; i++)
	{
		Rims = Rims == 0 ? 1 : (Rims == 1 ? -1 : 0);
		if (CustomizePaint_CanCustomizeRims(Rims)) return Rims;
	}
	return Rims;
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

	// Hide the "PC LOC" text object unless it's rim paint
	FEObject* TitleObj = FEngFindObject(CustomizePaintPackage, CT_bStringHash("PC LOC"));
	if (TitleObj) FEngSetInvisible(TitleObj);
	FEString* LocText = FEngFindString(CustomizePaintPackage, CT_bStringHash("LOC_TEXT"));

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
			// CarCustomizeManager_PreviewPart(gCarCustomizeManager, UnifyPaints ? CARSLOTID_PAINT_RIM : SelectedPaintSelectablePart->CarSlotID, PaintPart);

			// The swatch's own slot is PAINT_RIM or the rear one (CustomizePaint_BindRimPaintSwatch)
			if (!SeparateRims) CarCustomizeManager_PreviewPart(gCarCustomizeManager, CARSLOTID_PAINT_RIM, PaintPart);
			else switch (RimsToCustomize)
			{
			case -1: // Rear
				CarCustomizeManager_PreviewPart(gCarCustomizeManager, CARSLOTID_UL_PAINT_RIM_REAR, PaintPart);
				break;
			case 0: // All
			default:
				CarCustomizeManager_PreviewPart(gCarCustomizeManager, CARSLOTID_PAINT_RIM, PaintPart);
				CarCustomizeManager_PreviewPart(gCarCustomizeManager, CARSLOTID_UL_PAINT_RIM_REAR, PaintPart);
				break;
			case 1: // Front
				CarCustomizeManager_PreviewPart(gCarCustomizeManager, CARSLOTID_PAINT_RIM, PaintPart); // An empty rear slot follows the front, as in the game
				break;
			}

			if (TitleObj) FEngSetVisible(TitleObj);
			switch (RimsToCustomize)
			{
			case -1:
				if (LocText) FEngSetLanguageHash_obj(LocText, CT_bStringHash("CUSTOMIZE_REAR_WHEEL"));
				break;
			case 0:
			default:
				if (LocText) FEngSetLanguageHash_obj(LocText, CT_bStringHash("CUSTOMIZE_ALL_WHEELS"));
				break;
			case 1:
				if (LocText) FEngSetLanguageHash_obj(LocText, CT_bStringHash("CUSTOMIZE_FRONT_WHEEL"));
				break;
			}
			// Grayed out when only the front or the rear rim can be painted: the button has nothing to switch to
			if (SeparateRims && !CustomizePaint_CanCustomizeRims(0))
			{
				if (TitleObj) FEngSetColor_obj(TitleObj, RIM_PAINT_PC_LOC_GRAY);
				if (LocText) FEngSetColor_obj((FEObject*)LocText, RIM_PAINT_PC_LOC_GRAY);
			}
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
bool IsPaintGroupAvailable(int GroupID, int CarSlotID, bool UseUnifyPaints); // forward declaration
bool CustomizePaint_IsPaintGroupShown(CustomizePaint* _CustomizePaint, int GroupID); // forward declaration

// Rim Paint without a rim paint opens on the first group meant for rims (AvailableForRims, also with UnifyPaints) that's shown, then any shown one, Stock last
int CustomizePaint_GetFirstRimPaintGroup(CustomizePaint* _CustomizePaint)
{
	for (int i = 0; i < PaintGroups.size(); i++)
		if (i != RimPaintStockGroupID && IsPaintGroupAvailable(i, CARSLOTID_PAINT_RIM, false) && CustomizePaint_IsPaintGroupShown(_CustomizePaint, i)) return i;
	for (int i = 0; i < PaintGroups.size(); i++)
		if (i != RimPaintStockGroupID && CustomizePaint_IsPaintGroupShown(_CustomizePaint, i)) return i;
	return RimPaintStockGroupID;
}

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
			else if (CustomizePaint_GetFirstRimPaintGroup(_CustomizePaint) != -1) result = PaintGroups[CustomizePaint_GetFirstRimPaintGroup(_CustomizePaint)].BrandNameHash; // No rim paint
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

// Whether a paint group is one CustomizePaint_ScrollFilters can reach: available for the slot, and Custom (0) only when the car enables it
bool CustomizePaint_IsPaintGroupShown(CustomizePaint* _CustomizePaint, int GroupID)
{
	int CarSlotID = GetSlotFromMenuID(_CustomizePaint->Category);
	if (GroupID == 0 && !CarConfigs[FECarRecord_GetType(*(FECarRecord**)_FECarRecord)].Visual.PaintCustom) return false;
	return IsPaintGroupAvailable(GroupID, CarSlotID, true);
}

DWORD __fastcall CustomizePaint_CalcIndexFromBrandHash(CustomizePaint* _CustomizePaint, void* EDX_Unused, DWORD BrandHash)
{
	DWORD result = 0;
	int MenuID = _CustomizePaint->Category;
	bool IsBodyOrRimPaint = MenuID == MenuID::Customize_Visual_Paint || MenuID == MenuID::Customize_Visual_RimPaint;

	for (int i = 0; i < PaintGroups.size(); i++)
	{
		if (PaintGroups[i].BrandNameHash == BrandHash && (!IsBodyOrRimPaint || CustomizePaint_IsPaintGroupShown(_CustomizePaint, i)))
		{
			result = i;
			break;
		}
	}

	// A paint from a group that isn't shown (e.g. Custom on a car without PaintCustom, or a brand without a group) opens the first group that is.
	// For rim paint the Stock group comes last, as it only means "no paint".
	if (IsBodyOrRimPaint && (PaintGroups.empty() || !CustomizePaint_IsPaintGroupShown(_CustomizePaint, result) || PaintGroups[result].BrandNameHash != BrandHash))
	{
		int fallback = -1;
		for (int i = 0; i < PaintGroups.size() && fallback == -1; i++)
			if (i != RimPaintStockGroupID && CustomizePaint_IsPaintGroupShown(_CustomizePaint, i)) fallback = i;
		if (fallback == -1 && RimPaintStockGroupID != -1 && CustomizePaint_IsPaintGroupShown(_CustomizePaint, RimPaintStockGroupID)) fallback = RimPaintStockGroupID;
		if (fallback != -1) result = fallback;
	}

	_CustomizePaint->TheFilter = result;
	return result;
}

int GetPaintIDFromType(DWORD PaintTypeHash); // forward declaration

bool CustomizePaint_MatchesFilter(CarPart* part, unsigned int BrandName, unsigned int CarSlotID)
{
	bool result = 0;

	if (UnifyPaints)
	{
		if (CarSlotID < CARSLOTID_VINYL_COLOUR0_0 || CarSlotID > CARSLOTID_VINYL_COLOUR0_3)
			goto NoVinyl;

		// Vinyl colours have no groups, so every paint is listed. Custom paints (no group of their own, group 0) only when the car enables them,
		// as CustomizePaint_IsPaintGroupShown does for body and rim paint.
		if (!part) return false;
		result = CarConfigs[FECarRecord_GetType(*(FECarRecord**)_FECarRecord)].Visual.PaintCustom
			|| GetPaintIDFromType(CarPart_GetAppliedAttributeUParam(part, 0xEBB03E66, 0)) != 0; // BRAND_NAME
	}
	else
	{
	NoVinyl:
		if (!part) return false;
		result = CarPart_GetAppliedAttributeUParam(part, 0xEBB03E66, 0) == BrandName;
	}

	return result;
}

// Separate rim paints (SeparateRims)
// The rim paint swatches come from the PAINT_RIM list. They stand for the rims being painted, like the game's own swatches do for their slot:
// Front: PAINT_RIM, Rear: CARSLOTID_UL_PAINT_RIM_REAR, All: both (the swatches keep PAINT_RIM and the rear is added next to it).
// As in the game, an empty slot has no paint. The rear rims use the front paint while the rear slot is empty (CompositeRim, CarRenderInfo_GetRearRimLightMaterial).
bool CustomizePaint_IsSeparateRimPaint(CustomizePaint* _CustomizePaint)
{
	return SeparateRims && _CustomizePaint->Category == MenuID::Customize_Visual_RimPaint;
}

// Front (1), Rear (-1) or All (0). Without SeparateRims, rim paint is front only like in the game.
int CustomizePaint_GetRimsToCustomize()
{
	return SeparateRims ? RimsToCustomize : 1;
}

int CustomizePaint_GetRimPaintSlot()
{
	return CustomizePaint_GetRimsToCustomize() == -1 ? CARSLOTID_UL_PAINT_RIM_REAR : CARSLOTID_PAINT_RIM;
}

// Whether a slot shows the paint without a cart item for it.
// All: an empty rear slot is fine as it is, the rear rims follow the front ones then.
bool CustomizePaint_IsRimPaintInstalled(int CarSlotID, CarPart* part)
{
	CarPart* installed = CarCustomizeManager_GetInstalledCarPart(gCarCustomizeManager, CarSlotID);
	if (CarSlotID == CARSLOTID_UL_PAINT_RIM_REAR && CustomizePaint_GetRimsToCustomize() == 0 && !installed) return true;
	return installed == part;
}

// The cart state bits of a rim paint swatch, as CarCustomizeManager::GetCarPartList sets them for one slot:
// 0x10 when the rims being painted all have it installed, 0x20 when they all get it (in the cart, or installed with nothing else in the cart)
// part is null for the Stock swatch (an empty slot).
int CustomizePaint_GetRimPaintCartState(CarPart* part)
{
	int rims = CustomizePaint_GetRimsToCustomize();
	int slots[2];
	int num_slots = 0;
	if (rims >= 0) slots[num_slots++] = CARSLOTID_PAINT_RIM;
	if (rims <= 0) slots[num_slots++] = CARSLOTID_UL_PAINT_RIM_REAR;

	bool installed = true;
	bool bought = true;
	for (int i = 0; i < num_slots; i++)
	{
		bool slot_installed = CustomizePaint_IsRimPaintInstalled(slots[i], part);
		ShoppingCartItem* item = CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, slots[i]);
		installed &= slot_installed;
		bought &= item ? (item->ToBuy && item->ToBuy->ThePart == part) : slot_installed;
	}

	return installed ? 0x10 : (bought ? 0x20 : 0);
}

void CustomizePaint_BindRimPaintSwatch(SelectablePart* part)
{
	if (!part) return;

	part->CarSlotID = CustomizePaint_GetRimPaintSlot();
	part->PartState = (eCustomizePartState)((part->PartState & 0xF) | CustomizePaint_GetRimPaintCartState(part->ThePart));
	part->Price = CarCustomizeManager_GetPartPrice(gCarCustomizeManager, 0, part);
}

// After the cart changes: the game only updates the swatch it bought, and only for its own slot
void CustomizePaint_BindRimPaintSwatches(CustomizePaint* _CustomizePaint)
{
	bTList<ArrayDatum>* data = &_CustomizePaint->ThePaints.data;
	for (ArrayDatum* datum = data->GetHead(); datum != data->EndOfList(); datum = datum->GetNext())
		CustomizePaint_BindRimPaintSwatch(((CustomizePaintDatum*)datum)->ThePart);
}

// All: the game added the swatch for the front rims, the rear ones get it too. A slot that already shows it keeps it and drops its cart item.
void CustomizePaint_AddRimPaintToBothSlots(SelectablePart* part)
{
	if (!part) return;

	int slots[2] = { CARSLOTID_PAINT_RIM, CARSLOTID_UL_PAINT_RIM_REAR };
	int part_slot = part->CarSlotID;

	for (int slot : slots)
	{
		if (CustomizePaint_IsRimPaintInstalled(slot, part->ThePart))
		{
			ShoppingCartItem* item = CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, slot);
			if (item) CarCustomizeManager_RemoveFromCart(gCarCustomizeManager, item);
		}
		else if (slot != part_slot)
		{
			part->CarSlotID = slot; // AddToCart copies the part
			CarCustomizeManager_AddToCart(gCarCustomizeManager, part);
			part->CarSlotID = part_slot;
		}
	}
}

// Front, Rear, All: the camera, previews and swatches follow the rims being painted
void CustomizePaint_SetRimsToCustomize(CustomizePaint* _CustomizePaint, int NewRimsToCustomize)
{
	RimsToCustomize = NewRimsToCustomize;

	GarageMainScreen* TheGarageMainScreen = GarageMainScreen_GetInstance();
	if (TheGarageMainScreen) TheGarageMainScreen->mScreenKeyCamIsSetTo = 0; // GarageMainScreen asks FindScreenCameraInfo again when this changes

	CarCustomizeManager_ResetPreview(gCarCustomizeManager);
	SelectedPaints[_CustomizePaint->TheFilter] = -1; // Start at the paint these rims have
}

// Rim paint Stock swatch: in the game a rim paint can't be taken off once it's installed.
// The rim paint Stock group (RimPaintStockGroupID, shown first in Rim Paint) has a single swatch without a part. Previewing or buying it empties the slot,
// as it is before any rim paint is bought (the cart lists it as "Return to stock").
bool CustomizePaint_HasRimPaintStockSwatch(CustomizePaint* _CustomizePaint, unsigned int CarSlotID)
{
	return CarSlotID == CARSLOTID_PAINT_RIM && _CustomizePaint->Category == MenuID::Customize_Visual_RimPaint && RimPaintStockGroupID != -1 && _CustomizePaint->TheFilter == RimPaintStockGroupID;
}

SelectablePart* CustomizePaint_CreateRimPaintStockSwatch()
{
	SelectablePart* part = (SelectablePart*)j_malloc(sizeof(SelectablePart));
	if (!part) return nullptr;

	*(void**)part = (void*)SelectablePart_vtable;
	part->ThePart = 0;
	part->CarSlotID = CARSLOTID_PAINT_RIM;
	part->UpgradeLevel = 0;
	part->PhysicsType = PUT_MAX;
	part->PerformancePkg = 0;
	part->PartState = CPS_AVAILABLE;
	part->Price = 0;
	part->JunkmanPart = 0;
	CustomizePaint_BindRimPaintSwatch(part);
	return part;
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
	bool IsSeparateRimPaint = CarSlotID == CARSLOTID_PAINT_RIM && CustomizePaint_IsSeparateRimPaint(_CustomizePaint);
	if (IsSeparateRimPaint && RimsToCustomize == -1) ActivePaint = (CarPart*)CarCustomizeManager_GetActivePartFromSlot(gCarCustomizeManager, CARSLOTID_UL_PAINT_RIM_REAR); // Empty: the Stock swatch
	BrandHash = CustomizePaint_CalcBrandHash(_CustomizePaint, EDX_Unused, ActivePaint);
	IsIndexInvalid = _CustomizePaint->TheFilter == -1;
	if (IsIndexInvalid && CarSlotID >= CARSLOTID_VINYL_COLOUR0_0 && CarSlotID <= CARSLOTID_VINYL_COLOUR0_3)
	{
		// Vinyl paint's filters are its colours 1-4, not paint groups (a group whose brand is VINYL would give its own index): the colour this list is for
		_CustomizePaint->TheFilter = CarSlotID - CARSLOTID_VINYL_COLOUR0_0;
	}
	else if (IsIndexInvalid)
	{
		CustomizePaint_CalcIndexFromBrandHash(_CustomizePaint, EDX_Unused, BrandHash);
		BrandHash = CustomizePaint_CalcBrandHash(_CustomizePaint, EDX_Unused, ActivePaint); // The group it picked (it may not be the paint's own)
	}

	if (UnifyPaints)
	{
		for (int i = 0; i < 4; i++) CarCustomizeManager_GetCarPartList_Game(gCarCustomizeManager, PaintCarSlotIDsToLookFor[i], &PartList, 0);
	}
	else CarCustomizeManager_GetCarPartList_Game(gCarCustomizeManager, CarSlotID, &PartList, 0);

	// The Stock group's only swatch. With no paint on the rims, the menu opens on it (ActivePaint is null).
	bool HasStockSwatch = CustomizePaint_HasRimPaintStockSwatch(_CustomizePaint, CarSlotID);
	if (HasStockSwatch)
	{
		SelectablePart* StockSwatch = CustomizePaint_CreateRimPaintStockSwatch();
		if (StockSwatch) PartList.AddHead(StockSwatch);
	}

	for (i = 0; !PartList.IsEmpty(); )
	{
		PaintSelectablePart = PartList.GetHead();
		if (PaintSelectablePart->ThePart
			? CustomizePaint_MatchesFilter(PaintSelectablePart->ThePart, BrandHash, CarSlotID)
			: HasStockSwatch)
		{
			// Fix car slot ID for unified paints
			PaintSelectablePart->CarSlotID = CarSlotID;
			if (IsSeparateRimPaint || !PaintSelectablePart->ThePart) CustomizePaint_BindRimPaintSwatch(PaintSelectablePart);

			NextPaintSelectablePart = PartList.GetHead();
			Unlockhash = NextPaintSelectablePart->ThePart
				? CarCustomizeManager_GetUnlockHash_CarPart(gCarCustomizeManager, NextPaintSelectablePart->ThePart, _CustomizePaint->Category, NextPaintSelectablePart->ThePart->GroupNumber_UpgradeLevel >> 5)
				: 0;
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

// Whether a paint group shows in a paint screen for this slot.
// The rim paint Stock group (RimPaintStockGroupID) shows in Rim Paint only, also with UnifyPaints.
bool IsPaintGroupAvailable(int GroupID, int CarSlotID, bool UseUnifyPaints)
{
	bool IsRimPaint = CarSlotID == CARSLOTID_PAINT_RIM || CarSlotID == CARSLOTID_UL_PAINT_RIM_REAR;
	if (GroupID == RimPaintStockGroupID) return IsRimPaint;
	if (UseUnifyPaints && UnifyPaints) return true;

	switch (CarSlotID)
	{
	case CARSLOTID_BASE_PAINT:
		return PaintGroups[GroupID].AvailableForBody;
	case CARSLOTID_PAINT_RIM:
	case CARSLOTID_UL_PAINT_RIM_REAR:
		return PaintGroups[GroupID].AvailableForRims;
	case CARSLOTID_VINYL_COLOUR0_0:
	case CARSLOTID_VINYL_COLOUR0_1:
	case CARSLOTID_VINYL_COLOUR0_2:
	case CARSLOTID_VINYL_COLOUR0_3:
		return PaintGroups[GroupID].AvailableForVinyl;
	}

	return false;
}

int GetNumAvailablePaintIDFromType(int MinID, int CarSlotID)
{
	int result = 0;

	for (int i = MinID; i < PaintGroups.size(); i++)
		if (IsPaintGroupAvailable(i, CarSlotID, true)) result++;

	return result;
}

// The group to start at when the slot has no paint (the rim paint Stock group is picked in CustomizePaint_CalcBrandHash instead)
int GetFirstAvailablePaintIDFromType(int CarSlotID)
{
	for (int i = 0; i < PaintGroups.size(); i++)
	{
		if (i == RimPaintStockGroupID) continue;

		switch (CarSlotID)
		{
		case CARSLOTID_BASE_PAINT:
		case CARSLOTID_PAINT_RIM:
		case CARSLOTID_UL_PAINT_RIM_REAR:
			if (IsPaintGroupAvailable(i, CarSlotID, false)) return i;
			break;
		default:
			if (PaintGroups[i].AvailableForVinyl) return i;
			break;
		}
	}

	return -1;
}

int GetNextAvailablePaintIDFromType(int CurrID, int MinID, int CarSlotID, int Direction)
{
	int num = 0;
	int* AvailableGroups = (int*)j_malloc(sizeof(int) * PaintGroups.size());

	// Get all available paint groups for the current car slot. The rim paint Stock group comes first.
	if (RimPaintStockGroupID != -1 && IsPaintGroupAvailable(RimPaintStockGroupID, CarSlotID, true)) AvailableGroups[num++] = RimPaintStockGroupID;
	for (int i = MinID; i < PaintGroups.size(); i++)
		if (i != RimPaintStockGroupID && IsPaintGroupAvailable(i, CarSlotID, true)) AvailableGroups[num++] = i;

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
		Min = CarConfigs[CarTypeID].Visual.PaintCustom ? 0 : 1; // Custom (0) only when the car enables it, also with UnifyPaints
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

	// Vinyls only: rim paint goes to the cart through CustomizationScreen (0x91DFDF84 in CustomizePaint_NotificationMessage)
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
	bool IsRimPaint = MenuID == MenuID::Customize_Visual_RimPaint; // Swatch states are kept per rims being painted (and for the Stock swatch)

	// PAD_ACCEPT goes to CustomizationScreen only for body and rim paint, below (as the game does)
	if (MessageHash != 0x406415E3 && MessageHash != 0x9120409E && MessageHash != 0xB5971BF1 && MessageHash != CT_bStringHash("PAD_BUTTON4")) // !PAD_ACCEPT && !PAD_LEFT && !PAD_RIGHT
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
		if (IsRimPaint) CustomizePaint_BindRimPaintSwatches(_CustomizePaint);
		((void(__thiscall**)(CustomizePaint*))_CustomizePaint->vtable)[3](_CustomizePaint); // +12 RefreshHeader
		break;

	case 0x91DFDF84: // Selected swatch added to the cart
		if (IsRimPaint)
		{
			if (CustomizePaint_GetRimsToCustomize() == 0) CustomizePaint_AddRimPaintToBothSlots(CustomizePaint_GetSelectedPart(_CustomizePaint)); // All
			CustomizePaint_BindRimPaintSwatches(_CustomizePaint);
			((void(__thiscall**)(CustomizePaint*))_CustomizePaint->vtable)[3](_CustomizePaint); // +12 RefreshHeader
		}
		break;

	case 0x406415E3: // PAD_ACCEPT
		if (bList_TraversebList(&_CustomizePaint->ThePaints.data, 0) <= 0) return;
		if (IsRimPaint)
		{
			SelectedPart = CustomizePaint_GetSelectedPart(_CustomizePaint);
			int SelectedPartState = SelectedPart ? SelectedPart->PartState : 0;
			CustomizationScreen_NotificationMessage(_CustomizePaint, MessageHash, FEObject, param1, param2);

			// Picking the installed paint takes its slot's paint out of the cart, for All both slots'
			if (CustomizePaint_GetRimsToCustomize() == 0 && (SelectedPartState & 0xF) != 2 && (SelectedPartState & 0xF0) == 0x10)
			{
				ShoppingCartItem* RearRimPaintInCart = CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, CARSLOTID_UL_PAINT_RIM_REAR);
				if (RearRimPaintInCart) CarCustomizeManager_RemoveFromCart(gCarCustomizeManager, RearRimPaintInCart);
			}
			CustomizePaint_BindRimPaintSwatches(_CustomizePaint);
			((void(__thiscall**)(CustomizePaint*))_CustomizePaint->vtable)[3](_CustomizePaint); // +12 RefreshHeader
		}
		else if (MenuID == MenuID::Customize_Visual_Paint || MenuID == MenuID::Customize_Visual_RimPaint)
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

	case CT_bStringHash("PAD_BUTTON4"):
		if (MenuID == MenuID::Customize_Visual_RimPaint)
		{
			if (SeparateRims)
			{
				int NextRimsToCustomize = CustomizePaint_GetNextRimsToCustomize(RimsToCustomize); // All > Front > Rear, skipping rims that can't be painted
				if (NextRimsToCustomize != RimsToCustomize)
				{
					CustomizePaint_SetRimsToCustomize(_CustomizePaint, NextRimsToCustomize);
					CustomizePaint_BuildSwatchList(_CustomizePaint, EDX_Unused, CARSLOTID_PAINT_RIM); // Calls RefreshHeader
				}
			}
		}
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

	// Hide the "PC LOC" text object unless it's rim paint
	FEObject* TitleObj = FEngFindObject(FEPackageName, CT_bStringHash("PC LOC"));
	if (TitleObj) FEngSetInvisible(TitleObj);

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
		if (TitleObj && SeparateRims)
		{
			RimsToCustomize = CustomizePaint_GetFirstRimsToCustomize(); // All, or the only rim that can be painted
			FEngSetVisible(TitleObj);
			FEString* LocText = FEngFindString(FEPackageName, CT_bStringHash("LOC_TEXT"));
			if (LocText) FEngSetLanguageHash_obj(LocText, RimsToCustomize == 1 ? CT_bStringHash("CUSTOMIZE_FRONT_WHEEL") : (RimsToCustomize == -1 ? CT_bStringHash("CUSTOMIZE_REAR_WHEEL") : CT_bStringHash("CUSTOMIZE_ALL_WHEELS")));
		}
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
