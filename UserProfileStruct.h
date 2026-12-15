#pragma once

#pragma pack(push, 1)

struct SMSMessage
{
	unsigned char Handle; // 0x0000
	unsigned char Flags; // 0x0001
	unsigned short SortOrder; // 0x0002
};
static_assert(sizeof(SMSMessage) == 0x4, "SMSMessage size");
static_assert(offsetof(SMSMessage, Handle) == 0x0, "SMSMessage::Handle");
static_assert(offsetof(SMSMessage, Flags) == 0x1, "SMSMessage::Flags");
static_assert(offsetof(SMSMessage, SortOrder) == 0x2, "SMSMessage::SortOrder");

struct CareerSettings
{
	unsigned int CurrentCar; // 0x0000
	unsigned int SpecialFlags; // 0x0004
	unsigned char CurrentBin; // 0x0008
	char _pad009[0x3];
	unsigned int CurrentCash; // 0x000C
	short AdaptiveDifficulty; // 0x0010
	SMSMessage SMSMessages[150]; // 0x0012
	unsigned short SMSSortOrder; // 0x026A
	char CaseFileName[16]; // 0x026C
};
static_assert(sizeof(CareerSettings) == 0x27C, "CareerSettings size");
static_assert(offsetof(CareerSettings, CurrentCar) == 0x0, "CareerSettings::CurrentCar");
static_assert(offsetof(CareerSettings, SpecialFlags) == 0x4, "CareerSettings::SpecialFlags");
static_assert(offsetof(CareerSettings, CurrentBin) == 0x8, "CareerSettings::CurrentBin");
static_assert(offsetof(CareerSettings, CurrentCash) == 0xC, "CareerSettings::CurrentCash");
static_assert(offsetof(CareerSettings, AdaptiveDifficulty) == 0x10, "CareerSettings::AdaptiveDifficulty");
static_assert(offsetof(CareerSettings, SMSMessages) == 0x12, "CareerSettings::SMSMessages");
static_assert(offsetof(CareerSettings, SMSSortOrder) == 0x26A, "CareerSettings::SMSSortOrder");
static_assert(offsetof(CareerSettings, CaseFileName) == 0x26C, "CareerSettings::CaseFileName");

struct JukeboxEntry
{
	unsigned int SongIndex; // 0x0000
	unsigned char PlayabilityField; // 0x0004
	char _pad005[0x3];
};
static_assert(sizeof(JukeboxEntry) == 0x8, "JukeboxEntry size");
static_assert(offsetof(JukeboxEntry, SongIndex) == 0x0, "JukeboxEntry::SongIndex");
static_assert(offsetof(JukeboxEntry, PlayabilityField) == 0x4, "JukeboxEntry::PlayabilityField");

struct UserProfile
{
	char m_aProfileName[32]; // 0x0000
	bool m_bNamed; // 0x0020
	char _pad021[0x3];
	char TheOptionsSettings[0x84]; // 0x0024 struct OptionsSettings
	CareerSettings TheCareerSettings; // 0x00A8
	JukeboxEntry Playlist[30]; // 0x0324
	char PlayersCarStable[0x8CC8]; // 0x0414 struct FEPlayerCarDB
	bool CareerModeHasBeenCompletedAtLeastOnce; // 0x90DC
	char _pad90DD[0x3];
	char HighScores[0xBD8]; // 0x90E0 struct HighScoresDatabase

	FEPlayerCarDB* GetPlayersCarStable() { return (FEPlayerCarDB*)PlayersCarStable; }
};
static_assert(sizeof(UserProfile) == 0x9CB8, "UserProfile size");
static_assert(offsetof(UserProfile, m_aProfileName) == 0x0, "UserProfile::m_aProfileName");
static_assert(offsetof(UserProfile, m_bNamed) == 0x20, "UserProfile::m_bNamed");
static_assert(offsetof(UserProfile, TheOptionsSettings) == 0x24, "UserProfile::TheOptionsSettings");
static_assert(offsetof(UserProfile, TheCareerSettings) == 0xA8, "UserProfile::TheCareerSettings");
static_assert(offsetof(UserProfile, Playlist) == 0x324, "UserProfile::Playlist");
static_assert(offsetof(UserProfile, PlayersCarStable) == 0x414, "UserProfile::PlayersCarStable");
static_assert(offsetof(UserProfile, CareerModeHasBeenCompletedAtLeastOnce) == 0x90DC, "UserProfile::CareerModeHasBeenCompletedAtLeastOnce");
static_assert(offsetof(UserProfile, HighScores) == 0x90E0, "UserProfile::HighScores");

#pragma pack(pop)
