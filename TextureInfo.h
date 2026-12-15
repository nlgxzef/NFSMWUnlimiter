#pragma once

#include "stdafx.h"
#include "stdio.h"

#pragma pack(push, 1)

// TextureInfo (PC 0x7C). Returned by GetTextureInfo (0x503400).
// PlatInterface/Next/Prev: TextureInfoPlatInterface base + bTNode<TextureInfo>.
struct TextureInfo
{
	void* PlatInterface;                            // 0x0000 TextureInfoPlatInterface::PlatInfo
	TextureInfo* Next;                              // 0x0004 bTNode<TextureInfo>
	TextureInfo* Prev;                              // 0x0008
	char DebugName[24];                             // 0x000C
	unsigned int NameHash;                          // 0x0024
	unsigned int ClassNameHash;                     // 0x0028
	unsigned int ImageParentHash;                   // 0x002C
	int ImagePlacement;                             // 0x0030
	int PalettePlacement;                           // 0x0034
	int ImageSize;                                  // 0x0038
	int PaletteSize;                                // 0x003C
	int BaseImageSize;                              // 0x0040
	short Width;                                    // 0x0044
	short Height;                                   // 0x0046
	char ShiftWidth;                                // 0x0048
	char ShiftHeight;                               // 0x0049
	unsigned char ImageCompressionType;             // 0x004A
	unsigned char PaletteCompressionType;           // 0x004B
	short NumPaletteEntries;                        // 0x004C
	char NumMipMapLevels;                           // 0x004E
	char TilableUV;                                 // 0x004F
	char BiasLevel;                                 // 0x0050
	char RenderingOrder;                            // 0x0051
	char ScrollType;                                // 0x0052
	char UsedFlag;                                  // 0x0053
	char ApplyAlphaSorting;                         // 0x0054
	char AlphaUsageType;                            // 0x0055
	char AlphaBlendType;                            // 0x0056
	char Flags;                                     // 0x0057
	short ScrollTimeStep;                           // 0x0058
	short ScrollSpeedS;                             // 0x005A
	short ScrollSpeedT;                             // 0x005C
	short OffsetS;                                  // 0x005E
	short OffsetT;                                  // 0x0060
	short ScaleS;                                   // 0x0062
	short ScaleT;                                   // 0x0064
	short pad;                                      // 0x0066
	void* pTexturePack;                             // 0x0068 TexturePack*
	TextureInfo* pImageParent;                      // 0x006C
	void* ImageData;                                // 0x0070
	void* PaletteData;                              // 0x0074
	int ReferenceCount;                             // 0x0078
};

#pragma pack(pop)

static_assert(offsetof(TextureInfo, NameHash) == 0x24, "TextureInfo::NameHash");
static_assert(offsetof(TextureInfo, Width) == 0x44, "TextureInfo::Width");
static_assert(offsetof(TextureInfo, pTexturePack) == 0x68, "TextureInfo::pTexturePack");
static_assert(offsetof(TextureInfo, ReferenceCount) == 0x78, "TextureInfo::ReferenceCount");
static_assert(sizeof(TextureInfo) == 0x7C, "TextureInfo size");
