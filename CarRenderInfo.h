#pragma once

#include "stdio.h"
#include "CarPart.h"

#include "InGameTypes.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"
#include "Game.h"

#define LIGHT_TEXTURE_CACHE_SIZE 24
#define LIGHT_TEXTURE_CHECK_FRAMES 60
DWORD CarRenderInfo_PickLightTexture(CarRenderInfo* car_render_info, DWORD* state_hashes, int state, bool headlights, DWORD off_hash = 0); // CarRenderInfoExtra.h

// Damage zone textures (per car, [CarRenderInfo] DamageZoneTextures): meshes baked into parts with these texture names show DAMAGE0 once their zone
// is damaged, the same zones that turn on the DAMAGE0_* parts (CarRenderInfo::SetPlayerDamage), and DEFAULTALPHA (not drawn) until then.
// They take entries 65-70 (the game's unused window decal entries, after the attachments); attachments drop their normal maps on these cars to make room.
#define DAMAGE_ZONE_REPLACEMENT_ENTRY 65 // 65-70
#define DAMAGE_ZONE_NUM 6

const char* DamageZoneTextureNames[DAMAGE_ZONE_NUM] = { "DAMAGE0_FRONT", "DAMAGE0_FRONTLEFT", "DAMAGE0_FRONTRIGHT", "DAMAGE0_REAR", "DAMAGE0_REARLEFT", "DAMAGE0_REARRIGHT" };
const int DamageZoneShifts[DAMAGE_ZONE_NUM] = { 0, 12, 15, 3, 18, 21 }; // 3 bits each in DamageZone::Info

bool CarRenderInfo_HasDamageZoneTextures(CarRenderInfo* carRenderInfo)
{
	return carRenderInfo && carRenderInfo->pRideInfo && CarConfigs[carRenderInfo->pRideInfo->Type].CarRenderInfo.DamageZoneTextures;
}

// Both tables (the carbon one is only copied from the main one when the car is built)
void CarRenderInfo_UpdateDamageZoneTextures(CarRenderInfo* carRenderInfo, unsigned int DamageZoneInfo)
{
	if (!CarRenderInfo_HasDamageZoneTextures(carRenderInfo)) return;

	for (int i = 0; i < DAMAGE_ZONE_NUM; i++)
	{
		DWORD Texture = ((DamageZoneInfo >> DamageZoneShifts[i]) & 7) ? CT_bStringHash("DAMAGE0") : CT_bStringHash("DEFAULTALPHA");
		ReplacementTextureEntry* Entries[2] = { &carRenderInfo->MasterReplacementTextureTable[DAMAGE_ZONE_REPLACEMENT_ENTRY + i], &carRenderInfo->CarbonReplacementTextureTable[DAMAGE_ZONE_REPLACEMENT_ENTRY + i] };

		for (int t = 0; t < 2; t++)
		{
			if (Entries[t]->hNewNameHash == Texture) continue;
			Entries[t]->hOldNameHash = bStringHash((char*)DamageZoneTextureNames[i]);
			Entries[t]->hNewNameHash = Texture;
			Entries[t]->pTextureInfo = (DWORD*)-1;
		}
	}
}

//char TextureName[255];
//char* NormalMapSuffix = (char*)"_N";
//int InteriorTextureHash, InteriorNormalTextureHash;

bool CarRenderInfo_IsLightOut(CarRenderInfo* car_render_info, DWORD light_id); // CarRenderInfoExtra.h

int CarRenderInfo_GetLightState(CarRenderInfo* carRenderInfo, int LightID)
{
	int result = 0; // OFF
	bool DamageLights = false;

	RideInfo* rideInfo = carRenderInfo->pRideInfo;
	if (rideInfo)
	{
		DamageLights = CarConfigs[rideInfo->Type].Textures.DamageLights;
	}

	int OnLights = carRenderInfo->mOnLights;
	int BrokenLights = carRenderInfo->mBrokenLights;

	if (OnLights & LightID) result = 1; // ON
	if (BrokenLights & LightID) result = DamageLights ? 2 : 0; // DAMAGE0 or OFF
	if (CarRenderInfo_IsLightOut(carRenderInfo, LightID)) result = 0; // totaled, but not hit there

	return result;
}

void __fastcall CarRenderInfo_UpdateLightStateTextures(CarRenderInfo* carRenderInfo, void* EDX_Unused)
{
	ReplacementTextureEntry* BodyReplacementTextureTable = carRenderInfo->MasterReplacementTextureTable;
	ReplacementTextureEntry* BodyReplacementTextureTableCarbon = carRenderInfo->CarbonReplacementTextureTable;
	UsedCarTextureInfo* UsedTextureInfos = &carRenderInfo->mUsedTextureInfos;

	bool OwnCentre = false;
	bool OwnReverse = false;

	char TextureNameBuf[64];

	RideInfo* rideInfo = carRenderInfo->pRideInfo;
	if (rideInfo)
	{
		OwnCentre = CarConfigs[rideInfo->Type].Textures.CentreBrake;
		OwnReverse = CarConfigs[rideInfo->Type].Textures.Reverse;
	}

	// Headlights
	int LeftHLState = (*(int*)_ForceHeadlightsOn) ? 1 : CarRenderInfo_GetLightState(carRenderInfo, 1);
	int RightHLState = (*(int*)_ForceHeadlightsOn) ? 1 : CarRenderInfo_GetLightState(carRenderInfo, 2);

	if (rideInfo && !CarConfigs[rideInfo->Type].Textures.HeadlightOff) // If headlight off texture is disabled
	{
		if (LeftHLState == 0) LeftHLState = 1;
		if (RightHLState == 0) RightHLState = 1;
	}

	// Each state falls back to a loaded texture (CarRenderInfo_PickLightTexture), so a missing one doesn't make the part invisible
	DWORD ReplaceHLLeft = CarRenderInfo_PickLightTexture(carRenderInfo, UsedTextureInfos->ReplaceHeadlightHash, LeftHLState, true);
	DWORD ReplaceHLRight = CarRenderInfo_PickLightTexture(carRenderInfo, UsedTextureInfos->ReplaceHeadlightHash, RightHLState, true);
	DWORD ReplaceHLGlassLeft = CarRenderInfo_PickLightTexture(carRenderInfo, UsedTextureInfos->ReplaceHeadlightGlassHash, LeftHLState, true);
	DWORD ReplaceHLGlassRight = CarRenderInfo_PickLightTexture(carRenderInfo, UsedTextureInfos->ReplaceHeadlightGlassHash, RightHLState, true);

	// Normal table
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 27, ReplaceHLLeft, 73); // Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 37, ReplaceHLLeft, 73); // Mapped Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 28, ReplaceHLRight, 73); // Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 38, ReplaceHLRight, 73); // Mapped Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 32, ReplaceHLGlassLeft, 73); // Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 42, ReplaceHLGlassLeft, 73); // Mapped Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 33, ReplaceHLGlassRight, 73); // Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 43, ReplaceHLGlassRight, 73); // Mapped Glass Right

	// CF table
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 27, ReplaceHLLeft, 73); // Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 37, ReplaceHLLeft, 73); // Mapped Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 28, ReplaceHLRight, 73); // Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 38, ReplaceHLRight, 73); // Mapped Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 32, ReplaceHLGlassLeft, 73); // Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 42, ReplaceHLGlassLeft, 73); // Mapped Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 33, ReplaceHLGlassRight, 73); // Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 43, ReplaceHLGlassRight, 73); // Mapped Glass Right


	// Brakelights
	int LeftBLState = *(int*)_ForceBrakelightsOn ? 1 : CarRenderInfo_GetLightState(carRenderInfo, 8);
	int RightBLState = *(int*)_ForceBrakelightsOn ? 1 : CarRenderInfo_GetLightState(carRenderInfo, 16);
	int CentreBLState = CarRenderInfo_GetLightState(carRenderInfo, 32);

	// With BrakelightOnfInGame the off texture is _ONF; _OFF (from _ON, which is always there) stays as its fallback
	DWORD BLOffHash = bStringHash2((char*)"_OFF", bStringUnhash(UsedTextureInfos->ReplaceBrakelightHash[1], "_ON"));
	DWORD ReplaceBLLeft = CarRenderInfo_PickLightTexture(carRenderInfo, UsedTextureInfos->ReplaceBrakelightHash, LeftBLState, false, BLOffHash);
	DWORD ReplaceBLRight = CarRenderInfo_PickLightTexture(carRenderInfo, UsedTextureInfos->ReplaceBrakelightHash, RightBLState, false, BLOffHash);
	DWORD ReplaceBLCentre = CarRenderInfo_PickLightTexture(carRenderInfo, UsedTextureInfos->ReplaceBrakelightHash, CentreBLState, false, BLOffHash);
	DWORD ReplaceBLGlassLeft = CarRenderInfo_PickLightTexture(carRenderInfo, UsedTextureInfos->ReplaceBrakelightGlassHash, LeftBLState, false);
	DWORD ReplaceBLGlassRight = CarRenderInfo_PickLightTexture(carRenderInfo, UsedTextureInfos->ReplaceBrakelightGlassHash, RightBLState, false);
	DWORD ReplaceBLGlassCentre = CarRenderInfo_PickLightTexture(carRenderInfo, UsedTextureInfos->ReplaceBrakelightGlassHash, CentreBLState, false);

	// Centre Brakelight (had to read the texture as we have no space for it in CRI)
	if (OwnCentre)
	{
		sprintf(TextureNameBuf, "%s_CENTRE_BRAKELIGHT", GetCarTypeName(rideInfo->Type)); // Centre brakelight texture prefix
		DWORD CentreBLTex = bStringHash(TextureNameBuf);

		CarPart* Part = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_BRAKELIGHT); // Brakelights
		if (Part)
		{
			CentreBLTex = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_CENTRE"), CentreBLTex); // TEXTURE_NAME
		}

		DWORD CentreBLHashes[3] = { bStringHash2((char*)"_OFF", CentreBLTex), bStringHash2((char*)"_ON", CentreBLTex), bStringHash2((char*)"_DAMAGE0", CentreBLTex) };
		ReplaceBLCentre = CarRenderInfo_PickLightTexture(carRenderInfo, CentreBLHashes, CentreBLState, false);
	}

	// Normal table
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 29, ReplaceBLLeft, 73); // Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 39, ReplaceBLLeft, 73); // Mapped Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 30, ReplaceBLRight, 73); // Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 40, ReplaceBLRight, 73); // Mapped Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 31, ReplaceBLCentre, 73); // Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 41, ReplaceBLCentre, 73); // Mapped Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 34, ReplaceBLGlassLeft, 73); // Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 44, ReplaceBLGlassLeft, 73); // Mapped Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 35, ReplaceBLGlassRight, 73); // Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 45, ReplaceBLGlassRight, 73); // Mapped Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 36, ReplaceBLGlassCentre, 73); // Glass Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 46, ReplaceBLGlassCentre, 73); // Mapped Glass Centre

	// CF table
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 29, ReplaceBLLeft, 73); // Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 39, ReplaceBLLeft, 73); // Mapped Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 30, ReplaceBLRight, 73); // Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 40, ReplaceBLRight, 73); // Mapped Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 31, ReplaceBLCentre, 73); // Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 41, ReplaceBLCentre, 73); // Mapped Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 34, ReplaceBLGlassLeft, 73); // Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 44, ReplaceBLGlassLeft, 73); // Mapped Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 35, ReplaceBLGlassRight, 73); // Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 45, ReplaceBLGlassRight, 73); // Mapped Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 36, ReplaceBLGlassCentre, 73); // Glass Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 46, ReplaceBLGlassCentre, 73); // Mapped Glass Centre

	// Reverse lights
	if (OwnReverse)
	{
		int RevLState = *(int*)_ForceReverselightsOn ? 1 : CarRenderInfo_GetLightState(carRenderInfo, 192);

		DWORD ReplaceRevL = CarRenderInfo_PickLightTexture(carRenderInfo, UsedTextureInfos->ReplaceReverselightHash, RevLState, false);

		// Normal table
		ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 47, CT_bStringHash("REVERSE_LEFT"), ReplaceRevL, 73); // Left Reverse
		ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 48, CT_bStringHash("REVERSE_RIGHT"), ReplaceRevL, 73); // Right Reverse
		// CF table
		ReplacementTextureTable_WriteEntry(BodyReplacementTextureTableCarbon, 47, CT_bStringHash("REVERSE_LEFT"), ReplaceRevL, 73); // Left Reverse
		ReplacementTextureTable_WriteEntry(BodyReplacementTextureTableCarbon, 48, CT_bStringHash("REVERSE_RIGHT"), ReplaceRevL, 73); // Right Reverse
	}
}

void __fastcall CarRenderInfo_UpdateCarReplacementTextures(CarRenderInfo* carRenderInfo, void* EDX_Unused)
{
	ReplacementTextureEntry* BodyReplacementTextureTable = carRenderInfo->MasterReplacementTextureTable;
	ReplacementTextureEntry* BodyReplacementTextureTableCarbon = carRenderInfo->CarbonReplacementTextureTable;
	UsedCarTextureInfo* UsedTextureInfos = &carRenderInfo->mUsedTextureInfos;

	char srcTextureNameBuf[64];
	DWORD srcTextureHash = 0;
	DWORD TextureHash = 0;

	// Do Extra Customization texture replacements
	if (!DisableTextureReplacement)
	{
		RideInfo* rideInfo = carRenderInfo->pRideInfo;

		if (rideInfo)
		{
			// INTERIOR and INTERIOR_N replacement
			CarPart* Part = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_INTERIOR);
			sprintf(srcTextureNameBuf, "%s_INTERIOR", GetCarTypeName(rideInfo->Type));
			srcTextureHash = bStringHash(srcTextureNameBuf);

			if (Part)
			{
				TextureHash = CarPart_GetTextureNameHash(Part);
				if (TextureHash)
				{
					ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 49, srcTextureHash, TextureHash, 73); // INTERIOR
					ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 50, bStringHash2((char*)"_N", srcTextureHash), bStringHash2((char*)"_N", TextureHash), 73); // INTERIOR_N
				}
			}

			// LICENSEPLATE: on cars with [CarRenderInfo] CalculatePlateMarkersFromMesh, the plates baked in the body are hidden and the plate model
			// is drawn on them instead (CarLicensePlates_Update) with its own texture table (CarRenderInfoExtra::UpdateLicensePlate). Other cars keep them,
			// with the license plate part's texture.
			if (CarConfigs[rideInfo->Type].CarRenderInfo.CalculatePlateMarkersFromMesh && !DisableCalculatePlateMarkersFromMesh)
			{
				ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 51, 0x4C95C6F8, CT_bStringHash("DEFAULTALPHA"), 73); // LICENSEPLATE
				ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 52, bStringHash2((char*)"_N", 0x4C95C6F8), CT_bStringHash("DEFAULTALPHA"), 73); // LICENSEPLATE_N
			}
			else
			{
				Part = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LICENSE_PLATE);

				if (Part)
				{
					TextureHash = CarPart_GetTextureNameHash(Part);
					if (TextureHash)
					{
						ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 51, 0x4C95C6F8, TextureHash, 73); // LICENSEPLATE
						ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 52, bStringHash2((char*)"_N", 0x4C95C6F8), bStringHash2((char*)"_N", TextureHash), 73); // LICENSEPLATE_N
					}
				}
			}

			// TIRE
			Part = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_UL_TIRE_TEXTURE);

			if (Part)
			{
				TextureHash = CarPart_GetTextureNameHash(Part);
				if (TextureHash)
				{
					ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 53, 0xE4CEA024, TextureHash, 73); // TIRE_STYLE01
					ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 54, bStringHash2((char*)"_N", 0xE4CEA024), bStringHash2((char*)"_N", TextureHash), 73); // TIRE_STYLE01_N
				}
			}

			// Attachments
			// Without damage zone textures: 55-64 ATTACHMENT0-4 with their normal maps, 65-69 ATTACHMENT5-9
			// With them: 55-64 ATTACHMENT0-9 without normal maps (65-70 are the damage zones)

			bool AttachmentNormalMaps = !CarRenderInfo_HasDamageZoneTextures(carRenderInfo);

			for (int i = 0; i < 10; i++)
			{
				Part = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_ATTACHMENT0 + i);

				if (Part)
				{
					srcTextureHash = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_OLD"), 0);
					TextureHash = CarPart_GetTextureNameHash(Part);

					if (srcTextureHash && TextureHash)
					{
						int Entry = !AttachmentNormalMaps ? 55 + i : (i < 5 ? 55 + i * 2 : 65 + (i - 5));
						ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, Entry, srcTextureHash, TextureHash, 73); // Add replacement texture
						if (AttachmentNormalMaps && i < 5) ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, Entry + 1, bStringHash2((char*)"_N", srcTextureHash), bStringHash2((char*)"_N", TextureHash), 73); // Normal map (ATTACHMENT0-4 only)
					}
				}
			}
		}
	}

	// Copy main table to CF table
	memcpy(BodyReplacementTextureTableCarbon, BodyReplacementTextureTable, sizeof(carRenderInfo->MasterReplacementTextureTable));

	// Do CF Stuff
	DWORD Carbonfibre = CT_bStringHash("CARBONFIBRE");

	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 0, Carbonfibre, 73); // Skin1
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 1, UsedTextureInfos->ReplaceGlobalSkinHash, 73); // Skin1b
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 2, UsedTextureInfos->ReplaceGlobalSkinHash, 73); // Global_Skin1
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 3, Carbonfibre, 73); // Carskin_Carbonfibre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 4, Carbonfibre, 73); // CARSKIN_GLOBALCARBONFIBRE
}

void GetUsedCarTextureInfo(UsedCarTextureInfo* info, RideInfo* rideInfo, int front_end_only)
{
	if (!rideInfo || (int)rideInfo->Type < 0 || (int)rideInfo->Type >= CarCount)
	{
		memset(info, 0, sizeof(UsedCarTextureInfo));
		return;
	}

	char* CarTypeName = GetCarTypeName(rideInfo->Type);
	int NumUsedCarTextures = 0;
	int NumTempUsedCarTextures = 0;

	bool IsInFE = *(int*)_TheGameFlowManager == 3;

	memset(info, 0, sizeof(UsedCarTextureInfo));

	char TextureNameBuf[64];

	sprintf(TextureNameBuf, "%s_SKIN1", CarTypeName); // SKIN1
	info->MappedSkinHash = bStringHash(TextureNameBuf);

	sprintf(TextureNameBuf, "%s_SKIN1B", CarTypeName); // SKIN1B
	info->MappedSkinbHash = bStringHash(TextureNameBuf);

	info->MappedGlobalSkinHash = CT_bStringHash("GLOBAL_SKIN1"); // Global Skin1

	CarPart* Part = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_FRONT_WHEEL); // Front wheel
	DWORD TextureHash = 0;

	if (Part)
	{
		TextureHash = CarPart_GetTextureNameHash(Part);
		if (TextureHash) info->MappedWheelHash = bStringHash2((char*)"_WHEEL", TextureHash);
		else
		{
			sprintf(TextureNameBuf, "%s_TIRE", CarTypeName);
			info->MappedWheelHash = CarConfigs[rideInfo->Type].Textures.TireInnerMask ? bStringHash(TextureNameBuf) : 0;
		}
	}

	Part = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_REAR_WHEEL); // Rear wheel
	if (Part)
	{
		TextureHash = CarPart_GetTextureNameHash(Part);
		if (TextureHash) info->MappedSpinnerHash = bStringHash2((char*)"_WHEEL", TextureHash);
		else
		{
			sprintf(TextureNameBuf, "%s_TIRE", CarTypeName);
			info->MappedSpinnerHash = CarConfigs[rideInfo->Type].Textures.TireInnerMask ? bStringHash(TextureNameBuf) : 0;
		}
	}

	info->MappedSpoilerHash = CT_bStringHash("SPOILER_SKIN1"); // Spoiler

	info->MappedRoofScoopHash = CT_bStringHash("ROOF_SKIN"); // Roof scoop

	TextureHash = rideInfo->mCompositeSkinHash; // Replace skin hashes
	if (TextureHash)
	{
		info->ReplaceSkinHash = TextureHash; // mCompositeSkinHash
		info->ReplaceWheelHash = rideInfo->mCompositeWheelHash; // mCompositeWheelHash
		info->ReplaceSpinnerHash = rideInfo->mCompositeSpinnerHash; // mCompositeSpinnerHash

		/*Part = RideInfo_GetPart(RideInfo, CARSLOTID_BASE_PAINT);
		if (Part) TextureHash = CarPart_GetTextureNameHash(Part);
		else TextureHash = 0;*/

		info->ReplaceSpoilerHash = TextureHash;
	}
	else // non-skinnable cars
	{
		TextureHash = info->MappedSkinHash;
		info->ReplaceSkinHash = TextureHash;
		info->ReplaceSpoilerHash = TextureHash;
		info->ReplaceWheelHash = 0;
		info->ReplaceSpinnerHash = 0;
	}

	info->ReplaceRoofScoopHash = TextureHash;

	info->ReplaceSkinbHash = 0;
	info->ReplaceGlobalSkinHash = info->ReplaceSkinHash;

	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, rideInfo->mCompositeSkinHash ? rideInfo->mCompositeSkinHash : info->ReplaceSkinHash); // Add replace skin hash
	//if (info->ReplaceSkinbHash) NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceSkinbHash);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, rideInfo->mCompositeWheelHash ? rideInfo->mCompositeWheelHash : info->ReplaceWheelHash); // Add replace wheel hash
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, rideInfo->mCompositeSpinnerHash ? rideInfo->mCompositeSpinnerHash : info->ReplaceSpinnerHash); // Add replace spinner hash

	NumTempUsedCarTextures = GetTempCarSkinTextures(info->TexturesToLoadTemp, NumTempUsedCarTextures, MaxTempTex, rideInfo);

	sprintf(TextureNameBuf, "%s_SKIN2", CarTypeName); // SKIN2
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf)); // Add Skin2

	sprintf(TextureNameBuf, "%s_SKIN3", CarTypeName); // SKIN3
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf)); // Add Skin3

	sprintf(TextureNameBuf, "%s_SKIN4", CarTypeName); // SKIN4
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf)); // Add Skin4

	// Light textures
	sprintf(TextureNameBuf, "%s_KIT00_HEADLIGHT", CarTypeName); // Headlight texture prefix
	DWORD HLTex = bStringHash(TextureNameBuf);

	sprintf(TextureNameBuf, "%s_KIT00_BRAKELIGHT", CarTypeName); // Brakelight texture prefix
	DWORD BLTex = bStringHash(TextureNameBuf);

	bool OwnCentre = CarConfigs[rideInfo->Type].Textures.CentreBrake;
	bool OwnReverse = CarConfigs[rideInfo->Type].Textures.Reverse;

	DWORD CentreBLTex = BLTex;
	DWORD RevLTex = BLTex;

	if (OwnCentre)
	{
		sprintf(TextureNameBuf, "%s_CENTRE_BRAKELIGHT", CarTypeName); // Centre brakelight texture prefix
		CentreBLTex = bStringHash(TextureNameBuf);
	}

	if (OwnReverse)
	{
		sprintf(TextureNameBuf, "%s_REVERSE", CarTypeName); // Reverse light texture prefix
		RevLTex = bStringHash(TextureNameBuf);
	}

	// Check texture name from attributes
	Part = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_HEADLIGHT); // Headlights
	if (Part)
	{
		HLTex = CarPart_GetAppliedAttributeUParam(Part, 0x10C98090, HLTex); // TEXTURE_NAME
	}

	Part = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_BRAKELIGHT); // Brakelights
	if (Part)
	{
		BLTex = CarPart_GetAppliedAttributeUParam(Part, 0x10C98090, BLTex); // TEXTURE_NAME
		CentreBLTex = OwnCentre ? CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_CENTRE"), CentreBLTex) : BLTex; // TEXTURE_NAME
		RevLTex = OwnReverse ? CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_REVERSE"), RevLTex) : BLTex; // TEXTURE_NAME
	}

	info->MappedLightHash[0] = CT_bStringHash("HEADLIGHT_LEFT");
	info->MappedLightHash[1] = CT_bStringHash("HEADLIGHT_RIGHT");
	info->MappedLightHash[5] = CT_bStringHash("HEADLIGHT_GLASS_LEFT");
	info->MappedLightHash[6] = CT_bStringHash("HEADLIGHT_GLASS_RIGHT");
	info->MappedLightHash[2] = CT_bStringHash("BRAKELIGHT_LEFT");
	info->MappedLightHash[3] = CT_bStringHash("BRAKELIGHT_RIGHT");
	info->MappedLightHash[4] = CT_bStringHash("BRAKELIGHT_CENTRE");
	info->MappedLightHash[7] = CT_bStringHash("BRAKELIGHT_GLASS_LEFT");
	info->MappedLightHash[8] = CT_bStringHash("BRAKELIGHT_GLASS_RIGHT");
	info->MappedLightHash[9] = CT_bStringHash("BRAKELIGHT_GLASS_CENTRE");
	//info->MappedLightHash[10] = CT_bStringHash("REVERSE_LIGHT"); // New dynamic name for reverse lights

	bool Onf = !IsInFE && CarConfigs[rideInfo->Type].Textures.BrakelightOnfInGame;

	info->ReplaceHeadlightHash[0] = bStringHash2((char*)"_OFF", HLTex);
	info->ReplaceHeadlightHash[1] = bStringHash2((char*)"_ON", HLTex);
	info->ReplaceHeadlightHash[2] = bStringHash2((char*)"_DAMAGE0", HLTex);
	info->ReplaceHeadlightGlassHash[0] = bStringHash2((char*)"_GLASS_OFF", HLTex);
	info->ReplaceHeadlightGlassHash[1] = bStringHash2((char*)"_GLASS_ON", HLTex);
	info->ReplaceHeadlightGlassHash[2] = bStringHash2((char*)"_GLASS_DAMAGE0", HLTex);
	info->ReplaceBrakelightHash[0] = bStringHash2(Onf ? (char*)"_ONF" : (char*)"_OFF", BLTex);
	info->ReplaceBrakelightHash[1] = bStringHash2((char*)"_ON", BLTex);
	info->ReplaceBrakelightHash[2] = bStringHash2((char*)"_DAMAGE0", BLTex);
	info->ReplaceBrakelightGlassHash[0] = bStringHash2((char*)"_GLASS_OFF", BLTex);
	info->ReplaceBrakelightGlassHash[1] = bStringHash2((char*)"_GLASS_ON", BLTex);
	info->ReplaceBrakelightGlassHash[2] = bStringHash2((char*)"_GLASS_DAMAGE0", BLTex);
	info->ReplaceReverselightHash[0] = OwnReverse ? bStringHash2((char*)"_OFF", RevLTex) : 0;
	info->ReplaceReverselightHash[1] = OwnReverse ? bStringHash2((char*)"_ON", RevLTex) : 0;
	info->ReplaceReverselightHash[2] = OwnReverse ? bStringHash2((char*)"_DAMAGE0", RevLTex) : 0;

	// Add light textures to the table
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightHash[0]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightHash[1]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightHash[2]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightGlassHash[0]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightGlassHash[1]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightGlassHash[2]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightHash[0]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightHash[1]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightHash[2]);
	if (Onf) NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash2((char*)"_OFF", BLTex)); // _ONF's fallback
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightGlassHash[0]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightGlassHash[1]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightGlassHash[2]);

	if (OwnCentre) // Don't have space in struct, names will get read again in UpdateLightStateTextures
	{
		NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash2((char*)"_OFF", CentreBLTex));
		NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash2((char*)"_ON", CentreBLTex));
		NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash2((char*)"_DAMAGE0", CentreBLTex));
	}

	if (OwnReverse)
	{
		NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceReverselightHash[0]);
		NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceReverselightHash[1]);
		NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceReverselightHash[2]);
	}

	// Add other car textures
	sprintf(TextureNameBuf, "%s_MISC", CarTypeName); // MISC
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_MISC_N", CarTypeName); // MISC_N
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_INTERIOR", CarTypeName); // INTERIOR
	TextureHash = bStringHash(TextureNameBuf);
	Part = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_INTERIOR); // Interior
	if (Part)
	{
		TextureHash = CarPart_GetAppliedAttributeUParam(Part, 0x10C98090, TextureHash); // TEXTURE_NAME
	}
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	//sprintf(TextureNameBuf, "%s_INTERIOR_N", CarTypeName); // INTERIOR_N
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash2((char*)"_N", TextureHash));

	sprintf(TextureNameBuf, "%s_BADGING", CarTypeName); // BADGING
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->MappedBadgingHash = TextureHash;

	sprintf(TextureNameBuf, "%s_BADGING_N", CarTypeName); // BADGING_N
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_DRIVER", CarTypeName); // DRIVER
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_ENGINE", CarTypeName); // ENGINE
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_BADGING_EU", CarTypeName); // BADGING_EU
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_LICENSE_PLATE", CarTypeName); // LICENSE_PLATE
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->MappedLicensePlateHash = TextureHash;

	sprintf(TextureNameBuf, "%s_SIDELIGHT", CarTypeName); // SIDELIGHT
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_DOOR_HANDLE", CarTypeName); // DOOR_HANDLE
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_LOGO", CarTypeName); // LOGO
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	//sprintf(TextureNameBuf, "AUDIO_SKIN", CarTypeName); // AUDIO_SKIN (U2 leftover??)
	//NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	char* ShadowSuffix = IsInFE ? (char*)"FE" : (char*)"IG";
	sprintf(TextureNameBuf, "%s_SHADOW%s", CarTypeName, ShadowSuffix); // SHADOWFE/IG
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->ShadowHash = TextureHash;

	sprintf(TextureNameBuf, "%s_NEON", CarTypeName); // NEON
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_TIRE", CarTypeName); // TIRE
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->MappedTireHash = TextureHash;

	sprintf(TextureNameBuf, "%s_TIRE_N", CarTypeName); // TIRE_N
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_RIM", CarTypeName); // RIM
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->MappedRimHash = TextureHash;

	sprintf(TextureNameBuf, "%s_RIM_BLUR", CarTypeName); // RIM_BLUR
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->MappedRimBlurHash = TextureHash;

	sprintf(TextureNameBuf, "%s_TREAD", CarTypeName); // TREAD
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_TREAD_N", CarTypeName); // TREAD_N
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	// Attachments
	DWORD srcTextureHash = 0;

	for (int i = 0; i < 10; i++)
	{
		Part = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_ATTACHMENT0 + i);

		if (Part)
		{
			srcTextureHash = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_OLD"), 0);
			TextureHash = CarPart_GetTextureNameHash(Part);

			if (srcTextureHash && TextureHash)
			{
				UsedCarTextureReplace(info->TexturesToLoadPerm, NumUsedCarTextures, srcTextureHash, TextureHash); // Add replacement texture
				if (i < 5) UsedCarTextureReplace(info->TexturesToLoadPerm, NumUsedCarTextures, bStringHash2((char*)"_N", srcTextureHash), bStringHash2((char*)"_N", TextureHash)); // Normal map (ATTACHMENT0-4 only)
			}
		}
	}

	// Load decals
	DWORD Size;
	DWORD Shape;
	DWORD DecalNameHash;

	int DecalSlot1 = CARSLOTID_DECAL_FRONT_WINDOW_TEX0;
	int DecalSlot8 = CARSLOTID_DECAL_FRONT_WINDOW_TEX7;

	for (int i = CARSLOTID_DECAL_MODEL_FIRST; i <= CARSLOTID_DECAL_MODEL_LAST; i++)
	{
		Part = (CarPart*)RideInfo_GetPart(rideInfo, i); // Decal dummy part
		if (Part)
		{
			Size = CarPart_GetAppliedAttributeUParam(Part, 0x001CAD5A, 0); // SIZE
			Shape = CarPart_GetAppliedAttributeUParam(Part, 0x03B16390, 0); // SHAPE

			if (Shape && Size)
			{
				for (int j = DecalSlot1; j <= DecalSlot8; j++)
				{
					Part = (CarPart*)RideInfo_GetPart(rideInfo, j); // Decal texture part
					if (Part)
					{
						DecalNameHash = CarPart_GetAppliedAttributeUParam(Part, 0x0019CBC0, 0); // NAME

						if (DecalNameHash)
						{
							switch (Shape)
							{
							case 0x7A8B6BD0: // SQUARE
								DecalNameHash = bStringHash2((char*)"_SQUARE", DecalNameHash);
								break;
							case 0x001C0D0D: // RECT
								DecalNameHash = bStringHash2((char*)"_RECT", DecalNameHash);
								break;
							case 0x001EDC08: // WIDE
								DecalNameHash = bStringHash2((char*)"_WIDE", DecalNameHash);
								break;
							}

							NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, DecalNameHash);
						}
					}
				}
			}
		}

		DecalSlot1 += 8;
		DecalSlot8 += 8;
	}

	info->NumTexturesToLoadPerm = NumUsedCarTextures;
	info->NumTexturesToLoadTemp = NumTempUsedCarTextures;
}

/*
void __declspec(naked) GetUsedCarTextureInfo_InteriorTextureCodeCave()
{
	_asm
	{
		mov eax, [esp + 0x84] // RideInfo
		test eax, eax
		jz caveexit
		mov ecx, [eax + 0xB8] // Interior CarPart
		test ecx, ecx
		jz caveexit
		call CarPart_GetTextureNameHash
		test eax, eax
		jz caveexit

		mov edi, eax
		push ebp
		lea eax, [esp + 0x40]
		push 0x8B4E8C // %s_INTERIOR
		push eax
		call sprintf
		lea eax, [esp + 0x48]
		push eax
		call bStringHash
		push edi // Dest
		push eax // Src
		push ebx
		push esi
		call UsedCarTextureReplace

		push eax
		push NormalMapSuffix
		call bStringHash2

		add esp, 0x28
		mov edi, eax
		push ebp
		lea eax, [esp + 0x40]
		push 0x8B4E7C // %s_INTERIOR_N
		push eax
		call sprintf
		lea eax, [esp + 0x48]
		push eax
		call bStringHash
		push edi // Dest
		push eax // Src
		push ebx
		push esi
		call UsedCarTextureReplace

		add esp, 0x20

		caveexit:
			push 0x75232F
			retn
	}
}

void __declspec(naked) CarRenderInfo_UpdateCarReplacementTextures_TextureReplacementCodeCave()
{
	_asm pushad;

	int* CarRenderInfo;
	int* RideInfo;
	int partPtr, origTexHash, texHash;

	_asm mov dword ptr CarRenderInfo, esi;

	RideInfo = (int*)(*(CarRenderInfo + 0x21)); // RideInfo

	partPtr = *(RideInfo + 18 + 28); // INTERIOR
	if (partPtr)
	{
		texHash = CarPart_GetAppliedAttributeIParam((void*)partPtr, CT_bStringHash("TEXTURE_NAME"), 0);
		InteriorTextureHash = texHash;
		if (texHash)
		{
			sprintf(TextureName, "%s_INTERIOR", GetCarTypeName(RideInfo[0]));
			origTexHash = bStringHash(TextureName); //CARNAME_INTERIOR
			// Texture Replacement Table = esi + 0x23C (8F)
			*(CarRenderInfo + 0xB3) = origTexHash;
			*(CarRenderInfo + 0xB4) = texHash;
			*(CarRenderInfo + 0xB5) = -1;
			// normal map
			InteriorNormalTextureHash = bStringHash2((char*)"_N", texHash);
			*(CarRenderInfo + 0xCE) = bStringHash2((char*)"_N", origTexHash);
			*(CarRenderInfo + 0xCF) = InteriorNormalTextureHash;
			*(CarRenderInfo + 0xD0) = -1;
		}
	}

	partPtr = *(RideInfo + 18 + 69); // LICENSE_PLATE
	if (partPtr)
	{
		texHash = CarPart_GetAppliedAttributeIParam((void*)partPtr, CT_bStringHash("TEXTURE_NAME"), 0);
		if (texHash)
		{
			// Texture Replacement Table = esi + 0x23C (8F)
			*(CarRenderInfo + 0x9E) = 0x4C95C6F8; //LICENSEPLATE
			*(CarRenderInfo + 0x9F) = texHash;
			*(CarRenderInfo + 0xA0) = -1;
		}
	}

	partPtr = *(RideInfo + 18 + 64); // TIRE_TEXTURE
	if (partPtr)
	{
		texHash = CarPart_GetAppliedAttributeIParam((void*)partPtr, CT_bStringHash("TEXTURE_NAME"), 0);
		if (texHash)
		{
			// Texture Replacement Table = esi + 0x23C (8F)
			*(CarRenderInfo + 0xCE) = 0xE4CEA024; // TIRE_STYLE01
			*(CarRenderInfo + 0xCF) = texHash;
			*(CarRenderInfo + 0xD0) = -1;
		}
	}

	_asm popad;
	_asm ret;
}*/

int SlotsToLookForKitWheelModifications[12]
{
	CARSLOTID_DAMAGE_BODY,
	CARSLOTID_BODY,
	CARSLOTID_ATTACHMENT0,
	CARSLOTID_ATTACHMENT1,
	CARSLOTID_ATTACHMENT2,
	CARSLOTID_ATTACHMENT3,
	CARSLOTID_ATTACHMENT4,
	CARSLOTID_ATTACHMENT5,
	CARSLOTID_ATTACHMENT6,
	CARSLOTID_ATTACHMENT7,
	CARSLOTID_ATTACHMENT8,
	CARSLOTID_ATTACHMENT9
};

int __fastcall CarRenderInfo_GetKitNumber(CarRenderInfo* carRenderInfo, void* EDX_Unused)
{
	int KitNumber = 0;

	RideInfo* TheRideInfo = carRenderInfo->pRideInfo;

	if (TheRideInfo)
	{
		CarPart* Part = (CarPart*)RideInfo_GetPart(TheRideInfo, CARSLOTID_BODY); // BODY
		if (Part)
		{
			KitNumber = CarPart_GetAppliedAttributeIParam(Part, CT_bStringHash("KITNUMBER"), 0);
		}
	}

	return KitNumber;
}

bVector4 __fastcall CarRenderInfo_GetTireOffset(CarRenderInfo* carRenderInfo, void* EDX_Unused, int WheelID)
{
	bVector4 TireOffsets;

	if (carRenderInfo->pCarTypeInfo) // CarTypeInfo
	{
		Attrib_Gen_ecar_LayoutStruct* eCarAttributes = carRenderInfo->mAttributes.GetLayout();
		int KitNumber = CarRenderInfo_GetKitNumber(carRenderInfo, 0);
		bool IsRearWheel = WheelID > 1;

		TireOffsets = (WheelID < Attrib_Private_GetLength(&eCarAttributes->_Array_TireOffsets))
			? eCarAttributes->TireOffsets[WheelID]
			: (bVector4)Attrib_DefaultDataArea(16); // Get TireOffset

		int OffsetInMM = IsRearWheel ? *(int*)_TweakKitWheelOffsetRear : *(int*)_TweakKitWheelOffsetFront; // Get KitWheelOffsetFront/Rear
		if (!OffsetInMM)
		{
			if (KitNumber < Attrib_Private_GetLength(IsRearWheel
				? &eCarAttributes->_Array_KitWheelOffsetRear
				: &eCarAttributes->_Array_KitWheelOffsetFront))
				OffsetInMM = IsRearWheel
				? eCarAttributes->KitWheelOffsetRear[KitNumber]
				: eCarAttributes->KitWheelOffsetFront[KitNumber];
			else OffsetInMM = *(BYTE*)Attrib_DefaultDataArea(4);
		}

		float KitWheelOffset = (float)OffsetInMM * 0.001f; // mm -> meters

		RideInfo* TheRideInfo = carRenderInfo->pRideInfo;

		if (TheRideInfo) // Add Up CarPart Attribute offsets
		{
			for (int i = 0; i < 12; i++) // size of SlotsToLookForKitWheelModifications
			{
				CarPart* Part = (CarPart*)RideInfo_GetPart(TheRideInfo, SlotsToLookForKitWheelModifications[i]);
				if (Part)
				{
					KitWheelOffset += CarPart_GetAppliedAttributeFParam(Part, 0,
						IsRearWheel ? CT_bStringHash("REAR_TIRE_OFFSET") : CT_bStringHash("FRONT_TIRE_OFFSET"),
						0.0f);
				}
			}
		}

		if (TireOffsets.y < 0.0f) KitWheelOffset *= -1; // Invert sign if needed
		TireOffsets.y += KitWheelOffset;
	}

	return TireOffsets;
}

float __fastcall CarRenderInfo_GetTireWidth(CarRenderInfo* carRenderInfo, void* EDX_Unused, int WheelID)
{
	float TireSkidWidth = *(float*)_WheelStandardWidth;

	if (carRenderInfo->pCarTypeInfo) // CarTypeInfo
	{
		Attrib_Gen_ecar_LayoutStruct* eCarAttributes = carRenderInfo->mAttributes.GetLayout();
		int KitNumber = CarRenderInfo_GetKitNumber(carRenderInfo, 0);
		bool IsRearWheel = WheelID > 1;

		TireSkidWidth = (WheelID < Attrib_Private_GetLength(&eCarAttributes->_Array_TireSkidWidth))
			? eCarAttributes->TireSkidWidth[WheelID]
			: *(float*)Attrib_DefaultDataArea(8); // Get TireSkidWidth

		RideInfo* TheRideInfo = carRenderInfo->pRideInfo;

		if (TheRideInfo) // Get CarPart Attribute Tire Width
		{
			CarPart* Part = (CarPart*)RideInfo_GetPart(TheRideInfo, CARSLOTID_BODY); // BODY
			if (Part)
			{
				TireSkidWidth = CarPart_GetAppliedAttributeFParam(Part, 0,
					IsRearWheel ? CT_bStringHash("REAR_TIRE_WIDTH") : CT_bStringHash("FRONT_TIRE_WIDTH"),
					TireSkidWidth);
			}
		}

		bVector2 TireSkidWidthScaleVector = (KitNumber < Attrib_Private_GetLength(&eCarAttributes->_Array_TireSkidWidthKitScale))
			? eCarAttributes->TireSkidWidthKitScale[KitNumber]
			: eCarAttributes->TireSkidWidthKitScale[0];
		float TireSkidWidthKitScale = IsRearWheel ? TireSkidWidthScaleVector.y : TireSkidWidthScaleVector.x; // Get TireSkidWidthScale

		TireSkidWidth *= TireSkidWidthKitScale; // Write wheel width
	}

	return TireSkidWidth;
}

float __fastcall CarRenderInfo_GetTireRadius(CarRenderInfo* carRenderInfo, void* EDX_Unused, int WheelID)
{
	float TireRadius = *(float*)_WheelStandardRadius;

	if (carRenderInfo->pCarTypeInfo) // CarTypeInfo
	{
		Attrib_Gen_ecar_LayoutStruct* eCarAttributes = carRenderInfo->mAttributes.GetLayout();
		int KitNumber = CarRenderInfo_GetKitNumber(carRenderInfo, 0);
		bool IsRearWheel = WheelID > 1;

		bVector4 TireOffsets = (WheelID < Attrib_Private_GetLength(&eCarAttributes->_Array_TireOffsets))
			? eCarAttributes->TireOffsets[WheelID]
			: (bVector4)Attrib_DefaultDataArea(16); // Get TireOffset

		TireRadius = TireOffsets.w;

		RideInfo* TheRideInfo = carRenderInfo->pRideInfo;

		if (TheRideInfo) // Get CarPart Attribute Tire Width
		{
			CarPart* Part = (CarPart*)RideInfo_GetPart(TheRideInfo, CARSLOTID_BODY); // BODY
			if (Part)
			{
				TireRadius = CarPart_GetAppliedAttributeFParam(Part, 0,
					IsRearWheel ? CT_bStringHash("REAR_TIRE_RADIUS") : CT_bStringHash("FRONT_TIRE_RADIUS"),
					TireRadius);
			}
		}
	}

	return TireRadius;
}

float __fastcall CarRenderInfo_GetTireRadiusScale(CarRenderInfo* carRenderInfo, void* EDX_Unused, int WheelID)
{
	float TireRadius = *(float*)_WheelStandardRadius;
	float TireRadiusFromAttr = *(float*)_WheelStandardRadius;
	float TireRadiusScale = 1.0f;

	if (carRenderInfo->pCarTypeInfo) // CarTypeInfo
	{
		Attrib_Gen_ecar_LayoutStruct* eCarAttributes = carRenderInfo->mAttributes.GetLayout();
		int KitNumber = CarRenderInfo_GetKitNumber(carRenderInfo, 0);
		bool IsRearWheel = WheelID > 1;

		bVector4 TireOffsets = (WheelID < Attrib_Private_GetLength(&eCarAttributes->_Array_TireOffsets))
			? eCarAttributes->TireOffsets[WheelID]
			: (bVector4)Attrib_DefaultDataArea(16); // Get TireOffset

		TireRadius = TireOffsets.w;

		RideInfo* TheRideInfo = carRenderInfo->pRideInfo;

		if (TheRideInfo) // Get CarPart Attribute Tire Width
		{
			CarPart* Part = (CarPart*)RideInfo_GetPart(TheRideInfo, CARSLOTID_BODY); // BODY
			if (Part)
			{
				TireRadiusFromAttr = CarPart_GetAppliedAttributeFParam(Part, 0,
					IsRearWheel ? CT_bStringHash("REAR_TIRE_RADIUS") : CT_bStringHash("FRONT_TIRE_RADIUS"),
					TireRadius);
			}
		}

		TireRadiusScale = TireRadiusFromAttr / TireRadius;
	}

	return TireRadiusScale;
}

void __fastcall CarRenderInfo_UpdateWheelYRenderOffset(CarRenderInfo* carRenderInfo, void* EDX_Unused)
{
	// ROADMAP
	// Get wheel offset from vlt. If KITNUMBER > 5, use value from KIT0. + Add up the values from attributes
	// Get wheel width from vlt (TireSkidWidth) or use the one from KIT instead.

	float* WheelYRenderOffset = carRenderInfo->WheelYRenderOffset;
	float* WheelWidth = carRenderInfo->WheelWidths;
	float* WheelRadius = carRenderInfo->WheelRadius;
	float* WheelWidthScale = carRenderInfo->WheelWidthScales;
	float* WheelRadiusScale = carRenderInfo->WheelRadiusScales;
	float* WheelBrakeMarkerY = carRenderInfo->WheelBrakeMarkerY;

	if (carRenderInfo->pCarTypeInfo)
	{
		for (int WheelID = 0; WheelID < 4; WheelID++)
		{
			bool IsRearWheel = WheelID > 1;

			bVector4 TireOffsets = CarRenderInfo_GetTireOffset(carRenderInfo, 0, WheelID); // Get tire offsets
			WheelYRenderOffset[WheelID] = -TireOffsets.y; // Write wheel offset

			float TireSkidWidth = CarRenderInfo_GetTireWidth(carRenderInfo, 0, WheelID); // Get tire width
			float TireRadius = CarRenderInfo_GetTireRadius(carRenderInfo, 0, WheelID); // Get tire radius

			//WheelRadius[IsRearWheel] = TireRadius; // Write wheel radius

			// Write width and radius scales
			WheelWidthScale[WheelID] = (WheelWidth[IsRearWheel] <= 0.0f || TireSkidWidth <= 0.0f)
				? 1.0f
				: TireSkidWidth / WheelWidth[IsRearWheel];
			WheelRadiusScale[WheelID] = (WheelRadius[IsRearWheel] <= 0.0f || TireRadius <= 0.0f)
				? 1.0f
				: TireRadius / WheelRadius[IsRearWheel];
		}
	}
	else
	{
		WheelYRenderOffset[0] = 0;
		WheelYRenderOffset[1] = 0;
		WheelYRenderOffset[2] = 0;
		WheelYRenderOffset[3] = 0;
	}
	
	// Fix and apply brake position markers
	int TireLOD = carRenderInfo->mMinLodLevel;
	eModel* FrontWheeleModel = (eModel*)(carRenderInfo->mCarPartModels[CARSLOTID_FRONT_WHEEL][0][TireLOD].mModel & 0xFFFFFFFC); // eModel
	eModel* RearWheeleModel = (eModel*)(carRenderInfo->mCarPartModels[CARSLOTID_REAR_WHEEL][0][TireLOD].mModel & 0xFFFFFFFC); // eModel
	ePositionMarker* FrontBrakePositionMarker = 0, * RearBrakePositionMarker = 0;

	if (FrontWheeleModel) FrontBrakePositionMarker = eModel_GetPositionMarker(FrontWheeleModel, CT_bStringHash("FRONT_BRAKE"));
	if (RearWheeleModel) RearBrakePositionMarker = eModel_GetPositionMarker(RearWheeleModel, CT_bStringHash("REAR_BRAKE"));

	if (FrontBrakePositionMarker) WheelBrakeMarkerY[0] = FrontBrakePositionMarker->Matrix.v3.y; // Y Position
	else WheelBrakeMarkerY[0] = 0;

	if (RearBrakePositionMarker) WheelBrakeMarkerY[1] = RearBrakePositionMarker->Matrix.v3.y; // Y Position
	else // If there is no REAR_BRAKE markers attached to the rear rim, use FRONT_BRAKE marker instead
	{
		if (RearWheeleModel)
		{
			RearBrakePositionMarker = eModel_GetPositionMarker(RearWheeleModel, CT_bStringHash("FRONT_BRAKE"));
			if (RearBrakePositionMarker) WheelBrakeMarkerY[1] = RearBrakePositionMarker->Matrix.v3.y;
			else WheelBrakeMarkerY[1] = 0;
		}
		else WheelBrakeMarkerY[1] = 0;
	}
}

Color __fastcall CarRenderInfo_GetColor(CarRenderInfo* carRenderInfo, void* EDX_Unused, int CarSlotID, int ColorID, Color original, int AlphaType)
{
	Color color = 0;

	RideInfo* TheRideInfo = carRenderInfo->pRideInfo;

	if (TheRideInfo)
	{
		CarPart* Part = (CarPart*)RideInfo_GetPart(TheRideInfo, CarSlotID); // BODY
		if (Part)
		{
			color.r = CarPart_GetAppliedAttributeIParam(Part, ColorHashes[ColorID][0], original.r) % 256;
			color.g = CarPart_GetAppliedAttributeIParam(Part, ColorHashes[ColorID][1], original.g) % 256;
			color.b = CarPart_GetAppliedAttributeIParam(Part, ColorHashes[ColorID][2], original.b) % 256;
			if (AlphaType) color.a = CarPart_GetAppliedAttributeIParam(Part, ColorHashes[ColorID][3], original.a) % (64 * AlphaType % 5);
		}
	}

	return color;
}

// Neon Stuff

#include "CarRenderInfoExtra.h"

// CarRenderInfo::DrawAmbientShadow constants. The game's own operands point at these, so the shadow pass stays vanilla
// and only the neon pass (CarRenderInfo_DrawAmbientShadow_Hook) changes them for its own call.
float FrontShadowSize = 1.05f; // AABBMax.x
float RearShadowSize = 1.05f; // AABBMin.x
float LeftShadowSize = 1.05f; // AABBMax.y
float RightShadowSize = 1.05f; // AABBMin.y
float ShadowSunMultiplier = 0.5f;
float ShadowGroundLift = 0.02f;

// Neon on the road: underglow values
float NeonRoadSizeGame = 1.05f; // ShadowWidthGame, ShadowLengthGame
float NeonRoadWidthFE = 1.14f; // ShadowWidthFE
float NeonRoadLengthFE = 1.2f; // ShadowLengthFE
float NeonRoadGrowWithHeight = 0.75f; // ShadowGrowWithHeight
float NeonRoadFadeStart = 0.0f; // ShadowFadeStart
float NeonRoadFadeEnd = 3.0f; // ShadowFadeEnd
float NeonRoadGroundLift = 0.04f; // ShadowGridLift

bool NeonRoadPass = false;
DWORD NeonRoadColour = 0;

DWORD GetNeonTextureHash(RideInfo* rideInfo)
{
	CarPart* NeonPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_BRAKELIGHT);
	if (NeonPart)
	{
		if (!CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("STOCK"), 0)) // If not stock
			return CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("TEXTURE_NAME"), CT_bStringHash("CARSHADOW_NEON")); // Custom texture or CARSHADOW_NEON
	}

	return 0;
}

DWORD GetShadowCutTextureHash(RideInfo* rideInfo)
{
	DWORD DefaultShadowCutTextureHash = CT_bStringHash("CARSHADOW_NEON_CUT");
	
	DWORD NeonTextureHash = GetNeonTextureHash(rideInfo);
	if (NeonTextureHash)
	{
		DWORD ShadowCutTextureHash = bStringHash2((char*)"_CUT", NeonTextureHash);
		if (GetTextureInfo(ShadowCutTextureHash, 0, 0)) return ShadowCutTextureHash;
		else if (GetTextureInfo(DefaultShadowCutTextureHash, 0, 0)) return DefaultShadowCutTextureHash;
	}

	return 0;
}

// The neon part's colour with its pulse (RED, GREEN, BLUE, ALPHA towards RED2, GREEN2, BLUE2, ALPHA2) applied:
// R | G << 8 | B << 16 | A << 24. 0 without a custom neon part. advance_pulse moves the pulse on by this frame's time.
DWORD CarRenderInfo_GetNeonColour(CarRenderInfo* carRenderInfo, bool advance_pulse)
{
	CarPart* NeonPart = (CarPart*)RideInfo_GetPart(carRenderInfo->pRideInfo, CARSLOTID_BRAKELIGHT);
	if (!NeonPart || CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("STOCK"), 0)) return 0;

	int r = CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("RED"), 0) % 256;
	int g = CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("GREEN"), 0) % 256;
	int b = CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("BLUE"), 0) % 256;
	int a = CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("ALPHA"), 0) % 256;
	int rDif = CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("RED2"), r) % 256 - r;
	int gDif = CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("GREEN2"), g) % 256 - g;
	int bDif = CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("BLUE2"), b) % 256 - b;
	int aDif = CarPart_GetAppliedAttributeIParam(NeonPart, CT_bStringHash("ALPHA2"), a) % 256 - a;

	float br = 1.0f;
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(carRenderInfo);
	if (extra && (rDif || gDif || bDif || aDif)) // Do pulse
	{
		if (advance_pulse && !IsPaused())
		{
			extra->NeonBrightness += extra->NeonDirection * 1.7f * (*(float*)_RealTimeElapsedFrame);

			if (extra->NeonBrightness > NeonBrightnessMax)
			{
				extra->NeonBrightness = NeonBrightnessMax;
				extra->NeonDirection = -1.0f;
			}

			if (extra->NeonBrightness < NeonBrightnessMin)
			{
				extra->NeonBrightness = NeonBrightnessMin;
				extra->NeonDirection = 1.0f;
			}

			NeonBrightnessBackup = extra->NeonBrightness;
			NeonDirectionBackup = extra->NeonDirection;
		}

		br = extra->NeonBrightness;
	}

	return (r + (int)(rDif * br))
		+ ((g + (int)(gDif * br)) << 8)
		+ ((b + (int)(bDif * br)) << 16)
		+ ((a + (int)(aDif * br)) << 24);
}

// 0x744491: the shadow colour, or the neon colour during the neon pass
void __declspec(naked) CarRenderInfo_DrawAmbientShadow_ShadowColorCodeCave()
{
	_asm
	{
		mov ecx, dword ptr ds: [ebx]CarRenderInfo.ShadowTexture
		shl eax, 0x18
		or eax, 0x808080
		cmp NeonRoadPass, 0
		je ShadowColour
		mov eax, NeonRoadColour

	ShadowColour:
		test ecx, ecx
		push 0x7444A1
		retn
	}
}

#define _car_elevation 0x9B099C // set by CarRenderInfo::DrawAmbientShadow in game: the car's height above the road

static injector::hook_back<double(__fastcall*)(CarRenderInfo*, void*, int, float*, float, float*, float*, float*)> hb_CarRenderInfo_DrawAmbientShadow;

// The game's shadow, then the neon on the road: the same function again with the neon texture, colour and underglow values
double __fastcall CarRenderInfo_DrawAmbientShadow_Hook(CarRenderInfo* carRenderInfo, void* EDX_Unused, int eView, float* bV3, float flt, float* bM41, float* bM42, float* bM43)
{
	double ret = hb_CarRenderInfo_DrawAmbientShadow.fun(carRenderInfo, EDX_Unused, eView, bV3, flt, bM41, bM42, bM43);

	DWORD NeonTextureHash = GetNeonTextureHash(carRenderInfo->pRideInfo);
	if (!NeonTextureHash) return ret;
	TextureInfo* NeonTextureInfo = (TextureInfo*)GetTextureInfo(NeonTextureHash, 0, 0);
	if (!NeonTextureInfo) return ret;

	// Fades out with the height above the road (the shadow pass above has just measured it) and as the car tilts
	bool InFE = *(int*)_TheGameFlowManager == 3;
	float Height = InFE ? 0.0f : *(float*)_car_elevation;
	float Fade = (Height - NeonRoadFadeStart) / (NeonRoadFadeEnd - NeonRoadFadeStart);
	if (Fade < 0.0f) Fade = 0.0f;
	if (Fade > 1.0f) Fade = 1.0f;
	float Up = ((bMatrix4*)bM41)->v2.z;
	if (Up < 0.0f) Up = 0.0f;
	if (Up > 1.0f) Up = 1.0f;
	Up *= 1.0f - Fade;

	DWORD Colour = CarRenderInfo_GetNeonColour(carRenderInfo, true);
	int Alpha = (int)((Colour >> 24) * Up) * 4;
	if (Alpha > 255) Alpha = 255;
	if (Alpha <= 0) return ret;

	float Grow = NeonRoadGrowWithHeight * Fade + 1.0f;
	float Width = (InFE ? NeonRoadWidthFE : NeonRoadSizeGame) * Grow;
	float Length = (InFE ? NeonRoadLengthFE : NeonRoadSizeGame) * Grow;

	LeftShadowSize = RightShadowSize = Width;
	FrontShadowSize = RearShadowSize = Length;
	ShadowSunMultiplier = 0.0f;
	ShadowGroundLift = NeonRoadGroundLift;
	NeonRoadColour = (Colour & 0xFFFFFF) | (Alpha << 24);
	NeonRoadPass = true;

	TextureInfo* ShadowTextureInfo = carRenderInfo->ShadowTexture;
	carRenderInfo->ShadowTexture = NeonTextureInfo;
	hb_CarRenderInfo_DrawAmbientShadow.fun(carRenderInfo, EDX_Unused, eView, bV3, flt, bM41, bM42, bM43);
	carRenderInfo->ShadowTexture = ShadowTextureInfo;

	// Back to vanilla
	NeonRoadPass = false;
	LeftShadowSize = RightShadowSize = FrontShadowSize = RearShadowSize = 1.05f;
	ShadowSunMultiplier = 0.5f;
	ShadowGroundLift = 0.02f;

	return ret;
}

DWORD __stdcall GetShadowStyle(CarRenderInfo* carRenderInfo)
{
	DWORD cutHash = GetShadowCutTextureHash(carRenderInfo->pRideInfo);
	return cutHash ? cutHash : CT_bStringHash("CARSHADOW");
}

DWORD _ShadowStyleBackup;

// 0x75FC83
void __declspec(naked) CarRenderInfo_ctor_CarShadowCodeCave()
{
	__asm
	{
		pushad
		push esi
		call GetShadowStyle
		mov _ShadowStyleBackup, eax
		popad

		mov eax, _ShadowStyleBackup
		push 0x75FC88
		retn
	}
}

// Light Flare Color Stuff

//static injector::hook_back<void(*)(DWORD*, DWORD*, float*, float, int, int, float, DWORD, float)> hb_eRenderLightFlare;
static injector::hook_back<void(*)(eView*, eLightFlare*, bMatrix4*, float, int, int, float, Color, float)> hb_eRenderLightFlare;
CarRenderInfo* _CarRenderInfo_Backup = 0;

// Hook to apply custom flare colors
void eRenderLightFlare_Hook(eView* view, eLightFlare* light_flare, bMatrix4* local_world, float intensity_scale, int a5, int a6, float a7, Color ColourOverRide, float sizescale)
{
	CarRenderInfo* carRenderInfo = _CarRenderInfo_Backup;

	if (light_flare)
	{
		switch (light_flare->NameHash) // eLightFlare->NameHash
		{
		case 0xD09091C6: // RIGHT_HEADLIGHT
			if (carRenderInfo)
			{
				RideInfo* rideInfo = carRenderInfo->pRideInfo;
				if (rideInfo)
				{
					CarPart* RHeadlightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_RIGHT_HEADLIGHT);
					if (RHeadlightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(RHeadlightPart, CT_bStringHash("RED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(RHeadlightPart, CT_bStringHash("GREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(RHeadlightPart, CT_bStringHash("BLUE"), 0) % 256;

						// If no color attribute is present, use the values from LEFT_HEADLIGHT instead
						if (r == 0 && g == 0 && b == 0)
						{
							CarPart* HeadlightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_HEADLIGHT);
							if (HeadlightPart)
							{
								r = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("RED"), 0) % 256;
								g = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("GREEN"), 0) % 256;
								b = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("BLUE"), 0) % 256;
							}
						}

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case 0x7A5BCF69: // CENTRE_HEADLIGHT
			if (carRenderInfo)
			{
				RideInfo* rideInfo = carRenderInfo->pRideInfo;
				if (rideInfo)
				{
					CarPart* HeadlightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_HEADLIGHT);
					if (HeadlightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("DISPRED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("DISPGREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("DISPBLUE"), 0) % 256;

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case 0x9DB90133: // LEFT_HEADLIGHT
			if (carRenderInfo)
			{
				RideInfo* rideInfo = carRenderInfo->pRideInfo;
				if (rideInfo)
				{
					CarPart* HeadlightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_HEADLIGHT);
					if (HeadlightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("RED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("GREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("BLUE"), 0) % 256;

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case 0xBF700A79: // RIGHT_BRAKELIGHT
			if (carRenderInfo)
			{
				RideInfo* rideInfo = carRenderInfo->pRideInfo;
				if (rideInfo)
				{
					CarPart* RBrakelightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_RIGHT_BRAKELIGHT);
					if (RBrakelightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(RBrakelightPart, CT_bStringHash("RED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(RBrakelightPart, CT_bStringHash("GREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(RBrakelightPart, CT_bStringHash("BLUE"), 0) % 256;

						// If no color attribute is present, use the values from LEFT_BRAKELIGHT instead
						if (r == 0 && g == 0 && b == 0)
						{
							CarPart* BrakelightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_BRAKELIGHT);
							if (BrakelightPart)
							{
								r = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("RED"), 0) % 256;
								g = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("GREEN"), 0) % 256;
								b = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("BLUE"), 0) % 256;
							}
						}

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case 0xA2A2FC7C: // CENTRE_BRAKELIGHT
			if (carRenderInfo)
			{
				RideInfo* rideInfo = carRenderInfo->pRideInfo;
				if (rideInfo)
				{
					CarPart* BrakelightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_BRAKELIGHT);
					if (BrakelightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("DISPRED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("DISPGREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("DISPBLUE"), 0) % 256;

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case 0x31A66786: // LEFT_BRAKELIGHT
			if (carRenderInfo)
			{
				RideInfo* rideInfo = carRenderInfo->pRideInfo;
				if (rideInfo)
				{
					CarPart* BrakelightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_BRAKELIGHT);
					if (BrakelightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("RED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("GREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("BLUE"), 0) % 256;

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case 0x7ADF7EF8: // RIGHT_REVERSE
			if (carRenderInfo)
			{
				RideInfo* rideInfo = carRenderInfo->pRideInfo;
				if (rideInfo)
				{
					CarPart* RBrakelightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_RIGHT_BRAKELIGHT);
					if (RBrakelightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(RBrakelightPart, CT_bStringHash("RED2"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(RBrakelightPart, CT_bStringHash("GREEN2"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(RBrakelightPart, CT_bStringHash("BLUE2"), 0) % 256;

						// If no color attribute is present, use the values from LEFT_BRAKELIGHT instead
						if (r == 0 && g == 0 && b == 0)
						{
							CarPart* BrakelightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_BRAKELIGHT);
							if (BrakelightPart)
							{
								r = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("RED2"), 0) % 256;
								g = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("GREEN2"), 0) % 256;
								b = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("BLUE2"), 0) % 256;
							}
						}

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case 0x7A5B2F25: // LEFT_REVERSE
			if (carRenderInfo)
			{
				RideInfo* rideInfo = carRenderInfo->pRideInfo;
				if (rideInfo)
				{
					CarPart* BrakelightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_BRAKELIGHT);
					if (BrakelightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("RED2"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("GREEN2"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(BrakelightPart, CT_bStringHash("BLUE2"), 0) % 256;

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;
		}
	}

	// Call the original function
	hb_eRenderLightFlare.fun(view, light_flare, local_world, intensity_scale, a5, a6, a7, ColourOverRide, sizescale);
}

DWORD hcLC = 0x40CCCCCC;
DWORD hcLF = 0x40CCCCCC;
DWORD hcRC = 0x40CCCCCC;
DWORD hcRF = 0x40CCCCCC;

// 0x738241
void __declspec(naked) CarRenderInfo_RenderTextureHeadlights_HeadlightsColorCodeCave()
{
	_asm
	{
		mov ecx, [hcRC] // right close
		mov dword ptr ds : [esp + 0x9C] , ecx
		fstp dword ptr ds : [esp + 0x20]
		mov ecx, [hcRF] // right far
		mov dword ptr ds : [esp + 0xA0] , ecx
		fld dword ptr ds : [0x9034FC]
		mov ecx, [hcLF] // left far
		mov dword ptr ds : [esp + 0xA4] , ecx
		fadd dword ptr ds : [0x9034E4]
		mov ecx, [hcLC] // left close
		mov dword ptr ds : [esp + 0xA8] , ecx

		push 0x73826D
		retn
	}
}

void __fastcall CarRenderInfo_RenderTextureHeadlights_Hook(CarRenderInfo* carRenderInfo, void* EDX_Unused, eView* view, float* l_w, unsigned int Accurate)
{
	if (carRenderInfo)
	{
		RideInfo* rideInfo = carRenderInfo->pRideInfo;
		if (rideInfo)
		{
			
			CarPart* RHeadlightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_RIGHT_HEADLIGHT);
			if (RHeadlightPart)
			{
				int r = CarPart_GetAppliedAttributeIParam(RHeadlightPart, CT_bStringHash("RED"), 0) % 256;
				int g = CarPart_GetAppliedAttributeIParam(RHeadlightPart, CT_bStringHash("GREEN"), 0) % 256;
				int b = CarPart_GetAppliedAttributeIParam(RHeadlightPart, CT_bStringHash("BLUE"), 0) % 256;

				// If no color attribute is present, use the values from LEFT_HEADLIGHT instead
				if (r == 0 && g == 0 && b == 0)
				{
					CarPart* HeadlightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_HEADLIGHT);
					if (HeadlightPart)
					{
						r = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("RED"), 0) % 256;
						g = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("GREEN"), 0) % 256;
						b = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("BLUE"), 0) % 256;
					}
				}

				if (r == 0 && g == 0 && b == 0) hcRC = 0x40CCCCCC;
				else hcRC = r + (g << 8) + (b << 16) + (0x40 << 24);
			}
			else hcRC = 0x40CCCCCC;

			CarPart* HeadlightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_HEADLIGHT);
			if (HeadlightPart)
			{
				int r = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("RED"), 0) % 256;
				int g = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("GREEN"), 0) % 256;
				int b = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("BLUE"), 0) % 256;

				if (r == 0 && g == 0 && b == 0) hcLC = 0x40CCCCCC;
				else hcLC = r + (g << 8) + (b << 16) + (0x40 << 24);
				
			}
			else hcLC = 0x40CCCCCC;

			hcRF = hcRC;
			hcLF = hcLC;
		}
	}

	CarRenderInfo_RenderTextureHeadlights(carRenderInfo, view, l_w, Accurate);

	hcLC = 0x40CCCCCC;
	hcLF = 0x40CCCCCC;
	hcRF = 0x40CCCCCC;
	hcRC = 0x40CCCCCC;
}

// 0x743235
void __declspec(naked) CarRenderInfo_RenderFlaresOnCar_RenderLightFlareCodeCave()
{
	_asm
	{
		mov edi, dword ptr ds: [esp + 0x60] // CarRenderInfo
		mov _CarRenderInfo_Backup, edi 
		call eRenderLightFlare_Hook

		push 0x74323A
		retn
	}
}

float signalflicker(float time, float rate)
{
	return (fmod(time, rate) > (rate / 2.0f)) ? 1.0f : 0.0f;
}

int signalsequence(float time, float rate, int num)
{
	return floor(fmod(time, rate) / (rate / (num + 1)));
}

void __fastcall CarRenderInfo_CreateCarLightFlares(CarRenderInfo* carRenderInfo, void* EDX_Unused)
{
	eModel* Solid; // eModel (0x501680 "eSolid::GetPositionMarker" actually reads eModel::Solid)
	ePositionMarker* Marker;
	eLightFlare* Flare;
	int FlareType = 0;
	Color FlareTint = 0;

	if (carRenderInfo->pCarTypeInfo) // CarTypeInfo
	{
		for (int CarSlotID = CARSLOTID_MODEL_LAST; CarSlotID >= 0; CarSlotID--)
		{
			Marker = 0;
			Solid = (eModel*)(carRenderInfo->mCarPartModels[CarSlotID][0][carRenderInfo->mMinLodLevel].mModel & 0xFFFFFFFC);

			if (Solid)
			{
				Marker = eSolid_GetPositionMarker(Solid, Marker);

				do
				{
					if (!Marker) break; // No (more) markers

					switch (Marker->NameHash)
					{
					case 0x7A5BCF69: // CENTRE_HEADLIGHT
						FlareType = 0; // ELF_CAR_HEADLIGHT
						FlareTint = CarRenderInfo_GetColor(carRenderInfo, 0, CARSLOTID_LEFT_HEADLIGHT, 2, 0, 0);
						if (!FlareTint) goto _LeftHeadlight;
						break;
					case 0xD09091C6: // RIGHT_HEADLIGHT
						FlareType = 0; // ELF_CAR_HEADLIGHT
						FlareTint = CarRenderInfo_GetColor(carRenderInfo, 0, CARSLOTID_RIGHT_HEADLIGHT, 0, 0, 0);
						if (!FlareTint) goto _LeftHeadlight;
						break;
					case 0x9DB90133: // LEFT_HEADLIGHT
						FlareType = 0; // ELF_CAR_HEADLIGHT
					_LeftHeadlight:
						FlareTint = CarRenderInfo_GetColor(carRenderInfo, 0, CARSLOTID_LEFT_HEADLIGHT, 0, 0, 0);
						break;


					case 0xA2A2FC7C: // CENTRE_BRAKELIGHT
						FlareType = 1; // ELF_CAR_BRAKELIGHT
						FlareTint = CarRenderInfo_GetColor(carRenderInfo, 0, CARSLOTID_LEFT_BRAKELIGHT, 2, 0, 0);
						if (!FlareTint) goto _LeftBrakelight;
						break;
					case 0xBF700A79: // RIGHT_BRAKELIGHT
						FlareType = 1; // ELF_CAR_BRAKELIGHT
						FlareTint = CarRenderInfo_GetColor(carRenderInfo, 0, CARSLOTID_RIGHT_BRAKELIGHT, 0, 0, 0);
						if (!FlareTint) goto _LeftBrakelight;
						break;
					case 0x31A66786: // LEFT_BRAKELIGHT
						FlareType = 1; // ELF_CAR_BRAKELIGHT
					_LeftBrakelight:
						FlareTint = CarRenderInfo_GetColor(carRenderInfo, 0, CARSLOTID_LEFT_BRAKELIGHT, 0, 0, 0);
						break;


					case 0x7ADF7EF8: // RIGHT_REVERSE
						FlareType = 3; // ELF_CAR_REVERSELIGHT
						FlareTint = CarRenderInfo_GetColor(carRenderInfo, 0, CARSLOTID_RIGHT_BRAKELIGHT, 1, 0, 0);
						if (!FlareTint) goto _LeftReverse;
						break;
					case 0x7A5B2F25: // LEFT_REVERSE
						FlareType = 3; // ELF_CAR_REVERSELIGHT
					_LeftReverse:
						FlareTint = CarRenderInfo_GetColor(carRenderInfo, 0, CARSLOTID_LEFT_BRAKELIGHT, 1, 0, 0);
						break;


					case 0x1E4150B4: // COPLIGHTRED
						FlareType = 5; // ELF_CAR_COPLIGHTRED
						break;

					case 0xE662C161: // COPLIGHTBLUE
						FlareType = 6; // ELF_CAR_COPLIGHTBLUE
						break;

					case 0xB4348DBA: // COPLIGHTWHITE
						FlareType = 7; // ELF_CAR_COPLIGHTWHITE
						break;

					case 0x41489594: // COPLIGHTBRIGHTRED
						FlareType = 10; // ELF_CAR_COPLIGHTBRIGHTRED
						break;

					case 0x6A52A241: // COPLIGHTBRIGHTBLUE
						FlareType = 11; // ELF_CAR_COPLIGHTBRIGHTBLUE
						break;

					case 0x28CD78F5: // COPLIGHTORANGE
						FlareType = 12; // ELF_CAR_COPLIGHTORANGE
						break;


					case 0x2E68A46F: // FRONT_LEFT_SIGNAL
					case 0x513456E2: // FRONT_RIGHT_SIGNAL
					case 0x6045CE90: // REAR_LEFT_SIGNAL
					case 0xBEB6C523: // REAR_RIGHT_SIGNAL
						FlareType = 17; // ELF_BLINKING_AMBER
						break;

					default:
						goto _NextMarker;
					}

					Flare = (eLightFlare*)FastMem_Alloc((DWORD*)_gFastMem, sizeof(eLightFlare), 0);
					if (!Flare) break;

					Flare->NameHash = Marker->NameHash;
					Flare->Type = FlareType;
					Flare->ColourTint = FlareTint;

					switch (FlareType)
					{
					case 5: // ELF_CAR_COPLIGHTRED
					case 6: // ELF_CAR_COPLIGHTBLUE
					case 7: // ELF_CAR_COPLIGHTWHITE
					case 10: // ELF_CAR_COPLIGHTBRIGHTRED
					case 11: // ELF_CAR_COPLIGHTBRIGHTBLUE
					case 12: // ELF_CAR_COPLIGHTORANGE
						Flare->Flags = 2; // n-Directional
						break;
					default:
						Flare->Flags = 4; // Uni-Directional
						break;
					}
					Flare->PositionX = Marker->Matrix.v3.x;
					Flare->PositionY = Marker->Matrix.v3.y;
					Flare->PositionZ = Marker->Matrix.v3.z;
					Flare->ReflectPosZ = 0;
					Flare->DirectionX = Marker->Matrix.v2.x;
					Flare->DirectionY = Marker->Matrix.v2.y;
					Flare->DirectionZ = Marker->Matrix.v2.z;

					//Add to list
					carRenderInfo->LightFlareList.AddTail(Flare);
					
				_NextMarker:
					Marker = eSolid_GetPositionMarker(Solid, Marker); // get next marker
				}
				while (Marker);
			}
		}
	}
}

void __fastcall CarRenderInfo_RenderFlaresOnCar(CarRenderInfo* carRenderInfo, void* EDX_Unused, eView* view, bVector3* position, bMatrix4* body_matrix, int force_light_state, int reflection, int renderFlareFlags)
{
	float time = carRenderInfo->CarTimebaseStart + Sim_GetTime(); // this->CarTimebaseStart
	bMatrix4* LocalWorld = eFrameMallocMatrix(1);

	if (LocalWorld)
	{
		bCopy(LocalWorld, body_matrix);
		LocalWorld->v3.x = position->x;
		LocalWorld->v3.y = position->y;
		LocalWorld->v3.z = position->z;
		LocalWorld->v3.w = 1.0f;

		if (reflection) CarRenderInfo_RenderTextureHeadlights_Hook(carRenderInfo, 0, view, (float*)LocalWorld, 0);

		RideInfo* rideInfo = carRenderInfo->pRideInfo; // this->pRideInfo
		if (!rideInfo) return;
		if (IsCop(rideInfo->Type) && ((carRenderInfo->mOnLights | ForceLightFlaresOn) & 0x1000) != 0)// UsageType = Cop && mOnLights = Cop Lights
			++view->NumCopsCherry;

		// Check for US parking lights
		bool USParkingLights = 0;
		CarPart* HeadlightPart = (CarPart*)RideInfo_GetPart(rideInfo, CARSLOTID_LEFT_HEADLIGHT);
		if (HeadlightPart) USParkingLights = CarPart_GetAppliedAttributeIParam(HeadlightPart, CT_bStringHash("US_PARKING_LIGHTS"), 0) != 0;

		int PixelSize = eView_GetPixelSize(view, position, carRenderInfo->mRadius); // this->mRadius

		if (eGetCurrentViewMode() == 3) PixelSize = (int)(PixelSize * *(float*)flt_8B2EE8);

		if (PixelSize >= (unsigned int)view->PixelMinSize && eView_GetVisibleState(view, &carRenderInfo->AABBMin, &carRenderInfo->AABBMax, LocalWorld)) // this->AABBMin, this->AABBMax
		{
			// define default intensity values
			float IntsLeftHeadlight = 0.0f;
			float IntsRightHeadlight = 0.0f;
			float IntsCentreHeadlight = 0.0f;

			if (*(DWORD*)_UTL_Collections_Singleton_INIS_mInstance)
			{
				IntsLeftHeadlight = 0.0f;
				IntsRightHeadlight = 0.0f;
				IntsCentreHeadlight = 0.0f;
			}

			float IntsLeftBrakelight = 0.5f;
			float IntsRightBrakelight = 0.5f;
			float IntsCentreBrakelight = 0.0f;
			float IntsLeftReverse = 0.0f;
			float IntsRightReverse = 0.0f;
			float IntsCopRed = 0.0f;
			float IntsCopBlue = 0.0f;
			float IntsCopWhite = 0.0f;
			float IntsFrontLeftSignal = 0.0f;
			float IntsFrontRightSignal = 0.0f;
			float IntsRearLeftSignal = 0.0f;
			float IntsRearRightSignal = 0.0f;

			bool FlickerHeadlights = 0;

			if (*(bool*)_ForceHeadlightsOn) force_light_state |= 1;
			if (*(bool*)_ForceBrakelightsOn) force_light_state |= 2;
			if (*(bool*)_ForceReverselightsOn) force_light_state |= 4;

			if (force_light_state & 1) // FORCE_HEADLIGHTS_ON
			{
				IntsLeftHeadlight = 1.0f;
				IntsRightHeadlight = 1.0f;
				IntsCentreHeadlight = 1.0f;
			}
			else if (force_light_state & 8) // FORCE_HEADLIGHTS_OFF
			{
				IntsLeftHeadlight = 0.0f;
				IntsRightHeadlight = 0.0f;
				IntsCentreHeadlight = 0.0f;
			}

			if (force_light_state & 2) // FORCE_BRAKELIGHTS_ON
			{
				IntsLeftBrakelight = 1.5f;
				IntsRightBrakelight = 1.5f;
				IntsCentreBrakelight = 1.0f;
			}
			else if (force_light_state & 16) // FORCE_BRAKELIGHTS_OFF
			{
				IntsLeftBrakelight = 0.5f;
				IntsRightBrakelight = 0.5f;
				IntsCentreBrakelight = 0.0f;
			}

			if (force_light_state & 4) // FORCE_REVERSELIGHTS_ON
			{
				IntsLeftReverse = 1.0f;
				IntsRightReverse = 1.0f;
			}
			else if (force_light_state & 32) // FORCE_REVERSELIGHTS_OFF
			{
				IntsLeftReverse = 0.0f;
				IntsRightReverse = 0.0f;
			}

			// evaluate on and broken lights
			DWORD OnLights = carRenderInfo->mOnLights | ForceLightFlaresOn; // [Debug] ForceLightFlaresOn: light bits whose flares are always on
			if (ForceSignalsOn) OnLights |= LIGHT_SIGNALS;
			bool FlashersOn = (carRenderInfo->mOnLights & LIGHT_SIGNALS) == LIGHT_SIGNALS; // blinking after a reset, or totaled: no US parking lights
			DWORD BrokenLights = carRenderInfo->mBrokenLights;

			// LIGHT_LHEAD
			if (OnLights & 1) IntsLeftHeadlight = 1.0f;
			if (BrokenLights & 1) IntsLeftHeadlight = 0.0f;

			// LIGHT_RHEAD
			if (OnLights & 2) IntsRightHeadlight = 1.0f;
			if (BrokenLights & 2) IntsRightHeadlight = 0.0f;

			// LIGHT_CHEAD
			if (OnLights & 4) IntsCentreHeadlight = 1.0f;
			if (BrokenLights & 4) IntsCentreHeadlight = 0.0f;

			// LIGHT_LBRAKE
			if (OnLights & 8) IntsLeftBrakelight += 16.0f;
			if (BrokenLights & 8) IntsLeftBrakelight = 0.0f;

			// LIGHT_RBRAKE
			if (OnLights & 16) IntsRightBrakelight += 16.0f;
			if (BrokenLights & 16) IntsRightBrakelight = 0.0f;

			// LIGHT_CBRAKE
			if (OnLights & 32) IntsCentreBrakelight = 16.5f;
			if (BrokenLights & 32) IntsCentreBrakelight = 0.0f;

			// LIGHT_LREVERSE
			if (OnLights & 64) IntsLeftReverse += 17.0f;
			if (BrokenLights & 64) IntsLeftReverse = 0.0f;

			// LIGHT_RREVERSE
			if (OnLights & 128) IntsRightReverse += 17.0f;
			if (BrokenLights & 128) IntsRightReverse = 0.0f;

			// LIGHT_LRSIGNAL
			if (OnLights & 256) IntsRearLeftSignal = 1.0f;
			if (BrokenLights & 256) IntsRearLeftSignal = 0.0f;

			// LIGHT_RRSIGNAL
			if (OnLights & 512) IntsRearRightSignal = 1.0f;
			if (BrokenLights & 512) IntsRearRightSignal = 0.0f;

			// LIGHT_LFSIGNAL
			if (OnLights & 1024) IntsFrontLeftSignal = 1.0f;
			if (BrokenLights & 1024) IntsFrontLeftSignal = 0.0f;

			// LIGHT_RFSIGNAL
			if (OnLights & 2048) IntsFrontRightSignal = 1.0f;
			if (BrokenLights & 2048) IntsFrontRightSignal = 0.0f;

			// LIGHT_COPRED
			if (OnLights & 4096) IntsCopRed = *(float*)_cpr;
			if (BrokenLights & 4096) IntsCopRed = 0.0f;

			// LIGHT_COPBLUE
			if (OnLights & 8192) IntsCopBlue = *(float*)_cpb;
			if (BrokenLights & 8192) IntsCopBlue = 0.0f;

			// LIGHT_COPWHITE
			if (OnLights & 16384)
			{
				IntsCopWhite = *(float*)_cpw;
				FlickerHeadlights = 1;
			}
			if (BrokenLights & 16384) IntsCopWhite = 0.0f;


			int flarecount = 0;
			float copflicker = coplightflicker(time, 0);
			float signalintensity = signalflicker(time, 0.7f);
			// Hyper-flash: with a signal bulb broken on a side (LIGHT_LSIGNAL 0x500, LIGHT_RSIGNAL 0xA00), that side's other signals blink twice as fast, like in real life
			float LeftSignalIntensity = (BrokenLights & 0x500) ? signalflicker(time, 0.35f) : signalintensity;
			float RightSignalIntensity = (BrokenLights & 0xA00) ? signalflicker(time, 0.35f) : signalintensity;

			float IntensityScale = 0.0f;
			float Scale = 1.0f;

			// Render
			for (eLightFlare* Flare = carRenderInfo->LightFlareList.GetHead(); //this->LightFlareList
				Flare != carRenderInfo->LightFlareList.EndOfList();
				Flare = Flare->GetNext())
			{
				IntensityScale = 0.0f;
				Scale = 1.0f;
				if (IsTraffic(rideInfo->Type) && Flare->Type == 1) Flare->Type = 2; // ELF_CAR_TRAFFIC_BRAKELIGHT

				if ((!(renderFlareFlags & 2) || Flare->Type == 1)
					&& (!(renderFlareFlags & 1) || Flare->Type - 5 <= 7))
				{
					switch (Flare->NameHash)
					{
					case 0x9DB90133: // LEFT_HEADLIGHT
						IntensityScale = FlickerHeadlights ? copflicker * IntsLeftHeadlight : IntsLeftHeadlight;
						break;

					case 0xD09091C6: // RIGHT_HEADLIGHT
						IntensityScale = FlickerHeadlights ? (1.0f - copflicker) * IntsRightHeadlight : IntsRightHeadlight;
						break;

					case 0x7A5BCF69: // CENTRE_HEADLIGHT
						IntensityScale = IntsCentreHeadlight;
						break;

					case 0x31A66786: // LEFT_BRAKELIGHT
						IntensityScale = IntsLeftBrakelight;
						break;

					case 0xBF700A79: // RIGHT_BRAKELIGHT
						IntensityScale = IntsRightBrakelight;
						break;

					case 0xA2A2FC7C: // CENTRE_BRAKELIGHT
						IntensityScale = IntsCentreBrakelight;
						break;

					case 0x7A5B2F25: // LEFT_REVERSE
						IntensityScale = IntsLeftReverse;
						break;

					case 0x7ADF7EF8: // RIGHT_REVERSE
						IntensityScale = IntsRightReverse;
						break;

					case 0x2E68A46F: // FRONT_LEFT_SIGNAL
						IntensityScale = USParkingLights && !FlashersOn ? IntsLeftHeadlight : LeftSignalIntensity * IntsFrontLeftSignal;
						break;

					case 0x6045CE90: // REAR_LEFT_SIGNAL
						IntensityScale = LeftSignalIntensity * IntsRearLeftSignal;
						break;

					case 0x513456E2: // FRONT_RIGHT_SIGNAL
						IntensityScale = USParkingLights && !FlashersOn ? IntsRightHeadlight : RightSignalIntensity * IntsFrontRightSignal;
						break;

					case 0xBEB6C523: // REAR_RIGHT_SIGNAL
						IntensityScale = RightSignalIntensity * IntsRearRightSignal;
						break;

					case 0x1E4150B4: // COPLIGHTRED
						IntensityScale = coplightflicker2(time, 0, flarecount) * IntsCopRed;
						break;

					case 0xE662C161: // COPLIGHTBLUE
						IntensityScale = coplightflicker2(time, 1, flarecount) * IntsCopBlue;
						break;

					case 0x41489594: // COPLIGHTBRIGHTRED
						IntensityScale = coplightflicker2(time, CopBrightLightsOrderFix ? 1 : 0, flarecount) * (CopBrightLightsOrderFix ? IntsCopRed : IntsCopBlue);
						break;

					case 0x6A52A241: // COPLIGHTBRIGHTBLUE
						IntensityScale = coplightflicker2(time, CopBrightLightsOrderFix ? 0 : 1, flarecount) * (CopBrightLightsOrderFix ? IntsCopBlue : IntsCopRed);
						break;

					case 0xB4348DBA: // COPLIGHTWHITE
						IntensityScale = bSin(coplightflicker2(time, 2, flarecount) * IntsCopWhite * *(float*)_copWhitemul);
						break;

					case 0x28CD78F5: // COPLIGHTORANGE
						IntensityScale = 1.0f;
						break;
					}

					if (IntensityScale > 0.0f)
					{
						if (IntensityScale > 1.0f) IntensityScale = 1.0f;

						if (reflection)
						{
							hb_eRenderLightFlare.fun(view, Flare, LocalWorld, IntensityScale, 1, 2, carRenderInfo->mCar_elevation, Flare->ColourTint, 1.0f); // this->mWorldHeightUnderCar
						}
						else
						{
							hb_eRenderLightFlare.fun(view, Flare, LocalWorld, IntensityScale, 0, renderFlareFlags & 1, 0.0f, Flare->ColourTint, Scale);
						}

						flarecount++;
					}
				}
			}

			// NIS Light stuff
			if (view->ID == 1 && !reflection)
			{
				float NISLightIntensity = 1.0f;
				bVector3 NISLightPos;
				NISLightPos.x = *(float*)_gTWEAKER_NISLightPosX + position->x;
				NISLightPos.y = *(float*)_gTWEAKER_NISLightPosY + position->y;
				NISLightPos.z = *(float*)_gTWEAKER_NISLightPosZ + position->z;

				if (*(bool*)_gTWEAKER_NISLightEnabled)
				{
					position = &NISLightPos;
					NISLightIntensity = *(float*)_gTWEAKER_NISLightIntensity;
				}
				if (IntsCopRed > 0.0f || IntsCopBlue > 0.0f)
				{
					if (IntsCopRed <= 0.0f)
					{
						if (IntsCopBlue > 0.0f)
						{
							IntensityScale = NISLightIntensity * IntsCopBlue;
							AddQuickDynamicLight((DWORD*)_ShaperLightsCharacters, *(int*)_Lightslot, 0.2f, 0.2f, 0.8f, IntensityScale, position);
						}
					}
					else
					{
						IntensityScale = NISLightIntensity * IntsCopRed;
						AddQuickDynamicLight((DWORD*)_ShaperLightsCharacters, *(int*)_Lightslot, 0.8f, 0.2f, 0.0f, IntensityScale, position);
					}
				}
				else
				{
					RestoreShaperRig((DWORD*)_ShaperLightsCharacters, *(int*)_Lightslot, (DWORD*)_ShaperLightsCharactersBackup);
				}
			}
		}
	}
}


// Camber stuff
float __stdcall GetCamber(CarRenderInfo* carRenderInfo, float original, bool isRear)
{
	float Camber = original;

	// Get value from custom attribute
	RideInfo* TheRideInfo = carRenderInfo->pRideInfo; // CarRenderInfo->pRideInfo
	if (TheRideInfo)
	{
		CarPart* BodyKitCarPart = (CarPart*)RideInfo_GetPart(TheRideInfo, CARSLOTID_BODY); // BODY_KIT
		if (BodyKitCarPart)
		{
			// Read camber attributes from body kit
			Camber = CarPart_GetAppliedAttributeFParam(BodyKitCarPart, 0, isRear ? CT_bStringHash("REAR_CAMBER") : CT_bStringHash("FRONT_CAMBER"), original);
		}
	}

	return Camber;
}

// 0x0074EFCF
void __declspec(naked) CarRenderInfo_Render_CamberFrontCodeCave()
{
	__asm
	{
		pushad

		push 0; // is rear
		mov edi, dword ptr ds: [edi]Attrib_Gen_ecar_LayoutStruct.CamberFront
		push edi // original
		push esi // render info
		call GetCamber

		popad
		push 0x74EFD5
		retn
	}
}

// 0x0074EFE8
void __declspec(naked) CarRenderInfo_Render_CamberRearCodeCave()
{
	__asm
	{
		pushad

		push 1 // is rear
		mov edi, dword ptr ds : [edi]Attrib_Gen_ecar_LayoutStruct.CamberRear
		push edi // original
		push esi // render info
		call GetCamber

		popad
		push 0x74EFEE
		retn
	}
}

// Ride Height Stuff
float __stdcall GetRideHeight(CarRenderInfo* carRenderInfo, float original)
{
	float RideHeight = original;

	// Get value from custom attribute
	RideInfo* TheRideInfo = carRenderInfo->pRideInfo; // CarRenderInfo->pRideInfo
	if (TheRideInfo)
	{
		CarPart* BodyKitCarPart = (CarPart*)RideInfo_GetPart(TheRideInfo, CARSLOTID_BODY); // BODY_KIT
		if (BodyKitCarPart)
		{
			// Read height attribute from body kit
			RideHeight = CarPart_GetAppliedAttributeFParam(BodyKitCarPart, 0, CT_bStringHash("RIDE_HEIGHT"), original);
		}
	}

	return RideHeight;
}

// Extra Pitch
float __stdcall CarRenderInfo_GetExtraPitch(CarRenderInfo* carRenderInfo, float original)
{
	float ExtraPitch = original;

	// Get value from custom attribute
	RideInfo* TheRideInfo = carRenderInfo->pRideInfo; // CarRenderInfo->pRideInfo
	if (TheRideInfo)
	{
		CarPart* BodyKitCarPart = (CarPart*)RideInfo_GetPart(TheRideInfo, CARSLOTID_BODY); // BODY_KIT
		if (BodyKitCarPart)
		{
			// Read height attribute from body kit
			ExtraPitch = CarPart_GetAppliedAttributeFParam(BodyKitCarPart, 0, CT_bStringHash("EXTRA_PITCH"), original);
		}
	}

	return ExtraPitch;
}

// Reflection Offset
float CarRenderInfo_GetReflectionOffset(CarRenderInfo* carRenderInfo, float original)
{
	float ReflectionOffset = original;

	// Get value from custom attribute
	RideInfo* TheRideInfo = carRenderInfo->pRideInfo; // CarRenderInfo->pRideInfo
	if (TheRideInfo)
	{
		CarPart* BodyKitCarPart = (CarPart*)RideInfo_GetPart(TheRideInfo, CARSLOTID_BODY); // BODY_KIT
		if (BodyKitCarPart)
		{
			// Read height attribute from body kit
			ReflectionOffset = CarPart_GetAppliedAttributeFParam(BodyKitCarPart, 0, CT_bStringHash("REFLECTION_OFFSET"), original);
		}
	}

	return ReflectionOffset;
}

// Extra Rear Tire Offset
float ExtraRearTireOffset;

float* __fastcall Attrib_Gen_ecar_ExtraRearTireOffset_Hook(CarRenderInfo* carRenderInfo, void* EDX_Unused)
{
	ExtraRearTireOffset = 0.0f;
	
	if (carRenderInfo)
	{
		Attrib_Gen_ecar* Attrib_Instance = &carRenderInfo->mAttributes;

		if (Attrib_Instance)
		{
			float* ExtraRearTireOffsetPtr = Attrib_Gen_ecar_ExtraRearTireOffset(Attrib_Instance);

			RideInfo* TheRideInfo = carRenderInfo->pRideInfo; // CarRenderInfo->pRideInfo
			if (TheRideInfo)
			{
				CarPart* BodyKitCarPart = (CarPart*)RideInfo_GetPart(TheRideInfo, CARSLOTID_BODY); // BODY_KIT
				if (BodyKitCarPart)
				{
					// Read attribute from body kit
					ExtraRearTireOffset = CarPart_GetAppliedAttributeFParam(BodyKitCarPart, 0, CT_bStringHash("EXTRA_REAR_TIRE_OFFSET"), *ExtraRearTireOffsetPtr);
				}
			}
		}
	}

	return &ExtraRearTireOffset;
}

// 0x74F2FF
void __declspec(naked) CarRenderInfo_Render_ExtraRearTireOffsetCodeCave()
{
	_asm
	{
		mov ecx, esi // CarRenderInfo instead of Attrib
		mov dword ptr ds: [esp+0x18], edi
		call Attrib_Gen_ecar_ExtraRearTireOffset_Hook
		push 0x74F30E
		retn
	}
}

void CarRenderInfo_AdjustBrakeScale(CarRenderInfo* carRenderInfo, D3DXMATRIX* local_world, int WheelID)
{
	bool IsRearWheel = WheelID > 1;
	RideInfo* TheRideInfo = carRenderInfo->pRideInfo;

	float* WheelRadiusScale = carRenderInfo->WheelRadiusScales;

	if (TheRideInfo)
	{
		if (!CarConfigs[TheRideInfo->Type].Main.ScaleBrakesWithRims) return;

		// Get wheels and brakes
		CarPart* WheelPart = (CarPart*)RideInfo_GetPart(TheRideInfo, IsRearWheel ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL);
		CarPart* BrakePart = (CarPart*)RideInfo_GetPart(TheRideInfo, IsRearWheel ? CARSLOTID_REAR_BRAKE : CARSLOTID_FRONT_BRAKE);

		if (IsRearWheel && !WheelPart) WheelPart = (CarPart*)RideInfo_GetPart(TheRideInfo, CARSLOTID_FRONT_WHEEL); // Get front wheel if rear wheel is not installed

		if (WheelPart && BrakePart)
		{
			int OuterRadius = CarPart_GetAppliedAttributeIParam(WheelPart, CT_bStringHash("OUTER_RADIUS"), 23);
			int InnerRadius = CarPart_GetAppliedAttributeIParam(WheelPart, CT_bStringHash("INNER_RADIUS"), 20);

			bool ScaleRim = CarPart_GetAppliedAttributeIParam(WheelPart, CT_bStringHash("SCALE"), 1);
			bool ScaleBrake = CarPart_GetAppliedAttributeIParam(BrakePart, CT_bStringHash("SCALE"), 1);

			if ((ScaleRim && ScaleBrake) && (OuterRadius != 23 || InnerRadius != 20)) // If the rim is not stock
			{
				if (InnerRadius > 16)
				{
					D3DXVECTOR3 scale, translation;
					D3DXQUATERNION rotation;
					D3DXMatrixDecompose(&scale, &rotation, &translation, local_world);

					// Set initial scale
					scale.x *= 0.85f;
					scale.z *= 0.85f;

					// Scale to the car's wheel
					scale.x *= WheelRadiusScale[WheelID];
					scale.z *= WheelRadiusScale[WheelID];

					// Adjust scale for rim size
					scale.x += scale.x * (InnerRadius - 17) * 0.07f;
					scale.z += scale.z * (InnerRadius - 17) * 0.07f;

					// Clip size for really big rims
					float maxScale = 1.15f * WheelRadiusScale[WheelID];
					if (abs(scale.x) > maxScale)
					{
						scale.x = Signum(scale.x) * maxScale;
						//scale.y = Signum(scale.y) * maxScale;
						scale.z = Signum(scale.z) * maxScale;
					}

					D3DXMATRIX result;
					D3DXMatrixScaling(&result, scale.x, scale.y, scale.z);

					D3DXMATRIX rotationMatrix;
					D3DXMatrixRotationQuaternion(&rotationMatrix, &rotation);

					D3DXMatrixMultiply(&result, &result, &rotationMatrix);
					
					result.m[3][0] = translation.x;
					result.m[3][1] = translation.y;
					result.m[3][2] = translation.z;
					
					*local_world = result;
				}
			}
		}
	}
}

CarRenderInfo* CurrCarRenderInfo = 0;

void __fastcall eViewPlatInterface_Render_FrontLeftBrake(eViewPlatInterface* view, void *EDX_Unused, eModel* model, bMatrix4* local_world, DWORD* light_context, unsigned int flags, unsigned int unk)
{
	CarRenderInfo_AdjustBrakeScale(CurrCarRenderInfo, (D3DXMATRIX*)local_world, 0);
	eViewPlatInterface_Render(view, model, local_world, light_context, flags, unk);
}

// 0x74FFD1
void __declspec(naked) CarRenderInfo_Render_ScaleBrakesFrontLeftCodeCave()
{
	_asm
	{
		mov CurrCarRenderInfo, esi // CarRenderInfo
		call eViewPlatInterface_Render_FrontLeftBrake
		push 0x74FFD6
		retn
	}
}

void __fastcall eViewPlatInterface_Render_FrontRightBrake(eViewPlatInterface* view, void* EDX_Unused, eModel* model, bMatrix4* local_world, DWORD* light_context, unsigned int flags, unsigned int unk)
{
	CarRenderInfo_AdjustBrakeScale(CurrCarRenderInfo, (D3DXMATRIX*)local_world, 1);
	eViewPlatInterface_Render(view, model, local_world, light_context, flags, unk);
}


// 0x750181
void __declspec(naked) CarRenderInfo_Render_ScaleBrakesFrontRightCodeCave()
{
	_asm
	{
		mov edx, esi // CarRenderInfo
		call eViewPlatInterface_Render_FrontRightBrake
		push 0x750186
		retn
	}
}

void __fastcall eViewPlatInterface_Render_RearRightBrake(eViewPlatInterface* view, void* EDX_Unused, eModel* model, bMatrix4* local_world, DWORD* light_context, unsigned int flags, unsigned int unk)
{
	CarRenderInfo_AdjustBrakeScale(CurrCarRenderInfo, (D3DXMATRIX*)local_world, 2);
	eViewPlatInterface_Render(view, model, local_world, light_context, flags, unk);
}

// 0x75033B
void __declspec(naked) CarRenderInfo_Render_ScaleBrakesRearRightCodeCave()
{
	_asm
	{
		//mov edx, esi // CarRenderInfo
		call eViewPlatInterface_Render_RearRightBrake
		push 0x750340
		retn
	}
}

void __fastcall eViewPlatInterface_Render_RearLeftBrake(eViewPlatInterface* view, void* EDX_Unused, eModel* model, bMatrix4* local_world, DWORD* light_context, unsigned int flags, unsigned int unk)
{
	CarRenderInfo_AdjustBrakeScale(CurrCarRenderInfo, (D3DXMATRIX*)local_world, 3);
	eViewPlatInterface_Render(view, model, local_world, light_context, flags, unk);
}

// 0x7504AC
void __declspec(naked) CarRenderInfo_Render_ScaleBrakesRearLeftCodeCave()
{
	_asm
	{
		//mov edx, dword ptr ds : [esp + 0x14] // CarRenderInfo
		call eViewPlatInterface_Render_RearLeftBrake
		push 0x7504B1
		retn
	}
}

// 0x75051A
void __declspec(naked) CarRenderInfo_Render_ScaleBrakesRearLeftFECodeCave()
{
	_asm
	{
		//mov edx, dword ptr ds : [esp + 0x14] // CarRenderInfo
		call eViewPlatInterface_Render_RearLeftBrake
		push 0x75051F
		retn
	}
}

// The lights the car's damage breaks
DWORD CarRenderInfo_GetHitLights(CarRenderInfo* carRenderInfo, DWORD DamageZones)
{
	// Each zone's lights, in damage zone order: head/brakelights and reverses, and the signals
	static const DWORD ZoneLights[NUM_DAMAGE_ZONES] =
	{
		7 | 0xC00, // Front damage: Break headlights and front signals
		248 | 0x300, // Rear damage: Break brakelights, reverses and rear signals
		0, 0, // Left, right
		1 | 0x400, // Front left damage: Break left headlight and front left signal
		2 | 0x800, // Front right damage: Break right headlight and front right signal
		72 | 0x100, // Rear left damage: Break left brakelight, reverse and rear left signal
		144 | 0x200, // Rear right damage: Break right brakelight, reverse and rear right signal
		0, 0 // Top, bottom
	};

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(carRenderInfo);
	if (!extra) return 0;

	DWORD HitLights = 0;
	for (int i = 0; i < NUM_DAMAGE_ZONES; i++)
	{
		DWORD Level = (DamageZones >> (i * 3)) & 7;
		// Above 2 is only where a totaled car was hit (DamageVehicle_DamageHitZone)
		if (Level > 2 || (Level == 2 && extra->LightDamage[i] >= LIGHT_DAMAGE_BREAK)) HitLights |= ZoneLights[i];
	}
	return HitLights;
}

// 0x7564E5 CarRenderConn::Update, every frame: the damage zone textures follow the car's damage zones (also when a damage behaviour handles its damage, and on repair)
void __fastcall CarRenderInfo_SetDamageInfo_Hook(CarRenderInfo* carRenderInfo, void* EDX_Unused, DWORD* DamageInfo)
{
	CarRenderInfo_SetDamageInfo_Game(carRenderInfo, DamageInfo);

	CarRenderInfo_UpdateDamageZoneTextures(carRenderInfo, DamageInfo[0]);

	// All lights of a totaled cop or traffic car go out (DamageVehicle::IsLightDamaged), but only the ones that were hit are damaged
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(carRenderInfo);
	if (!extra) return;
	if (!extra->Totaled) extra->BrokenLights = DamageInfo[5];
	extra->LightsOut = NoFullDamageAfterTotaled == 2 && extra->Totaled ? DamageInfo[5] & ~(extra->BrokenLights | CarRenderInfo_GetHitLights(carRenderInfo, DamageInfo[0])) : 0;
}

int __fastcall CarRenderInfo_SetPlayerDamage_Hook(CarRenderInfo* carRenderInfo, void* EDX_Unused, DWORD* DamageInfo)
{
	int result = CarRenderInfo_SetPlayerDamage_Game(carRenderInfo, DamageInfo);

	bool DamageLights = false;

	RideInfo* rideInfo = carRenderInfo->pRideInfo;
	if (rideInfo)
	{
		DamageLights = CarConfigs[rideInfo->Type].Textures.DamageLights;
	}

	// DamageInfo points at Pkt_Car_Service+0x50 (the only caller is CarRenderConn::Update, 0x7564E5).
	// DamageInfo[5] is the packet's broken lights (+0x64), which CarRenderConn::Update copies into mBrokenLights right after this call.
	if (DamageLights) DamageInfo[5] |= CarRenderInfo_GetHitLights(carRenderInfo, DamageInfo[0]);

	return result;
}

// CarRenderInfo::Render rewrite
// Ported from the GameCube decompilation (Speed/Indep/Src/World/CarRender.cpp) and checked against the PC code at 0x74E160.
// The Unlimiter caves that used to patch the game's Render (camber, extra rear tire offset, rear rim material, ScalingLightFix,
// brake scaling, neon shadow, light state textures) are done here directly.

#define LIGHT_CONTEXT_SIZE 0x130 // eDynamicLightContext

enum
{
	EVIEW_PLAYER1 = 1,
	EVIEW_PLAYER2 = 2,
	EVIEW_PLAYER1_RVM = 3,
	EVIEW_SHADOWMATTE = 15,
	EVIEW_ENVMAP0F = 16,
};

enum
{
	EVIEWMODE_TWOH = 3,
	GAMEFLOW_STATE_IN_FRONTEND = 3,
	GAMEFLOW_STATE_RACING = 6,
};

enum
{
	GARAGETYPE_CAREER_SAFEHOUSE = 2,
	GARAGETYPE_CUSTOMIZATION_SHOP = 3,
	GARAGETYPE_CUSTOMIZATION_SHOP_BACKROOM = 4,
	GARAGETYPE_CAR_LOT = 5,
};

enum
{
	CULLABLE_CAR_PART_TIRE_FL = 0, // FL, FR, RR, RL
	CULLABLE_CAR_PART_BRAKE_FL = 4, // FL, FR, RR, RL
};

enum
{
	CARPART_LOD_OFF = -1,
	CARPART_LOD_A = 0,
	CARPART_LOD_B = 1,
	CARPART_LOD_C = 2,
};


#define STRINGHASH_CARSKIN 0xD6D6080A
#define STRINGHASH_WINDSHIELD 0x471A1DCA
#define STRINGHASH_MAGSILVER 0x22719FA9
#define STRINGHASH_MAGCHROME 0xFD102A92
#define STRINGHASH_MAGGUNMETAL 0x12049251
#define STRINGHASH_CALIPER 0xD6640DFF
#define STRINGHASH_CALLIPER 0xA3186E2B

const float fCarFudgeElevation = 0.01f;
const float fCarFudgeBias = 0.1f;
const float WheelCamberMaxPushDown = 0.03f;

inline eModel* CarPartModel_GetModel(CarPartModel* car_part_model)
{
	return (eModel*)(car_part_model->mModel & 0xFFFFFFFC);
}

inline bool CarPartModel_IsHidden(CarPartModel* car_part_model)
{
	return (car_part_model->mModel & 1) != 0;
}

// IVehiclePartDamageBehaviour virtual functions
inline void IVehiclePartDamageBehaviour_Update(IVehiclePartDamageBehaviour* behaviour, bMatrix4* matrix)
{
	((void(__thiscall*)(IVehiclePartDamageBehaviour*, bMatrix4*))(*(DWORD**)behaviour)[3])(behaviour, matrix);
}

inline void IVehiclePartDamageBehaviour_Pose(IVehiclePartDamageBehaviour* behaviour, bMatrix4* matrix)
{
	((void(__thiscall*)(IVehiclePartDamageBehaviour*, bMatrix4*))(*(DWORD**)behaviour)[4])(behaviour, matrix);
}

inline bMatrix4* IVehiclePartDamageBehaviour_GetPartMatrix(IVehiclePartDamageBehaviour* behaviour, int CarSlotID)
{
	return ((bMatrix4*(__thiscall*)(IVehiclePartDamageBehaviour*, int))(*(DWORD**)behaviour)[6])(behaviour, CarSlotID);
}

inline bool IVehiclePartDamageBehaviour_IsPartHidden(IVehiclePartDamageBehaviour* behaviour, int CarSlotID)
{
	return ((bool(__thiscall*)(IVehiclePartDamageBehaviour*, int))(*(DWORD**)behaviour)[7])(behaviour, CarSlotID);
}

void CarRenderInfo_IdentityMatrix(bMatrix4* m)
{
	m->v0 = bVector4(1.0f, 0.0f, 0.0f, 0.0f);
	m->v1 = bVector4(0.0f, 1.0f, 0.0f, 0.0f);
	m->v2 = bVector4(0.0f, 0.0f, 1.0f, 0.0f);
	m->v3 = bVector4(0.0f, 0.0f, 0.0f, 1.0f);
}

void CarRenderInfo_ReplaceLightMaterial(eModel* model, unsigned int NameHash, eLightMaterial* LightMaterial)
{
	if (model) eModel_ReplaceLightMaterial_Game(model, NameHash, (int)LightMaterial);
}

// The light material a model's entry pointed to before any paint, cached as elGetLightMaterial walks the whole list
eLightMaterial* CarRenderInfo_GetStockLightMaterial(unsigned int NameHash)
{
	static unsigned int cached_hashes[8];
	static eLightMaterial* cached_materials[8];
	static int num_cached;

	for (int i = 0; i < num_cached; i++)
		if (cached_hashes[i] == NameHash) return cached_materials[i];

	eLightMaterial* light_material = (eLightMaterial*)elGetLightMaterial(NameHash);
	if (light_material && num_cached < 8)
	{
		cached_hashes[num_cached] = NameHash;
		cached_materials[num_cached] = light_material;
		num_cached++;
	}

	return light_material;
}

// The original CarRenderInfo::Render's rim paint, front and rear (0x74F3BE-0x74F45A)
// - The game paints the front model twice and never the rear one.
// - Rim models are shared between cars, and the game skips them when the car has no rim paint (LightMaterial_WheelRim is null),
//   so an unpainted rim keeps the last car's paint. With UnpaintedRimsUseStockMaterials, the stock materials go back on instead.
void __cdecl CarRenderInfo_Render_PaintRims(CarPartModel* front_tire_model, CarPartModel* rear_tire_model, eLightMaterial* light_material_rim)
{
	for (CarPartModel* tire_model : { front_tire_model, rear_tire_model })
	{
		eModel* model = tire_model ? CarPartModel_GetModel(tire_model) : nullptr;
		if (!model) continue;

		if (light_material_rim)
		{
			CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGSILVER, light_material_rim);
			CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGCHROME, light_material_rim);
			CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGGUNMETAL, light_material_rim);
		}
		else if (UnpaintedRimsUseStockMaterials)
		{
			CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGSILVER, CarRenderInfo_GetStockLightMaterial(STRINGHASH_MAGSILVER));
			CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGCHROME, CarRenderInfo_GetStockLightMaterial(STRINGHASH_MAGCHROME));
			CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGGUNMETAL, CarRenderInfo_GetStockLightMaterial(STRINGHASH_MAGGUNMETAL));
		}
	}
}

// 0x74F3BE: edi = front tire CarPartModel*, [esp+0x10] = rear tire CarPartModel*, ecx = LightMaterial_WheelRim (also at [esp+0xB0])
void __declspec(naked) CarRenderInfo_Render_PaintRimsCodeCave()
{
	_asm
	{
		pushad
		push ecx
		push dword ptr ds:[esp+0x10+0x24] // rear (0x20 from pushad, 4 from push ecx)
		push edi
		call CarRenderInfo_Render_PaintRims
		add esp, 0xC
		popad
		mov ecx, dword ptr ds:[esp+0xB0]
		push 0x74F45A
		retn
	}
}

// Separate rim paints (SeparateRims)
// The rear rims are painted with CARSLOTID_UL_PAINT_RIM_REAR, or with PAINT_RIM when it's empty.
// - Texture: the rear rim's texture is composited into DUMMY_SPINNERn (CompositeRim) and mapped in MasterReplacementTextureTable[7].
//   With the same rim front and rear, entries 6 (front, DUMMY_WHEELn) and 7 have the same original texture and entry 6 always wins,
//   so entries 6 and 7 are swapped while the rear rims are drawn.
// - Light material: front and rear rims can be one shared model, so the rear paint's material is put on the model only while the rear rims are drawn.
// The game's CarPart::GetLightMaterialNameHash, as CarRenderInfo::CarRenderInfo uses it for LightMaterial_WheelRim (Unlimiter's own one defaults to the body paint material)
unsigned int(__thiscall* CarPart_GetLightMaterialNameHash_Game)(CarPart* carPart) = (unsigned int(__thiscall*)(CarPart*))0x74D130;

#define REAR_RIM_SAVED_MATERIALS 8

struct RearRimDrawState
{
	CarRenderInfo* car_render_info;
	bool swapped_textures;
	eLightMaterialEntry* entries[REAR_RIM_SAVED_MATERIALS];
	eLightMaterial* saved_materials[REAR_RIM_SAVED_MATERIALS];
	int num_saved;
};

// The light material the rear rims are drawn with: as CarRenderInfo::CarRenderInfo picks LightMaterial_WheelRim, only for a paintable rim
eLightMaterial* CarRenderInfo_GetRearRimLightMaterial(CarRenderInfo* car_render_info)
{
	RideInfo* ride_info = car_render_info->pRideInfo;
	if (!ride_info) return car_render_info->LightMaterial_WheelRim;

	CarPart* rear_paint = RideInfo_GetPart(ride_info, CARSLOTID_UL_PAINT_RIM_REAR);
	if (!rear_paint) rear_paint = RideInfo_GetPart(ride_info, CARSLOTID_PAINT_RIM); // Same fallback as CompositeRim

	CarPart* rear_rim = RideInfo_GetPart(ride_info, CARSLOTID_REAR_WHEEL);
	if (!rear_rim) rear_rim = RideInfo_GetPart(ride_info, CARSLOTID_FRONT_WHEEL);
	if (!rear_paint || !rear_rim || !(rear_rim->GroupNumber_UpgradeLevel >> 5)) return nullptr;

	unsigned int name_hash = CarPart_GetLightMaterialNameHash_Game(rear_paint);
	return name_hash ? (eLightMaterial*)elGetLightMaterial(name_hash) : nullptr;
}

void CarRenderInfo_BeginRearRimDraw(RearRimDrawState* state, CarRenderInfo* car_render_info, CarPartModel* tire_model)
{
	state->car_render_info = car_render_info;
	state->swapped_textures = false;
	state->num_saved = 0;
	if (!SeparateRims || !car_render_info) return;

	ReplacementTextureEntry* wheel_entry = &car_render_info->MasterReplacementTextureTable[6];
	ReplacementTextureEntry* spinner_entry = &car_render_info->MasterReplacementTextureTable[7];
	if (wheel_entry->hOldNameHash && wheel_entry->hOldNameHash == spinner_entry->hOldNameHash && spinner_entry->hNewNameHash)
	{
		std::swap(*wheel_entry, *spinner_entry);
		state->swapped_textures = true;
	}

	eModel* model = tire_model ? CarPartModel_GetModel(tire_model) : nullptr;
	eSolid* solid = model ? model->Solid : nullptr;
	if (!solid || !solid->LightMaterialTable) return;

	eLightMaterial* rear_material = CarRenderInfo_GetRearRimLightMaterial(car_render_info);
	for (int i = 0; i < solid->NumLightMaterials && state->num_saved < REAR_RIM_SAVED_MATERIALS; i++)
	{
		eLightMaterialEntry* entry = &solid->LightMaterialTable[i];
		if (entry->NameHash != STRINGHASH_MAGSILVER && entry->NameHash != STRINGHASH_MAGCHROME && entry->NameHash != STRINGHASH_MAGGUNMETAL) continue;

		eLightMaterial* material = rear_material ? rear_material : (UnpaintedRimsUseStockMaterials ? CarRenderInfo_GetStockLightMaterial(entry->NameHash) : nullptr);
		if (!material || material == entry->LightMaterial) continue;

		state->entries[state->num_saved] = entry;
		state->saved_materials[state->num_saved] = entry->LightMaterial;
		state->num_saved++;
		entry->LightMaterial = material;
	}
}

void CarRenderInfo_EndRearRimDraw(RearRimDrawState* state)
{
	for (int i = 0; i < state->num_saved; i++) state->entries[i]->LightMaterial = state->saved_materials[i];
	state->num_saved = 0;

	if (state->swapped_textures)
	{
		std::swap(state->car_render_info->MasterReplacementTextureTable[6], state->car_render_info->MasterReplacementTextureTable[7]);
		state->swapped_textures = false;
	}
}

// The original CarRenderInfo::Render's four rear rim draws (rear right, rear left, and their extra rear tire offset draws)
void __fastcall CarRenderInfo_RenderPart_RearRim(CarRenderInfo* car_render_info, void* EDX_Unused, eView* view, CarPartModel* car_part, bMatrix4* local_to_world, DWORD* light_context, unsigned int flags)
{
	RearRimDrawState state;
	CarRenderInfo_BeginRearRimDraw(&state, car_render_info, car_part);
	CarRenderInfo_RenderPart(car_render_info, view, car_part, local_to_world, light_context, flags);
	CarRenderInfo_EndRearRimDraw(&state);
}

#include "LeftTireTreads.h"
#include "CarEffectPositions.h"

// Rotating brake discs
// Brake models hold the rotor and the caliper together. When a car has RotatingBrakeDiscs on, each brake is drawn twice:
// once with the rotor strips hidden (static, on the brake matrix) and once with everything else hidden (spinning, on the tire matrix).
// The strips are hidden in eViewPlatInterface::Render, where the game already skips strips textured with DEFAULTALPHA.
#define STRINGHASH_BRAKEDISC 0xF0A43B67
#define STRINGHASH_GOLDROTOR 0xB1AAE6BB

enum BrakeRenderPass
{
	BRAKE_RENDER_PASS_ALL = 0,
	BRAKE_RENDER_PASS_CALIPER = 1,
	BRAKE_RENDER_PASS_ROTOR = 2,
};

int CurrentBrakeRenderPass = BRAKE_RENDER_PASS_ALL;

// A strip is part of the rotor if it has one of the game's rotor light materials (BRAKEDISC, GOLDROTOR).
bool eSolid_IsBrakeRotorStrip(eSolid* solid, BYTE* strip)
{
	BYTE light_material_index = strip[0x1D];
	if (light_material_index != 0xFF && light_material_index < (BYTE)solid->NumLightMaterials && solid->LightMaterialTable)
	{
		unsigned int light_material_hash = solid->LightMaterialTable[light_material_index].NameHash;
		if (light_material_hash == STRINGHASH_BRAKEDISC || light_material_hash == STRINGHASH_GOLDROTOR) return true;
	}

	return false;
}

bool __cdecl eViewPlatInterface_Render_ShouldSkipBrakeStrip(eSolid* solid, BYTE* strip)
{
	bool is_rotor = eSolid_IsBrakeRotorStrip(solid, strip);
	return CurrentBrakeRenderPass == BRAKE_RENDER_PASS_ROTOR ? !is_rotor : is_rotor;
}

// 0x6DACA0: eViewPlatInterface::Render, where a strip whose first texture is DEFAULTALPHA gets skipped
// eax = first TextureInfo of the strip, esi = strip, [esp+18h] = eSolid, [esp+6Ch] = the strip's 5 TextureInfo*
void __declspec(naked) eViewPlatInterface_Render_SkipBrakeStripsCodeCave()
{
	_asm
	{
		mov edx, [eax + 0x24] // TextureInfo::NameHash
		cmp edx, dword ptr ds : [0x982D40] // bStringHash("DEFAULTALPHA")
		je skip

		cmp CurrentBrakeRenderPass, 0
		je keep

		mov ecx, [esp + 0x18]
		push esi
		push ecx
		call eViewPlatInterface_Render_ShouldSkipBrakeStrip
		add esp, 0x08
		test al, al
		jnz skip

	keep:
		cmp RenderingLeftTire, 0
		je keep_textures

		lea ecx, [esp + 0x6C] // the strip's 5 TextureInfo*
		push ecx
		call LeftTireTreads_ReplaceStripTextures
		add esp, 0x04

	keep_textures:
		push 0x6DACAB
		retn

	skip:
		push 0x6DAD21
		retn
	}
}

// Cambers a copy of a wheel or brake matrix around its own centre, as the game does
bMatrix4* CarRenderInfo_CamberWheelMatrix(bMatrix4* out, bMatrix4* in, unsigned short angle)
{
	if (!angle) return in;

	*out = *in;
	float x = out->v3.x, y = out->v3.y, z = out->v3.z;
	out->v3 = bVector4(0.0f, 0.0f, 0.0f, 1.0f);
	eRotateX(out, out, angle);
	out->v3.x = x;
	out->v3.y = y;
	out->v3.z = z;

	return out;
}

// [CarRenderInfo] HideNoMarkerSpoiler, HideNoMarkerRoofScoop: the parts are drawn at the car's origin when their marker is missing, skip them instead
// The spoiler goes on its marker only once upgraded (stock spoilers are modelled in place), so only an upgraded one is skipped
bool CarRenderInfo_SpoilerMissesMarker(CarRenderInfo* car_render_info)
{
	RideInfo* ride_info = car_render_info->pRideInfo;
	if (!ride_info || !CarConfigs[ride_info->Type].CarRenderInfo.HideNoMarkerSpoiler) return false;
	CarPart* spoiler_part = ride_info->mPartsTable[CARSLOTID_SPOILER];
	return spoiler_part && (spoiler_part->GroupNumber_UpgradeLevel >> 5) && !car_render_info->SpoilerPositionMarker;
}

bool CarRenderInfo_RoofScoopMissesMarker(CarRenderInfo* car_render_info)
{
	RideInfo* ride_info = car_render_info->pRideInfo;
	if (!ride_info || !CarConfigs[ride_info->Type].CarRenderInfo.HideNoMarkerRoofScoop) return false;
	CarPart* roof_part = ride_info->mPartsTable[CARSLOTID_ROOF];
	return roof_part && (roof_part->GroupNumber_UpgradeLevel >> 5) && !car_render_info->RoofScoopPositionMarker; // Stock ones are modelled in place, like spoilers
}

// The garage car's CarRenderInfo (FrontEndRenderingCarList), nullptr while it isn't loaded
CarRenderInfo* FrontEndRenderingCar_GetCarRenderInfo(int CarTypeID)
{
	FrontEndRenderingCar* list = (FrontEndRenderingCar*)_FrontEndRenderingCarList;
	for (FrontEndRenderingCar* car = *(FrontEndRenderingCar**)list; car && car != list; car = *(FrontEndRenderingCar**)car) // bTNode::Next
	{
		CarRenderInfo* car_render_info = car->RenderInfo;
		if (car_render_info && car_render_info->pRideInfo && car_render_info->pRideInfo->Type == CarTypeID) return car_render_info;
	}
	return nullptr;
}

// Part lists ([CarRenderInfo] HideNoMarkerSpoiler, HideNoMarkerRoofScoop): an upgraded spoiler or roof scoop the garage car has no marker for isn't drawn, so it isn't offered either.
// part = nullptr: any upgraded part of the slot. Unknown (car not loaded) counts as having the marker.
bool FrontEndCar_PartMissesMarker(int CarSlotID, CarPart* part)
{
	if (part && !(part->GroupNumber_UpgradeLevel >> 5)) return false; // Stock
	int CarTypeID = FECarRecord_GetType(*(FECarRecord**)_FECarRecord);
	CarRenderInfoSection& car_config = CarConfigs[CarTypeID].CarRenderInfo;
	CarRenderInfo* car_render_info = FrontEndRenderingCar_GetCarRenderInfo(CarTypeID);
	CarRenderInfoExtra* extra = car_render_info ? CarRenderInfo_GetExtra(car_render_info) : nullptr;
	if (!extra) return false;

	switch (CarSlotID)
	{
	case CARSLOTID_SPOILER: // USEMARKER2 spoilers go on SPOILER2 when there is one, else on SPOILER, as in the game
		if (!car_config.HideNoMarkerSpoiler) return false;
		if ((!part || CarPart_GetAppliedAttributeIParam(part, CT_bStringHash("USEMARKER2"), 0)) && extra->FindPartMarker(CT_bStringHash("SPOILER2"), SpoilerMarkerSlots)) return false;
		return !extra->FindPartMarker(CT_bStringHash("SPOILER"), SpoilerMarkerSlots);

	case CARSLOTID_ROOF:
		if (!car_config.HideNoMarkerRoofScoop) return false;
		return !extra->FindPartMarker(CT_bStringHash("ROOF_SCOOP"), RoofScoopMarkerSlots);
	}
	return false;
}

// The game's CarRenderInfo::Render, where it draws the spoiler (0x74EE46) and the roof scoop (0x74EF04) at the car's origin, esi = CarRenderInfo
void __declspec(naked) CarRenderInfo_Render_SpoilerWithoutMarkerCodeCave()
{
	_asm
	{
		pushad
		push esi
		call CarRenderInfo_SpoilerMissesMarker
		add esp, 4
		test al, al
		popad
		jz DrawSpoiler
		push 0x74EE86 // Skip it
		retn

	DrawSpoiler:
		mov edx, dword ptr[esp + 0x14] // lod
		mov edi, dword ptr[esi + edx * 4 + 0xEF4] // mCarPartModels[CARSLOTID_SPOILER][0][lod]
		push 0x74EE51
		retn
	}
}

void __declspec(naked) CarRenderInfo_Render_RoofScoopWithoutMarkerCodeCave()
{
	_asm
	{
		pushad
		push esi
		call CarRenderInfo_RoofScoopMissesMarker
		add esp, 4
		test al, al
		popad
		jz DrawRoofScoop
		push 0x74EF4A // Skip it
		retn

	DrawRoofScoop:
		mov eax, dword ptr[esp + 0x14] // lod
		mov edi, dword ptr[esi + eax * 4 + 0x105C] // mCarPartModels[CARSLOTID_ROOF][0][lod]
		push 0x74EF0F
		retn
	}
}

// NIS cop car doors open and close between their two markers
void CarRenderInfo_GetNISCopCarDoorMatrix(bMatrix4* out, int CarSlotID, bMatrix4* biased_local_world)
{
	int door_index = 0; // CARSLOTID_DAMAGE_LEFT_DOOR
	if (CarSlotID == CARSLOTID_DAMAGE_RIGHT_DOOR) door_index = 1;
	else if (CarSlotID == CARSLOTID_DAMAGE_RIGHT_REAR_DOOR) door_index = 2;
	else if (CarSlotID == CARSLOTID_DAMAGE_LEFT_REAR_DOOR) door_index = 3;

	float open_amount = ((float*)_NISCopCarDoorOpenAmount)[door_index];
	bMatrix4* closed_marker = &((bMatrix4*)_NISCopCarDoorClosedMarkers)[door_index];
	bMatrix4* open_marker = &((bMatrix4*)_NISCopCarDoorOpenMarkers)[door_index];

	if (open_amount == 0.0f)
	{
		eMulMatrix(out, closed_marker, biased_local_world);
	}
	else if (open_amount == 1.0f)
	{
		eMulMatrix(out, open_marker, biased_local_world);
	}
	else
	{
		bQuaternion open_quaternion, closed_quaternion, blend_quaternion;
		bMatrixToQuaternion(&open_quaternion, open_marker);
		bMatrixToQuaternion(&closed_quaternion, closed_marker);
		bQuaternion_Slerp(&closed_quaternion, &blend_quaternion, &open_quaternion, open_amount);

		bMatrix4 blend_matrix;
		bQuaternion_GetMatrix(&blend_quaternion, &blend_matrix);
		float closed_amount = 1.0f - open_amount;
		blend_matrix.v3 = bVector4(
			open_marker->v3.x * open_amount + closed_marker->v3.x * closed_amount,
			open_marker->v3.y * open_amount + closed_marker->v3.y * closed_amount,
			open_marker->v3.z * open_amount + closed_marker->v3.z * closed_amount,
			open_marker->v3.w * open_amount + closed_marker->v3.w * closed_amount);
		eMulMatrix(out, &blend_matrix, biased_local_world);
	}
}

// Damage parts (VehiclePartDamageBehaviour): the hood and trunk swing open on hinges VehiclePartDamageBehaviour::Init hardcodes for vanilla cops.
// Use the HOOD and TRUNK markers of the base model as their hinges instead, when the car has them.
// AnimatePart turns a part around -mPivot (VehicleDamagePart::mPivot, 0x10), so the pivot is the negated marker position.
void(__thiscall* VehiclePartDamageBehaviour_Init)(IVehiclePartDamageBehaviour* behaviour) = (void(__thiscall*)(IVehiclePartDamageBehaviour*))0x754410;

void __fastcall VehiclePartDamageBehaviour_Init_Hook(IVehiclePartDamageBehaviour* behaviour, void* EDX_Unused)
{
	VehiclePartDamageBehaviour_Init(behaviour);

	CarRenderInfo* car_render_info = *(CarRenderInfo**)((BYTE*)behaviour + 0x04); // mCarRenderInfo
	if (!car_render_info) return;

	eModel* model = CarPartModel_GetModel(&car_render_info->mCarPartModels[CARSLOTID_BASE][0][car_render_info->mMinLodLevel]);
	if (!model) return;

	struct { int slot; DWORD marker_hash; } hinges[] =
	{
		{ CARSLOTID_DAMAGE_HOOD, CT_bStringHash("HOOD") },
		{ CARSLOTID_DAMAGE_TRUNK, CT_bStringHash("TRUNK") },
	};

	for (auto& hinge : hinges)
	{
		BYTE* damage_part = *(BYTE**)((BYTE*)behaviour + 0x34 + hinge.slot * 4); // mDamagePartList
		ePositionMarker* marker = eModel_GetPositionMarker(model, hinge.marker_hash);
		if (!damage_part || !marker) continue;

		float* pivot = (float*)(damage_part + 0x10);
		pivot[0] = -marker->Matrix.v3.x;
		pivot[1] = -marker->Matrix.v3.y;
		pivot[2] = -marker->Matrix.v3.z;
	}
}

void* CarRenderInfo_GetShaperLights()
{
	void* shaper_lights;

	switch (FEManager_GetGarageType(FEManager_Get()))
	{
	case GARAGETYPE_CAREER_SAFEHOUSE:
		shaper_lights = (void*)_ShaperLightsSafehouse;
		break;
	case GARAGETYPE_CUSTOMIZATION_SHOP:
		shaper_lights = (void*)_ShaperLightsCShop;
		break;
	case GARAGETYPE_CUSTOMIZATION_SHOP_BACKROOM:
		shaper_lights = (void*)_ShaperLightsBackRoom;
		break;
	case GARAGETYPE_CAR_LOT:
		shaper_lights = (void*)_ShaperLightsCarLot;
		break;
	default:
		shaper_lights = (void*)_ShaperLightsQRace;
		break;
	}

	if (*(int*)_TheGameFlowManager == GAMEFLOW_STATE_RACING) shaper_lights = (void*)_ShaperLightsCarsInGame;

	return shaper_lights;
}

bool __fastcall CarRenderInfo_Render(CarRenderInfo* car_render_info, void* EDX_Unused, eView* view, bVector3* world_position, bMatrix4* body_matrix,
	bMatrix4* tire_matrices, bMatrix4* brake_matrices, bMatrix4* spinner_matrices, unsigned int extra_render_flags, int force_light_state,
	int reflexion, float shadow_scale, int tireLOD, int carLOD)
{
	int game_flow = *(int*)_TheGameFlowManager;
	bool in_front_end = game_flow == GAMEFLOW_STATE_IN_FRONTEND;
	bool racing = game_flow == GAMEFLOW_STATE_RACING;
	bool nis_exists = *(void**)_UTL_Collections_Singleton_INIS_mInstance != nullptr;
	bool kit_wheel_modifications = !DisableKitWheelModifications;

	bVector3 position;
	position.x = world_position->x;
	position.y = world_position->y;
	position.z = world_position->z;

	CarTypeInfo* car_type_info = car_render_info->pCarTypeInfo;
	if (car_type_info && car_type_info->UsageType == CAR_USAGE_TYPE_COP) view->NumCopsTotal++;

	// Level of detail from the car's size on the screen
	int car_pixel_size = eView_GetPixelSize(view, &position, car_render_info->mRadius);
	if (view->ID == EVIEW_SHADOWMATTE) // PC: the shadow matte uses the player's view
		car_pixel_size = eView_GetPixelSize((eView*)_eViews + EVIEW_PLAYER1, &position, car_render_info->mRadius);
	if (eGetCurrentViewMode() == EVIEWMODE_TWOH && !in_front_end)
		car_pixel_size = (int)((double)car_pixel_size * *(float*)_CarTwoPlayerLODFactor);
	if (car_pixel_size < view->PixelMinSize && view->ID != EVIEW_SHADOWMATTE && view->ID != EVIEW_ENVMAP0F) return false;
	if (!*(int*)_DrawCars) return true;

	bVector3* camera_position = (bVector3*)((BYTE*)view->pCamera + 0x40); // Camera::GetPosition
	bool is_traffic_car = car_type_info && car_type_info->UsageType == CAR_USAGE_TYPE_TRAFFIC;

	DWORD* light_context = (DWORD*)eFrameMalloc(LIGHT_CONTEXT_SIZE);
	bMatrix4* local_world = eFrameMallocMatrix(1);
	bMatrix4* cpy_local_world = eFrameMallocMatrix(1);
	bMatrix4* biased_local_world = eFrameMallocMatrix(1);
	bMatrix4* biased_identity = eFrameMallocMatrix(1);
	if (!light_context || !local_world || !cpy_local_world || !biased_local_world || !biased_identity) return false;

	bCopy(local_world, body_matrix);
	eMulMatrix(local_world, (bMatrix4*)_CarScaleMatrix, local_world);
	local_world->v3 = bVector4(position.x, position.y, position.z, 1.0f);
	if (!eView_GetVisibleState(view, &car_render_info->AABBMin, &car_render_info->AABBMax, local_world)) return false;

	bVector4 camera_world_position(camera_position->x, camera_position->y, camera_position->z, 1.0f);

	// Lighting
	if (*(int*)_PrintQueryLightMat) *(int*)_PrintLightQuery = 1;
	bCopy(cpy_local_world, body_matrix);
	cpy_local_world->v3 = bVector4(position.x, position.y, position.z, 1.0f);
	alignas(16) DWORD base_light_context[LIGHT_CONTEXT_SIZE / 4];
	elResetLightContext(base_light_context);
	elSetupLights(base_light_context, CarRenderInfo_GetShaperLights(), &position, nullptr, (bMatrix4*)_hack_man_matrix, view);
	elCloneLightContext_Game(light_context, cpy_local_world, (bMatrix4*)_hack_man_matrix, &camera_world_position, view, base_light_context);
	car_render_info->CarFrame = *(unsigned int*)_eFrameCounter;
	if (*(int*)_PrintQueryLightMat) *(int*)_PrintLightQuery = 0;

	if (!DisableTextureReplacement) CarRenderInfo_UpdateLightStateTextures(car_render_info, nullptr);
	else CarRenderInfo_UpdateLightStateTextures_Game(car_render_info);

	unsigned int disable_env_flag = (!*(int*)_EnableEnvMap || (float)car_pixel_size < *(float*)_DisableEnvMapSize) ? 1 : 0;

	float* lod_swap_sizes = (float*)_CarBodyLodSwapSize;
	if (is_traffic_car || car_render_info->mMinLodLevel == CARPART_LOD_C)
	{
		if (is_traffic_car) extra_render_flags = 0x80000;
		lod_swap_sizes = (float*)_TrafficCarBodyLodSwapSize;
	}
	int lod_index = 0;
	while (lod_index < 4 && (float)car_pixel_size < lod_swap_sizes[lod_index]) lod_index++;

	int min_lod = car_render_info->mMinLodLevel;
	int max_lod = car_render_info->mMaxLodLevel;
	int car_body_lod = min(max_lod, lod_index + min_lod);
	int car_tire_lod = min(max_lod, lod_index + min_lod);
	int force_car_lod = *(int*)_ForceCarLOD;
	int force_tire_lod = *(int*)_ForceTireLOD;
	if (force_car_lod != CARPART_LOD_OFF) car_body_lod = min(max(force_car_lod, min_lod), max_lod);
	if (force_tire_lod != CARPART_LOD_OFF) car_tire_lod = min(max(force_tire_lod, min_lod), max_lod);
	if (car_body_lod == CARPART_LOD_OFF && car_tire_lod == CARPART_LOD_OFF) return false;

	RideInfo* ride_info = car_render_info->pRideInfo;
	if (ride_info && (*(CarTypeInfo**)_CarTypeInfoArray)[ride_info->Type].UsageType != CAR_USAGE_TYPE_RACING)
	{
		extra_render_flags |= 0x800;
		if (nis_exists) extra_render_flags |= 0x80000;
	}

	// Don't draw the car the camera is inside of
	bMatrix4 world_local;
	bVector3 camera_eye_in_car_space;
	bInvertMatrix(&world_local, local_world);
	bMulMatrix(&camera_eye_in_car_space, &world_local, camera_position);
	float distance_to_camera = bDistBetween(camera_position, (bVector3*)&local_world->v3);
	if (car_body_lod == CARPART_LOD_A && distance_to_camera < 4.0f && view->ID == EVIEW_PLAYER1 && !nis_exists)
	{
		camera_eye_in_car_space.z += 0.5f;
		if (bBoundingBoxIsInside(&car_render_info->AABBMin, &car_render_info->AABBMax, &camera_eye_in_car_space, 0.0f)) return false;
		camera_eye_in_car_space.z -= 0.5f;
	}

	if (car_render_info->mFlashing && car_render_info->mFlashInterval > 0.0f) return true;

	bCopy(biased_local_world, local_world);
	bCopy_Position(biased_identity, (bMatrix4*)_eMathIdentityMatrix, &position);
	if (!reflexion)
	{
		biased_local_world->v3.z += fCarFudgeElevation;
		float bias = (distance_to_camera - fCarFudgeBias) / distance_to_camera;
		if (in_front_end) eView_BiasMatrixForZSorting(view, biased_local_world, bias);
		eView_BiasMatrixForZSorting(view, biased_identity, bias);

		bMatrix4 pre_translate;
		CarRenderInfo_IdentityMatrix(&pre_translate);
		pre_translate.v3 = bVector4(-position.x, -position.y, -position.z, 1.0f);
		eMulMatrix(biased_identity, &pre_translate, biased_identity);
	}

	unsigned short tangR = car_render_info->mSteeringR;
	unsigned short tangL = car_render_info->mSteeringL;
	if (tangR > 0x8000) tangR = -tangR;
	if (tangL > 0x8000) tangL = -tangL;
	unsigned short steer_angle = tangR > tangL ? car_render_info->mSteeringR : car_render_info->mSteeringL;
	CarPartCuller_CullParts(&car_render_info->TheCarPartCuller, &camera_eye_in_car_space, steer_angle);

	// Shadow (PC: the ambient shadow only, in the player's view)
	if (*(int*)_DrawCarShadow && !reflexion && view->ID == EVIEW_PLAYER1)
	{
		if (!DisableNeon) CarRenderInfo_DrawAmbientShadow_Hook(car_render_info, nullptr, (int)view, (float*)&position, shadow_scale, (float*)local_world, (float*)&world_local, (float*)biased_identity);
		else CarRenderInfo_DrawAmbientShadow_Game(car_render_info, (int)view, (float*)&position, shadow_scale, (float*)local_world, (float*)&world_local, (float*)biased_identity);
	}

	unsigned int body_render_flags = (racing && view->ID != EVIEW_PLAYER1_RVM) ? 0x8000 : 0;
	unsigned int body_flags = disable_env_flag | extra_render_flags | body_render_flags;

	// Cars using their damage slots for customization draw every slot as a normal part, even if they got a damage behaviour (vanilla car list)
	IVehiclePartDamageBehaviour* damage_behaviour = CarConfigs[ride_info->Type].CarRenderInfo.UseDamageSlotsForCustomization ? 0 : car_render_info->mDamageBehaviour;
	if (damage_behaviour)
	{
		if ((view->ID == EVIEW_PLAYER1 || view->ID == EVIEW_PLAYER2) && *(float*)_WorldTimeElapsed > 0.0f)
			IVehiclePartDamageBehaviour_Update(damage_behaviour, biased_local_world);
		else
			IVehiclePartDamageBehaviour_Pose(damage_behaviour, biased_local_world);
	}

	if (car_type_info && car_type_info->UsageType == CAR_USAGE_TYPE_COP) view->NumCopsInView++;

	eLightMaterial* light_material_carskin = car_render_info->LightMaterial_CarSkin;
	eLightMaterial* light_material_spoiler = car_render_info->LightMaterial_Spoiler ? car_render_info->LightMaterial_Spoiler : light_material_carskin;
	eLightMaterial* light_material_roof = car_render_info->LightMaterial_Roof ? car_render_info->LightMaterial_Roof : light_material_carskin;
	eLightMaterial* light_material_tint = car_render_info->LightMaterial_WindowTint;

	// Body parts
	for (int slot = 0; slot < CARSLOTID_MODEL_NUM; slot++)
	{
		bMatrix4* finalmat = (bMatrix4*)eFrameMalloc(sizeof(bMatrix4));
		if (!finalmat) continue;
		*finalmat = *biased_local_world;

		CarPartModel* part_model = &car_render_info->mCarPartModels[slot][0][car_body_lod];
		eModel* model = CarPartModel_GetModel(part_model);
		if (!model || CarPartModel_IsHidden(part_model)) continue;

		switch (slot)
		{
		case CARSLOTID_FRONT_BRAKE:
		case CARSLOTID_REAR_BRAKE:
		case CARSLOTID_SPOILER:
		case CARSLOTID_ROOF:
		case CARSLOTID_FRONT_WHEEL:
		case CARSLOTID_REAR_WHEEL:
		case CARSLOTID_SPINNER:
		case CARSLOTID_LICENSE_PLATE:
			continue; // Drawn further down

		case CARSLOTID_LEFT_SIDE_MIRROR:
		case CARSLOTID_RIGHT_SIDE_MIRROR:
			if (!reflexion)
			{
				// Falls around the middle of the mirror model when broken (SideMirrorsFall)
				eSolid* solid = model->Solid;
				bVector3 pivot = solid ? bVector3((solid->AABBMinX + solid->AABBMaxX) * 0.5f, (solid->AABBMinY + solid->AABBMaxY) * 0.5f, (solid->AABBMinZ + solid->AABBMaxZ) * 0.5f) : bVector3();
				bMatrix4* mirror_local_world = CarFallingParts_GetMatrix(car_render_info, slot == CARSLOTID_LEFT_SIDE_MIRROR ? FALLING_SIDE_MIRROR_LEFT : FALLING_SIDE_MIRROR_RIGHT, nullptr, pivot, biased_local_world);
				if (!mirror_local_world) continue;

				CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_CARSKIN, car_render_info->LightMaterial_CarSkin);
				eViewPlatInterface_Render(view, model, mirror_local_world, light_context, body_flags, 0);
			}
			continue;

		case CARSLOTID_DAMAGE_FRONT_WINDOW:
		case CARSLOTID_DAMAGE_REAR_LEFT_WINDOW:
		case CARSLOTID_DAMAGE_FRONT_LEFT_WINDOW:
		case CARSLOTID_DAMAGE_FRONT_RIGHT_WINDOW:
		case CARSLOTID_DAMAGE_REAR_RIGHT_WINDOW:
		case CARSLOTID_FRONT_LEFT_WINDOW:
		case CARSLOTID_FRONT_RIGHT_WINDOW:
		case CARSLOTID_FRONT_WINDOW:
		case CARSLOTID_REAR_LEFT_WINDOW:
		case CARSLOTID_REAR_RIGHT_WINDOW:
		case CARSLOTID_REAR_WINDOW:
			if (!*(int*)_AlphaWritesEnabled) continue;
			break;
		}

		int draw_part = ride_info->mPartsEnabled[slot];
		eLightMaterial* light_material = light_material_carskin;
		if (CarRenderInfo_IsCarbonPart(car_render_info, slot)) light_material = car_render_info->LightMaterial_Carbon; // CarbonHood, and any other IsCarbonFibreSlot part

		switch (slot)
		{
		case CARSLOTID_HOOD:
			draw_part &= 1;
			break;

		case CARSLOTID_DAMAGE_LEFT_DOOR:
		case CARSLOTID_DAMAGE_LEFT_REAR_DOOR:
		case CARSLOTID_DAMAGE_RIGHT_DOOR:
		case CARSLOTID_DAMAGE_RIGHT_REAR_DOOR:
			if (IsNISCar(ride_info->Type)) CarRenderInfo_GetNISCopCarDoorMatrix(finalmat, slot, biased_local_world);
			break;

		case CARSLOTID_DRIVER:
			draw_part &= 1;
			if (in_front_end) draw_part = 0;
			if (IsNISCar(ride_info->Type)) draw_part &= *(int*)_NISCopCarDriverVisible;
			else draw_part &= *(int*)_NISRaceDriverVisible;
			break;

		default:
			draw_part &= 1;
			break;
		}

		if (!draw_part) continue;

		CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_CARSKIN, light_material);
		CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_WINDSHIELD, light_material_tint);

		if (!damage_behaviour || slot == CARSLOTID_DRIVER)
		{
			CarRenderInfo_RenderPart(car_render_info, view, part_model, finalmat, light_context, body_flags);
		}
		else if (slot <= CARSLOTID_BODY)
		{
			*finalmat = *IVehiclePartDamageBehaviour_GetPartMatrix(damage_behaviour, slot);
			if (!IVehiclePartDamageBehaviour_IsPartHidden(damage_behaviour, slot))
				CarRenderInfo_RenderPart(car_render_info, view, part_model, finalmat, light_context, body_flags);
		}
	}

	// License plates, on their position markers (CarLicensePlates_Update)
	// The original renderer draws the CARFXPOS_LICENSE_PLATE_REAR effect positions only, which frontend cars don't have
	// Drawn on every LOD with the best one loaded (LOD A), where the game stops at mMaxLicenseLodLevel
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	eModel* plate_model = CarPartModel_GetModel(&car_render_info->mCarPartModels[CARSLOTID_LICENSE_PLATE][0][min_lod]);
	if (extra && plate_model)
	{
		// FRONT/REAR_LICENSE_PLATE markers are turned like the game's effect positions are.
		// The markers of the plates baked into the meshes (LICENSEPLATE) are in car axes already, X into the car, Y across, Z up,
		// as the plate model is (facing -X, hanging below its origin): it's centred on them instead.
		bMatrix4 local_rot;
		CarRenderInfo_IdentityMatrix(&local_rot);
		eRotateY(&local_rot, &local_rot, 0x4000);

		eSolid* plate_solid = plate_model->Solid;
		float plate_center_y = plate_solid ? (plate_solid->AABBMinY + plate_solid->AABBMaxY) * 0.5f : 0.0f;
		float plate_center_z = plate_solid ? (plate_solid->AABBMinZ + plate_solid->AABBMaxZ) * 0.5f : 0.0f;

		for (int side = 0; side < 2; side++)
		{
			for (int i = 0; i < extra->NumLicensePlateMarkers[side]; i++)
			{
				ePositionMarker* marker = extra->LicensePlateMarkers[side][i];
				bMatrix4 plate_in_car;
				if (marker->NameHash == CT_bStringHash("LICENSEPLATE"))
				{
					plate_in_car = marker->Matrix;
					plate_in_car.v3.x -= plate_in_car.v1.x * plate_center_y + plate_in_car.v2.x * plate_center_z;
					plate_in_car.v3.y -= plate_in_car.v1.y * plate_center_y + plate_in_car.v2.y * plate_center_z;
					plate_in_car.v3.z -= plate_in_car.v1.z * plate_center_y + plate_in_car.v2.z * plate_center_z;
				}
				else eMulMatrix(&plate_in_car, &local_rot, &marker->Matrix);

				// Falls around its marker when broken (LicensePlatesFall)
				bVector3 pivot(marker->Matrix.v3.x, marker->Matrix.v3.y, marker->Matrix.v3.z);
				bMatrix4* part_local_world = CarFallingParts_GetMatrix(car_render_info, side == 0 ? FALLING_LICENSE_PLATE_FRONT : FALLING_LICENSE_PLATE_REAR, &plate_in_car, pivot, biased_local_world);
				if (!part_local_world) continue;

				eViewPlatInterface_Render(view, plate_model, part_local_world, light_context, body_flags, 0);
			}
		}
	}

	// Spoiler
	if (car_body_lod <= ride_info->mMaxSpoilerLodLevel)
	{
		bMatrix4* spoiler_local_world = eFrameMallocMatrix(1);
		if (spoiler_local_world)
		{
			CarPart* spoiler_part = ride_info->mPartsTable[CARSLOTID_SPOILER];
			if (spoiler_part && CarPart_GetAppliedAttributeIParam(spoiler_part, CT_bStringHash("USEMARKER2"), 0) && car_render_info->SpoilerPositionMarker2)
				car_render_info->SpoilerPositionMarker = car_render_info->SpoilerPositionMarker2;

			eModel* spoiler_model = CarPartModel_GetModel(&car_render_info->mCarPartModels[CARSLOTID_SPOILER][0][car_body_lod]);
			if (spoiler_model)
			{
				bMatrix4* spoiler_matrix = biased_local_world;
				if (car_render_info->SpoilerPositionMarker && spoiler_part && (spoiler_part->GroupNumber_UpgradeLevel >> 5))
				{
					eMulMatrix(spoiler_local_world, &car_render_info->SpoilerPositionMarker->Matrix, biased_local_world);
					spoiler_matrix = spoiler_local_world;
				}
				else if (CarRenderInfo_SpoilerMissesMarker(car_render_info)) spoiler_matrix = nullptr; // [CarRenderInfo] HideNoMarkerSpoiler

				if (spoiler_matrix)
				{
					CarRenderInfo_ReplaceLightMaterial(spoiler_model, STRINGHASH_CARSKIN, light_material_spoiler);
					eViewPlatInterface_Render(view, spoiler_model, spoiler_matrix, light_context, SpoilerUsesBodyRenderFlags ? body_flags : (disable_env_flag | extra_render_flags), 0); // The game leaves body_render_flags out for spoilers
				}
			}
		}
	}

	// Roof scoop
	if (car_body_lod <= ride_info->mMaxRoofScoopLodLevel)
	{
		bMatrix4* roof_local_world = eFrameMallocMatrix(1);
		if (roof_local_world)
		{
			bMatrix4* roof_matrix = biased_local_world;
			if (car_render_info->RoofScoopPositionMarker)
			{
				eMulMatrix(roof_local_world, &car_render_info->RoofScoopPositionMarker->Matrix, biased_local_world);
				roof_matrix = roof_local_world;
			}

			eModel* roof_scoop_model = CarPartModel_GetModel(&car_render_info->mCarPartModels[CARSLOTID_ROOF][0][car_body_lod]);
			if (roof_scoop_model && !CarRenderInfo_RoofScoopMissesMarker(car_render_info)) // [CarRenderInfo] HideNoMarkerRoofScoop
			{
				CarRenderInfo_ReplaceLightMaterial(roof_scoop_model, STRINGHASH_CARSKIN, light_material_roof);
				eViewPlatInterface_Render(view, roof_scoop_model, roof_matrix, light_context, body_flags, 0);
			}
		}
	}

	// Wheel placement
	unsigned short wheel_camber_angle[2] = { 0, 0 }; // front, rear
	float wheel_camber_push_down[2] = { 0.0f, 0.0f };
	if (FullWheelCamber || car_body_lod <= CARPART_LOD_B) // The game cambers the wheels at LOD A and B only
	{
		Attrib_Gen_ecar_LayoutStruct* layout = car_render_info->mAttributes.GetLayout();
		for (int end = 0; end < 2; end++)
		{
			float camber = end ? layout->CamberRear : layout->CamberFront;
			if (kit_wheel_modifications) camber = GetCamber(car_render_info, camber, end != 0); // FRONT_CAMBER / REAR_CAMBER
			wheel_camber_angle[end] = (unsigned short)((int)(__int64)(458752.0 * camber) / 360); // bDegToAng(camber * 7)
			wheel_camber_push_down[end] = camber * WheelCamberMaxPushDown;
		}
	}

	float wheel_pivot_trans_amount = *(float*)_WheelPivotTranslationAmount;
	bMatrix4 trans_pivot[4], trans_axle[4], brake_trans_pivot[4];
	for (int wheel = 0; wheel < 4; wheel++)
	{
		int wheel_end = wheel > 1;
		float wheel_width_scale = car_render_info->WheelWidthScales[wheel];
		float wheel_radius_scale = car_render_info->WheelRadiusScales[wheel];
		float yrender_offset = car_render_info->WheelYRenderOffset[wheel];
		float pivot_y = wheel_width_scale * car_render_info->WheelWidths[wheel_end] * wheel_pivot_trans_amount;
		float wheel_brake_marker_y = car_render_info->WheelBrakeMarkerY[wheel_end];

		CarRenderInfo_IdentityMatrix(&trans_pivot[wheel]);
		CarRenderInfo_IdentityMatrix(&trans_axle[wheel]);
		CarRenderInfo_IdentityMatrix(&brake_trans_pivot[wheel]);

		trans_pivot[wheel].v0.x = wheel_radius_scale;
		trans_pivot[wheel].v1.y = wheel_width_scale;
		trans_pivot[wheel].v2.z = wheel_radius_scale;
		trans_pivot[wheel].v3.y = -pivot_y;

		trans_axle[wheel].v3.y = yrender_offset < 0.0f ? -(yrender_offset + pivot_y) : pivot_y - yrender_offset;
		if (wheel_brake_marker_y != 0.0f) brake_trans_pivot[wheel].v3.y = wheel_brake_marker_y * wheel_width_scale - pivot_y;
		trans_axle[wheel].v3.z -= wheel_camber_push_down[wheel_end];

		tire_matrices[wheel].v3.y = 0.0f;
		brake_matrices[wheel].v3.y = 0.0f;
	}

	// Tires (FL, FR, RR, RL)
	int tire_visible[4] = { 0, 0, 0, 0 };
	DWORD* tire_light_context = nullptr;
	auto clone_tire_light_context = (kit_wheel_modifications && ScalingLightFix) ? elCloneLightContext : elCloneLightContext_Game;

	if (!IsHeli(ride_info->Type) && ride_info->mPartsEnabled[CARSLOTID_FRONT_WHEEL] && car_body_lod <= ride_info->mMaxTireLodLevel)
	{
		bMatrix4* tire_local_world = eFrameMallocMatrix(4);
		float extra_rear_tire_offset = kit_wheel_modifications
			? *Attrib_Gen_ecar_ExtraRearTireOffset_Hook(car_render_info, nullptr) // EXTRA_REAR_TIRE_OFFSET
			: *Attrib_Gen_ecar_ExtraRearTireOffset(&car_render_info->mAttributes);
		bMatrix4* extra_tire_local_world = extra_rear_tire_offset != 0.0f ? eFrameMallocMatrix(2) : nullptr;
		tire_light_context = (DWORD*)eFrameMalloc(4 * LIGHT_CONTEXT_SIZE);

		if (tire_local_world && tire_light_context)
		{
			for (int wheel = 0; wheel < 4; wheel++)
				tire_visible[wheel] = car_render_info->TheCarPartCuller.CarPartInfoTable[CULLABLE_CAR_PART_TIRE_FL + wheel].IsVisible;

			int tire_lod = min(car_tire_lod, ride_info->mMaxTireLodLevel);
			CarPartModel* front_tire_model = &car_render_info->mCarPartModels[CARSLOTID_FRONT_WHEEL][0][tire_lod];
			CarPartModel* rear_tire_model = &car_render_info->mCarPartModels[CARSLOTID_REAR_WHEEL][0][tire_lod];

			eLightMaterial* light_material_rim = car_render_info->LightMaterial_WheelRim;
			for (CarPartModel* tire_model : { front_tire_model, rear_tire_model }) // The game paints the front rim twice and never the rear one
			{
				eModel* model = CarPartModel_GetModel(tire_model);
				if (light_material_rim)
				{
					CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGSILVER, light_material_rim);
					CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGCHROME, light_material_rim);
					CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGGUNMETAL, light_material_rim);
				}
				else if (UnpaintedRimsUseStockMaterials) // Rim models are shared between cars, so an unpainted rim would keep the last car's paint
				{
					CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGSILVER, CarRenderInfo_GetStockLightMaterial(STRINGHASH_MAGSILVER));
					CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGCHROME, CarRenderInfo_GetStockLightMaterial(STRINGHASH_MAGCHROME));
					CarRenderInfo_ReplaceLightMaterial(model, STRINGHASH_MAGGUNMETAL, CarRenderInfo_GetStockLightMaterial(STRINGHASH_MAGGUNMETAL));
				}
			}

			bMatrix4* left_tire_flip = (bMatrix4*)_LeftTireRotateZMatrix;
			unsigned int extra_mirror_flag = 0;
			// With MirrorLeftTireTreads, left wheels are always flipped and their tread is fixed with textures instead,
			// so mMirrorLeftWheels (set from minus spoke counts) is ignored here. The original renderer still reads it.
			if (car_render_info->mMirrorLeftWheels && !MirrorLeftTireTreads)
			{
				left_tire_flip = (bMatrix4*)_LeftTireMirrorMatrix;
				extra_mirror_flag = 0x40000;
			}

			bMatrix4 wobble_matrix;
			if (car_render_info->mWheelWobbleEnabled[0] || car_render_info->mWheelWobbleEnabled[1] || car_render_info->mWheelWobbleEnabled[2] || car_render_info->mWheelWobbleEnabled[3])
			{
				CarRenderInfo_IdentityMatrix(&wobble_matrix);
				eRotateX(&wobble_matrix, &wobble_matrix, 0x4FA);
			}

			for (int wheel = 0; wheel < 4; wheel++)
			{
				if (!tire_visible[wheel]) continue;

				bool left = wheel == 0 || wheel == 3;
				bool rear = wheel > 1;
				unsigned short camber_angle = wheel_camber_angle[rear];
				bMatrix4 tire_matrix_for_camber;
				bMatrix4* starting_tire_matrix = CarRenderInfo_CamberWheelMatrix(&tire_matrix_for_camber, &tire_matrices[wheel], left ? camber_angle : (unsigned short)-camber_angle);

				bMatrix4 tire;
				if (left) eMulMatrix(&tire, &trans_pivot[wheel], left_tire_flip);
				else tire = trans_pivot[wheel];
				if (car_render_info->mWheelWobbleEnabled[wheel]) eMulMatrix(&tire, &tire, &wobble_matrix);
				eMulMatrix(&tire, &tire, starting_tire_matrix);
				eMulMatrix(&tire, &tire, &trans_axle[wheel]);
				eMulMatrix(&tire_local_world[wheel], &tire, biased_local_world);

				DWORD* tire_context = tire_light_context + wheel * (LIGHT_CONTEXT_SIZE / 4);
				clone_tire_light_context(tire_context, &tire_local_world[wheel], (bMatrix4*)_hack_man_matrix, &camera_world_position, view, base_light_context);

				CarPartModel* tire_model = rear ? rear_tire_model : front_tire_model;
				if (!NoEdgeOnTireLOD && rear && !in_front_end && !nis_exists && tire_lod == min_lod && TireFace(&tire_local_world[wheel], view) < *(float*)_FaceCos && min_lod + CARPART_LOD_B <= max_lod)
					tire_model = &car_render_info->mCarPartModels[CARSLOTID_REAR_WHEEL][0][min_lod + CARPART_LOD_B]; // Rear tires seen edge on

				unsigned int tire_flags = disable_env_flag | extra_render_flags | body_render_flags | (left ? extra_mirror_flag : 0);
				RenderingLeftTire = MirrorLeftTireTreads && left;
				RearRimDrawState rear_rim_state;
				if (rear) CarRenderInfo_BeginRearRimDraw(&rear_rim_state, car_render_info, tire_model); // Rear rim paint
				CarRenderInfo_RenderPart(car_render_info, view, tire_model, &tire_local_world[wheel], tire_context, tire_flags);

				if (rear && extra_tire_local_world)
				{
					tire.v3.x += extra_rear_tire_offset;
					eMulMatrix(&extra_tire_local_world[wheel - 2], &tire, biased_local_world);
					CarRenderInfo_RenderPart(car_render_info, view, tire_model, &extra_tire_local_world[wheel - 2], tire_context, tire_flags);
				}
				if (rear) CarRenderInfo_EndRearRimDraw(&rear_rim_state);
				RenderingLeftTire = 0;
			}
		}
	}

	// Brakes (FL, FR, RR, RL)
	if (car_body_lod <= ride_info->mMaxBrakeLodLevel && CarPartModel_GetModel(&car_render_info->mCarPartModels[CARSLOTID_FRONT_BRAKE][0][min_lod]))
	{
		int brake_visible[4];
		for (int wheel = 0; wheel < 4; wheel++)
			brake_visible[wheel] = car_render_info->TheCarPartCuller.CarPartInfoTable[CULLABLE_CAR_PART_BRAKE_FL + wheel].IsVisible;

		if (brake_visible[0] | brake_visible[1] | brake_visible[2] | brake_visible[3])
		{
			bMatrix4* brake_local_world = eFrameMallocMatrix(4);
			DWORD* brake_light_context = (DWORD*)eFrameMalloc(4 * LIGHT_CONTEXT_SIZE);

			if (brake_local_world && brake_light_context)
			{
				eModel* front_brake_model = CarPartModel_GetModel(&car_render_info->mCarPartModels[CARSLOTID_FRONT_BRAKE][0][car_body_lod]);
				eModel* rear_brake_model = CarPartModel_GetModel(&car_render_info->mCarPartModels[CARSLOTID_REAR_BRAKE][0][car_body_lod]);

				eLightMaterial* light_material_caliper = car_render_info->LightMaterial_Caliper;
				if (light_material_caliper)
				{
					for (eModel* brake_model : { front_brake_model, rear_brake_model })
					{
						CarRenderInfo_ReplaceLightMaterial(brake_model, STRINGHASH_CALIPER, light_material_caliper);
						CarRenderInfo_ReplaceLightMaterial(brake_model, STRINGHASH_CALLIPER, light_material_caliper);
					}
				}

				bMatrix4 mirror;
				CarRenderInfo_IdentityMatrix(&mirror);
				mirror.v1.y = -1.0f;

				bool rotating_discs = CarConfigs[ride_info->Type].CarRenderInfo.RotatingBrakeDiscs;
				bMatrix4* rotor_local_world = rotating_discs ? eFrameMallocMatrix(4) : nullptr;
				DWORD* rotor_light_context = rotating_discs ? (DWORD*)eFrameMalloc(4 * LIGHT_CONTEXT_SIZE) : nullptr;
				if (!rotor_local_world || !rotor_light_context) rotating_discs = false;

				for (int wheel = 0; wheel < 4; wheel++)
				{
					if (!brake_visible[wheel]) continue;

					bool left = wheel == 0 || wheel == 3;
					bool rear = wheel > 1;
					unsigned short camber_angle = wheel_camber_angle[rear];
					bMatrix4 brake_matrix_for_camber;
					bMatrix4* starting_brake_matrix = CarRenderInfo_CamberWheelMatrix(&brake_matrix_for_camber, &brake_matrices[wheel], left ? camber_angle : (unsigned short)-camber_angle);

					bMatrix4 brake;
					if (left) eMulMatrix(&brake, &brake_trans_pivot[wheel], &mirror);
					else brake = brake_trans_pivot[wheel];
					eMulMatrix(&brake, &brake, starting_brake_matrix);
					eMulMatrix(&brake, &brake, &trans_axle[wheel]);
					eMulMatrix(&brake_local_world[wheel], &brake, biased_local_world);

					eModel* brake_model = rear ? rear_brake_model : front_brake_model;
					if (!brake_model) continue;

					eModel_AttachReplacementTextureTable(brake_model, left ? car_render_info->BrakeLeftReplacementTextureTable : car_render_info->BrakeRightReplacementTextureTable, 2, 0);

					unsigned int brake_flags = (BrakesFollowEnvMapSwitch ? disable_env_flag : 0) | extra_render_flags | body_render_flags | (left ? 0x40000 : 0); // The game leaves disable_env_flag out for brakes

					// The game lights brakes with their tire's light context while racing. It spins with the tire, and left tires are turned
					// around Z where left brakes are mirrored in Y, so left brakes get their light from the wrong side.
					DWORD* brake_context;
					if (tire_visible[wheel] && racing && !rotating_discs && !BrakesUseOwnLightContext)
					{
						brake_context = tire_light_context + wheel * (LIGHT_CONTEXT_SIZE / 4);
					}
					else
					{
						brake_context = brake_light_context + wheel * (LIGHT_CONTEXT_SIZE / 4);
						elCloneLightContext_Game(brake_context, &brake_local_world[wheel], (bMatrix4*)_hack_man_matrix, &camera_world_position, view, base_light_context);
					}

					if (kit_wheel_modifications) CarRenderInfo_AdjustBrakeScale(car_render_info, (D3DXMATRIX*)&brake_local_world[wheel], wheel); // Scale brakes with rims

					if (!rotating_discs)
					{
						eViewPlatInterface_Render(view, brake_model, &brake_local_world[wheel], brake_context, brake_flags, 0);
						continue;
					}

					// Caliper: everything but the rotor, on the brake matrix
					CurrentBrakeRenderPass = BRAKE_RENDER_PASS_CALIPER;
					eViewPlatInterface_Render(view, brake_model, &brake_local_world[wheel], brake_context, brake_flags, 0);

					// Rotor: built like the brake but from the tire matrix, which is the brake matrix with the wheel's spin
					bMatrix4 rotor_matrix_for_camber;
					bMatrix4* starting_rotor_matrix = CarRenderInfo_CamberWheelMatrix(&rotor_matrix_for_camber, &tire_matrices[wheel], left ? camber_angle : (unsigned short)-camber_angle);

					bMatrix4 rotor;
					if (left) eMulMatrix(&rotor, &brake_trans_pivot[wheel], &mirror);
					else rotor = brake_trans_pivot[wheel];
					eMulMatrix(&rotor, &rotor, starting_rotor_matrix);
					eMulMatrix(&rotor, &rotor, &trans_axle[wheel]);
					eMulMatrix(&rotor_local_world[wheel], &rotor, biased_local_world);

					DWORD* rotor_context = rotor_light_context + wheel * (LIGHT_CONTEXT_SIZE / 4);
					elCloneLightContext_Game(rotor_context, &rotor_local_world[wheel], (bMatrix4*)_hack_man_matrix, &camera_world_position, view, base_light_context);

					if (kit_wheel_modifications) CarRenderInfo_AdjustBrakeScale(car_render_info, (D3DXMATRIX*)&rotor_local_world[wheel], wheel); // Scale brakes with rims

					CurrentBrakeRenderPass = BRAKE_RENDER_PASS_ROTOR;
					eViewPlatInterface_Render(view, brake_model, &rotor_local_world[wheel], rotor_context, brake_flags, 0);
					CurrentBrakeRenderPass = BRAKE_RENDER_PASS_ALL;
				}
			}
		}
	}

	return true;
}
