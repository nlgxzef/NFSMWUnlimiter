#include "stdio.h"
#include "InGameFunctions.h"
#include "CarCustomizeManager.h"
#include "Helpers.h"

// 0x7A65C0
char CustomizeMain_SetScreenNames()
{
	char result; // al

	result = CustomizeIsInBackRoom();
	if (result)
	{
		*(DWORD*)g_pCustomizeSubPkg = 0x89FA88;					// "CustomizeCategory_BACKROOM.fng"
		*(DWORD*)g_pCustomizeSubTopPkg = 0x89FA4C;				// "CustomizeGenericTop_BACKROOM.fng"
		*(DWORD*)g_pCustomizePartsPkg = 0x89F9D8;				// "CustomizeParts_BACKROOM.fng"
		*(DWORD*)g_pCustomizePerfPkg = 0x89F8AC;				// "CustomizePerformance_BACKROOM.fng"
		*(DWORD*)g_pCustomizeDecalsPkg = 0x89F960;				// "Decals_BACKROOM.fng"
		*(DWORD*)g_pCustomizePaintPkg = 0x89F934;				// "Paint_BACKROOM.fng"
		*(DWORD*)g_pCustomizeRimsPkg = 0x89F914;				// "Rims_BACKROOM.fng"
		*(DWORD*)g_pCustomizeHudColorPkg = 0x89F980;			// "CustomHUDColor_BACKROOM.fng"
		*(DWORD*)g_pCustomizeHudPkg = 0x89F9B0;					// "CustomHUD_BACKROOM.fng"
		*(DWORD*)g_pCustomizeSpoilerPkg = 0x89F8EC;				// "Spoilers_BACKROOM.fng"
		*(DWORD*)g_pCustomizeShoppingCartPkg = CarCustomizeManager_IsCareerMode() ? 0x89FA08 /* "ShoppingCart_BACKROOM.fng" */ : 0x89FA24 /* "ShoppingCart_QR.fng" */;
	}
	else
	{
		*(DWORD*)g_pCustomizeSubPkg = 0x89FAA8;					// "CustomizeCategory.fng"
		*(DWORD*)g_pCustomizeSubTopPkg = 0x89FA70;				// "CustomizeGenericTop.fng"
		*(DWORD*)g_pCustomizePartsPkg = 0x89F9F4;				// "CustomizeParts.fng"
		*(DWORD*)g_pCustomizePerfPkg = 0x89F8D0;				// "CustomizePerformance.fng"
		*(DWORD*)g_pCustomizeDecalsPkg = 0x89F974;				// "Decals.fng"
		*(DWORD*)g_pCustomizePaintPkg = 0x89F948;				// "Paint.fng"
		*(DWORD*)g_pCustomizeRimsPkg = 0x89F928;				// "Rims.fng"
		*(DWORD*)g_pCustomizeHudColorPkg = 0x89F99C;			// "CustomHUDColor.fng"
		*(DWORD*)g_pCustomizeHudPkg = 0x89F9C8;					// "CustomHUD.fng"
		*(DWORD*)g_pCustomizeSpoilerPkg = 0x89F904;				// "Spoilers.fng"
		*(DWORD*)g_pCustomizeShoppingCartPkg = CarCustomizeManager_IsCareerMode() ? 0x89FA38 /* "ShoppingCart.fng" */ : 0x89FA24 /* "ShoppingCart_QR.fng" */ ;
	}
	return result;
}

// 0x7B1226
void __declspec(naked) CustomizeMain_RefreshHeader_MyCarsBackroomWidgetCodeCave()
{
	_asm
	{
		cmp byte ptr ds : [eax]cFrontendDatabase.FEGameMode,0x20 // In My cars (eax = FEDatabase)
		jne originalcode
		call CustomizeIsInBackRoom
		test al, al
		jz loc_7B125F // Show backroom widget

		originalcode:
			mov al, byte ptr ds: [g_bTestCareerCustomization]
			push 0x7B122B
			retn

		loc_7B125F:
			push 0x7B125F
			retn
	}
}

// 0x7BFE2F
void __declspec(naked) CustomizeMain_NotificationMessage_MyCarsBackroomEscCodeCave()
{
	_asm
	{
		call CustomizeIsInBackRoom
		test al,al
		jnz loc_7BFFE2 // Switch rooms

		call CarCustomizeManager_IsCareerMode
		test al, al
		jz loc_7BFEC2 // Career Mode

		caveexit:
			push 0x7BFE4C
			retn

		loc_7BFEC2 :
			push 0x7BFEC2
			retn

		loc_7BFFE2 :
			push 0x7BFFE2
			retn
	}
}

// 0x7BFCC2
void __declspec(naked) CustomizeMain_SwitchRooms_MyCarsBackroomRoomChangeCodeCave()
{
	_asm
	{
		call cFEng_QueuePackageMessage
		call CarCustomizeManager_IsCareerMode
		test al, al
		jnz CareerMode

		MyCars:
			push 1
			jmp caveexit

		CareerMode:
			push 3
			jmp caveexit

		caveexit:
			push 0x7BFCC9
			retn
	}
}

// 0x7A60F0
void __declspec(naked) CustomizeShoppingCart_ExitShoppingCart_MyCarsBackroomRoomChangeCodeCave()
{
	_asm
	{
		add esp,4
		call CarCustomizeManager_IsCareerMode
		test al,al
		jnz CareerMode

		MyCars :
			push 1
			jmp caveexit

		CareerMode :
			push 3
			jmp caveexit

		caveexit :
			push 0x7A60F5
			retn
	}
}

void __fastcall CustomizeMain_BuildOptionsList(CustomizeMain* _CustomizeMain, void* EDX_Unused)
{
	// Fix camera angle variable
	GarageMainScreen* TheGarageMainScreen = (GarageMainScreen*)GarageMainScreen_GetInstance();
	if (TheGarageMainScreen) TheGarageMainScreen->mCustomizationCategory = 0;
	
	// Get CarType Info
	FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
	int CarTypeID = FECarRecord_GetType(TheFECarRecord);
	sprintf(CarTypeName, GetCarTypeName(CarTypeID));

	if (IsMenuEmpty_CustomizeMain(CarTypeID)) // Throw an error and add a dummy option if the menu is empty
	{
		CustomizeCategoryScreen_AddCustomOption(_CustomizeMain, _CustomizeMain->PackageFilename,
			CT_bStringHash("BROWSER_NOT_APPLICABLE"),
			CT_bStringHash("NOT_APPLICABLE"),
			0);

		DialogInterface_ShowOk(_CustomizeMain->PackageFilename, "", 1, CT_bStringHash("CUSTOMIZE_NO_OPTIONS"));
	}
		

	if (CustomizeIsInBackRoom())
	{
		if (!HPCCompatibility)
		{
			if (CarConfigs[CarTypeID].Category.Parts && !IsMenuEmpty_PartsBackroom(CarTypeID))
			CustomizeCategoryScreen_AddCustomOption(_CustomizeMain, *(char**)g_pCustomizeSubPkg,
				CarConfigs[CarTypeID].Icons.BackroomParts,
				CarConfigs[CarTypeID].Names.Parts,
				MenuID::CustomizeCategory_Parts); // Body Backroom

			if (CarConfigs[CarTypeID].Category.Performance && !IsMenuEmpty_Performance(CarTypeID))
			CustomizeCategoryScreen_AddCustomOption(_CustomizeMain, *(char**)g_pCustomizeSubPkg,
				CarConfigs[CarTypeID].Icons.BackroomPerformance,
				CarConfigs[CarTypeID].Names.Performance,
				MenuID::CustomizeCategory_Performance); // Performance Backroom
		}
		if (CarConfigs[CarTypeID].Category.Visual && !IsMenuEmpty_VisualBackroom(CarTypeID))
		CustomizeCategoryScreen_AddCustomOption(_CustomizeMain, *(char**)g_pCustomizeSubPkg,
			CarConfigs[CarTypeID].Icons.BackroomVisual,
			CarConfigs[CarTypeID].Names.Visual,
			MenuID::CustomizeCategory_Visual); // Visuals Backroom
	}
	else
	{
		if (!HPCCompatibility)
		{
			if (CarConfigs[CarTypeID].Category.Parts && !IsMenuEmpty_Parts(CarTypeID))
			CustomizeCategoryScreen_AddCustomOption(_CustomizeMain, *(char**)g_pCustomizeSubPkg,
				CarConfigs[CarTypeID].Icons.Parts,
				CarConfigs[CarTypeID].Names.Parts,
				MenuID::CustomizeCategory_Parts); // Body

			if (CarConfigs[CarTypeID].Category.Performance && !IsMenuEmpty_Performance(CarTypeID))
			_CustomizeMain->iPerfIndex = CustomizeCategoryScreen_AddCustomOption(_CustomizeMain, *(char**)g_pCustomizeSubPkg,
				CarConfigs[CarTypeID].Icons.Performance,
				CarConfigs[CarTypeID].Names.Performance,
				MenuID::CustomizeCategory_Performance); // Performance
		}
		if (CarConfigs[CarTypeID].Category.Visual && !IsMenuEmpty_Visual(CarTypeID))
		CustomizeCategoryScreen_AddCustomOption(_CustomizeMain, *(char**)g_pCustomizeSubPkg,
			CarConfigs[CarTypeID].Icons.Visual,
			CarConfigs[CarTypeID].Names.Visual,
			MenuID::CustomizeCategory_Visual); // Visuals
	}
}

void __fastcall CustomizeMain_SwitchRooms(CustomizeMain* _CustomizeMain, void* EDX_Unused)
{
	bool InBackroom; // bl
	IconScroller* TheIconScroller; // esi
	int CurrIndex; // ebp
	DWORD* TheFEManager; // eax
	int GarageType; // [esp-4h] [ebp-18h]

	InBackroom = CustomizeIsInBackRoom() == 0;
	CustomizeSetInBackRoom(InBackroom);
	CustomizeMain_SetTitle(_CustomizeMain, InBackroom);
	TheIconScroller = &_CustomizeMain->Options;
	
	CurrIndex = _CustomizeMain->Options.pCurrentNode ? (*(int(__thiscall**)(DWORD*, DWORD))((BYTE*)TheIconScroller->vtable + 36))((DWORD*)&_CustomizeMain->Options, (DWORD)_CustomizeMain->Options.pCurrentNode) : 0; // IconScroller::GetOptionIndex
	
	cFEng_QueuePackageMessage(*(int**)cFEng_mInstance, InBackroom ? 0xA1CAFF8D : 0x5C01C5, _CustomizeMain->PackageFilename, 0);

	if (InBackroom) GarageType = 4;
	else
	{
		cFEng_QueuePackageMessage(*(int**)cFEng_mInstance, 0x5C01C5, _CustomizeMain->PackageFilename, 0);
		GarageType = CarCustomizeManager_IsCareerMode_CheckTCC() ? 3 : 1;
	}

	TheFEManager = FEManager_Get();
	FEManager_SetGarageType(TheFEManager, GarageType);
	CustomizeMain_SetScreenNames();
	(*(void(__thiscall**)(DWORD*))((BYTE*)TheIconScroller->vtable + 12))((DWORD*)&_CustomizeMain->Options); // IconScroller::RemoveAll
	(*(void(__thiscall**)(DWORD*))((BYTE*)TheIconScroller->vtable + 60))((DWORD*)&_CustomizeMain->Options); // IconScroller::AddInitialBookEnds
	CustomizeMain_BuildOptionsList(_CustomizeMain, EDX_Unused);
	if (_CustomizeMain->bFadeInIconsImmediately)
	{
		_CustomizeMain->Options.bDelayUpdate = 0;
		_CustomizeMain->Options.bFadingIn = 1;
		_CustomizeMain->Options.bFadingOut = 0;
		_CustomizeMain->Options.fCurFadeTime = 0.0f;
	}
	(*(void(__thiscall**)(DWORD*, int))((BYTE*)TheIconScroller->vtable + 64))((DWORD*)&_CustomizeMain->Options, CurrIndex); // IconScroller::SetInitialPos
	(*(void(__thiscall**)(DWORD*))((BYTE*)_CustomizeMain->vtable + 12))((DWORD*)_CustomizeMain); // CustomizeMain::RefreshHeader
}

void __fastcall CustomizeMain_NotificationMessage(CustomizeMain* _CustomizeMain, void* EDX_Unused, DWORD Message, FEObject* FEObject, DWORD param1, DWORD param2)
{
	int NumMarkers; // eax
	int JoyPort; // al

	GarageMainScreen* TheGarageMainScreen = (GarageMainScreen*)FEngFindScreen("GarageMain.fng");
	cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
	bool IsInCareerMode = CarCustomizeManager_IsCareerMode_CheckTCC();
	MemoryCard* MemoryCard_s_pThis = *(MemoryCard**)_MemoryCard_s_pThis;

	if (!CustomizeIsInBackRoom() || Message != 0x911AB364) CustomizeCategoryScreen_NotificationMessage(_CustomizeMain, Message, FEObject, param1, param2);

	switch (Message)
	{
	case 0x911AB364: // PAD_BACK
		if (CustomizeIsInBackRoom())
		{
			CustomizeMain_SwitchRooms(_CustomizeMain, EDX_Unused);
		}
		else
		{
			cFEng_QueuePackageMessage(*(int**)cFEng_mInstance, 0x6D5D86A1, _CustomizeMain->PackageFilename, 0);
			if (IsInCareerMode) // Is Career Mode
			{
				if (TheGarageMainScreen) TheGarageMainScreen->mCustomizationCategory = -1;
				JoyPort = FEngMapJoyParamToJoyport(param1);
				cFrontendDatabase_SetPlayersJoystickPort(FEDatabase, 0, JoyPort);
				if (!cFrontendDatabase_IsCarStableDirty(FEDatabase))
					MemoryCard_s_pThis->m_bCancelNextAutoSave = 1;
				*(int*)_CarViewer_haveLoadedOnce = 0;
				RaceStarter_StartCareerFreeRoam();
			}
			CarCustomizeManager_RelinquishControl(gCarCustomizeManager);
		}
		break;

	case 0x1265ECE9:
		GarageMainScreen_UpdateCurrentCameraView(TheGarageMainScreen, 0);
		cFEng_QueuePackageMessage(*(int**)cFEng_mInstance, CustomizeIsInBackRoom() ? 0xA1CAFF8D : 0x5C01C5, _CustomizeMain->PackageFilename, 0);
		break;

	case 0x34DC1BEC: // OK to MISSING_PARTS_MARKER dialog
		if (CarCustomizeManager_CanEnterBackroom())
		{
			NumMarkers = FEMarkerManager_GetNumCustomizeMarkers(gFEMarkerManager);
			if (NumMarkers > (unsigned int)_CustomizeMain->invalidMarkers) /* unsigned compare as in the original DWORD access */ CustomizeMain_SwitchRooms(_CustomizeMain, EDX_Unused);
			_CustomizeMain->invalidMarkers = 0;
		}
		break;

	case 0xC519BFC4: // PAD_BUTTON5
		if (CarCustomizeManager_CanEnterBackroom())
		{
			_CustomizeMain->invalidMarkers = 0;
			if (FEMarkerManager_IsMarkerAvailable(gFEMarkerManager, 4, 0) && !CarCustomizeManager_CanInstallJunkman(gCarCustomizeManager, 5))
			{
				++_CustomizeMain->invalidMarkers;
			}
			if (FEMarkerManager_IsMarkerAvailable(gFEMarkerManager, 3, 0) && !CarCustomizeManager_CanInstallJunkman(gCarCustomizeManager, 6))
			{
				++_CustomizeMain->invalidMarkers;
			}
			if ((unsigned int)_CustomizeMain->invalidMarkers > 0)
			{
				DialogInterface_ShowOneButton(_CustomizeMain->PackageFilename, "", 2, 0x417B2601, 0x34DC1BEC, 0x3B3E83); // COMMON_OK, 0x34DC1BEC (OK message??), MISSING_PARTS_MARKER
				return;
			}
			CustomizeMain_SwitchRooms(_CustomizeMain, EDX_Unused);
		}
		break;
	}
}

void __fastcall CustomizeMain_RefreshHeader(CustomizeMain* _CustomizeMain, void* EDX_Unused)
{
	CustomizeCategoryScreen_RefreshHeader(_CustomizeMain);

	FEObject* BackroomGroup = FEngFindObject(_CustomizeMain->PackageFilename, 0xDC6EE739); // BACKROOM_GROUP

	if (CarCustomizeManager_CanEnterBackroom()) FEngSetVisible(BackroomGroup);
	else FEngSetInvisible(BackroomGroup);
	
	CustomizeMainOption* v4 = (CustomizeMainOption*)_CustomizeMain->Options.pCurrentNode;
	if (v4) CarCustomizeManager_IsCategoryNew(gCarCustomizeManager, EDX_Unused, (WORD)v4->Category);
}