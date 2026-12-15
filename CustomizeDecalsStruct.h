#pragma once

#pragma pack(push, 1)

struct CustomizeDecals : CustomizationScreen
{
	bool bIsBlack; // 0x01BC
	char _pad1BD[0x3];
};
static_assert(sizeof(CustomizeDecals) == 0x1C0, "CustomizeDecals size");
static_assert(offsetof(CustomizeDecals, bIsBlack) == 0x1BC, "CustomizeDecals::bIsBlack");

#pragma pack(pop)
