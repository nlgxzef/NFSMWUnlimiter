#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bList.h"
#include "CarPartStruct.h"

#pragma pack(push, 1)

// CarPartAttribute (PC 0x8)
struct CarPartAttribute
{
	unsigned int NameHash;              // 0x0000
	union
	{
		float fParam;
		int iParam;
		unsigned int uParam;
	} Params;                           // 0x0004
};

// CarPartAttributeTable (PC 0x4, variable length)
struct CarPartAttributeTable
{
	short NumAttributes;                // 0x0000
	short AttributeOffsetTable[1];      // 0x0002 [NumAttributes]
};

// CarPartModelTable (PC 0x18)
struct CarPartModelTable
{
	char TemplatedNameHashes;           // 0x0000
	char pad;                           // 0x0001
	unsigned short MiddleStringOffset;  // 0x0002
	unsigned short ModelNameOffsets[2][5]; // 0x0004 [piece][LOD]
};

struct CarPartIndex
{
	CarPart* Part;                      // 0x0000
	int NumParts;                       // 0x0004
};

// CarPartPack (PC 0x3C)
struct CarPartPack : bTNode<CarPartPack>
{
	unsigned int Version;                       // 0x0008
	const char* StringTable;                    // 0x000C
	unsigned int StringTableSize;               // 0x0010
	CarPartAttributeTable* AttributeTableTable; // 0x0014
	unsigned int NumAttributeTables;            // 0x0018
	CarPartAttribute* AttributesTable;          // 0x001C
	unsigned int NumAttributes;                 // 0x0020
	unsigned int* TypeNameTable;                // 0x0024
	unsigned int NumTypeNames;                  // 0x0028
	CarPartModelTable* ModelTable;              // 0x002C [CarPart::ModelNameHashTableOffset]
	unsigned int NumModelTables;                // 0x0030
	CarPart* PartsTable;                        // 0x0034
	unsigned int NumParts;                      // 0x0038
};

// CarPartDatabase (PC 0x11C), global at _CarPartDB
struct CarPartDatabase
{
	bTList<CarPartPack> CarPartPackList;        // 0x0000 head = MasterCarPartPack
	int NumPacks;                               // 0x0008
	int NumParts;                               // 0x000C
	int NumBytes;                               // 0x0010
	CarPartIndex PaintPart_Gloss[3];            // 0x0014
	CarPartIndex PaintPart_Metallic[3];         // 0x002C
	CarPartIndex PaintPart_Pearl[3];            // 0x0044
	CarPartIndex PaintPart_Vinyl[3];            // 0x005C
	CarPartIndex PaintPart_Rims[3];             // 0x0074
	CarPartIndex PaintPart_Caliper[3];          // 0x008C
	CarPartIndex VinylPart_All[3];              // 0x00A4
	CarPartIndex VinylPart_Body[3];             // 0x00BC
	CarPartIndex VinylPart_Hood[3];             // 0x00D4
	CarPartIndex VinylPart_Side[3];             // 0x00EC
	CarPartIndex VinylPart_Manufacturer[3];     // 0x0104
};

#pragma pack(pop)

static_assert(sizeof(CarPartAttribute) == 0x8, "CarPartAttribute size");
static_assert(sizeof(CarPartModelTable) == 0x18, "CarPartModelTable size");
static_assert(sizeof(CarPartIndex) == 0x8, "CarPartIndex size");
static_assert(offsetof(CarPartPack, Version) == 0x08, "CarPartPack::Version");
static_assert(offsetof(CarPartPack, AttributeTableTable) == 0x14, "CarPartPack::AttributeTableTable");
static_assert(offsetof(CarPartPack, ModelTable) == 0x2C, "CarPartPack::ModelTable");
static_assert(offsetof(CarPartPack, PartsTable) == 0x34, "CarPartPack::PartsTable");
static_assert(sizeof(CarPartPack) == 0x3C, "CarPartPack size");
static_assert(offsetof(CarPartDatabase, NumParts) == 0x0C, "CarPartDatabase::NumParts");
static_assert(offsetof(CarPartDatabase, PaintPart_Gloss) == 0x14, "CarPartDatabase::PaintPart_Gloss");
static_assert(offsetof(CarPartDatabase, VinylPart_Manufacturer) == 0x104, "CarPartDatabase::VinylPart_Manufacturer");
static_assert(sizeof(CarPartDatabase) == 0x11C, "CarPartDatabase size");
