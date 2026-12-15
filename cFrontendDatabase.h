#pragma once

#pragma pack(push, 1)

struct cFrontendDatabase
{
	unsigned char iNumPlayers; // 0x0000
	bool bComingFromBoot; // 0x0001
	bool bSavedProfileForMP; // 0x0002
	bool bProfileLoaded; // 0x0003
	bool bIsOptionsDirty; // 0x0004
	bool bAutoSaveOverwriteConfirmed; // 0x0005
	char _pad006[0x2];
	unsigned int iDefaultStableHash; // 0x0008
	signed char PlayerJoyports[2]; // 0x000C
	char _pad00E[0x2];
	UserProfile* CurrentUserProfiles[2]; // 0x0010
	int RaceMode; // 0x0018 RaceType
	RaceSettings TheQuickRaceSettings[11]; // 0x001C
	char* m_pCarStableBackup; // 0x0124
	char* m_pDBBackup; // 0x0128
	unsigned int FEGameMode; // 0x012C
	int LoadSaveGame; // 0x0130 eLoadSaveGame
	char OnlineSettings[0x100]; // 0x0134 cOnlineSettings
	char field_234[4][17]; // 0x0234
	char _pad278[0x22];
	bool field_29A; // 0x029A
	char _pad29B[0x65];
	bool field_300; // 0x0300
	bool field_301; // 0x0301
	char _pad302[0x2];
	int field_304; // 0x0304
	int field_308; // 0x0308
	int field_30C; // 0x030C
	bool field_310; // 0x0310
	char _pad311[0x3];
	int field_314; // 0x0314
	char mFEKeyboardSettings[0x14C]; // 0x0318 struct FEKeyboardSettings
	int iCurPauseSubOptionType; // 0x0464
	int iCurPauseOptionType; // 0x0468
	FECustomizationRecord* SplitScreenCustomization; // 0x046C
	char SplitScreenCarType[256]; // 0x0470
	char FinishedRaceStats[0x604]; // 0x0570 struct cFinishedRaceStats
	int PostRaceOptionChosen; // 0x0B74 ePostRaceOptions
};
static_assert(sizeof(cFrontendDatabase) == 0xB78, "cFrontendDatabase size");
static_assert(offsetof(cFrontendDatabase, iNumPlayers) == 0x0, "cFrontendDatabase::iNumPlayers");
static_assert(offsetof(cFrontendDatabase, bComingFromBoot) == 0x1, "cFrontendDatabase::bComingFromBoot");
static_assert(offsetof(cFrontendDatabase, bSavedProfileForMP) == 0x2, "cFrontendDatabase::bSavedProfileForMP");
static_assert(offsetof(cFrontendDatabase, bProfileLoaded) == 0x3, "cFrontendDatabase::bProfileLoaded");
static_assert(offsetof(cFrontendDatabase, bIsOptionsDirty) == 0x4, "cFrontendDatabase::bIsOptionsDirty");
static_assert(offsetof(cFrontendDatabase, bAutoSaveOverwriteConfirmed) == 0x5, "cFrontendDatabase::bAutoSaveOverwriteConfirmed");
static_assert(offsetof(cFrontendDatabase, iDefaultStableHash) == 0x8, "cFrontendDatabase::iDefaultStableHash");
static_assert(offsetof(cFrontendDatabase, PlayerJoyports) == 0xC, "cFrontendDatabase::PlayerJoyports");
static_assert(offsetof(cFrontendDatabase, CurrentUserProfiles) == 0x10, "cFrontendDatabase::CurrentUserProfiles");
static_assert(offsetof(cFrontendDatabase, RaceMode) == 0x18, "cFrontendDatabase::RaceMode");
static_assert(offsetof(cFrontendDatabase, TheQuickRaceSettings) == 0x1C, "cFrontendDatabase::TheQuickRaceSettings");
static_assert(offsetof(cFrontendDatabase, m_pCarStableBackup) == 0x124, "cFrontendDatabase::m_pCarStableBackup");
static_assert(offsetof(cFrontendDatabase, m_pDBBackup) == 0x128, "cFrontendDatabase::m_pDBBackup");
static_assert(offsetof(cFrontendDatabase, FEGameMode) == 0x12C, "cFrontendDatabase::FEGameMode");
static_assert(offsetof(cFrontendDatabase, LoadSaveGame) == 0x130, "cFrontendDatabase::LoadSaveGame");
static_assert(offsetof(cFrontendDatabase, OnlineSettings) == 0x134, "cFrontendDatabase::OnlineSettings");
static_assert(offsetof(cFrontendDatabase, field_234) == 0x234, "cFrontendDatabase::field_234");
static_assert(offsetof(cFrontendDatabase, field_29A) == 0x29A, "cFrontendDatabase::field_29A");
static_assert(offsetof(cFrontendDatabase, field_300) == 0x300, "cFrontendDatabase::field_300");
static_assert(offsetof(cFrontendDatabase, field_301) == 0x301, "cFrontendDatabase::field_301");
static_assert(offsetof(cFrontendDatabase, field_304) == 0x304, "cFrontendDatabase::field_304");
static_assert(offsetof(cFrontendDatabase, field_308) == 0x308, "cFrontendDatabase::field_308");
static_assert(offsetof(cFrontendDatabase, field_30C) == 0x30C, "cFrontendDatabase::field_30C");
static_assert(offsetof(cFrontendDatabase, field_310) == 0x310, "cFrontendDatabase::field_310");
static_assert(offsetof(cFrontendDatabase, field_314) == 0x314, "cFrontendDatabase::field_314");
static_assert(offsetof(cFrontendDatabase, mFEKeyboardSettings) == 0x318, "cFrontendDatabase::mFEKeyboardSettings");
static_assert(offsetof(cFrontendDatabase, iCurPauseSubOptionType) == 0x464, "cFrontendDatabase::iCurPauseSubOptionType");
static_assert(offsetof(cFrontendDatabase, iCurPauseOptionType) == 0x468, "cFrontendDatabase::iCurPauseOptionType");
static_assert(offsetof(cFrontendDatabase, SplitScreenCustomization) == 0x46C, "cFrontendDatabase::SplitScreenCustomization");
static_assert(offsetof(cFrontendDatabase, SplitScreenCarType) == 0x470, "cFrontendDatabase::SplitScreenCarType");
static_assert(offsetof(cFrontendDatabase, FinishedRaceStats) == 0x570, "cFrontendDatabase::FinishedRaceStats");
static_assert(offsetof(cFrontendDatabase, PostRaceOptionChosen) == 0xB74, "cFrontendDatabase::PostRaceOptionChosen");

#pragma pack(pop)
