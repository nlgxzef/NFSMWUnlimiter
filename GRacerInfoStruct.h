#pragma once

#include "stdafx.h"
#include "stdio.h"

#pragma pack(push, 1)

// GTimer (PC 0xC)
struct GTimer
{
	float mStartTime;                               // 0x0000
	float mTotalTime;                               // 0x0004
	bool mRunning;                                  // 0x0008
	char _pad009[3];                                // 0x0009
};

// GRacerInfo (PC 0x194)
struct GRacerInfo
{
	void* mhSimable;                                // 0x0000 HSIMABLE__*
	void* mGameCharacter;                           // 0x0004 GCharacter*
	const char* mName;                              // 0x0008
	int mIndex;                                     // 0x000C
	int mRanking;                                   // 0x0010
	int mAiRanking;                                 // 0x0014
	float mPctRaceComplete;                         // 0x0018
	bool mKnockedOut;                               // 0x001C
	bool mTotalled;                                 // 0x001D
	bool mEngineBlown;                              // 0x001E
	bool mBusted;                                   // 0x001F
	bool mChallengeComplete;                        // 0x0020
	bool mFinishedRacing;                           // 0x0021
	bool mCameraDetached;                           // 0x0022
	char _pad023;                                   // 0x0023
	float mPctLapComplete;                          // 0x0024
	int mLapsCompleted;                             // 0x0028
	int mCheckpointsHitThisLap;                     // 0x002C
	int mTollboothsCrossed;                         // 0x0030
	float mTimeRemainingToBooth[16];                // 0x0034
	int mSpeedTrapsCrossed;                         // 0x0074
	float mSpeedTrapSpeed[16];                      // 0x0078
	int mSpeedTrapPosition[16];                     // 0x00B8
	float mDistToNextCheckpoint;                    // 0x00F8
	float mDistanceDriven;                          // 0x00FC
	float mTopSpeed;                                // 0x0100
	float mFinishingSpeed;                          // 0x0104
	float mPoundsNOSUsed;                           // 0x0108
	float mTimeCrossedLastCheck;                    // 0x010C
	float mTotalUpdateTime;                         // 0x0110
	int mNumPerfectShifts;                          // 0x0114
	int mNumTrafficCarsHit;                         // 0x0118
	float mSpeedBreakerTime;                        // 0x011C
	float mPointTotal;                              // 0x0120
	float mZeroToSixtyTime;                         // 0x0124
	float mQuarterMileTime;                         // 0x0128
	float mSplitTimes[4];                           // 0x012C
	int mSplitRankings[4];                          // 0x013C
	GTimer mRaceTimer;                              // 0x014C
	GTimer mLapTimer;                               // 0x0158
	GTimer mCheckTimer;                             // 0x0164
	float mSavedPosition[3];                        // 0x0170 UMath::Vector3
	float mSavedHeatLevel;                          // 0x017C
	float mSavedDirection[3];                       // 0x0180 UMath::Vector3
	float mSavedSpeed;                              // 0x018C
	bool mDNF;                                      // 0x0190
	char _pad191[3];                                // 0x0191
};

#pragma pack(pop)

static_assert(sizeof(GTimer) == 0xC, "GTimer size");
static_assert(offsetof(GRacerInfo, mPctLapComplete) == 0x24, "GRacerInfo::mPctLapComplete");
static_assert(offsetof(GRacerInfo, mDistToNextCheckpoint) == 0xF8, "GRacerInfo::mDistToNextCheckpoint");
static_assert(offsetof(GRacerInfo, mRaceTimer) == 0x14C, "GRacerInfo::mRaceTimer");
static_assert(offsetof(GRacerInfo, mSavedPosition) == 0x170, "GRacerInfo::mSavedPosition");
static_assert(offsetof(GRacerInfo, mDNF) == 0x190, "GRacerInfo::mDNF");
static_assert(sizeof(GRacerInfo) == 0x194, "GRacerInfo size");
