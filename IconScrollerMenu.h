#pragma once

#pragma pack(push, 1)

struct IconScrollerMenu : MenuScreen
{
	IconScroller Options; // 0x002C
	bool bWasLeftMouseDown; // 0x0128
	bool bFadeInIconsImmediately; // 0x0129
	char _pad12A[0x2];
	FEString* pOptionName; // 0x012C
	FEString* pOptionNameShadow; // 0x0130
	FEString* pOptionDesc; // 0x0134
	unsigned int PrevButtonMessage; // 0x0138
	FEObject* PrevButtonObj; // 0x013C
	unsigned int PrevParam1; // 0x0140
	unsigned int PrevParam2; // 0x0144
};
static_assert(sizeof(IconScrollerMenu) == 0x148, "IconScrollerMenu size");
static_assert(offsetof(IconScrollerMenu, Options) == 0x2C, "IconScrollerMenu::Options");
static_assert(offsetof(IconScrollerMenu, bWasLeftMouseDown) == 0x128, "IconScrollerMenu::bWasLeftMouseDown");
static_assert(offsetof(IconScrollerMenu, bFadeInIconsImmediately) == 0x129, "IconScrollerMenu::bFadeInIconsImmediately");
static_assert(offsetof(IconScrollerMenu, pOptionName) == 0x12C, "IconScrollerMenu::pOptionName");
static_assert(offsetof(IconScrollerMenu, pOptionNameShadow) == 0x130, "IconScrollerMenu::pOptionNameShadow");
static_assert(offsetof(IconScrollerMenu, pOptionDesc) == 0x134, "IconScrollerMenu::pOptionDesc");
static_assert(offsetof(IconScrollerMenu, PrevButtonMessage) == 0x138, "IconScrollerMenu::PrevButtonMessage");
static_assert(offsetof(IconScrollerMenu, PrevButtonObj) == 0x13C, "IconScrollerMenu::PrevButtonObj");
static_assert(offsetof(IconScrollerMenu, PrevParam1) == 0x140, "IconScrollerMenu::PrevParam1");
static_assert(offsetof(IconScrollerMenu, PrevParam2) == 0x144, "IconScrollerMenu::PrevParam2");

#pragma pack(pop)
