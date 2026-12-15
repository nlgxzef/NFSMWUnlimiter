#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bList.h"
#include "eSolid.h"
#include "ReplacementTextureEntry.h"

#pragma pack(push, 1)

// eModel (PC 0x18)
struct eModel : bTNode<eModel>
{
	unsigned int NameHash;                                  // 0x0008
	eSolid* Solid;                                          // 0x000C
	ReplacementTextureEntry* pReplacementTextureTable;      // 0x0010 eReplacementTextureTable*
	int NumReplacementTextures;                             // 0x0014
};

#pragma pack(pop)

static_assert(offsetof(eModel, NameHash) == 0x08, "eModel::NameHash");
static_assert(offsetof(eModel, Solid) == 0x0C, "eModel::Solid");
static_assert(offsetof(eModel, pReplacementTextureTable) == 0x10, "eModel::pReplacementTextureTable");
static_assert(sizeof(eModel) == 0x18, "eModel size");
