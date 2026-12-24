#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bVector.h"

#pragma pack(push, 1)

// ePoly (PC 0x94)
struct ePoly
{
	bVector3 Vertices[4];                           // 0x0000
	float UVs[4][2];                                // 0x0040
	float UVsMask[4][2];                            // 0x0060
	unsigned char Colours[4][4];                    // 0x0080
	unsigned char flags;                            // 0x0090
	unsigned char Flailer;                          // 0x0091
	char _pad92[2];                                 // 0x0092
};

#pragma pack(pop)

static_assert(offsetof(ePoly, UVs) == 0x40, "ePoly::UVs");
static_assert(offsetof(ePoly, Colours) == 0x80, "ePoly::Colours");
static_assert(sizeof(ePoly) == 0x94, "ePoly size");
