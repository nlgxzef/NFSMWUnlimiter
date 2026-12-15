#pragma once

#pragma pack(push, 1)

struct CustomizeRims : CustomizationScreen
{
	int InnerRadius; // 0x01BC
	int MinRadius; // 0x01C0
	int MaxRadius; // 0x01C4
};
static_assert(sizeof(CustomizeRims) == 0x1C8, "CustomizeRims size");
static_assert(offsetof(CustomizeRims, InnerRadius) == 0x1BC, "CustomizeRims::InnerRadius");
static_assert(offsetof(CustomizeRims, MinRadius) == 0x1C0, "CustomizeRims::MinRadius");
static_assert(offsetof(CustomizeRims, MaxRadius) == 0x1C4, "CustomizeRims::MaxRadius");

#pragma pack(pop)
