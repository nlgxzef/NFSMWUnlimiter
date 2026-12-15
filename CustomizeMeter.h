#pragma once

#pragma pack(push, 1)

struct CustomizeMeter
{
	void* vtable; // 0x0000
	float Min; // 0x0004
	float Max; // 0x0008
	float Current; // 0x000C
	float Preview; // 0x0010
	float PreviousPreview; // 0x0014
	int NumStages; // 0x0018
	FEImage* pMultiplier; // 0x001C
	FEImage* pMultiplierZoom; // 0x0020
	FEImage* pBases[10]; // 0x0024
	FEObject* pMeterGroup; // 0x004C
};
static_assert(sizeof(CustomizeMeter) == 0x50, "CustomizeMeter size");
static_assert(offsetof(CustomizeMeter, vtable) == 0x0, "CustomizeMeter::vtable");
static_assert(offsetof(CustomizeMeter, Min) == 0x4, "CustomizeMeter::Min");
static_assert(offsetof(CustomizeMeter, Max) == 0x8, "CustomizeMeter::Max");
static_assert(offsetof(CustomizeMeter, Current) == 0xC, "CustomizeMeter::Current");
static_assert(offsetof(CustomizeMeter, Preview) == 0x10, "CustomizeMeter::Preview");
static_assert(offsetof(CustomizeMeter, PreviousPreview) == 0x14, "CustomizeMeter::PreviousPreview");
static_assert(offsetof(CustomizeMeter, NumStages) == 0x18, "CustomizeMeter::NumStages");
static_assert(offsetof(CustomizeMeter, pMultiplier) == 0x1C, "CustomizeMeter::pMultiplier");
static_assert(offsetof(CustomizeMeter, pMultiplierZoom) == 0x20, "CustomizeMeter::pMultiplierZoom");
static_assert(offsetof(CustomizeMeter, pBases) == 0x24, "CustomizeMeter::pBases");
static_assert(offsetof(CustomizeMeter, pMeterGroup) == 0x4C, "CustomizeMeter::pMeterGroup");

#pragma pack(pop)
