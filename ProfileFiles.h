#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

// Files kept next to a game profile (normally Documents\NFS Most Wanted\<Profile>) by the features that need them (Presitter, StockCarsHook...).
// The profile load, save and delete hooks call each feature from UserProfile.h, MemcardCallbacks.h and ProfileFiles_Delete.

static injector::hook_back<unsigned int(*)(char const*)> hb_rmdir;

// Folder of a profile, built as the game does (MemoryCardImp::BootupCheckDone), such as "C:\Users\<User>\Documents\NFS Most Wanted\<Profile>".
// SHGetFolderPathA is read from the game's import table on every call, so mods that move the saves somewhere else (by hooking it there) are followed.
void GetProfileFolderPath(char* Path, char const* ProfileName)
{
	auto SHGetFolderPath_Game = *(HRESULT(WINAPI**)(HWND, int, HANDLE, DWORD, LPSTR))0x8902EC; // SHGetFolderPathA import
	char const* SaveFolderName = *(char const**)0x901748; // "NFS Most Wanted"

	SHGetFolderPath_Game(0, 0x8005, 0, 0, Path); // My Documents
	strcat(Path, "\\");
	strcat(Path, SaveFolderName);
	strcat(Path, "\\");
	strcat(Path, ProfileName);
}

// Deletes a file if it exists
void DeleteFileIfExists(char const* Path)
{
	FILE* File = fopen(Path, "rb");
	if (File)
	{
		fclose(File);
		remove(Path);
	}
}
