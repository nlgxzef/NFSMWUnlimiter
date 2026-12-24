#pragma once

#include "stdio.h"
#include "InGameTypes.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"

DWORD CarRenderInfo_GetNeonColour(CarRenderInfo* carRenderInfo, bool advance_pulse); // CarRenderInfo.h
void __fastcall CarRenderInfo_RenderFlaresOnCar(CarRenderInfo* carRenderInfo, void* EDX_Unused, eView* view, bVector3* position, bMatrix4* body_matrix, int force_light_state, int reflection, int renderFlareFlags); // CarRenderInfo.h

// Unlimiter's own data for each CarRenderInfo.
// Created before the game's constructor (CarRenderInfo_ctor_Hook) and deleted before its destructor (CarRenderInfo_dtor_Hook).
// The pointer lives in CarRenderInfo::Extra (0x17D4), padding the game never touches.

// Neon lines between the car's neon markers, drawn when a neon part is installed
enum NeonLineKind
{
	NEON_LINE_FRONT,
	NEON_LINE_SIDE,
	NEON_LINE_REAR,
	NEON_LINE_ENGINE,
	NEON_LINE_CABIN,
	NEON_LINE_TRUNK,
	NUM_NEON_LINE_KINDS
};

#define NEON_LINE_SLOT_DOORS -1 // the four damage door slots, used together
#define NEON_LINE_SLOT_END -2
#define NEON_LINE_MAX_PER_KIND 6

struct NeonLineKindInfo
{
	const char* StartName; // with the line index
	const char* EndName;
	int MaxLines;
	int Slots[5]; // searched in this order; the first slot with at least one START/END pair is used
	DWORD StartHashes[NEON_LINE_MAX_PER_KIND];
	DWORD EndHashes[NEON_LINE_MAX_PER_KIND];
};

NeonLineKindInfo NeonLineKinds[NUM_NEON_LINE_KINDS] =
{
	{ "FRONT_NEON_%d_START", "FRONT_NEON_%d_END", 3, { CARSLOTID_DAMAGE_FRONT_BUMPER, CARSLOTID_DAMAGE_BODY, CARSLOTID_BODY, CARSLOTID_BASE, NEON_LINE_SLOT_END } },
	{ "SIDE_NEON_%d_START", "SIDE_NEON_%d_END", 3, { NEON_LINE_SLOT_DOORS, CARSLOTID_DAMAGE_BODY, CARSLOTID_BODY, CARSLOTID_BASE, NEON_LINE_SLOT_END } },
	{ "REAR_NEON_%d_START", "REAR_NEON_%d_END", 3, { CARSLOTID_DAMAGE_REAR_BUMPER, CARSLOTID_DAMAGE_BODY, CARSLOTID_BODY, CARSLOTID_BASE, NEON_LINE_SLOT_END } },
	{ "ENGINE_NEON_START_%d", "ENGINE_NEON_END_%d", 5, { CARSLOTID_DAMAGE_BODY, CARSLOTID_BODY, CARSLOTID_BASE, NEON_LINE_SLOT_END } },
	{ "CABIN_NEON_START_%d", "CABIN_NEON_END_%d", 6, { CARSLOTID_DAMAGE_BODY, CARSLOTID_ROOF, CARSLOTID_BODY, CARSLOTID_BASE, NEON_LINE_SLOT_END } },
	{ "MARKER_TRUNK_NEON_START_%d", "MARKER_TRUNK_NEON_END_%d", 4, { CARSLOTID_DAMAGE_BODY, CARSLOTID_BODY, CARSLOTID_BASE, NEON_LINE_SLOT_END } },
};

int NeonLineDoorSlots[] = { CARSLOTID_DAMAGE_LEFT_DOOR, CARSLOTID_DAMAGE_RIGHT_DOOR, CARSLOTID_DAMAGE_LEFT_REAR_DOOR, CARSLOTID_DAMAGE_RIGHT_REAR_DOOR };

bool NeonLineHashesReady = false;

void NeonLines_InitHashes()
{
	if (NeonLineHashesReady) return;

	char Name[64];
	for (int k = 0; k < NUM_NEON_LINE_KINDS; k++)
	{
		for (int i = 0; i < NeonLineKinds[k].MaxLines; i++)
		{
			sprintf(Name, NeonLineKinds[k].StartName, i);
			NeonLineKinds[k].StartHashes[i] = bStringHash(Name);
			sprintf(Name, NeonLineKinds[k].EndName, i);
			NeonLineKinds[k].EndHashes[i] = bStringHash(Name);
		}
	}

	NeonLineHashesReady = true;
}

// Line widths and halo passes
// Line widths: NFSMWUnlimiterSettings.ini [Neon]
float NeonLineWidthUnderglow = 0.0175f;
float NeonLineWidthEngine = 0.0175f;
float NeonLineWidthCabin = 0.0175f;
float NeonLineWidthTrunk = 0.0175f;
// Halo passes (width is a multiple of the line's): NFSMWUnlimiterSettings.ini [Neon]
float NeonHaloWidthEngine = 10.0f;
float NeonHaloAlphaEngine = 0.3f;
float NeonHaloWidthTrunk = 3.5f;
float NeonHaloAlphaTrunk = 0.35f;
#define NEON_LINE_FOV_SCALE 13018.0f
#define NEON_LINE_FADE_NEAR 10.0f
#define NEON_LINE_FADE_FAR 75.0f
#define NEON_LINE_FAR_SIZE 20.0f
#define NEON_LINE_SHRINK 0.06f

// Neon pulse (RED..ALPHA to RED2..ALPHA2), shared by the road neon and the lines
float NeonBrightnessBackup = 0; // the last car's, so frontend cars rebuilt by FrontEndRenderingCar::ReInit carry on pulsing from there
float NeonDirectionBackup = 0;
float NeonBrightnessMax = 1.0f;
float NeonBrightnessMin = 0.01f;

struct NeonLine
{
	ePositionMarker* Start;
	ePositionMarker* End;
};

// License plates (as in NFSU2 Unlimiter)
// The plate model gets a replacement texture table of its own: background, frame and stickers from the LICENSE_PLATE part
// (its texture, TEXTURE_NAME_FRAME, TEXTURE_NAME_STICKERS; the background and frame each followed by its normal map, + _N),
// then one character texture per digit (TEXTURE_NAME_CHAR_PREFIX, LP_CHAR by default, + _A.._Z, _0.._9 or _DASH)
// when the part has MORPHTARGET_NUM. Unused digits get DEFAULTALPHA.
// The text is the profile name in the frontend; in game the driver's name (CarLicensePlate_GetDriverName) once there is one, random until then
// and for cars without a driver name.
#define NUM_LICENSE_PLATE_TEXTURES 14
#define LICENSE_PLATE_TEXTURE_BACKGROUND 0
#define LICENSE_PLATE_TEXTURE_BACKGROUND_N 1
#define LICENSE_PLATE_TEXTURE_FRAME 2
#define LICENSE_PLATE_TEXTURE_FRAME_N 3
#define LICENSE_PLATE_TEXTURE_STICKERS 4
#define LICENSE_PLATE_TEXTURE_DIGIT1 5 // 5-13
#define LICENSE_PLATE_MAX_POSITIONS 8

void CarLicensePlates_Update(CarRenderInfo* car_render_info); // CarEffectPositions.h

// LIGHT_LRSIGNAL, LIGHT_RRSIGNAL, LIGHT_LFSIGNAL and LIGHT_RFSIGNAL of CarRenderInfo::mOnLights. The game's light table (VehicleFX::GetMaps)
// has no flares for them, so it never sets or clears them.
#define LIGHT_SIGNALS 0xF00

// Light damage, NFSU2's way (CarDamage::AddDamage and AddDamageToSector): every hit adds up in its damage zone, and the zone's lights break at
// LIGHT_DAMAGE_BREAK, but only on a hit that is strong enough by itself, so scrapes never break them.
// LIGHT_DAMAGE_SCALE turns MW's hit force (in damagespecs FORCEs) into NFSU2's amounts: 0.25 is a speed change of about 21 m/s there,
// which is about 1.5 FORCEs for a racer here. Set to 2.5 to make lights tougher than that.
#define NUM_DAMAGE_ZONES 10
// The front has its own: its zone only gets to level 2, which lights need to break, at 2.5 FORCEs (damagespecs VisualScale 0.8 for racers),
// so anything up to 2.5 changes nothing there.
#define LIGHT_DAMAGE_SCALE (0.25f / 2.5f)
#define LIGHT_DAMAGE_SCALE_FRONT (0.25f / 4.0f)
#define LIGHT_DAMAGE_MIN 0.05f // weaker hits don't count
#define LIGHT_DAMAGE_MIN_BREAK 0.2f // weaker hits can't break
#define LIGHT_DAMAGE_BREAK 0.25f
#define _GRaceStatus 0x91E000 // GRaceStatus::fObj: GRacerInfo[16] at 0x18 (0x194 each, mhSimable at 0x0, mName at 0x8), their count at 0x1958
// The name of a car's driver in game: its racer's name, or the profile name on the player's car (offline, the player's racer has none).
// Nothing for traffic, cops and the rest.
int CarRenderInfo_GetRacerSlot(CarRenderInfo* car_render_info);

const char* CarLicensePlate_GetDriverName(CarRenderInfo* car_render_info)
{
	if (*(int*)_TheGameFlowManager == 3) return nullptr; // Frontend

	int RacerSlot = CarRenderInfo_GetRacerSlot(car_render_info);
	BYTE* RaceStatus = *(BYTE**)_GRaceStatus;
	if (RacerSlot && RaceStatus)
	{
		const char* Name = *(const char**)(RaceStatus + 0x18 + (RacerSlot - 1) * 0x194 + 8); // GRacerInfo::mName
		if (Name && Name[0]) return Name;
	}

	RideInfo* ride_info = car_render_info->pRideInfo;
	if (ride_info && ride_info->mMyCarRenderUsage == 0) // CarRenderUsage_Player
	{
		cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
		UserProfile* Profile = FEDatabase ? FEDatabase->CurrentUserProfiles[0] : nullptr;
		return Profile ? Profile->m_aProfileName : nullptr;
	}

	return nullptr;
}


// Part markers, read from the first of these slots whose model has them (damage slots only on cars that use them)
#define PART_MARKER_SLOTS_END -1
int RoofScoopMarkerSlots[] = { CARSLOTID_DAMAGE_BODY, CARSLOTID_ROOF, CARSLOTID_BODY, CARSLOTID_BASE, PART_MARKER_SLOTS_END };
int SpoilerMarkerSlots[] = { CARSLOTID_DAMAGE_TRUNK, CARSLOTID_BODY, CARSLOTID_BASE, PART_MARKER_SLOTS_END };
int FrontLicensePlateMarkerSlots[] = { CARSLOTID_DAMAGE_BUSHGUARD, CARSLOTID_DAMAGE_FRONT_BUMPER, CARSLOTID_BODY, CARSLOTID_BASE, PART_MARKER_SLOTS_END };
int RearLicensePlateMarkerSlots[] = { CARSLOTID_DAMAGE_TRUNK, CARSLOTID_DAMAGE_REAR_BUMPER, CARSLOTID_BODY, CARSLOTID_BASE, PART_MARKER_SLOTS_END };

// VehicleRenderConn::RefreshRenderInfo moves the CarRenderInfo's pointers into car memory after it's defragmented
// (RefreshAllRenderInfo, RefreshAllFrontEndCarRenderInfos), each through this (dword_9160B0); pointers outside it come back as they are
#define _CarMemoryFixups 0x9160B0
unsigned int(__thiscall* CarMemoryFixups_Relocate)(void* fixups, unsigned int pointer) = (unsigned int(__thiscall*)(void*, unsigned int))0x4FD5E0;
void CarLicensePlates_Release(CarRenderInfo* car_render_info); // CarEffectPositions.h
#define LICENSE_PLATE_MAX_CHARS (NUM_LICENSE_PLATE_TEXTURES - LICENSE_PLATE_TEXTURE_DIGIT1)

DWORD DefaultLicensePlateReplacementTextures[NUM_LICENSE_PLATE_TEXTURES] =
{
	CT_bStringHash("LICENSE_PLATE"),
	CT_bStringHash("LICENSE_PLATE_N"),
	CT_bStringHash("LICENSE_PLATE_FRAME"),
	CT_bStringHash("LICENSE_PLATE_FRAME_N"),
	CT_bStringHash("LICENSE_PLATE_STICKERS"),
	CT_bStringHash("LICENSE_PLATE_DIGIT1"),
	CT_bStringHash("LICENSE_PLATE_DIGIT2"),
	CT_bStringHash("LICENSE_PLATE_DIGIT3"),
	CT_bStringHash("LICENSE_PLATE_DIGIT4"),
	CT_bStringHash("LICENSE_PLATE_DIGIT5"),
	CT_bStringHash("LICENSE_PLATE_DIGIT6"),
	CT_bStringHash("LICENSE_PLATE_DIGIT7"),
	CT_bStringHash("LICENSE_PLATE_DIGIT8"),
	CT_bStringHash("LICENSE_PLATE_DIGIT9"),
};

// The plate model (LICENSE_PLATE_STYLE01_A) is in CARS\PLATES\GEOMETRY.BIN, which the game never loads,
// so CarRenderInfo::UpdateCarParts can't find its solid and leaves the plate slot empty.
// LoadGlobalChunks streams the shared part packs (wheels, spoilers, roof scoops) from 0x664957 to 0x6649EB, then waits for them at 0x6649ED.
// SpeedReflect replaces that range with a jump (to load its universal and PERMANENT.TAG packs) and comes back at 0x6649EB,
// so the plates pack goes in before the wait, where it runs with or without SpeedReflect, unless SpeedReflect already loaded it.
#define _StreamingSolidPackLoader 0x91A060
void*(__thiscall* eStreamPackLoader_GetLoadedStreamingPack)(void* loader, const char* filename) = (void*(__thiscall*)(void*, const char*))0x500B00;
int(__cdecl* eLoadStreamingSolidPack)(const char* filename, void(__cdecl* callback)(unsigned int), unsigned int param, int memory_pool) = (int(__cdecl*)(const char*, void(__cdecl*)(unsigned int), unsigned int, int))0x507700;
int(__cdecl* eWaitForStreamingTexturePackLoading)(const char* filename) = (int(__cdecl*)(const char*))0x503380;

int __cdecl LoadGlobalChunks_LoadPlatesPack(const char* filename)
{
	const char* PlatesModelPackFilename = "CARS\\PLATES\\GEOMETRY.BIN";
	if (!eStreamPackLoader_GetLoadedStreamingPack((void*)_StreamingSolidPackLoader, PlatesModelPackFilename)) // Missing or too small files are skipped by the game
		eLoadStreamingSolidPack(PlatesModelPackFilename, 0, 0, 0);

	return eWaitForStreamingTexturePackLoading(filename);
}

// The plate solids (LICENSE_PLATE_STYLE01_A in CARS\PLATES\GEOMETRY.BIN) come with black, see-through vertex colours (0x00000000),
// where the shared spoilers, roof scoops and rims have white ones: the game never drew them, so they show up all black.
// Turned white in the loaded copy, before eSolidPlatInterface::LoaderPlatChunks copies it into the vertex buffer
// (position, normal, colour, UV: 36 bytes a vertex). Only when every colour is 0, so models made right stay as they are.
void __cdecl LicensePlate_FixVertexColors(eSolid* solid, BYTE* vertices, unsigned int size, unsigned int stride)
{
	const unsigned int ColourOffset = 24;
	if (!solid || !vertices || stride != 36 || strncmp(solid->Name, "LICENSE_PLATE", 13)) return;

	for (unsigned int o = ColourOffset; o + 4 <= size; o += stride) if (*(DWORD*)(vertices + o)) return;
	for (unsigned int o = ColourOffset; o + 4 <= size; o += stride) *(DWORD*)(vertices + o) = 0xFFFFFFFF;
}

// 0x6E4147: eSolidPlatInterface::LoaderPlatChunks, about to copy a 0x134B01 vertex chunk into its locked vertex buffer.
// ebx = the strip's plat info (vertices at +0x4C, size at +0x50, vertex format at +0x34 with the stride at +8), [esp+0x1C] = the eSolid
void __declspec(naked) eSolidPlatInterface_LoaderPlatChunks_PlateVertexColorsCodeCave()
{
	_asm
	{
		pushad
		mov eax, dword ptr ds : [ebx + 0x34]
		push dword ptr ds : [eax + 0x08]
		push dword ptr ds : [ebx + 0x50]
		push dword ptr ds : [ebx + 0x4C]
		push dword ptr ds : [esp + 0x3C + 0x0C]
		call LicensePlate_FixVertexColors
		add esp, 0x10
		popad

		mov ecx, dword ptr ds : [ebx + 0x50]
		mov esi, dword ptr ds : [ebx + 0x4C]
		push 0x6E414D
		retn
	}
}

// eModel::AttachReplacementTextureTable registers the table here, so the game keeps its TextureInfo pointers up to date
void(__cdecl* RemoveReplacementTextureTableFixup)(ReplacementTextureEntry* table) = (void(__cdecl*)(ReplacementTextureEntry*))0x4FB650;

struct CarRenderInfoExtra
{
	CarRenderInfo* pCarRenderInfo;

	// The car's racer in GRaceStatus + 1 (16 slots), 0 for none, set by DrawCar::OnService every frame
	int RacerSlot = 0;

	// Damage the vehicle side took, by damage zone (DamageVehicle_RecordImpact), cleared once the car has no damage left
	float LightDamage[NUM_DAMAGE_ZONES] = {};
	int LastHitZone = -1;
	bool Totaled = false;
	DWORD BrokenLights = 0; // the packet's broken lights before the car was totaled
	DWORD LightsOut = 0; // lights that are only out because the car is totaled: off, not damaged (CarRenderInfo_GetLightState)

	// Slots whose part is carbon fibre (IsCarbonFibreSlot, CARBONFIBRE attribute), set by UpdateCarParts: drawn with the carbon fibre light material
	bool CarbonParts[CARSLOTID_NUM] = {};

	// Lines by kind, in NeonLineKind order (front, side, rear underglow, then engine, cabin, trunk)
	NeonLine NeonLines[NUM_NEON_LINE_KINDS][NEON_LINE_MAX_PER_KIND] = {};
	int NumNeonLines[NUM_NEON_LINE_KINDS] = {};
	TextureInfo* NeonBlurTexture = nullptr;

	// Neon pulse state (was CarRenderInfo + 0xBC and + 0xCC, vector padding)
	float NeonBrightness = 1.0f;
	float NeonDirection = 1.0f;

	// License plate
	ReplacementTextureEntry LicensePlateReplacementTextureTable[NUM_LICENSE_PLATE_TEXTURES] = {};
	char LicensePlateText[LICENSE_PLATE_MAX_CHARS + 1] = {};
	bool LicensePlateHasDriverName = false; // the text is the driver's name, no need to look for it anymore

	// Where the plate model is drawn, front and rear: FRONT/REAR_LICENSE_PLATE markers, or else the plates baked into the meshes.
	// Found after every CarRenderInfo::UpdateCarParts, like the spoiler and roof scoop markers, so frontend cars get them too
	// (the effect lists are only filled for cars in the world, by CarRenderConn::OnLoaded).
	ePositionMarker* LicensePlateMarkers[2][LICENSE_PLATE_MAX_POSITIONS] = {};
	int NumLicensePlateMarkers[2] = {};
	void* LicensePlateMeshMarkers = nullptr; // CarMeshPlates, holds the mesh plates' markers

	// Light state textures (CarRenderInfo_UpdateLightStateTextures): which ones are loaded, looked up again every LIGHT_TEXTURE_CHECK_FRAMES frames
	// (textures stream in after the car, and GetTextureInfo is slow for missing ones).
	DWORD LightTextureHashes[LIGHT_TEXTURE_CACHE_SIZE] = {};
	bool LightTextureLoaded[LIGHT_TEXTURE_CACHE_SIZE] = {};
	int NumLightTextures = 0;
	unsigned int LightTextureCheckFrame = 0;

	bool IsLightTextureLoaded(DWORD hash)
	{
		unsigned int Frame = *(unsigned int*)_eFrameCounter;
		if (Frame - LightTextureCheckFrame >= LIGHT_TEXTURE_CHECK_FRAMES)
		{
			NumLightTextures = 0;
			LightTextureCheckFrame = Frame;
		}

		for (int i = 0; i < NumLightTextures; i++)
			if (LightTextureHashes[i] == hash) return LightTextureLoaded[i];

		bool Loaded = GetTextureInfo(hash, 0, 0) != nullptr;
		if (NumLightTextures < LIGHT_TEXTURE_CACHE_SIZE)
		{
			LightTextureHashes[NumLightTextures] = hash;
			LightTextureLoaded[NumLightTextures] = Loaded;
			NumLightTextures++;
		}
		return Loaded;
	}

	CarRenderInfoExtra(CarRenderInfo* car_render_info)
	{
		pCarRenderInfo = car_render_info;

		if (DisableNeon) return; // no neon, no pulse

		if (*(int*)_TheGameFlowManager == 3 && NeonBrightnessBackup)
		{
			NeonBrightness = NeonBrightnessBackup;
			NeonDirection = NeonDirectionBackup;
		}
		else
		{
			NeonBrightness = (bRandom(101) % 100 + 30) / 100.0f;
			NeonDirection = 1.0f;
		}
	}

	~CarRenderInfoExtra()
	{
		DetachLicensePlateReplacementTextureTable(); // The models outlive this
		CarLicensePlates_Release(pCarRenderInfo);
	}

	eModel* GetSlotModel(int CarSlotID)
	{
		return (eModel*)(pCarRenderInfo->mCarPartModels[CarSlotID][0][pCarRenderInfo->mMinLodLevel].mModel & 0xFFFFFFFC);
	}

	// Cop cars, and cars that use the damage slots as tuning parts
	bool UsesDamageSlots()
	{
		RideInfo* ride_info = pCarRenderInfo->pRideInfo;
		return ride_info && (CarTypeInfoArray[ride_info->Type].IsCop() || CarConfigs[ride_info->Type].CarRenderInfo.UseDamageSlotsForCustomization);
	}

	// The marker from the first slot in the list that has it
	ePositionMarker* FindPartMarker(DWORD MarkerHash, int* Slots)
	{
		bool UseDamageSlots = UsesDamageSlots();

		for (int s = 0; Slots[s] != PART_MARKER_SLOTS_END; s++)
		{
			int CarSlotID = Slots[s];
			if (!UseDamageSlots && CarSlotID != CARSLOTID_BASE && CarSlotID < CARSLOTID_BODY) continue;

			eModel* Model = GetSlotModel(CarSlotID);
			if (!Model || !Model->Solid) continue;

			ePositionMarker* Marker = eModel_GetPositionMarker(Model, MarkerHash);
			if (Marker) return Marker;
		}

		return nullptr;
	}

	// Called after every CarRenderInfo::UpdateCarParts, which reads them from the BASE part only
	void UpdatePartMarkers()
	{
		pCarRenderInfo->SpoilerPositionMarker = FindPartMarker(CT_bStringHash("SPOILER"), SpoilerMarkerSlots);
		pCarRenderInfo->SpoilerPositionMarker2 = FindPartMarker(CT_bStringHash("SPOILER2"), SpoilerMarkerSlots);
		pCarRenderInfo->RoofScoopPositionMarker = FindPartMarker(CT_bStringHash("ROOF_SCOOP"), RoofScoopMarkerSlots);
	}

	// After VehicleRenderConn::RefreshRenderInfo: the markers kept here, as it does for the game's
	template <typename T> void Relocate(T*& Pointer)
	{
		Pointer = (T*)CarMemoryFixups_Relocate((void*)_CarMemoryFixups, (unsigned int)Pointer);
	}

	void RelocatePointers()
	{
		for (int k = 0; k < NUM_NEON_LINE_KINDS; k++)
		{
			for (int i = 0; i < NumNeonLines[k]; i++)
			{
				Relocate(NeonLines[k][i].Start);
				Relocate(NeonLines[k][i].End);
			}
		}

		for (int side = 0; side < 2; side++)
			for (int i = 0; i < NumLicensePlateMarkers[side]; i++)
				Relocate(LicensePlateMarkers[side][i]); // The mesh plates' markers are not in car memory and stay as they are
	}

	// Adds the slot's START/END pairs of a kind, up to its maximum
	void AddNeonLinesFromSlot(int Kind, int CarSlotID)
	{
		NeonLineKindInfo& Info = NeonLineKinds[Kind];
		eModel* Model = GetSlotModel(CarSlotID);
		if (!Model) return;

		for (int i = 0; i < Info.MaxLines && NumNeonLines[Kind] < Info.MaxLines; i++)
		{
			ePositionMarker* Start = eModel_GetPositionMarker(Model, Info.StartHashes[i]);
			ePositionMarker* End = Start ? eModel_GetPositionMarker(Model, Info.EndHashes[i]) : nullptr;
			if (!End) continue;

			NeonLine& Line = NeonLines[Kind][NumNeonLines[Kind]++];
			Line.Start = Start;
			Line.End = End;
		}
	}

	// Called after every CarRenderInfo::UpdateCarParts: the markers come from the models loaded now
	void UpdateNeonLines()
	{
		memset(NumNeonLines, 0, sizeof(NumNeonLines));

		RideInfo* ride_info = pCarRenderInfo->pRideInfo;
		if (!ride_info || !CarConfigs[ride_info->Type].CarRenderInfo.NeonMarkers) return;

		NeonLines_InitHashes();
		if (!NeonBlurTexture) NeonBlurTexture = GetTextureInfo(CT_bStringHash("NEONBLUR"), 0, 0);

		// Damage slots only on cars that use them as tuning parts (cop damage swaps them)
		bool UseDamageSlots = !CarTypeInfoArray[ride_info->Type].IsCop() && CarConfigs[ride_info->Type].CarRenderInfo.UseDamageSlotsForCustomization;

		for (int k = 0; k < NUM_NEON_LINE_KINDS; k++)
		{
			for (int s = 0; NeonLineKinds[k].Slots[s] != NEON_LINE_SLOT_END && !NumNeonLines[k]; s++)
			{
				int CarSlotID = NeonLineKinds[k].Slots[s];

				if (CarSlotID == NEON_LINE_SLOT_DOORS)
				{
					if (!UseDamageSlots) continue;
					for (int d = 0; d < sizeof(NeonLineDoorSlots) / sizeof(NeonLineDoorSlots[0]); d++)
						AddNeonLinesFromSlot(k, NeonLineDoorSlots[d]);
				}
				else
				{
					if (!UseDamageSlots && CarSlotID != CARSLOTID_BASE && CarSlotID < CARSLOTID_BODY) continue;
					AddNeonLinesFromSlot(k, CarSlotID);
				}
			}
		}
	}

	// In game, every frame until the car has a driver name (CarRenderConn::Update): racers get into the race after their cars are set up.
	// The plate is random until then and stays so for cars without a driver name.
	void CheckLicensePlateDriverName()
	{
		if (LicensePlateHasDriverName || !LicensePlateText[0]) return; // found, or no characters on this plate
		if (!RacerSlot) return; // not a racer (yet)
		const char* Name = CarLicensePlate_GetDriverName(pCarRenderInfo);
		if (!Name || !Name[0]) return;

		strncpy(LicensePlateText, Name, LICENSE_PLATE_MAX_CHARS);
		LicensePlateText[LICENSE_PLATE_MAX_CHARS] = 0;
		_strupr(LicensePlateText);
		LicensePlateHasDriverName = true;
		UpdateLicensePlate();
	}

	void SetLicensePlateText(int num)
	{
		if (num > LICENSE_PLATE_MAX_CHARS) num = LICENSE_PLATE_MAX_CHARS;
		if (num < 0) num = 0;

		if (*(int*)_TheGameFlowManager == 3) // Frontend: the profile name
		{
			cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
			UserProfile* Profile = FEDatabase ? FEDatabase->CurrentUserProfiles[0] : nullptr;
			if (Profile && Profile->m_aProfileName[0])
			{
				strncpy(LicensePlateText, Profile->m_aProfileName, LICENSE_PLATE_MAX_CHARS);
				LicensePlateText[LICENSE_PLATE_MAX_CHARS] = 0;
				_strupr(LicensePlateText);
				return;
			}
		}

		// In game: the driver's name, if it has one yet
		const char* DriverName = CarLicensePlate_GetDriverName(pCarRenderInfo);
		if (DriverName && DriverName[0])
		{
			strncpy(LicensePlateText, DriverName, LICENSE_PLATE_MAX_CHARS);
			LicensePlateText[LICENSE_PLATE_MAX_CHARS] = 0;
			_strupr(LicensePlateText);
			LicensePlateHasDriverName = true;
			return;
		}

		// Random: 1ABC234 for 7 characters, 12ABC3456 otherwise
		for (int i = 0; i < num; i++)
		{
			bool letter = num == 7 ? (i >= 1 && i <= 3) : (i >= 2 && i <= 4);
			LicensePlateText[i] = letter ? (char)(bRandom(26) + 'A') : (char)(bRandom(10) + '0');
		}
		LicensePlateText[num] = 0;
	}

	// Called after every CarRenderInfo::UpdateCarParts: fills the plate table from the plate part and attaches it to the plate models
	void UpdateLicensePlate()
	{
		RideInfo* ride_info = pCarRenderInfo->pRideInfo;
		CarPart* Part = ride_info ? ride_info->mPartsTable[CARSLOTID_LICENSE_PLATE] : nullptr;

		DWORD PlateTextureHash = 0, PlateFrameTextureHash = 0, PlateStickersTextureHash = 0, CharPrefix = CT_bStringHash("LP_CHAR");
		int NumMorphTargets = 0;
		if (Part)
		{
			PlateTextureHash = CarPart_GetTextureNameHash(Part);
			PlateFrameTextureHash = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_FRAME"), 0);
			PlateStickersTextureHash = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_STICKERS"), 0);
			NumMorphTargets = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("MORPHTARGET_NUM"), 0);
			CharPrefix = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_CHAR_PREFIX"), CT_bStringHash("LP_CHAR"));
		}

		// Without a texture of its own (the stock plate part has none), the plate shows LICENSEPLATE, what the baked plates showed:
		// the plate solid's LICENSE_PLATE texture doesn't exist, and a missing texture is drawn with DEFAULTALPHA, invisible.
		// No frame or stickers without textures of their own.
		DWORD NewHashes[NUM_LICENSE_PLATE_TEXTURES];
		NewHashes[LICENSE_PLATE_TEXTURE_BACKGROUND] = PlateTextureHash ? PlateTextureHash : CT_bStringHash("LICENSEPLATE");
		NewHashes[LICENSE_PLATE_TEXTURE_BACKGROUND_N] = bStringHash2((char*)"_N", NewHashes[LICENSE_PLATE_TEXTURE_BACKGROUND]);
		NewHashes[LICENSE_PLATE_TEXTURE_FRAME] = PlateFrameTextureHash ? PlateFrameTextureHash : CT_bStringHash("DEFAULTALPHA");
		NewHashes[LICENSE_PLATE_TEXTURE_FRAME_N] = PlateFrameTextureHash ? bStringHash2((char*)"_N", PlateFrameTextureHash) : CT_bStringHash("DEFAULTALPHA");
		NewHashes[LICENSE_PLATE_TEXTURE_STICKERS] = PlateStickersTextureHash ? PlateStickersTextureHash : CT_bStringHash("DEFAULTALPHA");
		for (int i = LICENSE_PLATE_TEXTURE_DIGIT1; i < NUM_LICENSE_PLATE_TEXTURES; i++) NewHashes[i] = CT_bStringHash("DEFAULTALPHA");

		// Characters, centred on the plate's digits (MORPHTARGET_NUM - 2 of them)
		if (NumMorphTargets)
		{
			int NumChars = NumMorphTargets - 2;
			if (!LicensePlateText[0]) SetLicensePlateText(NumChars);

			int len = (int)strlen(LicensePlateText);
			int i = len < NumChars ? (NumChars - len) / 2 : 0;
			char texbuf[16];
			for (int q = 0; LicensePlateText[q] && i < LICENSE_PLATE_MAX_CHARS; i++, q++)
			{
				char c = LicensePlateText[q];
				if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z')) sprintf(texbuf, "_%c", c);
				else strcpy(texbuf, "_DASH");
				NewHashes[LICENSE_PLATE_TEXTURE_DIGIT1 + i] = bStringHash2(texbuf, CharPrefix);
			}
		}

		for (int i = 0; i < NUM_LICENSE_PLATE_TEXTURES; i++)
		{
			ReplacementTextureEntry& Entry = LicensePlateReplacementTextureTable[i];
			if (Entry.hOldNameHash == DefaultLicensePlateReplacementTextures[i] && Entry.hNewNameHash == NewHashes[i]) continue;
			Entry.hOldNameHash = DefaultLicensePlateReplacementTextures[i];
			Entry.hNewNameHash = NewHashes[i];
			Entry.pTextureInfo = (DWORD*)-1;
		}

		AttachLicensePlateReplacementTextureTable();
		CarLicensePlates_Update(pCarRenderInfo);
	}

	// To every LOD of the plate model, unless it already has it
	void AttachLicensePlateReplacementTextureTable()
	{
		for (int lod = 0; lod < 5; lod++)
		{
			eModel* Model = (eModel*)(pCarRenderInfo->mCarPartModels[CARSLOTID_LICENSE_PLATE][0][lod].mModel & 0xFFFFFFFC);
			if (Model && Model->pReplacementTextureTable != LicensePlateReplacementTextureTable)
				eModel_AttachReplacementTextureTable(Model, LicensePlateReplacementTextureTable, NUM_LICENSE_PLATE_TEXTURES, 0);
		}
	}

	void DetachLicensePlateReplacementTextureTable()
	{
		for (int lod = 0; lod < 5; lod++)
		{
			eModel* Model = (eModel*)(pCarRenderInfo->mCarPartModels[CARSLOTID_LICENSE_PLATE][0][lod].mModel & 0xFFFFFFFC);
			if (Model && Model->pReplacementTextureTable == LicensePlateReplacementTextureTable)
			{
				RemoveReplacementTextureTableFixup(LicensePlateReplacementTextureTable);
				Model->pReplacementTextureTable = nullptr;
				Model->NumReplacementTextures = 0;
			}
		}
	}

	bool HasNeonLines()
	{
		for (int k = 0; k < NUM_NEON_LINE_KINDS; k++)
			if (NumNeonLines[k]) return true;
		return false;
	}
};

inline CarRenderInfoExtra* CarRenderInfo_GetExtra(CarRenderInfo* car_render_info)
{
	return car_render_info ? car_render_info->Extra : nullptr;
}

int CarRenderInfo_GetRacerSlot(CarRenderInfo* car_render_info)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	return extra ? extra->RacerSlot : 0;
}

bool CarRenderInfo_IsLightOut(CarRenderInfo* car_render_info, DWORD light_id)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	return extra && (extra->LightsOut & light_id);
}

// What the vehicle side knows and the render side doesn't: DrawCar::OnService fills the car's render packet every frame,
// and CarRenderConn::Update reads it into the CarRenderInfo.
void(__thiscall* DrawCar_OnService)(void* DrawCar, BYTE* packet) = (void(__thiscall*)(void*, BYTE*))0x6B6FB0; // DrawCar::OnService(RenderConn::Pkt_Car_Service&)
BYTE*(__thiscall* GRaceStatus_GetRacerInfo)(void* race_status, void* simable) = (BYTE*(__thiscall*)(void*, void*))0x5E8B20; // GRaceStatus::GetRacerInfo(ISimable*)
unsigned int(__thiscall* PhysicsObject_GetWorldID)(void* simable) = (unsigned int(__thiscall*)(void*))0x686AF0; // PhysicsObject::GetWorldID, this: its ISimable

bool(*IEngineDamage_IHandle)() = (bool(*)())0x604250;

// simable: ISimable (Behavior::mIOwner). Null while the car isn't loaded.
CarRenderInfoExtra* CarRenderInfoExtra_FromSimable(void* simable)
{
	VehicleRenderConn* Conn = simable ? VehicleRenderConn_Find(PhysicsObject_GetWorldID(simable)) : nullptr;
	return Conn ? CarRenderInfo_GetExtra(Conn->mRenderInfo) : nullptr;
}

bool Simable_IsEngineBlown(DWORD* simable)
{
	if (!simable || !simable[1]) return false;
	DWORD* EngineDamage = UTL_COM_Object__IList_Find((DWORD*)simable[1], (void*)IEngineDamage_IHandle); // none on traffic
	return EngineDamage && ((bool(__thiscall*)(void*))(*(DWORD**)EngineDamage)[1])(EngineDamage); // IEngineDamage::IsBlown
}

void __cdecl DamageVehicle_RecordImpact(DWORD* damage_vehicle, int zone, float force)
{
	CarRenderInfoExtra* extra = CarRenderInfoExtra_FromSimable((void*)damage_vehicle[13]); // Behavior::mIOwner
	if (!extra || zone < 0 || zone >= NUM_DAMAGE_ZONES) return;

	extra->LastHitZone = zone;

	float Amount = force * (zone == 0 ? LIGHT_DAMAGE_SCALE_FRONT : LIGHT_DAMAGE_SCALE); // 0: DZ_FRONT
	if (Amount < LIGHT_DAMAGE_MIN) return;
	float& Damage = extra->LightDamage[zone];
	float NewDamage = Damage + Amount > 1.0f ? 1.0f : Damage + Amount;
	if (Damage < LIGHT_DAMAGE_BREAK && NewDamage >= LIGHT_DAMAGE_BREAK && Amount < LIGHT_DAMAGE_MIN_BREAK) return; // like AddDamageToSector, which takes it back
	Damage = NewDamage;
}

// 0x69C300 DamageVehicle::OnImpact, right after it has the damage zone (arg_4) and the hit's force in damagespecs FORCEs (var_40)
void __declspec(naked) DamageVehicle_OnImpactCodeCave()
{
	_asm
	{
		mov eax, [esp + 0x14] // force
		mov ecx, [esp + 0x5C] // zone
		push eax
		push ecx
		push edi // DamageVehicle
		call DamageVehicle_RecordImpact
		add esp, 0xC
		mov ecx, [edi + 0x78]
		mov eax, [ecx + 0x64]
		push 0x69C306
		retn
	}
}

// Totaling a car used to set all of its damage zones to the highest level: now only the one that was hit last, the others stay as they are.
// With NoFullDamageAfterTotaled = 1, only for racers.
void __cdecl DamageVehicle_DamageHitZone(DWORD* damageable)
{
	bool IsRacer = *damageable == 0x8AD324 || *damageable == 0x8AD680; // DamageRacer's and DamageDragster's IDamageable vtables
	if (NoFullDamageAfterTotaled == 1 && !IsRacer)
	{
		damageable[19] = (damageable[19] & 0xC0000000) | 0x36DB6DB6; // level 6 in all 10 zones, like the game does
		return;
	}

	CarRenderInfoExtra* extra = CarRenderInfoExtra_FromSimable((void*)damageable[-6]); // IDamageable is at DamageVehicle + 0x4C
	if (!extra || extra->LastHitZone < 0) return;

	int Shift = extra->LastHitZone * 3;
	damageable[19] = (damageable[19] & ~(7 << Shift)) | (6 << Shift); // DamageVehicle::mZoneDamage
}

// 0x69C57E DamageVehicle::Destroy
void __declspec(naked) DamageVehicle_DestroyCodeCave()
{
	_asm
	{
		push esi // IDamageable
		call DamageVehicle_DamageHitZone
		add esp, 4
		push 0x69C615
		retn
	}
}

void __fastcall DrawCar_OnService_Hook(DWORD* DrawCar, void* EDX_Unused, BYTE* packet)
{
	DrawCar_OnService(DrawCar, packet);

	void* Simable = (void*)DrawCar[13]; // Behavior::mIOwner
	void* Damageable = (void*)DrawCar[35]; // IDamageable (DrawCar::OnBehaviorChange)
	bool Totaled = Damageable && ((bool(__thiscall*)(void*))(*(DWORD**)Damageable)[6])(Damageable); // IDamageable::IsDestroyed

	// Flashers: a car that's totaled or has a blown engine has its four signals on.
	// The packet is reused and the game leaves these bits alone, so they get cleared here, too.
	if (!DisableLightFlareColors)
	{
		DWORD* OnLights = (DWORD*)(packet + 96); // becomes CarRenderInfo::mOnLights
		if (Totaled || Simable_IsEngineBlown((DWORD*)Simable)) *OnLights |= LIGHT_SIGNALS;
		else *OnLights &= ~LIGHT_SIGNALS;
	}

	CarRenderInfoExtra* extra = CarRenderInfoExtra_FromSimable(Simable);
	if (!extra) return; // not loaded yet

	extra->Totaled = Totaled;
	if (!*(DWORD*)(packet + 0x50) && !Totaled) // Pkt_Car_Service's damage zones: not damaged, or repaired
	{
		memset(extra->LightDamage, 0, sizeof(extra->LightDamage));
		extra->LastHitZone = -1;
	}

	// The car's racer (license plate driver names)
	BYTE* RaceStatus = *(BYTE**)_GRaceStatus;
	BYTE* RacerInfo = RaceStatus ? GRaceStatus_GetRacerInfo(RaceStatus, Simable) : nullptr;
	extra->RacerSlot = RacerInfo ? (RacerInfo - (RaceStatus + 0x18)) / 0x194 + 1 : 0;
}

DWORD CarRenderInfo_PickLightTexture(CarRenderInfo* car_render_info, DWORD* state_hashes, int state, bool headlights, DWORD off_hash)
{
	// The state's own texture if it's loaded, else what vanilla shows in that state (CarRenderInfo::UpdateLightStateTextures 0x737E30,
	// which only uses _OFF and _ON, and GetUsedCarTextureInfo only loads those):
	// - headlights (and their glass) are always _ON, whatever their state: DAMAGE0/OFF -> ON -> OFF, ON -> OFF
	// - brakelights are _ON when on, else _OFF, broken ones too: DAMAGE0 -> OFF -> ON, OFF -> ON, ON -> OFF
	// off_hash: the plain _OFF when the off texture is something else (_ONF): tried right after it when off, and instead of it when broken
	// (vanilla shows _OFF there, _ONF is only the off look): DAMAGE0 -> OFF -> ON, ONF -> OFF -> ON.
	// Nothing loaded: the state's own, as before.
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	DWORD Wanted = state_hashes[state];
	if (!extra) return Wanted;

	DWORD First = state_hashes[headlights ? 1 : 0];
	DWORD Second = state_hashes[headlights ? 0 : 1];
	DWORD Candidates[4] = { Wanted, First, Second, off_hash }; // headlights
	if (!headlights)
	{
		bool Broken = state == 2;
		Candidates[1] = Broken ? (off_hash ? off_hash : First) : First; // off texture (never _ONF when broken)
		Candidates[2] = Broken ? 0 : off_hash;
		Candidates[3] = Second; // _ON
	}
	for (int i = 0; i < 4; i++)
		if (Candidates[i] && extra->IsLightTextureLoaded(Candidates[i])) return Candidates[i];

	return Wanted;
}

static injector::hook_back<CarRenderInfo*(__fastcall*)(CarRenderInfo*, void*, RideInfo*)> hb_CarRenderInfo_ctor;
CarRenderInfo* __fastcall CarRenderInfo_ctor_Hook(CarRenderInfo* car_render_info, void* EDX_Unused, RideInfo* ride_info)
{
	// Before the game's constructor, so its own UpdateCarParts call finds it
	car_render_info->Extra = new CarRenderInfoExtra(car_render_info);

	return hb_CarRenderInfo_ctor.fun(car_render_info, EDX_Unused, ride_info);
}

static injector::hook_back<void(__fastcall*)(CarRenderInfo*, void*)> hb_CarRenderInfo_dtor;
void __fastcall CarRenderInfo_dtor_Hook(CarRenderInfo* car_render_info, void* EDX_Unused)
{
	if (car_render_info->Extra) delete car_render_info->Extra;
	car_render_info->Extra = nullptr;

	hb_CarRenderInfo_dtor.fun(car_render_info, EDX_Unused);
}

static injector::hook_back<void(__fastcall*)(CarRenderInfo*, void*)> hb_CarRenderInfo_UpdateCarParts;
void __fastcall CarRenderInfo_UpdateCarParts_Hook(CarRenderInfo* car_render_info, void* EDX_Unused)
{
	hb_CarRenderInfo_UpdateCarParts.fun(car_render_info, EDX_Unused);

	CarRenderInfo_UpdateDamageZoneTextures(car_render_info, car_render_info->mDamageZoneInfo); // Built undamaged (front end) or as damaged as it is

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (!extra) return;
	extra->UpdatePartMarkers();
	if (!DisableNeon) extra->UpdateNeonLines();
	extra->UpdateLicensePlate();
}

// CarRenderInfo::UpdateCarParts: the game gives the carbon fibre texture table only to a hood whose part has CARBONFIBRE; any IsCarbonFibreSlot part gets it the same way
bool __cdecl CarRenderInfo_UpdateCarParts_IsCarbonPart(CarRenderInfo* car_render_info, int CarSlotID, CarPart* part)
{
	// The right mirror is grouped with the left one (RideInfo::SetPart picks it from the left mirror's style), so it follows the left mirror's attribute
	if (CarSlotID == CARSLOTID_RIGHT_SIDE_MIRROR)
		part = car_render_info->pRideInfo ? RideInfo_GetPart(car_render_info->pRideInfo, CARSLOTID_LEFT_SIDE_MIRROR) : nullptr;

	bool IsCarbon = (IsCarbonFibreSlot(CarSlotID) || CarSlotID == CARSLOTID_RIGHT_SIDE_MIRROR)
		&& part && CarPart_GetAppliedAttributeIParam(part, CT_bStringHash("CARBONFIBRE"), 0) != 0;

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (extra && CarSlotID >= 0 && CarSlotID < CARSLOTID_NUM) extra->CarbonParts[CarSlotID] = IsCarbon;
	if (CarSlotID == CARSLOTID_HOOD) car_render_info->CarbonHood = IsCarbon;

	return IsCarbon;
}

void __declspec(naked) CarRenderInfo_UpdateCarParts_CarbonPartsCodeCave()
{
	_asm
	{
		pushad
		push dword ptr[esp + 0x20 + 0x28] // TheCarPart
		push eax // CarSlotID
		push edi // CarRenderInfo
		call CarRenderInfo_UpdateCarParts_IsCarbonPart
		add esp, 0x0C
		test al, al
		popad
		jz NotCarbon

		push 0
		push 73
		lea ecx, [edi + 0x5A8] // CarbonReplacementTextureTable
		push ecx
		mov ecx, esi // eModel
		mov eax, 0x4FB6E0 // eModel::AttachReplacementTextureTable
		call eax
		push 0x755A74
		retn

	NotCarbon :
		push 0x755A62 // MasterReplacementTextureTable
		retn
	}
}

// Whether CarRenderInfo::Render uses the carbon fibre light material for this slot's part (the game only does it for CarbonHood)
bool __cdecl CarRenderInfo_IsCarbonPart(CarRenderInfo* car_render_info, int CarSlotID)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	return extra && CarSlotID >= 0 && CarSlotID < CARSLOTID_NUM && extra->CarbonParts[CarSlotID];
}

void __declspec(naked) CarRenderInfo_Render_CarbonPartsCodeCave()
{
	_asm
	{
		pushad
		push edi // CarSlotID
		push esi // CarRenderInfo
		call CarRenderInfo_IsCarbonPart
		add esp, 8
		test al, al
		popad
		jz NotCarbon
		push dword ptr[esi + 0xDC] // LightMaterial_Carbon
		pop dword ptr[esp + 0x28] // LightMaterial

	NotCarbon :
		lea ecx, [edi - 0x0D]
		cmp ecx, 0x34
		ja DefaultCase
		movzx ecx, byte ptr[ecx + 0x7505CC]
		jmp dword ptr[ecx * 4 + 0x7505B4]

	DefaultCase :
		push 0x74EA1B
		retn
	}
}

// 0x756511 CarRenderConn::Update: every frame for every car in game
void(__thiscall* CarRenderInfo_UpdateFlashing)(CarRenderInfo* car_render_info) = (void(__thiscall*)(CarRenderInfo*))0x7375C0;
void __fastcall CarRenderInfo_UpdateFlashing_Hook(CarRenderInfo* car_render_info, void* EDX_Unused)
{
	CarRenderInfo_UpdateFlashing(car_render_info);

	// Flashers: a car blinking after a reset has its four signals on (mOnLights was just read from the packet, so they go off by themselves)
	if (!DisableLightFlareColors && car_render_info->mFlashing) car_render_info->mOnLights |= LIGHT_SIGNALS;

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (extra) extra->CheckLicensePlateDriverName();
}

// 0x7425F0 VehicleRenderConn::RefreshRenderInfo (this: CarRenderInfo)
void(__fastcall* VehicleRenderConn_RefreshRenderInfo)(CarRenderInfo* car_render_info, void* EDX_Unused) = (void(__fastcall*)(CarRenderInfo*, void*))0x7425F0;
void __fastcall VehicleRenderConn_RefreshRenderInfo_Hook(CarRenderInfo* car_render_info, void* EDX_Unused)
{
	VehicleRenderConn_RefreshRenderInfo(car_render_info, EDX_Unused);

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (extra) extra->RelocatePointers();
}

inline void NeonLines_Transform(bVector3* out, bMatrix4* m, bVector4* p)
{
	out->x = m->v0.x * p->x + m->v1.x * p->y + m->v2.x * p->z + m->v3.x;
	out->y = m->v0.y * p->x + m->v1.y * p->y + m->v2.y * p->z + m->v3.y;
	out->z = m->v0.z * p->x + m->v1.z * p->y + m->v2.z * p->z + m->v3.z;
}

inline void NeonLines_SetVertex(ePoly* poly, int v, bVector3* p, float sx, bVector3* a, float sy, bVector3* b, float u, float uv_v)
{
	poly->Vertices[v].x = p->x + a->x * sx + b->x * sy;
	poly->Vertices[v].y = p->y + a->y * sx + b->y * sy;
	poly->Vertices[v].z = p->z + a->z * sx + b->z * sy;
	poly->UVs[v][0] = u;
	poly->UVs[v][1] = uv_v;
}

// Renders one kind of neon lines (view, position, rotation, num_markers, markers, colour, width, shrink, brightness):
// each line is a camera-facing NEONBLUR ribbon with round caps, faded out and thickened with distance.
void NeonLines_Render(eView* view, bVector3* position, bMatrix4* local_world, TextureInfo* texture, NeonLine* lines, int num_lines, DWORD colour, float width, bool shrink, float brightness)
{
	if (num_lines <= 0 || !texture) return;

	float* Camera = (float*)view->pCamera; // Camera::CurrentKey: Matrix 0x00, Position 0x40, FieldOfView 0xC4
	if (!Camera) return;
	unsigned short FieldOfView = *(unsigned short*)((BYTE*)Camera + 0xC4);
	if (!FieldOfView) return;

	float dx = position->x - Camera[16];
	float dy = position->y - Camera[17];
	float dz = position->z - Camera[18];
	float Distance = sqrtf(dx * dx + dy * dy + dz * dz);
	float FovScale = NEON_LINE_FOV_SCALE / FieldOfView;
	FovScale *= FovScale;
	float Near = NEON_LINE_FADE_NEAR * FovScale;
	float Far = NEON_LINE_FADE_FAR * FovScale;

	float Fade = 1.0f, Size = 1.0f;
	if (Distance > Near)
	{
		if (Distance >= Far) return;
		float t = (Distance - Near) / (Far - Near);
		Fade = 1.0f - t;
		Size = t * NEON_LINE_FAR_SIZE + Fade;
	}

	int Alpha = (int)(Fade * brightness * (colour >> 24));
	if (Alpha <= 0) return;
	Alpha *= 2;
	if (Alpha > 254) Alpha = 254;

	bMatrix4* Identity = eFrameMallocMatrix(1);
	if (!Identity) return;
	memset(Identity, 0, sizeof(bMatrix4));
	Identity->v0.x = Identity->v1.y = Identity->v2.z = Identity->v3.w = 1.0f;

	float w = width * Size;
	bVector3 Right(Camera[0] * w, Camera[4] * w, Camera[8] * w);
	bVector3 Up(Camera[1] * w, Camera[5] * w, Camera[9] * w);

	ePoly Poly;
	ePoly_ePoly(&Poly);
	for (int v = 0; v < 4; v++)
	{
		Poly.Colours[v][0] = (BYTE)colour;
		Poly.Colours[v][1] = (BYTE)(colour >> 8);
		Poly.Colours[v][2] = (BYTE)(colour >> 16);
		Poly.Colours[v][3] = (BYTE)Alpha;
	}

	for (int i = 0; i < num_lines; i++)
	{
		bVector3 S, E;
		NeonLines_Transform(&S, local_world, &lines[i].Start->Matrix.v3);
		NeonLines_Transform(&E, local_world, &lines[i].End->Matrix.v3);

		if (shrink && i == 1) // the second underglow line is shortened by 6% at each end
		{
			bVector3 d((E.x - S.x) * NEON_LINE_SHRINK, (E.y - S.y) * NEON_LINE_SHRINK, (E.z - S.z) * NEON_LINE_SHRINK);
			S.x += d.x; S.y += d.y; S.z += d.z;
			E.x -= d.x; E.y -= d.y; E.z -= d.z;
		}

		// The line's direction on screen
		bVector3 ScreenS, ScreenE;
		eViewPlatInterface_GetScreenPosition(view, &ScreenS, &S);
		eViewPlatInterface_GetScreenPosition(view, &ScreenE, &E);
		float sx = ScreenE.x - ScreenS.x;
		float sy = ScreenE.y - ScreenS.y;
		float len = sqrtf(sx * sx + sy * sy);
		if (len > 0.0f) { sx /= len; sy /= len; }
		else { sx = 1.0f; sy = 0.0f; }

		// N: across the line (Right * sy - Up * sx), D: along it (Right * sx + Up * sy)
		bVector3 N(Right.x * sy - Up.x * sx, Right.y * sy - Up.y * sx, Right.z * sy - Up.z * sx);
		bVector3 D(Right.x * sx + Up.x * sy, Right.y * sx + Up.y * sy, Right.z * sx + Up.z * sy);

		// Body, one side: S, E, E - N, S - N
		NeonLines_SetVertex(&Poly, 0, &S, 0.0f, &N, 0.0f, &D, 0.5f, 0.5f);
		NeonLines_SetVertex(&Poly, 1, &E, 0.0f, &N, 0.0f, &D, 0.5f, 0.5f);
		NeonLines_SetVertex(&Poly, 2, &E, -1.0f, &N, 0.0f, &D, 0.5f, 0.0f);
		NeonLines_SetVertex(&Poly, 3, &S, -1.0f, &N, 0.0f, &D, 0.5f, 0.0f);
		eViewPlatInterface_RenderPoly(view, &Poly, texture, Identity, 0, 0.0f);

		// Body, other side: S, E, E + N, S + N
		NeonLines_SetVertex(&Poly, 2, &E, 1.0f, &N, 0.0f, &D, 0.5f, 0.0f);
		NeonLines_SetVertex(&Poly, 3, &S, 1.0f, &N, 0.0f, &D, 0.5f, 0.0f);
		eViewPlatInterface_RenderPoly(view, &Poly, texture, Identity, 0, 0.0f);

		// Start cap: S - N, S - N - D, S + N - D, S + N
		NeonLines_SetVertex(&Poly, 0, &S, -1.0f, &N, 0.0f, &D, 0.5f, 0.0f);
		NeonLines_SetVertex(&Poly, 1, &S, -1.0f, &N, -1.0f, &D, 0.0f, 0.0f);
		NeonLines_SetVertex(&Poly, 2, &S, 1.0f, &N, -1.0f, &D, 0.0f, 1.0f);
		NeonLines_SetVertex(&Poly, 3, &S, 1.0f, &N, 0.0f, &D, 0.5f, 1.0f);
		eViewPlatInterface_RenderPoly(view, &Poly, texture, Identity, 0, 0.0f);

		// End cap: E - N, E - N + D, E + N + D, E + N
		NeonLines_SetVertex(&Poly, 0, &E, -1.0f, &N, 0.0f, &D, 0.5f, 0.0f);
		NeonLines_SetVertex(&Poly, 1, &E, -1.0f, &N, 1.0f, &D, 1.0f, 0.0f);
		NeonLines_SetVertex(&Poly, 2, &E, 1.0f, &N, 1.0f, &D, 1.0f, 1.0f);
		NeonLines_SetVertex(&Poly, 3, &E, 1.0f, &N, 0.0f, &D, 0.5f, 1.0f);
		eViewPlatInterface_RenderPoly(view, &Poly, texture, Identity, 0, 0.0f);
	}
}

inline DWORD NeonLines_ScaleAlpha(DWORD colour, float scale)
{
	return (colour & 0xFFFFFF) | ((DWORD)((colour >> 24) * scale) << 24);
}

// All of the car's neon lines, in its neon part's colour. position and body_matrix as for CarRenderInfo::RenderFlaresOnCar.
void CarRenderInfo_RenderNeonLines(CarRenderInfo* carRenderInfo, eView* view, bVector3* position, bMatrix4* body_matrix)
{
	// Views 18..23 render the cube map the car's body reflects (sub_6DE300 loops eViews[18..23]; view IDs are eViews indices),
	// so the lines would show on the paint
	if (!view || (view->ID >= 18 && view->ID <= 23)) return;

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(carRenderInfo);
	if (!extra || !extra->HasNeonLines() || !extra->NeonBlurTexture) return;

	DWORD Colour = CarRenderInfo_GetNeonColour(carRenderInfo, false);
	if (!(Colour >> 24)) return;

	bMatrix4 LocalWorld;
	bCopy(&LocalWorld, body_matrix);
	LocalWorld.v3.x = position->x;
	LocalWorld.v3.y = position->y;
	LocalWorld.v3.z = position->z;
	LocalWorld.v3.w = 1.0f;

	if (!eView_GetVisibleState(view, &carRenderInfo->AABBMin, &carRenderInfo->AABBMax, &LocalWorld)) return;

	TextureInfo* Texture = extra->NeonBlurTexture;

	// Underglow: front, side and rear lines as one list.
	// Not for a neon part with the LED attribute: its underglow is only the glow on the road, the engine, cabin and trunk lines stay.
	CarPart* NeonPart = (CarPart*)RideInfo_GetPart(carRenderInfo->pRideInfo, CARSLOTID_UL_NEON);
	if (!NeonPart || !CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("LED"), 0))
	{
		NeonLine Underglow[NEON_LINE_MAX_PER_KIND * 3];
		int NumUnderglow = 0;
		for (int k = NEON_LINE_FRONT; k <= NEON_LINE_REAR; k++)
			for (int i = 0; i < extra->NumNeonLines[k]; i++)
				Underglow[NumUnderglow++] = extra->NeonLines[k][i];

		NeonLines_Render(view, position, &LocalWorld, Texture, Underglow, NumUnderglow, Colour, NeonLineWidthUnderglow, true, 1.0f);
	}

	// Engine, with a wide faint halo
	NeonLines_Render(view, position, &LocalWorld, Texture, extra->NeonLines[NEON_LINE_ENGINE], extra->NumNeonLines[NEON_LINE_ENGINE], Colour, NeonLineWidthEngine, false, 1.0f);
	if (NeonHaloWidthEngine > 0.0f)
		NeonLines_Render(view, position, &LocalWorld, Texture, extra->NeonLines[NEON_LINE_ENGINE], extra->NumNeonLines[NEON_LINE_ENGINE],
			NeonLines_ScaleAlpha(Colour, NeonHaloAlphaEngine), NeonLineWidthEngine * NeonHaloWidthEngine, false, 1.0f);

	// Cabin
	NeonLines_Render(view, position, &LocalWorld, Texture, extra->NeonLines[NEON_LINE_CABIN], extra->NumNeonLines[NEON_LINE_CABIN], Colour, NeonLineWidthCabin, false, 1.0f);

	// Trunk, with a halo
	NeonLines_Render(view, position, &LocalWorld, Texture, extra->NeonLines[NEON_LINE_TRUNK], extra->NumNeonLines[NEON_LINE_TRUNK], Colour, NeonLineWidthTrunk, false, 1.0f);
	if (NeonHaloWidthTrunk > 0.0f)
		NeonLines_Render(view, position, &LocalWorld, Texture, extra->NeonLines[NEON_LINE_TRUNK], extra->NumNeonLines[NEON_LINE_TRUNK],
			NeonLines_ScaleAlpha(Colour, NeonHaloAlphaTrunk), NeonLineWidthTrunk * NeonHaloWidthTrunk, false, 1.0f);
}

// 0x744EEA VehicleRenderConn::RenderFlares: the car's light flares, then its neon lines (not in the road reflection)
void __fastcall CarRenderInfo_RenderFlaresAndNeonLines(CarRenderInfo* carRenderInfo, void* EDX_Unused, eView* view, bVector3* position, bMatrix4* body_matrix, int force_light_state, int reflection, int renderFlareFlags)
{
	if (!DisableLightFlareColors) CarRenderInfo_RenderFlaresOnCar(carRenderInfo, EDX_Unused, view, position, body_matrix, force_light_state, reflection, renderFlareFlags);
	else CarRenderInfo_RenderFlaresOnCar_Game(carRenderInfo, view, (float*)position, (float*)body_matrix, force_light_state, reflection, renderFlareFlags);

	if (!DisableNeon && !reflection) CarRenderInfo_RenderNeonLines(carRenderInfo, view, position, body_matrix);
}
