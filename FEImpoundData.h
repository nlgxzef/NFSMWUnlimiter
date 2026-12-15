#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

struct FEImpoundData
{
	BYTE MaxBusted;
	char TimesBusted;
	char ImpoundedState;
	BYTE DaysBeforeRelease;
	char EvadeCount;
	BYTE Pad1;
	WORD Pad2;
};
static_assert(sizeof(FEImpoundData) == 0x8, "FEImpoundData size");
static_assert(offsetof(FEImpoundData, MaxBusted) == 0x0, "FEImpoundData::MaxBusted");
static_assert(offsetof(FEImpoundData, TimesBusted) == 0x1, "FEImpoundData::TimesBusted");
static_assert(offsetof(FEImpoundData, ImpoundedState) == 0x2, "FEImpoundData::ImpoundedState");
static_assert(offsetof(FEImpoundData, DaysBeforeRelease) == 0x3, "FEImpoundData::DaysBeforeRelease");
static_assert(offsetof(FEImpoundData, EvadeCount) == 0x4, "FEImpoundData::EvadeCount");
static_assert(offsetof(FEImpoundData, Pad1) == 0x5, "FEImpoundData::Pad1");
static_assert(offsetof(FEImpoundData, Pad2) == 0x6, "FEImpoundData::Pad2");

