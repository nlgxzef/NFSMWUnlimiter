#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#define UnlimiterStableKey 0xCA12

enum FEPlayerCarDBFilterBits {
    FE_CAR_FILTER_REGION_MASK = -65536,
    FE_CAR_FILTER_REGION_ALL = 983040,
    FE_CAR_FILTER_REGION_MAX = 524288,
    FE_CAR_FILTER_REGION_MIN = 65536,
    FE_CAR_FILTER_REGION_DEBUG = 524288,
    FE_CAR_FILTER_REGION_JAPAN = 262144,
    FE_CAR_FILTER_REGION_EUROPE = 131072,
    FE_CAR_FILTER_REGION_AMERICA = 65536,
    FE_CAR_FILTER_LIST_MASK = 65535,
    FE_CAR_FILTER_LIST_MAX = 8,
    FE_CAR_FILTER_LIST_MIN = 1,
    FE_CAR_FILTER_PINKSLIP = 64,
    FE_CAR_FILTER_LIST_DEBUG = 32,
    FE_CAR_FILTER_LIST_PRESET = 16,
    FE_CAR_FILTER_LIST_BONUS = 8,
    FE_CAR_FILTER_LIST_QUICK_RACE = 4,
    FE_CAR_FILTER_LIST_CAREER = 2,
    FE_CAR_FILTER_LIST_STOCK = 1,
};

struct FECarRecord // sizeof=0x14
{
    DWORD Handle;
    DWORD FEKey;
    DWORD VehicleKey;
    DWORD FilterBits;
    BYTE Customization;
    BYTE CareerHandle;
    WORD Padd;

	bool MatchesFilter(int CarIndex)
	{
		return (CarIndex & this->FilterBits & 0xFFFF0000) != 0 && ((unsigned __int16)CarIndex & this->FilterBits) != 0;
	}

    bool IsFromUnlimiterStable()
    {
        return Padd == UnlimiterStableKey;
    }

    DWORD GetManuLogoHash()
    {
		return FECarRecord_GetManuLogoHash(this);
    }

    DWORD GetLogoHash()
	{
		return FECarRecord_GetLogoHash(this);
	}

    DWORD GetNameHash()
    {
        return FECarRecord_GetNameHash(this);
    }

    int GetCost()
	{   
		return FECarRecord_GetCost(this);
	}

    float GetReleaseFromImpoundCost()
    {
		return FECarRecord_GetReleaseFromImpoundCost(this);
    }

    int GetType()
    {
		return FECarRecord_GetType(this);
    }

    FECarRecord* Default()
    {
		return (FECarRecord*)FECarRecord_Default(this);
    }

    void __as(const FECarRecord *other_record)
    {
        FEKey = other_record->FEKey;
        VehicleKey = other_record->VehicleKey;
        FilterBits = other_record->FilterBits;
    }
};
static_assert(sizeof(FECarRecord) == 0x14, "FECarRecord size");
static_assert(offsetof(FECarRecord, Handle) == 0x0, "FECarRecord::Handle");
static_assert(offsetof(FECarRecord, FEKey) == 0x4, "FECarRecord::FEKey");
static_assert(offsetof(FECarRecord, VehicleKey) == 0x8, "FECarRecord::VehicleKey");
static_assert(offsetof(FECarRecord, FilterBits) == 0xC, "FECarRecord::FilterBits");
static_assert(offsetof(FECarRecord, Customization) == 0x10, "FECarRecord::Customization");
static_assert(offsetof(FECarRecord, CareerHandle) == 0x11, "FECarRecord::CareerHandle");
static_assert(offsetof(FECarRecord, Padd) == 0x12, "FECarRecord::Padd");
