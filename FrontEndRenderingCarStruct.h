#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bList.h"
#include "bVector.h"
#include "bMatrix.h"
#include "RideInfoStruct.h"

struct eModel;
struct CarRenderInfo;

#pragma pack(push, 1)
struct FrontEndRenderingCar : bTNode<FrontEndRenderingCar>
{
    /* 0x0008 */ RideInfo mRideInfo;
    /* 0x0318 */ CarRenderInfo* RenderInfo;
    /* 0x031C */ int ViewID;
    /* 0x0320 */ bVector3 Position;
    /* 0x0330 */ bMatrix4 BodyMatrix;
    /* 0x0370 */ bMatrix4 TireMatrices[4];
    /* 0x0470 */ bMatrix4 BrakeMatrices[4];
    /* 0x0570 */ eModel* OverrideModel;
    /* 0x0574 */ int Visible;
    /* 0x0578 */ int nPasses;
    /* 0x057C */ int Reflection;
    /* 0x0580 */ int LightsOn;
    /* 0x0584 */ int CopLightsOn;
    /* 0x0588 */ float ExtraPitch;
    /* 0x058C */ BYTE padding[4];
}; /* size: 0x0590 */
#pragma pack(pop)

static_assert(offsetof(FrontEndRenderingCar, mRideInfo) == 0x8, "FrontEndRenderingCar::mRideInfo");
static_assert(offsetof(FrontEndRenderingCar, RenderInfo) == 0x318, "FrontEndRenderingCar::RenderInfo");
static_assert(offsetof(FrontEndRenderingCar, Position) == 0x320, "FrontEndRenderingCar::Position");
static_assert(offsetof(FrontEndRenderingCar, BodyMatrix) == 0x330, "FrontEndRenderingCar::BodyMatrix");
static_assert(offsetof(FrontEndRenderingCar, TireMatrices) == 0x370, "FrontEndRenderingCar::TireMatrices");
static_assert(offsetof(FrontEndRenderingCar, BrakeMatrices) == 0x470, "FrontEndRenderingCar::BrakeMatrices");
static_assert(offsetof(FrontEndRenderingCar, Visible) == 0x574, "FrontEndRenderingCar::Visible");
static_assert(offsetof(FrontEndRenderingCar, ExtraPitch) == 0x588, "FrontEndRenderingCar::ExtraPitch");
static_assert(sizeof(FrontEndRenderingCar) == 0x590, "FrontEndRenderingCar size");
