#pragma once

#include "stdafx.h"
#include "stdio.h"
#include <d3d9.h>
#include "InGameTypes.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"

// Left tire treads
// Left wheels are turned around Z so rims and sidewall text read right, which runs a directional tread backwards on them.
// Left tires get session-long _LEFT copies of their tread textures with the tread turned around, swapped in while their strips are submitted:
// - TREAD and TREADR are mirrored along V. Their normal maps also get green inverted, as mirroring V turns their slopes around.
// - Tire textures from the HEADLIGHT slot (TIRE_STYLExx) hold the tread in their centre square (columns 25-75%), at rows 25-50%
//   and its mirror at 50-75%, so the copies swap those halves of the square.
//   Parts with MIRROR = 0 are left alone.
// Supported pixel formats: A8R8G8B8, X8R8G8B8, DXT1, DXT3, DXT5. Textures in other formats are left alone.

enum LeftTireTextureKind
{
	LEFT_TIRE_TEXTURE_NONE = 0,
	LEFT_TIRE_TEXTURE_MIRROR = 1,
	LEFT_TIRE_TEXTURE_MIRROR_NORMAL = 2,
	LEFT_TIRE_TEXTURE_SWAP_HALVES = 3,
};

struct LeftTireTexture
{
	unsigned int SourceHash;
	int Kind;
	bool Tried;
	TextureInfo* Copy;
};

#define MAX_LEFT_TIRE_TEXTURES 256

LeftTireTexture LeftTireTextures[MAX_LEFT_TIRE_TEXTURES];
int NumLeftTireTextures = 0;
bool LeftTireTexturesListed = false;
int RenderingLeftTire = 0; // Set by CarRenderInfo_Render around left tires

LeftTireTexture* LeftTireTreads_FindTexture(unsigned int hash)
{
	for (int i = 0; i < NumLeftTireTextures; i++)
		if (LeftTireTextures[i].SourceHash == hash) return &LeftTireTextures[i];
	return nullptr;
}

// A part with MIRROR = 0 wins over others with the same texture
void LeftTireTreads_AddTexture(unsigned int hash, int kind)
{
	if (!hash) return;

	LeftTireTexture* entry = LeftTireTreads_FindTexture(hash);
	if (entry)
	{
		if (kind == LEFT_TIRE_TEXTURE_NONE) entry->Kind = LEFT_TIRE_TEXTURE_NONE;
		return;
	}

	if (NumLeftTireTextures >= MAX_LEFT_TIRE_TEXTURES) return;

	entry = &LeftTireTextures[NumLeftTireTextures++];
	entry->SourceHash = hash;
	entry->Kind = kind;
	entry->Tried = false;
	entry->Copy = nullptr;
}

// Done on the first left tire, when the part database is long loaded
void LeftTireTreads_ListTextures()
{
	LeftTireTexturesListed = true;

	LeftTireTreads_AddTexture(CT_bStringHash("TREAD"), LEFT_TIRE_TEXTURE_MIRROR);
	LeftTireTreads_AddTexture(CT_bStringHash("TREAD_N"), LEFT_TIRE_TEXTURE_MIRROR_NORMAL);
	LeftTireTreads_AddTexture(CT_bStringHash("TREADR"), LEFT_TIRE_TEXTURE_MIRROR);
	LeftTireTreads_AddTexture(CT_bStringHash("TREADR_N"), LEFT_TIRE_TEXTURE_MIRROR_NORMAL);

	// Tire parts: NewGetCarPart reads the HEADLIGHT slot's types (with their overrides) for each car type
	for (int car_type = 0; car_type < CarCount; car_type++)
	{
		for (CarPart* part = CarPartDatabase_NewGetCarPart(gCarPartDB, car_type, CARSLOTID_UL_TIRE_TEXTURE, 0, 0, -1); part; part = CarPartDatabase_NewGetCarPart(gCarPartDB, car_type, CARSLOTID_UL_TIRE_TEXTURE, 0, part, -1))
		{
			unsigned int texture_hash = CarPart_GetAppliedAttributeUParam(part, CT_bStringHash("TEXTURE_NAME"), 0);
			if (!texture_hash) continue;

			int kind = CarPart_GetAppliedAttributeIParam(part, CT_bStringHash("MIRROR"), 1) ? LEFT_TIRE_TEXTURE_SWAP_HALVES : LEFT_TIRE_TEXTURE_NONE;
			LeftTireTreads_AddTexture(texture_hash, kind);
			LeftTireTreads_AddTexture(bStringHash2((char*)"_N", texture_hash), kind);
		}
	}
}

// DXT blocks: 4 rows of 4 pixels. Only the first num_rows rows are valid on mip levels under 4 pixels high.

void LeftTireTreads_FlipDXTColorBlock(BYTE* block, int num_rows)
{
	BYTE* rows = block + 4; // 2-bit indices, a byte per row
	for (int i = 0; i < num_rows / 2; i++)
	{
		BYTE temp = rows[i];
		rows[i] = rows[num_rows - 1 - i];
		rows[num_rows - 1 - i] = temp;
	}
}

void LeftTireTreads_FlipDXT3AlphaBlock(BYTE* block, int num_rows)
{
	WORD* rows = (WORD*)block; // 4-bit alpha, a word per row
	for (int i = 0; i < num_rows / 2; i++)
	{
		WORD temp = rows[i];
		rows[i] = rows[num_rows - 1 - i];
		rows[num_rows - 1 - i] = temp;
	}
}

void LeftTireTreads_FlipDXT5AlphaBlock(BYTE* block, int num_rows)
{
	BYTE* bits = block + 2; // 3-bit indices, 12 bits per row, 48 bits in all
	unsigned __int64 indices = 0;
	for (int i = 0; i < 6; i++) indices |= (unsigned __int64)bits[i] << (8 * i);

	unsigned int rows[4];
	for (int i = 0; i < 4; i++) rows[i] = (unsigned int)(indices >> (12 * i)) & 0xFFF;
	for (int i = 0; i < num_rows / 2; i++)
	{
		unsigned int temp = rows[i];
		rows[i] = rows[num_rows - 1 - i];
		rows[num_rows - 1 - i] = temp;
	}

	indices = 0;
	for (int i = 0; i < 4; i++) indices |= (unsigned __int64)rows[i] << (12 * i);
	for (int i = 0; i < 6; i++) bits[i] = (BYTE)(indices >> (8 * i));
}

// Inverts green (63 - G in 565) in both endpoints. DXT1 picks its mode from the endpoint order,
// so when inverting changes the order, the endpoints are swapped back and the indices remapped.
void LeftTireTreads_InvertGreenDXTColorBlock(BYTE* block, bool dxt1)
{
	WORD* colors = (WORD*)block;
	DWORD* indices = (DWORD*)(block + 4);

	bool four_colors = colors[0] > colors[1];
	colors[0] ^= 0x07E0;
	colors[1] ^= 0x07E0;

	if (!dxt1) return; // DXT3 and DXT5 always use four colours

	if (four_colors && colors[0] == colors[1])
	{
		*indices = 0; // All four colours are the same now
	}
	else if (four_colors ? colors[0] < colors[1] : colors[0] > colors[1])
	{
		WORD temp = colors[0];
		colors[0] = colors[1];
		colors[1] = temp;

		if (four_colors) *indices ^= 0x55555555; // 0 <-> 1, 2 <-> 3
		else
		{
			DWORD remapped = 0;
			for (int i = 0; i < 16; i++)
			{
				DWORD index = (*indices >> (2 * i)) & 3;
				if (index < 2) index ^= 1; // 0 <-> 1, the midpoint and transparent stay
				remapped |= index << (2 * i);
			}
			*indices = remapped;
		}
	}
}

// Rows are pixel rows for uncompressed formats and block rows for DXT
void LeftTireTreads_SwapRows(BYTE* bits, int pitch, int row_a, int row_b, int row_bytes, int start_byte = 0)
{
	BYTE* a = bits + row_a * pitch + start_byte;
	BYTE* b = bits + row_b * pitch + start_byte;
	for (int i = 0; i < row_bytes; i++)
	{
		BYTE temp = a[i];
		a[i] = b[i];
		b[i] = temp;
	}
}

void LeftTireTreads_ProcessLevel(BYTE* bits, int pitch, int width, int height, D3DFORMAT format, int kind)
{
	bool dxt = format == D3DFMT_DXT1 || format == D3DFMT_DXT3 || format == D3DFMT_DXT5;
	int block_size = format == D3DFMT_DXT1 ? 8 : 16;
	int color_offset = format == D3DFMT_DXT1 ? 0 : 8;

	int num_rows = dxt ? (height + 3) / 4 : height;
	int row_units = dxt ? (width + 3) / 4 : width; // blocks or pixels in a row
	int unit_size = dxt ? block_size : 4;
	int row_bytes = row_units * unit_size;

	if (kind == LEFT_TIRE_TEXTURE_SWAP_HALVES)
	{
		// Swap rows 25-50% and 50-75% of the centre square (columns 25-75%); the sidewall around it stays.
		// Not done on levels whose quarters don't fill whole pixels or DXT blocks.
		if (height < 4 || width < 4 || (height % 4) || (width % 4)) return;
		if (dxt && ((height / 4) % 4 || (width / 4) % 4)) return;
		int quarter = num_rows / 4;
		int column_quarter = row_units / 4;
		for (int i = 0; i < quarter; i++) LeftTireTreads_SwapRows(bits, pitch, quarter + i, 2 * quarter + i, 2 * column_quarter * unit_size, column_quarter * unit_size);
		return;
	}

	// Mirror along V
	for (int i = 0; i < num_rows / 2; i++) LeftTireTreads_SwapRows(bits, pitch, i, num_rows - 1 - i, row_bytes);

	if (dxt)
	{
		int rows_in_block = height < 4 ? height : 4;
		for (int row = 0; row < num_rows; row++)
		{
			BYTE* block = bits + row * pitch;
			for (int i = 0; i < row_units; i++, block += block_size)
			{
				if (format == D3DFMT_DXT3) LeftTireTreads_FlipDXT3AlphaBlock(block, rows_in_block);
				else if (format == D3DFMT_DXT5) LeftTireTreads_FlipDXT5AlphaBlock(block, rows_in_block);
				LeftTireTreads_FlipDXTColorBlock(block + color_offset, rows_in_block);
				if (kind == LEFT_TIRE_TEXTURE_MIRROR_NORMAL) LeftTireTreads_InvertGreenDXTColorBlock(block + color_offset, format == D3DFMT_DXT1);
			}
		}
	}
	else if (kind == LEFT_TIRE_TEXTURE_MIRROR_NORMAL)
	{
		for (int row = 0; row < num_rows; row++)
		{
			BYTE* pixel = bits + row * pitch;
			for (int i = 0; i < width; i++, pixel += 4) pixel[1] = 255 - pixel[1]; // B, G, R, A
		}
	}
}

TextureInfo* LeftTireTreads_MakeCopy(TextureInfo* source, int kind)
{
	BYTE* source_plat_info = (BYTE*)source->PlatInterface;
	if (!source_plat_info) return nullptr;

	IDirect3DTexture9* source_texture = *(IDirect3DTexture9**)(source_plat_info + 0x18);
	IDirect3DDevice9* device = *(IDirect3DDevice9**)0x982BDC;
	if (!source_texture || !device) return nullptr;

	D3DSURFACE_DESC desc;
	if (FAILED(source_texture->GetLevelDesc(0, &desc))) return nullptr;
	if (desc.Format != D3DFMT_A8R8G8B8 && desc.Format != D3DFMT_X8R8G8B8 && desc.Format != D3DFMT_DXT1 && desc.Format != D3DFMT_DXT3 && desc.Format != D3DFMT_DXT5) return nullptr;

	DWORD num_levels = source_texture->GetLevelCount();
	IDirect3DTexture9* texture = nullptr;
	if (FAILED(device->CreateTexture(desc.Width, desc.Height, num_levels, 0, desc.Format, D3DPOOL_MANAGED, &texture, nullptr)) || !texture) return nullptr;

	bool dxt = desc.Format == D3DFMT_DXT1 || desc.Format == D3DFMT_DXT3 || desc.Format == D3DFMT_DXT5;

	for (DWORD level = 0; level < num_levels; level++)
	{
		D3DSURFACE_DESC level_desc;
		D3DLOCKED_RECT source_rect, rect;
		if (FAILED(source_texture->GetLevelDesc(level, &level_desc))) goto failed;
		if (FAILED(source_texture->LockRect(level, &source_rect, nullptr, D3DLOCK_READONLY))) goto failed;
		if (FAILED(texture->LockRect(level, &rect, nullptr, 0)))
		{
			source_texture->UnlockRect(level);
			goto failed;
		}

		int num_rows = dxt ? (level_desc.Height + 3) / 4 : level_desc.Height;
		int row_bytes = dxt ? ((level_desc.Width + 3) / 4) * (desc.Format == D3DFMT_DXT1 ? 8 : 16) : level_desc.Width * 4;
		for (int row = 0; row < num_rows; row++)
			memcpy((BYTE*)rect.pBits + row * rect.Pitch, (BYTE*)source_rect.pBits + row * source_rect.Pitch, row_bytes);

		source_texture->UnlockRect(level);
		LeftTireTreads_ProcessLevel((BYTE*)rect.pBits, rect.Pitch, level_desc.Width, level_desc.Height, desc.Format, kind);
		texture->UnlockRect(level);
	}

	{
		// A TextureInfo the game never lists, with a PlatInfo of its own holding the new texture
		BYTE* plat_info = (BYTE*)malloc(0x20);
		TextureInfo* copy = (TextureInfo*)malloc(sizeof(TextureInfo));
		if (!plat_info || !copy)
		{
			free(plat_info);
			free(copy);
			goto failed;
		}

		memcpy(plat_info, source_plat_info, 0x20);
		*(BYTE**)(plat_info + 0x00) = plat_info; // bNode, linked to itself
		*(BYTE**)(plat_info + 0x04) = plat_info;
		*(IDirect3DTexture9**)(plat_info + 0x18) = texture;

		memcpy(copy, source, sizeof(TextureInfo));
		copy->PlatInterface = plat_info;
		copy->Next = copy;
		copy->Prev = copy;
		copy->NameHash = bStringHash2((char*)"_LEFT", source->NameHash);
		return copy;
	}

failed:
	texture->Release();
	return nullptr;
}

// Called for each strip of a left tire with the strip's 5 textures, which eViewPlatInterface::Render copies into the draw
void __cdecl LeftTireTreads_ReplaceStripTextures(TextureInfo** textures)
{
	if (!LeftTireTexturesListed) LeftTireTreads_ListTextures();

	for (int i = 0; i < 5; i++)
	{
		TextureInfo* texture = textures[i];
		if (!texture) continue;

		LeftTireTexture* entry = LeftTireTreads_FindTexture(texture->NameHash);
		if (!entry || entry->Kind == LEFT_TIRE_TEXTURE_NONE) continue;

		if (!entry->Tried)
		{
			entry->Tried = true;
			entry->Copy = LeftTireTreads_MakeCopy(texture, entry->Kind);
		}

		if (entry->Copy) textures[i] = entry->Copy;
	}
}
