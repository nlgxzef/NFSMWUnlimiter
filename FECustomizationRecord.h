#pragma once

#include "stdio.h"
#include "InGameFunctions.h"
#include "CarPartDatabase.h"

#include "RideInfo.h"
#include "Physics.h"
#include "PresetCar.h"

struct FECustomizationRecord
{
	__int16 InstalledPartIndices[NumCarSlots];
	struct Physics_Upgrades_Package InstalledPhysics;
	struct Physics_Upgrades_Tunings Tunings[eCustomTuningType::NUM_CUSTOM_TUNINGS];
	enum eCustomTuningType ActiveTuning;
	int Preset;
	unsigned __int8 Handle;

	CarPart* GetInstalledPart(int cartype,	int carslotid)
	{
		return CarPartDatabase_GetCarPartByIndex(gCarPartDB, InstalledPartIndices[carslotid]);
	}

	void SetInstalledPart(int carslotid, CarPart* part)
	{
		if (part)
		{
			this->InstalledPartIndices[carslotid] = CarPartDatabase_GetPartIndex(gCarPartDB, part);
		}
		else
		{
			this->InstalledPartIndices[carslotid] = -1;
		}
	}

	void WriteRideIntoRecord(RideInfo* ride)
	{
		int i; // r31
		/*CarPart*/CarPart* Part; // r3

		for (i = 0; i < CARSLOTID_NUM; ++i)
		{
			Part = RideInfo_GetPart(ride, i);
			SetInstalledPart(i, Part);
		}
	}

	void WriteRecordIntoRide(RideInfo* ride)
	{
		int i; // r31
		CarPart* InstalledPart; // r3

		for (i = 0; i < CARSLOTID_NUM; ++i)
		{
			InstalledPart = GetInstalledPart(ride->Type, i);
			RideInfo_SetPart(ride, 0, i, InstalledPart, 1);
		}
	}
};

static_assert(offsetof(FECustomizationRecord, InstalledPhysics) == 0x118, "FECustomizationRecord::InstalledPhysics");
static_assert(offsetof(FECustomizationRecord, Tunings) == 0x138, "FECustomizationRecord::Tunings");
static_assert(offsetof(FECustomizationRecord, ActiveTuning) == 0x18C, "FECustomizationRecord::ActiveTuning");
static_assert(offsetof(FECustomizationRecord, Preset) == 0x190, "FECustomizationRecord::Preset");
static_assert(offsetof(FECustomizationRecord, Handle) == 0x194, "FECustomizationRecord::Handle");
static_assert(sizeof(FECustomizationRecord) == 0x198, "FECustomizationRecord size");


void __fastcall FECustomizationRecord_BecomePresitter(FECustomizationRecord* CustomizationRecord, void* EDX_Unused, PresetCar* ThePresetCar) // ThePresetCar: preset file buffer has the PresetCar layout
{
	int CarTypeNameHash = bStringHash(ThePresetCar->CarTypeName);
	DWORD PartHash;
	int CarType = CarPartDatabase_GetCarType_Game(gCarPartDB, CarTypeNameHash);

	for (int p = 0; p < NumCarSlots; p++)
	{
		PartHash = ThePresetCar->PartNameHashes[p];
		if (PartHash != 0 && PartHash != 1) // Dunno why it's not 1
		{
			CarPart* TheCarPart = CarPartDatabase_NewGetCarPart_Hook(gCarPartDB, EDX_Unused, CarType, p, PartHash, 0, -1);
			CustomizationRecord->InstalledPartIndices[p] = CarPartDatabase_GetPartIndex(gCarPartDB, TheCarPart);
		}
		else CustomizationRecord->InstalledPartIndices[p] = -1;
	}
}