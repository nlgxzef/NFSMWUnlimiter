#pragma once

#include "stdafx.h"
#include "stdio.h"

struct Attrib_Collection;

#pragma pack(push, 1)

// WCollisionTri (PC 0x30)
struct WCollisionTri
{
	float fPt0[3];                                  // 0x0000 UMath::Vector3
	const Attrib_Collection* fSurfaceRef;           // 0x000C
	float fPt1[3];                                  // 0x0010 UMath::Vector3
	unsigned int fFlags;                            // 0x001C
	float fPt2[3];                                  // 0x0020 UMath::Vector3
	unsigned short fSurface;                        // 0x002C WSurface
	unsigned short PAD;                             // 0x002E
};

// WWorldPos (PC 0x3C)
struct WWorldPos
{
	WCollisionTri fFace;                            // 0x0000
	unsigned int fFaceValid : 1;                    // 0x0030
	unsigned int fMissCount : 15;                   // 0x0030
	unsigned int fUsageCount : 16;                  // 0x0030 (bits 16..31)
	float fYOffset;                                 // 0x0034
	const Attrib_Collection* fSurface;              // 0x0038
};

#pragma pack(pop)

static_assert(sizeof(WCollisionTri) == 0x30, "WCollisionTri size");
static_assert(offsetof(WWorldPos, fYOffset) == 0x34, "WWorldPos::fYOffset");
static_assert(offsetof(WWorldPos, fSurface) == 0x38, "WWorldPos::fSurface");
static_assert(sizeof(WWorldPos) == 0x3C, "WWorldPos size");
