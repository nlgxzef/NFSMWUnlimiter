#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bVector.h"
#include "bMatrix.h"
#include "Attrib.h"
#include "SimConnectionStruct.h"

struct RideInfo;
struct CarRenderInfo;
struct WCollider;

#pragma pack(push, 1)

// WorldConn::Reference (PC 0x10)
struct WorldConn_Reference
{
	unsigned int mWorldID;                          // 0x0000
	const bMatrix4* mMatrix;                        // 0x0004
	const bVector3* mVelocity;                      // 0x0008
	const bVector3* mAcceleration;                  // 0x000C
};

// VehicleRenderConn (PC 0x70), base of CarRenderConn / HeliRenderConn
// vptr lives in the Sim::Connection base at 0x0 (see SimConnectionStruct.h for the vptr modelling choice)
struct VehicleRenderConn : Sim_Connection
{
	char _Listable_pad010[4];                       // 0x0010 UTL::Collections::Listable<VehicleRenderConn,20> (empty base, padded)
	Attrib_Gen_ecar mAttributes;                    // 0x0014 mAttributes.mLayoutPtr (0x1C) = Attrib_Gen_ecar_LayoutStruct*
	int mState;                                     // 0x0028 VehicleRenderConn::eState (S_None/S_Loading/S_Loaded/S_Updated)
	int mCarType;                                   // 0x002C CarType
	WorldConn_Reference mWorldRef;                  // 0x0030
	RideInfo* mRideInfo;                            // 0x0040
	CarRenderInfo* mRenderInfo;                     // 0x0044
	char _pad048[8];                                // 0x0048
	bVector4 mModelOffset;                          // 0x0050
	bool mHide;                                     // 0x0060
	char _pad061[3];                                // 0x0061
	WCollider* mWCollider;                          // 0x0064
	int mSkinSlot;                                  // 0x0068
	char _pad06C[4];                                // 0x006C
};

#pragma pack(pop)

static_assert(sizeof(WorldConn_Reference) == 0x10, "WorldConn_Reference size");
static_assert(offsetof(VehicleRenderConn, mAttributes) == 0x14, "VehicleRenderConn::mAttributes");
static_assert(offsetof(VehicleRenderConn, mAttributes.mLayoutPtr) == 0x1C, "VehicleRenderConn::mAttributes.mLayoutPtr");
static_assert(offsetof(VehicleRenderConn, mState) == 0x28, "VehicleRenderConn::mState");
static_assert(offsetof(VehicleRenderConn, mCarType) == 0x2C, "VehicleRenderConn::mCarType");
static_assert(offsetof(VehicleRenderConn, mWorldRef) == 0x30, "VehicleRenderConn::mWorldRef");
static_assert(offsetof(VehicleRenderConn, mRideInfo) == 0x40, "VehicleRenderConn::mRideInfo");
static_assert(offsetof(VehicleRenderConn, mRenderInfo) == 0x44, "VehicleRenderConn::mRenderInfo");
static_assert(offsetof(VehicleRenderConn, mModelOffset) == 0x50, "VehicleRenderConn::mModelOffset");
static_assert(offsetof(VehicleRenderConn, mHide) == 0x60, "VehicleRenderConn::mHide");
static_assert(offsetof(VehicleRenderConn, mSkinSlot) == 0x68, "VehicleRenderConn::mSkinSlot");
static_assert(sizeof(VehicleRenderConn) == 0x70, "VehicleRenderConn size");
