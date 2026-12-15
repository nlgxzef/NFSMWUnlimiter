#pragma once

#include "stdafx.h"
#include "stdio.h"

#pragma pack(push, 1)

// CarPart (PC 0xE)
struct CarPart
{
    DWORD PartNameHash;                 // 0x0000
    BYTE PartID;                        // 0x0004 CarPartID (CAR_PART_ID)
    BYTE GroupNumber_UpgradeLevel;      // 0x0005 bits 0-4: group number, bits 5-7: upgrade level
    BYTE BaseModelNameHashSelector;     // 0x0006 0 = global, 1 = car specific, else branded
    BYTE CarTypeNameHashIndex;          // 0x0007
    WORD NameOffset;                    // 0x0008
    WORD AttributeTableOffset;          // 0x000A
    WORD ModelNameHashTableOffset;      // 0x000C index into CarPartPack::ModelTable
};

#pragma pack(pop)

static_assert(offsetof(CarPart, PartID) == 0x4, "CarPart::PartID");
static_assert(offsetof(CarPart, GroupNumber_UpgradeLevel) == 0x5, "CarPart::GroupNumber_UpgradeLevel");
static_assert(offsetof(CarPart, BaseModelNameHashSelector) == 0x6, "CarPart::BaseModelNameHashSelector");
static_assert(offsetof(CarPart, ModelNameHashTableOffset) == 0xC, "CarPart::ModelNameHashTableOffset");
static_assert(sizeof(CarPart) == 0xE, "CarPart size");
