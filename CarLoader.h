#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bList.h"

struct LoadedSolidPack;
struct LoadedTexturePack;
struct LoadedSkinLayer;
struct LoadedWheel;
struct LoadedSkin;
struct LoadedCar;
struct LoadedRideInfo;

#define _TheCarLoader 0x9B2C00

#pragma pack(push, 1)

// CarLoader (PC 0x8B0), global TheCarLoader at 0x9B2C00
struct CarLoader
{
	enum eLoadingMode : __int32
	{
		MODE_FRONT_END = 0x0,
		MODE_LOADING_GAME = 0x1,
		MODE_IN_GAME = 0x2,
	};

	void(__cdecl* pCallback)(unsigned int);         // 0x0000
	unsigned int Param;                             // 0x0004
	eLoadingMode LoadingMode;                       // 0x0008
	int InFrontEndFlag;                             // 0x000C
	int TwoPlayerFlag;                              // 0x0010
	int LoadingInProgress;                          // 0x0014
	float StartLoadingTime;                         // 0x0018
	int NumLoadedRideInfos;                         // 0x001C
	int NumAllocatedRideInfos;                      // 0x0020
	int MayNeedDefragmentation;                     // 0x0024
	bTList<LoadedSolidPack> LoadedSolidPackList;    // 0x0028
	bTList<LoadedTexturePack> LoadedTexturePackList;// 0x0030
	bTList<LoadedSkinLayer> LoadedSkinLayerList;    // 0x0038
	bTList<LoadedWheel> LoadedWheelList;            // 0x0040
	bTList<LoadedSkin> LoadedSkinList;              // 0x0048
	bTList<LoadedCar> LoadedCarList;                // 0x0050
	bTList<LoadedRideInfo> LoadedRideInfoList;      // 0x0058
	void* MemoryPoolMem;                            // 0x0060
	int MemoryPoolSize;                             // 0x0064
	int NumSpongeAllocations;                       // 0x0068
	void* SpongeAllocations[16];                    // 0x006C
	int NumLoadingSkinLayers;                       // 0x00AC
	LoadedSkinLayer* LoadingSkinLayers[512];        // 0x00B0
};

#pragma pack(pop)

static_assert(offsetof(CarLoader, LoadingMode) == 0x08, "CarLoader::LoadingMode");
static_assert(offsetof(CarLoader, LoadedSolidPackList) == 0x28, "CarLoader::LoadedSolidPackList");
static_assert(offsetof(CarLoader, LoadedRideInfoList) == 0x58, "CarLoader::LoadedRideInfoList");
static_assert(offsetof(CarLoader, MemoryPoolMem) == 0x60, "CarLoader::MemoryPoolMem");
static_assert(offsetof(CarLoader, NumLoadingSkinLayers) == 0xAC, "CarLoader::NumLoadingSkinLayers");
static_assert(offsetof(CarLoader, LoadingSkinLayers) == 0xB0, "CarLoader::LoadingSkinLayers");
static_assert(sizeof(CarLoader) == 0x8B0, "CarLoader size");
