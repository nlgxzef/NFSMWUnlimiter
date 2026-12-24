#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

unsigned int __fastcall RideInfo_SetPart(RideInfo* rideInfo, void* EDX_Unused, int CarSlotID, CarPart* ThePart, bool UpdateEnabled)
{
	unsigned int PreviousPart;
	unsigned int KitNumber;
	unsigned int KitNameHash;
	unsigned int PartHash;
	CarPart* RearWheelPart;
	char KitName[64];
	char PartName[255];

	switch (CarSlotID)
	{
	case CARSLOTID_BASE: // BASE
		if (!ThePart)
		{
			InvalidBasePart:
			rideInfo->mPartsTable[CARSLOTID_FRONT_LEFT_WINDOW] = 0;
			rideInfo->mPartsTable[CARSLOTID_FRONT_RIGHT_WINDOW] = 0;
			rideInfo->mPartsTable[CARSLOTID_FRONT_WINDOW] = 0;
			rideInfo->mPartsTable[CARSLOTID_REAR_LEFT_WINDOW] = 0;
			rideInfo->mPartsTable[CARSLOTID_REAR_RIGHT_WINDOW] = 0;
			rideInfo->mPartsTable[CARSLOTID_REAR_WINDOW] = 0;
			rideInfo->mPartsTable[CARSLOTID_DECAL_FRONT_WINDOW] = 0;
			rideInfo->mPartsTable[CARSLOTID_DECAL_REAR_WINDOW] = 0;

			goto SetSinglePart;
		}
		
		// Apply glass and decal parts according to the base style
		sprintf(KitName, "%s_", GetCarTypeName(rideInfo->Type));
		KitNameHash = bStringHash(KitName);
		PartHash = bStringHash2((char*)"BASE", KitNameHash);

		if (ThePart->PartNameHash == PartHash)
		{
			// do nothing
		}
		else
		{
			for (int i = 0; i <= 99; i++)
			{
				sprintf(KitName, "%s_STYLE%02d_", GetCarTypeName(rideInfo->Type), i);
				KitNameHash = bStringHash(KitName);
				PartHash = bStringHash2((char*)"BASE", KitNameHash);
				if (ThePart->PartNameHash == PartHash)
				{
					break;
				}
				if (i == 99) goto InvalidBasePart;
			}
		}
		
		rideInfo->mPartsTable[CARSLOTID_FRONT_LEFT_WINDOW] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_FRONT_LEFT_WINDOW, bStringHash2((char*)"FRONT_LEFT_WINDOW", KitNameHash), 0, -1);
		rideInfo->mPartsTable[CARSLOTID_FRONT_RIGHT_WINDOW] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_FRONT_RIGHT_WINDOW, bStringHash2((char*)"FRONT_RIGHT_WINDOW", KitNameHash), 0, -1);
		rideInfo->mPartsTable[CARSLOTID_FRONT_WINDOW] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_FRONT_WINDOW, bStringHash2((char*)"FRONT_WINDOW", KitNameHash), 0, -1);
		rideInfo->mPartsTable[CARSLOTID_REAR_LEFT_WINDOW] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_REAR_LEFT_WINDOW, bStringHash2((char*)"REAR_LEFT_WINDOW", KitNameHash), 0, -1);
		rideInfo->mPartsTable[CARSLOTID_REAR_RIGHT_WINDOW] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_REAR_RIGHT_WINDOW, bStringHash2((char*)"REAR_RIGHT_WINDOW", KitNameHash), 0, -1);
		rideInfo->mPartsTable[CARSLOTID_REAR_WINDOW] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_REAR_WINDOW, bStringHash2((char*)"REAR_WINDOW", KitNameHash), 0, -1);
		rideInfo->mPartsTable[CARSLOTID_DECAL_FRONT_WINDOW] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DECAL_FRONT_WINDOW, bStringHash2((char*)"DECAL_FRONT_WINDOW_WIDE_MEDIUM", KitNameHash), 0, -1);
		rideInfo->mPartsTable[CARSLOTID_DECAL_REAR_WINDOW] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DECAL_REAR_WINDOW, bStringHash2((char*)"DECAL_REAR_WINDOW_WIDE_MEDIUM", KitNameHash), 0, -1);

		goto SetSinglePart;

	case CARSLOTID_BODY: // BODY
		if (!ThePart)
		{
			rideInfo->mPartsTable[CARSLOTID_DAMAGE0_FRONT] = 0; // DAMAGE0_FRONT
			rideInfo->mPartsTable[CARSLOTID_DAMAGE0_FRONTLEFT] = 0; // DAMAGE0_FRONTLEFT
			rideInfo->mPartsTable[CARSLOTID_DAMAGE0_FRONTRIGHT] = 0; // DAMAGE0_FRONTRIGHT
			rideInfo->mPartsTable[CARSLOTID_DAMAGE0_REAR] = 0; // DAMAGE0_REAR
			rideInfo->mPartsTable[CARSLOTID_DAMAGE0_REARLEFT] = 0; // DAMAGE0_REARLEFT
			rideInfo->mPartsTable[CARSLOTID_DAMAGE0_REARRIGHT] = 0; // DAMAGE0_REARRIGHT
			rideInfo->mPartsTable[CARSLOTID_DECAL_LEFT_DOOR] = 0; // DECAL_LEFT_DOOR_RECT_MEDIUM
			rideInfo->mPartsTable[CARSLOTID_DECAL_RIGHT_DOOR] = 0; // DECAL_RIGHT_DOOR_RECT_MEDIUM
			rideInfo->mPartsTable[CARSLOTID_DECAL_LEFT_QUARTER] = 0; // DECAL_LEFT_QUARTER_RECT_MEDIUM
			rideInfo->mPartsTable[CARSLOTID_DECAL_RIGHT_QUARTER] = 0; // DECAL_RIGHT_QUARTER_RECT_MEDIUM

			goto SetSinglePart;
		}
		KitNumber = CarPart_GetAppliedAttributeIParam(ThePart, CT_bStringHash("KITNUMBER"), 0);
		
		// Apply damage and decal parts according to the kit number
		sprintf(KitName, "%s_KIT%02d_", GetCarTypeName(rideInfo->Type), KitNumber);
		KitNameHash = bStringHash(KitName);
		rideInfo->mPartsTable[CARSLOTID_DAMAGE0_FRONT] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DAMAGE0_FRONT, bStringHash2((char*)"DAMAGE0_FRONT", KitNameHash), 0, -1); // DAMAGE0_FRONT
		rideInfo->mPartsTable[CARSLOTID_DAMAGE0_FRONTLEFT] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DAMAGE0_FRONTLEFT, bStringHash2((char*)"DAMAGE0_FRONTLEFT", KitNameHash), 0, -1); // DAMAGE0_FRONTLEFT
		rideInfo->mPartsTable[CARSLOTID_DAMAGE0_FRONTRIGHT] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DAMAGE0_FRONTRIGHT, bStringHash2((char*)"DAMAGE0_FRONTRIGHT", KitNameHash), 0, -1); // DAMAGE0_FRONTRIGHT
		rideInfo->mPartsTable[CARSLOTID_DAMAGE0_REAR] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DAMAGE0_REAR, bStringHash2((char*)"DAMAGE0_REAR", KitNameHash), 0, -1); // DAMAGE0_REAR
		rideInfo->mPartsTable[CARSLOTID_DAMAGE0_REARLEFT] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DAMAGE0_REARLEFT, bStringHash2((char*)"DAMAGE0_REARLEFT", KitNameHash), 0, -1); // DAMAGE0_REARLEFT
		rideInfo->mPartsTable[CARSLOTID_DAMAGE0_REARRIGHT] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DAMAGE0_REARRIGHT, bStringHash2((char*)"DAMAGE0_REARRIGHT", KitNameHash), 0, -1); // DAMAGE0_REARRIGHT
		rideInfo->mPartsTable[CARSLOTID_DECAL_LEFT_DOOR] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DECAL_LEFT_DOOR, bStringHash2((char*)"DECAL_LEFT_DOOR_RECT_MEDIUM", KitNameHash), 0, -1); // DECAL_LEFT_DOOR_RECT_MEDIUM
		rideInfo->mPartsTable[CARSLOTID_DECAL_RIGHT_DOOR] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DECAL_RIGHT_DOOR, bStringHash2((char*)"DECAL_RIGHT_DOOR_RECT_MEDIUM", KitNameHash), 0, -1); // DECAL_RIGHT_DOOR_RECT_MEDIUM
		rideInfo->mPartsTable[CARSLOTID_DECAL_LEFT_QUARTER] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DECAL_LEFT_QUARTER, bStringHash2((char*)"DECAL_LEFT_QUARTER_RECT_MEDIUM", KitNameHash), 0, -1); // DECAL_LEFT_QUARTER_RECT_MEDIUM
		rideInfo->mPartsTable[CARSLOTID_DECAL_RIGHT_QUARTER] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_DECAL_RIGHT_QUARTER, bStringHash2((char*)"DECAL_RIGHT_QUARTER_RECT_MEDIUM", KitNameHash), 0, -1); // DECAL_RIGHT_QUARTER_RECT_MEDIUM
		
		goto SetSinglePart;

	case CARSLOTID_FRONT_BRAKE: // FRONT_BRAKE
		if (!ThePart)
		{
		InvalidBrakePart:
			rideInfo->mPartsTable[CARSLOTID_REAR_BRAKE] = 0; // REAR_BRAKE

			goto SetSinglePart;
		}

		// Apply rear brake according to the front brake style
		sprintf(KitName, "%s_", GetCarTypeName(rideInfo->Type));
		KitNameHash = bStringHash(KitName);
		PartHash = bStringHash2((char*)"FRONT_BRAKE", KitNameHash);

		if (ThePart->PartNameHash == PartHash)
		{
			// do nothing
		}
		else
		{
			for (int i = 0; i <= 99; i++)
			{
				sprintf(KitName, "%s_STYLE%02d_", GetCarTypeName(rideInfo->Type), i);
				KitNameHash = bStringHash(KitName);
				PartHash = bStringHash2((char*)"FRONT_BRAKE", KitNameHash);
				if (ThePart->PartNameHash == PartHash)
				{
					break;
				}
				if (i == 99) goto GlobalBrakePart;
			}
		}

		rideInfo->mPartsTable[CARSLOTID_REAR_BRAKE] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_REAR_BRAKE, bStringHash2((char*)"REAR_BRAKE", KitNameHash), 0, -1);
		goto SetSinglePart;

		// Global (BRAKES)
	GlobalBrakePart:
		PartHash = CT_bStringHash("BRAKE_KIT00");
		if (ThePart->PartNameHash == PartHash)
		{
			// Do nothing
		}
		else
		{
			for (int i = 0; i <= 99; i++)
			{
				sprintf(KitName, "BRAKE_STYLE%02d", i);
				PartHash = bStringHash(KitName);
				if (ThePart->PartNameHash == PartHash)
				{
					break;
				}
				if (i == 99) goto InvalidBrakePart;
			}
		}

		rideInfo->mPartsTable[CARSLOTID_REAR_BRAKE] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_FRONT_BRAKE, PartHash, 0, -1);
		goto SetSinglePart;

	case CARSLOTID_LEFT_BRAKELIGHT: // LEFT_BRAKELIGHT
		if (!ThePart)
		{
		InvalidBrakelightPart:
			rideInfo->mPartsTable[CARSLOTID_LEFT_BRAKELIGHT_GLASS] = 0; // LEFT_BRAKELIGHT_GLASS
			rideInfo->mPartsTable[CARSLOTID_RIGHT_BRAKELIGHT] = 0; // RIGHT_BRAKELIGHT
			rideInfo->mPartsTable[CARSLOTID_RIGHT_BRAKELIGHT_GLASS] = 0; // RIGHT_BRAKELIGHT_GLASS

			goto SetSinglePart;
		}

		// Apply glass and decal parts according to the base style
		sprintf(KitName, "%s_", GetCarTypeName(rideInfo->Type));
		KitNameHash = bStringHash(KitName);
		PartHash = bStringHash2((char*)"LEFT_BRAKELIGHT", KitNameHash);

		if (ThePart->PartNameHash == PartHash)
		{
			// do nothing
		}
		else
		{
			for (int i = 0; i <= 99; i++)
			{
				sprintf(KitName, "%s_STYLE%02d_", GetCarTypeName(rideInfo->Type), i);
				KitNameHash = bStringHash(KitName);
				PartHash = bStringHash2((char*)"LEFT_BRAKELIGHT", KitNameHash);
				if (ThePart->PartNameHash == PartHash)
				{
					break;
				}
				if (i == 99) goto InvalidBrakelightPart;
			}
		}

		rideInfo->mPartsTable[CARSLOTID_LEFT_BRAKELIGHT_GLASS] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_LEFT_BRAKELIGHT_GLASS, bStringHash2((char*)"LEFT_BRAKELIGHT_GLASS", KitNameHash), 0, -1);
		rideInfo->mPartsTable[CARSLOTID_RIGHT_BRAKELIGHT] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_RIGHT_BRAKELIGHT, bStringHash2((char*)"RIGHT_BRAKELIGHT", KitNameHash), 0, -1);
		rideInfo->mPartsTable[CARSLOTID_RIGHT_BRAKELIGHT_GLASS] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_RIGHT_BRAKELIGHT_GLASS, bStringHash2((char*)"RIGHT_BRAKELIGHT_GLASS", KitNameHash), 0, -1);

		goto SetSinglePart;

	case CARSLOTID_LEFT_HEADLIGHT: // LEFT_HEADLIGHT
		if (!ThePart)
		{
		InvalidHeadlightPart:
			rideInfo->mPartsTable[CARSLOTID_LEFT_HEADLIGHT_GLASS] = 0; // LEFT_HEADLIGHT_GLASS
			rideInfo->mPartsTable[CARSLOTID_RIGHT_HEADLIGHT] = 0; // RIGHT_HEADLIGHT
			rideInfo->mPartsTable[CARSLOTID_RIGHT_HEADLIGHT_GLASS] = 0; // RIGHT_HEADLIGHT_GLASS

			goto SetSinglePart;
		}

		// Apply glass and decal parts according to the base style
		sprintf(KitName, "%s_", GetCarTypeName(rideInfo->Type));
		KitNameHash = bStringHash(KitName);
		PartHash = bStringHash2((char*)"LEFT_HEADLIGHT", KitNameHash);

		if (ThePart->PartNameHash == PartHash)
		{
			// do nothing
		}
		else
		{
			for (int i = 0; i <= 99; i++)
			{
				sprintf(KitName, "%s_STYLE%02d_", GetCarTypeName(rideInfo->Type), i);
				KitNameHash = bStringHash(KitName);
				PartHash = bStringHash2((char*)"LEFT_HEADLIGHT", KitNameHash);
				if (ThePart->PartNameHash == PartHash)
				{
					break;
				}
				if (i == 99) goto InvalidHeadlightPart;
			}
		}

		rideInfo->mPartsTable[CARSLOTID_LEFT_HEADLIGHT_GLASS] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_LEFT_HEADLIGHT_GLASS, bStringHash2((char*)"LEFT_HEADLIGHT_GLASS", KitNameHash), 0, -1);
		rideInfo->mPartsTable[CARSLOTID_RIGHT_HEADLIGHT] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_RIGHT_HEADLIGHT, bStringHash2((char*)"RIGHT_HEADLIGHT", KitNameHash), 0, -1);
		rideInfo->mPartsTable[CARSLOTID_RIGHT_HEADLIGHT_GLASS] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_RIGHT_HEADLIGHT_GLASS, bStringHash2((char*)"RIGHT_HEADLIGHT_GLASS", KitNameHash), 0, -1);
		
		goto SetSinglePart;

	case CARSLOTID_LEFT_SIDE_MIRROR: // LEFT_SIDE_MIRROR
		if (!ThePart)
		{
		InvalidMirrorPart:
			rideInfo->mPartsTable[CARSLOTID_RIGHT_SIDE_MIRROR] = 0; // RIGHT_SIDE_MIRROR

			goto SetSinglePart;
		}

		// Apply glass and decal parts according to the base style
		sprintf(KitName, "%s_", GetCarTypeName(rideInfo->Type));
		KitNameHash = bStringHash(KitName);
		PartHash = bStringHash2((char*)"LEFT_SIDE_MIRROR", KitNameHash);

		if (ThePart->PartNameHash == PartHash)
		{
			// do nothing
		}
		else
		{
			for (int i = 0; i <= 99; i++)
			{
				sprintf(KitName, "%s_STYLE%02d_", GetCarTypeName(rideInfo->Type), i);
				KitNameHash = bStringHash(KitName);
				PartHash = bStringHash2((char*)"LEFT_SIDE_MIRROR", KitNameHash);
				if (ThePart->PartNameHash == PartHash)
				{
					break;
				}
				if (i == 99) goto InvalidMirrorPart;
			}
		}

		rideInfo->mPartsTable[CARSLOTID_RIGHT_SIDE_MIRROR] = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_RIGHT_SIDE_MIRROR, bStringHash2((char*)"RIGHT_SIDE_MIRROR", KitNameHash), 0, -1);

		goto SetSinglePart;

	case CARSLOTID_REAR_WHEEL: // REAR_WHEEL
		if (!ThePart)
		{
			rideInfo->mPartsTable[CARSLOTID_REAR_WHEEL] = 0; // REAR_WHEEL

			goto SetSinglePart;
		}

		// Apply rear wheel according to the front wheel style
		RearWheelPart = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CARSLOTID_REAR_WHEEL, bStringHash2((char*)"_REAR", ThePart->PartNameHash), 0, -1); // If it has rear wheel
		if (RearWheelPart) ThePart = RearWheelPart;

		goto SetSinglePart;

		// BODY
	case CARSLOTID_DAMAGE0_FRONT:
	case CARSLOTID_DAMAGE0_FRONTLEFT:
	case CARSLOTID_DAMAGE0_FRONTRIGHT:
	case CARSLOTID_DAMAGE0_REAR:
	case CARSLOTID_DAMAGE0_REARLEFT:
	case CARSLOTID_DAMAGE0_REARRIGHT:
	case CARSLOTID_DECAL_LEFT_DOOR:
	case CARSLOTID_DECAL_RIGHT_DOOR:
	case CARSLOTID_DECAL_LEFT_QUARTER:
	case CARSLOTID_DECAL_RIGHT_QUARTER:
		// BASE
	case CARSLOTID_FRONT_LEFT_WINDOW:
	case CARSLOTID_FRONT_RIGHT_WINDOW:
	case CARSLOTID_FRONT_WINDOW:
	case CARSLOTID_REAR_LEFT_WINDOW:
	case CARSLOTID_REAR_RIGHT_WINDOW:
	case CARSLOTID_REAR_WINDOW:
	case CARSLOTID_DECAL_FRONT_WINDOW:
	case CARSLOTID_DECAL_REAR_WINDOW:
		// LEFT_HEADLIGHT
	case CARSLOTID_LEFT_HEADLIGHT_GLASS:
	case CARSLOTID_RIGHT_HEADLIGHT:
	case CARSLOTID_RIGHT_HEADLIGHT_GLASS:
		// LEFT_BRAKELIGHT
	case CARSLOTID_LEFT_BRAKELIGHT_GLASS:
	case CARSLOTID_RIGHT_BRAKELIGHT:
	case CARSLOTID_RIGHT_BRAKELIGHT_GLASS:
		// LEFT_SIDE_MIRROR
	case CARSLOTID_RIGHT_SIDE_MIRROR:
		// FRONT_BRAKE
	case CARSLOTID_REAR_BRAKE:
		return (unsigned int)rideInfo->mPartsTable[CarSlotID];

	default:
	SetSinglePart:
		PreviousPart = (unsigned int)rideInfo->mPartsTable[CarSlotID];
		rideInfo->mPartsTable[CarSlotID] = ThePart;
		if (UpdateEnabled)
			RideInfo_UpdatePartsEnabled(rideInfo);
		break;
	}

	return PreviousPart;
}

unsigned int __fastcall RideInfo_SetRandomDecal(RideInfo* rideInfo, void* EDX_Unused, int CarSlotID, int UpgradeLevel)
{
	CarPart* NewPart = 0, * LeftNumberPart = 0;
	int NumCarParts = CarPartDatabase_NewGetNumCarParts(gCarPartDB, rideInfo->Type, CarSlotID, 0, UpgradeLevel);
	int rnd, ctr;
	DWORD BrandNameHash;
	bool IsNumberLeft = false, IsNumberRight = false;

	if (NumCarParts)
	{
		rnd = bRandom(NumCarParts) + 1;
		if (rnd > 0)
		{
			for (ctr = rnd; ctr; --ctr)
			{
				NewPart = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CarSlotID, 0, NewPart, UpgradeLevel);
			}
		}

		if (NewPart)
		{
			BrandNameHash = CarPart_GetBrandName(NewPart);
			if (BrandNameHash == CT_bStringHash("NUMBER_LEFT")) IsNumberLeft = true;
			if (BrandNameHash == CT_bStringHash("NUMBER_RIGHT")) IsNumberRight = true;

			if (!IsNumberLeft && !IsNumberRight) return RideInfo_SetPart(rideInfo, EDX_Unused, CarSlotID, NewPart, 1);
		}
	}

	return 0;
}

unsigned int __fastcall RideInfo_SetRandomNumber(RideInfo* rideInfo, void* EDX_Unused, int CarSlotID, int UpgradeLevel)
{
	char bufL[32];
	char bufR[32];
	int RndNum;
	CarPart* NewPart;
	CarPart* LeftNumberPart;

	switch (CarSlotID)
	{
		case CARSLOTID_DECAL_LEFT_DOOR_TEX6:
			RndNum = bRandom(10);
			sprintf(bufL, "NUMBER_LEFT_%d", RndNum);
			NewPart = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CarSlotID, bStringHash(bufL), 0, -1);
			if (NewPart) return RideInfo_SetPart(rideInfo, EDX_Unused, CarSlotID, NewPart, 1);
			return 0;
			break;

		case CARSLOTID_DECAL_LEFT_DOOR_TEX7:
			LeftNumberPart = RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX6);
			if (LeftNumberPart)
			{
				RndNum = bRandom(10);
				sprintf(bufR, "NUMBER_RIGHT_%d", RndNum);
				NewPart = CarPartDatabase_NewGetCarPart(gCarPartDB, rideInfo->Type, CarSlotID, bStringHash(bufR), 0, -1);
				if (NewPart) return RideInfo_SetPart(rideInfo, EDX_Unused, CarSlotID, NewPart, 1);
				else RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX6, 0, 1);
			}
			else
			{
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX6, 0, 1);
			}
			return RideInfo_SetPart(rideInfo, EDX_Unused, CarSlotID, 0, 1);
			break;

		case CARSLOTID_DECAL_RIGHT_DOOR_TEX6:
			return RideInfo_SetPart(rideInfo, EDX_Unused, CarSlotID, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX6), 1);
			break;

		case CARSLOTID_DECAL_RIGHT_DOOR_TEX7:
			return RideInfo_SetPart(rideInfo, EDX_Unused, CarSlotID, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX7), 1);
			break;
	}
	return 0;
}

DWORD __fastcall RideInfo_GetStockPartNameHash(RideInfo* rideInfo, void* EDX_Unused, int CarSlotID)
{
	return CarConfigs[rideInfo->Type].StockParts.CustomStockParts 
		? CarConfigs[rideInfo->Type].StockParts.Parts[CarSlotID] 
		: -1;
}

void __fastcall RideInfo_SetStockParts(RideInfo* TheRideInfo, void* EDX_Unused)
{
	DWORD PartNameHash; // eax MAPDST
	CarPart* TheCarPart; // eax MAPDST
	int VinylColorSlotID; // edi
	DWORD* VinylColorRef; // ebx
	int NumVinylLayers; // ebp
	DWORD DefaultVinylColors[4]; // [esp+8h] [ebp-18h] BYREF

	int CarType = TheRideInfo->Type;

	DefaultVinylColors[0] = CT_bStringHash("VINYL_L1_COLOR01"); // 255, 255, 255, 100
	DefaultVinylColors[1] = CT_bStringHash("VINYL_L1_COLOR03"); // 255, 251, 224, 100
	DefaultVinylColors[2] = CT_bStringHash("VINYL_L1_COLOR61"); // VINYL_L2_COLOR11 (129, 130, 120, 100) Doesn't exist in vanilla game
	DefaultVinylColors[3] = CT_bStringHash("VINYL_L1_COLOR01"); // 255, 255, 255, 100

	for (int CarSlotID = 0; CarSlotID < NumCarSlots; ++CarSlotID)
	{
		// (!Helicopter || != ATTACHMENT6) && (!VINYL_LAYER0) && (< VINYL_LAYER0 || > DECAL_RIGHT_QUARTER_TEX7)
		if ((!IsHeli(CarType) || CarSlotID != CARSLOTID_ATTACHMENT6) && (CarSlotID != CARSLOTID_VINYL_LAYER0) && (CarSlotID < CARSLOTID_VINYL_LAYER0 || CarSlotID > CARSLOTID_DECAL_RIGHT_QUARTER_TEX7))
		{
			switch (CarSlotID)
			{
			case CARSLOTID_BASE_PAINT:
				PartNameHash = CarTypeInfoArray[CarType].DefaultBasePaint;
				TheCarPart = CarPartDatabase_NewGetCarPart(gCarPartDB, CarType, CarSlotID, PartNameHash, 0, -1);
				if (TheCarPart) RideInfo_SetPart(TheRideInfo, EDX_Unused, CarSlotID, TheCarPart, 1);
				else // If the paint is invalid
				{
					PartNameHash = CT_bStringHash("GLOSS_L1_COLOR01");
					TheCarPart = CarPartDatabase_NewGetCarPart(gCarPartDB, CarType, CarSlotID, PartNameHash, 0, -1);
					if (TheCarPart) RideInfo_SetPart(TheRideInfo, EDX_Unused, CarSlotID, TheCarPart, 1);
				}
				break;

			case CARSLOTID_ROOF:
				PartNameHash = CT_bStringHash("ROOF_STYLE00");
				goto ApplyPart;
				break;
				/*
			case CARSLOTID_UL_TIRE_TEXTURE: // HEADLIGHT (Tires)
				PartNameHash = bStringHash("TIRE_STYLE01");
				goto ApplyPart;
				break;*/

			case CARSLOTID_UL_NEON: //Neon
				PartNameHash = CT_bStringHash("NEON_NONE");
				goto ApplyPart;
				break;

			case CARSLOTID_HUD_BACKING_COLOUR:
			case CARSLOTID_HUD_NEEDLE_COLOUR:
				PartNameHash = CT_bStringHash("ORANGE");
					goto ApplyPart;
					break;

			case CARSLOTID_HUD_CHARACTER_COLOUR:
				PartNameHash = CT_bStringHash("WHITE");

			ApplyPart:
				TheCarPart = CarPartDatabase_NewGetCarPart(gCarPartDB, CarType, CarSlotID, PartNameHash, 0, -1);
				if (TheCarPart) RideInfo_SetPart(TheRideInfo, EDX_Unused, CarSlotID, TheCarPart, 1);
				else RideInfo_SetUpgradePart(TheRideInfo, CarSlotID, 0);
				break;

			default: // Apply the first available part with upgrade level 0
				RideInfo_SetUpgradePart(TheRideInfo, CarSlotID, 0);
				break;
			}
		}
		// else: No need to assign, RideInfo inits them with 0

		// Check if ini has a custom stock part
		PartNameHash = RideInfo_GetStockPartNameHash(TheRideInfo, EDX_Unused, CarSlotID);
		if (PartNameHash != -1) // apply the part
		{
			TheCarPart = CarPartDatabase_NewGetCarPart(gCarPartDB, CarType, CarSlotID, PartNameHash, 0, -1);
			if (TheCarPart) RideInfo_SetPart(TheRideInfo, EDX_Unused, CarSlotID, TheCarPart, 1);
			else RideInfo_SetUpgradePart(TheRideInfo, CarSlotID, 0);
		}
	}

	VinylColorSlotID = CARSLOTID_VINYL_COLOUR0_0;
	VinylColorRef = DefaultVinylColors;
	NumVinylLayers = 4;
	do
	{
		PartNameHash = RideInfo_GetStockPartNameHash(TheRideInfo, EDX_Unused, VinylColorSlotID);
		if (PartNameHash == -1)
		{
			TheCarPart = CarPartDatabase_NewGetCarPart(gCarPartDB, CarType, VinylColorSlotID, *VinylColorRef, 0, -1);
			RideInfo_SetPart(TheRideInfo, EDX_Unused, VinylColorSlotID, TheCarPart, 1);
		}
		++VinylColorRef;
		++VinylColorSlotID;
		--NumVinylLayers;
	} while (NumVinylLayers);
}

void __fastcall RideInfo_SetRandomParts(RideInfo* rideInfo, void* EDX_Unused)
{
	int CustomizationLevel;
	int CarTypeID = rideInfo->Type;

	// Set all parts as stock first
	RideInfo_SetStockParts(rideInfo, EDX_Unused);

	// Non-racing car types (cops, traffic etc.) stay stock, also when they race (GRacerInfo::CreateVehicle rolls parts for every racer without a preset ride), unless their config sets CustomRandomParts
	// Random rims on them weren't drawn
	if (!IsRacer(CarTypeID) && !CarConfigs[CarTypeID].RandomParts.CustomRandomParts) return;

	// If HPC is present, only randomize the car paint
	if (HPCCompatibility)
	{
		RideInfo_SetRandomPart(rideInfo, CARSLOTID_BASE_PAINT, -1); // BASE_PAINT
		return;
	}

	// Flip coins
	int RandomRearRimProbability = bRandom(100);
	int NumbersProbability = bRandom(100);

	// Get num attachments
	int NumAttachments = CarConfigs[CarTypeID].Parts.Attachments;

	int CustomRandomParts = CarConfigs[CarTypeID].RandomParts.CustomRandomParts;
	bool DoVanillaRandomization = false;
	switch (CustomRandomParts)
	{
	case 1: // Skip vanilla randomization
		break;
	default:
		DoVanillaRandomization = true;
		break;
	}

	if (DoVanillaRandomization)
	{
		// Check the customization level for vanilla randomization
		int ForceCustomizationLevel = CarConfigs[CarTypeID].RandomParts.ForceCustomizationLevel;

		// -2 = Random customization level
		// -1 = Nothing
		// 0 = Body, Spoiler, Rims and Paint (Carbon)
		// 1 = Paint and Vinyls
		// 2 = (Level 1) + Body, Spoiler, Rims, Window Tint, Roof Scoops, Hood
		// 3 = (Level 2) + Unlimiter stuff
		// 4 = (Level 3) + Decals
		if (ForceCustomizationLevel == -2) CustomizationLevel = bRandom(5);
		else CustomizationLevel = ForceCustomizationLevel;

		bool NeedsStockBodyParts = ForceStockPartsOnAddOnOpponents && (DWORD)rideInfo->Type >= 84; // Keep BODY, SPOILER, HOOD and ROOF stock

		switch (CustomizationLevel)
		{
		case 4:
			// Decals
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX0, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX1, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX2, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX3, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX4, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX5, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX6, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX7, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX0, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX1, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX2, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX3, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX4, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX5, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX6, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX7, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX0, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX1, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX2, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX3, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX4, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX5, -1);
			if (NumbersProbability < CarConfigs[rideInfo->Type].RandomParts.NumbersProbability)
			{
				RideInfo_SetRandomNumber(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX6, -1);
				RideInfo_SetRandomNumber(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX7, -1);
				RideInfo_SetRandomNumber(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX6, -1);
				RideInfo_SetRandomNumber(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX7, -1);
			}
			if (CarConfigs[rideInfo->Type].RandomParts.MatchSideDecals)
			{
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX0, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX0), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX1, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX1), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX2, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX2), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX3, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX3), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX4, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX4), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX5, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX5), 1);
			}
			else
			{
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX0, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX1, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX2, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX3, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX4, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX5, -1);
			}
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX0, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX1, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX2, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX3, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX4, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX5, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX6, -1);
			RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX7, -1);
			if (CarConfigs[rideInfo->Type].RandomParts.MatchSideDecals)
			{
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX0, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX0), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX1, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX1), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX2, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX2), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX3, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX3), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX4, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX4), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX5, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX5), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX6, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX6), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX7, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX7), 1);
			}
			else
			{
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX0, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX1, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX2, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX3, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX4, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX5, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX6, -1);
				RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX7, -1);
			}

			// Gauges
			if (CarConfigs[CarTypeID].Visual.CustomGauges)
			{
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_CUSTOM_HUD, -1);
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_HUD_BACKING_COLOUR, -1);
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_HUD_NEEDLE_COLOUR, -1);
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_HUD_CHARACTER_COLOUR, -1);
			}

		case 3:
			// Unlimiter parts
			if (CarConfigs[CarTypeID].Parts.RoofScoops) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ROOF, -1);
			if (CarConfigs[CarTypeID].Parts.Interior) RideInfo_SetRandomPart(rideInfo, CARSLOTID_INTERIOR, -1);
			if (CarConfigs[CarTypeID].Parts.Roof) RideInfo_SetRandomPart(rideInfo, CARSLOTID_BASE, -1);
			if (CarConfigs[CarTypeID].Parts.Brakes) RideInfo_SetRandomPart(rideInfo, CARSLOTID_FRONT_BRAKE, -1);
			if (CarConfigs[CarTypeID].Parts.Headlights) RideInfo_SetRandomPart(rideInfo, CARSLOTID_LEFT_HEADLIGHT, -1);
			if (CarConfigs[CarTypeID].Parts.Taillights) RideInfo_SetRandomPart(rideInfo, CARSLOTID_LEFT_BRAKELIGHT, -1);
			if (CarConfigs[CarTypeID].Parts.Mirrors) RideInfo_SetRandomPart(rideInfo, CARSLOTID_LEFT_SIDE_MIRROR, -1);

			for (int i = 0; i < NumAttachments; i++)
			{
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_ATTACHMENT0 + i, -1);
			}

			if (CarConfigs[CarTypeID].Visual.Driver) RideInfo_SetRandomPart(rideInfo, CARSLOTID_DRIVER, -1);
			if (CarConfigs[CarTypeID].Visual.LicensePlate) RideInfo_SetRandomPart(rideInfo, CARSLOTID_LICENSE_PLATE, -1);
			if (CarConfigs[CarTypeID].Visual.Tires) RideInfo_SetRandomPart(rideInfo, CARSLOTID_UL_TIRE_TEXTURE, -1); // Tires
			if (CarConfigs[CarTypeID].Visual.Neon) RideInfo_SetRandomPart(rideInfo, CARSLOTID_UL_NEON, -1); // Neon

		case 2:
			// Body parts
			if (!NeedsStockBodyParts)
			{
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_BODY, -1);
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_SPOILER, -1);
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_ROOF, -1);
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_HOOD, -1);
			}
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_FRONT_WHEEL, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_PAINT_RIM, -1);
			if (RandomRearRimProbability < CarConfigs[rideInfo->Type].RandomParts.RandomRearRimProbability)
			{
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_REAR_WHEEL, -1);
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_UL_PAINT_RIM_REAR, -1);
			}
			else
			{ 
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_REAR_WHEEL, RideInfo_GetPart(rideInfo, CARSLOTID_FRONT_WHEEL), 1); 
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_UL_PAINT_RIM_REAR, RideInfo_GetPart(rideInfo, CARSLOTID_PAINT_RIM), 1);
			}
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_WINDOW_TINT, -1);

		case 1:
			// Paint and vinyls
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_BASE_PAINT, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_VINYL_LAYER0, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_VINYL_COLOUR0_0, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_VINYL_COLOUR0_1, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_VINYL_COLOUR0_2, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_VINYL_COLOUR0_3, -1);
			break;
		case 0:
		default:
			// Pretty much Carbon.
			if (!NeedsStockBodyParts)
			{
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_BODY, -1);
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_SPOILER, -1);
			}
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_BASE_PAINT, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_FRONT_WHEEL, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_PAINT_RIM, -1);
			if (RandomRearRimProbability < CarConfigs[rideInfo->Type].RandomParts.RandomRearRimProbability)
			{
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_REAR_WHEEL, -1);
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_UL_PAINT_RIM_REAR, -1);
			}
			else
			{
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_REAR_WHEEL, RideInfo_GetPart(rideInfo, CARSLOTID_FRONT_WHEEL), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_UL_PAINT_RIM_REAR, RideInfo_GetPart(rideInfo, CARSLOTID_PAINT_RIM), 1);
			}
			
			break;
		case -1:
			// Nothing. Bone stock.
			break;
		}
	}
	
	if (CustomRandomParts)
	{
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_BODY]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_BODY, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_SPOILER]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_SPOILER, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_PAINT_RIM]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_PAINT_RIM, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_FRONT_WHEEL])
		{
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_FRONT_WHEEL, -1);
			if (CarConfigs[rideInfo->Type].RandomParts.Parts[CARSLOTID_REAR_WHEEL] && RandomRearRimProbability < CarConfigs[rideInfo->Type].RandomParts.RandomRearRimProbability)
			{
				RideInfo_SetRandomPart(rideInfo, CARSLOTID_REAR_WHEEL, -1);
				
				if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_UL_PAINT_RIM_REAR]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_UL_PAINT_RIM_REAR, -1);
				else RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_UL_PAINT_RIM_REAR, RideInfo_GetPart(rideInfo, CARSLOTID_PAINT_RIM), 1);
			}
			else
			{
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_REAR_WHEEL, RideInfo_GetPart(rideInfo, CARSLOTID_FRONT_WHEEL), 1);
				RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_UL_PAINT_RIM_REAR, RideInfo_GetPart(rideInfo, CARSLOTID_PAINT_RIM), 1);
			}
		}
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_HOOD]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_HOOD, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_ROOF]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ROOF, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_INTERIOR]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_INTERIOR, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_BASE]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_BASE, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_FRONT_BRAKE]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_FRONT_BRAKE, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_LEFT_HEADLIGHT]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_LEFT_HEADLIGHT, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_LEFT_BRAKELIGHT]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_LEFT_BRAKELIGHT, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_LEFT_SIDE_MIRROR]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_LEFT_SIDE_MIRROR, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_ATTACHMENT0]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ATTACHMENT0, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_ATTACHMENT1]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ATTACHMENT1, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_ATTACHMENT2]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ATTACHMENT2, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_ATTACHMENT3]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ATTACHMENT3, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_ATTACHMENT4]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ATTACHMENT4, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_ATTACHMENT5]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ATTACHMENT5, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_ATTACHMENT6]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ATTACHMENT6, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_ATTACHMENT7]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ATTACHMENT7, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_ATTACHMENT8]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ATTACHMENT8, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_ATTACHMENT9]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_ATTACHMENT9, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_BASE_PAINT]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_BASE_PAINT, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_VINYL_LAYER0])
		{
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_VINYL_LAYER0, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_VINYL_COLOUR0_0, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_VINYL_COLOUR0_1, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_VINYL_COLOUR0_2, -1);
			RideInfo_SetRandomPart(rideInfo, CARSLOTID_VINYL_COLOUR0_3, -1);
		}
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_WINDOW_TINT]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_WINDOW_TINT, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX0]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX0, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX1]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX1, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX2]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX2, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX3]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX3, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX4]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX4, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX5]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX5, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX6]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX6, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX7]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_FRONT_WINDOW_TEX7, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX0]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX0, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX1]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX1, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX2]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX2, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX3]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX3, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX4]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX4, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX5]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX5, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX6]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX6, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX7]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_REAR_WINDOW_TEX7, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX0]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX0, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX1]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX1, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX2]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX2, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX3]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX3, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX4]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX4, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX5]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX5, -1);
		if (NumbersProbability < CarConfigs[rideInfo->Type].RandomParts.NumbersProbability)
		{
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX6]) RideInfo_SetRandomNumber(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX6, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX7]) RideInfo_SetRandomNumber(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_DOOR_TEX7, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX6]) RideInfo_SetRandomNumber(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX6, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX7]) RideInfo_SetRandomNumber(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX7, -1);
		}
		if (CarConfigs[rideInfo->Type].RandomParts.MatchSideDecals)
		{
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX0, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX0), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX1, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX1), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX2, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX2), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX3, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX3), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX4, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX4), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX5, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_DOOR_TEX5), 1);
		}
		else
		{
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX0]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX0, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX1]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX1, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX2]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX2, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX3]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX3, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX4]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX4, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX5]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_DOOR_TEX5, -1);
		}
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX0]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX0, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX1]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX1, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX2]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX2, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX3]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX3, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX4]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX4, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX5]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX5, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX6]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX6, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX7]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_LEFT_QUARTER_TEX7, -1);
		if (CarConfigs[rideInfo->Type].RandomParts.MatchSideDecals)
		{
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX0, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX0), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX1, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX1), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX2, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX2), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX3, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX3), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX4, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX4), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX5, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX5), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX6, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX6), 1);
			RideInfo_SetPart(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX7, RideInfo_GetPart(rideInfo, CARSLOTID_DECAL_LEFT_QUARTER_TEX7), 1);
		}
		else
		{
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX0]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX0, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX1]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX1, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX2]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX2, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX3]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX3, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX4]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX4, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX5]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX5, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX6]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX6, -1);
			if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX7]) RideInfo_SetRandomDecal(rideInfo, EDX_Unused, CARSLOTID_DECAL_RIGHT_QUARTER_TEX7, -1);
		}
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_CUSTOM_HUD]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_CUSTOM_HUD, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_HUD_BACKING_COLOUR]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_HUD_BACKING_COLOUR, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_HUD_NEEDLE_COLOUR]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_HUD_NEEDLE_COLOUR, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_HUD_CHARACTER_COLOUR]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_HUD_CHARACTER_COLOUR, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_DRIVER]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_DRIVER, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_LICENSE_PLATE]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_LICENSE_PLATE, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_UL_TIRE_TEXTURE]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_UL_TIRE_TEXTURE, -1);
		if (CarConfigs[CarTypeID].RandomParts.Parts[CARSLOTID_UL_NEON]) RideInfo_SetRandomPart(rideInfo, CARSLOTID_UL_NEON, -1);
	}
}

CarPart* RideInfo_TrafficRandomPaint = nullptr; // Last paint rolled by RideInfo_SetStockParts_Traffic, read by the traffic paint trace

void __fastcall RideInfo_SetStockParts_Traffic(RideInfo* TheRideInfo, void* EDX_Unused)
{
	RideInfo_SetStockParts_Game(TheRideInfo);

	int CarTypeID = TheRideInfo->Type;

	if (ShouldRandomizeInTraffic(CarTypeID) && TheRideInfo->mMyCarRenderUsage == 4)
	{
		RideInfo_SetRandomPart(TheRideInfo, CARSLOTID_BASE_PAINT, -1); // BASE_PAINT

		RideInfo_TrafficRandomPaint = RideInfo_GetPart(TheRideInfo, CARSLOTID_BASE_PAINT);
	}
}

void __fastcall RideInfo_SetCompositeNameHash(RideInfo* rideInfo, void* EDX_Unused, int id)
{
	DWORD result; // eax
	char CompNameBuf[64]; // [esp+Ch] [ebp-40h] BYREF

	if (id < 1 || id > CarSkinCount)
	{
		rideInfo->SkinType = 0;
	}
	else
	{
		rideInfo->SkinType = 1;
	}
	sprintf(CompNameBuf, "DUMMY_SKIN%d", id);
	rideInfo->mCompositeSkinHash = IsSkinnable(rideInfo->Type) ? bStringHash(CompNameBuf) : 0;
	sprintf(CompNameBuf, "DUMMY_WHEEL%d", id);
	rideInfo->mCompositeWheelHash = bStringHash(CompNameBuf);
	sprintf(CompNameBuf, "DUMMY_SPINNER%d", id);
	result = bStringHash(CompNameBuf);
	rideInfo->mCompositeSpinnerHash = result;
}