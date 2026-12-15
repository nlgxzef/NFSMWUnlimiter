#pragma once

// IconOption and the option classes derived from it.
// Options are bNode list items with the vtable first: IconOption* <-> bNode* conversions adjust by 4 (C-style/static casts do it).

#pragma pack(push, 1)

struct IconOption : bTNode<IconOption>
{
	unsigned int Item; // 0x000C
	FEObject* FEngObject; // 0x0010
	float XPos; // 0x0014
	float YPos; // 0x0018
	unsigned int OriginalColor; // 0x001C
	bool IsGreyOut; // 0x0020
	bool IsFlashable; // 0x0021
	bool Locked; // 0x0022
	char _pad023[0x1];
	float OrigWidth; // 0x0024
	float OrigHeight; // 0x0028
	unsigned int NameHash; // 0x002C
	unsigned int DescHash; // 0x0030
	float fScaleToPcnt; // 0x0034
	float fScaleStartSecs; // 0x0038
	float fScaleDurSecs; // 0x003C
	float fScaleAtStart; // 0x0040
	bool bAnimComplete; // 0x0044
	bool bReactImmediately; // 0x0045
	bool bIsTutorialAvailable; // 0x0046
	char _pad047[0x1];
	const char* pTutorialMovieName; // 0x0048

	virtual ~IconOption() {}
};
static_assert(sizeof(IconOption) == 0x4C, "IconOption size");
static_assert(offsetof(IconOption, Item) == 0xC, "IconOption::Item");
static_assert(offsetof(IconOption, FEngObject) == 0x10, "IconOption::FEngObject");
static_assert(offsetof(IconOption, XPos) == 0x14, "IconOption::XPos");
static_assert(offsetof(IconOption, YPos) == 0x18, "IconOption::YPos");
static_assert(offsetof(IconOption, OriginalColor) == 0x1C, "IconOption::OriginalColor");
static_assert(offsetof(IconOption, IsGreyOut) == 0x20, "IconOption::IsGreyOut");
static_assert(offsetof(IconOption, IsFlashable) == 0x21, "IconOption::IsFlashable");
static_assert(offsetof(IconOption, Locked) == 0x22, "IconOption::Locked");
static_assert(offsetof(IconOption, OrigWidth) == 0x24, "IconOption::OrigWidth");
static_assert(offsetof(IconOption, OrigHeight) == 0x28, "IconOption::OrigHeight");
static_assert(offsetof(IconOption, NameHash) == 0x2C, "IconOption::NameHash");
static_assert(offsetof(IconOption, DescHash) == 0x30, "IconOption::DescHash");
static_assert(offsetof(IconOption, fScaleToPcnt) == 0x34, "IconOption::fScaleToPcnt");
static_assert(offsetof(IconOption, fScaleStartSecs) == 0x38, "IconOption::fScaleStartSecs");
static_assert(offsetof(IconOption, fScaleDurSecs) == 0x3C, "IconOption::fScaleDurSecs");
static_assert(offsetof(IconOption, fScaleAtStart) == 0x40, "IconOption::fScaleAtStart");
static_assert(offsetof(IconOption, bAnimComplete) == 0x44, "IconOption::bAnimComplete");
static_assert(offsetof(IconOption, bReactImmediately) == 0x45, "IconOption::bReactImmediately");
static_assert(offsetof(IconOption, bIsTutorialAvailable) == 0x46, "IconOption::bIsTutorialAvailable");
static_assert(offsetof(IconOption, pTutorialMovieName) == 0x48, "IconOption::pTutorialMovieName");

struct CustomizePartOption : IconOption
{
	SelectablePart* ThePart; // 0x004C
	unsigned int UnlockBlurb; // 0x0050
};
static_assert(sizeof(CustomizePartOption) == 0x54, "CustomizePartOption size");
static_assert(offsetof(CustomizePartOption, ThePart) == 0x4C, "CustomizePartOption::ThePart");
static_assert(offsetof(CustomizePartOption, UnlockBlurb) == 0x50, "CustomizePartOption::UnlockBlurb");

struct CustomizeMainOption : IconOption
{
	const char* ToPkg; // 0x004C
	unsigned int Category; // 0x0050
	eCustomizePartState UnlockStatus; // 0x0054
};
static_assert(sizeof(CustomizeMainOption) == 0x58, "CustomizeMainOption size");
static_assert(offsetof(CustomizeMainOption, ToPkg) == 0x4C, "CustomizeMainOption::ToPkg");
static_assert(offsetof(CustomizeMainOption, Category) == 0x50, "CustomizeMainOption::Category");
static_assert(offsetof(CustomizeMainOption, UnlockStatus) == 0x54, "CustomizeMainOption::UnlockStatus");

struct SetStockPartOption : CustomizeMainOption
{
	SelectablePart* StockPart; // 0x0058
};
static_assert(sizeof(SetStockPartOption) == 0x5C, "SetStockPartOption size");
static_assert(offsetof(SetStockPartOption, StockPart) == 0x58, "SetStockPartOption::StockPart");

struct HUDColorOption : IconOption
{
	SelectablePart* ThePart; // 0x004C
	unsigned int color; // 0x0050
};
static_assert(sizeof(HUDColorOption) == 0x54, "HUDColorOption size");
static_assert(offsetof(HUDColorOption, ThePart) == 0x4C, "HUDColorOption::ThePart");
static_assert(offsetof(HUDColorOption, color) == 0x50, "HUDColorOption::color");

struct HUDLayerOption : CustomizePartOption
{
	unsigned int HUDLayer; // 0x0054
	bTList<SelectablePart> TheColors; // 0x0058
	SelectablePart* SelectedPart; // 0x0060
};
static_assert(sizeof(HUDLayerOption) == 0x64, "HUDLayerOption size");
static_assert(offsetof(HUDLayerOption, HUDLayer) == 0x54, "HUDLayerOption::HUDLayer");
static_assert(offsetof(HUDLayerOption, TheColors) == 0x58, "HUDLayerOption::TheColors");
static_assert(offsetof(HUDLayerOption, SelectedPart) == 0x60, "HUDLayerOption::SelectedPart");

#pragma pack(pop)
