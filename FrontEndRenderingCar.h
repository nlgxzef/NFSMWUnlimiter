#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#include "FrontEndRenderingCarStruct.h"

bool __fastcall FrontEndRenderingCar_LookupWheelPosition(FrontEndRenderingCar* _car, void* EDX_Unused, unsigned int index, bVector4 *position)
{
    CarRenderInfo* _CarRenderInfo; // eax
    RideInfo* TheRideInfo;
    CarPart* BodyKitCarPart;
    float* AttrPtr; // eax
    float FECompression = 0; // st7
    float ExtraPitch = 0; // st7

    _CarRenderInfo = _car->RenderInfo;
    if (!_CarRenderInfo || !position)
        return 0;

    // Write tire offsets
    Attrib_Gen_ecar_LayoutStruct* eCarAttributes = _CarRenderInfo->mAttributes.GetLayout();
    bVector4 TireOffsets = eCarAttributes->TireOffsets[index];
    position->x = TireOffsets.x; // x
    position->y = TireOffsets.y; // y
    position->z = TireOffsets.z; // z
    position->w = TireOffsets.w; // w
    
    // Handle FECompressions
    AttrPtr = (float*)Attrib_Instance_GetAttributePointer(&_CarRenderInfo->mAttributes, 0x8D5BEB72, index >> 1); // FECompressions
    if (!AttrPtr)
        AttrPtr = (float*)Attrib_DefaultDataArea(4);
    FECompression = *AttrPtr;

    // Get value from custom attribute
    TheRideInfo = _CarRenderInfo->pRideInfo;
    if (TheRideInfo)
    {
        BodyKitCarPart = RideInfo_GetPart(TheRideInfo, CARSLOTID_BODY); // BODY_KIT
        if (BodyKitCarPart)
        {
            // Read offset attributes from body kit
            FECompression = CarPart_GetAppliedAttributeFParam(BodyKitCarPart, 0, index >> 1 ? CT_bStringHash("REAR_FECOMPRESSION") : CT_bStringHash("FRONT_FECOMPRESSION"), FECompression);
        }
    }
    // Write FECompression
    position->w = 1.0;
    position->z += FECompression;

    
    // Handle ExtraPitch
    AttrPtr = (float*)Attrib_Instance_GetAttributePointer(&_CarRenderInfo->mAttributes, 0xE95257C2, 0); // ExtraPitch
    if (!AttrPtr)
        AttrPtr = (float*)Attrib_DefaultDataArea(4);
    ExtraPitch = *AttrPtr;

    if (TheRideInfo && BodyKitCarPart)
        ExtraPitch = CarPart_GetAppliedAttributeFParam(BodyKitCarPart, 0, CT_bStringHash("EXTRA_PITCH"), ExtraPitch);

    _car->ExtraPitch = ExtraPitch;
    
    // Calculate wheel pos with ExtraPitch
    float pi = *(float*)_pi;
    float ExtraPitchCalculated = tan(ExtraPitch * pi / 180.0f) * ((eCarAttributes->TireOffsets[0].x - eCarAttributes->TireOffsets[2].x) * 0.5f);
    if (index > 1) ExtraPitchCalculated = -ExtraPitchCalculated;

    // Write ExtraPitch
    position->w = 1.0;
    position->z += ExtraPitchCalculated;
    
    return 1;
}

bool __fastcall FrontEndRenderingCar_LookupWheelRadius(FrontEndRenderingCar* _car, void* EDX_Unused, unsigned int index, bVector4* position)
{
    CarRenderInfo* _CarRenderInfo; // eax
    RideInfo* TheRideInfo;
    CarPart* BodyKitCarPart;
    float Radius = 0; // st7

    _CarRenderInfo = _car->RenderInfo;
    if (!_CarRenderInfo || !position)
        return 0;

    // Write tire offsets
    Attrib_Gen_ecar_LayoutStruct* eCarAttributes = _CarRenderInfo->mAttributes.GetLayout();
    bVector4 TireOffsets = eCarAttributes->TireOffsets[index];
    Radius = TireOffsets.w;

    // Get value from custom attribute
    TheRideInfo = _CarRenderInfo->pRideInfo;
    if (TheRideInfo)
    {
        BodyKitCarPart = RideInfo_GetPart(TheRideInfo, CARSLOTID_BODY); // BODY_KIT
        if (BodyKitCarPart)
        {
            // Read offset attributes from body kit
            Radius = CarPart_GetAppliedAttributeFParam(BodyKitCarPart, 0, index >> 1 ? CT_bStringHash("REAR_TIRE_RADIUS") : CT_bStringHash("FRONT_TIRE_RADIUS"), Radius);
        }
    }

    // Write radius
    position->x = Radius;

    return 1;
}
