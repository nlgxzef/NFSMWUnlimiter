#pragma once

#include "stdio.h"
#include "ProfileFiles.h"
#include "FEPlayerCarDB.h"

// StockCarsHook: which handle each car of the Unlimiter stable has for a profile, so the profile's selected cars stay the same cars
// when cars get added or removed. Saved next to the profile; a profile without one numbers the cars from UnlimiterStableFirstHandle.
#define UnlimiterCarStableFileName "UnlimiterCarStable.bin"
#define UnlimiterCarStableFileMagic 0x48534355 // "UCSH"
#define UnlimiterCarStableFileVersion 1

struct UnlimiterCarStableFileHeader
{
	unsigned int Magic;
	unsigned int Version;
	unsigned int NextHandle; // Handles are never given out again, even if their car is gone
	unsigned int NumEntries;
};

struct UnlimiterCarStableFileEntry
{
	unsigned int Type; // UnlimiterStableCarType
	unsigned int Key;
	unsigned int Handle;
};

void UnlimiterCarStable_GetFilePath(char* Path, char const* ProfileName)
{
	char ProfilePath[MAX_PATH];
	GetProfileFolderPath(ProfilePath, ProfileName);
	sprintf(Path, "%s\\%s", ProfilePath, UnlimiterCarStableFileName);
}

// Profile loaded (or made): drop the handles of the previous profile and use the ones saved for this one
void UnlimiterCarStable_LoadHandleMap(char const* ProfileName)
{
	if (!UnlimiterCarStable) return;

	UnlimiterStableHandleMap.clear();
	UnlimiterStableNextHandle = 0;

	if (ProfileName && *ProfileName)
	{
		char Path[MAX_PATH];
		UnlimiterCarStable_GetFilePath(Path, ProfileName);

		FILE* File = fopen(Path, "rb");
		if (File)
		{
			UnlimiterCarStableFileHeader Header;
			if (fread(&Header, sizeof(Header), 1, File) == 1 && Header.Magic == UnlimiterCarStableFileMagic && Header.Version == UnlimiterCarStableFileVersion)
			{
				UnlimiterStableNextHandle = Header.NextHandle;
				UnlimiterCarStableFileEntry Entry;
				for (unsigned int i = 0; i < Header.NumEntries && fread(&Entry, sizeof(Entry), 1, File) == 1; i++)
				{
					UnlimiterStableHandleMap[GetUnlimiterStableCarID(Entry.Type, Entry.Key)] = Entry.Handle;
				}
			}
			fclose(File);
		}
	}

	AssignUnlimiterStableHandles(); // Cars missing from the file get new handles, cars that are gone get dropped
}

// Profile saved: save the handles with it, so they match the selected cars in the profile
void UnlimiterCarStable_SaveHandleMap(char const* ProfileName)
{
	if (!UnlimiterCarStable || !ProfileName || !*ProfileName) return;

	char ProfilePath[MAX_PATH];
	char Path[MAX_PATH];
	GetProfileFolderPath(ProfilePath, ProfileName);
	CreateDirectoryA(ProfilePath, 0);
	UnlimiterCarStable_GetFilePath(Path, ProfileName);

	FILE* File = fopen(Path, "wb");
	if (!File) return;

	UnlimiterCarStableFileHeader Header = { UnlimiterCarStableFileMagic, UnlimiterCarStableFileVersion, UnlimiterStableNextHandle, (unsigned int)UnlimiterStableHandleMap.size() };
	fwrite(&Header, sizeof(Header), 1, File);
	for (auto& it : UnlimiterStableHandleMap)
	{
		UnlimiterCarStableFileEntry Entry = { (unsigned int)(it.first >> 32), (unsigned int)it.first, it.second };
		fwrite(&Entry, sizeof(Entry), 1, File);
	}
	fclose(File);
}

// Profile deleted (Path is the profile folder)
void UnlimiterCarStable_DeleteHandleMap(char const* Path)
{
	char FilePath[MAX_PATH];
	sprintf(FilePath, "%s\\%s", Path, UnlimiterCarStableFileName);
	DeleteFileIfExists(FilePath);
}
