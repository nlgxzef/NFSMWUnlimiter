#pragma once

#pragma pack(push, 1)

struct IconScroller : IconPanel
{
	IconOption* HeadBookEnd; // 0x002C
	IconOption* TailBookEnd; // 0x0030
	FEScrollBar ScrollBar; // 0x0034
	tCubic1D AnimateCubic; // 0x0090
	int AlignmentToSelected; // 0x00BC eScrollerAlignment
	int iNumBookEnds; // 0x00C0
	int iNumVisible; // 0x00C4
	int iCurSelectedIndex; // 0x00C8
	float fWidth; // 0x00CC
	float fHeight; // 0x00D0
	float fXCenter; // 0x00D4
	float fYCenter; // 0x00D8
	float fPulseState; // 0x00DC
	float fCurrentAddPos; // 0x00E0
	float fCurFadeTime; // 0x00E4
	float fMaxFadeTime; // 0x00E8
	bool bAllowColorAnim; // 0x00EC
	bool bFadingIn; // 0x00ED
	bool bFadingOut; // 0x00EE
	bool bInitialized; // 0x00EF
	bool bDelayUpdate; // 0x00F0
	char _pad0F1[0x3];
	unsigned int IdleColor; // 0x00F4
	unsigned int FadeColor; // 0x00F8
};
static_assert(sizeof(IconScroller) == 0xFC, "IconScroller size");
static_assert(offsetof(IconScroller, HeadBookEnd) == 0x2C, "IconScroller::HeadBookEnd");
static_assert(offsetof(IconScroller, TailBookEnd) == 0x30, "IconScroller::TailBookEnd");
static_assert(offsetof(IconScroller, ScrollBar) == 0x34, "IconScroller::ScrollBar");
static_assert(offsetof(IconScroller, AnimateCubic) == 0x90, "IconScroller::AnimateCubic");
static_assert(offsetof(IconScroller, AlignmentToSelected) == 0xBC, "IconScroller::AlignmentToSelected");
static_assert(offsetof(IconScroller, iNumBookEnds) == 0xC0, "IconScroller::iNumBookEnds");
static_assert(offsetof(IconScroller, iNumVisible) == 0xC4, "IconScroller::iNumVisible");
static_assert(offsetof(IconScroller, iCurSelectedIndex) == 0xC8, "IconScroller::iCurSelectedIndex");
static_assert(offsetof(IconScroller, fWidth) == 0xCC, "IconScroller::fWidth");
static_assert(offsetof(IconScroller, fHeight) == 0xD0, "IconScroller::fHeight");
static_assert(offsetof(IconScroller, fXCenter) == 0xD4, "IconScroller::fXCenter");
static_assert(offsetof(IconScroller, fYCenter) == 0xD8, "IconScroller::fYCenter");
static_assert(offsetof(IconScroller, fPulseState) == 0xDC, "IconScroller::fPulseState");
static_assert(offsetof(IconScroller, fCurrentAddPos) == 0xE0, "IconScroller::fCurrentAddPos");
static_assert(offsetof(IconScroller, fCurFadeTime) == 0xE4, "IconScroller::fCurFadeTime");
static_assert(offsetof(IconScroller, fMaxFadeTime) == 0xE8, "IconScroller::fMaxFadeTime");
static_assert(offsetof(IconScroller, bAllowColorAnim) == 0xEC, "IconScroller::bAllowColorAnim");
static_assert(offsetof(IconScroller, bFadingIn) == 0xED, "IconScroller::bFadingIn");
static_assert(offsetof(IconScroller, bFadingOut) == 0xEE, "IconScroller::bFadingOut");
static_assert(offsetof(IconScroller, bInitialized) == 0xEF, "IconScroller::bInitialized");
static_assert(offsetof(IconScroller, bDelayUpdate) == 0xF0, "IconScroller::bDelayUpdate");
static_assert(offsetof(IconScroller, IdleColor) == 0xF4, "IconScroller::IdleColor");
static_assert(offsetof(IconScroller, FadeColor) == 0xF8, "IconScroller::FadeColor");

#pragma pack(pop)
