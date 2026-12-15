#pragma once

#pragma pack(push, 1)

struct FEPackage : FENode
{
	bool bExecuting; // 0x0014
	bool bUseIdleList; // 0x0015
	bool bIsLibrary; // 0x0016
	bool bStartEqualsAccept; // 0x0017
	bool bErrorScreen; // 0x0018
	char _pad019[0x3];
	int Priority; // 0x001C
	unsigned int Controllers; // 0x0020
	unsigned int OldControllers; // 0x0024
	bool bInputEnabled; // 0x0028
	char _pad029[0x3];
	unsigned int VersionNumber; // 0x002C
	FEngine* pEnginePtr; // 0x0030
	int iTickIncrement; // 0x0034
	char* pFilename; // 0x0038
	FEPackage* pParentPackage; // 0x003C
	unsigned int UserParam; // 0x0040
	FEMinList Objects; // 0x0044
	FEMinList Responses; // 0x0054
	unsigned int NumRequests; // 0x0064
	FEResourceRequest* pRequests; // 0x0068
	unsigned int NumMsgTargets; // 0x006C
	FEMsgTargetList* pMsgTargets; // 0x0070
	char LibrariesUsed[0x10]; // 0x0074 FEList
	unsigned int NumLibRefs; // 0x0084
	FELibraryRef* pLibRefs; // 0x0088
	FEObject* pCurrentButton; // 0x008C
	char ButtonMap[0x8]; // 0x0090 FEButtonMap
	char* pResourceNames; // 0x0098
	FEMinList Comments; // 0x009C
	FEObjectMouseState* MouseObjectStates; // 0x00AC
	int NumMouseObjects; // 0x00B0
	int NumMouseObjectsCounter; // 0x00B4
};
static_assert(sizeof(FEPackage) == 0xB8, "FEPackage size");
static_assert(offsetof(FEPackage, bExecuting) == 0x14, "FEPackage::bExecuting");
static_assert(offsetof(FEPackage, bUseIdleList) == 0x15, "FEPackage::bUseIdleList");
static_assert(offsetof(FEPackage, bIsLibrary) == 0x16, "FEPackage::bIsLibrary");
static_assert(offsetof(FEPackage, bStartEqualsAccept) == 0x17, "FEPackage::bStartEqualsAccept");
static_assert(offsetof(FEPackage, bErrorScreen) == 0x18, "FEPackage::bErrorScreen");
static_assert(offsetof(FEPackage, Priority) == 0x1C, "FEPackage::Priority");
static_assert(offsetof(FEPackage, Controllers) == 0x20, "FEPackage::Controllers");
static_assert(offsetof(FEPackage, OldControllers) == 0x24, "FEPackage::OldControllers");
static_assert(offsetof(FEPackage, bInputEnabled) == 0x28, "FEPackage::bInputEnabled");
static_assert(offsetof(FEPackage, VersionNumber) == 0x2C, "FEPackage::VersionNumber");
static_assert(offsetof(FEPackage, pEnginePtr) == 0x30, "FEPackage::pEnginePtr");
static_assert(offsetof(FEPackage, iTickIncrement) == 0x34, "FEPackage::iTickIncrement");
static_assert(offsetof(FEPackage, pFilename) == 0x38, "FEPackage::pFilename");
static_assert(offsetof(FEPackage, pParentPackage) == 0x3C, "FEPackage::pParentPackage");
static_assert(offsetof(FEPackage, UserParam) == 0x40, "FEPackage::UserParam");
static_assert(offsetof(FEPackage, Objects) == 0x44, "FEPackage::Objects");
static_assert(offsetof(FEPackage, Responses) == 0x54, "FEPackage::Responses");
static_assert(offsetof(FEPackage, NumRequests) == 0x64, "FEPackage::NumRequests");
static_assert(offsetof(FEPackage, pRequests) == 0x68, "FEPackage::pRequests");
static_assert(offsetof(FEPackage, NumMsgTargets) == 0x6C, "FEPackage::NumMsgTargets");
static_assert(offsetof(FEPackage, pMsgTargets) == 0x70, "FEPackage::pMsgTargets");
static_assert(offsetof(FEPackage, LibrariesUsed) == 0x74, "FEPackage::LibrariesUsed");
static_assert(offsetof(FEPackage, NumLibRefs) == 0x84, "FEPackage::NumLibRefs");
static_assert(offsetof(FEPackage, pLibRefs) == 0x88, "FEPackage::pLibRefs");
static_assert(offsetof(FEPackage, pCurrentButton) == 0x8C, "FEPackage::pCurrentButton");
static_assert(offsetof(FEPackage, ButtonMap) == 0x90, "FEPackage::ButtonMap");
static_assert(offsetof(FEPackage, pResourceNames) == 0x98, "FEPackage::pResourceNames");
static_assert(offsetof(FEPackage, Comments) == 0x9C, "FEPackage::Comments");
static_assert(offsetof(FEPackage, MouseObjectStates) == 0xAC, "FEPackage::MouseObjectStates");
static_assert(offsetof(FEPackage, NumMouseObjects) == 0xB0, "FEPackage::NumMouseObjects");
static_assert(offsetof(FEPackage, NumMouseObjectsCounter) == 0xB4, "FEPackage::NumMouseObjectsCounter");

#pragma pack(pop)
