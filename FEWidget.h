#pragma once

#pragma pack(push, 1)

struct FEWidget : bTNode<FEWidget>
{
	float vTopLeft[2]; // 0x000C bVector2
	float vSize[2]; // 0x0014 bVector2
	float vBackingOffset[2]; // 0x001C bVector2
	FEObject* pBacking; // 0x0024
	bool bEnabled; // 0x0028
	bool bHidden; // 0x0029
	bool bMovedLastUpdate; // 0x002A
	char _pad02B[0x1];

	virtual ~FEWidget() {}
};
static_assert(sizeof(FEWidget) == 0x2C, "FEWidget size");
static_assert(offsetof(FEWidget, vTopLeft) == 0xC, "FEWidget::vTopLeft");
static_assert(offsetof(FEWidget, vSize) == 0x14, "FEWidget::vSize");
static_assert(offsetof(FEWidget, vBackingOffset) == 0x1C, "FEWidget::vBackingOffset");
static_assert(offsetof(FEWidget, pBacking) == 0x24, "FEWidget::pBacking");
static_assert(offsetof(FEWidget, bEnabled) == 0x28, "FEWidget::bEnabled");
static_assert(offsetof(FEWidget, bHidden) == 0x29, "FEWidget::bHidden");
static_assert(offsetof(FEWidget, bMovedLastUpdate) == 0x2A, "FEWidget::bMovedLastUpdate");

struct FEStatWidget : FEWidget
{
	FEString* pTitle; // 0x002C
	FEString* pData; // 0x0030
	float vMaxTitleSize[2]; // 0x0034 bVector2
	float vMaxDataSize[2]; // 0x003C bVector2
	float vDataPos[2]; // 0x0044 bVector2
};
static_assert(sizeof(FEStatWidget) == 0x4C, "FEStatWidget size");
static_assert(offsetof(FEStatWidget, pTitle) == 0x2C, "FEStatWidget::pTitle");
static_assert(offsetof(FEStatWidget, pData) == 0x30, "FEStatWidget::pData");
static_assert(offsetof(FEStatWidget, vMaxTitleSize) == 0x34, "FEStatWidget::vMaxTitleSize");
static_assert(offsetof(FEStatWidget, vMaxDataSize) == 0x3C, "FEStatWidget::vMaxDataSize");
static_assert(offsetof(FEStatWidget, vDataPos) == 0x44, "FEStatWidget::vDataPos");

#pragma pack(pop)
