#pragma once

#pragma pack(push, 1)

struct CustomizeCategoryScreen : IconScrollerMenu
{
	bool bBackingOut; // 0x0148
	char _pad149[0x3];
	char* BackToPkg; // 0x014C
	unsigned int Category; // 0x0150
	unsigned int FromCategory; // 0x0154
	CustomizeMeter HeatMeter; // 0x0158
};
static_assert(sizeof(CustomizeCategoryScreen) == 0x1A8, "CustomizeCategoryScreen size");
static_assert(offsetof(CustomizeCategoryScreen, bBackingOut) == 0x148, "CustomizeCategoryScreen::bBackingOut");
static_assert(offsetof(CustomizeCategoryScreen, BackToPkg) == 0x14C, "CustomizeCategoryScreen::BackToPkg");
static_assert(offsetof(CustomizeCategoryScreen, Category) == 0x150, "CustomizeCategoryScreen::Category");
static_assert(offsetof(CustomizeCategoryScreen, FromCategory) == 0x154, "CustomizeCategoryScreen::FromCategory");
static_assert(offsetof(CustomizeCategoryScreen, HeatMeter) == 0x158, "CustomizeCategoryScreen::HeatMeter");

#pragma pack(pop)
