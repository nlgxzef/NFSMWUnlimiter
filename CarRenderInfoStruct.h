#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bList.h"
#include "bVector.h"
#include "bMatrix.h"
#include "Attrib.h"
#include "WWorldPos.h"
#include "TextureInfo.h"
#include "eLightFlare.h"
#include "ePositionMarker.h"
#include "UsedCarTextureInfo.h"
#include "ReplacementTextureEntry.h"
#include "RideInfoStruct.h"

struct CarTypeInfo;
struct IVehiclePartDamageBehaviour;
struct WCollider;
struct eLightMaterial;
struct eDynamicLightContext;

#pragma pack(push, 1)

// CarPartModel (PC 0x4): eModel* with flag bits in the low 2 bits (mask with 0xFFFFFFFC)
struct CarPartModel
{
	unsigned int mModel;                            // 0x0000
};

// CarEmitterPosition (PC 0x14), bSNode<CarEmitterPosition> base
struct CarEmitterPosition
{
	CarEmitterPosition* Next;                       // 0x0000 bSNode
	float X;                                        // 0x0004
	float Y;                                        // 0x0008
	float Z;                                        // 0x000C
	ePositionMarker* PositionMarker;                // 0x0010
};

// bSList<CarEmitterPosition> (PC 0x8)
struct CarEmitterPositionList
{
	CarEmitterPosition* Head;                       // 0x0000
	CarEmitterPosition* Tail;                       // 0x0004
};

// CarPartInfo (PC 0x20)
struct CarPartInfo
{
	bVector3 Position;                              // 0x0000
	int NumCulledNotVisible;                        // 0x0010
	int NumCulledVisible;                           // 0x0014
	bool IsVisible;                                 // 0x0018
	char _pad19[7];                                 // 0x0019
};

// CarPartCuller (PC 0x160)
struct CarPartCuller
{
	CarPartInfo CarPartInfoTable[11];               // 0x0000
};

// CarRenderInfo (PC 0x17E0)
struct CarRenderInfo
{
	float AnimTime;                                                 // 0x0000
	char _pad0004[0xC];                                             // 0x0004
	bVector3 mVelocity;                                             // 0x0010
	bVector3 mAngularVelocity;                                      // 0x0020
	bVector3 mAcceleration;                                         // 0x0030
	IVehiclePartDamageBehaviour* mDamageBehaviour;                  // 0x0040
	const WCollider* mWCollider;                                    // 0x0044
	WWorldPos mWorldPos;                                            // 0x0048
	RideInfo* pRideInfo;                                            // 0x0084
	CarTypeInfo* pCarTypeInfo;                                      // 0x0088
	short LastCarPartChanged;                                       // 0x008C
	char _pad008E[2];                                               // 0x008E
	bVector3 AABBMin;                                               // 0x0090
	bVector3 AABBMax;                                               // 0x00A0
	float ModelOffset[3];                                           // 0x00B0 bVector3 x,y,z
	float NeonDirection;                                            // 0x00BC ModelOffset.w padding, used by the mod (CRI_Loc_NeonDirection)
	float PivotPosition[3];                                         // 0x00C0 bVector3 x,y,z
	float NeonBrightness;                                           // 0x00CC PivotPosition.w padding, used by the mod (CRI_Loc_NeonBrightness)
	TextureInfo* ShadowTexture;                                     // 0x00D0
	TextureInfo* ShadowRampTexture;                                 // 0x00D4
	eLightMaterial* LightMaterial_CarSkin;                          // 0x00D8
	eLightMaterial* LightMaterial_Carbon;                           // 0x00DC
	eLightMaterial* LightMaterial_WindowTint;                       // 0x00E0
	eLightMaterial* LightMaterial_WheelRim;                         // 0x00E4
	eLightMaterial* LightMaterial_Caliper;                          // 0x00E8
	eLightMaterial* LightMaterial_Spoiler;                          // 0x00EC
	eLightMaterial* LightMaterial_Roof;                             // 0x00F0
	eLightMaterial* LightMaterial_Spinner;                          // 0x00F4
	int CarbonHood;                                                 // 0x00F8
	eDynamicLightContext* Car_light_context;                        // 0x00FC
	unsigned int CarFrame;                                          // 0x0100
	bTList<eLightFlare> LightFlareList;                             // 0x0104 HeadNode.Next = head (0x104), HeadNode.Prev = tail (0x108)
	float CarTimebaseStart;                                         // 0x010C
	float WheelYRenderOffset[4];                                    // 0x0110
	float WheelWidths[2];                                           // 0x0120 front/rear
	float WheelRadius[2];                                           // 0x0128 front/rear
	float WheelWidthScales[4];                                      // 0x0130
	float WheelRadiusScales[4];                                     // 0x0140
	float WheelBrakeMarkerY[2];                                     // 0x0150 front/rear
	bool mEmitterPositionsInitialized;                              // 0x0158
	char _pad0159[3];                                               // 0x0159
	CarEmitterPositionList EmitterPositionList[28];                 // 0x015C
	ReplacementTextureEntry MasterReplacementTextureTable[73];      // 0x023C
	ReplacementTextureEntry CarbonReplacementTextureTable[73];      // 0x05A8
	ReplacementTextureEntry DecalReplacementTextureTable[48];       // 0x0914
	ReplacementTextureEntry BrakeLeftReplacementTextureTable[2];    // 0x0B54
	ReplacementTextureEntry BrakeRightReplacementTextureTable[2];   // 0x0B6C
	CarPartModel mCarPartModels[76][1][5];                          // 0x0B84 [CARSLOTID][piece][LOD]
	int SpecialFX;                                                  // 0x1174
	float mCar_elevation;                                           // 0x1178 (mod comment: mWorldHeightUnderCar)
	int NOSstate;                                                   // 0x117C
	unsigned short mSteeringR;                                      // 0x1180
	unsigned short mSteeringL;                                      // 0x1182
	char _pad1184[0xC];                                             // 0x1184
	bMatrix4 LastFewMatrices[3];                                    // 0x1190
	bVector3 LastFewPositions[3];                                   // 0x1250
	int matrixIndex;                                                // 0x1280
	ePositionMarker* SpoilerPositionMarker;                         // 0x1284
	ePositionMarker* SpoilerPositionMarker2;                        // 0x1288
	ePositionMarker* RoofScoopPositionMarker;                       // 0x128C
	unsigned int AAflags;                                           // 0x1290
	int AAdraw_solid;                                               // 0x1294
	int AAdraw_alpha;                                               // 0x1298
	int AAdraw_shadows;                                             // 0x129C
	UsedCarTextureInfo mUsedTextureInfos;                           // 0x12A0
	unsigned int mOnLights;                                         // 0x1620 light state bits (0x1000 = cop lights)
	unsigned int mBrokenLights;                                     // 0x1624
	int mMinLodLevel;                                               // 0x1628 CARPART_LOD
	int mMaxLodLevel;                                               // 0x162C CARPART_LOD
	int mMinReflectionLodLevel;                                     // 0x1630 CARPART_LOD
	char _pad1634[0xC];                                             // 0x1634
	CarPartCuller TheCarPartCuller;                                 // 0x1640
	unsigned int mDamageZoneInfo;                                   // 0x17A0 DamageZone::Info
	float mDeltaTime;                                               // 0x17A4
	float mRadius;                                                  // 0x17A8
	Attrib_Gen_ecar mAttributes;                                    // 0x17AC mAttributes.mLayoutPtr (0x17B4) = Attrib_Gen_ecar_LayoutStruct*
	bool mFlashing;                                                 // 0x17C0
	char _pad17C1[3];                                               // 0x17C1
	float mFlashInterval;                                           // 0x17C4
	unsigned int mDamageInfoCache;                                  // 0x17C8 DamageZone::Info
	bool mWheelWobbleEnabled[4];                                    // 0x17CC
	bool mMirrorLeftWheels;                                         // 0x17D0
	char _pad17D1[0xF];                                             // 0x17D1
};

#pragma pack(pop)

static_assert(sizeof(eLightFlare) == 0x30, "eLightFlare size");
static_assert(sizeof(ePositionMarker) == 0x50, "ePositionMarker size");
static_assert(sizeof(UsedCarTextureInfo) == 0x380, "UsedCarTextureInfo size");
static_assert(sizeof(ReplacementTextureEntry) == 0xC, "ReplacementTextureEntry size");
static_assert(sizeof(CarEmitterPosition) == 0x14, "CarEmitterPosition size");
static_assert(sizeof(CarPartInfo) == 0x20, "CarPartInfo size");
static_assert(sizeof(CarPartCuller) == 0x160, "CarPartCuller size");

static_assert(offsetof(CarRenderInfo, mDamageBehaviour) == 0x40, "CarRenderInfo::mDamageBehaviour");
static_assert(offsetof(CarRenderInfo, mWorldPos) == 0x48, "CarRenderInfo::mWorldPos");
static_assert(offsetof(CarRenderInfo, pRideInfo) == 0x84, "CarRenderInfo::pRideInfo");
static_assert(offsetof(CarRenderInfo, pCarTypeInfo) == 0x88, "CarRenderInfo::pCarTypeInfo");
static_assert(offsetof(CarRenderInfo, AABBMin) == 0x90, "CarRenderInfo::AABBMin");
static_assert(offsetof(CarRenderInfo, AABBMax) == 0xA0, "CarRenderInfo::AABBMax");
static_assert(offsetof(CarRenderInfo, ModelOffset) == 0xB0, "CarRenderInfo::ModelOffset");
static_assert(offsetof(CarRenderInfo, NeonDirection) == 0xBC, "CarRenderInfo::NeonDirection");
static_assert(offsetof(CarRenderInfo, PivotPosition) == 0xC0, "CarRenderInfo::PivotPosition");
static_assert(offsetof(CarRenderInfo, NeonBrightness) == 0xCC, "CarRenderInfo::NeonBrightness");
static_assert(offsetof(CarRenderInfo, ShadowTexture) == 0xD0, "CarRenderInfo::ShadowTexture");
static_assert(offsetof(CarRenderInfo, CarbonHood) == 0xF8, "CarRenderInfo::CarbonHood");
static_assert(offsetof(CarRenderInfo, LightFlareList) == 0x104, "CarRenderInfo::LightFlareList");
static_assert(offsetof(CarRenderInfo, CarTimebaseStart) == 0x10C, "CarRenderInfo::CarTimebaseStart");
static_assert(offsetof(CarRenderInfo, WheelYRenderOffset) == 0x110, "CarRenderInfo::WheelYRenderOffset");
static_assert(offsetof(CarRenderInfo, WheelWidths) == 0x120, "CarRenderInfo::WheelWidths");
static_assert(offsetof(CarRenderInfo, WheelRadius) == 0x128, "CarRenderInfo::WheelRadius");
static_assert(offsetof(CarRenderInfo, WheelWidthScales) == 0x130, "CarRenderInfo::WheelWidthScales");
static_assert(offsetof(CarRenderInfo, WheelRadiusScales) == 0x140, "CarRenderInfo::WheelRadiusScales");
static_assert(offsetof(CarRenderInfo, WheelBrakeMarkerY) == 0x150, "CarRenderInfo::WheelBrakeMarkerY");
static_assert(offsetof(CarRenderInfo, EmitterPositionList) == 0x15C, "CarRenderInfo::EmitterPositionList");
static_assert(offsetof(CarRenderInfo, MasterReplacementTextureTable) == 0x23C, "CarRenderInfo::MasterReplacementTextureTable");
static_assert(offsetof(CarRenderInfo, CarbonReplacementTextureTable) == 0x5A8, "CarRenderInfo::CarbonReplacementTextureTable");
static_assert(offsetof(CarRenderInfo, DecalReplacementTextureTable) == 0x914, "CarRenderInfo::DecalReplacementTextureTable");
static_assert(offsetof(CarRenderInfo, BrakeLeftReplacementTextureTable) == 0xB54, "CarRenderInfo::BrakeLeftReplacementTextureTable");
static_assert(offsetof(CarRenderInfo, BrakeRightReplacementTextureTable) == 0xB6C, "CarRenderInfo::BrakeRightReplacementTextureTable");
static_assert(offsetof(CarRenderInfo, mCarPartModels) == 0xB84, "CarRenderInfo::mCarPartModels");
static_assert(offsetof(CarRenderInfo, SpecialFX) == 0x1174, "CarRenderInfo::SpecialFX");
static_assert(offsetof(CarRenderInfo, mCar_elevation) == 0x1178, "CarRenderInfo::mCar_elevation");
static_assert(offsetof(CarRenderInfo, LastFewMatrices) == 0x1190, "CarRenderInfo::LastFewMatrices");
static_assert(offsetof(CarRenderInfo, matrixIndex) == 0x1280, "CarRenderInfo::matrixIndex");
static_assert(offsetof(CarRenderInfo, SpoilerPositionMarker) == 0x1284, "CarRenderInfo::SpoilerPositionMarker");
static_assert(offsetof(CarRenderInfo, mUsedTextureInfos) == 0x12A0, "CarRenderInfo::mUsedTextureInfos");
static_assert(offsetof(CarRenderInfo, mOnLights) == 0x1620, "CarRenderInfo::mOnLights");
static_assert(offsetof(CarRenderInfo, mBrokenLights) == 0x1624, "CarRenderInfo::mBrokenLights");
static_assert(offsetof(CarRenderInfo, mMinLodLevel) == 0x1628, "CarRenderInfo::mMinLodLevel");
static_assert(offsetof(CarRenderInfo, mMinReflectionLodLevel) == 0x1630, "CarRenderInfo::mMinReflectionLodLevel");
static_assert(offsetof(CarRenderInfo, TheCarPartCuller) == 0x1640, "CarRenderInfo::TheCarPartCuller");
static_assert(offsetof(CarRenderInfo, mDamageZoneInfo) == 0x17A0, "CarRenderInfo::mDamageZoneInfo");
static_assert(offsetof(CarRenderInfo, mRadius) == 0x17A8, "CarRenderInfo::mRadius");
static_assert(offsetof(CarRenderInfo, mAttributes) == 0x17AC, "CarRenderInfo::mAttributes");
static_assert(offsetof(CarRenderInfo, mAttributes.mLayoutPtr) == 0x17B4, "CarRenderInfo::mAttributes.mLayoutPtr");
static_assert(offsetof(CarRenderInfo, mFlashing) == 0x17C0, "CarRenderInfo::mFlashing");
static_assert(offsetof(CarRenderInfo, mDamageInfoCache) == 0x17C8, "CarRenderInfo::mDamageInfoCache");
static_assert(offsetof(CarRenderInfo, mMirrorLeftWheels) == 0x17D0, "CarRenderInfo::mMirrorLeftWheels");
static_assert(sizeof(CarRenderInfo) == 0x17E0, "CarRenderInfo size");
