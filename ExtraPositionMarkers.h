#pragma once

// Position markers from CARS\<CAR>\MARKERS.ini, added to the solids they name when they load

#include <filesystem>
#include <string>
#include <vector>
#include <unordered_map>
#include <cmath>
#include <cstring>
#include <cstdlib>
#include <malloc.h>

static_assert(sizeof(ePositionMarker) == 0x50, "ePositionMarker size");
static_assert(offsetof(eSolid, NumPositionMarkerTableEntries) == 0x1B, "eSolid::NumPositionMarkerTableEntries");
static_assert(offsetof(eSolid, PositionMarkerTable) == 0x80, "eSolid::PositionMarkerTable");

#define EXTRA_POSITION_MARKERS_MAX 127

std::unordered_map<DWORD, std::vector<ePositionMarker>> ExtraPositionMarkers_BySolid;
std::unordered_map<eSolid*, ePositionMarker*> ExtraPositionMarkers_Tables;

eSolid* (__cdecl* InternalLoaderSolidChunks_Game)(void* chunk, void* header) = (eSolid * (__cdecl*)(void*, void*))0x5070E0;
eSolid* (__cdecl* InternalLoaderSolidChunks_Streaming)(void* chunk, void* header) = (eSolid * (__cdecl*)(void*, void*))0x5070E0;
void(__cdecl* NotifySolidUnloader_Game)(eSolid* solid) = (void(__cdecl*)(eSolid*))0x506B50;

static std::string ExtraPositionMarkers_Trim(const std::string& s)
{
	size_t b = s.find_first_not_of(" \t\r\n");
	if (b == std::string::npos) return "";
	size_t e = s.find_last_not_of(" \t\r\n");
	return s.substr(b, e - b + 1);
}

static std::vector<std::string> ExtraPositionMarkers_Split(const std::string& s)
{
	std::vector<std::string> out;
	size_t start = 0;
	while (true)
	{
		size_t comma = s.find(',', start);
		std::string item = ExtraPositionMarkers_Trim(s.substr(start, comma == std::string::npos ? std::string::npos : comma - start));
		if (!item.empty()) out.push_back(item);
		if (comma == std::string::npos) break;
		start = comma + 1;
	}
	return out;
}

static DWORD ExtraPositionMarkers_Hash(std::string name)
{
	if (name.size() > 2 && name[0] == '0' && (name[1] == 'x' || name[1] == 'X'))
		return strtoul(name.c_str(), nullptr, 16);

	for (auto& c : name) c = (char)toupper((unsigned char)c);
	return bStringHash((char*)name.c_str());
}

static void ExtraPositionMarkers_AddSolidNames(const std::string& section, std::vector<DWORD>& solids)
{
	for (auto& name : ExtraPositionMarkers_Split(section))
	{
		solids.push_back(ExtraPositionMarkers_Hash(name));

		bool isHash = name.size() > 2 && name[0] == '0' && (name[1] == 'x' || name[1] == 'X');
		size_t n = name.size();
		char last = (char)toupper((unsigned char)name[n - 1]);
		bool hasLod = n > 2 && name[n - 2] == '_' && last >= 'A' && last <= 'E';
		if (isHash || hasLod) continue;

		for (char lod = 'A'; lod <= 'E'; lod++)
			solids.push_back(ExtraPositionMarkers_Hash(name + "_" + lod));
	}
}

static void ExtraPositionMarkers_BuildMatrix(bMatrix4* matrix, float x, float y, float z, float rxDeg, float ryDeg, float rzDeg)
{
	float* m = (float*)matrix;
	const float d2r = 3.14159265358979f / 180.0f;
	float cx = cosf(rxDeg * d2r), sx = sinf(rxDeg * d2r);
	float cy = cosf(ryDeg * d2r), sy = sinf(ryDeg * d2r);
	float cz = cosf(rzDeg * d2r), sz = sinf(rzDeg * d2r);

	float rx[3][3] = { { 1, 0, 0 }, { 0, cx, sx }, { 0, -sx, cx } };
	float ry[3][3] = { { cy, 0, -sy }, { 0, 1, 0 }, { sy, 0, cy } };
	float rz[3][3] = { { cz, sz, 0 }, { -sz, cz, 0 }, { 0, 0, 1 } };
	float rxy[3][3], r[3][3];

	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++)
			rxy[i][j] = rx[i][0] * ry[0][j] + rx[i][1] * ry[1][j] + rx[i][2] * ry[2][j];
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++)
			r[i][j] = rxy[i][0] * rz[0][j] + rxy[i][1] * rz[1][j] + rxy[i][2] * rz[2][j];

	for (int i = 0; i < 3; i++)
	{
		m[i * 4 + 0] = r[i][0];
		m[i * 4 + 1] = r[i][1];
		m[i * 4 + 2] = r[i][2];
		m[i * 4 + 3] = 0.0f;
	}
	m[12] = x;
	m[13] = y;
	m[14] = z;
	m[15] = 1.0f;
}

static void ExtraPositionMarkers_ReadFile(const std::filesystem::path& path)
{
	mINI::INIFile file(path.string());
	mINI::INIStructure ini;
	if (!file.read(ini)) return;

	std::vector<DWORD> solids;

	for (auto const& section : ini)
	{
		solids.clear();
		ExtraPositionMarkers_AddSolidNames(section.first, solids);
		if (solids.empty()) continue;

		for (auto const& entry : section.second)
		{
			// Keys are unique in a section, so "NAME:anything" lets a name repeat; the tag is not hashed
			std::string key = ExtraPositionMarkers_Trim(entry.first.substr(0, entry.first.find(':')));
			std::vector<std::string> values = ExtraPositionMarkers_Split(entry.second);
			if (key.empty() || values.size() < 3) continue;

			float v[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			for (size_t i = 0; i < values.size() && i < 9; i++)
				v[i] = (float)atof(values[i].c_str());

			ePositionMarker marker = {};
			marker.NameHash = ExtraPositionMarkers_Hash(key);
			marker.iParam0 = values.size() > 6 ? atoi(values[6].c_str()) : 0;
			marker.fParam0 = v[7];
			marker.fParam1 = v[8];
			ExtraPositionMarkers_BuildMatrix(&marker.Matrix, v[0], v[1], v[2], v[3], v[4], v[5]);

			for (DWORD solid : solids)
				ExtraPositionMarkers_BySolid[solid].push_back(marker);
		}
	}
}

static void ExtraPositionMarkers_Apply(eSolid* solid)
{
	if (!solid) return;

	auto found = ExtraPositionMarkers_BySolid.find(solid->NameHash);
	if (found == ExtraPositionMarkers_BySolid.end()) return;

	int original = solid->PositionMarkerTable ? solid->NumPositionMarkerTableEntries : 0;
	if (original < 0) original = 0;

	int extra = (int)found->second.size();
	if (original + extra > EXTRA_POSITION_MARKERS_MAX) extra = EXTRA_POSITION_MARKERS_MAX - original;
	if (extra <= 0) return;

	auto table = (ePositionMarker*)_aligned_malloc((original + extra) * sizeof(ePositionMarker), 16);
	if (!table) return;

	if (original) memcpy(table, solid->PositionMarkerTable, original * sizeof(ePositionMarker));
	memcpy(table + original, found->second.data(), extra * sizeof(ePositionMarker));

	auto previous = ExtraPositionMarkers_Tables.find(solid);
	if (previous != ExtraPositionMarkers_Tables.end()) _aligned_free(previous->second);
	ExtraPositionMarkers_Tables[solid] = table;

	solid->PositionMarkerTable = table;
	solid->NumPositionMarkerTableEntries = (char)(original + extra);
}

eSolid* __cdecl ExtraPositionMarkers_InternalLoaderSolidChunks(void* chunk, void* header)
{
	eSolid* solid = InternalLoaderSolidChunks_Game(chunk, header);
	ExtraPositionMarkers_Apply(solid);
	return solid;
}

eSolid* __cdecl ExtraPositionMarkers_StreamingInternalLoaderSolidChunks(void* chunk, void* header)
{
	eSolid* solid = InternalLoaderSolidChunks_Streaming(chunk, header); // the streaming loader
	ExtraPositionMarkers_Apply(solid);
	return solid;
}

void __cdecl ExtraPositionMarkers_NotifySolidUnloader(eSolid* solid)
{
	NotifySolidUnloader_Game(solid);

	auto found = ExtraPositionMarkers_Tables.find(solid);
	if (found != ExtraPositionMarkers_Tables.end())
	{
		_aligned_free(found->second);
		ExtraPositionMarkers_Tables.erase(found);
	}
}

void ExtraPositionMarkers_Init()
{
	std::error_code ec;

	// Init runs from scripts or the game root depending on where the .asi is installed, so CARS is found next to the game executable
	wchar_t ExePath[MAX_PATH] = {};
	GetModuleFileNameW(nullptr, ExePath, MAX_PATH);
	auto carsDir = std::filesystem::path(ExePath).parent_path() / "CARS";

	for (auto& entry : std::filesystem::directory_iterator(carsDir, ec))
	{
		if (!entry.is_directory(ec)) continue;
		auto path = entry.path() / "MARKERS.ini";
		if (std::filesystem::exists(path, ec))
			ExtraPositionMarkers_ReadFile(path);
	}

	if (ExtraPositionMarkers_BySolid.empty()) return;

	// Each call site chains to its current destination, so other hooks on the same calls keep working.
	InternalLoaderSolidChunks_Game = (eSolid * (__cdecl*)(void*, void*))injector::GetBranchDestination(0x5075EE, true).get_raw<void>();
	InternalLoaderSolidChunks_Streaming = (eSolid * (__cdecl*)(void*, void*))injector::GetBranchDestination(0x5076B1, true).get_raw<void>();
	NotifySolidUnloader_Game = (void(__cdecl*)(eSolid*))injector::GetBranchDestination(0x50755E, true).get_raw<void>();

	injector::MakeCALL(0x5075EE, ExtraPositionMarkers_InternalLoaderSolidChunks, true);          // LoaderSolidList
	injector::MakeCALL(0x5076B1, ExtraPositionMarkers_StreamingInternalLoaderSolidChunks, true); // SolidLoadedStreamingEntryCallback
	injector::MakeCALL(0x50755E, ExtraPositionMarkers_NotifySolidUnloader, true);                 // InternalUnloaderSolidChunks
}
