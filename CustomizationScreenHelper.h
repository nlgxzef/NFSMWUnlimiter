#pragma once

#pragma pack(push, 1)

struct CustomizationScreenHelper
{
	void* vtable; // 0x0000
	char* pPackageName; // 0x0004
	unsigned int TitleHash; // 0x0008
	bool bUnlockOverlayShowing; // 0x000C
	bool bInitComplete; // 0x000D
	char _pad00E[0x2];
	CustomizeMeter HeatMeter; // 0x0010
};
static_assert(sizeof(CustomizationScreenHelper) == 0x60, "CustomizationScreenHelper size");
static_assert(offsetof(CustomizationScreenHelper, vtable) == 0x0, "CustomizationScreenHelper::vtable");
static_assert(offsetof(CustomizationScreenHelper, pPackageName) == 0x4, "CustomizationScreenHelper::pPackageName");
static_assert(offsetof(CustomizationScreenHelper, TitleHash) == 0x8, "CustomizationScreenHelper::TitleHash");
static_assert(offsetof(CustomizationScreenHelper, bUnlockOverlayShowing) == 0xC, "CustomizationScreenHelper::bUnlockOverlayShowing");
static_assert(offsetof(CustomizationScreenHelper, bInitComplete) == 0xD, "CustomizationScreenHelper::bInitComplete");
static_assert(offsetof(CustomizationScreenHelper, HeatMeter) == 0x10, "CustomizationScreenHelper::HeatMeter");

#pragma pack(pop)
