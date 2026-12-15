#pragma once

#pragma pack(push, 1)

struct CustomizeHUDColor : CustomizationScreen
{
	bTList<HUDColorOption> ColorOptions; // 0x01BC
	HUDColorOption* SelectedColor; // 0x01C4
	FEObject* Cursor; // 0x01C8
	bool bTexturesNeedUnload; // 0x01CC
	char _pad1CD[0x3];
};
static_assert(sizeof(CustomizeHUDColor) == 0x1D0, "CustomizeHUDColor size");
static_assert(offsetof(CustomizeHUDColor, ColorOptions) == 0x1BC, "CustomizeHUDColor::ColorOptions");
static_assert(offsetof(CustomizeHUDColor, SelectedColor) == 0x1C4, "CustomizeHUDColor::SelectedColor");
static_assert(offsetof(CustomizeHUDColor, Cursor) == 0x1C8, "CustomizeHUDColor::Cursor");
static_assert(offsetof(CustomizeHUDColor, bTexturesNeedUnload) == 0x1CC, "CustomizeHUDColor::bTexturesNeedUnload");

#pragma pack(pop)
