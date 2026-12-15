#pragma once

#include "stdafx.h"

#pragma pack(push, 1)

// MemoryCard (PC 0xD4). Offsets from the PC IDB, names from the GC DWARF IDB.
// Only the flag block 0x14..0x2F is mapped; the rest is padding.
struct MemoryCard
{
	char _pad000[0x14];                            // 0x0000
	bool m_bWaitingForResponse;                    // 0x0014
	bool m_bBootFoundFile;                         // 0x0015
	bool m_bAutoSave;                              // 0x0016
	bool m_bAutoSaveCardPulled;                    // 0x0017
	bool m_bInBootSequence;                        // 0x0018
	bool m_bRetryBootCheck;                        // 0x0019
	bool m_bManualSave;                            // 0x001A
	bool m_bAutoSaveCardPulledDuringSave;          // 0x001B
	bool m_bOldSaveFileExists;                     // 0x001C
	bool m_bListingOldSaveFiles;                   // 0x001D
	bool m_bInAutoSave;                            // 0x001E
	bool m_bAutoSaveRequested;                     // 0x001F
	bool m_bCheckingCardForAutoSave;               // 0x0020
	bool m_bFoundAutoSaveFile;                     // 0x0021
	bool m_bCheckingCardForOverwrite;              // 0x0022
	bool m_bMemcardScreenShowing;                  // 0x0023
	bool m_bCardRemoved;                           // 0x0024
	bool m_bRetryAutoSave;                         // 0x0025
	bool m_bInitialized;                           // 0x0026
	bool m_bDisablingAutoSaveForSave;              // 0x0027
	bool m_bAutoLoading;                           // 0x0028
	bool m_bListingForCreate;                      // 0x0029
	bool m_bHUDLoaded;                             // 0x002A
	bool m_bCancelNextAutoSave;                    // 0x002B
	bool m_bMonitorOn;                             // 0x002C
	bool m_bAutoSaveIconShowing;                   // 0x002D
	bool m_bNeedToAllowControllerErrors;           // 0x002E
	bool m_bNonSilentAutoSave;                     // 0x002F
	char _pad030[0xD4 - 0x30];                     // 0x0030
};
#pragma pack(pop)

static_assert(offsetof(MemoryCard, m_bWaitingForResponse) == 0x14, "MemoryCard::m_bWaitingForResponse");
static_assert(offsetof(MemoryCard, m_bInitialized) == 0x26, "MemoryCard::m_bInitialized");
static_assert(offsetof(MemoryCard, m_bCancelNextAutoSave) == 0x2B, "MemoryCard::m_bCancelNextAutoSave");
static_assert(offsetof(MemoryCard, m_bNonSilentAutoSave) == 0x2F, "MemoryCard::m_bNonSilentAutoSave");
static_assert(sizeof(MemoryCard) == 0xD4, "MemoryCard size");
