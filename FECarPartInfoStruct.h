#pragma once

#include "stdafx.h"

#pragma pack(push, 1)

// FECarPartInfo (0xC): element of the frontend "carparts" attribute array (key 0x10030365),
// returned by LookupFEPartInfo (0x58AAB0). Name/fields from the GC DWARF IDB, size from PC (DefaultDataArea(0xC)).
struct FECarPartInfo
{
	int Level;                                      // 0x0000 eFEPartUpgradeLevels
	float Rep;                                      // 0x0004
	float Cost;                                     // 0x0008
};
#pragma pack(pop)

static_assert(offsetof(FECarPartInfo, Level) == 0x0, "FECarPartInfo::Level");
static_assert(offsetof(FECarPartInfo, Rep) == 0x4, "FECarPartInfo::Rep");
static_assert(offsetof(FECarPartInfo, Cost) == 0x8, "FECarPartInfo::Cost");
static_assert(sizeof(FECarPartInfo) == 0xC, "FECarPartInfo size");
