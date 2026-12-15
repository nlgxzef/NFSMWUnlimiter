#pragma once

void __declspec(naked) PVehicle_Resource_ctor_CarCountCodeCave()
{
	__asm
	{
		cmp eax, CarCount
		jnl jump_66910D

		caveexit :
		push 0x6690C0
			retn

			jump_66910D :
		push 0x66910D
			retn
	}
}

void __declspec(naked) sub_7398A0_CarCountCodeCave()
{
	__asm
	{
		cmp ecx, CarCount
		je jump_7398CB

		caveexit :
		push 0x7398AB
			retn

			jump_7398CB :
		push 0x7398CB
			retn
	}
}

void __declspec(naked) GetCarTypeInfoFromHash_CarCountCodeCave()
{
	__asm
	{
		cmp eax, CarCount
		jl jump_739950

		caveexit :
		push 0x739960
			retn

			jump_739950 :
		push 0x739950
			retn
	}
}

void __declspec(naked) sub_7515D0_CarCountCodeCave()
{
	__asm
	{
		cmp eax, CarCount
		jl jump_7515F0

		caveexit :
		push 0x751600
			retn

			jump_7515F0 :
		push 0x7515F0
			retn
	}
}

void __declspec(naked) RideInfo_FillWithPreset_CarCountCodeCave()
{
	__asm
	{
		cmp ecx, CarCount
		jl jump_759908

		caveexit :
		push 0x759918
			retn

			jump_759908 :
		push 0x759908
			retn
	}
}

void __declspec(naked) CarRenderConn_Construct_CarCountCodeCave()
{
	__asm
	{
		cmp esi, CarCount
		jnl jump_75E736

		caveexit :
		push 0x75E6F9
			retn

			jump_75E736 :
		push 0x75E736
			retn
	}
}

void __declspec(naked) HeliRenderConn_Construct_CarCountCodeCave()
{
	__asm
	{
		cmp esi, CarCount
		jnl jump_75E7F6

		caveexit :
		push 0x75E7B9
			retn

			jump_75E7F6 :
		push 0x75E7F6
			retn
	}
}

// 0x7B3877
void __declspec(naked) DebugCarCustomizeScreen_BuildOptionsLists_CarCountCodeCave()
{
	_asm
	{
		cmp ebp, CarArraySize
		mov dword ptr ds: [esp + 0x10], ebp
		jl loc_7B3814

		push 0x7B3883
		retn

		loc_7B3814:
			push 0x7B3814
			retn
	}
}

int __fastcall CarPartDatabase_GetCarType(CarPartDatabase* _CarPartDatabase, void* EDX_Unused, int CarTypeNameHash)
{
	int result = ReplacementCar;

	for (int i = 0; i < CarCount; i++)
	{
		if (CarTypeInfoArray[i].CarTypeNameHash == CarTypeNameHash)
		{
			result = i;
			break;
		}
	}

	return result;
}

// 0x756AA7
void __declspec(naked) LoaderCarInfo_DoUnlimiterStuffCodeCave1()
{
	// Get count
	__asm
	{
		mov dword ptr ds : [_CarTypeInfoArray] , esi
		sub esi, 0x0C
		mov esi, [esi]
		mov CarArraySize, esi
		mov esi, dword ptr ds : [_CarTypeInfoArray]
		pushad
	}

	CarArraySize -= 8;
	CarCount = CarArraySize / SingleCarTypeInfoBlockSize;
	CarTypeInfoArray = *(CarTypeInfo**)_CarTypeInfoArray;

	// Do required stuff
	//injector::WriteMemory<int>(0x739900, CarCount * SingleCarTypeInfoBlockSize, true); // CarPartDatabase::GetCarType
	//injector::WriteMemory<int>(0x7B3879, CarArraySize, true); // DebugCarCustomizeScreen::BuildOptionsLists

	// Replacement model if model not found in array
	if (ReplacementCar > CarCount) ReplacementCar = 1;
	//injector::WriteMemory<int>(0x739909, ReplacementCar, true); // CarPartDatabase::GetCarType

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

	// Continue
	__asm
	{
		popad
		push 0x756AAD
		retn
	}
}

// 0x756BC7
void __declspec(naked) LoaderCarInfo_DoUnlimiterStuffCodeCave2()
{
	// Get count
	__asm
	{
		mov dword ptr ds : [_CarPartPartsTable] , edx
		sub edx, 4
		mov edx, [edx]
		mov CarPartPartsTableSize, edx
		mov edx, dword ptr ds : [_CarPartPartsTable]
		pushad
	}

	// Fix quantizers
	injector::WriteMemory<int>(0x9B1334, CarCount, true); // QuantCarType
	injector::WriteMemory<int>(0x9B1338, CarCount + 1, true);

	CarPartCount = CarPartPartsTableSize / SingleCarPartSize;

	if (CarPartCount > 16000)
	{
		// Fix quantizers
		injector::WriteMemory<int>(0x9B1478, CarPartCount, true); // QuantPartIndex
		injector::WriteMemory<int>(0x9B147C, CarPartCount + 1, true);
	}

	// Continue
	__asm
	{
		popad
		push 0x756BCD
		retn
	}
}

// 0x760210: CarRenderInfo::CarRenderInfo, eax = RideInfo. Reads the NIS door markers for the NIS car ([Main] NISCar) instead of COPMIDSIZEINT only.
void __declspec(naked) CarRenderInfo_ctor_NISCarCodeCave()
{
	__asm
	{
		push dword ptr[eax] // Car Type ID
		call IsNISCar
		add esp, 4
		test al, al
		jz jNotNISCar

		push 0x760219
		retn

	jNotNISCar:
		push 0x7603E6
		retn
	}
}

// 0x743FBF: CarRenderInfo::DrawAmbientShadow, edx = RideInfo. Helicopters (UsageType Cop, MemoryType BigTraffic) use heliScale, not COPHELI only.
void __declspec(naked) CarRenderInfo_DrawAmbientShadow_HeliScaleCodeCave()
{
	__asm
	{
		mov [esp + 0x2C], ecx
		mov ecx, [ebx + 0xA4]
		mov [esp + 0x54], ecx

		push eax
		push ecx
		push edx
		push dword ptr[edx] // Car Type ID
		call IsHeli
		add esp, 4
		test al, al
		pop edx
		pop ecx
		pop eax
		jz jNotHeli

		push 0x743FD2
		retn

	jNotHeli:
		push 0x743FDA
		retn
	}
}

// 0x7443EF: CarRenderInfo::DrawAmbientShadow, ecx = RideInfo. Same for the helicopter shadow's corners.
void __declspec(naked) CarRenderInfo_DrawAmbientShadow_HeliCornersCodeCave()
{
	__asm
	{
		mov byte ptr[esp + 0x14], 0

		push dword ptr[ecx] // Car Type ID
		call IsHeli
		add esp, 4
		test al, al
		jz jNotHeli

		push 0x7443F9
		retn

	jNotHeli:
		push 0x744419
		retn
	}
}

void __declspec(naked) CarRenderInfo_ctor_AddOnCopsDamageFixCodeCave()
{
	__asm
	{
		push eax // Car Type ID
		call CarHasDamageParts
		add esp, 4
		cmp al, 1
		je jDamageParts
		jmp jWindowDamage

		jDamageParts :
		push 0x76041B
			retn

			jWindowDamage :
		push 0x76044F
			retn
	}
}

void __declspec(naked) CarLoader_Load_ReplacementCarCodeCave()
{
	_asm
	{
		mov edx, ReplacementCar
		mov [ebx]RideInfo.Type, edx // ebx = RideInfo*
		push 0x0075C717
		retn
	}
}

void __declspec(naked) sub_642E60_CustomFrameDelayCodeCave()
{
	_asm
	{
		mov eax, [FrameDelay]
		push eax
		call j_bThreadYield
		add esp, 4
		push 0x642EDA
		retn
	}
}

//0x476FFA
void __declspec(naked) SelectCarCameraMover_SetZoomSpeed_DisableAutoCenterCodeCave()
{
	_asm
	{
		je loc_4770AA
		cmp eax,2
		je loc_4770AA
		push 0x477000
		retn

		loc_4770AA:
			push 0x4770AA
			retn
	}
}