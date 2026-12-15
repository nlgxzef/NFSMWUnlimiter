#pragma once

#pragma pack(push, 1)

struct FEMarkerManager_OwnedMarker
{
	int Marker; // 0x0000 FEMarkerManager_ePossibleMarker
	int Param; // 0x0004
	int State; // 0x0008 FEMarkerManager_eMarkerStates
};
static_assert(sizeof(FEMarkerManager_OwnedMarker) == 0xC, "FEMarkerManager_OwnedMarker size");
static_assert(offsetof(FEMarkerManager_OwnedMarker, Marker) == 0x0, "FEMarkerManager_OwnedMarker::Marker");
static_assert(offsetof(FEMarkerManager_OwnedMarker, Param) == 0x4, "FEMarkerManager_OwnedMarker::Param");
static_assert(offsetof(FEMarkerManager_OwnedMarker, State) == 0x8, "FEMarkerManager_OwnedMarker::State");

struct FEMarkerManager
{
	FEMarkerManager_OwnedMarker OwnedMarkers[63]; // 0x0000
	FEMarkerManager_OwnedMarker TempSelectionMarkers[6]; // 0x02F4
	int iNumTempMarkers; // 0x033C
};
static_assert(sizeof(FEMarkerManager) == 0x340, "FEMarkerManager size");
static_assert(offsetof(FEMarkerManager, OwnedMarkers) == 0x0, "FEMarkerManager::OwnedMarkers");
static_assert(offsetof(FEMarkerManager, TempSelectionMarkers) == 0x2F4, "FEMarkerManager::TempSelectionMarkers");
static_assert(offsetof(FEMarkerManager, iNumTempMarkers) == 0x33C, "FEMarkerManager::iNumTempMarkers");

#pragma pack(pop)
