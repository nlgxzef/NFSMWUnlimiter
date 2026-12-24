#pragma once

#include "stdafx.h"
#include "stdio.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"

int Clamp(int value, int min, int max)
{
	if (value < min) value = min;
	else if (value > max) value = max;

	return value;
}

bool IsRacer(int CarTypeID)
{
	return CarTypeInfoArray[CarTypeID].IsRacer();
}

bool IsCop(int CarTypeID)
{
	return CarTypeInfoArray[CarTypeID].IsCop();
}

bool IsHeli(int CarTypeID)
{
	return CarTypeInfoArray[CarTypeID].IsHeli();
}

// The cop car used in NISes ([Main] NISCar, on for COPMIDSIZEINT)
bool IsNISCar(int CarTypeID)
{
	return CarConfigs[CarTypeID].Main.NISCar;
}

// Cop cars get damage parts (VehiclePartDamageBehaviour), unless they're the NIS car or use the damage slots for customization
bool CarHasDamageParts(int CarTypeID)
{
	return CarTypeInfoArray[CarTypeID].IsDamagableCop() && !CarConfigs[CarTypeID].Main.NISCar && !CarConfigs[CarTypeID].CarRenderInfo.UseDamageSlotsForCustomization;
}

bool IsTraffic(int CarTypeID)
{
	return CarTypeInfoArray[CarTypeID].IsTraffic();
}

bool IsSkinnable(int CarTypeID)
{
	return CarTypeInfoArray[CarTypeID].IsSkinnable();
}

void SetSkinnable(int CarTypeID)
{
	CarTypeInfoArray[CarTypeID].SetSkinnable(1);
}

bool ShouldRandomizeInTraffic(int CarTypeID)
{
	return IsTraffic(CarTypeID)
		&& CarConfigs[CarTypeID].RandomParts.RandomizeInTraffic;
}

int GetDefaultNumDecals(int DecalLocation)
{
	return (DecalLocation == CARSLOTID_DECAL_LEFT_DOOR || DecalLocation == CARSLOTID_DECAL_RIGHT_DOOR) ? 6 : 1;
}

bool IsMenuEmpty_Parts(int CarTypeID)
{
	if (CarConfigs[CarTypeID].Parts.BodyKits != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Spoilers != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Rims != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Hoods != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.RoofScoops != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Interior != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Roof != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Brakes != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Headlights != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Taillights != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Mirrors != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Attachments >= 1) return 0;
	if (HasDamagePartMenus(CarTypeID)) return 0;
	if (BETACompatibility && (CarConfigs[CarTypeID].Visual.CustomGauges != 0)) return 0;

	return 1;
}

bool IsMenuEmpty_PartsBackroom(int CarTypeID)
{
	if (CarConfigs[CarTypeID].Parts.BodyKits != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Spoilers != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Rims != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.Hoods != 0) return 0;
	if (CarConfigs[CarTypeID].Parts.RoofScoops != 0) return 0;
	if (BETACompatibility && (CarConfigs[CarTypeID].Visual.CustomGauges != 0)) return 0;

	return 1;
}

bool IsMenuEmpty_Performance(int CarTypeID)
{
	if (CarConfigs[CarTypeID].Performance.Engine != 0) return 0;
	if (CarConfigs[CarTypeID].Performance.Transmission != 0) return 0;
	if (CarConfigs[CarTypeID].Performance.Chassis != 0) return 0;
	if (CarConfigs[CarTypeID].Performance.Nitrous != 0) return 0;
	if (CarConfigs[CarTypeID].Performance.Tires != 0) return 0;
	if (CarConfigs[CarTypeID].Performance.Brakes != 0) return 0;
	if (CarConfigs[CarTypeID].Performance.Induction != 0) return 0;

	return 1;
}

bool IsMenuEmpty_Visual(int CarTypeID)
{
	if (CarConfigs[CarTypeID].Visual.Paint != 0) return 0;
	if (CarConfigs[CarTypeID].Visual.Vinyls != 0) return 0;
	if (CarConfigs[CarTypeID].Visual.RimPaint != 0) return 0;
	if (CarConfigs[CarTypeID].Visual.WindowTint != 0) return 0;
	if (CarConfigs[CarTypeID].Visual.Decals) return 0;
	if (CarConfigs[CarTypeID].Visual.Numbers != 0) return 0;
	if (!BETACompatibility && (CarConfigs[CarTypeID].Visual.CustomGauges != 0)) return 0;
	if (CarConfigs[CarTypeID].Visual.Driver != 0) return 0;
	if (CarConfigs[CarTypeID].Visual.LicensePlate != 0) return 0;
	if (CarConfigs[CarTypeID].Visual.Tires != 0) return 0;
	if (CarConfigs[CarTypeID].Visual.Neon != 0) return 0;

	return 1;
}

bool IsMenuEmpty_VisualBackroom(int CarTypeID)
{
	if (CarConfigs[CarTypeID].Visual.Paint != 0) return 0;
	if (CarConfigs[CarTypeID].Visual.Vinyls != 0) return 0;
	if (CarConfigs[CarTypeID].Visual.Decals) return 0;
	if (!BETACompatibility && (CarConfigs[CarTypeID].Visual.CustomGauges != 0)) return 0;

	return 1;
}

bool IsMenuEmpty_CustomizeMain(int CarTypeID)
{
	if (!HPCCompatibility)
	{
		if (CarConfigs[CarTypeID].Category.Parts != 0) return 0;
		if (CarConfigs[CarTypeID].Category.Performance != 0) return 0;
	}

	if (CarConfigs[CarTypeID].Category.Visual != 0) return 0;

	return 1;
}

// mINI stuff

// nullptr if the option isn't there
std::string* mINI_Find(mINI::INIStructure& ini, std::string_view Section, std::string_view Key)
{
	auto* TheSection = ini.find(Section);
	return TheSection ? TheSection->find(Key) : nullptr;
}

int mINI_ReadInteger(mINI::INIStructure& ini, std::string_view Section, std::string_view Key, int DefaultValue = 0)
{
	std::string* Value = mINI_Find(ini, Section, Key);
	if (!Value) return DefaultValue;

	char* End;
	errno = 0;
	int result = strtol(Value->c_str(), &End, Value->starts_with("0x") || Value->starts_with("-0x") ? 16 : 10);

	return (End == Value->c_str() || errno == ERANGE) ? DefaultValue : result; // Empty, not a number or too big
}

float mINI_ReadFloat(mINI::INIStructure& ini, std::string_view Section, std::string_view Key, float DefaultValue = 0.0f)
{
	std::string* Value = mINI_Find(ini, Section, Key);
	if (!Value) return DefaultValue;

	char* End;
	errno = 0;
	float result = strtof(Value->c_str(), &End);

	return (End == Value->c_str() || errno == ERANGE) ? DefaultValue : result;
}

char* mINI_ReadString(mINI::INIStructure& ini, std::string_view Section, std::string_view Key, const char* DefaultValue = "")
{
	std::string* Value = mINI_Find(ini, Section, Key);
	return (char*)(Value ? Value->c_str() : DefaultValue);
}

DWORD mINI_ReadHash(mINI::INIStructure& ini, std::string_view Section, std::string_view Key, DWORD DefaultValue = -1)
{
	std::string* Value = mINI_Find(ini, Section, Key);
	return Value ? bStringHash((char*)Value->c_str()) : DefaultValue;
}

DWORD mINI_ReadVLTHash(mINI::INIStructure& ini, std::string_view Section, std::string_view Key, DWORD DefaultValue = 0x82FC1624)
{
	std::string* Value = mINI_Find(ini, Section, Key);
	return Value ? Attrib_StringToLowerCaseKey(Value->c_str()) : DefaultValue;
}

// [Effects] key: an emitter group collection name, empty or missing for the default
int GetMatchingDefaultRimBrand(DWORD BrandNameHash)
{
	for (int i = 0; i <= DefaultRimBrandCount; i++)
	{
		if (bStringHash(DefaultRimBrandNames[i]) == BrandNameHash) return i;
	}
	return 1; // 0 is custom
}

char* GetDefaultRimBrandName(int ID)
{
	if (ID > DefaultRimBrandCount) return (char*)"";
	else return DefaultRimBrandNames[ID];
}

DWORD GetDefaultRimBrandTexture(int ID)
{
	if (ID > DefaultRimBrandCount) return -1;
	else return DefaultRimBrandTextures[ID];
}

DWORD GetDefaultRimBrandString(int ID)
{
	if (ID > DefaultRimBrandCount) return -1;
	else return DefaultRimBrandStrings[ID];
}

int GetMatchingDefaultVinylGroupIndex(int id)
{
	for (int i = 0; i <= DefaultVinylGroupCount; i++)
	{
		if (DefaultVinylGroupIndexes[i] == id) return i;
	}
	return 1; // 0 is custom
}

int GetDefaultVinylGroupIndex(int ID)
{
	if (ID > DefaultVinylGroupCount) return 1;
	else return DefaultVinylGroupIndexes[ID];
}

DWORD GetDefaultVinylGroupTexture(int ID)
{
	if (ID > DefaultVinylGroupCount) return -1;
	else return DefaultVinylGroupTextures[ID];
}

DWORD GetDefaultVinylGroupString(int ID)
{
	if (ID > DefaultVinylGroupCount) return -1;
	else return DefaultVinylGroupStrings[ID];
}

bool GetDefaultVinylGroupAltCamera(int ID)
{
	if (ID > DefaultVinylGroupCount) return 1;
	else return DefaultVinylGroupAltCameras[ID];
}

int GetMatchingDefaultPaintBrand(DWORD BrandNameHash)
{
	for (int i = 0; i <= DefaultPaintBrandCount; i++)
	{
		if (DefaultPaintBrandNames[i] == BrandNameHash) return i;
	}
	return 1; // 0 is custom
}

DWORD GetDefaultPaintBrandName(int ID)
{
	if (ID > DefaultPaintBrandCount) return -1;
	else return DefaultPaintBrandNames[ID];
}

DWORD GetDefaultPaintBrandString(int ID)
{
	if (ID > DefaultPaintBrandCount) return -1;
	else return DefaultPaintBrandStrings[ID];
}

int GetDefaultPaintBrandAvailableForBody(int ID)
{
	if (ID > DefaultPaintBrandCount) return 1;
	else return DefaultPaintBrandAvailableForBody[ID];
}

int GetDefaultPaintBrandAvailableForRims(int ID)
{
	if (ID > DefaultPaintBrandCount) return 0;
	else return DefaultPaintBrandAvailableForRims[ID];
}

int GetDefaultPaintBrandAvailableForVinyl(int ID)
{
	if (ID > DefaultPaintBrandCount) return 1;
	else return DefaultPaintBrandAvailableForVinyl[ID];
}

void SetRimBrandName(RimBrand& Brand, const char* Name)
{
	Brand.BrandNameHash = bStringHash((char*)Name);

	strncpy(Brand.BrandName, Name ? Name : "", sizeof(Brand.BrandName) - 1);
	Brand.BrandName[sizeof(Brand.BrandName) - 1] = 0;
}

DWORD GetDefaultCopDestroyedStringPVehicle(int ID)
{
	if (ID > DefaultCopDestroyedStringCount) return 0;
	else return DefaultCopDestroyedStringPVehicles[ID];
}

DWORD GetDefaultCopDestroyedString(int ID)
{
	if (ID > DefaultCopDestroyedStringCount) return -1;
	else return DefaultCopDestroyedStrings[ID];
}

void AnimateValue(float& value, float target, float stepSize)
{
	int Direction;

	if (value == target) return;
	else if (value > target) Direction = -1;
	else Direction = 1;

	switch (Direction)
	{
	case -1: // decrease
		value -= stepSize;
		if (value < target) value = target;
		break;
	case 1: // increase
		value += stepSize;
		if (value > target) value = target;
		break;
	}
}

inline float Signum(float value)
{
	return (value < 0.0f) ? -1.0f 
		: (value == 0.0f) ? 0.0f : 1.0f;
}