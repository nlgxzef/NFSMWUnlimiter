#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#include "FEImpoundData.h"
#include "FEInfractionsData.h"

struct FECareerRecord // sizeof=0x38
{
    BYTE Handle;
    BYTE pad1;
    FEImpoundData TheImpoundData;
    BYTE pad2;
    BYTE pad3;
    float VehicleHeat;
    DWORD Bounty;
    WORD NumEvadedPursuits;
    WORD NumBustedPursuits;
    FEInfractionsData UnservedInfractions;
    FEInfractionsData ServedInfractions;

    float GetVehicleHeat()
    {
        return VehicleHeat;
    }
};
static_assert(sizeof(FECareerRecord) == 0x38, "FECareerRecord size");
static_assert(offsetof(FECareerRecord, Handle) == 0x0, "FECareerRecord::Handle");
static_assert(offsetof(FECareerRecord, TheImpoundData) == 0x2, "FECareerRecord::TheImpoundData");
static_assert(offsetof(FECareerRecord, VehicleHeat) == 0xC, "FECareerRecord::VehicleHeat");
static_assert(offsetof(FECareerRecord, Bounty) == 0x10, "FECareerRecord::Bounty");
static_assert(offsetof(FECareerRecord, NumEvadedPursuits) == 0x14, "FECareerRecord::NumEvadedPursuits");
static_assert(offsetof(FECareerRecord, NumBustedPursuits) == 0x16, "FECareerRecord::NumBustedPursuits");
static_assert(offsetof(FECareerRecord, UnservedInfractions) == 0x18, "FECareerRecord::UnservedInfractions");
static_assert(offsetof(FECareerRecord, ServedInfractions) == 0x28, "FECareerRecord::ServedInfractions");
