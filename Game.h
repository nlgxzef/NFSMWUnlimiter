#pragma once
#include "stdio.h"
#include "InGameTypes.h"
#include "InGameFunctions.h"
#include "FrontEndRenderingCar.h"
#include "CwoeeModLoader.h"

void __fastcall CarRenderInfo_RenderFlaresOnCar(CarRenderInfo* carRenderInfo, void* EDX_Unused, eView* view, bVector3* position, bMatrix4* body_matrix, int force_light_state, int reflection, int renderFlareFlags);
float CarRenderInfo_GetReflectionOffset(CarRenderInfo* carRenderInfo, float original);

typedef int (*LoaderCarInfo_t)(bChunk*);
LoaderCarInfo_t LoaderCarInfo_Game = (LoaderCarInfo_t)0x756A90;
static injector::hook_back<LoaderCarInfo_t> hb_LoaderCarInfo;

int LoaderCarInfo_Hook(bChunk* chunk)
{
	int result = hb_LoaderCarInfo.fun(chunk);

	if (result)
	{
		switch (chunk->ID)
		{
		case BCHUNK_SPEED_CARTYPEINFO_TABLE: // Unlimiter stuff Part 1
			CarCount = CwoeeModLoader::GetNumCarTypeInfos(); // Chloe Mod Loader compatibility
			if (CarCount != 0)
			{
				CarArraySize = CarCount * SingleCarTypeInfoBlockSize;
			}
			else
			{
				CarArraySize = chunk->GetAlignedSize(0x10);
				CarCount = CarArraySize / SingleCarTypeInfoBlockSize;
			}

			CarTypeInfoArray = *(CarTypeInfo**)_CarTypeInfoArray;

			// Replacement model if model not found in array
			if (ReplacementCar > CarCount) ReplacementCar = 1;

			// load configs into UnlimiterData structs
			LoadCarConfigs();
			LoadBonusCars();
			LoadCopDestroyedStrings();
			LoadFNGFixes();
			LoadPaintGroups();
			LoadRimBrands();
			LoadVinylGroups();

			// Backup tire angle to use later
			CarSelectTireSteerAngle_Backup = *(float*)_CarSelectTireSteerAngle;

			// Fix quantizers
			injector::WriteMemory<int>(0x9B1334, CarCount, true); // QuantCarType
			injector::WriteMemory<int>(0x9B1338, CarCount + 1, true);
			break;

		case BCHUNK_SPEED_CARPART_PACK_HEADER: // Unlimiter stuff Part 2
			DBCarPart = (CarPartDatabase*)_CarPartDB;
			int CarPartCount = DBCarPart->NumParts;

			if (CarPartCount > 16000)
			{
				// Fix quantizers
				injector::WriteMemory<int>(0x9B1478, CarPartCount, true); // QuantPartIndex
				injector::WriteMemory<int>(0x9B147C, CarPartCount + 1, true);
			}
			break;
		}
	}
	
	return result;
}

static injector::hook_back<void(*)(eView*, int, int)> hb_RenderFEFlares;
void RenderFEFlares(eView* view, int reflection, int renderFlareFlags)
{
	FrontEndRenderingCar* FECar;
	CarRenderInfo* _CarRenderInfo;
	bMatrix4 CarMatrix;
	bVector3 WorldPos;
	float ReflectionOffset;
	bVector3 feposoff = *(bVector3*)_feposoff;
	float ExtraPitch = 0;
	bMatrix4 RotationMatrix;
	int RenderFECarFlares_tmp = RenderFECarFlares;

	if (*(int*)_DrawCars)
	{
		if (*(int*)_DrawLightFlares)
		{
			for (FECar = *(FrontEndRenderingCar**)_FrontEndRenderingCarList;
				FECar != (FrontEndRenderingCar*)_FrontEndRenderingCarList;
				FECar = FECar->GetNext())
			{
				_CarRenderInfo = FECar->RenderInfo;

				if (_CarRenderInfo && FECar->Visible)
				{
					if (ForceLightsOnInFE && (RenderFECarFlares_tmp == -1)) RenderFECarFlares_tmp = 1;
					_CarRenderInfo->mOnLights = 0; // OnLights

					if ((RenderFECarFlares_tmp != -1))
					{
						if (LightTextureSwapInFE)
						{
							if (RenderFECarFlares_tmp & 1) _CarRenderInfo->mOnLights |= 7; // Head
							if (RenderFECarFlares_tmp & 2) _CarRenderInfo->mOnLights |= 56; // Brake
							if (RenderFECarFlares_tmp & 4) _CarRenderInfo->mOnLights |= 192; // Reverse
						}
						
						bCopy(&CarMatrix, &FECar->BodyMatrix);
						WorldPos.x = FECar->Position.x;
						WorldPos.y = FECar->Position.y;
						WorldPos.z = FECar->Position.z;

						if (reflection)
						{
							CarMatrix.v2.x = -CarMatrix.v2.x;
							CarMatrix.v2.y = -CarMatrix.v2.y;
							CarMatrix.v2.z = -CarMatrix.v2.z;

							// Get Reflection offset from ecar
							Attrib_Gen_ecar_LayoutStruct* eCarAttributes = _CarRenderInfo->mAttributes.GetLayout();
							ReflectionOffset = CarRenderInfo_GetReflectionOffset(_CarRenderInfo, eCarAttributes->ReflectionOffset);

							WorldPos.x += feposoff.x + CarMatrix.v2.x * ReflectionOffset;
							WorldPos.y += feposoff.y + CarMatrix.v2.y * ReflectionOffset;
							WorldPos.z += feposoff.z + CarMatrix.v2.z * ReflectionOffset;
						}

						// Apply extra pitch fixup
						bCopy(&CarMatrix, &FECar->BodyMatrix);
						RotationMatrix.v0.x = 1.0f;
						RotationMatrix.v1.y = 1.0f;
						RotationMatrix.v2.z = 1.0f;
						RotationMatrix.v3.w = 1.0f;
						ExtraPitch = FECar->ExtraPitch;
						eRotateY(&RotationMatrix, &RotationMatrix, bDegToShort(ExtraPitch));
						eMulMatrix(&CarMatrix, &RotationMatrix, &CarMatrix);
						CarMatrix.v3.x += CarMatrix.v2.x;
						CarMatrix.v3.y += CarMatrix.v2.y;
						CarMatrix.v3.z += CarMatrix.v2.z;

						// Render
						CarRenderInfo_RenderFlaresOnCar(_CarRenderInfo, 0, view, &WorldPos, &CarMatrix, RenderFECarFlares_tmp, reflection, renderFlareFlags);
					}
				}
			}
		}
	}

	//hb_RenderFEFlares.fun(view, reflection, renderFlareFlags);
}

DWORD GetWheelTextureHash(RideInfo* _RideInfo, int index)
{
	CarPart* RimPart = RideInfo_GetPart(_RideInfo, index == 0 ? CARSLOTID_FRONT_WHEEL : CARSLOTID_REAR_WHEEL);
	if (!RimPart) return 0;

	DWORD TextureHash = CarPart_GetTextureNameHash(RimPart);
	if (TextureHash) return bStringHash2((char*)"_WHEEL", TextureHash);

	return CarConfigs[_RideInfo->Type].Textures.TireInnerMask
		? bStringHash2((char*)"_TIRE", CarPart_GetCarTypeNameHash(RimPart))
		: 0;
}

DWORD GetWheelTextureMaskHash(RideInfo* _RideInfo, int index)
{
	CarPart* RimPart = RideInfo_GetPart(_RideInfo, index == 0 ? CARSLOTID_FRONT_WHEEL : CARSLOTID_REAR_WHEEL);
	if (!RimPart) return 0;

	DWORD TextureHash = CarPart_GetTextureNameHash(RimPart);
	if (TextureHash) return bStringHash2((char*)"_WHEEL_INNER_MASK", TextureHash);
	return CarConfigs[_RideInfo->Type].Textures.TireInnerMask
		? bStringHash2((char*)"_TIRE_INNER_MASK", CarPart_GetCarTypeNameHash(RimPart))
		: 0;
}

void CompositeRim(RideInfo* _RideInfo)
{
	DWORD CompositeWheelHash; // ebx
	DWORD WheelTexHash; // edi
	DWORD TextureNameHash; // eax MAPDST
	DWORD WheelInnerMaskTexHash; // eax

	for (int i = 0; i < 2; i++)
	{
		CompositeWheelHash = (&_RideInfo->mCompositeWheelHash)[i]; // DUMMY_WHEELx, DUMMY_SPINNERx (i = 0: mCompositeWheelHash, i = 1: mCompositeSpinnerHash)
		WheelTexHash = GetWheelTextureHash(_RideInfo, i);
		WheelInnerMaskTexHash = GetWheelTextureMaskHash(_RideInfo, i);
		CompositeWheel(_RideInfo, CompositeWheelHash, WheelTexHash, WheelInnerMaskTexHash, CARSLOTID_PAINT_RIM);
	}
}

static injector::hook_back<int(*)(DWORD*, int, int, RideInfo*)> hb_GetTempCarSkinTextures;
int GetTempCarSkinTextures(DWORD* textures_to_load, int num_textures, int max_textures, RideInfo* ride)
{
	CarPart* VinylPart; // r3
	DWORD VinylLayerHash; // r29
	DWORD VinylLayerMaskHash; // r30
	DWORD WheelTextureHash; // r30
	DWORD WheelTextureMaskHash; // r3
	DWORD SpinnerTextureHash; // r30
	DWORD SpinnerTextureMaskHash; // r3

	// VINYL_LAYER0
	VinylPart = RideInfo_GetPart(ride, CARSLOTID_VINYL_LAYER0);
	if (VinylPart)
	{
		VinylLayerHash = GetVinylLayerHash_Game(ride, 0);
		VinylLayerMaskHash = GetVinylLayerMaskHash_Game(ride, 0);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, VinylLayerHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, VinylLayerMaskHash);
	}

	// FRONT_WHEEL
	WheelTextureHash = GetWheelTextureHash((RideInfo*)ride, 0);
	WheelTextureMaskHash = GetWheelTextureMaskHash((RideInfo*)ride, 0);
	if (WheelTextureHash && WheelTextureMaskHash)
	{
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, WheelTextureHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, WheelTextureMaskHash);
	}

	// REAR_WHEEL
	WheelTextureHash = GetWheelTextureHash((RideInfo*)ride, 1);
	WheelTextureMaskHash = GetWheelTextureMaskHash((RideInfo*)ride, 1);
	if (WheelTextureHash && WheelTextureMaskHash)
	{
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, WheelTextureHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, WheelTextureMaskHash);

		//textures_to_load[180 - 87] = WheelTextureHash; // REAR WHEEL PAINT??
	}

	// SPINNER
	/*
	SpinnerTextureHash = GetSpinnerTextureHash(ride);
	SpinnerTextureMaskHash = GetSpinnerTextureMaskHash(ride);
	if (SpinnerTextureHash && SpinnerTextureMaskHash)
	{
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, SpinnerTextureHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, SpinnerTextureMaskHash);
	}*/

	//
	num_textures = hb_GetTempCarSkinTextures.fun(textures_to_load, num_textures, max_textures, ride);

	return num_textures;
}

DWORD FindScreenInfo(char const* ScreenName, int MenuID)
{
	if (MenuID >= MenuID::Customize_Rims_Min && MenuID <= MenuID::Customize_Rims_Last) // Rims (front)
	{
		return FindScreenInfo_Game("Rims.fng", -1);
	}
	else if (MenuID >= MenuID::Customize_Vinyls_First && MenuID <= MenuID::Customize_Vinyls_Last) // Vinyls
	{
		if (MenuID - MenuID::Customize_Vinyls_First >= VinylGroups.size()) MenuID = MenuID::Customize_Vinyls_AltCam;
		else MenuID = VinylGroups[MenuID - MenuID::Customize_Vinyls_First].UseAltCamera ? MenuID::Customize_Vinyls_AltCam : MenuID::Customize_Vinyls_DefaultCam;
	}

	return FindScreenInfo_Game(ScreenName, MenuID);
}

DWORD FindScreenCameraInfo(DWORD ScreenInfo)
{
	DWORD result = FindScreenCameraInfo_Game(ScreenInfo);

	GarageMainScreen* TheGarageMainScreen = (GarageMainScreen*)GarageMainScreen_GetInstance();
	if (!TheGarageMainScreen) return result;

	int MenuID = TheGarageMainScreen->mCustomizationCategory;

	// Get CarType Info
	FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
	if ((MenuID <= MenuID::Customize_First && MenuID >= MenuID::Customize_Last) || !TheFECarRecord) return result;

	int CarTypeID = FECarRecord_GetType(TheFECarRecord);

	DWORD CustomAngle = 0;
	if (MenuID >= MenuID::Customize_Rims_Min && MenuID <= MenuID::Customize_Rims_Last) // Rims
	{
		if (SeparateRims)
		{
			switch (RimsToCustomize)
			{
			case -1:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRimsBrandRear;
				break;
			case 0:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRimsBrandAll;
				break;
			case 1:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRimsBrand;
				break;
			}
		}
		else
		{
			CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRimsBrand;
		}
	}
	else if (MenuID >= MenuID::Customize_Vinyls_Min && MenuID <= MenuID::Customize_Vinyls_Last) // Vinyls
	{
		CustomAngle = CarConfigs[CarTypeID].Cameras.VisualVinylsGroup;
	}
	else if (MenuID >= MenuID::Customize_Decals_Slot1 && MenuID <= MenuID::Customize_Decals_Slot8) // Decal slots
	{
		switch (*(int*)CustomizeDecals_CurrentDecalLocation) // 0x501 - 0x506
		{
		case MenuID::Customize_Decals_Windshield:
		default:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield1;                          // DECAL_FRONT_WINDOW_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield6;
				break;
			case MenuID::Customize_Decals_Slot7:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield7;
				break;
			case MenuID::Customize_Decals_Slot8:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield8;
				break;
			}
			break;
		case MenuID::Customize_Decals_RearWindow:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow1;                          // DECAL_REAR_WINDOW_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow6;
				break;
			case MenuID::Customize_Decals_Slot7:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow7;
				break;
			case MenuID::Customize_Decals_Slot8:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow8;
				break;
			}
			break;
		case MenuID::Customize_Decals_LeftDoor:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor1;                          // DECAL_LEFT_DOOR_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor6;
				break;
			}
			break;
		case MenuID::Customize_Decals_RightDoor:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor1;                         // DECAL_RIGHT_DOOR_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor6;
				break;
			}
			break;
		case MenuID::Customize_Decals_LeftQuarter:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter1;                          // DECAL_LEFT_QUARTER_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter6;
				break;
			case MenuID::Customize_Decals_Slot7:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter7;
				break;
			case MenuID::Customize_Decals_Slot8:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter8;
				break;
			}
			break;
		case MenuID::Customize_Decals_RightQuarter:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter1;                          // DECAL_RIGHT_QUARTER_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter6;
				break;
			case MenuID::Customize_Decals_Slot7:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter7;
				break;
			case MenuID::Customize_Decals_Slot8:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter8;
				break;
			}
			break;
		}
	}
	else
	{
		switch (MenuID)
		{
			default:
				CustomAngle = FindScreenCameraInfo_Game(ScreenInfo);
			break;
			// Parts sub menus
			case MenuID::Customize_Parts_Bodykits:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsBodyKits;
				break;
			case MenuID::Customize_Parts_Spoilers:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsSpoilers;
				break;
			case MenuID::Customize_Parts_Rims:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRims;
				break;
			case MenuID::Customize_Parts_Hoods:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsHoods;
				break;
			case MenuID::Customize_Parts_RoofScoops:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRoofScoops;
				break;
			case MenuID::Customize_Parts_Interior:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsInterior;
				break;
			case MenuID::Customize_Parts_Roof:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRoof;
				break; 
			case MenuID::Customize_Parts_Brakes:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsBrakes;
				break; 
			case MenuID::Customize_Parts_Headlights:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsHeadlights;
				break;
			case MenuID::Customize_Parts_Taillights:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsTaillights;
				break;
			case MenuID::Customize_Parts_Mirrors:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsMirrors;
				break;
			case MenuID::Customize_Parts_Attachments:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachments;
				break;
			case MenuID::Customize_Parts_Attachment0:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment0;
				break;
			case MenuID::Customize_Parts_Attachment1:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment1;
				break;
			case MenuID::Customize_Parts_Attachment2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment2;
				break;
			case MenuID::Customize_Parts_Attachment3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment3;
				break;
			case MenuID::Customize_Parts_Attachment4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment4;
				break;
			case MenuID::Customize_Parts_Attachment5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment5;
				break;
			case MenuID::Customize_Parts_Attachment6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment6;
				break;
			case MenuID::Customize_Parts_Attachment7:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment7;
				break;
			case MenuID::Customize_Parts_Attachment8:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment8;
				break;
			case MenuID::Customize_Parts_Attachment9:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment9;
				break;
			case MenuID::Customize_Visual_Paint:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualPaint;
				break;
			case MenuID::Customize_Visual_Vinyls:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualVinyls;
				break;
			case MenuID::Customize_Visual_RimPaint:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualRimPaint;
				break;
			case MenuID::Customize_Visual_WindowTint:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualWindowTint;
				break;
			case MenuID::Customize_Visual_Decals:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecals;
				break;
			case MenuID::Customize_Visual_Numbers:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualNumbers;
				break;
			case MenuID::Customize_Visual_CustomGauges:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualCustomGauges;
				break;
			case MenuID::Customize_Visual_Driver:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDriver;
				break;
			case MenuID::Customize_Visual_LicensePlate:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualLicensePlate;
				break;
			case MenuID::Customize_Visual_Tires:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualTires;
				break;
			case MenuID::Customize_Visual_Neon:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualNeon;
				break;
			case MenuID::Customize_Decals_Windshield:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield;
				break;
			case MenuID::Customize_Decals_RearWindow:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow;
				break;
			case MenuID::Customize_Decals_LeftDoor:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor;
				break;
			case MenuID::Customize_Decals_RightDoor:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor;
				break;
			case MenuID::Customize_Decals_LeftQuarter:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter;
				break;
			case MenuID::Customize_Decals_RightQuarter:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter;
				break;
		}
	}

	if (MenuID == MenuID::Customize_Visual_Tires)
	{
		AnimateValue(*(float*)_CarSelectTireSteerAngle, -20.0f, 50.0f * (*(float*)_RealTimeElapsedFrame));
	}
	else
	{
		AnimateValue(*(float*)_CarSelectTireSteerAngle, CarSelectTireSteerAngle_Backup, 50.0f * (*(float*)_RealTimeElapsedFrame));
	}

	if (CustomAngle != 0 && CustomAngle != 0x82FC1624) result = CustomAngle;
	return result;
}

bool CarInfo_IsSkinned_Traffic(int CarTypeID)
{
	if (ShouldRandomizeInTraffic(CarTypeID))
	{
		return 1;
	}

	return CarInfo_IsSkinned_Game(CarTypeID);
}

// ScalingLightFix
// The game turns local_world into its inverse rotation by transposing it (eInvertRotationMatrix), which is only right without scale.
// The tire's scale is its first transform, so each axis row carries its own scale: dividing the rows by their lengths removes it.
// The rows keep their signs, so mirrored left wheels (ecar WheelSpokeCount < 0) stay mirrored. D3DXMatrixDecompose moved the mirror
// into the scale instead, which lit those wheels from the wrong side.
void elCloneLightContext(DWORD* light_context, bMatrix4* local_world, bMatrix4* world_view, bVector4* camera_world_position, eView* view, DWORD* old_context)
{
	bMatrix4 matrix = *local_world;

	for (bVector4* axis : { &matrix.v0, &matrix.v1, &matrix.v2 })
	{
		float length = sqrtf(axis->x * axis->x + axis->y * axis->y + axis->z * axis->z);
		if (length > 0.0f)
		{
			axis->x /= length;
			axis->y /= length;
			axis->z /= length;
		}
	}

	elCloneLightContext_Game(light_context, &matrix, world_view, camera_world_position, view, old_context);
}

void RenderFrontEndCars(eView* view, int reflection)
{
	FrontEndRenderingCar* FECar;
	DWORD* TheFEManager;
	CarRenderInfo* _CarRenderInfo;
	RideInfo* TheRideInfo;
	CarPart* BodyKitCarPart;
	bMatrix4 CarMatrix;
	int MinLOD;
	bVector3 WorldPos;
	float ReflectionOffset;
	bVector3 feposoff = *(bVector3*)_feposoff;
	int mirrored = 0;
	float ExtraPitch = 0;
	bMatrix4 RotationMatrix;

	if (*(bool*)_DrawCars)
	{
		if (!reflection)
		{
			goto LABEL_4;
		}

		TheFEManager = FEManager_Get();
		if (FEManager_GetGarageType(TheFEManager) != 5)
		{
		LABEL_4:

			for (FECar = *(FrontEndRenderingCar**)_FrontEndRenderingCarList;
				FECar != (FrontEndRenderingCar*)_FrontEndRenderingCarList;
				FECar = FECar->GetNext())
			{
				_CarRenderInfo = FECar->RenderInfo;
				if (_CarRenderInfo && FECar->Visible)
				{
					MinLOD = _CarRenderInfo->mMinLodLevel;
					bCopy(&CarMatrix, &FECar->BodyMatrix);
					WorldPos.x = FECar->Position.x;
					WorldPos.y = FECar->Position.y;
					WorldPos.z = FECar->Position.z;

					if (reflection)
					{
						mirrored = 1;
						
						CarMatrix.v2.x = -CarMatrix.v2.x;
						CarMatrix.v2.y = -CarMatrix.v2.y;
						CarMatrix.v2.z = -CarMatrix.v2.z;

						// Get Reflection offset from ecar
						Attrib_Gen_ecar_LayoutStruct* eCarAttributes = _CarRenderInfo->mAttributes.GetLayout();
						ReflectionOffset = CarRenderInfo_GetReflectionOffset(_CarRenderInfo, eCarAttributes->ReflectionOffset);

						WorldPos.x += feposoff.x + CarMatrix.v2.x * ReflectionOffset;
						WorldPos.y += feposoff.y + CarMatrix.v2.y * ReflectionOffset;
						WorldPos.z += feposoff.z + CarMatrix.v2.z * ReflectionOffset;
					}

					// Extra Pitch
					RotationMatrix.v0.x = 1.0f;
					RotationMatrix.v1.y = 1.0f;
					RotationMatrix.v2.z = 1.0f;
					RotationMatrix.v3.w = 1.0f;
					ExtraPitch = FECar->ExtraPitch;
					eRotateY(&RotationMatrix, &RotationMatrix, bDegToShort(ExtraPitch));
					eMulMatrix(&CarMatrix, &RotationMatrix, &CarMatrix);
					CarMatrix.v3.x += CarMatrix.v2.x;
					CarMatrix.v3.y += CarMatrix.v2.y;
					CarMatrix.v3.z += CarMatrix.v2.z;

					CarRenderInfo_Render_Game(_CarRenderInfo, view, &WorldPos, &CarMatrix, FECar->TireMatrices, FECar->BrakeMatrices, FECar->TireMatrices, mirrored, 0, reflection, 1.0f, MinLOD, MinLOD);
				}
			}
		}
	}
}