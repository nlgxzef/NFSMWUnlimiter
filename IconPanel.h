#pragma once

#pragma pack(push, 1)

struct IconPanel
{
	void* vtable; // 0x0000
	bTList<IconOption> Options; // 0x0004 nodes are &IconOption::Next (option + 4)
	IconOption* pCurrentNode; // 0x000C
	FEObject* pMaster; // 0x0010
	FEObject* pScrollRegion; // 0x0014
	const char* pPackageName; // 0x0018
	const char* pButtonName; // 0x001C
	float fIconSpacing; // 0x0020
	int iIndexToAdd; // 0x0024
	bool bWrap; // 0x0028
	bool bHorizontal; // 0x0029
	bool bJustScrolled; // 0x002A
	bool bReactToInput; // 0x002B
};
static_assert(sizeof(IconPanel) == 0x2C, "IconPanel size");
static_assert(offsetof(IconPanel, vtable) == 0x0, "IconPanel::vtable");
static_assert(offsetof(IconPanel, Options) == 0x4, "IconPanel::Options");
static_assert(offsetof(IconPanel, pCurrentNode) == 0xC, "IconPanel::pCurrentNode");
static_assert(offsetof(IconPanel, pMaster) == 0x10, "IconPanel::pMaster");
static_assert(offsetof(IconPanel, pScrollRegion) == 0x14, "IconPanel::pScrollRegion");
static_assert(offsetof(IconPanel, pPackageName) == 0x18, "IconPanel::pPackageName");
static_assert(offsetof(IconPanel, pButtonName) == 0x1C, "IconPanel::pButtonName");
static_assert(offsetof(IconPanel, fIconSpacing) == 0x20, "IconPanel::fIconSpacing");
static_assert(offsetof(IconPanel, iIndexToAdd) == 0x24, "IconPanel::iIndexToAdd");
static_assert(offsetof(IconPanel, bWrap) == 0x28, "IconPanel::bWrap");
static_assert(offsetof(IconPanel, bHorizontal) == 0x29, "IconPanel::bHorizontal");
static_assert(offsetof(IconPanel, bJustScrolled) == 0x2A, "IconPanel::bJustScrolled");
static_assert(offsetof(IconPanel, bReactToInput) == 0x2B, "IconPanel::bReactToInput");

#pragma pack(pop)
