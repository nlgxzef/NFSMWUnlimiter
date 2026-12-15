#include "stdio.h"
#include "InGameFunctions.h"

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
		break;
	}
}

void __fastcall CustomizeParts_RefreshHeader(CustomizeParts* _CustomizeParts, void* EDX_Unused)
{
	SelectablePart* SelectedPart;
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
		FEngSetInvisible(FEngFindObject(_CustomizeParts->PackageFilename, 0x53639A10)); // Switcher
		FEngSetInvisible(FEngFindObject(_CustomizeParts->PackageFilename, 0x2C3CC2D3)); // bg
	}

	CustomizationScreen_RefreshHeader(_CustomizeParts);

	if (bList_TraversebList(&_CustomizeParts->Options.Options, 0) == _CustomizeParts->Options.iNumBookEnds)
	{
		FEngSetInvisible(FEngFindObject(_CustomizeParts->PackageFilename, 0x8D1559A4)); // Career Part Price Group
		FEngSetInvisible(FEngFindObject(_CustomizeParts->PackageFilename, 0x5E7B09C9)); // Part Name??
		FEngSetInvisible(FEngFindObject(_CustomizeParts->PackageFilename, 0xF2492598)); // Heat Level Group
	}
	else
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

void __fastcall CustomizeParts_Setup(CustomizeParts* _CustomizeParts, void* EDX_Unused)
{
	DWORD MenuID = _CustomizeParts->Category;
	DWORD PartIconNormal = 0, PartIconCF = 0, PartIconCustom = 0;
	int CarSlotID = CARSLOTID_MODEL_FIRST;
	int PartCategory = 0;
	bTList<SelectablePart> SelectablePartsList;
	CarPart* TheActiveCarPart;
	SelectablePart* TheSelectablePart;
	DWORD UnlockHash;
	DWORD PartName;
	bool IsLocked;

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
		}

		if (MenuID == MenuID::Customize_Visual_CustomGauges && TheTempColoredPart) TheActiveCarPart = TheTempColoredPart->ThePart;
		else TheActiveCarPart = (CarPart*)CarCustomizeManager_GetActivePartFromSlot(gCarCustomizeManager, CarSlotID);
	}

AddToList:
	// The list is initialized empty by its constructor
	//v31 = 0;

	if (CarSlotID != CARSLOTID_VINYL_LAYER0) PartCategory = 0; // VINYL_LAYER0

	CarCustomizeManager_GetCarPartList_Game(gCarCustomizeManager, CarSlotID, &SelectablePartsList, PartCategory); // Read parts into the list

	int v28 = 0;
	int a8 = 1;
	DWORD NewPartIcon = PartIconNormal;

	while (!SelectablePartsList.IsEmpty())
	{
		TheSelectablePart = SelectablePartsList.RemoveHead();
		UnlockHash = CarCustomizeManager_GetUnlockHash_CarPart(gCarCustomizeManager, TheSelectablePart->ThePart, _CustomizeParts->Category, TheSelectablePart->UpgradeLevel);

		if (CarSlotID == CARSLOTID_VINYL_LAYER0 // VINYL_LAYER0
			&& (TheSelectablePart->ThePart->GroupNumber_UpgradeLevel & 0x1F) != PartCategory)
		{
			delete TheSelectablePart; // Not in this vinyl group, free it (game's virtual deleting destructor)
			continue;
		}

		// Choose Part Icon
		PartIconCustom = CarPart_GetAppliedAttributeIParam(TheSelectablePart->ThePart, CT_bStringHash("TEXTUREHASH"), 0);
		if (PartIconCustom) NewPartIcon = PartIconCustom;
		else if (CarPart_GetAppliedAttributeIParam(TheSelectablePart->ThePart, CT_bStringHash("CARBONFIBRE"), 0) && PartIconCF) NewPartIcon = PartIconCF;
		else NewPartIcon = PartIconNormal;
	
		PartName = TheSelectablePart->ThePart->GroupNumber_UpgradeLevel >> 5;
		IsLocked = CarCustomizeManager_IsPartLocked(gCarCustomizeManager, EDX_Unused, TheSelectablePart, 0);
		CustomizationScreen_AddPartOption(_CustomizeParts, TheSelectablePart, NewPartIcon, PartName, 0, UnlockHash, IsLocked); // the option takes ownership of the part

		if (TheActiveCarPart && TheSelectablePart->ThePart == TheActiveCarPart) v28 = a8;
		a8++;
	}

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
	(*(void(__thiscall**)(CustomizeParts*))((BYTE*)_CustomizeParts->vtable + 12))(_CustomizeParts);
	//v31 = -1;
	SelectablePartsList.DeleteAllElements(); // already drained above; same as the game's ~bTList<SelectablePart> (0x7B3F00)
}