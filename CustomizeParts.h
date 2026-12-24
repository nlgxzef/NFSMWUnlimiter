#include "stdio.h"
#include "InGameFunctions.h"

bool FrontEndCar_PartMissesMarker(int CarSlotID, CarPart* part); // CarRenderInfo.h

// Parts filter (L1/R1): standard or carbon fibre parts, as the spoiler screen does with its groups.
// Body kits, hoods, roof scoops, roof, mirrors, attachments and damage parts, when the list has a carbon fibre part.
#define PARTS_FILTER_NONE -1
#define PARTS_FILTER_NORMAL 0
#define PARTS_FILTER_CARBON 1
#define PARTS_FILTER_INITIAL 2 // License plates ([Misc] FilterPlatesByInitials)

// Part initials, the first letter of the part's name (decals and license plates, as in NFSU2Unlimiter)
#define PART_INITIAL_ALL '?'
#define PART_INITIAL_START '@' // Anything not starting with A-Z
#define PART_INITIAL_END 'Z'

BYTE GetPartInitial(CarPart* part)
{
	char* name = part ? CarPart_GetName(part) : nullptr;
	return name ? (BYTE)name[0] : 0;
}

// FilterMode: 1 = @-Z, 2 = all (*) and @-Z
void ScrollPartInitial(BYTE& Initial, int FilterMode, int direction)
{
	BYTE first = FilterMode == 2 ? PART_INITIAL_ALL : PART_INITIAL_START;
	Initial += direction;
	if (Initial > PART_INITIAL_END) Initial = first;
	if (Initial < first) Initial = PART_INITIAL_END;
}

bool IsPartInitial(CarPart* part, BYTE Initial, int FilterMode)
{
	if (!FilterMode || Initial == PART_INITIAL_ALL) return true;

	BYTE PartInitial = GetPartInitial(part);
	if (Initial == PART_INITIAL_START) return PartInitial <= PART_INITIAL_START || PartInitial > PART_INITIAL_END;
	return PartInitial == Initial;
}

// The initial of a part, as the filter lists it
BYTE GetPartFilterInitial(CarPart* part)
{
	BYTE PartInitial = GetPartInitial(part);
	return (PartInitial > PART_INITIAL_START && PartInitial <= PART_INITIAL_END) ? PartInitial : PART_INITIAL_START;
}

BYTE PlateInitial = PART_INITIAL_START;

struct CustomizePartsListInfo
{
	int CarSlotID;
	int PartCategory;
	DWORD PartIconNormal;
	DWORD PartIconCF;
	CarPart* TheActiveCarPart;
};

CustomizePartsListInfo CustomizePartsList;
int CustomizePartsFilter = PARTS_FILTER_NONE;
int CustomizePartsFilterSelectedIndex[2];

void CustomizeParts_SwitchFilter(CustomizeParts* _CustomizeParts, int direction);

bool CustomizeParts_SlotCanBeFiltered(int CarSlotID)
{
	return FilterPartsByMaterial && IsCarbonFibreSlot(CarSlotID);
}

bool CustomizeParts_IsCarbonFibre(CarPart* part)
{
	return part && CarPart_GetAppliedAttributeIParam(part, CT_bStringHash("CARBONFIBRE"), 0) != 0;
}

// The parts the screen lists, before the filter
bool CustomizeParts_IsListed(SelectablePart* TheSelectablePart)
{
	int CarSlotID = CustomizePartsList.CarSlotID;

	if (CarSlotID == CARSLOTID_VINYL_LAYER0 && (TheSelectablePart->ThePart->GroupNumber_UpgradeLevel & 0x1F) != CustomizePartsList.PartCategory)
		return false; // Not in this vinyl group

	if (CarSlotID == CARSLOTID_ROOF && FrontEndCar_PartMissesMarker(CarSlotID, TheSelectablePart->ThePart))
		return false; // An upgraded roof scoop without a ROOF_SCOOP marker isn't drawn ([CarRenderInfo] HideNoMarkerRoofScoop)

	return true;
}

bool CustomizeParts_ListHasCarbonFibre()
{
	bool HasCarbonFibre = false;
	bTList<SelectablePart> SelectablePartsList;
	CarCustomizeManager_GetCarPartList_Game(gCarCustomizeManager, CustomizePartsList.CarSlotID, &SelectablePartsList, CustomizePartsList.PartCategory);

	while (!SelectablePartsList.IsEmpty())
	{
		SelectablePart* TheSelectablePart = SelectablePartsList.RemoveHead();
		if (!HasCarbonFibre && CustomizeParts_IsListed(TheSelectablePart) && CustomizeParts_IsCarbonFibre(TheSelectablePart->ThePart)) HasCarbonFibre = true;
		delete TheSelectablePart; // game's virtual deleting destructor
	}

	return HasCarbonFibre;
}

void __fastcall CustomizeParts_dtor_Hook(CustomizeParts* _CustomizeParts, void* EDX_Unused)
{
	RenderFECarFlares = -1;
	CustomizeParts_dtor(_CustomizeParts);
}

void __fastcall CustomizeParts_NotificationMessage(CustomizeParts* _CustomizeParts, void* EDX_Unused, DWORD MessageHash, FEObject* FEObject, DWORD param1, DWORD param2)
{
	SelectablePart* PartInCart; // eax MAPDST
	unsigned int MenuID = _CustomizeParts->Category;
	SelectablePart* SelectedPart; // eax MAPDST
	SelectablePart* ASelectablePart; // eax MAPDST
	int PackageSwitchArg; // eax

	// Get CarType Info
	FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
	int CarTypeID = FECarRecord_GetType(TheFECarRecord);

	if (MessageHash != 0x406415E3) // !PAD_ACCEPT
		CustomizationScreen_NotificationMessage(_CustomizeParts, MessageHash, FEObject, param1, param2);

	switch (MessageHash)
	{
	case 0x911AB364: // PAD_BACK
		if ((MenuID >= MenuID::Customize_Parts_Attachment0 && MenuID <= Customize_Parts_Attachment9) && !CarConfigs[CarTypeID].Main.ListAttachmentsUnderParts) // Attachments menu
		{
			cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizeSubTopPkg, _CustomizeParts->FromCategory | (MenuID << 16), 0, 0); // CustomizeGenericTop.fng
		}
		else if (IsDamagePartMenu(MenuID) && !CarConfigs[CarTypeID].Main.ListDamageUnderParts) // Damage parts menu
		{
			cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizeSubTopPkg, _CustomizeParts->FromCategory | (MenuID << 16), 0, 0); // CustomizeGenericTop.fng
		}
		else if (MenuID == MenuID::Customize_Visual_CustomGauges)
		{
			if (*(bool*)_CustomizeParts_TexturePackLoaded)
			{
				PackageSwitchArg = _CustomizeParts->FromCategory | 0x3070000;
				_CustomizeParts->bTexturesNeedUnload = 1;
				cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizeSubPkg, PackageSwitchArg, 0, 0); // CustomizeCategory
			}
		}
		else if (MenuID <= MenuID::Customize_Vinyls_Min || MenuID > MenuID::Customize_Vinyls_Last)
		{
			cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizeSubPkg, _CustomizeParts->FromCategory | (MenuID << 16), 0, 0); // CustomizeCategory
		}
		else
		{
			CarCustomizeManager_ClearTempColoredPart(gCarCustomizeManager);
			cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizeSubTopPkg, _CustomizeParts->FromCategory | (MenuID << 16), 0, 0); // CustomizeGenericTop
		}
		break;

	case 0xCF91AACD: // ??
		if (MenuID == MenuID::Customize_Visual_CustomGauges)
		{
			if (*(bool*)_CustomizeParts_TexturePackLoaded)
			{
				_CustomizeParts->bTexturesNeedUnload = 1;
			}
		}
		break;

	case 0xC519BFBF: // PAD_BUTTON0, Showcase: comes back with the same filter
		if (CustomizePartsFilter == PARTS_FILTER_INITIAL) *(int*)_Showcase_FromFilter = PlateInitial;
		else if (CustomizePartsFilter != PARTS_FILTER_NONE) *(int*)_Showcase_FromFilter = CustomizePartsFilter;
		break;

	case 0x5A928018:
		PartInCart = (*(SelectablePart * (__thiscall**)(CustomizeParts*))((BYTE*)_CustomizeParts->vtable + 24))(_CustomizeParts);// FindInCartPart
		if (PartInCart)
		{
			if (!CarCustomizeManager_IsPartInCart(gCarCustomizeManager, PartInCart))
			{
				PartInCart->PartState = (eCustomizePartState)(PartInCart->PartState & 0xFu);
				(*(void(__thiscall**)(CustomizeParts*))((BYTE*)_CustomizeParts->vtable + 12))(_CustomizeParts);
			}
		}
		break;

	case 0x406415E3: // PAD_ACCEPT
		if (bList_TraversebList(&_CustomizeParts->Options.Options, 0) != _CustomizeParts->Options.iNumBookEnds)
		{
			if (MenuID == MenuID::Customize_Visual_CustomGauges) // Custom Gauges
			{
				if (!*(bool*)_CustomizeParts_TexturePackLoaded) return;
				SelectedPart = (*(SelectablePart * (__thiscall**)(CustomizeParts*))((BYTE*)_CustomizeParts->vtable + 20))(_CustomizeParts);
				if (SelectedPart && (SelectedPart->PartState & 0xF) == 2)
				{
					CustomizationScreen_PlayLocked(_CustomizeParts);
				}
				else
				{
					if (((CarCustomizeManager*)_gCarCustomizeManager)->TheTempColoredPart)
						CarCustomizeManager_ClearTempColoredPart(gCarCustomizeManager);

					ASelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
					if (ASelectablePart) SelectablePart_copy(ASelectablePart, SelectedPart);
					else ASelectablePart = 0;

					CarCustomizeManager_SetTempColoredPart(gCarCustomizeManager, ASelectablePart);
					cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizeHudColorPkg, _CustomizeParts->Category | (_CustomizeParts->FromCategory << 16), 0, 0);
				}

			}
			else
			{
				if (MenuID <= MenuID::Customize_Vinyls_Min || MenuID > MenuID::Customize_Vinyls_Last)
				{
					CustomizationScreen_NotificationMessage(_CustomizeParts, 0x406415E3, FEObject, param1, param2);
					return;
				}

				// Vinyls
				SelectedPart = (*(SelectablePart * (__thiscall**)(CustomizeParts*))((BYTE*)_CustomizeParts->vtable + 20))(_CustomizeParts);// GetSelectedPart

				if (SelectedPart && (SelectedPart->PartState & 0xF) == 2)
				{
					CustomizationScreen_PlayLocked(_CustomizeParts);
				}
				else
				{
					if (CarPart_GetAppliedAttributeUParam(SelectedPart->ThePart, 0x6212682B, 0)) // NUMREMAPCOLOURS
					{
						ASelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
						if (ASelectablePart) SelectablePart_copy(ASelectablePart, SelectedPart);
						else ASelectablePart = 0;

						CarCustomizeManager_SetTempColoredPart(gCarCustomizeManager, ASelectablePart);
						cFEng_QueuePackageSwitch(*(DWORD**)cFEng_mInstance, *(char**)g_pCustomizePaintPkg, _CustomizeParts->Category | (_CustomizeParts->FromCategory << 16), 0, 0);
					}
					else
						CustomizationScreen_NotificationMessage(_CustomizeParts, 0x406415E3, FEObject, param1, param2);
				}
			}
		}

		break;

	case 0x5073EF13: // PAD_LTRIGGER
		if (MenuID == MenuID::Customize_Parts_Headlights)
		{
			if (RenderFECarFlares == 1)
			{
				RenderFECarFlares = 0;
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x70DFE5C2); // Text, COMMON_OFF
			}
			else if (RenderFECarFlares == 0)
			{
				RenderFECarFlares = 1;
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x417B2604); // Text, COMMON_ON
			}
		}
		else if (MenuID == MenuID::Customize_Parts_Taillights)
		{
			switch (RenderFECarFlares)
			{
			default:
			case -1:
				RenderFECarFlares = 6;
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x6AB80AFA); // Text, BUTTON_BRAKE_REVERSE
				break;
			case 2:
				RenderFECarFlares = -1;
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x70DFE5C2); // Text, COMMON_OFF
				break;
			case 6:
				RenderFECarFlares = 2;
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x417B2604); // Text, COMMON_ON
				break;
			}
		}
		else if (CustomizePartsFilter != PARTS_FILTER_NONE) CustomizeParts_SwitchFilter(_CustomizeParts, -1); // Standard / carbon fibre, plate initials
		break;

	case 0xD9FEEC59: // PAD_RTRIGGER
		if (MenuID == MenuID::Customize_Parts_Headlights)
		{
			if (RenderFECarFlares == 1)
			{
				RenderFECarFlares = 0;
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x70DFE5C2); // Text, COMMON_OFF
			}
			else if (RenderFECarFlares == 0)
			{
				RenderFECarFlares = 1;
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x417B2604); // Text, COMMON_ON
			}
		}
		else if (MenuID == MenuID::Customize_Parts_Taillights)
		{
			switch (RenderFECarFlares)
			{
			default:
			case -1:
				RenderFECarFlares = 2;
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x417B2604); // Text, COMMON_ON
				break;
			case 2:
				RenderFECarFlares = 6;
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x6AB80AFA); // Text, BUTTON_BRAKE_REVERSE
				break;
			case 6:
				RenderFECarFlares = -1;
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x70DFE5C2); // Text, COMMON_OFF
				break;
			}
		}
		else if (CustomizePartsFilter != PARTS_FILTER_NONE) CustomizeParts_SwitchFilter(_CustomizeParts, 1); // Standard / carbon fibre, plate initials
		break;
	}
}

// Empty part lists (a filter letter without parts, a rim brand without rims...): the part counter reads 0/0 and the part details are hidden.
// The objects it hid come back with the parts; ones that were hidden already (the price group out of career) stay hidden.
#define EMPTY_LIST_PRICE_GROUP 0x8D1559A4 // Career Part Price Group
#define EMPTY_LIST_PART_NAME 0x5E7B09C9
#define EMPTY_LIST_HEAT_GROUP 0xF2492598 // Heat Level Group
#define EMPTY_LIST_MAX_OBJECTS 4

DWORD EmptyListHidObjects[EMPTY_LIST_MAX_OBJECTS];
bool EmptyListHidHeatMeter; // The career heat meter (CustomizationScreenHelper::HeatMeter), "x5"
bool EmptyListDimmedArrows; // ARROW GROUP LEFT/RIGHT

// The part menus' Setup, so a new screen doesn't bring back what an older one hid
void CustomizationScreen_ResetEmptyList()
{
	memset(EmptyListHidObjects, 0, sizeof(EmptyListHidObjects));
	EmptyListHidHeatMeter = false;
	EmptyListDimmedArrows = false;
}

// After CustomizationScreen::RefreshHeader. Returns whether the list is empty.
bool CustomizationScreen_RefreshEmptyList(CustomizationScreen* _CustomizationScreen, const DWORD* ObjectHashes, int NumObjects)
{
	const char* FEPackage = _CustomizationScreen->PackageFilename;
	bool IsEmpty = bList_TraversebList(&_CustomizationScreen->Options.Options, 0) == _CustomizationScreen->Options.iNumBookEnds;
	FEObject* HeatMeterGroup = _CustomizationScreen->DisplayHelper.HeatMeter.pMeterGroup;
	if (NumObjects > EMPTY_LIST_MAX_OBJECTS) NumObjects = EMPTY_LIST_MAX_OBJECTS;

	if (IsEmpty)
	{
		// CustomizationScreenHelper::SetPartStatus only prints these for a list with parts
		FEPrintf(FEPackage, 0x6F25A248, "%d", 0); // Part number
		FEPrintf(FEPackage, 0xB2037BDC, "%d", 0); // Part count

		for (int i = 0; i < NumObjects; i++)
		{
			FEObject* HiddenObject = FEngFindObject(FEPackage, ObjectHashes[i]);
			if (!HiddenObject) continue;
			if (!(HiddenObject->Flags & 1)) EmptyListHidObjects[i] = ObjectHashes[i]; // Was visible
			FEngSetInvisible(HiddenObject);
		}

		if (HeatMeterGroup)
		{
			if (!(HeatMeterGroup->Flags & 1)) EmptyListHidHeatMeter = true;
			FEngSetInvisible(HeatMeterGroup);
		}

		// Nothing to scroll to: IconScrollerMenu::RefreshHeader only dims the arrow at a list end, which an empty list's selection isn't
		FEObject* ArrowGroup = FEngFindObject(FEPackage, 0x3DF39A82); // ARROW GROUP LEFT
		if (ArrowGroup) FEngSetScript_obj(ArrowGroup, 0x9E99, 1); // DIM
		ArrowGroup = FEngFindObject(FEPackage, 0xFCD5B255); // ARROW GROUP RIGHT
		if (ArrowGroup) FEngSetScript_obj(ArrowGroup, 0x9E99, 1); // DIM
		EmptyListDimmedArrows = true;

		// Part status icons (installed / in cart, new) and the unlock overlay, which CustomizationScreenHelper::SetPartStatus leaves from the last part
		FEObject* StatusIcon = FEngFindObject(FEPackage, 0xD0582FEB); // Installed / in cart
		if (StatusIcon) FEngSetInvisible(StatusIcon);
		StatusIcon = FEngFindObject(FEPackage, 0xCFFB7033); // New
		if (StatusIcon) FEngSetScript_obj(StatusIcon, 0x16A259, 1); // HIDE
		if (_CustomizationScreen->DisplayHelper.bUnlockOverlayShowing)
		{
			_CustomizationScreen->DisplayHelper.bUnlockOverlayShowing = 0;
			FEObject* UnlockOverlay = FEngFindObject(FEPackage, 0xEBC3E6B7);
			if (UnlockOverlay) FEngSetScript_obj(UnlockOverlay, 0x33113AC, 1); // As SetPartStatus closes it
		}
	}
	else
	{
		if (EmptyListHidHeatMeter && HeatMeterGroup) FEngSetVisible(HeatMeterGroup);
		EmptyListHidHeatMeter = false;

		// Back to normal: the RefreshHeader before this queued the dims for the new list's ends
		if (EmptyListDimmedArrows)
		{
			FEObject* ArrowGroup = FEngFindObject(FEPackage, 0x3DF39A82); // ARROW GROUP LEFT
			if (ArrowGroup) FEngSetScript_obj(ArrowGroup, 0x6EBBFB68, 1); // NORMAL
			ArrowGroup = FEngFindObject(FEPackage, 0xFCD5B255); // ARROW GROUP RIGHT
			if (ArrowGroup) FEngSetScript_obj(ArrowGroup, 0x6EBBFB68, 1); // NORMAL
			EmptyListDimmedArrows = false;
		}

		for (int i = 0; i < NumObjects; i++)
		{
			if (EmptyListHidObjects[i] != ObjectHashes[i]) continue;
			EmptyListHidObjects[i] = 0;
			FEObject* HiddenObject = FEngFindObject(FEPackage, ObjectHashes[i]);
			if (HiddenObject) FEngSetVisible(HiddenObject);
		}
	}

	return IsEmpty;
}

const DWORD PartListEmptyObjects[] = { EMPTY_LIST_PRICE_GROUP, EMPTY_LIST_PART_NAME, EMPTY_LIST_HEAT_GROUP };

void __fastcall CustomizeParts_RefreshHeader(CustomizeParts* _CustomizeParts, void* EDX_Unused)
{
	SelectablePart* SelectedPart = nullptr;
	unsigned int MenuID = _CustomizeParts->Category;

	if (MenuID == MenuID::Customize_Parts_Headlights || MenuID == MenuID::Customize_Parts_Taillights)
	{
		FEngSetVisible(FEngFindObject(_CustomizeParts->PackageFilename, 0x53639A10)); // Switcher
		FEngSetVisible(FEngFindObject(_CustomizeParts->PackageFilename, 0x2C3CC2D3)); // bg

		switch (RenderFECarFlares)
		{
		case 1:
		case 2:
			FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x417B2604); // Text, COMMON_ON
			break;
		case 6:
			FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x6AB80AFA); // Text, BUTTON_BRAKE_REVERSE
			break;
		case -1:
		case 0:
		default:
			FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, 0x70DFE5C2); // Text, COMMON_OFF
			break;
		}
	}
	else
	{
		// The parts filters use the same switcher (REGION GROUP): standard / carbon fibre when the list has carbon fibre parts, license plate initials
		bool ShowFilter = CustomizePartsFilter != PARTS_FILTER_NONE;
		FEObject* SwitcherObject = FEngFindObject(_CustomizeParts->PackageFilename, CT_bStringHash("REGION GROUP"));
		if (SwitcherObject) ShowFilter ? FEngSetVisible(SwitcherObject) : FEngSetInvisible(SwitcherObject);
		SwitcherObject = FEngFindObject(_CustomizeParts->PackageFilename, 0x53639A10); // Switcher
		if (SwitcherObject) ShowFilter ? FEngSetVisible(SwitcherObject) : FEngSetInvisible(SwitcherObject);
		SwitcherObject = FEngFindObject(_CustomizeParts->PackageFilename, 0x2C3CC2D3); // bg
		if (SwitcherObject) ShowFilter ? FEngSetVisible(SwitcherObject) : FEngSetInvisible(SwitcherObject);

		if (CustomizePartsFilter == PARTS_FILTER_INITIAL)
		{
			FEString* FilterText = FEngFindString(_CustomizeParts->PackageFilename, 0x889BACB6); // Text
			if (FilterText)
			{
				if (PlateInitial != PART_INITIAL_ALL) FEPrintf_obj(FilterText, "%c", PlateInitial);
				else FEPrintf_obj(FilterText, "*");
			}
		}
		else if (ShowFilter)
		{
			FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
			int CarTypeID = FECarRecord_GetType(TheFECarRecord);
			FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x889BACB6, CustomizePartsFilter == PARTS_FILTER_CARBON ? CarConfigs[CarTypeID].Names.PartsFilterCarbon : CarConfigs[CarTypeID].Names.PartsFilterNormal); // Text
		}
	}

	CustomizationScreen_RefreshHeader(_CustomizeParts);

	if (!CustomizationScreen_RefreshEmptyList(_CustomizeParts, PartListEmptyObjects, sizeof(PartListEmptyObjects) / sizeof(PartListEmptyObjects[0])))
	{
		SelectedPart = (SelectablePart*)(*(int(__thiscall**)(CustomizeParts*))((BYTE*)_CustomizeParts->vtable + 20))(_CustomizeParts);
		if (SelectedPart)
		{
			if (CarPart_GetAppliedAttributeUParam(SelectedPart->ThePart, 0x6212682B, 0)) // NUMREMAPCOLOURS
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0xB94139F4, 0x8098A54C); // COMMON_CONTINUE
			else FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0xB94139F4, 0x649F4A65); // CP_ADD_TO_CART
		

			if (_CustomizeParts->Category == MenuID::Customize_Visual_CustomGauges) // Custom Gauges
			{
				CustomizeParts_SetHUDTextures(_CustomizeParts);
				CustomizeParts_SetHUDColors(_CustomizeParts);
			}
			else if ((float)(*(int*)_RealTimer - (DWORD)_CustomizeParts->ScrollTime.PackedTime) * (*(float*)0x890984) <= (*(float*)0x894B58))
				_CustomizeParts->bNeedsRefresh = 1;
			else
			{
				CarCustomizeManager_PreviewPart(gCarCustomizeManager, SelectedPart->CarSlotID, SelectedPart->ThePart);
			}

			DWORD LanguageHash = CarPart_GetAppliedAttributeUParam(SelectedPart->ThePart, CT_bStringHash("LANGUAGEHASH"), 0);
			if (LanguageHash)
				FEngSetLanguageHash(_CustomizeParts->PackageFilename, 0x5E7B09C9, LanguageHash);
			else FEPrintf(_CustomizeParts->PackageFilename, 0x5E7B09C9, "%s", CarPart_GetName(SelectedPart->ThePart));
		}
	}

	RefreshDetailsPane(_CustomizeParts->PackageFilename, &_CustomizeParts->Options.Options, SelectedPart);
}

// The list building from CustomizeParts::Setup, also used to switch the filter
void CustomizeParts_BuildPartList(CustomizeParts* _CustomizeParts)
{
	int CarSlotID = CustomizePartsList.CarSlotID;
	DWORD PartIconNormal = CustomizePartsList.PartIconNormal;
	DWORD PartIconCF = CustomizePartsList.PartIconCF;
	CarPart* TheActiveCarPart = CustomizePartsList.TheActiveCarPart;
	bTList<SelectablePart> SelectablePartsList;
	SelectablePart* TheSelectablePart;
	DWORD UnlockHash, PartIconCustom, PartName;
	bool IsLocked;

	IconScroller* TheIconScroller = &_CustomizeParts->Options;
	((void(__thiscall**)(IconScroller*))TheIconScroller->vtable)[3](TheIconScroller); // +12 RemoveAll
	((void(__thiscall**)(IconScroller*))TheIconScroller->vtable)[15](TheIconScroller); // +60 AddInitialBookEnds

	CarCustomizeManager_GetCarPartList_Game(gCarCustomizeManager, CarSlotID, &SelectablePartsList, CustomizePartsList.PartCategory); // Read parts into the list

	int v28 = 0;
	int a8 = 1;
	DWORD NewPartIcon = PartIconNormal;

	while (!SelectablePartsList.IsEmpty())
	{
		TheSelectablePart = SelectablePartsList.RemoveHead();

		if (!CustomizeParts_IsListed(TheSelectablePart)
			|| ((CustomizePartsFilter == PARTS_FILTER_NORMAL || CustomizePartsFilter == PARTS_FILTER_CARBON) && CustomizeParts_IsCarbonFibre(TheSelectablePart->ThePart) != (CustomizePartsFilter == PARTS_FILTER_CARBON))
			|| (CustomizePartsFilter == PARTS_FILTER_INITIAL && !IsPartInitial(TheSelectablePart->ThePart, PlateInitial, FilterPlatesByInitials)))
		{
			delete TheSelectablePart; // game's virtual deleting destructor
			continue;
		}

		UnlockHash = CarCustomizeManager_GetUnlockHash_CarPart(gCarCustomizeManager, TheSelectablePart->ThePart, _CustomizeParts->Category, TheSelectablePart->UpgradeLevel);

		// Choose Part Icon
		PartIconCustom = CarPart_GetAppliedAttributeIParam(TheSelectablePart->ThePart, CT_bStringHash("TEXTUREHASH"), 0);
		if (PartIconCustom) NewPartIcon = PartIconCustom;
		else if (CustomizeParts_IsCarbonFibre(TheSelectablePart->ThePart) && PartIconCF) NewPartIcon = PartIconCF;
		else NewPartIcon = PartIconNormal;

		PartName = TheSelectablePart->ThePart->GroupNumber_UpgradeLevel >> 5;
		IsLocked = CarCustomizeManager_IsPartLocked(gCarCustomizeManager, 0, TheSelectablePart, 0);
		CustomizationScreen_AddPartOption(_CustomizeParts, TheSelectablePart, NewPartIcon, PartName, 0, UnlockHash, IsLocked); // the option takes ownership of the part

		if (TheActiveCarPart && TheSelectablePart->ThePart == TheActiveCarPart) v28 = a8;
		a8++;
	}

	// The filter keeps the option picked in each list
	if ((CustomizePartsFilter == PARTS_FILTER_NORMAL || CustomizePartsFilter == PARTS_FILTER_CARBON) && CustomizePartsFilterSelectedIndex[CustomizePartsFilter]) v28 = CustomizePartsFilterSelectedIndex[CustomizePartsFilter];

	int v21 = *(int*)_Showcase_FromIndex;
	if (v21)
	{
		if (_CustomizeParts->bFadeInIconsImmediately)
		{
			_CustomizeParts->Options.bDelayUpdate = 0;
			_CustomizeParts->Options.bFadingIn = 1;
			_CustomizeParts->Options.bFadingOut = 0;
			*(DWORD*)&_CustomizeParts->Options.fCurFadeTime = 0; // 0.0f
		}
		(*(void(__thiscall**)(IconScroller*, int))((BYTE*)_CustomizeParts->Options.vtable + 64))(&_CustomizeParts->Options, v21); // IconScroller::SetInitialPos
		*(int*)_Showcase_FromIndex = 0;
	}
	else
	{
		if (_CustomizeParts->bFadeInIconsImmediately)
		{
			_CustomizeParts->Options.bDelayUpdate = 0;
			_CustomizeParts->Options.bFadingIn = 1;
			_CustomizeParts->Options.bFadingOut = 0;
			*(DWORD*)&_CustomizeParts->Options.fCurFadeTime = 0; // 0.0f
		}
		(*(void(__thiscall**)(IconScroller*, int))((BYTE*)_CustomizeParts->Options.vtable + 64))(&_CustomizeParts->Options, v28); // IconScroller::SetInitialPos
	}
	SelectablePartsList.DeleteAllElements(); // already drained above; same as the game's ~bTList<SelectablePart> (0x7B3F00)
}

int(__thiscall* IconScroller_GetOptionIndex)(IconScroller* _IconScroller, IconOption* option) = (int(__thiscall*)(IconScroller*, IconOption*))0x587980;

void CustomizeParts_SwitchFilter(CustomizeParts* _CustomizeParts, int direction)
{
	if (CustomizePartsFilter == PARTS_FILTER_INITIAL) ScrollPartInitial(PlateInitial, FilterPlatesByInitials, direction);
	else
	{
		IconScroller* TheIconScroller = &_CustomizeParts->Options;
		CustomizePartsFilterSelectedIndex[CustomizePartsFilter] = TheIconScroller->pCurrentNode ? IconScroller_GetOptionIndex(TheIconScroller, TheIconScroller->pCurrentNode) : 0;
		CustomizePartsFilter = CustomizePartsFilter == PARTS_FILTER_CARBON ? PARTS_FILTER_NORMAL : PARTS_FILTER_CARBON;
	}

	CustomizeParts_BuildPartList(_CustomizeParts);

	// IconScrollerMenu::RefreshHeader dims the arrow groups at the ends of the list, but only PAD_LEFT/PAD_RIGHT bring them back:
	// set both to normal first, so the new list's ends are the only ones dimmed
	FEObject* ArrowGroup = FEngFindObject(_CustomizeParts->PackageFilename, 0x3DF39A82); // ARROW GROUP LEFT
	if (ArrowGroup) FEngSetScript_obj(ArrowGroup, 0x6EBBFB68, 1); // NORMAL
	ArrowGroup = FEngFindObject(_CustomizeParts->PackageFilename, 0xFCD5B255); // ARROW GROUP RIGHT
	if (ArrowGroup) FEngSetScript_obj(ArrowGroup, 0x6EBBFB68, 1); // NORMAL

	(*(void(__thiscall**)(CustomizeParts*))((BYTE*)_CustomizeParts->vtable + 12))(_CustomizeParts); // RefreshHeader
}

void __fastcall CustomizeParts_Setup(CustomizeParts* _CustomizeParts, void* EDX_Unused)
{
	DWORD MenuID = _CustomizeParts->Category;
	DWORD PartIconNormal = 0, PartIconCF = 0;
	int CarSlotID = CARSLOTID_MODEL_FIRST;
	int PartCategory = 0;
	CarPart* TheActiveCarPart;

	SelectablePart* TheTempColoredPart = ((CarCustomizeManager*)_gCarCustomizeManager)->TheTempColoredPart;

	// Get CarType Info
	FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
	int CarTypeID = FECarRecord_GetType(TheFECarRecord);
	sprintf(CarTypeName, GetCarTypeName(CarTypeID));

	// Vinyls
	if (MenuID >= MenuID::Customize_Vinyls_First && MenuID <= MenuID::Customize_Vinyls_Last)
	{
		CarSlotID = CARSLOTID_VINYL_LAYER0;
		int i = MenuID - MenuID::Customize_Vinyls_First;

		if (i == 0)
		{
			PartIconNormal = CarConfigs[CarTypeID].Icons.VisualVinylsCustom;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.VisualVinylsCustom;

			if (PartIconNormal == -1) PartIconNormal = VinylGroups[i].TextureHash;
			if (_CustomizeParts->DisplayHelper.TitleHash == -1) _CustomizeParts->DisplayHelper.TitleHash = VinylGroups[i].StringHash;
		}
		else
		{
			PartIconNormal = VinylGroups[i].TextureHash;
			_CustomizeParts->DisplayHelper.TitleHash = VinylGroups[i].StringHash;
		}

		PartCategory = VinylGroups[i].Index;
		
		if (TheTempColoredPart) TheActiveCarPart = TheTempColoredPart->ThePart;
		else TheActiveCarPart = (CarPart*)CarCustomizeManager_GetActivePartFromSlot(gCarCustomizeManager, CarSlotID);

	}
	else
	{
		switch (MenuID) // Other parts
		{
		case MenuID::Customize_Parts_Bodykits:
			CarSlotID = CARSLOTID_BODY;
			PartIconNormal = CustomizeIsInBackRoom() != 0
				? CarConfigs[CarTypeID].Icons.BackroomPartsBodyKits
				: CarConfigs[CarTypeID].Icons.PartsBodyKits;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsBodyKits;
			break;

		case MenuID::Customize_Parts_Hoods:
			CarSlotID = CARSLOTID_HOOD;
			PartIconNormal = CustomizeIsInBackRoom() != 0
				? CarConfigs[CarTypeID].Icons.BackroomPartsHoods
				: CarConfigs[CarTypeID].Icons.PartsHoods;
			PartIconCF = CustomizeIsInBackRoom() != 0
				? CarConfigs[CarTypeID].Icons.BackroomPartsHoodsCF
				: CarConfigs[CarTypeID].Icons.PartsHoodsCF;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsHoods;
			break;

		case MenuID::Customize_Parts_RoofScoops:
			CarSlotID = CARSLOTID_ROOF;
			PartIconNormal = CustomizeIsInBackRoom() != 0
				? CarConfigs[CarTypeID].Icons.BackroomPartsRoofScoops
				: CarConfigs[CarTypeID].Icons.PartsRoofScoops;
			PartIconCF = CustomizeIsInBackRoom() != 0
				? CarConfigs[CarTypeID].Icons.BackroomPartsRoofScoopsCF
				: CarConfigs[CarTypeID].Icons.PartsRoofScoopsCF;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsRoofScoops;
			break;

		case MenuID::Customize_Parts_Interior:
			CarSlotID = CARSLOTID_INTERIOR;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsInterior;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsInterior;
			break;

		case MenuID::Customize_Parts_Roof: // Roof
			CarSlotID = CARSLOTID_BASE;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsRoof;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsRoof;
			break;

		case MenuID::Customize_Parts_Brakes: // Brake
			CarSlotID = CARSLOTID_FRONT_BRAKE;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsBrakes;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsBrakes;
			break;

		case MenuID::Customize_Parts_Headlights: // Headlight
			CarSlotID = CARSLOTID_LEFT_HEADLIGHT;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsHeadlights;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsHeadlights;
			RenderFECarFlares = ForceLightsOnInFE ? 1 : 0;
			break;

		case MenuID::Customize_Parts_Taillights: // Brakelight
			CarSlotID = CARSLOTID_LEFT_BRAKELIGHT;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsTaillights;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsTaillights;
			RenderFECarFlares = ForceLightsOnInFE ? 2 : -1;
			break;

		case MenuID::Customize_Parts_Mirrors: // Mirror
			CarSlotID = CARSLOTID_LEFT_SIDE_MIRROR;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsMirrors;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsMirrors;
			break;

		case MenuID::Customize_Parts_Attachment0: // Attachment 1
			CarSlotID = CARSLOTID_ATTACHMENT0;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsAttachment0;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsAttachment0;
			break;

		case MenuID::Customize_Parts_Attachment1: // Attachment 2
			CarSlotID = CARSLOTID_ATTACHMENT1;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsAttachment1;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsAttachment1;
			break;

		case MenuID::Customize_Parts_Attachment2: // Attachment 3
			CarSlotID = CARSLOTID_ATTACHMENT2;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsAttachment2;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsAttachment2;
			break;

		case MenuID::Customize_Parts_Attachment3: // Attachment 4
			CarSlotID = CARSLOTID_ATTACHMENT3;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsAttachment3;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsAttachment3;
			break;

		case MenuID::Customize_Parts_Attachment4: // Attachment 5
			CarSlotID = CARSLOTID_ATTACHMENT4;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsAttachment4;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsAttachment4;
			break;

		case MenuID::Customize_Parts_Attachment5: // Attachment 6
			CarSlotID = CARSLOTID_ATTACHMENT5;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsAttachment5;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsAttachment5;
			break;

		case MenuID::Customize_Parts_Attachment6: // Attachment 7
			CarSlotID = CARSLOTID_ATTACHMENT6;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsAttachment6;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsAttachment6;
			break;

		case MenuID::Customize_Parts_Attachment7: // Attachment 8
			CarSlotID = CARSLOTID_ATTACHMENT7;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsAttachment7;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsAttachment7;
			break;

		case MenuID::Customize_Parts_Attachment8: // Attachment 9
			CarSlotID = CARSLOTID_ATTACHMENT8;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsAttachment8;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsAttachment8;
			break;

		case MenuID::Customize_Parts_Attachment9: // Attachment 10
			CarSlotID = CARSLOTID_ATTACHMENT9;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsAttachment9;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsAttachment9;
			break;

		case MenuID::Customize_Visual_WindowTint: // Window Tint
			CarSlotID = CARSLOTID_WINDOW_TINT;
			PartIconNormal = CarConfigs[CarTypeID].Icons.VisualWindowTint;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.VisualWindowTint;
			break;

		case MenuID::Customize_Visual_CustomGauges: // Custom Gauges

			if (*(bool*)_CustomizeParts_TexturePackLoaded) // 0x9B9EB0
			{
				CustomizeParts_ShowHudObjects(_CustomizeParts);
				cFEng_QueuePackageMessage(*(int**)cFEng_mInstance, 0x8CB81F09, _CustomizeParts->PackageFilename, 0);
			}
			else
			{
				cFEng_QueuePackageMessage(*(int**)cFEng_mInstance, 0x13FD3296, _CustomizeParts->PackageFilename, 0);
				CustomizeParts_LoadHudTextures(_CustomizeParts);
			}

			CarSlotID = CARSLOTID_CUSTOM_HUD;
			PartIconNormal = CustomizeIsInBackRoom() != 0
				? CarConfigs[CarTypeID].Icons.BackroomVisualCustomGauges
				: CarConfigs[CarTypeID].Icons.VisualCustomGauges;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.VisualCustomGauges;
			break;

		case MenuID::Customize_Visual_Driver: // Drivers
			CarSlotID = CARSLOTID_DRIVER;
			PartIconNormal = CarConfigs[CarTypeID].Icons.VisualDriver;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.VisualDriver;
			break;

		case MenuID::Customize_Visual_LicensePlate: // License Plates
			CarSlotID = CARSLOTID_LICENSE_PLATE;
			PartIconNormal = CarConfigs[CarTypeID].Icons.VisualLicensePlate;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.VisualLicensePlate;
			break;

		case MenuID::Customize_Visual_Tires: // Tires
			CarSlotID = CARSLOTID_UL_TIRE_TEXTURE;
			PartIconNormal = CarConfigs[CarTypeID].Icons.VisualTires;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.VisualTires;
			break;

		case MenuID::Customize_Visual_Neon: // Neon
			CarSlotID = CARSLOTID_UL_NEON;
			PartIconNormal = CarConfigs[CarTypeID].Icons.VisualNeon;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.VisualNeon;
			break;

		case 0x316: // Empty Slot
			CarSlotID = CARSLOTID_SPINNER;
			PartIconNormal = CT_bStringHash("VISUAL_PART_SPINNER");
			_CustomizeParts->DisplayHelper.TitleHash = CT_bStringHash("CO_SPINNER");
			break;

		case 0x317: // Empty Slot (no model)
			CarSlotID = CARSLOTID_CV;
			PartIconNormal = CT_bStringHash("VISUAL_PART_CV");
			_CustomizeParts->DisplayHelper.TitleHash = CT_bStringHash("CO_CV");
			break;

		case 0x318: // Empty Slot (no model)
			CarSlotID = CARSLOTID_WHEEL_MANUFACTURER;
			PartIconNormal = CT_bStringHash("VISUAL_PART_WHEEL_MANUFACTURER");
			_CustomizeParts->DisplayHelper.TitleHash = CT_bStringHash("CO_WHEEL_MANUFACTURER");
			break;

		case 0x319: // Empty Slot (no model)
			CarSlotID = CARSLOTID_MISC;
			PartIconNormal = CT_bStringHash("VISUAL_PART_MISC");
			_CustomizeParts->DisplayHelper.TitleHash = CT_bStringHash("CO_MISC");
			break;

		case MenuID::Customize_Parts_DamageFrontWindow: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_FRONT_WINDOW;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageFrontWindow;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageFrontWindow;
			break;

		case MenuID::Customize_Parts_DamageBody: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_BODY;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageBody;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageBody;
			break;

		case MenuID::Customize_Parts_DamageCopLights: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_COP_LIGHTS;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageCopLights;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageCopLights;
			break;

		case MenuID::Customize_Parts_DamageCopSpoiler: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_COP_SPOILER;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageCopSpoiler;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageCopSpoiler;
			break;

		case MenuID::Customize_Parts_DamageFrontWheel: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_FRONT_WHEEL;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageFrontWheel;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageFrontWheel;
			break;

		case MenuID::Customize_Parts_DamageLeftBrakelight: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_LEFT_BRAKELIGHT;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageLeftBrakelight;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageLeftBrakelight;
			break;

		case MenuID::Customize_Parts_DamageRightBrakelight: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_RIGHT_BRAKELIGHT;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageRightBrakelight;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageRightBrakelight;
			break;

		case MenuID::Customize_Parts_DamageLeftHeadlight: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_LEFT_HEADLIGHT;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageLeftHeadlight;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageLeftHeadlight;
			break;

		case MenuID::Customize_Parts_DamageRightHeadlight: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_RIGHT_HEADLIGHT;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageRightHeadlight;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageRightHeadlight;
			break;

		case MenuID::Customize_Parts_DamageHood: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_HOOD;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageHood;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageHood;
			break;

		case MenuID::Customize_Parts_DamageBushguard: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_BUSHGUARD;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageBushguard;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageBushguard;
			break;

		case MenuID::Customize_Parts_DamageFrontBumper: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_FRONT_BUMPER;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageFrontBumper;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageFrontBumper;
			break;

		case MenuID::Customize_Parts_DamageRightDoor: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_RIGHT_DOOR;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageRightDoor;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageRightDoor;
			break;

		case MenuID::Customize_Parts_DamageRightRearDoor: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_RIGHT_REAR_DOOR;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageRightRearDoor;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageRightRearDoor;
			break;

		case MenuID::Customize_Parts_DamageTrunk: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_TRUNK;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageTrunk;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageTrunk;
			break;

		case MenuID::Customize_Parts_DamageRearBumper: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_REAR_BUMPER;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageRearBumper;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageRearBumper;
			break;

		case MenuID::Customize_Parts_DamageRearLeftWindow: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_REAR_LEFT_WINDOW;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageRearLeftWindow;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageRearLeftWindow;
			break;

		case MenuID::Customize_Parts_DamageFrontLeftWindow: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_FRONT_LEFT_WINDOW;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageFrontLeftWindow;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageFrontLeftWindow;
			break;

		case MenuID::Customize_Parts_DamageFrontRightWindow: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_FRONT_RIGHT_WINDOW;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageFrontRightWindow;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageFrontRightWindow;
			break;

		case MenuID::Customize_Parts_DamageRearRightWindow: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_REAR_RIGHT_WINDOW;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageRearRightWindow;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageRearRightWindow;
			break;

		case MenuID::Customize_Parts_DamageLeftDoor: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_LEFT_DOOR;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageLeftDoor;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageLeftDoor;
			break;

		case MenuID::Customize_Parts_DamageLeftRearDoor: // Damage part
			CarSlotID = CARSLOTID_DAMAGE_LEFT_REAR_DOOR;
			PartIconNormal = CarConfigs[CarTypeID].Icons.PartsDamageLeftRearDoor;
			_CustomizeParts->DisplayHelper.TitleHash = CarConfigs[CarTypeID].Names.PartsDamageLeftRearDoor;
			break;
		}

		if (MenuID == MenuID::Customize_Visual_CustomGauges && TheTempColoredPart) TheActiveCarPart = TheTempColoredPart->ThePart;
		else TheActiveCarPart = (CarPart*)CarCustomizeManager_GetActivePartFromSlot(gCarCustomizeManager, CarSlotID);
	}

	if (CarSlotID != CARSLOTID_VINYL_LAYER0) PartCategory = 0; // VINYL_LAYER0

	CustomizePartsList.CarSlotID = CarSlotID;
	CustomizePartsList.PartCategory = PartCategory;
	CustomizePartsList.PartIconNormal = PartIconNormal;
	CustomizePartsList.PartIconCF = PartIconCF;
	CustomizePartsList.TheActiveCarPart = TheActiveCarPart;

	CustomizePartsFilter = PARTS_FILTER_NONE;
	CustomizePartsFilterSelectedIndex[PARTS_FILTER_NORMAL] = CustomizePartsFilterSelectedIndex[PARTS_FILTER_CARBON] = 0;
	CustomizationScreen_ResetEmptyList();
	if (CarSlotID == CARSLOTID_LICENSE_PLATE && FilterPlatesByInitials)
	{
		CustomizePartsFilter = PARTS_FILTER_INITIAL;
		int FromFilter = *(int*)_Showcase_FromFilter;
		if (FromFilter >= PART_INITIAL_ALL && FromFilter <= PART_INITIAL_END) PlateInitial = (BYTE)FromFilter; // Back from the showcase
		else if (TheActiveCarPart) PlateInitial = GetPartFilterInitial(TheActiveCarPart); // The letter of the installed plate
		else PlateInitial = FilterPlatesByInitials == 2 ? PART_INITIAL_ALL : PART_INITIAL_START;
		if (PlateInitial == PART_INITIAL_ALL && FilterPlatesByInitials != 2) PlateInitial = PART_INITIAL_START;
		*(int*)_Showcase_FromFilter = -1;
	}
	else if (CustomizeParts_SlotCanBeFiltered(CarSlotID) && CustomizeParts_ListHasCarbonFibre())
	{
		if (*(int*)_Showcase_FromFilter == PARTS_FILTER_NORMAL || *(int*)_Showcase_FromFilter == PARTS_FILTER_CARBON) // Back from the showcase
			CustomizePartsFilter = *(int*)_Showcase_FromFilter;
		else CustomizePartsFilter = CustomizeParts_IsCarbonFibre(TheActiveCarPart) ? PARTS_FILTER_CARBON : PARTS_FILTER_NORMAL;
		*(int*)_Showcase_FromFilter = -1;
	}

	CustomizeParts_BuildPartList(_CustomizeParts);
	(*(void(__thiscall**)(CustomizeParts*))((BYTE*)_CustomizeParts->vtable + 12))(_CustomizeParts);
}