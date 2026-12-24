#pragma once
#include "stdio.h"
#include "InGameFunctions.h"

// The game only puts a stock option's part in the cart: the car showed it after the menu was opened again, and there was no sound.
// Also for a part that's installed already: the menu takes the part of that slot out of the cart then.
void RimOption_ShowResult(SelectablePart* TheSelectablePart, bool Installed)
{
	if (RimsToCustomize != -1) CarCustomizeManager_PreviewPart(gCarCustomizeManager, CARSLOTID_FRONT_WHEEL, TheSelectablePart->ThePart);
	if (RimsToCustomize != 1) CarCustomizeManager_PreviewPart(gCarCustomizeManager, CARSLOTID_REAR_WHEEL, TheSelectablePart->ThePart);

	EAXSound_PlayUISoundFX(*(void**)_g_pEAXSound, Installed ? UISND_COMMON_WRONG : UISND_COMMON_SELECT); // As CustomizationScreen::PlayInstalled
}

void __fastcall SetStockRimOption_React(SetStockPartOption* _SetStockPartOption, void* EDX_Unused, const char* a4, unsigned int MessageHash, DWORD* FEObject, unsigned int param1, unsigned int param2)
{
	SelectablePart* TheSelectablePart = _SetStockPartOption->StockPart;
	if (!TheSelectablePart) return;

	bool Installed = (TheSelectablePart->PartState & 0xF0) == 16; // Only checked for one slot: the front, or the rear when customizing only that
	if (!Installed) CarCustomizeManager_AddToCart(gCarCustomizeManager, TheSelectablePart);

	if (RimsToCustomize == 0) // All: the rear, too
	{
		CarPart* InstalledRear = CarCustomizeManager_GetInstalledCarPart(gCarCustomizeManager, CARSLOTID_REAR_WHEEL);
		if (InstalledRear == TheSelectablePart->ThePart || (Installed && !InstalledRear)) // An empty rear slot follows the front
		{
			ShoppingCartItem* RearCartItem = (ShoppingCartItem*)CarCustomizeManager_IsPartTypeInCart_ID(gCarCustomizeManager, CARSLOTID_REAR_WHEEL);
			if (RearCartItem) CarCustomizeManager_RemoveFromCart(gCarCustomizeManager, RearCartItem);
		}
		else
		{
			TheSelectablePart->CarSlotID = CARSLOTID_REAR_WHEEL; // AddToCart copies the part
			CarCustomizeManager_AddToCart(gCarCustomizeManager, TheSelectablePart);
			TheSelectablePart->CarSlotID = CARSLOTID_FRONT_WHEEL;
		}
	}

	RimOption_ShowResult(TheSelectablePart, Installed);
	if (!Installed) TheSelectablePart->PartState = (eCustomizePartState)(TheSelectablePart->PartState & 0xF | 0x20);
}

DWORD SetStockRimOption_vTable[] =
{
	0x7AA0D0,			// SetStockPartOption_dtor
	(DWORD)&SetStockRimOption_React,	// React
	0x7AA0C0			// SetStockPartOption::IsStockOption
};

// "Same as front" (rear rims) / "Same as rear" (front rims): a stock-style option whose part is the other side's rim
void __fastcall SameAsRimOption_React(SetStockPartOption* _SetStockPartOption, void* EDX_Unused, const char* a4, unsigned int MessageHash, DWORD* FEObject, unsigned int param1, unsigned int param2)
{
	SelectablePart* TheSelectablePart = _SetStockPartOption->StockPart;
	if (!TheSelectablePart) return;

	bool Installed = (TheSelectablePart->PartState & 0xF0) == 16;
	if (!Installed)
	{
		CarCustomizeManager_AddToCart(gCarCustomizeManager, TheSelectablePart); // Replaces the slot's cart item
		TheSelectablePart->PartState = (eCustomizePartState)(TheSelectablePart->PartState & 0xF | 0x20);
	}
	RimOption_ShowResult(TheSelectablePart, Installed);
}

DWORD SameAsRimOption_vTable[] =
{
	0x7AA0D0,			// SetStockPartOption_dtor
	(DWORD)&SameAsRimOption_React,	// React
	0x7AA0C0			// SetStockPartOption::IsStockOption
};
