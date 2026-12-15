#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bList.h"
#include "bVector.h"
#include "bMatrix.h"
#include "Attrib.h"
#include "VehicleRenderConnStruct.h"
#include "TireStateStruct.h"

#pragma pack(push, 1)

// CarRenderConn (PC 0x400)
// Bases: VehicleRenderConn (0x0, primary vptr) and IAttributeable (secondary vptr at 0x70)
struct CarRenderConn : VehicleRenderConn
{
	DWORD* _vptr_IAttributeable;                    // 0x0070 IAttributeable base
	TireState* mTireState[4];                       // 0x0074
	char _pad084[0xC];                              // 0x0084
	bVector4 mTirePositions[4];                     // 0x0090 mTirePositions[i].y at 0x94 + i * 0x10
	float mTireRadius[4];                           // 0x00D0
	float mPhysicsRadius[4];                        // 0x00E0
	Attrib_Gen_ecar mCarAttributes;                 // 0x00F0 PC/GC name: mAttributes; renamed so it does not hide VehicleRenderConn::mAttributes (0x14)
	Attrib_Gen_pvehicle mPhysics;                   // 0x0104
	Attrib_Gen_tires mTirePhysics;                  // 0x0118
	char _pad12C[4];                                // 0x012C
	bMatrix4 mTireMatrices[4];                      // 0x0130
	bMatrix4 mBrakeMatrices[4];                     // 0x0230
	bMatrix4 mRenderMatrix;                         // 0x0330
	float mExtraBodyAngle[2];                       // 0x0370 UMath::Vector2
	float mFlatTireAngle[3];                        // 0x0378 UMath::Vector3
	float mWheelHop[3];                             // 0x0384 UMath::Vector3
	float mRoadNoise[3];                            // 0x0390 UMath::Vector3
	float mEnginePower;                             // 0x039C
	float mAnimTime;                                // 0x03A0
	float mShiftPitchAngle;                         // 0x03A4
	float mEngineTorqueAngle;                       // 0x03A8
	float mEngineVibrationAngle;                    // 0x03AC
	float mEnginePitchAngle;                        // 0x03B0
	float mPerfectLaunchTimer;                      // 0x03B4
	float mMaxWheelRenderDeltaAngle;                // 0x03B8
	unsigned int mPartState[3];                     // 0x03BC BitArray<unsigned int, 76>
	unsigned int mLastRenderFrame;                  // 0x03C8
	unsigned int mLastVisibleFrame;                 // 0x03CC
	float mDistanceToView;                          // 0x03D0
	float mFlashTime;                               // 0x03D4
	float mShifting;                                // 0x03D8
	float mSteering[2];                             // 0x03DC
	bList mPipeEffects;                             // 0x03E4
	bList mEngineEffects;                           // 0x03EC
	bool mDoContrailEffect;                         // 0x03F4
	char _pad3F5[3];                                // 0x03F5
	int mUsage;                                     // 0x03F8 CarRenderUsage
	unsigned int mFlags;                            // 0x03FC
};

#pragma pack(pop)

static_assert(offsetof(CarRenderConn, _vptr_IAttributeable) == 0x70, "CarRenderConn::IAttributeable");
static_assert(offsetof(CarRenderConn, mAttributes.mLayoutPtr) == 0x1C, "CarRenderConn -> VehicleRenderConn::mAttributes.mLayoutPtr");
static_assert(offsetof(CarRenderConn, mRenderInfo) == 0x44, "CarRenderConn -> VehicleRenderConn::mRenderInfo");
static_assert(offsetof(CarRenderConn, mTireState) == 0x74, "CarRenderConn::mTireState");
static_assert(offsetof(CarRenderConn, mTirePositions) == 0x90, "CarRenderConn::mTirePositions");
static_assert(offsetof(CarRenderConn, mTirePositions[0].y) == 0x94, "CarRenderConn::mTirePositions[0].y");
static_assert(offsetof(CarRenderConn, mTireRadius) == 0xD0, "CarRenderConn::mTireRadius");
static_assert(offsetof(CarRenderConn, mCarAttributes) == 0xF0, "CarRenderConn::mCarAttributes");
static_assert(offsetof(CarRenderConn, mPhysics) == 0x104, "CarRenderConn::mPhysics");
static_assert(offsetof(CarRenderConn, mTirePhysics) == 0x118, "CarRenderConn::mTirePhysics");
static_assert(offsetof(CarRenderConn, mTireMatrices) == 0x130, "CarRenderConn::mTireMatrices");
static_assert(offsetof(CarRenderConn, mBrakeMatrices) == 0x230, "CarRenderConn::mBrakeMatrices");
static_assert(offsetof(CarRenderConn, mRenderMatrix) == 0x330, "CarRenderConn::mRenderMatrix");
static_assert(offsetof(CarRenderConn, mEnginePower) == 0x39C, "CarRenderConn::mEnginePower");
static_assert(offsetof(CarRenderConn, mPartState) == 0x3BC, "CarRenderConn::mPartState");
static_assert(offsetof(CarRenderConn, mPipeEffects) == 0x3E4, "CarRenderConn::mPipeEffects");
static_assert(offsetof(CarRenderConn, mUsage) == 0x3F8, "CarRenderConn::mUsage");
static_assert(offsetof(CarRenderConn, mFlags) == 0x3FC, "CarRenderConn::mFlags");
static_assert(sizeof(CarRenderConn) == 0x400, "CarRenderConn size");
