#pragma once
#include "stdio.h"
#include <vector>
#include "InGameFunctions.h"

// Skin slots (CarSkinFix, RandomizeTraffic)
// The game hands skinned cars a skin slot (DUMMY_SKINn) from VehicleRenderConn::mOpenSkinSlots, a 32-bit mask that starts as 0xFFF,
// so there are slots 1-12 only, whatever CarSkinCount is, and cars after the 12th get none and show no paint of their own.
// Unlimiter keeps its own list instead, with slots 1 to CarSkinCount (DUMMY_SKIN1-n, DUMMY_WHEEL1-n and DUMMY_SPINNER1-n in CARS\TEXTURES.BIN).
std::vector<bool> SkinSlotsInUse; // [slot], 0 unused
bool VehicleRenderConn_UsesSkinSlotList = false; // Set by VehicleRenderConn_SkinSlots_Init (read by the traffic paint trace)

int VehicleRenderConn_GetNumSkinSlotsInUse()
{
	int count = 0;
	for (size_t slot = 1; slot < SkinSlotsInUse.size(); slot++) if (SkinSlotsInUse[slot]) count++;
	return count;
}

// How many slots there are: CarSkinCount, but no more than there are DUMMY_SKINn textures to composite into
// (a car on a slot without one shows no paint of its own). Counted in the streaming texture packs' entry tables:
// CARS\TEXTURES.BIN is streamed, so most of them aren't loaded until a car needs them, and GetTextureInfo doesn't know them yet.
int NumSkinSlots = 0;

int VehicleRenderConn_GetNumSkinSlots()
{
	if (NumSkinSlots) return NumSkinSlots;

	char TextureName[32];
	int count = 0;
	while (count < CarSkinCount)
	{
		sprintf(TextureName, "DUMMY_SKIN%d", count + 1);
		unsigned int hash = bStringHash(TextureName);
		if (!eStreamPackLoader_GetStreamingEntry((DWORD*)_StreamingTexturePackLoader, hash) && !GetTextureInfo(hash, 0, 0)) break;
		count++;
	}

	if (count) NumSkinSlots = count; // None yet: the pack isn't in, count again next time
	return count;
}

// The first free slot, 0 when they're all taken
int __cdecl VehicleRenderConn_TakeSkinSlot()
{
	int num_slots = VehicleRenderConn_GetNumSkinSlots();
	if ((int)SkinSlotsInUse.size() < num_slots + 1) SkinSlotsInUse.resize(num_slots + 1, false);

	for (int slot = 1; slot <= num_slots; slot++)
	{
		if (SkinSlotsInUse[slot]) continue;
		SkinSlotsInUse[slot] = true;
		return slot;
	}

	return 0;
}

void __cdecl VehicleRenderConn_GiveBackSkinSlot(int slot)
{
	if (slot > 0 && slot < (int)SkinSlotsInUse.size()) SkinSlotsInUse[slot] = false;
}

// 0x75D29E: VehicleRenderConn::Load, a skinned car takes a slot. esi = VehicleRenderConn, its skin slot at +0x68
void __declspec(naked) VehicleRenderConn_Load_SkinSlotCodeCave()
{
	_asm
	{
		call VehicleRenderConn_TakeSkinSlot
		test eax, eax
		jz loc_75D2E3
		mov dword ptr ds : [esi + 0x68], eax

		loc_75D2E3:
			push 0x75D2E3
			retn
	}
}

// 0x75C50B: VehicleRenderConn::Unload, giving the slot back. eax = skin slot, ebx = 0, esi = VehicleRenderConn
void __declspec(naked) VehicleRenderConn_Unload_SkinSlotCodeCave()
{
	_asm
	{
		push eax
		call VehicleRenderConn_GiveBackSkinSlot
		add esp, 0x04
		mov dword ptr ds : [esi + 0x68], ebx

		push 0x75C524
		retn
	}
}

void VehicleRenderConn_SkinSlots_Init()
{
	injector::MakeJMP(0x75D29E, VehicleRenderConn_Load_SkinSlotCodeCave, true); // VehicleRenderConn::Load
	injector::MakeJMP(0x75C50B, VehicleRenderConn_Unload_SkinSlotCodeCave, true); // VehicleRenderConn::Unload
	VehicleRenderConn_UsesSkinSlotList = true;
}

// Traffic repaint
// A traffic car that drives out of range isn't unloaded: AITrafficManager::SpawnTraffic places the same car again later, repaired, through IVehicle::Activate.
// With RandomizeTraffic = 2, a car of a random-in-traffic type rolls a new paint there and composites its skin (DUMMY_SKINn) again, so it comes back in another colour.
// A new car isn't loaded yet when it's first activated, and its load rolls a paint.
#define PVEHICLE_IVEHICLE_WORLD_ID -0x20 // PhysicsObject::mWorldID (PVehicle + 0x8C), from PVehicle's IVehicle (PVehicle + 0xAC)
#define PVEHICLE_IVEHICLE_PHYSICS_MODE 0xAC // PVehicle::mPhysicsMode, 0 = PHYSICS_MODE_INACTIVE
#define VEHICLERENDERCONN_STATE 0x28 // VehicleRenderConn::eState: S_None, S_Loading, S_Loaded, S_Updated
#define VEHICLERENDERCONN_WORLD_ID 0x30 // mWorldRef.mWorldID

void(__thiscall* PVehicle_Activate)(BYTE* ivehicle) = (void(__thiscall*)(BYTE*))0x6693A0;
int(*CompositeSkin_FromRideInfo)(RideInfo* ride_info) = (int(*)(RideInfo*))0x749520; // CompositeSkin(RideInfo*)

void __fastcall PVehicle_Activate_TrafficRepaint(BYTE* ivehicle, void* EDX_Unused)
{
	bool was_inactive = *(int*)(ivehicle + PVEHICLE_IVEHICLE_PHYSICS_MODE) == 0;

	PVehicle_Activate(ivehicle);

	if (!was_inactive) return;

	BYTE* conn = (BYTE*)VehicleRenderConn_Find(*(unsigned int*)(ivehicle + PVEHICLE_IVEHICLE_WORLD_ID));
	if (!conn || *(int*)(conn + VEHICLERENDERCONN_STATE) < 2) return; // Not loaded

	int car_type = *(int*)(conn + VEHICLERENDERCONN_CAR_TYPE);
	RideInfo* ride_info = *(RideInfo**)(conn + VEHICLERENDERCONN_RIDE_INFO);
	if (!ride_info || ride_info->mMyCarRenderUsage != 4 || !ride_info->mCompositeSkinHash) return; // Traffic with a skin only
	if (car_type < 0 || car_type >= CarCount || !ShouldRandomizeInTraffic(car_type)) return;

	CarPart* old_paint = RideInfo_GetPart(ride_info, CARSLOTID_BASE_PAINT);
	RideInfo_SetRandomPart(ride_info, CARSLOTID_BASE_PAINT, -1);
	CompositeSkin_FromRideInfo(ride_info);

	if (TraceTrafficPaint)
		PaintTrace_Log("Reuse %s (type %d) as AITraffic: paint %s -> %s, skin slot %d",
			PaintTrace_CarTypeName(car_type), car_type, PaintTrace_PartName(old_paint), PaintTrace_PartName(RideInfo_GetPart(ride_info, CARSLOTID_BASE_PAINT)),
			*(int*)(conn + VEHICLERENDERCONN_SKIN_SLOT));
}

void VehicleRenderConn_TrafficRepaint_Init()
{
	injector::WriteMemory<void*>(0x8AA8A8, PVehicle_Activate_TrafficRepaint, true); // PVehicle::IVehicle vtable: Activate
}
