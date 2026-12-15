#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bList.h"
#include "bVector.h"
#include "Attrib.h"
#include "WWorldPos.h"

#pragma pack(push, 1)

// TireState::Effect (PC 0x18)
struct TireState_Effect
{
	bool mNeedsLazyInit;                            // 0x0000
	char _pad001[3];                                // 0x0001
	unsigned int mEmitterKey;                       // 0x0004
	void* mGroup;                                   // 0x0008 EmitterGroup*
	float mMinVel;                                  // 0x000C
	float mMaxVel;                                  // 0x0010
	int mZeroParticleFrameCount;                    // 0x0014
};

// TireState (PC 0xF0)
struct TireState : bTNode<TireState>
{
	char _pad008[8];                                // 0x0008
	bVector4 mPrevTirePos;                          // 0x0010
	WWorldPos mWPos;                                // 0x0020
	void* mSkidMaker;                               // 0x005C SkidMaker { SkidSet* pSkidSet; }
	bVector4 mTirePos;                              // 0x0060
	bVector4 mGroundPos;                            // 0x0070
	float mRoll;                                    // 0x0080
	bool mRaining;                                  // 0x0084
	bool mFlat;                                     // 0x0085
	char _pad086[2];                                // 0x0086
	Attrib_Gen_simsurface mSurface;                 // 0x0088 SimSurface
	TireState_Effect mSlipFX;                       // 0x009C
	TireState_Effect mSkidFX;                       // 0x00B4
	TireState_Effect mDriveFX;                      // 0x00CC
	char _pad0E4[0xC];                              // 0x00E4
};

#pragma pack(pop)

static_assert(sizeof(TireState_Effect) == 0x18, "TireState_Effect size");
static_assert(offsetof(TireState, mPrevTirePos) == 0x10, "TireState::mPrevTirePos");
static_assert(offsetof(TireState, mWPos) == 0x20, "TireState::mWPos");
static_assert(offsetof(TireState, mSkidMaker) == 0x5C, "TireState::mSkidMaker");
static_assert(offsetof(TireState, mTirePos) == 0x60, "TireState::mTirePos");
static_assert(offsetof(TireState, mRoll) == 0x80, "TireState::mRoll");
static_assert(offsetof(TireState, mSurface) == 0x88, "TireState::mSurface");
static_assert(offsetof(TireState, mDriveFX) == 0xCC, "TireState::mDriveFX");
static_assert(sizeof(TireState) == 0xF0, "TireState size");
