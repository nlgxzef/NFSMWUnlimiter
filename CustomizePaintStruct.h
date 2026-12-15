#pragma once

#pragma pack(push, 1)

struct CustomizePaint : CustomizationScreen
{
	int TheFilter; // 0x01BC
	int SelectedIndex[3]; // 0x01C0
	CustomizePartOption MatchingPaint; // 0x01CC
	ArrayScroller ThePaints; // 0x0220
	SelectablePart* VinylColors[3]; // 0x02D4
	int NumRemapColors; // 0x02E0
};
static_assert(sizeof(CustomizePaint) == 0x2E4, "CustomizePaint size");
static_assert(offsetof(CustomizePaint, TheFilter) == 0x1BC, "CustomizePaint::TheFilter");
static_assert(offsetof(CustomizePaint, SelectedIndex) == 0x1C0, "CustomizePaint::SelectedIndex");
static_assert(offsetof(CustomizePaint, MatchingPaint) == 0x1CC, "CustomizePaint::MatchingPaint");
static_assert(offsetof(CustomizePaint, ThePaints) == 0x220, "CustomizePaint::ThePaints");
static_assert(offsetof(CustomizePaint, VinylColors) == 0x2D4, "CustomizePaint::VinylColors");
static_assert(offsetof(CustomizePaint, NumRemapColors) == 0x2E0, "CustomizePaint::NumRemapColors");

#pragma pack(pop)
