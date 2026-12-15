#pragma once

#pragma pack(push, 1)

struct CustomizeSub : CustomizeCategoryScreen
{
	int InstalledPartOptionIndex; // 0x01A8
	int InCartPartOptionIndex; // 0x01AC
	unsigned int TitleHash; // 0x01B0
};
static_assert(sizeof(CustomizeSub) == 0x1B4, "CustomizeSub size");
static_assert(offsetof(CustomizeSub, InstalledPartOptionIndex) == 0x1A8, "CustomizeSub::InstalledPartOptionIndex");
static_assert(offsetof(CustomizeSub, InCartPartOptionIndex) == 0x1AC, "CustomizeSub::InCartPartOptionIndex");
static_assert(offsetof(CustomizeSub, TitleHash) == 0x1B0, "CustomizeSub::TitleHash");

#pragma pack(pop)
