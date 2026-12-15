#pragma once

#pragma pack(push, 1)

struct CustomizeMain : CustomizeCategoryScreen
{
	int iPerfIndex; // 0x01A8
	int invalidMarkers; // 0x01AC
};
static_assert(sizeof(CustomizeMain) == 0x1B0, "CustomizeMain size");
static_assert(offsetof(CustomizeMain, iPerfIndex) == 0x1A8, "CustomizeMain::iPerfIndex");
static_assert(offsetof(CustomizeMain, invalidMarkers) == 0x1AC, "CustomizeMain::invalidMarkers");

#pragma pack(pop)
