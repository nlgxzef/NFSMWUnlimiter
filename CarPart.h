#pragma once

#include "stdafx.h"
#include "stdio.h"
#include "InGameFunctions.h"

#include "CarPartStruct.h"

unsigned int PreviousCarTypeNameHash;
bool Result;

float __fastcall CarPart_GetAppliedAttributeFParam(CarPart* _CarPart, void* EDX_Unused, DWORD namehash, float default_value)
{
    if (_CarPart)
    {
        CarPartAttribute* Attribute = (CarPartAttribute*)CarPart_GetAttribute(_CarPart, namehash, 0);
        if (Attribute) return Attribute->Params.fParam;
    }
    return default_value;
}

bool GetForceLODA(unsigned int CarTypeNameHash)
{
    if (PreviousCarTypeNameHash == CarTypeNameHash) return Result; // If checked before for this car type, just return the result
    else PreviousCarTypeNameHash = CarTypeNameHash;

    int CarType = ReplacementCar;

    CarTypeInfo* carTypeInfo = (CarTypeInfo*)GetCarTypeInfoFromHash(CarTypeNameHash);
    if (carTypeInfo) CarType = carTypeInfo->Type;
    else
    {
        Result = 0;
        return Result;
    }


    Result = CarConfigs[CarType].Main.ForceLODA;
    return Result;
}

int __fastcall CarPart_GetModelNameHash(CarPart* carPart, int edx_unused, int a5, int LOD)
{
    short CarPartID; // ax
    CarPartModelTable* _CarPartModelTable; // esi
    char PartType; // al
    CarPartPack* MasterCarPartPack;
    int LevelOfDetail;
    int BrandName; // eax
    unsigned int CarTypeNameHash; // eax

    CarTypeNameHash = CarPart_GetCarTypeNameHash(carPart);
    LevelOfDetail = GetForceLODA(CarTypeNameHash) ? 0 : LOD;
    MasterCarPartPack = *(CarPartPack**)_MasterCarPartPack;

    CarPartID = carPart->ModelNameHashTableOffset;
    if (CarPartID == -1) return 0;

    _CarPartModelTable = &MasterCarPartPack->ModelTable[CarPartID];
    PartType = carPart->BaseModelNameHashSelector;
    if (!PartType) return CarPartModelTable_GetModelNameHash(_CarPartModelTable, -1, a5, LevelOfDetail); // Global Parts??
    if (PartType == 1) return CarPartModelTable_GetModelNameHash(_CarPartModelTable, CarTypeNameHash, a5, LevelOfDetail); // Car-Specific Parts

    BrandName = CarPart_GetBrandName(carPart);
    return CarPartModelTable_GetModelNameHash(_CarPartModelTable, BrandName, a5, LevelOfDetail); // Branded parts
}

DWORD __fastcall CarPart_GetLightMaterialNameHash(CarPart* carPart, int edx_unused)
{
    if (!carPart) return 0;

	return CarPart_GetAppliedAttributeUParam(carPart,CT_bStringHash("LIGHT_MATERIAL_NAME"), DefaultPaintLightMaterial);
}