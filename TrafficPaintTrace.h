#pragma once

#include "stdafx.h"
#include "stdio.h"
#include <windows.h>
#include "includes\injector\injector.hpp"
#include "InGameTypes.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"

// Traffic paint trace
// Appends to NFSMWUnlimiterPaintTrace.log next to the settings: every car VehicleRenderConn::Load makes, with its usage, the paint
// RandomizeTraffic rolled for it, the paint it ends up with, and the skin slot it gets; and every skin slot given back.
// - RideInfo_SetStockParts_Traffic rolls a paint only for traffic car types with RandomizeInTraffic, when the usage is AI traffic.
//   A customization record (racers, NIS cars) is written over it afterwards.
// - PVehicle_Activate_TrafficRepaint rolls a new paint when the traffic manager places a car of those types again, and logs a "Reuse" line.
// - CarInfo_IsSkinned_Traffic makes those whole car types skinned, whatever their usage. Skinned cars take a skin slot (DUMMY_SKINn),
//   from Unlimiter's list (1 to CarSkinCount, or as many DUMMY_SKINn textures as there are) with CarSkinFix or RandomizeTraffic, else from VehicleRenderConn::mOpenSkinSlots (slots 1-12).
//   Two cars on the same slot, or a slot's skin left from its last car, would show one car's paint on another.

FILE* PaintTraceFile = nullptr;
DWORD PaintTraceStartTime = 0;

void PaintTrace_Log(const char* format, ...)
{
	if (!PaintTraceFile)
	{
		auto path = CurrentWorkingDirectory / "NFSMWUnlimiterPaintTrace.log";
		PaintTraceFile = _wfopen(path.c_str(), L"a"); // Appended to, so the traces of earlier runs are kept
		if (!PaintTraceFile) return;
		PaintTraceStartTime = GetTickCount();

		SYSTEMTIME now;
		GetLocalTime(&now);
		fprintf(PaintTraceFile, "\n==== %04d-%02d-%02d %02d:%02d:%02d ====\n", now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute, now.wSecond);
	}

	fprintf(PaintTraceFile, "[%9.3f] ", (GetTickCount() - PaintTraceStartTime) / 1000.0f);

	va_list args;
	va_start(args, format);
	vfprintf(PaintTraceFile, format, args);
	va_end(args);

	fputc('\n', PaintTraceFile);
	fflush(PaintTraceFile); // Keep what's written if the game crashes
}

#define _VehicleRenderConn_mOpenSkinSlots 0x903690

// Unlimiter's skin slot list, when CarSkinFix or RandomizeTraffic is on (VehicleRenderConn.h)
extern bool VehicleRenderConn_UsesSkinSlotList;
int VehicleRenderConn_GetNumSkinSlotsInUse();
int VehicleRenderConn_GetNumSkinSlots();
void VehicleRenderConn_Unload_SkinSlotCodeCave();

// The open slots: how many are in use (of CarSkinCount, capped at the DUMMY_SKINn textures there are), or the game's mask
const char* PaintTrace_SkinSlots(char* buffer)
{
	if (VehicleRenderConn_UsesSkinSlotList) sprintf(buffer, "%d of %d in use", VehicleRenderConn_GetNumSkinSlotsInUse(), VehicleRenderConn_GetNumSkinSlots());
	else sprintf(buffer, "open 0x%03X", *(DWORD*)_VehicleRenderConn_mOpenSkinSlots);
	return buffer;
}
#define VEHICLERENDERCONN_CAR_TYPE 0x2C   // CarType
#define VEHICLERENDERCONN_RIDE_INFO 0x40  // RideInfo*
#define VEHICLERENDERCONN_SKIN_SLOT 0x68  // DUMMY_SKIN number, 0 = none

// The chained VehicleRenderConn::Load calls (CarRenderConn and HeliRenderConn constructors)
int(__thiscall* PaintTrace_VehicleRenderConn_Load_Car)(BYTE*, unsigned int, int, int, void*) = nullptr;
int(__thiscall* PaintTrace_VehicleRenderConn_Load_Heli)(BYTE*, unsigned int, int, int, void*) = nullptr;

const char* PaintTrace_UsageName(int usage)
{
	static const char* names[] = { "Player", "RemotePlayer", "AIRacer", "AICop", "AITraffic", "AIHeli", "NISCar" };
	return usage >= 0 && usage < 7 ? names[usage] : "Invalid";
}

const char* PaintTrace_CarTypeName(int car_type)
{
	return car_type >= 0 && car_type < CarCount ? CarTypeInfoArray[car_type].CarTypeName : "(no car type)";
}

const char* PaintTrace_PartName(CarPart* part)
{
	if (!part) return "(none)";
	const char* name = CarPart_GetName(part);
	return name ? name : "(no name)";
}

int PaintTrace_Load(BYTE* conn, unsigned int a1, int usage, int commit, void* record, bool heli)
{
	char slots_before[32], slots_after[32];
	PaintTrace_SkinSlots(slots_before);
	RideInfo_TrafficRandomPaint = nullptr;

	int result = heli ? PaintTrace_VehicleRenderConn_Load_Heli(conn, a1, usage, commit, record) : PaintTrace_VehicleRenderConn_Load_Car(conn, a1, usage, commit, record);

	int car_type = *(int*)(conn + VEHICLERENDERCONN_CAR_TYPE);
	RideInfo* ride_info = *(RideInfo**)(conn + VEHICLERENDERCONN_RIDE_INFO);
	int skin_slot = *(int*)(conn + VEHICLERENDERCONN_SKIN_SLOT);
	CarPart* rolled = RideInfo_TrafficRandomPaint;
	RideInfo_TrafficRandomPaint = nullptr;

	bool random_type = car_type >= 0 && car_type < CarCount && ShouldRandomizeInTraffic(car_type);

	// Plain traffic of types that never get random paint says nothing about this
	if (usage == 4 && !random_type && !skin_slot && !rolled) return result;

	CarPart* paint = ride_info ? RideInfo_GetPart(ride_info, CARSLOTID_BASE_PAINT) : nullptr;

	PaintTrace_Log("Load %s (type %d) as %s%s%s: rolled paint %s, final paint %s, skin slot %d (slots %s -> %s)%s",
		PaintTrace_CarTypeName(car_type), car_type, PaintTrace_UsageName(usage), record ? ", with customization record" : "", random_type ? ", random-in-traffic type" : "",
		rolled ? PaintTrace_PartName(rolled) : "(none)", PaintTrace_PartName(paint),
		skin_slot, slots_before, PaintTrace_SkinSlots(slots_after),
		(rolled && usage != 4) ? "  <-- RANDOM PAINT ON A NON-TRAFFIC CAR" : "");

	if (ride_info && ride_info->SkinType && !skin_slot) PaintTrace_Log("  skinned ride without a skin slot");
	if (random_type && usage != 4 && skin_slot) PaintTrace_Log("  non-traffic car of a random-in-traffic type took skin slot %d", skin_slot);

	return result;
}

int __fastcall PaintTrace_Load_Car(BYTE* conn, void* EDX_Unused, unsigned int a1, int usage, int commit, void* record)
{
	return PaintTrace_Load(conn, a1, usage, commit, record, false);
}

int __fastcall PaintTrace_Load_Heli(BYTE* conn, void* EDX_Unused, unsigned int a1, int usage, int commit, void* record)
{
	return PaintTrace_Load(conn, a1, usage, commit, record, true);
}

void __cdecl PaintTrace_SlotReleased(BYTE* conn, int skin_slot)
{
	int car_type = *(int*)(conn + VEHICLERENDERCONN_CAR_TYPE);
	char slots[32];
	PaintTrace_Log("Unload %s (type %d): skin slot %d given back (slots %s before)", PaintTrace_CarTypeName(car_type), car_type, skin_slot, PaintTrace_SkinSlots(slots));
}

// 0x75C50B: VehicleRenderConn::Unload, giving the skin slot back (to Unlimiter's list or the game's mask). eax = skin slot, esi = VehicleRenderConn
void __declspec(naked) PaintTrace_UnloadCodeCave()
{
	_asm
	{
		pushad
		push eax
		push esi
		call PaintTrace_SlotReleased
		add esp, 0x08
		popad

		cmp byte ptr ds : [VehicleRenderConn_UsesSkinSlotList], 0
		jz loc_game_mask
		jmp VehicleRenderConn_Unload_SkinSlotCodeCave

		loc_game_mask:
		lea ecx, [eax - 1]
		mov eax, dword ptr ds : [_VehicleRenderConn_mOpenSkinSlots]
		push 0x75C513
		retn
	}
}

void TrafficPaintTrace_Init()
{
	PaintTrace_VehicleRenderConn_Load_Car = (decltype(PaintTrace_VehicleRenderConn_Load_Car))injector::GetBranchDestination(0x75D695, true).get_raw<void>();
	PaintTrace_VehicleRenderConn_Load_Heli = (decltype(PaintTrace_VehicleRenderConn_Load_Heli))injector::GetBranchDestination(0x75D9EF, true).get_raw<void>();
	injector::MakeCALL(0x75D695, PaintTrace_Load_Car, true); // CarRenderConn::CarRenderConn
	injector::MakeCALL(0x75D9EF, PaintTrace_Load_Heli, true); // HeliRenderConn::HeliRenderConn
	injector::MakeJMP(0x75C50B, PaintTrace_UnloadCodeCave, true); // VehicleRenderConn::Unload

	PaintTrace_Log("Traffic paint trace started (RandomizeTraffic = %d, CarSkinFix = %d, CarSkinCount = %d)", RandomizeTraffic, CarSkinFix, CarSkinCount);
}
