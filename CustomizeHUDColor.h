#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

int CustomizeHUDColor_NumColors = 10;
int CustomizeHUDColor_ColorStartIndex = 1;
int CustomizeHUDColor_ColorEndIndex = 10;

int __fastcall CustomizeHUDColor_GetSelectedColorIndex(CustomizeHUDColor* _CustomizeHUDColor, void* EDX_Unused)
{
	HUDColorOption* CurrItem = _CustomizeHUDColor->SelectedColor;
	HUDColorOption* ListItem = _CustomizeHUDColor->ColorOptions.GetHead();
	int Index = 1;

	while (ListItem != _CustomizeHUDColor->ColorOptions.GetTail())
	{
		if (CurrItem == ListItem) break; // found

		ListItem = (HUDColorOption*)ListItem->GetNext(); // Next
		Index++;
	}

	return Index;
}

HUDColorOption* __fastcall CustomizeHUDColor_GetColorOptionAt(CustomizeHUDColor* _CustomizeHUDColor, void* EDX_Unused, int Index)
{
	HUDColorOption* ListItem = _CustomizeHUDColor->ColorOptions.GetHead();
	int i = 1;

	while (ListItem != _CustomizeHUDColor->ColorOptions.GetTail())
	{
		if (i == Index) break; // found

		ListItem = (HUDColorOption*)ListItem->GetNext(); // Next
		i++;
	}

	if (i < Index) return 0; // not found, index out of bounds or something

	return ListItem;
}

int __fastcall CustomizeHUDColor_GetNumColors(CustomizeHUDColor* _CustomizeHUDColor, void* EDX_Unused)
{
	HUDColorOption* CurrItem = _CustomizeHUDColor->SelectedColor;
	HUDColorOption* ListItem = _CustomizeHUDColor->ColorOptions.GetHead();
	int Num = 1;

	while (ListItem != _CustomizeHUDColor->ColorOptions.GetTail())
	{
		ListItem = (HUDColorOption*)ListItem->GetNext(); // Next
		Num++;
	}

	return Num;
}

void __fastcall CustomizeHUDColor_RefreshColors(CustomizeHUDColor* _CustomizeHUDColor, void* EDX_Unused)
{
	char ColorObjNameBuf[16];
	FEObject* ColorObj;
	HUDColorOption* ColorOption;

	HUDColorOption* CurrItem = _CustomizeHUDColor->SelectedColor;
	SelectablePart* CurrItemSelectablePart = CurrItem->ThePart;

	for (int i = 1; i <= 10; i++)
	{
		sprintf(ColorObjNameBuf, "COLOR_%d", i);

		ColorOption = CustomizeHUDColor_GetColorOptionAt(_CustomizeHUDColor, EDX_Unused, CustomizeHUDColor_ColorStartIndex + i - 1);
		ColorObj = FEngFindObject(_CustomizeHUDColor->PackageFilename, bStringHash(ColorObjNameBuf));
		if (ColorOption)
		{
			IconOption_SetFEngObject(ColorOption, ColorObj);
			FEngSetColor_obj(ColorObj, ColorOption->color); // New color
		}
		else FEngSetColor_obj(ColorObj, 0); // New color
		FEngSetScript_obj(ColorObj, 0x7AB5521A, 1); // UNHIGHLIGHT
	}
}

void __fastcall CustomizeHUDColor_ScrollIndexes(CustomizeHUDColor* _CustomizeHUDColor, void* EDX_Unused, int Direction)
{
	int CurrColor = CustomizeHUDColor_GetSelectedColorIndex(_CustomizeHUDColor, EDX_Unused);

	if (Direction == -1) // Up
	{
		if (CurrColor < CustomizeHUDColor_ColorStartIndex)
		{
			CustomizeHUDColor_ColorStartIndex--;
			CustomizeHUDColor_ColorEndIndex--;
		}
		else if (CurrColor > CustomizeHUDColor_ColorEndIndex) // Jumps
		{
			CustomizeHUDColor_ColorEndIndex = CustomizeHUDColor_NumColors;
			CustomizeHUDColor_ColorStartIndex = CustomizeHUDColor_NumColors > 10 ? (CustomizeHUDColor_ColorEndIndex - 9) : 1;
		}

	}
	else if (Direction == 1) // Down
	{
		if (CurrColor > CustomizeHUDColor_ColorEndIndex)
		{
			CustomizeHUDColor_ColorStartIndex++;
			CustomizeHUDColor_ColorEndIndex++;
		}
		else if (CurrColor < CustomizeHUDColor_ColorStartIndex) // Jumps
		{
			CustomizeHUDColor_ColorStartIndex = 1;
			CustomizeHUDColor_ColorEndIndex = CustomizeHUDColor_NumColors > 10 ? (CustomizeHUDColor_ColorStartIndex + 9) : CustomizeHUDColor_NumColors;
		}
	}
}

void __fastcall CustomizeHUDColor_ScrollColors(CustomizeHUDColor* _CustomizeHUDColor, void* EDX_Unused, int Direction)
{
	HUDColorOption* CurrItem = _CustomizeHUDColor->SelectedColor;
	HUDColorOption* NewItem = CurrItem;
	bNode* NewNode;
	float x, y;

	if (Direction == -1) // Up
	{
		NewNode = CurrItem->Prev; // Previous
		if (NewNode == &_CustomizeHUDColor->ColorOptions.HeadNode) NewNode = _CustomizeHUDColor->ColorOptions.HeadNode.Prev; // If first, jump to last
		NewItem = (HUDColorOption*)NewNode; // back to vtable (null stays null)
	}
	else if (Direction == 1) // Down
	{
		NewNode = CurrItem->Next; // Next
		if (NewNode == &_CustomizeHUDColor->ColorOptions.HeadNode) NewNode = _CustomizeHUDColor->ColorOptions.HeadNode.Next; // If last, jump to first
		NewItem = (HUDColorOption*)NewNode; // back to vtable (null stays null)
	}

	_CustomizeHUDColor->SelectedColor = NewItem;

	if (NewItem && NewItem != CurrItem)
	{
		((HUDLayerOption*)_CustomizeHUDColor->Options.pCurrentNode)->SelectedPart = NewItem->ThePart; // CurrentLayer SelectablePart = NewItem SelectablePart

		CustomizeHUDColor_ScrollIndexes(_CustomizeHUDColor, EDX_Unused, Direction);
		CustomizeHUDColor_RefreshColors(_CustomizeHUDColor, EDX_Unused);

		FEngSetScript_obj(NewItem->FEngObject, 0x249DB7B7, 1); // HIGHLIGHT
		FEngGetTopLeft_obj(NewItem->FEngObject, &x, &y);
		y += *(float*)0x8B7A78; // 56
		x += *(float*)0x8B7A74; // 69
		FEngSetTopLeft_obj(_CustomizeHUDColor->Cursor, x, y); // Highlight obj pos
		
		(*(void(__thiscall**)(DWORD*))((BYTE*)_CustomizeHUDColor->vtable + 12))((DWORD*)_CustomizeHUDColor); // RefreshHeader
	}
}

void __fastcall CustomizeHUDColor_RefreshHeader(CustomizeHUDColor* _CustomizeHUDColor, void* EDX_Unused)
{
	CustomizationScreen_RefreshHeader(_CustomizeHUDColor);
	HUDColorOption* CurrItem = _CustomizeHUDColor->SelectedColor;
	SelectablePart* CurrItemSelectablePart = CurrItem->ThePart;
	DWORD ItemColor = CurrItem->color;
	FEObject* ObjToColor;

	switch (CurrItemSelectablePart->CarSlotID) // CarSlotID
	{
		case CARSLOTID_HUD_BACKING_COLOUR:
			ObjToColor = FEngFindObject(_CustomizeHUDColor->PackageFilename, 0x5D19F25); // TAC_FILL_00.tga
			FEngSetColor_obj(ObjToColor, ItemColor);
			break;

		case CARSLOTID_HUD_NEEDLE_COLOUR:
			ObjToColor = FEngFindObject(_CustomizeHUDColor->PackageFilename, 0xD312F0CB); // RPM_NEEDLE.tga
			FEngSetColor_obj(ObjToColor, ItemColor);
			ObjToColor = FEngFindObject(_CustomizeHUDColor->PackageFilename, 0x8FE2A217); // TURBO_NEEDLE.tga
			FEngSetColor_obj(ObjToColor, ItemColor);
			break;

		case CARSLOTID_HUD_CHARACTER_COLOUR:
			ObjToColor = FEngFindObject(_CustomizeHUDColor->PackageFilename, 0xC0721EB9); // 7500_LINES_00.tga
			FEngSetColor_obj(ObjToColor, ItemColor);
			ObjToColor = FEngFindObject(_CustomizeHUDColor->PackageFilename, 0xC62AD685); // TURBO_LINES
			FEngSetColor_obj(ObjToColor, ItemColor);
			ObjToColor = FEngFindObject(_CustomizeHUDColor->PackageFilename, 0xB8F1F802); // "KM/H"
			FEngSetColor_obj(ObjToColor, ItemColor);
			break;
	}
}

void __fastcall CustomizeHUDColor_BuildColorOptions_Hook(CustomizeHUDColor* _CustomizeHUDColor, void* EDX_Unused)
{
	CustomizeHUDColor_BuildColorOptions_Game(_CustomizeHUDColor);

	float x, y;

	int CurrColor = CustomizeHUDColor_GetSelectedColorIndex(_CustomizeHUDColor, EDX_Unused);

	CustomizeHUDColor_NumColors = CustomizeHUDColor_GetNumColors(_CustomizeHUDColor, EDX_Unused);

	if (CurrColor > 10)
	{
		CustomizeHUDColor_ColorEndIndex = CurrColor;
		CustomizeHUDColor_ColorStartIndex = CurrColor - 9;
	}
	else
	{
		CustomizeHUDColor_ColorStartIndex = 1;
		CustomizeHUDColor_ColorEndIndex = CustomizeHUDColor_NumColors > 10 ? (CustomizeHUDColor_ColorStartIndex + 9) : CustomizeHUDColor_NumColors;
	}

	CustomizeHUDColor_RefreshColors(_CustomizeHUDColor, EDX_Unused);

	HUDColorOption* CurrItem = _CustomizeHUDColor->SelectedColor;
	FEngSetScript_obj(CurrItem->FEngObject, 0x249DB7B7, 1); // HIGHLIGHT
	FEngGetTopLeft_obj(CurrItem->FEngObject, &x, &y);
	y += *(float*)0x8B7A78; // 56
	x += *(float*)0x8B7A74; // 69
	FEngSetTopLeft_obj(_CustomizeHUDColor->Cursor, x, y); // Highlight obj pos
}