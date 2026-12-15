#pragma once

#pragma pack(push, 1)

struct CustomizeParts : CustomizationScreen
{
	int PacksLoadedCount; // 0x01BC
	int TexturesLoadedCount; // 0x01C0
	int TachRPM; // 0x01C4
	bool bTexturesNeedUnload; // 0x01C8
	char _pad1C9[0x3];
};
static_assert(sizeof(CustomizeParts) == 0x1CC, "CustomizeParts size");
static_assert(offsetof(CustomizeParts, PacksLoadedCount) == 0x1BC, "CustomizeParts::PacksLoadedCount");
static_assert(offsetof(CustomizeParts, TexturesLoadedCount) == 0x1C0, "CustomizeParts::TexturesLoadedCount");
static_assert(offsetof(CustomizeParts, TachRPM) == 0x1C4, "CustomizeParts::TachRPM");
static_assert(offsetof(CustomizeParts, bTexturesNeedUnload) == 0x1C8, "CustomizeParts::bTexturesNeedUnload");

#pragma pack(pop)
