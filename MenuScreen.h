#pragma once

#pragma pack(push, 1)

struct ScreenConstructorData
{
	const char* PackageFilename; // 0x0000
	FEPackage* pPackage; // 0x0004
	int Arg; // 0x0008
};
static_assert(sizeof(ScreenConstructorData) == 0xC, "ScreenConstructorData size");
static_assert(offsetof(ScreenConstructorData, PackageFilename) == 0x0, "ScreenConstructorData::PackageFilename");
static_assert(offsetof(ScreenConstructorData, pPackage) == 0x4, "ScreenConstructorData::pPackage");
static_assert(offsetof(ScreenConstructorData, Arg) == 0x8, "ScreenConstructorData::Arg");

struct MenuScreen
{
	void* vtable; // 0x0000
	bool mPlaySound; // 0x0004
	char _pad005[0x3];
	unsigned int mDirectionForNextSound; // 0x0008
	bool bEnableEAMessenger; // 0x000C
	char _pad00D[0x3];
	const char* PackageFilename; // 0x0010
	ScreenConstructorData ConstructData; // 0x0014
	bool IsGarageScreen; // 0x0020
	char _pad021[0x3];
	FEngTextInputObject* TextInputObject; // 0x0024
	unsigned char mStartCapturingFromKeyboard; // 0x0028
	char _pad029[0x3];
};
static_assert(sizeof(MenuScreen) == 0x2C, "MenuScreen size");
static_assert(offsetof(MenuScreen, vtable) == 0x0, "MenuScreen::vtable");
static_assert(offsetof(MenuScreen, mPlaySound) == 0x4, "MenuScreen::mPlaySound");
static_assert(offsetof(MenuScreen, mDirectionForNextSound) == 0x8, "MenuScreen::mDirectionForNextSound");
static_assert(offsetof(MenuScreen, bEnableEAMessenger) == 0xC, "MenuScreen::bEnableEAMessenger");
static_assert(offsetof(MenuScreen, PackageFilename) == 0x10, "MenuScreen::PackageFilename");
static_assert(offsetof(MenuScreen, ConstructData) == 0x14, "MenuScreen::ConstructData");
static_assert(offsetof(MenuScreen, IsGarageScreen) == 0x20, "MenuScreen::IsGarageScreen");
static_assert(offsetof(MenuScreen, TextInputObject) == 0x24, "MenuScreen::TextInputObject");
static_assert(offsetof(MenuScreen, mStartCapturingFromKeyboard) == 0x28, "MenuScreen::mStartCapturingFromKeyboard");

#pragma pack(pop)
