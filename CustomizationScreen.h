#pragma once

#pragma pack(push, 1)

struct CustomizationScreen : IconScrollerMenu
{
	unsigned int Category; // 0x0148
	unsigned int FromCategory; // 0x014C
	CustomizePartOption* pReplacingOption; // 0x0150
	CustomizationScreenHelper DisplayHelper; // 0x0154
	bool bNeedsRefresh; // 0x01B4
	char _pad1B5[0x3];
	Timer ScrollTime; // 0x01B8
};
static_assert(sizeof(CustomizationScreen) == 0x1BC, "CustomizationScreen size");
static_assert(offsetof(CustomizationScreen, Category) == 0x148, "CustomizationScreen::Category");
static_assert(offsetof(CustomizationScreen, FromCategory) == 0x14C, "CustomizationScreen::FromCategory");
static_assert(offsetof(CustomizationScreen, pReplacingOption) == 0x150, "CustomizationScreen::pReplacingOption");
static_assert(offsetof(CustomizationScreen, DisplayHelper) == 0x154, "CustomizationScreen::DisplayHelper");
static_assert(offsetof(CustomizationScreen, bNeedsRefresh) == 0x1B4, "CustomizationScreen::bNeedsRefresh");
static_assert(offsetof(CustomizationScreen, ScrollTime) == 0x1B8, "CustomizationScreen::ScrollTime");

#pragma pack(pop)
