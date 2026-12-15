#pragma once

#include "stdafx.h"
#include "stdio.h"

struct CarPart;

#define RIDEINFO_NUM_CAR_SLOTS 139 // == NumCarSlots / CARSLOTID_NUM

#pragma pack(push, 1)

// RideInfo (PC 0x310)
struct RideInfo
{
	int Type;                                       // 0x0000 CarType
	char InstanceIndex;                             // 0x0004
	char HasDash;                                   // 0x0005
	char CanBeVertexDamaged;                        // 0x0006
	char SkinType;                                  // 0x0007
	int mMinLodLevel;                               // 0x0008 CARPART_LOD
	int mMaxLodLevel;                               // 0x000C
	int mMinFELodLevel;                             // 0x0010
	int mMaxFELodLevel;                             // 0x0014
	int mMaxLicenseLodLevel;                        // 0x0018
	int mMinTrafficDiffuseLodLevel;                 // 0x001C
	int mMinShadowLodLevel;                         // 0x0020
	int mMaxShadowLodLevel;                         // 0x0024
	int mMaxTireLodLevel;                           // 0x0028
	int mMaxBrakeLodLevel;                          // 0x002C
	int mMaxSpoilerLodLevel;                        // 0x0030
	int mMaxRoofScoopLodLevel;                      // 0x0034
	int mMinReflectionLodLevel;                     // 0x0038
	DWORD mCompositeSkinHash;                       // 0x003C
	DWORD mCompositeWheelHash;                      // 0x0040
	DWORD mCompositeSpinnerHash;                    // 0x0044
	CarPart* mPartsTable[RIDEINFO_NUM_CAR_SLOTS];   // 0x0048 [CARSLOTID]
	char mPartsEnabled[RIDEINFO_NUM_CAR_SLOTS];     // 0x0274 [CARSLOTID]
	char Padding_2FF[1];                            // 0x02FF
	CarPart* PreviewPart;                           // 0x0300
	int mMyCarLoaderHandle;                         // 0x0304
	int mMyCarRenderUsage;                          // 0x0308 CarRenderUsage
	BYTE mSpecialLODBehavior;                       // 0x030C
	char Padding_30D[3];                            // 0x030D
};

#pragma pack(pop)

static_assert(offsetof(RideInfo, Type) == 0x00, "RideInfo::Type");
static_assert(offsetof(RideInfo, SkinType) == 0x07, "RideInfo::SkinType");
static_assert(offsetof(RideInfo, mCompositeSkinHash) == 0x3C, "RideInfo::mCompositeSkinHash");
static_assert(offsetof(RideInfo, mCompositeWheelHash) == 0x40, "RideInfo::mCompositeWheelHash");
static_assert(offsetof(RideInfo, mCompositeSpinnerHash) == 0x44, "RideInfo::mCompositeSpinnerHash");
static_assert(offsetof(RideInfo, mPartsTable) == 0x48, "RideInfo::mPartsTable");
static_assert(offsetof(RideInfo, mPartsEnabled) == 0x274, "RideInfo::mPartsEnabled");
static_assert(offsetof(RideInfo, PreviewPart) == 0x300, "RideInfo::PreviewPart");
static_assert(offsetof(RideInfo, mMyCarRenderUsage) == 0x308, "RideInfo::mMyCarRenderUsage");
static_assert(sizeof(RideInfo) == 0x310, "RideInfo size");
static_assert(sizeof(RideInfo) == 196 * sizeof(DWORD), "RideInfo replaces DWORD[196] buffers");
