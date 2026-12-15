#pragma once

#pragma pack(push, 1)

struct HudElement
{
	void* vtable; // 0x0000
	char _pad004[0x4];
	char Objects[0x8]; // 0x0008 bPList_FEObject
	const char* pPackageName; // 0x0010
	char _pad014[0x4];
	unsigned __int64 Mask; // 0x0018
	unsigned __int64 CurrentHudFeatures; // 0x0020
	bool mCurrentlySetVisible; // 0x0028
	char _pad029[0x7];
};
static_assert(sizeof(HudElement) == 0x30, "HudElement size");
static_assert(offsetof(HudElement, vtable) == 0x0, "HudElement::vtable");
static_assert(offsetof(HudElement, Objects) == 0x8, "HudElement::Objects");
static_assert(offsetof(HudElement, pPackageName) == 0x10, "HudElement::pPackageName");
static_assert(offsetof(HudElement, Mask) == 0x18, "HudElement::Mask");
static_assert(offsetof(HudElement, CurrentHudFeatures) == 0x20, "HudElement::CurrentHudFeatures");
static_assert(offsetof(HudElement, mCurrentlySetVisible) == 0x28, "HudElement::mCurrentlySetVisible");

struct UTL_IUnknown // UTL::COM IUnknown (renamed to avoid the Windows COM IUnknown)
{
	void* vtable; // 0x0000
	unsigned int* _mCOMObject; // 0x0004
};
static_assert(sizeof(UTL_IUnknown) == 0x8, "UTL_IUnknown size");
static_assert(offsetof(UTL_IUnknown, vtable) == 0x0, "UTL_IUnknown::vtable");
static_assert(offsetof(UTL_IUnknown, _mCOMObject) == 0x4, "UTL_IUnknown::_mCOMObject");

struct IPursuitBoard : UTL_IUnknown
{
};
static_assert(sizeof(IPursuitBoard) == 0x8, "IPursuitBoard size");

struct PursuitBoard : HudElement, IPursuitBoard
{
	bool mInPursuit; // 0x0038
	bool mIsHiding; // 0x0039
	char _pad03A[0x2];
	float mTimeUntilHidden; // 0x003C
	float mTimeUntilBusted; // 0x0040
	float mTimeUntilBackup; // 0x0044
	bool mIsInView; // 0x0048
	char _pad049[0x3];
	float mPursuitDuration; // 0x004C
	float mCooldownTimeRemaining; // 0x0050
	float mCooldownTimeRequired; // 0x0054
	int mNumCopsFullyEngaged; // 0x0058
	int mNumCopsDestroyed; // 0x005C
	int mNumCopsDamaged; // 0x0060
	int mTotalNumCopsInvolved; // 0x0064
	bool mHeliInvolved; // 0x0068
	char _pad069[0x3];
	int mPursuitRep; // 0x006C
	FEGroup* mpDataPursuitBoardGroup; // 0x0070
	FEGroup* mpDataPursuitMeterGroup; // 0x0074
	FEGroup* mpDataPursuitIconsGroup; // 0x0078
	FEGroup* mpDataPursuitSummaryGroup; // 0x007C
	FEGroup* mpDataPursuitCooldownMeterGroup; // 0x0080
	FEGroup* mpDataBackupTimerTextGroup; // 0x0084
	FEString* mpDataPursuitTimer; // 0x0088
	FEString* mpDataBackupTimer; // 0x008C
	FEString* mpDataPursuitCopsNumbers; // 0x0090
	FEString* mpDataCopsTakenOut; // 0x0094
	FEString* mpDataCopsDamaged; // 0x0098
	FEString* mpDataPursuitSummaryTotal; // 0x009C
	FEObject* mpDataBustedBar0; // 0x00A0
	FEObject* mpDataBustedBar1; // 0x00A4
	FEObject* mpDataBustedBar2; // 0x00A8
	FEObject* mpDataBustedBar3; // 0x00AC
	FEObject* mpDataBustedBar4; // 0x00B0
	FEObject* mpDataCooldownBar; // 0x00B4
	FEObject* mpDataBackupBacking; // 0x00B8
	FEObject* mpDataHidingBacking; // 0x00BC
	float mBustedBarOriginalWidth0; // 0x00C0
	float mBustedBarOriginalWidth1; // 0x00C4
	float mBustedBarOriginalWidth2; // 0x00C8
	float mBustedBarOriginalWidth3; // 0x00CC
	float mBustedBarOriginalWidth4; // 0x00D0
	float mCooldownBarOriginalWidth; // 0x00D4
};
static_assert(sizeof(PursuitBoard) == 0xD8, "PursuitBoard size");
static_assert(offsetof(PursuitBoard, mInPursuit) == 0x38, "PursuitBoard::mInPursuit");
static_assert(offsetof(PursuitBoard, mIsHiding) == 0x39, "PursuitBoard::mIsHiding");
static_assert(offsetof(PursuitBoard, mTimeUntilHidden) == 0x3C, "PursuitBoard::mTimeUntilHidden");
static_assert(offsetof(PursuitBoard, mTimeUntilBusted) == 0x40, "PursuitBoard::mTimeUntilBusted");
static_assert(offsetof(PursuitBoard, mTimeUntilBackup) == 0x44, "PursuitBoard::mTimeUntilBackup");
static_assert(offsetof(PursuitBoard, mIsInView) == 0x48, "PursuitBoard::mIsInView");
static_assert(offsetof(PursuitBoard, mPursuitDuration) == 0x4C, "PursuitBoard::mPursuitDuration");
static_assert(offsetof(PursuitBoard, mCooldownTimeRemaining) == 0x50, "PursuitBoard::mCooldownTimeRemaining");
static_assert(offsetof(PursuitBoard, mCooldownTimeRequired) == 0x54, "PursuitBoard::mCooldownTimeRequired");
static_assert(offsetof(PursuitBoard, mNumCopsFullyEngaged) == 0x58, "PursuitBoard::mNumCopsFullyEngaged");
static_assert(offsetof(PursuitBoard, mNumCopsDestroyed) == 0x5C, "PursuitBoard::mNumCopsDestroyed");
static_assert(offsetof(PursuitBoard, mNumCopsDamaged) == 0x60, "PursuitBoard::mNumCopsDamaged");
static_assert(offsetof(PursuitBoard, mTotalNumCopsInvolved) == 0x64, "PursuitBoard::mTotalNumCopsInvolved");
static_assert(offsetof(PursuitBoard, mHeliInvolved) == 0x68, "PursuitBoard::mHeliInvolved");
static_assert(offsetof(PursuitBoard, mPursuitRep) == 0x6C, "PursuitBoard::mPursuitRep");
static_assert(offsetof(PursuitBoard, mpDataPursuitBoardGroup) == 0x70, "PursuitBoard::mpDataPursuitBoardGroup");
static_assert(offsetof(PursuitBoard, mpDataPursuitMeterGroup) == 0x74, "PursuitBoard::mpDataPursuitMeterGroup");
static_assert(offsetof(PursuitBoard, mpDataPursuitIconsGroup) == 0x78, "PursuitBoard::mpDataPursuitIconsGroup");
static_assert(offsetof(PursuitBoard, mpDataPursuitSummaryGroup) == 0x7C, "PursuitBoard::mpDataPursuitSummaryGroup");
static_assert(offsetof(PursuitBoard, mpDataPursuitCooldownMeterGroup) == 0x80, "PursuitBoard::mpDataPursuitCooldownMeterGroup");
static_assert(offsetof(PursuitBoard, mpDataBackupTimerTextGroup) == 0x84, "PursuitBoard::mpDataBackupTimerTextGroup");
static_assert(offsetof(PursuitBoard, mpDataPursuitTimer) == 0x88, "PursuitBoard::mpDataPursuitTimer");
static_assert(offsetof(PursuitBoard, mpDataBackupTimer) == 0x8C, "PursuitBoard::mpDataBackupTimer");
static_assert(offsetof(PursuitBoard, mpDataPursuitCopsNumbers) == 0x90, "PursuitBoard::mpDataPursuitCopsNumbers");
static_assert(offsetof(PursuitBoard, mpDataCopsTakenOut) == 0x94, "PursuitBoard::mpDataCopsTakenOut");
static_assert(offsetof(PursuitBoard, mpDataCopsDamaged) == 0x98, "PursuitBoard::mpDataCopsDamaged");
static_assert(offsetof(PursuitBoard, mpDataPursuitSummaryTotal) == 0x9C, "PursuitBoard::mpDataPursuitSummaryTotal");
static_assert(offsetof(PursuitBoard, mpDataBustedBar0) == 0xA0, "PursuitBoard::mpDataBustedBar0");
static_assert(offsetof(PursuitBoard, mpDataBustedBar1) == 0xA4, "PursuitBoard::mpDataBustedBar1");
static_assert(offsetof(PursuitBoard, mpDataBustedBar2) == 0xA8, "PursuitBoard::mpDataBustedBar2");
static_assert(offsetof(PursuitBoard, mpDataBustedBar3) == 0xAC, "PursuitBoard::mpDataBustedBar3");
static_assert(offsetof(PursuitBoard, mpDataBustedBar4) == 0xB0, "PursuitBoard::mpDataBustedBar4");
static_assert(offsetof(PursuitBoard, mpDataCooldownBar) == 0xB4, "PursuitBoard::mpDataCooldownBar");
static_assert(offsetof(PursuitBoard, mpDataBackupBacking) == 0xB8, "PursuitBoard::mpDataBackupBacking");
static_assert(offsetof(PursuitBoard, mpDataHidingBacking) == 0xBC, "PursuitBoard::mpDataHidingBacking");
static_assert(offsetof(PursuitBoard, mBustedBarOriginalWidth0) == 0xC0, "PursuitBoard::mBustedBarOriginalWidth0");
static_assert(offsetof(PursuitBoard, mBustedBarOriginalWidth1) == 0xC4, "PursuitBoard::mBustedBarOriginalWidth1");
static_assert(offsetof(PursuitBoard, mBustedBarOriginalWidth2) == 0xC8, "PursuitBoard::mBustedBarOriginalWidth2");
static_assert(offsetof(PursuitBoard, mBustedBarOriginalWidth3) == 0xCC, "PursuitBoard::mBustedBarOriginalWidth3");
static_assert(offsetof(PursuitBoard, mBustedBarOriginalWidth4) == 0xD0, "PursuitBoard::mBustedBarOriginalWidth4");
static_assert(offsetof(PursuitBoard, mCooldownBarOriginalWidth) == 0xD4, "PursuitBoard::mCooldownBarOriginalWidth");

#pragma pack(pop)
