#pragma once

#pragma pack(push, 1)

struct cSlider
{
	void* vtable; // 0x0000
	FEImage* pBase; // 0x0004
	FEImage* pFillBar; // 0x0008
	FEImage* pHandle; // 0x000C
	FEImage* pLeftCap; // 0x0010
	FEImage* pRightCap; // 0x0014
	FEString* pValue; // 0x0018
	float fMaxValue; // 0x001C
	float fMinValue; // 0x0020
	float fPrevValue; // 0x0024
	float fCurValue; // 0x0028
	float fDesiredValue; // 0x002C
	float fIncrement; // 0x0030
	float fRange; // 0x0034
	float fInnerOffset; // 0x0038
};
static_assert(sizeof(cSlider) == 0x3C, "cSlider size");
static_assert(offsetof(cSlider, vtable) == 0x0, "cSlider::vtable");
static_assert(offsetof(cSlider, pBase) == 0x4, "cSlider::pBase");
static_assert(offsetof(cSlider, pFillBar) == 0x8, "cSlider::pFillBar");
static_assert(offsetof(cSlider, pHandle) == 0xC, "cSlider::pHandle");
static_assert(offsetof(cSlider, pLeftCap) == 0x10, "cSlider::pLeftCap");
static_assert(offsetof(cSlider, pRightCap) == 0x14, "cSlider::pRightCap");
static_assert(offsetof(cSlider, pValue) == 0x18, "cSlider::pValue");
static_assert(offsetof(cSlider, fMaxValue) == 0x1C, "cSlider::fMaxValue");
static_assert(offsetof(cSlider, fMinValue) == 0x20, "cSlider::fMinValue");
static_assert(offsetof(cSlider, fPrevValue) == 0x24, "cSlider::fPrevValue");
static_assert(offsetof(cSlider, fCurValue) == 0x28, "cSlider::fCurValue");
static_assert(offsetof(cSlider, fDesiredValue) == 0x2C, "cSlider::fDesiredValue");
static_assert(offsetof(cSlider, fIncrement) == 0x30, "cSlider::fIncrement");
static_assert(offsetof(cSlider, fRange) == 0x34, "cSlider::fRange");
static_assert(offsetof(cSlider, fInnerOffset) == 0x38, "cSlider::fInnerOffset");

struct TwoStageSlider : cSlider
{
	FEImage* pPreviewBar; // 0x003C
	float fPreviewValue; // 0x0040
};
static_assert(sizeof(TwoStageSlider) == 0x44, "TwoStageSlider size");
static_assert(offsetof(TwoStageSlider, pPreviewBar) == 0x3C, "TwoStageSlider::pPreviewBar");
static_assert(offsetof(TwoStageSlider, fPreviewValue) == 0x40, "TwoStageSlider::fPreviewValue");

#pragma pack(pop)
