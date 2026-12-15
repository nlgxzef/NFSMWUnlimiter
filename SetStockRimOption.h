#pragma once
#include "stdio.h"
#include "InGameFunctions.h"

void __fastcall SetStockRimOption_React(SetStockPartOption* _SetStockPartOption, void* EDX_Unused, const char* a4, unsigned int MessageHash, DWORD* FEObject, unsigned int param1, unsigned int param2)
{
	SelectablePart* TheSelectablePart; // eax

	TheSelectablePart = _SetStockPartOption->StockPart;
	if ((TheSelectablePart->PartState & 0xF0) != 16 )
	{
        switch (RimsToCustomize)
        {
        case -1: // Rear
            TheSelectablePart->CarSlotID = CARSLOTID_REAR_WHEEL;
            CarCustomizeManager_AddToCart(gCarCustomizeManager, TheSelectablePart);
            break;
        case 0: // All
        default:
            CarCustomizeManager_AddToCart(gCarCustomizeManager, TheSelectablePart);
            TheSelectablePart->CarSlotID = CARSLOTID_REAR_WHEEL;
            CarCustomizeManager_AddToCart(gCarCustomizeManager, TheSelectablePart);
            break;
        case 1: // Front
            CarCustomizeManager_AddToCart(gCarCustomizeManager, TheSelectablePart);
            break;
        }

		_SetStockPartOption->StockPart->PartState = (eCustomizePartState)(_SetStockPartOption->StockPart->PartState & 0xF | 0x20);
	}
}

DWORD SetStockRimOption_vTable[] =
{
	0x7AA0D0,			// SetStockPartOption_dtor
	(DWORD)&SetStockRimOption_React,	// React
	0x7AA0C0			// SetStockPartOption::IsStockOption
};