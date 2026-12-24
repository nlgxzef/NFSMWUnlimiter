#pragma once

#include "stdafx.h"
#include "stdio.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"

// CollisionGeometry: vehicles whose model has no collision bounds
// PVehicle::Construct looks up the collision geometry of the pvehicle's MODEL (stringhash32 of it, CollisionGeometry::Collections::Find)
// and turns the vehicle down without it, so a car with no bounds in GlobalB never exists (a missing opponent, or nothing where the player's car should be).
// VehicleRenderConn::OnLoaded and VehicleFragmentConn::UpdateModel look up the car type's (CollisionGeometry::Lookup) and skip what needs it.
// All three use the ReplacementCar's bounds instead.
// Cars without bounds of their own aren't picked as random opponents either (their pvehicle's RandomOpponent reads as false).

void* (__thiscall* CollisionGeometry_Collections_Find)(void* collections, unsigned int key) = (void* (__thiscall*)(void*, unsigned int))0x681340;
void* (__cdecl* CollisionGeometry_Lookup)(unsigned int key) = (void* (__cdecl*)(unsigned int))0x6813B0;


unsigned int CollisionGeometry_GetFallbackKey()
{
	CarTypeInfo* car_types = *(CarTypeInfo**)_CarTypeInfoArray;
	if (!car_types || ReplacementCar < 0 || ReplacementCar >= CarCount) return 0;
	return stringhash32(car_types[ReplacementCar].CarTypeName);
}

// 0x689A09: PVehicle::Construct
void* __fastcall CollisionGeometry_Collections_Find_Hook(void* collections, void* EDX_Unused, unsigned int key)
{
	void* result = CollisionGeometry_Collections_Find(collections, key);
	if (result) return result;

	unsigned int fallback_key = CollisionGeometry_GetFallbackKey();
	if (!fallback_key || fallback_key == key) return nullptr;

	return CollisionGeometry_Collections_Find(collections, fallback_key);
}

// 0x738A85: VehicleRenderConn::OnLoaded, 0x75AF2E: VehicleFragmentConn::UpdateModel
void* __cdecl CollisionGeometry_Lookup_Hook(unsigned int key)
{
	void* result = CollisionGeometry_Lookup(key);
	if (result) return result;

	unsigned int fallback_key = CollisionGeometry_GetFallbackKey();
	if (!fallback_key || fallback_key == key) return nullptr;
	return CollisionGeometry_Lookup(fallback_key);
}

// 0x61DA18: Game_FindPerformanceCandidates, reading a candidate pvehicle's RandomOpponent.
// False for a car whose MODEL has no collision bounds (the same key PVehicle::Construct looks up), so it isn't put in the random opponent pool.
#define _TheCollections 0x92C5B8
bool CollisionGeometry_NotRandomOpponent = false;

void* __fastcall CollisionGeometry_RandomOpponent_Hook(Attrib_Instance* pvehicle, void* EDX_Unused, unsigned int key, unsigned int index)
{
	void* result = Attrib_Instance_GetAttributePointer(pvehicle, key, index);
	if (!result || !*(bool*)result || !pvehicle->mLayoutPtr) return result;

	char* model = (char*)((DWORD*)pvehicle->mLayoutPtr)[7]; // MODEL
	if (model && *model && !CollisionGeometry_Collections_Find((void*)_TheCollections, stringhash32(model))) return &CollisionGeometry_NotRandomOpponent;
	return result;
}

void CollisionGeometry_Init()
{
	injector::MakeCALL(0x61DA18, CollisionGeometry_RandomOpponent_Hook, true); // Game_FindPerformanceCandidates
	injector::MakeCALL(0x689A09, CollisionGeometry_Collections_Find_Hook, true); // PVehicle::Construct
	injector::MakeCALL(0x738A85, CollisionGeometry_Lookup_Hook, true); // VehicleRenderConn::OnLoaded
	injector::MakeCALL(0x75AF2E, CollisionGeometry_Lookup_Hook, true); // VehicleFragmentConn::UpdateModel
}
