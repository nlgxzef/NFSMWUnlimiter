#pragma once

#pragma pack(push, 1)

struct FEScrollBar
{
	bool bVertical; // 0x0000
	bool bResizeHandle; // 0x0001
	bool bHandleGrabbed; // 0x0002
	bool bArrowsOnly; // 0x0003
	bool bVisible; // 0x0004
	char _pad005[0x3];
	float vGrabbedPos[2]; // 0x0008 bVector2
	float vCurPos[2]; // 0x0010 bVector2
	float vGrabOffset[2]; // 0x0018 bVector2
	float vBackingPos[2]; // 0x0020 bVector2
	float vBackingSize[2]; // 0x0028 bVector2
	float vHandleMinSize[2]; // 0x0030 bVector2
	float fSegSize; // 0x0038
	Timer ScrollTime; // 0x003C
	FEObject* pBacking; // 0x0040
	FEObject* pHandle; // 0x0044
	FEObject* pFirstArrow; // 0x0048
	FEObject* pSecondArrow; // 0x004C
	FEObject* pFirstBackingEnd; // 0x0050
	FEObject* pSecondBackingEnd; // 0x0054
	int unk_58_PCOnly; // 0x0058
};
static_assert(sizeof(FEScrollBar) == 0x5C, "FEScrollBar size");
static_assert(offsetof(FEScrollBar, bVertical) == 0x0, "FEScrollBar::bVertical");
static_assert(offsetof(FEScrollBar, bResizeHandle) == 0x1, "FEScrollBar::bResizeHandle");
static_assert(offsetof(FEScrollBar, bHandleGrabbed) == 0x2, "FEScrollBar::bHandleGrabbed");
static_assert(offsetof(FEScrollBar, bArrowsOnly) == 0x3, "FEScrollBar::bArrowsOnly");
static_assert(offsetof(FEScrollBar, bVisible) == 0x4, "FEScrollBar::bVisible");
static_assert(offsetof(FEScrollBar, vGrabbedPos) == 0x8, "FEScrollBar::vGrabbedPos");
static_assert(offsetof(FEScrollBar, vCurPos) == 0x10, "FEScrollBar::vCurPos");
static_assert(offsetof(FEScrollBar, vGrabOffset) == 0x18, "FEScrollBar::vGrabOffset");
static_assert(offsetof(FEScrollBar, vBackingPos) == 0x20, "FEScrollBar::vBackingPos");
static_assert(offsetof(FEScrollBar, vBackingSize) == 0x28, "FEScrollBar::vBackingSize");
static_assert(offsetof(FEScrollBar, vHandleMinSize) == 0x30, "FEScrollBar::vHandleMinSize");
static_assert(offsetof(FEScrollBar, fSegSize) == 0x38, "FEScrollBar::fSegSize");
static_assert(offsetof(FEScrollBar, ScrollTime) == 0x3C, "FEScrollBar::ScrollTime");
static_assert(offsetof(FEScrollBar, pBacking) == 0x40, "FEScrollBar::pBacking");
static_assert(offsetof(FEScrollBar, pHandle) == 0x44, "FEScrollBar::pHandle");
static_assert(offsetof(FEScrollBar, pFirstArrow) == 0x48, "FEScrollBar::pFirstArrow");
static_assert(offsetof(FEScrollBar, pSecondArrow) == 0x4C, "FEScrollBar::pSecondArrow");
static_assert(offsetof(FEScrollBar, pFirstBackingEnd) == 0x50, "FEScrollBar::pFirstBackingEnd");
static_assert(offsetof(FEScrollBar, pSecondBackingEnd) == 0x54, "FEScrollBar::pSecondBackingEnd");
static_assert(offsetof(FEScrollBar, unk_58_PCOnly) == 0x58, "FEScrollBar::unk_58_PCOnly");

#pragma pack(pop)
