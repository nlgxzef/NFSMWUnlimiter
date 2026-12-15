#pragma once

#include "stdio.h"
#include <unordered_map>
#include "InGameFunctions.h"

// UnlimiterStableKey: see FECarRecordStruct.h

#include "FECarRecord.h"
#include "FECustomizationRecord.h"
#include "FECareerRecord.h"
#include "FEInfractionsData.h"

#include "PresetCar.h"

struct FEPlayerCarDB;
FEPlayerCarDB *UnlimiterCarStable;
bool IsUnlimiterCarStableInitialized = false;

// Car records in the Unlimiter stable get handles from here on.
// A profile's own records use slot indices (0-199), preset name hashes or bonus car CarRecordIDs; IsReservedCarHandle skips those.
#define UnlimiterStableFirstHandle 1337

// What a car of the Unlimiter stable is, so it keeps its handle in a profile whatever other cars get added or removed (UnlimiterCarStableFile.h)
enum UnlimiterStableCarType : unsigned int
{
	UnlimiterStableCarType_Stock = 0, // Key: pvehicle collection
	UnlimiterStableCarType_Other = 1, // Key: handle it was made with (bonus cars: CarRecordID, presets: preset name hash)
};
unsigned int UnlimiterStableCarTypes[NumFECarRecords]; // By car index
unsigned int UnlimiterStableCarKeys[NumFECarRecords];
unsigned int UnlimiterStableBaseHandles[NumFECarRecords]; // Handle the car was made with
unsigned __int8 UnlimiterStableBaseCustomizations[NumFECarRecords]; // Customization record index the car was made with

unsigned long long GetUnlimiterStableCarID(unsigned int Type, unsigned int Key) { return ((unsigned long long)Type << 32) | Key; }

// Handles of the current profile, by car ID, and the next handle to give out
std::unordered_map<unsigned long long, unsigned int> UnlimiterStableHandleMap;
unsigned int UnlimiterStableNextHandle;

// Customization record index (in the Unlimiter stable) of each Unlimiter car that has one, by car handle.
// The car records themselves say they have none (0xFF), so the game never reads a profile's customization record with our index.
std::unordered_map<unsigned int, unsigned __int8> UnlimiterStableCustomizations;

// Handle each renumbered Unlimiter car had before (preset name hash or bonus car CarRecordID), by its new handle.
// Bonus cars and presets unlock by this handle (QuickRaceUnlocker, bonus unlock texts, CE only check).
std::unordered_map<unsigned int, unsigned int> UnlimiterStableOriginalHandles;

// The handle a car had before it was renumbered into the Unlimiter stable, or the handle itself
unsigned int GetOriginalCarHandle(unsigned int handle)
{
	auto it = UnlimiterStableOriginalHandles.find(handle);
	return it != UnlimiterStableOriginalHandles.end() ? it->second : handle;
}

// pvehicle collection name, such as "911turbo"
char const* GetCarCollectionName(FECarRecord* car)
{
	static unsigned int CollectionNameKey = Attrib_StringToKey("CollectionName");
	Attrib_Instance pveh;
	Attrib_Gen_pvehicle_pvehicle(&pveh, car->VehicleKey, 0, 0);
	char const** CollectionName = (char const**)Attrib_Instance_GetAttributePointer(&pveh, CollectionNameKey, 0);
	char const* Name = CollectionName && *CollectionName ? *CollectionName : "";
	Attrib_Instance_dtInstance(&pveh);
	return Name; // Points to the attribute database, so it's still valid
}

// FECarRecord::GetDebugName (0x581BF0) returns the pvehicle's CollectionName, which is null for a car whose pvehicle isn't in the database.
// Debug Car Customize uses it as a format string, so it crashed on such a car. Shows the missing pvehicle key (hash) instead.
char const* __fastcall FECarRecord_GetDebugName_Hook(FECarRecord* car)
{
	static char Buffers[4][32];
	static int NextBuffer;

	if (!car) return "NULL";
	char const* Name = GetCarCollectionName(car);
	if (*Name) return Name;

	char* Buffer = Buffers[NextBuffer++ & 3]; // SortCarsByName compares two names
	sprintf(Buffer, "0x%08X", car->VehicleKey);
	return Buffer;
}

// Sort group of each car in the Unlimiter stable (by car table slot), so the Stock list shows the cars in this order
enum UnlimiterStableCarGroup : unsigned __int8
{
	UnlimiterStableCarGroup_StockPlayerUsable = 0, // Listed by the vanilla game (player usable, stock list): ListStockCars
	UnlimiterStableCarGroup_DebugPlayerUsable = 1, // Player usable but in the debug list (challenge series, prologue etc.): ListDebugCars
	UnlimiterStableCarGroup_NonPlayerUsable = 2, // Cop, traffic etc.: ListNonPlayerUsableCars
	UnlimiterStableCarGroup_WithoutModel = 3, // pvehicles without a model: ListCarsWithoutModel
	UnlimiterStableCarGroup_Count
};
unsigned __int8 UnlimiterStableCarGroups[NumFECarRecords];

// [StockCars] list option of each group: 0 = don't list, 1 = list (cars without a model are locked, as the game can't create a vehicle for them), 2 = list unlocked
int StockCarsListOptions[UnlimiterStableCarGroup_Count];

bool IsReservedCarHandle(unsigned int handle)
{
	if (handle < NumFECarRecords || handle == -1) return true;
	if (FindFEPresetCar(handle)) return true;
	if (handle == DefaultBonusCar.CarRecordID) return true;
	for (auto& bonusCar : BonusCars)
	{
		if (handle == bonusCar.CarRecordID) return true;
	}
	return false;
}

char const* DefaultCars_frontend[] = {
	"is300",
	"punto",
	"cobaltss",
	"gti"
};

char const *DefaultCars_pvehicle[] = {
	"is300",
	"punto",
	"cobaltss",
	"gti"
};

struct FEPlayerCarDB // sizeof=0x8CC8
{
    FECarRecord CarTable[NumFECarRecords];
    FECustomizationRecord Customizations[NumFECustomizationRecords];
    FECareerRecord CareerRecords[NumFECareerRecords];
    DWORD SoldHistoryBounty;
    WORD SoldHistoryNumEvadedPursuits;
    WORD SoldHistoryNumBustedPursuits;
    FEInfractionsData SoldHistoryUnservedInfractions;
    FEInfractionsData SoldHistoryServedInfractions;

	FECarRecord* GetCarByIndex(int CarIndex)
	{
		if (CarIndex >= NumFECarRecords)
			return 0;
		else
			return &(CarTable[CarIndex]);
	}

	// Looks in this stable only
	FECarRecord* FindCarRecordByHandle(unsigned int handle)
	{
		int i = 0;
		FECarRecord* car;

		for (car = CarTable; car->Handle != handle; ++car)
		{
			if (++i >= NumFECarRecords) return 0;
		}
		
		return &(CarTable[i]);
	}

	// Looks in this stable first, then in the Unlimiter stable (StockCarsHook)
	FECarRecord* GetCarRecordByHandle(unsigned int handle)
	{
		FECarRecord* car = FindCarRecordByHandle(handle);
		if (!car && StockCarsHook && UnlimiterCarStable && this != UnlimiterCarStable) car = UnlimiterCarStable->FindCarRecordByHandle(handle);
		return car;
	}

	bool IsUnlimiterStableCar(FECarRecord* car)
	{
		return UnlimiterCarStable && car >= UnlimiterCarStable->CarTable && car < UnlimiterCarStable->CarTable + NumFECarRecords;
	}

	// Customization record of a car from this stable or from the Unlimiter stable
	FECustomizationRecord* GetCustomizationRecordOfCar(FECarRecord* car)
	{
		if (!car) return 0;
		if (IsUnlimiterStableCar(car))
		{
			auto it = UnlimiterStableCustomizations.find(car->Handle);
			return it != UnlimiterStableCustomizations.end() ? UnlimiterCarStable->GetCustomizationRecordByHandle(it->second) : 0;
		}
		return GetCustomizationRecordByHandle(car->Customization);
	}

	FECustomizationRecord* GetCustomizationRecordByHandle(unsigned __int8 handle)
	{
		if (handle > NumFECustomizationRecords || Customizations[handle].Handle == 255)
			return 0;
		else
			return &(Customizations[handle]);
	}

	FECareerRecord* GetCareerRecordByHandle(unsigned __int8 handle)
	{
		if (handle > NumFECareerRecords || CareerRecords[handle].Handle == 255)
			return 0;
		else
			return &(CareerRecords[handle]);
	}

	void DeleteAllCars()
	{
		for (int i = 0; i < NumFECarRecords; i++)
		{
			CarTable[i].Handle = -1;
		}
	}

	void DeleteAllCustomizations()
	{
		for (int i = 0; i < NumFECustomizationRecords; i++)
		{
			Customizations[i].Handle = -1;
		}
	}

	void DeleteAllCareerRecords()
	{
		for (int i = 0; i < NumFECareerRecords; i++)
		{
			CareerRecords[i].Handle = -1;
		}
	}

	FECarRecord* CreateNewPresetCar(const char* preset_name)
	{
		return (FECarRecord*)FEPlayerCarDB_CreateNewPresetCar(this, preset_name);
	}

	FECarRecord* CreateNewCarRecord()
	{
		return (FECarRecord*)FEPlayerCarDB_CreateNewCarRecord(this);
	}

	FECustomizationRecord* CreateNewCustomizationRecord()
	{
		return (FECustomizationRecord*)FEPlayerCarDB_CreateNewCustomizationRecord(this);
	}

	FECareerRecord* CreateNewCareerRecord()
	{
		return (FECareerRecord*)FEPlayerCarDB_CreateNewCareerRecord(this);
	}

	bool IsBonusCar(const char* preset_name)
	{
		DWORD nameHash = FEHashUpper((char*)preset_name);

		switch (nameHash)
		{
			case CT_bStringHash("E3_DEMO_BMW"):
			case CT_bStringHash("BONUS_GT2"):
			case CT_bStringHash("CASTROLGT"):
			case CT_bStringHash("BONUS_SL65"):
			case CT_bStringHash("BONUS_C6R"):
			case CT_bStringHash("BL2"):
			case CT_bStringHash("BL3"):
			case CT_bStringHash("BL4"):
			case CT_bStringHash("BL5"):
			case CT_bStringHash("BL6"):
			case CT_bStringHash("BL7"):
			case CT_bStringHash("BL8"):
			case CT_bStringHash("BL9"):
			case CT_bStringHash("BL10"):
			case CT_bStringHash("BL11"):
			case CT_bStringHash("BL12"):
			case CT_bStringHash("BL13"):
			case CT_bStringHash("BL14"):
			case CT_bStringHash("BL15"):
			case CT_bStringHash("CE_997S"):
			case CT_bStringHash("CE_CAMARO"):
			case CT_bStringHash("CE_CORVETTE"):
			case CT_bStringHash("CE_SL65"):
			case CT_bStringHash("CE_GT2"):
			case CT_bStringHash("CE_SUPRA"):
			case CT_bStringHash("CE_GTRSTREET"):
			case CT_bStringHash("CE_C6R"):
			case CT_bStringHash("CE_ELISE"):
			case CT_bStringHash("CE_SL500"):
				return 1;
		}

		return 0;
	}

	void CreateBonusCars()
	{
		FECarRecord* car; // r3
		PresetCar* preset; // r3

		car = CreateNewPresetCar("M3GTRCAREERSTART");
		car->Handle = 0x12345678;
		car->FilterBits = 0xF0020;

		int NumPresetCars = GetNumPresetCars();

		for (int i = 0; i < NumPresetCars; i++)
		{
			preset = GetPresetCarAt(i);
			DWORD PresetNameHash = FEHashUpper(preset->PresetName);
			if (UnlockSystem_IsBonusCarCEOnly_Game(PresetNameHash) || IsBonusCar(preset->PresetName))
			{
				car = CreateNewPresetCar(preset->PresetName);
				if (car)
					car->FilterBits = 0xF0008;
			}
			else
			{
				if (!bStrICmp(preset->PresetName, (char*)"M3GTRCAREERSTART") || *(bool*)_ShowAllPresetsInFE)
					car = CreateNewPresetCar(preset->PresetName);
			}
			Physics_Upgrades_Flush();
		}
	}

	void CreateBonusCars_Hook()
	{
		char* PresetName;
		int CarRecordID;
		int Category;
		int NumberOfBonusCars = BonusCars.size();

		for (int i = -1; i < NumberOfBonusCars; i++)
		{
			if (i == -1)
			{
				PresetName = DefaultBonusCar.PresetName;
				CarRecordID = DefaultBonusCar.CarRecordID;
				Category = DefaultBonusCar.Category;
			}
			else
			{
				PresetName = BonusCars[i].PresetName;
				CarRecordID = BonusCars[i].CarRecordID;
				Category = BonusCars[i].Category;
			}

			if (strcmp(PresetName, "")) // Check the name
			{
				// Check if the preset exists in game
				int PresetNameHash = FEHashUpper(PresetName);
				if (FindFEPresetCar(PresetNameHash))
				{
					// Create preset
					FECarRecord* NewPresetCar = CreateNewPresetCar(PresetName);
					if (NewPresetCar)
					{
						// Check if the preset has a specific car record id
						if (CarRecordID != -1) NewPresetCar->Handle = CarRecordID;

						// Set category
						NewPresetCar->FilterBits = Category;
					}

					Physics_Upgrades_Flush();
				}
			}
		}
	}

	// UnlimiterStable: creating the Unlimiter stable (StockCarsHook), so its [StockCars] list options apply
	void CreateStockCars(bool UnlimiterStable = false)
	{
		Attrib_Instance pvehInst;
		Attrib_Instance feInst;

		Attrib_Class* Class = Attrib_Database_GetClass(*(DWORD**)_Attrib_Database_sThis, 0x4A97EC8F);

		for (DWORD Collection = Attrib_Class_GetFirstCollection(Class);
			Collection;
			Collection = Attrib_Class_GetNextCollection(Class, Collection))
		{
			Attrib_Collection* pveh = Attrib_FindCollection(0x4A97EC8F, Collection);

			Attrib_Instance_ctInstance(&pvehInst, pveh, 0, 0);
			if (!pvehInst.mLayoutPtr) pvehInst.mLayoutPtr = Attrib_DefaultDataArea(80);

			if ((pvehInst.mFlags & 1) == 0)
			{
				Attrib_RefSpec* frontend = (Attrib_RefSpec*)Attrib_Instance_GetAttributePointer(&pvehInst, 0x85885722, 0);
				if (!frontend) frontend = (Attrib_RefSpec*)Attrib_DefaultDataArea(12);

				Attrib_Instance_ctInstance_RS(&feInst, frontend, 0, 0);
				feInst.mFlags = 2;
				if (!feInst.mLayoutPtr) feInst.mLayoutPtr = Attrib_DefaultDataArea(92);

				BYTE* MODEL = (BYTE*)((DWORD*)pvehInst.mLayoutPtr)[7]; // Model name
				feInst.mFlags = 3;

				DWORD* PlayerUsablePtr = (DWORD*)Attrib_Instance_GetAttributePointer(&pvehInst, 0xF099B6AC, 0);
				if (!PlayerUsablePtr) PlayerUsablePtr = (DWORD*)Attrib_DefaultDataArea(1);
				bool PlayerUsable = *(bool*)PlayerUsablePtr;

				bool HasModel = MODEL && *MODEL;

				if (UnlimiterStable)
				{
					// Every pvehicle gets a record and a group, so the handles stay the same whatever the [StockCars] options are; they decide which groups are listed (as stock cars)
					FECarRecord *car = CreateNewCarRecord();

					if (car)
					{
						car->FEKey = Attrib_Instance_GetCollection(&feInst);
						car->VehicleKey = Attrib_Instance_GetCollection(&pvehInst);
						car->Default();
						UnlimiterStableCarTypes[car - CarTable] = UnlimiterStableCarType_Stock;
						bool IsInStockList = (car->FilterBits & FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_STOCK) != 0; // Default() gives the debug list to the rest (challenge series, prologue etc.)
						unsigned __int8 Group = !HasModel ? UnlimiterStableCarGroup_WithoutModel : !PlayerUsable ? UnlimiterStableCarGroup_NonPlayerUsable : IsInStockList ? UnlimiterStableCarGroup_StockPlayerUsable : UnlimiterStableCarGroup_DebugPlayerUsable;

						car->FilterBits = (car->FilterBits & 0xFFFF0000) | (StockCarsListOptions[Group] ? 1 : 0); // stock, or no list
						UnlimiterStableCarGroups[car - CarTable] = Group;
					}
				}
				else if (PlayerUsable && HasModel && (pvehInst.mFlags & 1) == 0)
				{
					FECarRecord *car = CreateNewCarRecord();

					if (car)
					{
						car->FEKey = Attrib_Instance_GetCollection(&feInst);
						car->VehicleKey = Attrib_Instance_GetCollection(&pvehInst);
						car->Default();
					}
				}
				Physics_Upgrades_Flush();
				Attrib_Instance_dtInstance(&feInst);

			}
			Attrib_Instance_dtInstance(&pvehInst);
		}
	}

	void CreateStockCars_Hook()
	{
		// TODO: Allow custom stock cars list
		for (int i = 0; i < NumFECarRecords; i++) UnlimiterStableCarTypes[i] = UnlimiterStableCarType_Other; // Bonus cars are already in; CreateStockCars marks its own
		CreateStockCars(true);

		// Only the stock cars are listed for now (Stock list); presets to sell will come from CarLot entries

		// Remember what each car is and what it was made with; AssignUnlimiterStableHandles gives them their handles
		for (int i = 0; i < NumFECarRecords; i++)
		{
			FECarRecord* car = GetCarByIndex(i);
			if (!car || car->Handle == -1 || car->Handle == 0x12345678) continue;

			if (UnlimiterStableCarTypes[i] == UnlimiterStableCarType_Stock) UnlimiterStableCarKeys[i] = car->VehicleKey;
			else
			{
				UnlimiterStableCarTypes[i] = UnlimiterStableCarType_Other;
				UnlimiterStableCarKeys[i] = car->Handle;
			}
			UnlimiterStableBaseHandles[i] = car->Handle;
			UnlimiterStableBaseCustomizations[i] = car->Customization;
			car->Customization = 0xFF; // The profile's customization record with this index isn't ours (UnlimiterStableCustomizations)
		}
	}

	void CreateStockCars_Failsafe()
	{
		// Failsafe: Add first 4 cars to the car lot in case the profile gets used without StockCarsHook
		for (int i = 0; i < 4; i++)
		{
			FECarRecord* car = CreateNewCarRecord();
			if (car)
			{
				car->FEKey = stringhash32((char*)DefaultCars_frontend[i]);
				car->VehicleKey = stringhash32((char*)DefaultCars_pvehicle[i]);
				car->Default();
			}
		}
	}

	FECarRecord* CreateCar_Hook(unsigned int fromCar, int FilterBits)
	{
		FECarRecord *CarRecordByHandle = GetCarRecordByHandle(fromCar); // this stable first, then the Unlimiter stable
		FECarRecord *result = 0;
		DWORD TheRideInfo[196]; // RideInfo buffer (a RideInfo local makes MSVC 8-align the frame, so keep the DWORD buffer)

		if (CarRecordByHandle)
		{
			FECarRecord* NewCarRecord = CreateNewCarRecord();
			result = 0;
			if (NewCarRecord)
			{
				NewCarRecord->__as(CarRecordByHandle);
				FECustomizationRecord *NewCustomizationRecord = CreateNewCustomizationRecord();

				if (NewCustomizationRecord)
				{
					DWORD filter = NewCarRecord->FilterBits & 0xFFFF0000 | FilterBits;
					NewCarRecord->Customization = NewCustomizationRecord->Handle;
					NewCarRecord->FilterBits = filter;
					// Unlimiter stable cars with a customization record (presets) are copied as they are, physics included
					FECustomizationRecord* SourceCustomizationRecord = IsUnlimiterStableCar(CarRecordByHandle) ? GetCustomizationRecordOfCar(CarRecordByHandle) : 0;
					if (SourceCustomizationRecord)
					{
						unsigned __int8 NewHandle = NewCustomizationRecord->Handle;
						*NewCustomizationRecord = *SourceCustomizationRecord;
						NewCustomizationRecord->Handle = NewHandle;
						return NewCarRecord;
					}

					RideInfo_Init((RideInfo*)TheRideInfo, NewCarRecord->GetType(), 0, 0, 0);
					RideInfo_SetRandomPaint((RideInfo*)TheRideInfo);
					RideInfo_SetStockParts((RideInfo*)TheRideInfo, 0);
					unsigned int PresetHash = GetOriginalCarHandle(fromCar);
					if (FindFEPresetCar(PresetHash)) RideInfo_FillWithPreset((RideInfo*)TheRideInfo, PresetHash); // If the car is a preset, fill the ride with the preset parts
					NewCustomizationRecord->WriteRideIntoRecord((RideInfo*)TheRideInfo);
					return NewCarRecord;
				}
				else
				{
					result = 0;
					NewCarRecord->Handle = -1;
				}
			}
		}
		return result;
	}

	void DefaultSoldHistoryData()
	{
		SoldHistoryBounty = 0;
		SoldHistoryNumEvadedPursuits = 0;
		SoldHistoryNumBustedPursuits = 0;
		
		SoldHistoryUnservedInfractions.Assault = 0;
		SoldHistoryUnservedInfractions.Damage = 0;
		SoldHistoryUnservedInfractions.HitAndRun = 0;
		SoldHistoryUnservedInfractions.OffRoad = 0;
		SoldHistoryUnservedInfractions.Reckless = 0;
		SoldHistoryUnservedInfractions.Resist = 0;
		SoldHistoryUnservedInfractions.Racing = 0;
		SoldHistoryUnservedInfractions.Speeding = 0;

		SoldHistoryServedInfractions.Assault = 0;
		SoldHistoryServedInfractions.Damage = 0;
		SoldHistoryServedInfractions.HitAndRun = 0;
		SoldHistoryServedInfractions.OffRoad = 0;
		SoldHistoryServedInfractions.Reckless = 0;
		SoldHistoryServedInfractions.Resist = 0;
		SoldHistoryServedInfractions.Racing = 0;
		SoldHistoryServedInfractions.Speeding = 0;
	}

	// Vanilla
	void Default()
	{
		DeleteAllCars();
		DeleteAllCustomizations();
		DeleteAllCareerRecords();

		if (BonusCarsHook && BonusCars.size()) CreateBonusCars_Hook();
		else CreateBonusCars();

		if (StockCarsHook) CreateStockCars_Failsafe();
		else CreateStockCars();

		DefaultSoldHistoryData();
	}

	// Unlimiter
	void Default_Unlimiter()
	{
		DeleteAllCars();
		DeleteAllCustomizations();
		DeleteAllCareerRecords();

		if (BonusCarsHook && BonusCars.size()) CreateBonusCars_Hook();
		else CreateBonusCars();

		CreateStockCars_Hook();

		DefaultSoldHistoryData();
	}

	void BuildRideForPlayer(unsigned int car, int player, RideInfo* ride)
	{
		FECarRecord* carrec = GetCarRecordByHandle(car); // this stable first, then the Unlimiter stable

		int Type = carrec->GetType();
		RideInfo_Init(ride, Type, 0, 0, 0); // CarRenderUsage::CarRenderUsage_Player
		FECustomizationRecord *cust = GetCustomizationRecordOfCar(carrec);
		if (cust)
		{
			FECustomizationRecord_WriteRecordIntoRide(cust, ride);
		}
		else
		{
			RideInfo_SetRandomPaint(ride);
			RideInfo_SetStockParts(ride, 0);
		}
	}
};
static_assert(sizeof(FEPlayerCarDB) == 0x8CC8, "FEPlayerCarDB size");
static_assert(offsetof(FEPlayerCarDB, CarTable) == 0x0, "FEPlayerCarDB::CarTable");
static_assert(offsetof(FEPlayerCarDB, Customizations) == 0xFA0, "FEPlayerCarDB::Customizations");
static_assert(offsetof(FEPlayerCarDB, CareerRecords) == 0x8728, "FEPlayerCarDB::CareerRecords");
static_assert(offsetof(FEPlayerCarDB, SoldHistoryBounty) == 0x8CA0, "FEPlayerCarDB::SoldHistoryBounty");
static_assert(offsetof(FEPlayerCarDB, SoldHistoryNumEvadedPursuits) == 0x8CA4, "FEPlayerCarDB::SoldHistoryNumEvadedPursuits");
static_assert(offsetof(FEPlayerCarDB, SoldHistoryNumBustedPursuits) == 0x8CA6, "FEPlayerCarDB::SoldHistoryNumBustedPursuits");
static_assert(offsetof(FEPlayerCarDB, SoldHistoryUnservedInfractions) == 0x8CA8, "FEPlayerCarDB::SoldHistoryUnservedInfractions");
static_assert(offsetof(FEPlayerCarDB, SoldHistoryServedInfractions) == 0x8CB8, "FEPlayerCarDB::SoldHistoryServedInfractions");

FEPlayerCarDB* _FEPlayerCarDB;

void AssignUnlimiterStableHandles();

void __fastcall FEPlayerCarDB_Default(FEPlayerCarDB* _this, void* EDX_Unused)
{
	if (!IsUnlimiterCarStableInitialized)
	{
		UnlimiterCarStable = (FEPlayerCarDB*)j_malloc(sizeof(FEPlayerCarDB));
		if (UnlimiterCarStable) IsUnlimiterCarStableInitialized = true;
		else
		{
			IsUnlimiterCarStableInitialized = false;
			StockCarsHook = false;
		}

		if (IsUnlimiterCarStableInitialized)
		{
			UnlimiterCarStable->Default_Unlimiter();
			AssignUnlimiterStableHandles();
		}
	}
	else if (UnlimiterCarStable)
	{
		// A new profile for player 1: drop the handles of the previous profile
		cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
		if (FEDatabase && FEDatabase->CurrentUserProfiles[0] && _this == FEDatabase->CurrentUserProfiles[0]->GetPlayersCarStable())
		{
			UnlimiterStableHandleMap.clear();
			UnlimiterStableNextHandle = 0;
			AssignUnlimiterStableHandles();
		}
	}

	_this->Default();
}

// Gives the Unlimiter stable cars their handles: the ones UnlimiterStableHandleMap has for them (the profile's), new ones for the rest.
// Handles never collide with a profile's car records (IsReservedCarHandle) and aren't given out again once used in a profile.
void AssignUnlimiterStableHandles()
{
	if (!UnlimiterCarStable) return;

	std::unordered_map<unsigned long long, unsigned int> NewHandleMap;
	std::unordered_map<unsigned int, bool> UsedHandles;
	unsigned int NextHandle = UnlimiterStableNextHandle > UnlimiterStableFirstHandle ? UnlimiterStableNextHandle : UnlimiterStableFirstHandle;
	bool HasHandle[NumFECarRecords] = { false };

	// Cars the profile already has a handle for keep it
	for (int i = 0; i < NumFECarRecords; i++)
	{
		FECarRecord* car = UnlimiterCarStable->GetCarByIndex(i);
		if (!car || car->Handle == -1 || car->Handle == 0x12345678) continue;

		unsigned long long ID = GetUnlimiterStableCarID(UnlimiterStableCarTypes[i], UnlimiterStableCarKeys[i]);
		auto it = UnlimiterStableHandleMap.find(ID);
		if (it == UnlimiterStableHandleMap.end() || IsReservedCarHandle(it->second) || UsedHandles.count(it->second)) continue;

		car->Handle = it->second;
		UsedHandles[it->second] = true;
		NewHandleMap[ID] = it->second;
		HasHandle[i] = true;
		if (it->second >= NextHandle) NextHandle = it->second + 1;
	}

	// New cars get the next handles
	for (int i = 0; i < NumFECarRecords; i++)
	{
		FECarRecord* car = UnlimiterCarStable->GetCarByIndex(i);
		if (!car || car->Handle == -1 || car->Handle == 0x12345678 || HasHandle[i]) continue;

		while (IsReservedCarHandle(NextHandle) || UsedHandles.count(NextHandle)) NextHandle++;
		car->Handle = NextHandle++;
		NewHandleMap[GetUnlimiterStableCarID(UnlimiterStableCarTypes[i], UnlimiterStableCarKeys[i])] = car->Handle;
	}

	// Lookups by handle
	UnlimiterStableCustomizations.clear();
	UnlimiterStableOriginalHandles.clear();
	for (int i = 0; i < NumFECarRecords; i++)
	{
		FECarRecord* car = UnlimiterCarStable->GetCarByIndex(i);
		if (!car || car->Handle == -1 || car->Handle == 0x12345678) continue;

		UnlimiterStableOriginalHandles[car->Handle] = UnlimiterStableBaseHandles[i];
		if (UnlimiterStableBaseCustomizations[i] < NumFECustomizationRecords) UnlimiterStableCustomizations[car->Handle] = UnlimiterStableBaseCustomizations[i];
	}

	UnlimiterStableHandleMap = NewHandleMap; // Cars that are gone are dropped
	UnlimiterStableNextHandle = NextHandle;
}

// FEPlayerCarDB::GetCarRecordByHandle (0x56ECC0): looks in the given stable first, then in the Unlimiter stable
FECarRecord* __fastcall FEPlayerCarDB_GetCarRecordByHandle_Hook(FEPlayerCarDB* _this, void* EDX_Unused, unsigned int handle)
{
	if (!_this) return UnlimiterCarStable ? UnlimiterCarStable->FindCarRecordByHandle(handle) : 0;
	return _this->GetCarRecordByHandle(handle);
}

void __fastcall FEPlayerCarDB_BuildRideForPlayer_Unlimiter(FEPlayerCarDB* _this, void* EDX_Unused, unsigned int car, int player, RideInfo* ride)
{
	_this->BuildRideForPlayer(car, player, ride);
}

FECarRecord* __fastcall FEPlayerCarDB_CreateCar(FEPlayerCarDB* _this, void* EDX_Unused, unsigned int fromCar, int FilterBits)
{
	return _this->CreateCar_Hook(fromCar, FilterBits);
}

// Picking a car to customize (My Cars, customize car select): the game makes a new custom car only for cars without a customization record.
// Our own tuned cars (career and My Cars lists) are customized as they are; anything else (bonus, preset, debug and stock cars) is copied
// into a new custom car so the original stays as it is.
bool __cdecl FECarRecord_NeedsNewCustomCar(FECarRecord* car)
{
	if (car->Customization == 0xFF) return true;
	return (car->FilterBits & (FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_CAREER | FEPlayerCarDBFilterBits::FE_CAR_FILTER_LIST_QUICK_RACE)) == 0;
}

// 0x7A73ED: CarDatum::NotificationMessage, eax = car record
void __declspec(naked) CarDatum_NotificationMessage_NewCustomCarCodeCave()
{
	_asm
	{
		push eax
		push eax
		call FECarRecord_NeedsNewCustomCar
		add esp, 4
		test al, al
		pop eax
		jnz new_custom_car

		push 0x7A73FD
		retn

	new_custom_car:
		push 0x7A73F3
		retn
	}
}


// 0x7C2573: UIQRCarSelect::NotificationMessage, eax = car record
void __declspec(naked) UIQRCarSelect_NotificationMessage_NewCustomCarCodeCave()
{
	_asm
	{
		push eax
		push eax
		call FECarRecord_NeedsNewCustomCar
		add esp, 4
		test al, al
		pop eax
		jnz new_custom_car

		push 0x7C2595
		retn

	new_custom_car:
		push 0x7C2579
		retn
	}
}

// 0x590D9F
void __declspec(naked) FEPlayerCarDB_Default_BonusCarsCodeCave()
{
	_asm
	{
		pushad
		mov ecx, ebx
		mov _FEPlayerCarDB, ecx
	}

	_FEPlayerCarDB->CreateBonusCars_Hook();

	_asm
	{
		popad
		push 0x590EC1
		retn
	}
}