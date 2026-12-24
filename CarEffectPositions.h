#pragma once

#include "stdafx.h"
#include "stdio.h"
#include <unordered_map>
#include <math.h>
#include <float.h>
#include <vector>
#include "includes\injector\injector.hpp"
#include "InGameTypes.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"

// Car effect positions
// CarRenderInfo::InitEmitterPositions fills CarRenderInfo::EmitterPositionList, one list per CarEffectPosition, once per car.
// FXMarkerNameHashMappings (0x8B2C30, a CarFXPosInfo per CarEffectPosition) says where each comes from:
// - CARFXPOS_NONE to CARFXPOS_ENGINE are computed from the wheel positions CarRenderConn::OnLoaded passes. CARFXPOS_ENGINE is the
//   middle of the front wheels, raised by 0.2 x the distance between them.
// - CARFXPOS_EXHAUST reads the EXHAUST, LEFT_EXHAUST and RIGHT_EXHAUST markers.
// - The game gives all the others no marker names, so their lists stay empty. CarEffectPositions_Init names them below.
// ENGINE markers on any of the car's models replace the computed engine position.
// Readers: CarRenderConn::OnLoaded puts the engine effects on CARFXPOS_ENGINE and the pipe effects on CARFXPOS_EXHAUST,
// CarRenderInfo::Render draws the license plate model on CARFXPOS_LICENSE_PLATE_REAR (and the rewrite also on _FRONT),
// and the break effects below run on CARFXPOS_RADIATOR to CARFXPOS_LICENSE_PLATE_REAR.

enum CarEffectPosition
{
	CARFXPOS_NONE = 0,
	CARFXPOS_FRONT_TIRES = 1,
	CARFXPOS_REAR_TIRES = 2,
	CARFXPOS_LEFT_TIRES = 3,
	CARFXPOS_RIGHT_TIRES = 4,
	CARFXPOS_TIRE_FL = 5,
	CARFXPOS_TIRE_FR = 6,
	CARFXPOS_TIRE_RR = 7,
	CARFXPOS_TIRE_RL = 8,
	CARFXPOS_ENGINE = 9,
	CARFXPOS_EXHAUST = 10,
	CARFXPOS_RADIATOR = 11,
	CARFXPOS_WINDSHIELD = 12,
	CARFXPOS_WINDOW_REAR = 13,
	CARFXPOS_WINDOW_LEFT_FRONT = 14,
	CARFXPOS_WINDOW_LEFT_REAR = 15,
	CARFXPOS_WINDOW_RIGHT_FRONT = 16,
	CARFXPOS_WINDOW_RIGHT_REAR = 17,
	CARFXPOS_HEADLIGHT = 18,
	CARFXPOS_HEADLIGHT_LEFT = 19,
	CARFXPOS_HEADLIGHT_RIGHT = 20,
	CARFXPOS_BRAKELIGHT = 21,
	CARFXPOS_BRAKELIGHT_LEFT = 22,
	CARFXPOS_BRAKELIGHT_RIGHT = 23,
	CARFXPOS_SIDE_MIRROR_LEFT = 24,
	CARFXPOS_SIDE_MIRROR_RIGHT = 25,
	CARFXPOS_LICENSE_PLATE_FRONT = 26,
	CARFXPOS_LICENSE_PLATE_REAR = 27,
	NUM_CARFXPOS = 28,
};

// FXMarkerNameHashMappings entry (PC 0x14)
struct CarFXPosInfo
{
	unsigned int position_marker_hashes[4];         // 0x0000
	unsigned char marker_count;                     // 0x0010, 0xFF: computed
};

#define _FXMarkerNameHashMappings 0x8B2C30
#define _CarEmitterPositionSlotPool 0x9B0950

void(__thiscall* CarRenderInfo_InitEmitterPositions_Game)(CarRenderInfo*, bVector4*) = nullptr; // Chained in CarEffectPositions_Init
int(__thiscall* CarRenderInfo_GetEmitterPositions)(CarRenderInfo*, CarEmitterPositionList*, const unsigned int*, int) = (int(__thiscall*)(CarRenderInfo*, CarEmitterPositionList*, const unsigned int*, int))0x7445C0;
void(__cdecl* bFree_SlotPool)(void*, void*) = (void(__cdecl*)(void*, void*))0x463CA0;

// Puts the positions of the given markers in a list in place of what it holds, if the car has any of them
void CarEffectPositions_ReplaceWithMarkers(CarRenderInfo* car_render_info, int position, const unsigned int* marker_hashes, int num_marker_hashes)
{
	CarEmitterPositionList markers;
	markers.Head = markers.Tail = (CarEmitterPosition*)&markers;
	if (!CarRenderInfo_GetEmitterPositions(car_render_info, &markers, marker_hashes, num_marker_hashes)) return;

	CarEmitterPositionList* list = &car_render_info->EmitterPositionList[position];
	void* pool = *(void**)_CarEmitterPositionSlotPool;
	for (CarEmitterPosition* emitter_position = list->Head; emitter_position != (CarEmitterPosition*)list;)
	{
		CarEmitterPosition* next = emitter_position->Next;
		bFree_SlotPool(pool, emitter_position);
		emitter_position = next;
	}

	list->Head = markers.Head;
	list->Tail = markers.Tail;
	list->Tail->Next = (CarEmitterPosition*)list;
}

// License plates from the meshes
// Stock cars have no plate markers, but their plates are baked into a model (BODY or BASE, a damage part on cop cars):
// a 2-triangle quad textured LICENSEPLATE. A side with no FRONT/REAR_LICENSE_PLATE marker gets a position on each such quad
// of the car's models at the lowest LOD, front or rear by which half it's in (CarLicensePlates_Update).
// The plate model is drawn on the plate positions' marker matrices, and the plate effects use them too, so each quad gets a marker of its own,
// named LICENSEPLATE, the way a plate marker would be placed: the car's axes on a rear plate, turned around Z on a front one,
// tilted like the quad (X into the car, Z up).
#define STRINGHASH_LICENSEPLATE 0x4C95C6F8
#define CAR_MESH_PLATES_MAX 8

void*(__cdecl* bOMalloc_SlotPool)(void*) = (void*(__cdecl*)(void*))0x466340;

struct CarMeshPlates
{
	ePositionMarker markers[CAR_MESH_PLATES_MAX];
	int count;
};

// eSolidPlatInfo (PC 0x30): NumMeshEntries +0x10, MeshEntryTable +0x14, IndexData +0x24 (eSolidPlatInterface::LoaderPlatChunks, 0x6E3EE0)
// eSolidMeshEntry (PC 0x68): texture index +0x18, Effect +0x34 (vertex size at +8), VertexData +0x4C, VertexDataSize +0x50,
// first index +0x44, index count +0x5C. Mesh entries with the same effect share the first one's vertices.
// Finds the LICENSEPLATE quads of a solid, as markers at their middle with X into the car and Z up
void CarMeshPlates_FindInSolid(eSolid* solid, CarMeshPlates* plates)
{
	BYTE* plat_info = (BYTE*)solid->PlatInfo;
	if (!plat_info || !solid->pTextureTable) return;

	int num_entries = *(int*)(plat_info + 0x10);
	BYTE* entries = *(BYTE**)(plat_info + 0x14);
	unsigned short* indices = *(unsigned short**)(plat_info + 0x24);
	if (!entries || !indices) return;

	for (int i = 0; i < num_entries && plates->count < CAR_MESH_PLATES_MAX; i++)
	{
		BYTE* entry = entries + i * 0x68;
		BYTE texture = entry[0x18];
		if (texture >= (BYTE)solid->NumTextureTableEntries || solid->pTextureTable[texture].NameHash != STRINGHASH_LICENSEPLATE) continue;

		BYTE* head = entry;
		for (int j = i; j >= 0 && !*(void**)(entries + j * 0x68 + 0x4C); j--) head = entries + (j - 1) * 0x68;
		if (head < entries) continue;

		BYTE* effect = *(BYTE**)(head + 0x34);
		BYTE* vertices = *(BYTE**)(head + 0x4C);
		int stride = effect ? *(int*)(effect + 8) : 0;
		if (!vertices || stride < 12 || stride > 256) continue;
		int num_vertices = *(int*)(head + 0x50) / stride;

		int first = *(int*)(entry + 0x44);
		int count = *(int*)(entry + 0x5C);
		if (first < 0 || count < 3) continue;

		float min[3] = { FLT_MAX, FLT_MAX, FLT_MAX }, max[3] = { -FLT_MAX, -FLT_MAX, -FLT_MAX };
		float corners[3][3];
		bool valid = true;
		for (int k = 0; k < count; k++)
		{
			unsigned short index = indices[first + k];
			if (index >= num_vertices) { valid = false; break; }
			float* position = (float*)(vertices + index * stride);
			for (int axis = 0; axis < 3; axis++)
			{
				if (position[axis] < min[axis]) min[axis] = position[axis];
				if (position[axis] > max[axis]) max[axis] = position[axis];
				if (k < 3) corners[k][axis] = position[axis];
			}
		}
		if (!valid) continue;

		float center[3] = { (min[0] + max[0]) * 0.5f, (min[1] + max[1]) * 0.5f, (min[2] + max[2]) * 0.5f };

		bool seen = false; // The same plate on another model
		for (int k = 0; k < plates->count; k++)
		{
			bMatrix4& m = plates->markers[k].Matrix;
			if (fabsf(m.v3.x - center[0]) < 0.05f && fabsf(m.v3.y - center[1]) < 0.05f && fabsf(m.v3.z - center[2]) < 0.05f) seen = true;
		}
		if (seen) continue;

		// Facing: the first triangle's normal, turned out of the car
		float e1[3] = { corners[1][0] - corners[0][0], corners[1][1] - corners[0][1], corners[1][2] - corners[0][2] };
		float e2[3] = { corners[2][0] - corners[0][0], corners[2][1] - corners[0][1], corners[2][2] - corners[0][2] };
		float n[3] = { e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0] };
		float length = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
		if (length < 1e-6f) { n[0] = center[0] >= 0.0f ? 1.0f : -1.0f; n[1] = n[2] = 0.0f; }
		else { n[0] /= length; n[1] /= length; n[2] /= length; }
		if (n[0] * center[0] < 0.0f) { n[0] = -n[0]; n[1] = -n[1]; n[2] = -n[2]; }

		// Up: Z, square to the facing
		float d = n[2];
		float up[3] = { -n[0] * d, -n[1] * d, 1.0f - n[2] * d };
		length = sqrtf(up[0] * up[0] + up[1] * up[1] + up[2] * up[2]);
		if (length < 1e-6f) { up[0] = 0.0f; up[1] = 0.0f; up[2] = 1.0f; length = 1.0f; }
		up[0] /= length; up[1] /= length; up[2] /= length;
		float x[3] = { -n[0], -n[1], -n[2] }; // Into the car
		float y[3] = { up[1] * x[2] - up[2] * x[1], up[2] * x[0] - up[0] * x[2], up[0] * x[1] - up[1] * x[0] }; // Z x X

		ePositionMarker& marker = plates->markers[plates->count++];
		memset(&marker, 0, sizeof(marker));
		marker.NameHash = STRINGHASH_LICENSEPLATE;
		marker.Matrix.v0 = bVector4(x[0], x[1], x[2], 0.0f);
		marker.Matrix.v1 = bVector4(y[0], y[1], y[2], 0.0f);
		marker.Matrix.v2 = bVector4(up[0], up[1], up[2], 0.0f);
		marker.Matrix.v3 = bVector4(center[0], center[1], center[2], 1.0f);
	}
}

// The plate effect lists (CARFXPOS_LICENSE_PLATE_FRONT/_REAR) get the plate model's positions, once the car's effect lists are set up
// (cars in the world only, CarRenderConn::OnLoaded) and again whenever those positions change
void CarEffectPositions_SetPlatePositions(CarRenderInfo* car_render_info)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (!extra || !car_render_info->mEmitterPositionsInitialized) return;

	void* pool = *(void**)_CarEmitterPositionSlotPool;
	for (int side = 0; side < 2; side++)
	{
		CarEmitterPositionList* list = &car_render_info->EmitterPositionList[side == 0 ? CARFXPOS_LICENSE_PLATE_FRONT : CARFXPOS_LICENSE_PLATE_REAR];
		for (CarEmitterPosition* emitter_position = list->Head; emitter_position != (CarEmitterPosition*)list;)
		{
			CarEmitterPosition* next = emitter_position->Next;
			bFree_SlotPool(pool, emitter_position);
			emitter_position = next;
		}
		list->Head = list->Tail = (CarEmitterPosition*)list;

		for (int i = 0; i < extra->NumLicensePlateMarkers[side]; i++)
		{
			ePositionMarker* marker = extra->LicensePlateMarkers[side][i];
			CarEmitterPosition* emitter_position = (CarEmitterPosition*)bOMalloc_SlotPool(pool);
			if (!emitter_position) break;
			emitter_position->X = marker->Matrix.v3.x;
			emitter_position->Y = marker->Matrix.v3.y;
			emitter_position->Z = marker->Matrix.v3.z;
			emitter_position->PositionMarker = marker;

			list->Tail->Next = emitter_position;
			list->Tail = emitter_position;
			emitter_position->Next = (CarEmitterPosition*)list;
		}
	}
}

// License plate positions for the plate model, in CarRenderInfoExtra (front, rear)
void CarLicensePlates_Release(CarRenderInfo* car_render_info)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (!extra) return;

	if (extra->LicensePlateMeshMarkers) _aligned_free(extra->LicensePlateMeshMarkers);
	extra->LicensePlateMeshMarkers = nullptr;
	extra->NumLicensePlateMarkers[0] = extra->NumLicensePlateMarkers[1] = 0;
}

void CarLicensePlates_Find(CarRenderInfo* car_render_info)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (!extra) return;
	CarLicensePlates_Release(car_render_info);

	// FRONT_LICENSE_PLATE: DAMAGE_BUSHGUARD > DAMAGE_FRONT_BUMPER > BODY > BASE, REAR_LICENSE_PLATE: DAMAGE_TRUNK > DAMAGE_REAR_BUMPER > BODY > BASE
	DWORD marker_hashes[2] = { CT_bStringHash("FRONT_LICENSE_PLATE"), CT_bStringHash("REAR_LICENSE_PLATE") };
	int* marker_slots[2] = { FrontLicensePlateMarkerSlots, RearLicensePlateMarkerSlots };
	for (int side = 0; side < 2; side++)
	{
		ePositionMarker* marker = extra->FindPartMarker(marker_hashes[side], marker_slots[side]);
		if (marker) extra->LicensePlateMarkers[side][extra->NumLicensePlateMarkers[side]++] = marker;
	}
	// Else the plates baked into the meshes (LICENSEPLATE), for a side with no markers ([CarRenderInfo] CalculatePlateMarkersFromMesh, [Debug] DisableCalculatePlateMarkersFromMesh)
	RideInfo* ride_info = car_render_info->pRideInfo;
	if (!ride_info) return;
	CarRenderInfoSection& car_config = CarConfigs[ride_info->Type].CarRenderInfo;
	if ((!extra->NumLicensePlateMarkers[0] || !extra->NumLicensePlateMarkers[1]) && car_config.CalculatePlateMarkersFromMesh && !DisableCalculatePlateMarkersFromMesh)
	{
		CarMeshPlates* plates = (CarMeshPlates*)_aligned_malloc(sizeof(CarMeshPlates), 16);
		if (plates)
		{
			plates->count = 0;
			for (int slot = 0; slot < 76; slot++)
			{
				if (slot == CARSLOTID_LICENSE_PLATE) continue;
				eModel* model = CarPartModel_GetModel(&car_render_info->mCarPartModels[slot][0][car_render_info->mMinLodLevel]);
				if (model && model->Solid) CarMeshPlates_FindInSolid(model->Solid, plates);
			}

			bool had_markers[2] = { extra->NumLicensePlateMarkers[0] != 0, extra->NumLicensePlateMarkers[1] != 0 };
			int used = 0;
			for (int i = 0; i < plates->count; i++)
			{
				int side = plates->markers[i].Matrix.v3.x >= 0.0f ? 0 : 1;
				if (had_markers[side] || extra->NumLicensePlateMarkers[side] >= LICENSE_PLATE_MAX_POSITIONS) continue;
				extra->LicensePlateMarkers[side][extra->NumLicensePlateMarkers[side]++] = &plates->markers[i];
				used++;
			}

			if (used) extra->LicensePlateMeshMarkers = plates;
			else _aligned_free(plates);
		}
	}

	// Still nothing: the car's origin, like the game does for a spoiler or roof scoop without a marker, unless [CarRenderInfo] HideNoMarkerFront/RearPlate hides the plate
	static ePositionMarker origin_markers[2];
	bool hide_no_marker[2] = { car_config.HideNoMarkerFrontPlate, car_config.HideNoMarkerRearPlate };
	for (int side = 0; side < 2; side++)
	{
		if (extra->NumLicensePlateMarkers[side] || hide_no_marker[side]) continue;
		ePositionMarker* marker = &origin_markers[side];
		memset(marker, 0, sizeof(ePositionMarker));
		marker->NameHash = marker_hashes[side];
		CarRenderInfo_IdentityMatrix(&marker->Matrix);
		extra->LicensePlateMarkers[side][extra->NumLicensePlateMarkers[side]++] = marker;
	}
}

void CarLicensePlates_Update(CarRenderInfo* car_render_info)
{
	CarLicensePlates_Find(car_render_info);
	CarEffectPositions_SetPlatePositions(car_render_info); // Its list still points to the old mesh plates
}

// Break effects
// When a part breaks, the emitter group the car's [Effects] key names fires once on every position of its list,
// the way CarRenderConn::UpdateEffects fires the miss shift effect on the exhausts. The radiator effect runs instead as long as it's broken,
// the way the engine damage effects run.
// A part is broken when its damage part (cop cars) is, or else when its zone of the car's damage info (Pkt_Car_Service::mDamageInfo,
// 3 bits each) is above 1, which is when CarRenderInfo::SetPlayerDamage breaks the racers' glass.
// Parts that have no damage of their own follow the part or zone they're on: the radiator and the front plate the front bumper,
// the rear plate the rear bumper, the rear window the trunk, the mirrors the front doors (front left and right zones).
// Lights use the broken lights the car service packet has, which DamageLights fills from the zones too (CarRenderInfo_SetPlayerDamage_Hook).
#define DAMAGE_ZONE_FRONT 0
#define DAMAGE_ZONE_REAR 3
#define DAMAGE_ZONE_FRONT_LEFT 12
#define DAMAGE_ZONE_FRONT_RIGHT 15
#define DAMAGE_ZONE_REAR_LEFT 18
#define DAMAGE_ZONE_REAR_RIGHT 21

struct CarBreakEffect
{
	int position;
	unsigned int marker_hash; // Only the positions of this marker, 0 for all
	unsigned int EffectsSection::* key;
	int damage_slot;          // Broken when its damage level is 1 or more, -1 for none
	int damage_zone;          // Bit of its zone in the damage info, used when there's no damage part, -1 for none
	unsigned int light_mask;  // Broken lights bits (LIGHT_LHEAD etc.), 0 for none
	bool continuous;          // Runs while broken instead of firing once
};

const CarBreakEffect CarBreakEffects[] =
{
	{ CARFXPOS_RADIATOR, 0, &EffectsSection::Radiator, CARSLOTID_DAMAGE_FRONT_BUMPER, DAMAGE_ZONE_FRONT, 0, true },
	{ CARFXPOS_WINDSHIELD, 0, &EffectsSection::Windshield, CARSLOTID_DAMAGE_FRONT_WINDOW, DAMAGE_ZONE_FRONT, 0, false },
	{ CARFXPOS_WINDOW_REAR, 0, &EffectsSection::WindowRear, CARSLOTID_DAMAGE_TRUNK, DAMAGE_ZONE_REAR, 0, false },
	{ CARFXPOS_WINDOW_LEFT_FRONT, 0, &EffectsSection::WindowLeftFront, CARSLOTID_DAMAGE_FRONT_LEFT_WINDOW, DAMAGE_ZONE_FRONT_LEFT, 0, false },
	{ CARFXPOS_WINDOW_LEFT_REAR, 0, &EffectsSection::WindowLeftRear, CARSLOTID_DAMAGE_REAR_LEFT_WINDOW, DAMAGE_ZONE_REAR_LEFT, 0, false },
	{ CARFXPOS_WINDOW_RIGHT_FRONT, 0, &EffectsSection::WindowRightFront, CARSLOTID_DAMAGE_FRONT_RIGHT_WINDOW, DAMAGE_ZONE_FRONT_RIGHT, 0, false },
	{ CARFXPOS_WINDOW_RIGHT_REAR, 0, &EffectsSection::WindowRightRear, CARSLOTID_DAMAGE_REAR_RIGHT_WINDOW, DAMAGE_ZONE_REAR_RIGHT, 0, false },
	{ CARFXPOS_HEADLIGHT_LEFT, 0, &EffectsSection::HeadlightLeft, -1, -1, 0x1, false },
	{ CARFXPOS_HEADLIGHT_RIGHT, 0, &EffectsSection::HeadlightRight, -1, -1, 0x2, false },
	{ CARFXPOS_HEADLIGHT, CT_bStringHash("CENTRE_HEADLIGHT"), &EffectsSection::HeadlightCentre, -1, -1, 0x4, false },
	{ CARFXPOS_BRAKELIGHT_LEFT, 0, &EffectsSection::BrakelightLeft, -1, -1, 0x8, false },
	{ CARFXPOS_BRAKELIGHT_RIGHT, 0, &EffectsSection::BrakelightRight, -1, -1, 0x10, false },
	{ CARFXPOS_BRAKELIGHT, CT_bStringHash("CENTRE_BRAKELIGHT"), &EffectsSection::BrakelightCentre, -1, -1, 0x20, false },
	{ CARFXPOS_SIDE_MIRROR_LEFT, 0, &EffectsSection::SideMirrorLeft, CARSLOTID_DAMAGE_LEFT_DOOR, DAMAGE_ZONE_FRONT_LEFT, 0, false },
	{ CARFXPOS_SIDE_MIRROR_RIGHT, 0, &EffectsSection::SideMirrorRight, CARSLOTID_DAMAGE_RIGHT_DOOR, DAMAGE_ZONE_FRONT_RIGHT, 0, false },
	{ CARFXPOS_LICENSE_PLATE_FRONT, 0, &EffectsSection::LicensePlateFront, CARSLOTID_DAMAGE_FRONT_BUMPER, DAMAGE_ZONE_FRONT, 0, false },
	{ CARFXPOS_LICENSE_PLATE_REAR, 0, &EffectsSection::LicensePlateRear, CARSLOTID_DAMAGE_REAR_BUMPER, DAMAGE_ZONE_REAR, 0, false },
};
#define NUM_CAR_BREAK_EFFECTS (sizeof(CarBreakEffects) / sizeof(CarBreakEffects[0]))

// VehicleRenderConn::Effect (PC 0x60)
struct __declspec(align(16)) CarBreakEffectInstance
{
	void* Next;                                     // 0x0000 bTNode
	void* Prev;                                     // 0x0004
	char _pad08[8];                                 // 0x0008
	bMatrix4 mLocalMatrix;                          // 0x0010
	void* mEmitterGroup;                            // 0x0050, cleared by HandleEmitterGroupDelete
	unsigned int mKey;                              // 0x0054
	char _pad58[8];                                 // 0x0058
};

void(__thiscall* VehicleRenderConn_Effect_Fire)(CarBreakEffectInstance*, bMatrix4*, unsigned int, float, bVector3*) = (void(__thiscall*)(CarBreakEffectInstance*, bMatrix4*, unsigned int, float, bVector3*))0x744980;
void(__thiscall* VehicleRenderConn_Effect_Update)(CarBreakEffectInstance*, bMatrix4*, unsigned int, float, float, bVector3*) = (void(__thiscall*)(CarBreakEffectInstance*, bMatrix4*, unsigned int, float, float, bVector3*))0x744A50;
void(__thiscall* EmitterGroup_Disable)(void*) = (void(__thiscall*)(void*))0x503C50;
void(__thiscall* CarRenderConn_UpdateEffects_Game)(void*, BYTE*, float) = nullptr; // Chained in CarEffectPositions_Init
void(__thiscall* CarRenderInfo_Destructor_Game)(CarRenderInfo*) = nullptr; // Chained in CarEffectPositions_Init

// Falling parts ([Effects] SideMirrorsFall, LicensePlatesFall; CarRenderInfoRenderRewrite only)
// A broken mirror or plate drops from where it was with the car's velocity, tumbling, and keeps falling (through the road)
// for a while, then is gone until the car is repaired. A car that's first seen with it broken has it gone.
#define CAR_FALLING_PART_SPIN 7.0f       // Radians per second, around the car's Y axis
#define CAR_FALLING_PART_FALL_TIME 2.0f  // Seconds until it's gone

enum CarFallingPartID
{
	FALLING_SIDE_MIRROR_LEFT,
	FALLING_SIDE_MIRROR_RIGHT,
	FALLING_LICENSE_PLATE_FRONT,
	FALLING_LICENSE_PLATE_REAR,
	NUM_FALLING_PARTS
};

enum CarFallingPartStage
{
	FALL_ATTACHED,
	FALL_FALLING,
	FALL_GONE
};

struct CarFallingPart
{
	int stage = FALL_ATTACHED;
	float time = 0.0f;      // Since it broke
	bool captured = false;  // car_matrix is set
	bMatrix4 car_matrix;    // The car's matrix in the first frame drawn after it broke
	bVector3 velocity;      // The car's when it broke
};

// The game's gravity for cars (rigidbodyspecs/cars GRAVITY, which RigidBody::GetGravity reads; negative), -9.81 if it can't be read
float CarFallingParts_GetGravity()
{
	static float Gravity = -9.81f;
	static bool Read = false;
	if (Read) return Gravity;

	Attrib_Collection* collection = Attrib_FindCollection(Attrib_StringToKey("rigidbodyspecs"), Attrib_StringToKey("cars"));
	if (!collection) return Gravity; // Not loaded yet, try again next time

	Attrib_Instance rigidbodyspecs;
	Attrib_Instance_ctInstance(&rigidbodyspecs, collection, 0, 0);
	float* GravityPtr = (float*)Attrib_Instance_GetAttributePointer(&rigidbodyspecs, Attrib_StringToKey("GRAVITY"), 0);
	if (GravityPtr) Gravity = *GravityPtr;
	Attrib_Instance_dtInstance(&rigidbodyspecs);
	Read = true;
	return Gravity;
}

int CarFallingParts_GetID(int position)
{
	switch (position)
	{
	case CARFXPOS_SIDE_MIRROR_LEFT: return FALLING_SIDE_MIRROR_LEFT;
	case CARFXPOS_SIDE_MIRROR_RIGHT: return FALLING_SIDE_MIRROR_RIGHT;
	case CARFXPOS_LICENSE_PLATE_FRONT: return FALLING_LICENSE_PLATE_FRONT;
	case CARFXPOS_LICENSE_PLATE_REAR: return FALLING_LICENSE_PLATE_REAR;
	default: return -1;
	}
}

struct CarBreakEffectsState
{
	unsigned int broken = 0; // Broken parts last seen, so a part fires once when it breaks
	std::vector<CarBreakEffectInstance*> continuous[NUM_CAR_BREAK_EFFECTS]; // One per position of a continuous effect
	CarFallingPart falling[NUM_FALLING_PARTS];
};

// Cars seen for the first time fire nothing
std::unordered_map<CarRenderInfo*, CarBreakEffectsState> CarBreakEffects_States;

void CarBreakEffects_SetLocalMatrix(CarBreakEffectInstance* instance, CarEmitterPosition* emitter_position)
{
	if (emitter_position->PositionMarker) instance->mLocalMatrix = emitter_position->PositionMarker->Matrix;
	else
	{
		CarRenderInfo_IdentityMatrix(&instance->mLocalMatrix);
		instance->mLocalMatrix.v3.x = emitter_position->X;
		instance->mLocalMatrix.v3.y = emitter_position->Y;
		instance->mLocalMatrix.v3.z = emitter_position->Z;
	}
}

bool CarBreakEffects_UsesPosition(const CarBreakEffect& effect, CarEmitterPosition* emitter_position)
{
	return !effect.marker_hash || (emitter_position->PositionMarker && emitter_position->PositionMarker->NameHash == effect.marker_hash);
}

void CarBreakEffects_Fire(BYTE* conn, CarRenderInfo* car_render_info, const CarBreakEffect& effect, unsigned int key)
{
	CarEmitterPositionList* list = &car_render_info->EmitterPositionList[effect.position];
	for (CarEmitterPosition* emitter_position = list->Head; emitter_position != (CarEmitterPosition*)list; emitter_position = emitter_position->Next)
	{
		if (!CarBreakEffects_UsesPosition(effect, emitter_position)) continue;

		CarBreakEffectInstance instance = {};
		CarBreakEffects_SetLocalMatrix(&instance, emitter_position);
		VehicleRenderConn_Effect_Fire(&instance, (bMatrix4*)(conn + 0x330), key, 1.0f, *(bVector3**)(conn + 0x38)); // mRenderMatrix, inherited velocity
	}
}

// Keeps a continuous effect going on all its positions, or (key 0) pauses it
void CarBreakEffects_Run(BYTE* conn, CarRenderInfo* car_render_info, const CarBreakEffect& effect, std::vector<CarBreakEffectInstance*>& instances, unsigned int key, float dT)
{
	if (!key)
	{
		for (CarBreakEffectInstance* instance : instances)
			if (instance->mEmitterGroup) EmitterGroup_Disable(instance->mEmitterGroup);
		return;
	}

	size_t i = 0;
	CarEmitterPositionList* list = &car_render_info->EmitterPositionList[effect.position];
	for (CarEmitterPosition* emitter_position = list->Head; emitter_position != (CarEmitterPosition*)list; emitter_position = emitter_position->Next)
	{
		if (!CarBreakEffects_UsesPosition(effect, emitter_position)) continue;

		if (i == instances.size())
		{
			CarBreakEffectInstance* instance = (CarBreakEffectInstance*)_aligned_malloc(sizeof(CarBreakEffectInstance), 16);
			if (!instance) return;
			memset(instance, 0, sizeof(CarBreakEffectInstance));
			CarBreakEffects_SetLocalMatrix(instance, emitter_position);
			instances.push_back(instance);
		}

		VehicleRenderConn_Effect_Update(instances[i++], (bMatrix4*)(conn + 0x330), key, dT, 1.0f, *(bVector3**)(conn + 0x38)); // mRenderMatrix, inherited velocity
	}
}

// Deletes the car's continuous effects and forgets it
void CarBreakEffects_Release(CarRenderInfo* car_render_info)
{
	auto state = CarBreakEffects_States.find(car_render_info);
	if (state == CarBreakEffects_States.end()) return;

	for (auto& instances : state->second.continuous)
	{
		for (CarBreakEffectInstance* instance : instances)
		{
			VehicleRenderConn_Effect_Update(instance, nullptr, 0, 0.0f, 0.0f, nullptr); // A new key of 0 deletes its emitter group
			_aligned_free(instance);
		}
	}

	CarBreakEffects_States.erase(state);
}

// The matrix to draw a mirror or plate with: part_in_car (car space, nullptr for none) then car_matrix while it's attached,
// falling from there around pivot (car space) after it broke, nullptr once it's gone
bMatrix4* CarFallingParts_GetMatrix(CarRenderInfo* car_render_info, int id, bMatrix4* part_in_car, bVector3 pivot, bMatrix4* car_matrix)
{
	auto state = CarBreakEffects_States.find(car_render_info);
	CarFallingPart* part = state != CarBreakEffects_States.end() ? &state->second.falling[id] : nullptr;
	if (part && part->stage == FALL_GONE) return nullptr;

	bMatrix4* out = eFrameMallocMatrix(1);
	if (!out) return nullptr;

	if (!part || part->stage == FALL_ATTACHED)
	{
		if (!part_in_car) return car_matrix;
		eMulMatrix(out, part_in_car, car_matrix);
		return out;
	}

	if (!part->captured)
	{
		part->car_matrix = *car_matrix;
		part->captured = true;
	}

	if (part->time > CAR_FALLING_PART_FALL_TIME)
	{
		part->stage = FALL_GONE;
		return nullptr;
	}
	float t = part->time;

	// Tumble around the pivot: translate it to the origin, rotate around Y, translate back
	float c = cosf(CAR_FALLING_PART_SPIN * t);
	float s = sinf(CAR_FALLING_PART_SPIN * t);
	bMatrix4 tumble;
	tumble.v0 = bVector4(c, 0.0f, -s, 0.0f);
	tumble.v1 = bVector4(0.0f, 1.0f, 0.0f, 0.0f);
	tumble.v2 = bVector4(s, 0.0f, c, 0.0f);
	tumble.v3 = bVector4(pivot.x - (pivot.x * c + pivot.z * s), 0.0f, pivot.z - (-pivot.x * s + pivot.z * c), 1.0f);

	if (part_in_car)
	{
		bMatrix4 part_tumbled;
		eMulMatrix(&part_tumbled, part_in_car, &tumble);
		eMulMatrix(out, &part_tumbled, &part->car_matrix);
	}
	else eMulMatrix(out, &tumble, &part->car_matrix);

	// Then move it in the world, from where the car was
	out->v3.x += part->velocity.x * t;
	out->v3.y += part->velocity.y * t;
	out->v3.z += part->velocity.z * t + 0.5f * CarFallingParts_GetGravity() * t * t;
	return out;
}

bool CarFallingParts_IsEnabled(CarConfig& car_config, int id)
{
	return id <= FALLING_SIDE_MIRROR_RIGHT ? car_config.Effects.SideMirrorsFall : car_config.Effects.LicensePlatesFall;
}

// 0x75663A: CarRenderConn::Update
void __fastcall CarRenderConn_UpdateEffects_Hook(BYTE* conn, void* EDX_Unused, BYTE* data, float dT)
{
	CarRenderConn_UpdateEffects_Game(conn, data, dT);

	CarRenderInfo* car_render_info = *(CarRenderInfo**)(conn + 0x44);
	if (!car_render_info || !car_render_info->mEmitterPositionsInitialized) return;

	CarConfig& car_config = CarConfigs[*(int*)(conn + 0x2C)]; // mCarType
	BYTE* damage_behaviour = car_config.CarRenderInfo.UseDamageSlotsForCustomization ? nullptr : (BYTE*)car_render_info->mDamageBehaviour;
	unsigned int damage_info = *(unsigned int*)(data + 0x50); // Pkt_Car_Service::mDamageInfo
	unsigned int broken_lights = *(unsigned int*)(data + 0x64); // Pkt_Car_Service::mBrokenLights
	if (car_render_info->Extra) broken_lights &= ~car_render_info->Extra->LightsOut; // totaled, but not hit there
	bool in_view = *(bool*)(data + 0x68); // Pkt_Car_Service::mInView

	unsigned int broken = 0;
	for (int i = 0; i < NUM_CAR_BREAK_EFFECTS; i++)
	{
		const CarBreakEffect& effect = CarBreakEffects[i];
		BYTE* part = (damage_behaviour && effect.damage_slot >= 0) ? *(BYTE**)(damage_behaviour + 0x34 + effect.damage_slot * 4) : nullptr; // mDamagePartList

		bool is_broken;
		if (effect.light_mask) is_broken = (broken_lights & effect.light_mask) != 0;
		else if (part) is_broken = *(unsigned short*)part >= 1; // mDamageLevel
		else is_broken = effect.damage_zone >= 0 && ((damage_info >> effect.damage_zone) & 7) > 1;

		if (is_broken) broken |= 1 << i;
	}

	auto seen = CarBreakEffects_States.find(car_render_info);
	if (seen == CarBreakEffects_States.end())
	{
		CarBreakEffectsState& state = CarBreakEffects_States[car_render_info];
		state.broken = broken;
		for (int i = 0; i < NUM_CAR_BREAK_EFFECTS; i++)
		{
			int id = CarFallingParts_GetID(CarBreakEffects[i].position);
			if (id >= 0 && (broken & (1 << i)) && CarFallingParts_IsEnabled(car_config, id)) state.falling[id].stage = FALL_GONE;
		}
		return;
	}

	CarBreakEffectsState& state = seen->second;
	unsigned int newly_broken = broken & ~state.broken;
	state.broken = broken;

	bVector3* velocity = *(bVector3**)(conn + 0x38);
	for (int i = 0; i < NUM_CAR_BREAK_EFFECTS; i++)
	{
		int id = CarFallingParts_GetID(CarBreakEffects[i].position);
		if (id < 0) continue;

		CarFallingPart& part = state.falling[id];
		if (!(broken & (1 << i)) || !CarFallingParts_IsEnabled(car_config, id)) part = CarFallingPart(); // Repaired
		else if (newly_broken & (1 << i))
		{
			part = CarFallingPart();
			part.stage = FALL_FALLING;
			if (velocity) part.velocity = *velocity;
		}
		else if (part.stage == FALL_FALLING) part.time += dT;
	}

	for (int i = 0; i < NUM_CAR_BREAK_EFFECTS; i++)
	{
		const CarBreakEffect& effect = CarBreakEffects[i];
		unsigned int key = car_config.Effects.*(effect.key);

		if (effect.continuous) CarBreakEffects_Run(conn, car_render_info, effect, state.continuous[i], (in_view && (broken & (1 << i))) ? key : 0, dT);
		else if (in_view && key && (newly_broken & (1 << i))) CarBreakEffects_Fire(conn, car_render_info, effect, key);
	}
}

// 0x75C536: VehicleRenderConn::Unload
void __fastcall CarRenderInfo_Destructor_Hook(CarRenderInfo* car_render_info, void* EDX_Unused)
{
	CarBreakEffects_Release(car_render_info);
	CarRenderInfo_Destructor_Game(car_render_info);
}

// 0x750BAC: CarRenderConn::OnLoaded
void __fastcall CarRenderInfo_InitEmitterPositions_Hook(CarRenderInfo* car_render_info, void* EDX_Unused, bVector4* wheel_positions)
{
	bool was_initialized = car_render_info->mEmitterPositionsInitialized;
	if (!was_initialized) // A new car, maybe where an old one was
	{
		CarBreakEffects_Release(car_render_info);
	}
	CarRenderInfo_InitEmitterPositions_Game(car_render_info, wheel_positions);
	if (was_initialized || !car_render_info->mEmitterPositionsInitialized) return;

	static const unsigned int engine_markers[] = { CT_bStringHash("ENGINE") };
	CarEffectPositions_ReplaceWithMarkers(car_render_info, CARFXPOS_ENGINE, engine_markers, 1);
	CarEffectPositions_SetPlatePositions(car_render_info);
}

void CarEffectPositions_SetMarkers(int position, unsigned int hash0, unsigned int hash1 = 0, unsigned int hash2 = 0)
{
	CarFXPosInfo info = { { hash0, hash1, hash2, 0 }, (unsigned char)(hash2 ? 3 : hash1 ? 2 : 1) };
	injector::WriteMemoryRaw(_FXMarkerNameHashMappings + position * sizeof(CarFXPosInfo), &info, sizeof(info), true);
}

void CarEffectPositions_Init()
{
	// Marker names already used by stock cars where there are any: the windows by GTO and LANCEREVO8, the mirrors by GTO,
	// the lights by most cars (the same markers CarRenderInfo::CreateCarLightFlares puts the light flares on)
	CarEffectPositions_SetMarkers(CARFXPOS_RADIATOR, CT_bStringHash("RADIATOR"));
	CarEffectPositions_SetMarkers(CARFXPOS_WINDSHIELD, CT_bStringHash("FRONT_WINDOW"));
	CarEffectPositions_SetMarkers(CARFXPOS_WINDOW_REAR, CT_bStringHash("REAR_WINDOW"));
	CarEffectPositions_SetMarkers(CARFXPOS_WINDOW_LEFT_FRONT, CT_bStringHash("LEFT_FRONT_WINDOW"));
	CarEffectPositions_SetMarkers(CARFXPOS_WINDOW_LEFT_REAR, CT_bStringHash("LEFT_REAR_WINDOW"));
	CarEffectPositions_SetMarkers(CARFXPOS_WINDOW_RIGHT_FRONT, CT_bStringHash("RIGHT_FRONT_WINDOW"));
	CarEffectPositions_SetMarkers(CARFXPOS_WINDOW_RIGHT_REAR, CT_bStringHash("RIGHT_REAR_WINDOW"));
	CarEffectPositions_SetMarkers(CARFXPOS_HEADLIGHT, CT_bStringHash("LEFT_HEADLIGHT"), CT_bStringHash("RIGHT_HEADLIGHT"), CT_bStringHash("CENTRE_HEADLIGHT"));
	CarEffectPositions_SetMarkers(CARFXPOS_HEADLIGHT_LEFT, CT_bStringHash("LEFT_HEADLIGHT"));
	CarEffectPositions_SetMarkers(CARFXPOS_HEADLIGHT_RIGHT, CT_bStringHash("RIGHT_HEADLIGHT"));
	CarEffectPositions_SetMarkers(CARFXPOS_BRAKELIGHT, CT_bStringHash("LEFT_BRAKELIGHT"), CT_bStringHash("RIGHT_BRAKELIGHT"), CT_bStringHash("CENTRE_BRAKELIGHT"));
	CarEffectPositions_SetMarkers(CARFXPOS_BRAKELIGHT_LEFT, CT_bStringHash("LEFT_BRAKELIGHT"));
	CarEffectPositions_SetMarkers(CARFXPOS_BRAKELIGHT_RIGHT, CT_bStringHash("RIGHT_BRAKELIGHT"));
	CarEffectPositions_SetMarkers(CARFXPOS_SIDE_MIRROR_LEFT, CT_bStringHash("LEFT_SIDE_MIRROR"));
	CarEffectPositions_SetMarkers(CARFXPOS_SIDE_MIRROR_RIGHT, CT_bStringHash("RIGHT_SIDE_MIRROR"));
	CarEffectPositions_SetMarkers(CARFXPOS_LICENSE_PLATE_FRONT, CT_bStringHash("FRONT_LICENSE_PLATE"));
	CarEffectPositions_SetMarkers(CARFXPOS_LICENSE_PLATE_REAR, CT_bStringHash("REAR_LICENSE_PLATE"));

	CarRenderInfo_InitEmitterPositions_Game = (decltype(CarRenderInfo_InitEmitterPositions_Game))injector::GetBranchDestination(0x750BAC, true).get_raw<void>();
	injector::MakeCALL(0x750BAC, CarRenderInfo_InitEmitterPositions_Hook, true); // CarRenderConn::OnLoaded

	CarRenderConn_UpdateEffects_Game = (decltype(CarRenderConn_UpdateEffects_Game))injector::GetBranchDestination(0x75663A, true).get_raw<void>();
	injector::MakeCALL(0x75663A, CarRenderConn_UpdateEffects_Hook, true); // CarRenderConn::Update

	CarRenderInfo_Destructor_Game = (decltype(CarRenderInfo_Destructor_Game))injector::GetBranchDestination(0x75C536, true).get_raw<void>();
	injector::MakeCALL(0x75C536, CarRenderInfo_Destructor_Hook, true); // VehicleRenderConn::Unload
}
