#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bList.h"
#include "bVector.h"

struct TextureInfo;

#pragma pack(push, 1)

// eViewPlatInterface (PC 0x4)
struct eViewPlatInterface
{
	void* PlatInfo;                                 // 0x0000 eViewPlatInfo*
};

// eView (PC 0x70)
struct eView : eViewPlatInterface
{
	int ID;                                         // 0x0004 EVIEW_ID
	char Active;                                    // 0x0008
	char LetterBox;                                 // 0x0009
	char pad0;                                      // 0x000A
	char pad1;                                      // 0x000B
	float H;                                        // 0x000C
	float NearZ;                                    // 0x0010
	float FarZ;                                     // 0x0014
	float FovBias;                                  // 0x0018
	float FovDegrees;                               // 0x001C
	int BlackAndWhiteMode;                          // 0x0020
	int PixelMinSize;                               // 0x0024
	char _pad28[8];                                 // 0x0028
	bVector3 ViewDirection;                         // 0x0030
	void* pCamera;                                  // 0x0040 Camera*
	bList CameraMoverList;                          // 0x0044
	unsigned int NumCopsInView;                     // 0x004C
	unsigned int NumCopsTotal;                      // 0x0050
	unsigned int NumCopsCherry;                     // 0x0054
	TextureInfo* pBlendMask;                        // 0x0058
	void* WorldLightContext;                        // 0x005C eDynamicLightContext*
	void* RenderTargetTable[1];                     // 0x0060 eRenderTarget*
	void* ScreenEffects;                            // 0x0064 ScreenEffectDB*
	void* Precipitation;                            // 0x0068 Rain*
	void* facePixelation;                           // 0x006C FacePixelation*
};

#pragma pack(pop)

static_assert(offsetof(eView, ID) == 0x04, "eView::ID");
static_assert(offsetof(eView, PixelMinSize) == 0x24, "eView::PixelMinSize");
static_assert(offsetof(eView, ViewDirection) == 0x30, "eView::ViewDirection");
static_assert(offsetof(eView, CameraMoverList) == 0x44, "eView::CameraMoverList");
static_assert(offsetof(eView, NumCopsCherry) == 0x54, "eView::NumCopsCherry");
static_assert(offsetof(eView, facePixelation) == 0x6C, "eView::facePixelation");
static_assert(sizeof(eView) == 0x70, "eView size");
