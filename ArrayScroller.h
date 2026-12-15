#pragma once

#pragma pack(push, 1)

struct ArrayScripts
{
	void* vtable; // 0x0000
	unsigned int greyHash; // 0x0004
	unsigned int normHash; // 0x0008
	unsigned int highHash; // 0x000C
	unsigned int unHighHash; // 0x0010
};
static_assert(sizeof(ArrayScripts) == 0x14, "ArrayScripts size");
static_assert(offsetof(ArrayScripts, vtable) == 0x0, "ArrayScripts::vtable");
static_assert(offsetof(ArrayScripts, greyHash) == 0x4, "ArrayScripts::greyHash");
static_assert(offsetof(ArrayScripts, normHash) == 0x8, "ArrayScripts::normHash");
static_assert(offsetof(ArrayScripts, highHash) == 0xC, "ArrayScripts::highHash");
static_assert(offsetof(ArrayScripts, unHighHash) == 0x10, "ArrayScripts::unHighHash");

struct ArraySlot : bTNode<ArraySlot>
{
	FEObject* FEngObject; // 0x000C
	ArrayScripts* scripts; // 0x0010

	virtual ~ArraySlot() {}
};
static_assert(sizeof(ArraySlot) == 0x14, "ArraySlot size");
static_assert(offsetof(ArraySlot, FEngObject) == 0xC, "ArraySlot::FEngObject");
static_assert(offsetof(ArraySlot, scripts) == 0x10, "ArraySlot::scripts");

struct ArrayDatum : bTNode<ArrayDatum>
{
	unsigned int hash; // 0x000C
	unsigned int desc; // 0x0010
	bool enabled; // 0x0014
	bool greyedOut; // 0x0015
	bool locked; // 0x0016
	bool checked; // 0x0017

	virtual ~ArrayDatum() {}
};
static_assert(sizeof(ArrayDatum) == 0x18, "ArrayDatum size");
static_assert(offsetof(ArrayDatum, hash) == 0xC, "ArrayDatum::hash");
static_assert(offsetof(ArrayDatum, desc) == 0x10, "ArrayDatum::desc");
static_assert(offsetof(ArrayDatum, enabled) == 0x14, "ArrayDatum::enabled");
static_assert(offsetof(ArrayDatum, greyedOut) == 0x15, "ArrayDatum::greyedOut");
static_assert(offsetof(ArrayDatum, locked) == 0x16, "ArrayDatum::locked");
static_assert(offsetof(ArrayDatum, checked) == 0x17, "ArrayDatum::checked");

struct CustomizePaintDatum : ArrayDatum
{
	SelectablePart* ThePart; // 0x0018
	unsigned int UnlockBlurb; // 0x001C
};
static_assert(sizeof(CustomizePaintDatum) == 0x20, "CustomizePaintDatum size");
static_assert(offsetof(CustomizePaintDatum, ThePart) == 0x18, "CustomizePaintDatum::ThePart");
static_assert(offsetof(CustomizePaintDatum, UnlockBlurb) == 0x1C, "CustomizePaintDatum::UnlockBlurb");

struct ArrayScroller
{
	void* vtable; // 0x0000
	bool bShouldPlaySound; // 0x0004
	char _pad005[0x3];
	bTList<ArraySlot> slots; // 0x0008
	bTList<ArrayDatum> data; // 0x0010
	ArrayDatum* currentDatum; // 0x0018
	int startDatum; // 0x001C
	int width; // 0x0020
	int height; // 0x0024
	unsigned int descLabel; // 0x0028
	const char* pkg_name; // 0x002C
	FEPackage* pkg; // 0x0030
	FEScrollBar ScrollBar; // 0x0034
	FEObject* pScrollRegion; // 0x0090
	bool bSelectableArray; // 0x0094
	char _pad095[0x3];
	ArrayScripts scripts; // 0x0098
	unsigned int mouseDownMsg; // 0x00AC
	bool bInClickToSelectMode; // 0x00B0
	char _pad0B1[0x3];
};
static_assert(sizeof(ArrayScroller) == 0xB4, "ArrayScroller size");
static_assert(offsetof(ArrayScroller, vtable) == 0x0, "ArrayScroller::vtable");
static_assert(offsetof(ArrayScroller, bShouldPlaySound) == 0x4, "ArrayScroller::bShouldPlaySound");
static_assert(offsetof(ArrayScroller, slots) == 0x8, "ArrayScroller::slots");
static_assert(offsetof(ArrayScroller, data) == 0x10, "ArrayScroller::data");
static_assert(offsetof(ArrayScroller, currentDatum) == 0x18, "ArrayScroller::currentDatum");
static_assert(offsetof(ArrayScroller, startDatum) == 0x1C, "ArrayScroller::startDatum");
static_assert(offsetof(ArrayScroller, width) == 0x20, "ArrayScroller::width");
static_assert(offsetof(ArrayScroller, height) == 0x24, "ArrayScroller::height");
static_assert(offsetof(ArrayScroller, descLabel) == 0x28, "ArrayScroller::descLabel");
static_assert(offsetof(ArrayScroller, pkg_name) == 0x2C, "ArrayScroller::pkg_name");
static_assert(offsetof(ArrayScroller, pkg) == 0x30, "ArrayScroller::pkg");
static_assert(offsetof(ArrayScroller, ScrollBar) == 0x34, "ArrayScroller::ScrollBar");
static_assert(offsetof(ArrayScroller, pScrollRegion) == 0x90, "ArrayScroller::pScrollRegion");
static_assert(offsetof(ArrayScroller, bSelectableArray) == 0x94, "ArrayScroller::bSelectableArray");
static_assert(offsetof(ArrayScroller, scripts) == 0x98, "ArrayScroller::scripts");
static_assert(offsetof(ArrayScroller, mouseDownMsg) == 0xAC, "ArrayScroller::mouseDownMsg");
static_assert(offsetof(ArrayScroller, bInClickToSelectMode) == 0xB0, "ArrayScroller::bInClickToSelectMode");

#pragma pack(pop)
