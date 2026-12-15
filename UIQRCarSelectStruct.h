#pragma once

#pragma pack(push, 1)

struct SelectableCar : bTNode<SelectableCar>
{
	unsigned int mHandle; // 0x0008
	bool bLocked; // 0x000C
	char _pad00D[0x3];
};
static_assert(sizeof(SelectableCar) == 0x10, "SelectableCar size");
static_assert(offsetof(SelectableCar, mHandle) == 0x8, "SelectableCar::mHandle");
static_assert(offsetof(SelectableCar, bLocked) == 0xC, "SelectableCar::bLocked");

struct QRCarSelectBustedManager
{
	void* vtable; // 0x0000
	FECareerRecord* WorkingCareerRecord; // 0x0004
	FECarRecord* WorkingCarRecord; // 0x0008
	int Flags; // 0x000C QRCarSelectBustedManager_eBustedAnimationTypes
	unsigned int ImpoundStampHash; // 0x0010
	char* ParentPkg; // 0x0014
	bool bWantsImpound; // 0x0018
	char _pad019[0x3];
};
static_assert(sizeof(QRCarSelectBustedManager) == 0x1C, "QRCarSelectBustedManager size");
static_assert(offsetof(QRCarSelectBustedManager, vtable) == 0x0, "QRCarSelectBustedManager::vtable");
static_assert(offsetof(QRCarSelectBustedManager, WorkingCareerRecord) == 0x4, "QRCarSelectBustedManager::WorkingCareerRecord");
static_assert(offsetof(QRCarSelectBustedManager, WorkingCarRecord) == 0x8, "QRCarSelectBustedManager::WorkingCarRecord");
static_assert(offsetof(QRCarSelectBustedManager, Flags) == 0xC, "QRCarSelectBustedManager::Flags");
static_assert(offsetof(QRCarSelectBustedManager, ImpoundStampHash) == 0x10, "QRCarSelectBustedManager::ImpoundStampHash");
static_assert(offsetof(QRCarSelectBustedManager, ParentPkg) == 0x14, "QRCarSelectBustedManager::ParentPkg");
static_assert(offsetof(QRCarSelectBustedManager, bWantsImpound) == 0x18, "QRCarSelectBustedManager::bWantsImpound");

struct UIQRCarSelect : MenuScreen
{
	bTList<SelectableCar> FilteredCarsList; // 0x002C
	SelectableCar* pSelectedCar; // 0x0034
	Timer tLastEventTimer; // 0x0038
	FEImage* pManuLogo; // 0x003C
	FEImage* pCarBadge; // 0x0040
	FEString* pCarName; // 0x0044
	FEString* pCarNameShadow; // 0x0048
	FEString* pFilter; // 0x004C
	unsigned int ListHandles[6]; // 0x0050
	unsigned int originalCar; // 0x0068
	QRCarSelectBustedManager TheBustedManager; // 0x006C
	CustomizeMeter TheHeatMeter; // 0x0088
	TwoStageSlider AccelerationSlider; // 0x00D8
	TwoStageSlider TopSpeedSlider; // 0x011C
	TwoStageSlider HandlingSlider; // 0x0160
	bool bLoadingBarActive; // 0x01A4
	bool bShowcaseMode; // 0x01A5
	char _pad1A6[0x2];
	int iPlayerNum; // 0x01A8
	int filter; // 0x01AC
	unsigned int iPrevButtonMsg; // 0x01B0
};
static_assert(sizeof(UIQRCarSelect) == 0x1B4, "UIQRCarSelect size");
static_assert(offsetof(UIQRCarSelect, FilteredCarsList) == 0x2C, "UIQRCarSelect::FilteredCarsList");
static_assert(offsetof(UIQRCarSelect, pSelectedCar) == 0x34, "UIQRCarSelect::pSelectedCar");
static_assert(offsetof(UIQRCarSelect, tLastEventTimer) == 0x38, "UIQRCarSelect::tLastEventTimer");
static_assert(offsetof(UIQRCarSelect, pManuLogo) == 0x3C, "UIQRCarSelect::pManuLogo");
static_assert(offsetof(UIQRCarSelect, pCarBadge) == 0x40, "UIQRCarSelect::pCarBadge");
static_assert(offsetof(UIQRCarSelect, pCarName) == 0x44, "UIQRCarSelect::pCarName");
static_assert(offsetof(UIQRCarSelect, pCarNameShadow) == 0x48, "UIQRCarSelect::pCarNameShadow");
static_assert(offsetof(UIQRCarSelect, pFilter) == 0x4C, "UIQRCarSelect::pFilter");
static_assert(offsetof(UIQRCarSelect, ListHandles) == 0x50, "UIQRCarSelect::ListHandles");
static_assert(offsetof(UIQRCarSelect, originalCar) == 0x68, "UIQRCarSelect::originalCar");
static_assert(offsetof(UIQRCarSelect, TheBustedManager) == 0x6C, "UIQRCarSelect::TheBustedManager");
static_assert(offsetof(UIQRCarSelect, TheHeatMeter) == 0x88, "UIQRCarSelect::TheHeatMeter");
static_assert(offsetof(UIQRCarSelect, AccelerationSlider) == 0xD8, "UIQRCarSelect::AccelerationSlider");
static_assert(offsetof(UIQRCarSelect, TopSpeedSlider) == 0x11C, "UIQRCarSelect::TopSpeedSlider");
static_assert(offsetof(UIQRCarSelect, HandlingSlider) == 0x160, "UIQRCarSelect::HandlingSlider");
static_assert(offsetof(UIQRCarSelect, bLoadingBarActive) == 0x1A4, "UIQRCarSelect::bLoadingBarActive");
static_assert(offsetof(UIQRCarSelect, bShowcaseMode) == 0x1A5, "UIQRCarSelect::bShowcaseMode");
static_assert(offsetof(UIQRCarSelect, iPlayerNum) == 0x1A8, "UIQRCarSelect::iPlayerNum");
static_assert(offsetof(UIQRCarSelect, filter) == 0x1AC, "UIQRCarSelect::filter");
static_assert(offsetof(UIQRCarSelect, iPrevButtonMsg) == 0x1B0, "UIQRCarSelect::iPrevButtonMsg");

#pragma pack(pop)
