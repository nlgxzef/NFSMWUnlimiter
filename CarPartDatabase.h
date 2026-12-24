#pragma once

#include "stdio.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"

#include "CarPart.h"
#include "CarPartDatabaseStruct.h"

CarPartDatabase* DBCarPart;

CarPart* __fastcall CarPartDatabase_NewGetCarPart_Hook(CarPartDatabase* CarPartDB, void* EDX_Unused, int car_type, int car_slot_id, DWORD car_part_namehash, CarPart* prev_part, int upg_level)
{
	CarPart* TheCarPart;

	switch (car_slot_id)
	{
	case CARSLOTID_BASE_PAINT:
	case CARSLOTID_PAINT_RIM:
	case CARSLOTID_UL_PAINT_RIM_REAR:
	case CARSLOTID_VINYL_COLOUR0_0:
	case CARSLOTID_VINYL_COLOUR0_1:
	case CARSLOTID_VINYL_COLOUR0_2:
	case CARSLOTID_VINYL_COLOUR0_3:
	case CARSLOTID_HUD_BACKING_COLOUR:
	case CARSLOTID_HUD_CHARACTER_COLOUR:
	case CARSLOTID_HUD_NEEDLE_COLOUR:
		for (int i = 0; i < 4; i++)
		{
			TheCarPart = CarPartDatabase_NewGetCarPart(CarPartDB, car_type, PaintCarSlotIDsToLookFor[i], car_part_namehash, prev_part, upg_level);
			if (TheCarPart) break;
		}
		break;
	default:
		TheCarPart = CarPartDatabase_NewGetCarPart(CarPartDB, car_type, car_slot_id, car_part_namehash, prev_part, upg_level);
		break;
	}

	return TheCarPart;
}