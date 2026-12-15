#pragma once

#pragma pack(push, 1)

struct CustomizeSpoiler : CustomizationScreen
{
	int TheFilter; // 0x01BC
	unsigned int SelectedIndex[4]; // 0x01C0
};
static_assert(sizeof(CustomizeSpoiler) == 0x1D0, "CustomizeSpoiler size");
static_assert(offsetof(CustomizeSpoiler, TheFilter) == 0x1BC, "CustomizeSpoiler::TheFilter");
static_assert(offsetof(CustomizeSpoiler, SelectedIndex) == 0x1C0, "CustomizeSpoiler::SelectedIndex");

#pragma pack(pop)
