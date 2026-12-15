#pragma once

#include "stdafx.h"
#include "stdio.h"

struct ResourceFile;

// HudResourceManager (PC 0xC)
struct HudResourceManager
{
	enum HudResourceLoadStates : __int32
	{
		HRM_NOT_LOADED = 0x0,
		HRM_LOADING_IN_PROGRESS = 0x1,
		HRM_LOADED = 0x2,
		HRM_UNLOADING_IN_PROGRESS = 0x3,
	};

	DWORD* _vptr_HudResourceManager;                                // 0x0000
	HudResourceManager::HudResourceLoadStates mHudResourcesState;   // 0x0004
	ResourceFile* pHudTextures;                                     // 0x0008

};

static_assert(offsetof(HudResourceManager, mHudResourcesState) == 0x4, "HudResourceManager::mHudResourcesState");
static_assert(offsetof(HudResourceManager, pHudTextures) == 0x8, "HudResourceManager::pHudTextures");
static_assert(sizeof(HudResourceManager) == 0xC, "HudResourceManager size");
