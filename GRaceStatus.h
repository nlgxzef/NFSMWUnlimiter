#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "GRacerInfoStruct.h"

#pragma pack(push, 1)

// GRaceStatus (PC 0x4558), singleton at *(GRaceStatus**)GRaceStatus_fObj (0x91E000)
struct GRaceStatus
{
	DWORD* _vptr_IVehicleCache;                     // 0x0000 IVehicleCache base (IUnknown)
	void* _IVehicleCache_mCOMObject;                // 0x0004
	char COMObject[0x10];                           // 0x0008 UTL::COM::Object
	GRacerInfo mRacerInfo[16];                      // 0x0018
	int mRacerCount;                                // 0x1958
	bool mIsLoading;                                // 0x195C
	char _pad195D[3];                               // 0x195D
	int mPlayMode;                                  // 0x1960 GRaceStatus::PlayMode (0 = Roaming, 1 = Racing)
	int mRaceContext;                               // 0x1964 GRace::Context (0 = QuickRace, 1 = Online, 2 = Career)
	void* mRaceParms;                               // 0x1968 GRaceParameters*
	void* mRaceBin;                                 // 0x196C GRaceBin*
	GTimer mRaceMasterTimer;                        // 0x1970
	bool mPlayerPursuitInCooldown;                  // 0x197C
	char _pad197D[3];                               // 0x197D
	float mBonusTime;                               // 0x1980
	float mTaskTime;                                // 0x1984
	bool mSuddenDeathMode;                          // 0x1988
	bool mTimeExpiredMsgSent;                       // 0x1989
	bool mActivelyRacing;                           // 0x198A
	char _pad198B;                                  // 0x198B
	int mLastSecondTickSent;                        // 0x198C
	void* mCheckpointModel;                         // 0x1990 WorldModel*
	void* mCheckpointEmitter;                       // 0x1994 EmitterGroup*
	bool mQueueBinChange;                           // 0x1998
	char _pad1999[3];                               // 0x1999
	unsigned int mWarpWhenInFreeRoam;               // 0x199C
	int mNumTollbooths;                             // 0x19A0
	bool mScriptWaitingForLoad;                     // 0x19A4
	bool mRefreshBinAfterRace;                      // 0x19A5
	char _pad19A6[2];                               // 0x19A6
	char mCheckpoints[0x10];                        // 0x19A8 UTL::Std::vector<GTrigger*>
	void* mNextCheckpoint;                          // 0x19B8 GTrigger*
	float mLapTimes[10][16];                        // 0x19BC
	float mCheckTimes[10][16][16];                  // 0x1C3C
	float mSegmentLengths[18];                      // 0x443C
	float fRaceLength;                              // 0x4484
	float fFirstLapLength;                          // 0x4488
	float fSubsequentLapLength;                     // 0x448C
	bool mCaluclatedAdaptiveGain;                   // 0x4490
	char _pad4491[3];                               // 0x4491
	float fCatchUpIntegral;                         // 0x4494
	float fCatchUpDerivative;                       // 0x4498
	float fCatchUpAdaptiveBonus;                    // 0x449C
	float fAveragePercentComplete;                  // 0x44A0
	int nCatchUpSkillEntries;                       // 0x44A4
	float aCatchUpSkillData[11];                    // 0x44A8
	int nCatchUpSpreadEntries;                      // 0x44D4
	float aCatchUpSpreadData[11];                   // 0x44D8
	int nSpeedTraps;                                // 0x4504
	void* aSpeedTraps[16];                          // 0x4508 GTrigger*
	bool mVehicleCacheLocked;                       // 0x4548
	bool bRaceRouteError;                           // 0x4549
	char _pad454A[2];                               // 0x454A
	int mTrafficDensity;                            // 0x454C
	unsigned int mTrafficPattern;                   // 0x4550
	bool mHasBeenWon;                               // 0x4554
	char _pad4555[3];                               // 0x4555
};

#pragma pack(pop)

static_assert(offsetof(GRaceStatus, mRacerInfo) == 0x18, "GRaceStatus::mRacerInfo");
static_assert(offsetof(GRaceStatus, mRacerCount) == 0x1958, "GRaceStatus::mRacerCount");
static_assert(offsetof(GRaceStatus, mPlayMode) == 0x1960, "GRaceStatus::mPlayMode");
static_assert(offsetof(GRaceStatus, mRaceContext) == 0x1964, "GRaceStatus::mRaceContext");
static_assert(offsetof(GRaceStatus, mRaceMasterTimer) == 0x1970, "GRaceStatus::mRaceMasterTimer");
static_assert(offsetof(GRaceStatus, mNextCheckpoint) == 0x19B8, "GRaceStatus::mNextCheckpoint");
static_assert(offsetof(GRaceStatus, mCheckTimes) == 0x1C3C, "GRaceStatus::mCheckTimes");
static_assert(offsetof(GRaceStatus, mSegmentLengths) == 0x443C, "GRaceStatus::mSegmentLengths");
static_assert(offsetof(GRaceStatus, aSpeedTraps) == 0x4508, "GRaceStatus::aSpeedTraps");
static_assert(offsetof(GRaceStatus, mHasBeenWon) == 0x4554, "GRaceStatus::mHasBeenWon");
static_assert(sizeof(GRaceStatus) == 0x4558, "GRaceStatus size");
