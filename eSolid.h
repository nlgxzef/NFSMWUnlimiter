#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bList.h"
#include "bMatrix.h"

struct eLightMaterial;
struct TextureInfo;
struct ePositionMarker;
struct eModel;

#pragma pack(push, 1)

// eLightMaterialEntry (PC 0x8)
struct eLightMaterialEntry
{
	unsigned int NameHash;                          // 0x0000
	eLightMaterial* LightMaterial;                  // 0x0004
};

// eTextureEntry (PC 0x8)
struct eTextureEntry
{
	unsigned int NameHash;                          // 0x0000
	TextureInfo* pTextureInfo;                      // 0x0004
};

// eSolid (PC 0xE0)
// Base classes: eSolidPlatInterface (PlatInfo*, 0x0) and bTNode<eSolid> (0x4)
struct eSolid
{
	void* PlatInfo;                                 // 0x0000 eSolidPlatInterface::PlatInfo
	eSolid* Next;                                   // 0x0004 bTNode<eSolid>
	eSolid* Prev;                                   // 0x0008
	unsigned char Version;                          // 0x000C
	unsigned char EndianSwapped;                    // 0x000D
	unsigned short Flags;                           // 0x000E
	unsigned int NameHash;                          // 0x0010
	short NumPolys;                                 // 0x0014
	short NumVerts;                                 // 0x0016
	char NumBones;                                  // 0x0018
	char NumTextureTableEntries;                    // 0x0019
	char NumLightMaterials;                         // 0x001A
	char NumPositionMarkerTableEntries;             // 0x001B
	int ReferencedFrameCounter;                     // 0x001C
	float AABBMinX;                                 // 0x0020
	float AABBMinY;                                 // 0x0024
	float AABBMinZ;                                 // 0x0028
	eTextureEntry* pTextureTable;                   // 0x002C
	float AABBMaxX;                                 // 0x0030
	float AABBMaxY;                                 // 0x0034
	float AABBMaxZ;                                 // 0x0038
	eLightMaterialEntry* LightMaterialTable;        // 0x003C
	bMatrix4 PivotMatrix;                           // 0x0040
	ePositionMarker* PositionMarkerTable;           // 0x0080
	void* NormalSmoother;                           // 0x0084 eNormalSmoother*
	bTList<eModel> ModelList;                       // 0x0088
	void* DamageVertexTable;                        // 0x0090 eDamageVertex*
	void* ConnectivityData;                         // 0x0094 eConnectivityData*
	float Volume;                                   // 0x0098
	float Density;                                  // 0x009C
	char Name[64];                                  // 0x00A0
};

#pragma pack(pop)

static_assert(sizeof(eLightMaterialEntry) == 0x8, "eLightMaterialEntry size");
static_assert(sizeof(eTextureEntry) == 0x8, "eTextureEntry size");
static_assert(offsetof(eSolid, NumLightMaterials) == 0x1A, "eSolid::NumLightMaterials");
static_assert(offsetof(eSolid, LightMaterialTable) == 0x3C, "eSolid::LightMaterialTable");
static_assert(offsetof(eSolid, PivotMatrix) == 0x40, "eSolid::PivotMatrix");
static_assert(offsetof(eSolid, PositionMarkerTable) == 0x80, "eSolid::PositionMarkerTable");
static_assert(offsetof(eSolid, ModelList) == 0x88, "eSolid::ModelList");
static_assert(offsetof(eSolid, Name) == 0xA0, "eSolid::Name");
static_assert(sizeof(eSolid) == 0xE0, "eSolid size");
