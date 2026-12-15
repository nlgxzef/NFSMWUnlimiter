#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bList.h"
#include "Attrib.h"

struct FECustomizationRecord;

#pragma pack(push, 1)

// PVehicle::Resource (PC 0xC); PVehicle::Resource::Resource caves at 0x6690BB
struct PVehicle_Resource
{
	int Type;                                       // 0x0000 CarType
	unsigned int Cost;                              // 0x0004
	unsigned int Flags;                             // 0x0008
};

// Physics::Info::Performance (PC 0xC)
struct Physics_Info_Performance
{
	float TopSpeed;                                 // 0x0000
	float Handling;                                 // 0x0004
	float Acceleration;                             // 0x0008
};

// PVehicle (PC 0x1AC). vptrs are explicit members (see SimConnectionStruct.h).
struct PVehicle
{
	char _PhysicsObject[0xAC];                      // 0x0000 PhysicsObject base (Sim::Object, ISimable, IBody, IAttachable, ...)
	DWORD* _vptr_IVehicle;                          // 0x00AC IVehicle base (IUnknown)
	void* _IVehicle_mCOMObject;                     // 0x00B0
	DWORD* _vptr_IContext;                          // 0x00B4 EventSequencer::IContext base
	void* _IContext_mCOMObject;                     // 0x00B8
	DWORD* _vptr_IExplodeable;                      // 0x00BC IExplodeable base
	void* _IExplodeable_mCOMObject;                 // 0x00C0
	DWORD* _vptr_IAttributeable;                    // 0x00C4 IAttributeable base
	bNode Node;                                     // 0x00C8
	Attrib_Gen_pvehicle mAttributes;                // 0x00D0
	FECustomizationRecord* mCustomization;          // 0x00E4
	void* mInput;                                   // 0x00E8 IInput*
	void* mCollisionBody;                           // 0x00EC ICollisionBody*
	void* mSuspension;                              // 0x00F0 ISuspension*
	void* mEngine;                                  // 0x00F4 IEngine*
	void* mDamage;                                  // 0x00F8 IDamageable*
	void* mTranny;                                  // 0x00FC ITransmission*
	void* mAI;                                      // 0x0100 IVehicleAI*
	void* mArticulation;                            // 0x0104 IArticulatedVehicle*
	void* mRenderable;                              // 0x0108 IRenderable*
	void* mAudible;                                 // 0x010C IAudible*
	void* mSequencer;                               // 0x0110
	void* mTaskFX;                                  // 0x0114 HSIMTASK__*
	unsigned int mClass;                            // 0x0118 UCrc32
	float mSpeed;                                   // 0x011C
	float mAbsSpeed;                                // 0x0120
	float mSpeedometer;                             // 0x0124
	float mTimeInAir;                               // 0x0128
	float mSlipAngle;                               // 0x012C
	unsigned int mWheelsOnGround;                   // 0x0130
	float mLocalVel[3];                             // 0x0134 UMath::Vector3
	int mDriverClass;                               // 0x0140 DriverClass
	int mDriverStyle;                               // 0x0144 DriverStyle
	unsigned int mGlareState;                       // 0x0148
	float mStartingNOS;                             // 0x014C
	float mBrakeTime;                               // 0x0150
	char mForceStop;                                // 0x0154
	char _pad155[3];                                // 0x0155
	int mPhysicsMode;                               // 0x0158 PhysicsMode
	bool mAnimating;                                // 0x015C
	bool mStaging;                                  // 0x015D
	char _pad15E[2];                                // 0x015E
	float mPerfectLaunchTime;                       // 0x0160 PVehicle::LaunchState mPerfectLaunch.Time
	float mPerfectLaunchAmount;                     // 0x0164 PVehicle::LaunchState mPerfectLaunch.Amount
	char mBehaviorOverrides[0xC];                   // 0x0168 UTL::Std::map<UCrc32, UCrc32>
	bool mOverrideDirty;                            // 0x0174
	char _pad175[3];                                // 0x0175
	const void* mBounds;                            // 0x0178 const Bounds*
	bool mIsModeling;                               // 0x017C
	char _pad17D[3];                                // 0x017D
	float mOffScreenTime;                           // 0x0180
	float mOnScreenTime;                            // 0x0184
	bool mOffWorld;                                 // 0x0188
	bool mHasDyno;                                  // 0x0189
	char _pad18A[2];                                // 0x018A
	PVehicle_Resource mResources;                   // 0x018C
	Physics_Info_Performance mPerformance;          // 0x0198
	bool mPerformanceValid;                         // 0x01A4
	char _pad1A5[3];                                // 0x01A5
	const char* mCacheName;                         // 0x01A8
};

#pragma pack(pop)

static_assert(sizeof(PVehicle_Resource) == 0xC, "PVehicle_Resource size");
static_assert(sizeof(Physics_Info_Performance) == 0xC, "Physics_Info_Performance size");
static_assert(offsetof(PVehicle, _vptr_IVehicle) == 0xAC, "PVehicle::IVehicle");
static_assert(offsetof(PVehicle, Node) == 0xC8, "PVehicle::Node");
static_assert(offsetof(PVehicle, mAttributes) == 0xD0, "PVehicle::mAttributes");
static_assert(offsetof(PVehicle, mCustomization) == 0xE4, "PVehicle::mCustomization");
static_assert(offsetof(PVehicle, mClass) == 0x118, "PVehicle::mClass");
static_assert(offsetof(PVehicle, mDriverClass) == 0x140, "PVehicle::mDriverClass");
static_assert(offsetof(PVehicle, mPhysicsMode) == 0x158, "PVehicle::mPhysicsMode");
static_assert(offsetof(PVehicle, mBehaviorOverrides) == 0x168, "PVehicle::mBehaviorOverrides");
static_assert(offsetof(PVehicle, mResources) == 0x18C, "PVehicle::mResources");
static_assert(offsetof(PVehicle, mPerformance) == 0x198, "PVehicle::mPerformance");
static_assert(offsetof(PVehicle, mCacheName) == 0x1A8, "PVehicle::mCacheName");
static_assert(sizeof(PVehicle) == 0x1AC, "PVehicle size");
