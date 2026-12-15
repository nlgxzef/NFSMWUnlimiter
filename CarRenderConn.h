#include "stdio.h"
#include "InGameFunctions.h"

// 0x7471AD
void __declspec(naked) CarRenderConn_UpdateRenderMatrix_RideHeightCodeCave()
{
	_asm
	{
		pushad
		mov eax, dword ptr ds: [eax]Attrib_Gen_ecar_LayoutStruct.RideHeight
		push eax // original
		mov esi, dword ptr ds : [esi]VehicleRenderConn.mRenderInfo // CarRenderConn (VehicleRenderConn base at 0)
		push esi // render info
		call GetRideHeight

		popad
		push 0x007471B3
		retn
	}
}

// 0x746F33
void __declspec(naked) CarRenderConn_UpdateTires_DoSkidsCodeCave()
{
	_asm
	{
		mov edx, edi // CarRenderConn
		call TireState_DoSkids_Hook // fastcall
		push 0x0746F38
		retn
	}
}

// 0x74717A
void __declspec(naked) CarRenderConn_UpdateRenderMatrix_ExtraPitchCodeCave()
{
	_asm
	{
		pushad
		mov eax, dword ptr ds : [eax]
		push eax // original
		mov esi, dword ptr ds : [esi]VehicleRenderConn.mRenderInfo // CarRenderConn (VehicleRenderConn base at 0)
		push esi // render info
		call CarRenderInfo_GetExtraPitch

		popad
		mov eax, dword ptr ds: [esi + 0x1C] // CarRenderConn->mAttributes.mLayoutPtr (inherited member: not reachable by inline-asm member syntax)
		push 0x74717F
		retn
	}
}

CarRenderConn* __fastcall CarRenderConn_OnLoaded(CarRenderConn* carRenderConn, void* EDX_Unused, CarRenderInfo* carRenderInfo)
{
	CarRenderConn_OnLoaded_Game(carRenderConn, carRenderInfo);

	if (carRenderInfo)
	{
		for (int WheelID = 0; WheelID < 4; WheelID++)
		{
			bVector4 TireOffsets = CarRenderInfo_GetTireOffset(carRenderInfo, 0, WheelID); // Get wheel offsets

			// Write new offsets into CarRenderConn
			carRenderConn->mTirePositions[WheelID].y = TireOffsets.y;
		}
	}

	return carRenderConn;
}