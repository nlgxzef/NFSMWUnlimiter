#pragma once

#pragma pack(push, 1)

struct uiRepSheetRivalStreamer
{
	void* vtable; // 0x0000
	int MemPoolNum; // 0x0004
	bool bInGame; // 0x0008
	bool bMakeSpaceInPoolComplete; // 0x0009
	char _pad00A[0x2];
	char* pkg_name; // 0x000C
	int DesiredBin; // 0x0010
	int LoadedBin; // 0x0014
	bool LoadingInProgress; // 0x0018
	char _pad019[0x3];
	int NumLoadedTextures; // 0x001C
	unsigned int LoadedTextures[3]; // 0x0020
	FEImage* Rival; // 0x002C
	FEImage* Tag; // 0x0030
	FEImage* BG; // 0x0034
};
static_assert(sizeof(uiRepSheetRivalStreamer) == 0x38, "uiRepSheetRivalStreamer size");
static_assert(offsetof(uiRepSheetRivalStreamer, vtable) == 0x0, "uiRepSheetRivalStreamer::vtable");
static_assert(offsetof(uiRepSheetRivalStreamer, MemPoolNum) == 0x4, "uiRepSheetRivalStreamer::MemPoolNum");
static_assert(offsetof(uiRepSheetRivalStreamer, bInGame) == 0x8, "uiRepSheetRivalStreamer::bInGame");
static_assert(offsetof(uiRepSheetRivalStreamer, bMakeSpaceInPoolComplete) == 0x9, "uiRepSheetRivalStreamer::bMakeSpaceInPoolComplete");
static_assert(offsetof(uiRepSheetRivalStreamer, pkg_name) == 0xC, "uiRepSheetRivalStreamer::pkg_name");
static_assert(offsetof(uiRepSheetRivalStreamer, DesiredBin) == 0x10, "uiRepSheetRivalStreamer::DesiredBin");
static_assert(offsetof(uiRepSheetRivalStreamer, LoadedBin) == 0x14, "uiRepSheetRivalStreamer::LoadedBin");
static_assert(offsetof(uiRepSheetRivalStreamer, LoadingInProgress) == 0x18, "uiRepSheetRivalStreamer::LoadingInProgress");
static_assert(offsetof(uiRepSheetRivalStreamer, NumLoadedTextures) == 0x1C, "uiRepSheetRivalStreamer::NumLoadedTextures");
static_assert(offsetof(uiRepSheetRivalStreamer, LoadedTextures) == 0x20, "uiRepSheetRivalStreamer::LoadedTextures");
static_assert(offsetof(uiRepSheetRivalStreamer, Rival) == 0x2C, "uiRepSheetRivalStreamer::Rival");
static_assert(offsetof(uiRepSheetRivalStreamer, Tag) == 0x30, "uiRepSheetRivalStreamer::Tag");
static_assert(offsetof(uiRepSheetRivalStreamer, BG) == 0x34, "uiRepSheetRivalStreamer::BG");

struct Showcase : MenuScreen
{
	FECarRecord* car; // 0x002C
	FEImage* pTagImg; // 0x0030
	uiRepSheetRivalStreamer RivalStreamer; // 0x0034
};
static_assert(sizeof(Showcase) == 0x6C, "Showcase size");
static_assert(offsetof(Showcase, car) == 0x2C, "Showcase::car");
static_assert(offsetof(Showcase, pTagImg) == 0x30, "Showcase::pTagImg");
static_assert(offsetof(Showcase, RivalStreamer) == 0x34, "Showcase::RivalStreamer");

#pragma pack(pop)
