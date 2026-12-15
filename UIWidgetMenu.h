#pragma once

#pragma pack(push, 1)

struct UIWidgetMenu : MenuScreen
{
	bTList<FEWidget> Options; // 0x002C
	FEWidget* pCurrentOption; // 0x0034
	FEWidget* pViewTop; // 0x0038
	FEObject* pTitleMaster; // 0x003C
	FEObject* pDataMaster; // 0x0040
	FEObject* pPrevButtonObj; // 0x0044
	FEString* pDoneText; // 0x0048
	FEObject* pDone; // 0x004C
	FEObject* pCursor; // 0x0050
	FEScrollBar ScrollBar; // 0x0054
	const char* pTitleName; // 0x00B0
	const char* pDataName; // 0x00B4
	const char* pDataImageName; // 0x00B8
	const char* pBackingName; // 0x00BC
	const char* pLeftArrowName; // 0x00C0
	const char* pRightArrowName; // 0x00C4
	const char* pSliderName; // 0x00C8
	float vWidgetStartPos[2]; // 0x00CC bVector2
	float vLastWidgetPos[2]; // 0x00D4 bVector2
	float vWidgetSize[2]; // 0x00DC bVector2
	float vMaxTitleSize[2]; // 0x00E4 bVector2
	float vMaxDataSize[2]; // 0x00EC bVector2
	float vDataPos[2]; // 0x00F4 bVector2
	float vWidgetSpacing[2]; // 0x00FC bVector2
	unsigned int iIndexToAdd; // 0x0104
	unsigned int iLastSelectedIndex; // 0x0108
	unsigned int iMaxWidgetsOnScreen; // 0x010C
	unsigned int iPrevButtonMessage; // 0x0110
	unsigned int iPrevParam1; // 0x0114
	unsigned int iPrevParam2; // 0x0118
	bool bScrollWrapped; // 0x011C
	bool bCurrentOptionSet; // 0x011D
	bool bHasScrollBar; // 0x011E
	bool bViewNeedsSync; // 0x011F
	bool bAllowScroll; // 0x0120
	char _pad121[0x3];
};
static_assert(sizeof(UIWidgetMenu) == 0x124, "UIWidgetMenu size");
static_assert(offsetof(UIWidgetMenu, Options) == 0x2C, "UIWidgetMenu::Options");
static_assert(offsetof(UIWidgetMenu, pCurrentOption) == 0x34, "UIWidgetMenu::pCurrentOption");
static_assert(offsetof(UIWidgetMenu, pViewTop) == 0x38, "UIWidgetMenu::pViewTop");
static_assert(offsetof(UIWidgetMenu, pTitleMaster) == 0x3C, "UIWidgetMenu::pTitleMaster");
static_assert(offsetof(UIWidgetMenu, pDataMaster) == 0x40, "UIWidgetMenu::pDataMaster");
static_assert(offsetof(UIWidgetMenu, pPrevButtonObj) == 0x44, "UIWidgetMenu::pPrevButtonObj");
static_assert(offsetof(UIWidgetMenu, pDoneText) == 0x48, "UIWidgetMenu::pDoneText");
static_assert(offsetof(UIWidgetMenu, pDone) == 0x4C, "UIWidgetMenu::pDone");
static_assert(offsetof(UIWidgetMenu, pCursor) == 0x50, "UIWidgetMenu::pCursor");
static_assert(offsetof(UIWidgetMenu, ScrollBar) == 0x54, "UIWidgetMenu::ScrollBar");
static_assert(offsetof(UIWidgetMenu, pTitleName) == 0xB0, "UIWidgetMenu::pTitleName");
static_assert(offsetof(UIWidgetMenu, pDataName) == 0xB4, "UIWidgetMenu::pDataName");
static_assert(offsetof(UIWidgetMenu, pDataImageName) == 0xB8, "UIWidgetMenu::pDataImageName");
static_assert(offsetof(UIWidgetMenu, pBackingName) == 0xBC, "UIWidgetMenu::pBackingName");
static_assert(offsetof(UIWidgetMenu, pLeftArrowName) == 0xC0, "UIWidgetMenu::pLeftArrowName");
static_assert(offsetof(UIWidgetMenu, pRightArrowName) == 0xC4, "UIWidgetMenu::pRightArrowName");
static_assert(offsetof(UIWidgetMenu, pSliderName) == 0xC8, "UIWidgetMenu::pSliderName");
static_assert(offsetof(UIWidgetMenu, vWidgetStartPos) == 0xCC, "UIWidgetMenu::vWidgetStartPos");
static_assert(offsetof(UIWidgetMenu, vLastWidgetPos) == 0xD4, "UIWidgetMenu::vLastWidgetPos");
static_assert(offsetof(UIWidgetMenu, vWidgetSize) == 0xDC, "UIWidgetMenu::vWidgetSize");
static_assert(offsetof(UIWidgetMenu, vMaxTitleSize) == 0xE4, "UIWidgetMenu::vMaxTitleSize");
static_assert(offsetof(UIWidgetMenu, vMaxDataSize) == 0xEC, "UIWidgetMenu::vMaxDataSize");
static_assert(offsetof(UIWidgetMenu, vDataPos) == 0xF4, "UIWidgetMenu::vDataPos");
static_assert(offsetof(UIWidgetMenu, vWidgetSpacing) == 0xFC, "UIWidgetMenu::vWidgetSpacing");
static_assert(offsetof(UIWidgetMenu, iIndexToAdd) == 0x104, "UIWidgetMenu::iIndexToAdd");
static_assert(offsetof(UIWidgetMenu, iLastSelectedIndex) == 0x108, "UIWidgetMenu::iLastSelectedIndex");
static_assert(offsetof(UIWidgetMenu, iMaxWidgetsOnScreen) == 0x10C, "UIWidgetMenu::iMaxWidgetsOnScreen");
static_assert(offsetof(UIWidgetMenu, iPrevButtonMessage) == 0x110, "UIWidgetMenu::iPrevButtonMessage");
static_assert(offsetof(UIWidgetMenu, iPrevParam1) == 0x114, "UIWidgetMenu::iPrevParam1");
static_assert(offsetof(UIWidgetMenu, iPrevParam2) == 0x118, "UIWidgetMenu::iPrevParam2");
static_assert(offsetof(UIWidgetMenu, bScrollWrapped) == 0x11C, "UIWidgetMenu::bScrollWrapped");
static_assert(offsetof(UIWidgetMenu, bCurrentOptionSet) == 0x11D, "UIWidgetMenu::bCurrentOptionSet");
static_assert(offsetof(UIWidgetMenu, bHasScrollBar) == 0x11E, "UIWidgetMenu::bHasScrollBar");
static_assert(offsetof(UIWidgetMenu, bViewNeedsSync) == 0x11F, "UIWidgetMenu::bViewNeedsSync");
static_assert(offsetof(UIWidgetMenu, bAllowScroll) == 0x120, "UIWidgetMenu::bAllowScroll");

#pragma pack(pop)
