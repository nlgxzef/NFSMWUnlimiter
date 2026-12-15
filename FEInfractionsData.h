#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

struct FEInfractionsData
{
	WORD Speeding;
	WORD Racing;
	WORD Reckless;
	WORD Assault;
	WORD HitAndRun;
	WORD Damage;
	WORD Resist;
	WORD OffRoad;

	int GetFineValue()
	{
		return FEInfractionsData_GetFineValue(this);
	}
};
static_assert(sizeof(FEInfractionsData) == 0x10, "FEInfractionsData size");
static_assert(offsetof(FEInfractionsData, Speeding) == 0x0, "FEInfractionsData::Speeding");
static_assert(offsetof(FEInfractionsData, Racing) == 0x2, "FEInfractionsData::Racing");
static_assert(offsetof(FEInfractionsData, Reckless) == 0x4, "FEInfractionsData::Reckless");
static_assert(offsetof(FEInfractionsData, Assault) == 0x6, "FEInfractionsData::Assault");
static_assert(offsetof(FEInfractionsData, HitAndRun) == 0x8, "FEInfractionsData::HitAndRun");
static_assert(offsetof(FEInfractionsData, Damage) == 0xA, "FEInfractionsData::Damage");
static_assert(offsetof(FEInfractionsData, Resist) == 0xC, "FEInfractionsData::Resist");
static_assert(offsetof(FEInfractionsData, OffRoad) == 0xE, "FEInfractionsData::OffRoad");

