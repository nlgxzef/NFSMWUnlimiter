#pragma once
#include "stdio.h"
#include "InGameTypes.h"
#include "InGameFunctions.h"
#include "FrontEndRenderingCar.h"
#include "CwoeeModLoader.h"

void __fastcall CarRenderInfo_RenderFlaresOnCar(CarRenderInfo* carRenderInfo, void* EDX_Unused, eView* view, bVector3* position, bMatrix4* body_matrix, int force_light_state, int reflection, int renderFlareFlags);
float CarRenderInfo_GetReflectionOffset(CarRenderInfo* carRenderInfo, float original);
void CarRenderInfo_RenderNeonLines(CarRenderInfo* carRenderInfo, eView* view, bVector3* position, bMatrix4* body_matrix);

void MapPartSlots()
{
	MapPartToSlot(CARPARTID_RIM_PAINT, CARSLOTID_UL_PAINT_RIM_REAR); // Rear Rim Paint
	MapPartToSlot(CARPARTID_VINYL_PAINT, CARSLOTID_UL_TIRE_SMOKE); // Tire Smoke
	MapPartToSlot(CARPARTID_VINYL_PAINT, CARSLOTID_UL_EXHAUST_FLAME); // Exhaust Flame
}

typedef int (*LoaderCarInfo_t)(bChunk*);
LoaderCarInfo_t LoaderCarInfo_Game = (LoaderCarInfo_t)0x756A90;
static injector::hook_back<LoaderCarInfo_t> hb_LoaderCarInfo;

int LoaderCarInfo_Hook(bChunk* chunk)
{
	int result = hb_LoaderCarInfo.fun(chunk);

	if (result)
	{
		switch (chunk->ID)
		{
		case BCHUNK_SPEED_CARTYPEINFO_TABLE: // Unlimiter stuff Part 1
			CarCount = CwoeeModLoader::GetNumCarTypeInfos(); // Chloe Mod Loader compatibility
			if (CarCount != 0)
			{
				CarArraySize = CarCount * SingleCarTypeInfoBlockSize;
			}
			else
			{
				CarArraySize = chunk->GetAlignedSize(0x10);
				CarCount = CarArraySize / SingleCarTypeInfoBlockSize;
			}

			CarTypeInfoArray = *(CarTypeInfo**)_CarTypeInfoArray;

			// Replacement model if model not found in array
			if (ReplacementCar > CarCount) ReplacementCar = 1;

			// load configs into UnlimiterData structs
			LoadCarConfigs();
			LoadBonusCars();
			LoadCopDestroyedStrings();
			LoadFNGFixes();
			LoadPaintGroups();
			LoadRimBrands();
			LoadVinylGroups();

			// Map new part slots for some extra customization parts
			MapPartSlots();

			// Backup tire angle to use later
			CarSelectTireSteerAngle_Backup = *(float*)_CarSelectTireSteerAngle;

			// Fix quantizers
			injector::WriteMemory<int>(0x9B1334, CarCount, true); // QuantCarType
			injector::WriteMemory<int>(0x9B1338, CarCount + 1, true);
			break;

		case BCHUNK_SPEED_CARPART_PACK_HEADER: // Unlimiter stuff Part 2
			DBCarPart = (CarPartDatabase*)_CarPartDB;
			int CarPartCount = DBCarPart->NumParts;

			if (CarPartCount > 16000)
			{
				// Fix quantizers
				injector::WriteMemory<int>(0x9B1478, CarPartCount, true); // QuantPartIndex
				injector::WriteMemory<int>(0x9B147C, CarPartCount + 1, true);
			}
			break;
		}
	}
	
	return result;
}

static injector::hook_back<void(*)(eView*, int, int)> hb_RenderFEFlares;
// Light flares (light flare colors) and neon lines on frontend cars
void RenderFEFlares(eView* view, int reflection, int renderFlareFlags)
{
	FrontEndRenderingCar* FECar;
	CarRenderInfo* _CarRenderInfo;
	bMatrix4 CarMatrix;
	bVector3 WorldPos;
	float ReflectionOffset;
	bVector3 feposoff = *(bVector3*)_feposoff;
	float ExtraPitch = 0;
	bMatrix4 RotationMatrix;
	int RenderFECarFlares_tmp = RenderFECarFlares;

	if (!*(int*)_DrawCars) return;

	bool DrawFlares = !DisableLightFlareColors && *(int*)_DrawLightFlares;
	bool DrawNeonLines = !DisableNeon && !reflection;
	if (!DrawFlares && !DrawNeonLines) return;

	for (FECar = *(FrontEndRenderingCar**)_FrontEndRenderingCarList;
		FECar != (FrontEndRenderingCar*)_FrontEndRenderingCarList;
		FECar = FECar->GetNext())
	{
		_CarRenderInfo = FECar->RenderInfo;

		if (_CarRenderInfo && FECar->Visible)
		{
			bool DrawCarFlares = false;
			if (DrawFlares)
			{
				if (ForceLightsOnInFE && (RenderFECarFlares_tmp == -1)) RenderFECarFlares_tmp = 1;
				_CarRenderInfo->mOnLights = 0; // OnLights

				if ((RenderFECarFlares_tmp != -1))
				{
					if (LightTextureSwapInFE)
					{
						if (RenderFECarFlares_tmp & 1) _CarRenderInfo->mOnLights |= 7; // Head
						if (RenderFECarFlares_tmp & 2) _CarRenderInfo->mOnLights |= 56; // Brake
						if (RenderFECarFlares_tmp & 4) _CarRenderInfo->mOnLights |= 192; // Reverse
					}

					DrawCarFlares = true;
				}
			}

			if (!DrawCarFlares && !DrawNeonLines) continue;

			bCopy(&CarMatrix, &FECar->BodyMatrix);
			WorldPos.x = FECar->Position.x;
			WorldPos.y = FECar->Position.y;
			WorldPos.z = FECar->Position.z;

			if (reflection)
			{
				CarMatrix.v2.x = -CarMatrix.v2.x;
				CarMatrix.v2.y = -CarMatrix.v2.y;
				CarMatrix.v2.z = -CarMatrix.v2.z;

				// Get Reflection offset from ecar
				Attrib_Gen_ecar_LayoutStruct* eCarAttributes = _CarRenderInfo->mAttributes.GetLayout();
				ReflectionOffset = CarRenderInfo_GetReflectionOffset(_CarRenderInfo, eCarAttributes->ReflectionOffset);

				WorldPos.x += feposoff.x + CarMatrix.v2.x * ReflectionOffset;
				WorldPos.y += feposoff.y + CarMatrix.v2.y * ReflectionOffset;
				WorldPos.z += feposoff.z + CarMatrix.v2.z * ReflectionOffset;
			}

			// Apply extra pitch fixup
			bCopy(&CarMatrix, &FECar->BodyMatrix);
			RotationMatrix.v0.x = 1.0f;
			RotationMatrix.v1.y = 1.0f;
			RotationMatrix.v2.z = 1.0f;
			RotationMatrix.v3.w = 1.0f;
			ExtraPitch = FECar->ExtraPitch;
			eRotateY(&RotationMatrix, &RotationMatrix, bDegToShort(ExtraPitch));
			eMulMatrix(&CarMatrix, &RotationMatrix, &CarMatrix);
			CarMatrix.v3.x += CarMatrix.v2.x;
			CarMatrix.v3.y += CarMatrix.v2.y;
			CarMatrix.v3.z += CarMatrix.v2.z;

			// Render
			if (DrawCarFlares) CarRenderInfo_RenderFlaresOnCar(_CarRenderInfo, 0, view, &WorldPos, &CarMatrix, RenderFECarFlares_tmp, reflection, renderFlareFlags);
			if (DrawNeonLines) CarRenderInfo_RenderNeonLines(_CarRenderInfo, view, &WorldPos, &CarMatrix);
		}
	}

	//hb_RenderFEFlares.fun(view, reflection, renderFlareFlags);
}

DWORD GetWheelTextureHash(RideInfo* _RideInfo, int index)
{
	CarPart* RimPart = RideInfo_GetPart(_RideInfo, index == 0 ? CARSLOTID_FRONT_WHEEL : CARSLOTID_REAR_WHEEL);
	if (!RimPart) return 0;

	DWORD TextureHash = CarPart_GetTextureNameHash(RimPart);
	if (TextureHash) return bStringHash2((char*)"_WHEEL", TextureHash);

	return CarConfigs[_RideInfo->Type].Textures.TireInnerMask
		? bStringHash2((char*)"_TIRE", CarPart_GetCarTypeNameHash(RimPart))
		: 0;
}

DWORD GetWheelTextureMaskHash(RideInfo* _RideInfo, int index)
{
	CarPart* RimPart = RideInfo_GetPart(_RideInfo, index == 0 ? CARSLOTID_FRONT_WHEEL : CARSLOTID_REAR_WHEEL);
	if (!RimPart) return 0;

	DWORD TextureHash = CarPart_GetTextureNameHash(RimPart);
	if (TextureHash) return bStringHash2((char*)"_WHEEL_INNER_MASK", TextureHash);
	return CarConfigs[_RideInfo->Type].Textures.TireInnerMask
		? bStringHash2((char*)"_TIRE_INNER_MASK", CarPart_GetCarTypeNameHash(RimPart))
		: 0;
}

// AnySizeWheelComposite and AnySizeSkinComposite
// The game composites the rims (CompositeWheel) and skins (CompositeSkin) pixel by pixel into their dummy textures
// (DUMMY_WHEEL/DUMMY_SPINNER, the skin), and only when the sources are the dummy's size: CompositeWheel refuses
// any other size, CompositeSkin walks the dummy's size over the vinyl and its mask whatever their sizes are.
// These scale the sources to the dummy's size first, then do what the game does.
void*(__thiscall* TextureInfo_LockImage)(TextureInfo* texture_info, int lock_type) = (void*(__thiscall*)(TextureInfo*, int))0x6BED80;
void(__thiscall* TextureInfo_UnlockImage)(TextureInfo* texture_info, void* image) = (void(__thiscall*)(TextureInfo*, void*))0x6BEDB0;
unsigned int*(__thiscall* TextureInfo_LockPalette)(TextureInfo* texture_info, int lock_type) = (unsigned int*(__thiscall*)(TextureInfo*, int))0x6BEDC0;
void(__thiscall* TextureInfo_UnlockPalette)(TextureInfo* texture_info, void* palette) = (void(__thiscall*)(TextureInfo*, void*))0x6BEDD0;
unsigned int(*ScaleColours)(unsigned int colour, unsigned int scale) = (unsigned int(*)(unsigned int, unsigned int))0x73AD90;
unsigned int(*GetBlendColour)(unsigned int* colours, float* weights, int num_colours, int normalize) = (unsigned int(*)(unsigned int*, float*, int, int))0x73AE60;
void(*eUnSwizzle8bitPalette)(unsigned int* palette) = (void(*)(unsigned int*))0x6CB650;
void(*eSwizzle8bitPalette)(unsigned int* palette) = (void(*)(unsigned int*))0x6CB640;
int(*CompositeSkin8_Game)(DWORD* params) = (int(*)(DWORD*))0x748AD0; // CompositeSkin(SkinCompositeParams*)
int(*CompositeSkin32_Game)(DWORD* params) = (int(*)(DWORD*))0x73B010; // CompositeSkin32(SkinCompositeParams*)
int(*DumpPreComp_Game)(DWORD* layer, TextureInfo* dest) = (int(*)(DWORD*, TextureInfo*))0x73B360; // DumpPreComp(VinylLayerInfo*, TextureInfo*)

#define TEXTURE_IS_32BIT(t) ((t)->ImageCompressionType == 32)
#define TEXTURE_IS_8BIT(t) ((t)->ImageCompressionType == 8)
#define TEXTURES_SAME_SIZE(a, b) ((a)->Width == (b)->Width && (a)->Height == (b)->Height)

// Bilinear sample of a packed 32-bit image at (u, v) in 0..1
unsigned int AnySizeComposite_Sample32(unsigned int* Pixels, int Width, int Height, float u, float v)
{
	float x = u * Width - 0.5f, y = v * Height - 0.5f;
	if (x < 0.0f) x = 0.0f;
	if (y < 0.0f) y = 0.0f;
	int x0 = (int)x, y0 = (int)y;
	if (x0 > Width - 1) x0 = Width - 1;
	if (y0 > Height - 1) y0 = Height - 1;
	int x1 = x0 + 1 < Width ? x0 + 1 : x0, y1 = y0 + 1 < Height ? y0 + 1 : y0;
	float fx = x - x0, fy = y - y0;
	if (fx > 1.0f) fx = 1.0f;
	if (fy > 1.0f) fy = 1.0f;

	unsigned int c00 = Pixels[y0 * Width + x0], c10 = Pixels[y0 * Width + x1];
	unsigned int c01 = Pixels[y1 * Width + x0], c11 = Pixels[y1 * Width + x1];
	unsigned int Result = 0;
	for (int Shift = 0; Shift < 32; Shift += 8)
	{
		float Top = ((c00 >> Shift) & 0xFF) * (1.0f - fx) + ((c10 >> Shift) & 0xFF) * fx;
		float Bottom = ((c01 >> Shift) & 0xFF) * (1.0f - fx) + ((c11 >> Shift) & 0xFF) * fx;
		int Channel = (int)(Top * (1.0f - fy) + Bottom * fy + 0.5f);
		Result |= (unsigned int)(Channel > 255 ? 255 : Channel) << Shift;
	}
	return Result;
}

// Nearest pixel of a Width x Height image for (x, y) of a DestWidth x DestHeight one
inline int AnySizeComposite_Nearest(int Width, int Height, int DestWidth, int DestHeight, int x, int y)
{
	int sx = (int)((x + 0.5f) * Width / DestWidth), sy = (int)((y + 0.5f) * Height / DestHeight);
	if (sx > Width - 1) sx = Width - 1;
	if (sy > Height - 1) sy = Height - 1;
	return sy * Width + sx;
}

// A copy of an image scaled to DestWidth x DestHeight: bilinear for 32-bit colours, nearest for 8-bit palette indices. free() it.
void* AnySizeComposite_Scale(void* Pixels, int Width, int Height, bool Is32Bit, int DestWidth, int DestHeight)
{
	if (!Pixels || Width <= 0 || Height <= 0 || DestWidth <= 0 || DestHeight <= 0) return nullptr;

	if (Is32Bit)
	{
		unsigned int* Scaled = (unsigned int*)malloc(DestWidth * DestHeight * 4);
		if (!Scaled) return nullptr;
		for (int y = 0; y < DestHeight; y++)
		{
			float v = (y + 0.5f) / DestHeight;
			for (int x = 0; x < DestWidth; x++)
				Scaled[y * DestWidth + x] = AnySizeComposite_Sample32((unsigned int*)Pixels, Width, Height, (x + 0.5f) / DestWidth, v);
		}
		return Scaled;
	}

	BYTE* Scaled = (BYTE*)malloc(DestWidth * DestHeight);
	if (!Scaled) return nullptr;
	for (int y = 0; y < DestHeight; y++)
		for (int x = 0; x < DestWidth; x++)
			Scaled[y * DestWidth + x] = ((BYTE*)Pixels)[AnySizeComposite_Nearest(Width, Height, DestWidth, DestHeight, x, y)];
	return Scaled;
}

// The paint CompositeWheel gives CompositeWheel32/8: RED | GREEN << 8 | BLUE << 16 | GLOSS << 24, or -1 without a paint part
unsigned int CompositeWheel_GetPaint(RideInfo* ride_info, int paint_slot)
{
	CarPart* PaintPart = RideInfo_GetPart(ride_info, paint_slot);
	if (!PaintPart) return 0xFFFFFFFF;

	CarPartAttribute* Attribute;
	unsigned int Red = (Attribute = CarPart_GetAttribute(PaintPart, CT_bStringHash("RED"), 0)) ? Attribute->Params.iParam : 0;
	unsigned int Green = (Attribute = CarPart_GetAttribute(PaintPart, CT_bStringHash("GREEN"), 0)) ? Attribute->Params.iParam : 0;
	unsigned int Blue = (Attribute = CarPart_GetAttribute(PaintPart, CT_bStringHash("BLUE"), 0)) ? Attribute->Params.iParam : 0;
	unsigned int Gloss = (Attribute = CarPart_GetAttribute(PaintPart, CT_bStringHash("GLOSS"), 0)) ? Attribute->Params.iParam : 0;
	return Red | ((Green | ((Blue | (Gloss << 8)) << 8)) << 8);
}

// CompositeWheel32 (0x73B640), with the source and mask scaled to the dummy
int CompositeWheel32_AnySize(TextureInfo* Dest, TextureInfo* Source, TextureInfo* Mask, unsigned int Paint)
{
	unsigned int RemapColour = (Paint & 0xFF00FF00) | ((Paint >> 16) & 0xFF) | ((Paint & 0xFF) << 16); // red and blue swapped, as the game does

	int Width = Dest->Width, Height = Dest->Height;
	unsigned int* DestPixels = (unsigned int*)TextureInfo_LockImage(Dest, 1);
	unsigned int* SourcePixels = (unsigned int*)TextureInfo_LockImage(Source, 0);
	unsigned int* MaskPixels = (unsigned int*)TextureInfo_LockImage(Mask, 0);

	if (DestPixels && SourcePixels && MaskPixels)
	{
		for (int y = 0; y < Height; y++)
		{
			float v = (y + 0.5f) / Height;
			for (int x = 0; x < Width; x++)
			{
				float u = (x + 0.5f) / Width;
				unsigned int SourcePixel = AnySizeComposite_Sample32(SourcePixels, Source->Width, Source->Height, u, v);
				float Weight = ((AnySizeComposite_Sample32(MaskPixels, Mask->Width, Mask->Height, u, v) >> 8) & 0xFF) * 0.0039215689f; // the mask's second byte

				unsigned int Colours[2] = { SourcePixel, ScaleColours(SourcePixel, RemapColour) };
				float Weights[2] = { 1.0f - Weight, Weight };
				DestPixels[y * Width + x] = SourcePixel ^ ((SourcePixel ^ GetBlendColour(Colours, Weights, 2, 0)) & 0xFFFFFF); // painted RGB, the source's alpha
			}
		}
	}

	if (MaskPixels) TextureInfo_UnlockImage(Mask, MaskPixels);
	if (SourcePixels) TextureInfo_UnlockImage(Source, SourcePixels);
	if (DestPixels) TextureInfo_UnlockImage(Dest, DestPixels);
	return 1;
}

// CompositeWheel8 (0x73B470), with the source and mask scaled to the dummy
int CompositeWheel8_AnySize(TextureInfo* Dest, TextureInfo* Source, TextureInfo* Mask, unsigned int Paint)
{
	int Width = Dest->Width, Height = Dest->Height;
	BYTE* DestPixels = (BYTE*)TextureInfo_LockImage(Dest, 1);
	unsigned int* DestPalette = TextureInfo_LockPalette(Dest, 1);
	BYTE* SourcePixels = (BYTE*)TextureInfo_LockImage(Source, 0);
	unsigned int* SourcePalette = TextureInfo_LockPalette(Source, 0);
	BYTE* MaskPixels = (BYTE*)TextureInfo_LockImage(Mask, 0);
	unsigned int* MaskPalette = TextureInfo_LockPalette(Mask, 0);

	if (DestPixels && DestPalette && SourcePixels && SourcePalette && MaskPixels && MaskPalette)
	{
		eUnSwizzle8bitPalette(DestPalette);
		eUnSwizzle8bitPalette(SourcePalette);
		eUnSwizzle8bitPalette(MaskPalette);

		// The dummy's palette: 16 mask levels x 16 source colours
		for (int Level = 0; Level < 16; Level++)
		{
			float Weights[2] = { 1.0f - Level * 0.06666667f, Level * 0.06666667f };
			for (int Index = 0; Index < 16; Index++)
			{
				unsigned int Colours[2] = { SourcePalette[Index], ScaleColours(SourcePalette[Index], Paint) };
				DestPalette[Level * 16 + Index] = Colours[0] ^ ((Colours[0] ^ GetBlendColour(Colours, Weights, 2, 0)) & 0xFFFFFF);
			}
		}

		eUnSwizzle8bitPalette(DestPalette); // as the game does
		eUnSwizzle8bitPalette(SourcePalette);

		for (int y = 0; y < Height; y++)
			for (int x = 0; x < Width; x++)
			{
				BYTE SourceIndex = SourcePixels[AnySizeComposite_Nearest(Source->Width, Source->Height, Width, Height, x, y)];
				BYTE MaskIndex = MaskPixels[AnySizeComposite_Nearest(Mask->Width, Mask->Height, Width, Height, x, y)];
				DestPixels[y * Width + x] = SourceIndex + 16 * ((MaskPalette[MaskIndex] >> 4) & 0xF);
			}

		eSwizzle8bitPalette(MaskPalette);
	}

	if (MaskPalette) TextureInfo_UnlockPalette(Mask, MaskPalette);
	if (DestPalette) TextureInfo_UnlockPalette(Dest, DestPalette);
	if (SourcePalette) TextureInfo_UnlockPalette(Source, SourcePalette);
	if (MaskPixels) TextureInfo_UnlockImage(Mask, MaskPixels);
	if (SourcePixels) TextureInfo_UnlockImage(Source, SourcePixels);
	if (DestPixels) TextureInfo_UnlockImage(Dest, DestPixels);
	return 1;
}

// CompositeWheel (0x749A00), which also takes textures of other sizes than the dummy's
int CompositeWheel_AnySize(RideInfo* ride_info, DWORD dest_namehash, DWORD src_namehash, DWORD mask_namehash, int paint_slot)
{
	TextureInfo* Dest = AnySizeWheelComposite ? GetTextureInfo(dest_namehash, 0, 0) : nullptr;
	TextureInfo* Source = Dest ? GetTextureInfo(src_namehash, 0, 0) : nullptr;
	TextureInfo* Mask = Dest ? GetTextureInfo(mask_namehash, 0, 0) : nullptr;

	// Same size, missing textures, or 32-bit and 8-bit mixed (the game refuses those too): the game as before
	if (!Dest || !Source || !Mask || (TEXTURES_SAME_SIZE(Source, Dest) && TEXTURES_SAME_SIZE(Mask, Dest)))
		return CompositeWheel(ride_info, dest_namehash, src_namehash, mask_namehash, paint_slot);

	if (TEXTURE_IS_32BIT(Dest) && TEXTURE_IS_32BIT(Source) && TEXTURE_IS_32BIT(Mask))
		return CompositeWheel32_AnySize(Dest, Source, Mask, CompositeWheel_GetPaint(ride_info, paint_slot));
	if (TEXTURE_IS_8BIT(Dest) && TEXTURE_IS_8BIT(Source) && TEXTURE_IS_8BIT(Mask))
		return CompositeWheel8_AnySize(Dest, Source, Mask, CompositeWheel_GetPaint(ride_info, paint_slot));

	return CompositeWheel(ride_info, dest_namehash, src_namehash, mask_namehash, paint_slot);
}

// CompositeSkin's VinylLayerInfo (13 DWORDs) and SkinCompositeParams (dest TextureInfo, 5 colours, 1 layer, layer count)
#define VINYL_LAYER_TEXTURE 1
#define VINYL_LAYER_MASK_TEXTURE 2
#define VINYL_LAYER_PIXELS 3
#define VINYL_LAYER_MASK_PIXELS 5
#define SKIN_COMPOSITE_PARAMS_LAYER 6

// Swaps a vinyl's (and its mask's) locked pixels for copies scaled to the skin's size, when the sizes differ.
// Scaled[0..1] get the copies, to be given back with AnySizeSkinComposite_Restore.
void AnySizeSkinComposite_Scale(DWORD* Layer, TextureInfo* Dest, void** Original, void** Scaled)
{
	for (int i = 0; i < 2; i++)
	{
		int TextureIndex = i ? VINYL_LAYER_MASK_TEXTURE : VINYL_LAYER_TEXTURE;
		int PixelsIndex = i ? VINYL_LAYER_MASK_PIXELS : VINYL_LAYER_PIXELS;
		TextureInfo* Texture = (TextureInfo*)Layer[TextureIndex];
		Original[i] = (void*)Layer[PixelsIndex];
		Scaled[i] = nullptr;

		if (AnySizeSkinComposite < 0 || !Dest || !Texture || !Original[i] || TEXTURES_SAME_SIZE(Texture, Dest)) continue;
		if (Texture->ImageCompressionType != Dest->ImageCompressionType || !(TEXTURE_IS_32BIT(Dest) || TEXTURE_IS_8BIT(Dest))) continue; // what the game doesn't composite either

		Scaled[i] = AnySizeComposite_Scale(Original[i], Texture->Width, Texture->Height, TEXTURE_IS_32BIT(Dest), Dest->Width, Dest->Height);
		if (Scaled[i]) Layer[PixelsIndex] = (DWORD)Scaled[i];
	}
}

void AnySizeSkinComposite_Restore(DWORD* Layer, void** Original, void** Scaled)
{
	for (int i = 0; i < 2; i++)
	{
		if (!Scaled[i]) continue;
		Layer[i ? VINYL_LAYER_MASK_PIXELS : VINYL_LAYER_PIXELS] = (DWORD)Original[i];
		free(Scaled[i]);
	}
}

// Whether a vinyl (or its mask) isn't the skin's size and wasn't scaled to it (AnySizeSkinComposite = -1, mixed formats, no memory).
// The game would walk the skin's size over it, reading past a smaller one (a crash) or garbling a bigger one,
// so it's refused instead, as CompositeWheel refuses rims. Scaled: from AnySizeSkinComposite_Scale.
bool AnySizeSkinComposite_IsRefused(DWORD* Layer, TextureInfo* Dest, void** Scaled)
{
	if (!Layer[0] || !Dest) return false; // m_LayerHash: no vinyl

	for (int i = 0; i < 2; i++)
	{
		TextureInfo* Texture = (TextureInfo*)Layer[i ? VINYL_LAYER_MASK_TEXTURE : VINYL_LAYER_TEXTURE];
		if (Texture && !TEXTURES_SAME_SIZE(Texture, Dest) && !Scaled[i]) return true;
	}
	return false;
}

// Composites the skin without a refused vinyl: the compositors skip a layer whose m_LayerHash is 0, leaving the base paint
int AnySizeSkinComposite_Composite(DWORD* params, int(*Composite)(DWORD*))
{
	DWORD* Layer = params + SKIN_COMPOSITE_PARAMS_LAYER;
	DWORD LayerHash = Layer[0];

	void* Original[2]; void* Scaled[2];
	AnySizeSkinComposite_Scale(Layer, (TextureInfo*)params[0], Original, Scaled);
	if (AnySizeSkinComposite_IsRefused(Layer, (TextureInfo*)params[0], Scaled)) Layer[0] = 0;
	int Result = Composite(params);
	AnySizeSkinComposite_Restore(Layer, Original, Scaled);

	Layer[0] = LayerHash;
	return Result;
}

// 4th vinyl remap colour
// The compositors weight a vinyl's remap colours by its texel's channels: GetBlendColour(m_RemapColours, { R, G, B, 0 }, 3, 1).
// The 4th colour never gets a weight, so purple areas come out as colours 1 and 3 added together.
// For vinyls with 4 remap colours, CompositeSkin(RideInfo*) marks the layer's m_RemapPalette (the REMAP attribute, right before
// m_RemapColours) with VINYL_REMAP_FOUR_COLOURS. The game only tests it for non-zero, and the composite cache still compares it.
// The blend then takes purple (the lower of the red and blue weights) out of colours 1 and 3 and gives it to colour 4.
#define VINYL_REMAP_FOUR_COLOURS 0x80000000

// CompositeSkin(RideInfo*): CarPart::GetAppliedAttributeIParam(REMAP) for the vinyl part, stored in the layer's m_RemapPalette
unsigned int __fastcall CompositeSkin_GetRemapPalette(CarPart* vinyl_part, void* EDX_Unused, unsigned int namehash, int default_value)
{
	unsigned int remap = CarPart_GetAppliedAttributeIParam(vinyl_part, namehash, default_value);
	if (remap && (int)CarPart_GetAppliedAttributeIParam(vinyl_part, CT_bStringHash("NUMREMAPCOLOURS"), 0) >= 4) remap |= VINYL_REMAP_FOUR_COLOURS;
	return remap;
}

// The compositors' remap blends; colours is a layer's m_RemapColours, so colours[-1] is its m_RemapPalette
unsigned int GetBlendColour_RemapColours(unsigned int* colours, float* weights, int num_colours, int normalize)
{
	if (num_colours != 3 || !(colours[-1] & VINYL_REMAP_FOUR_COLOURS)) return GetBlendColour(colours, weights, num_colours, normalize);

	float FourWeights[4] = { weights[0], weights[1], weights[2], 0.0f };
	float Purple = FourWeights[0] < FourWeights[2] ? FourWeights[0] : FourWeights[2];
	FourWeights[0] -= Purple;
	FourWeights[2] -= Purple;
	FourWeights[3] = Purple;
	return GetBlendColour(colours, FourWeights, 4, normalize);
}

// CompositeSkin(SkinCompositeParams*) (0x748AD0) and CompositeSkin32 (0x73B010), called by CompositeSkin(RideInfo*)
int CompositeSkin8_AnySize(DWORD* params)
{
	return AnySizeSkinComposite_Composite(params, CompositeSkin8_Game);
}

int CompositeSkin32_AnySize(DWORD* params)
{
	return AnySizeSkinComposite_Composite(params, CompositeSkin32_Game);
}

// DumpPreComp (0x73B360): copies a precomposited vinyl into the skin as it is
int DumpPreComp_AnySize(DWORD* layer, TextureInfo* dest)
{
	void* Original[2]; void* Scaled[2];
	AnySizeSkinComposite_Scale(layer, dest, Original, Scaled);
	int Result = 1; // Refused: the skin isn't touched (CompositeSkin(RideInfo*) returns 1 after it anyway)
	if (!AnySizeSkinComposite_IsRefused(layer, dest, Scaled)) Result = DumpPreComp_Game(layer, dest);
	AnySizeSkinComposite_Restore(layer, Original, Scaled);
	return Result;
}

void CompositeRim(RideInfo* _RideInfo)
{
	DWORD CompositeWheelHash; // ebx
	DWORD WheelTexHash; // edi
	DWORD TextureNameHash; // eax MAPDST
	DWORD WheelInnerMaskTexHash; // eax

	for (int i = 0; i < 2; i++)
	{
		CompositeWheelHash = (&_RideInfo->mCompositeWheelHash)[i]; // DUMMY_WHEELx, DUMMY_SPINNERx (i = 0: mCompositeWheelHash, i = 1: mCompositeSpinnerHash)
		WheelTexHash = GetWheelTextureHash(_RideInfo, i);
		WheelInnerMaskTexHash = GetWheelTextureMaskHash(_RideInfo, i);
		// Rear rims use the rear rim paint, or the front one when there's none (older saves, presets, cars that only bought a front paint)
		int PaintSlot = (i && SeparateRims && RideInfo_GetPart(_RideInfo, CARSLOTID_UL_PAINT_RIM_REAR)) ? CARSLOTID_UL_PAINT_RIM_REAR : CARSLOTID_PAINT_RIM;
		CompositeWheel_AnySize(_RideInfo, CompositeWheelHash, WheelTexHash, WheelInnerMaskTexHash, PaintSlot);
	}
}

static injector::hook_back<int(*)(DWORD*, int, int, RideInfo*)> hb_GetTempCarSkinTextures;
int GetTempCarSkinTextures(DWORD* textures_to_load, int num_textures, int max_textures, RideInfo* ride)
{
	CarPart* VinylPart; // r3
	DWORD VinylLayerHash; // r29
	DWORD VinylLayerMaskHash; // r30
	DWORD WheelTextureHash; // r30
	DWORD WheelTextureMaskHash; // r3
	DWORD SpinnerTextureHash; // r30
	DWORD SpinnerTextureMaskHash; // r3

	// VINYL_LAYER0
	VinylPart = RideInfo_GetPart(ride, CARSLOTID_VINYL_LAYER0);
	if (VinylPart)
	{
		VinylLayerHash = GetVinylLayerHash_Game(ride, 0);
		VinylLayerMaskHash = GetVinylLayerMaskHash_Game(ride, 0);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, VinylLayerHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, VinylLayerMaskHash);
	}

	// FRONT_WHEEL
	WheelTextureHash = GetWheelTextureHash((RideInfo*)ride, 0);
	WheelTextureMaskHash = GetWheelTextureMaskHash((RideInfo*)ride, 0);
	if (WheelTextureHash && WheelTextureMaskHash)
	{
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, WheelTextureHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, WheelTextureMaskHash);
	}

	// REAR_WHEEL
	WheelTextureHash = GetWheelTextureHash((RideInfo*)ride, 1);
	WheelTextureMaskHash = GetWheelTextureMaskHash((RideInfo*)ride, 1);
	if (WheelTextureHash && WheelTextureMaskHash)
	{
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, WheelTextureHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, WheelTextureMaskHash);

		//textures_to_load[180 - 87] = WheelTextureHash; // REAR WHEEL PAINT??
	}

	// SPINNER
	/*
	SpinnerTextureHash = GetSpinnerTextureHash(ride);
	SpinnerTextureMaskHash = GetSpinnerTextureMaskHash(ride);
	if (SpinnerTextureHash && SpinnerTextureMaskHash)
	{
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, SpinnerTextureHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, SpinnerTextureMaskHash);
	}*/

	//
	num_textures = hb_GetTempCarSkinTextures.fun(textures_to_load, num_textures, max_textures, ride);

	return num_textures;
}

DWORD FindScreenInfo(char const* ScreenName, int MenuID)
{
	if (MenuID >= MenuID::Customize_Rims_Min && MenuID <= MenuID::Customize_Rims_Last) // Rims (front)
	{
		return FindScreenInfo_Game("Rims.fng", -1);
	}
	else if (MenuID >= MenuID::Customize_Vinyls_First && MenuID <= MenuID::Customize_Vinyls_Last) // Vinyls
	{
		if (MenuID - MenuID::Customize_Vinyls_First >= VinylGroups.size()) MenuID = MenuID::Customize_Vinyls_AltCam;
		else MenuID = VinylGroups[MenuID - MenuID::Customize_Vinyls_First].UseAltCamera ? MenuID::Customize_Vinyls_AltCam : MenuID::Customize_Vinyls_DefaultCam;
	}

	return FindScreenInfo_Game(ScreenName, MenuID);
}

void*(__thiscall* cFEng_FindPackageAtBase)(void* _cFEng) = (void*(__thiscall*)(void*))0x516AC0;

DWORD FindScreenCameraInfo(DWORD ScreenInfo)
{
	DWORD result = FindScreenCameraInfo_Game(ScreenInfo);

	GarageMainScreen* TheGarageMainScreen = (GarageMainScreen*)GarageMainScreen_GetInstance();
	if (!TheGarageMainScreen) return result;

	int MenuID = TheGarageMainScreen->mCustomizationCategory;

	// Get CarType Info
	FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
	if ((MenuID <= MenuID::Customize_First && MenuID >= MenuID::Customize_Last) || !TheFECarRecord) return result;

	int CarTypeID = FECarRecord_GetType(TheFECarRecord);

	// Damage part menus without [Cameras] PartsDamage<Slot> use the closest part menu's camera, from the vanilla VLT (customize_<package>_<menu>) or its Unlimiter camera below
	DWORD DamagePartAngle = 0;
	if (IsDamagePartMenu(MenuID))
	{
		switch (MenuID)
		{
		case MenuID::Customize_Parts_DamageFrontWindow:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageFrontWindow;
			MenuID = MenuID::Customize_Parts_Hoods;
			break;
		case MenuID::Customize_Parts_DamageBody:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageBody;
			MenuID = MenuID::Customize_Parts_Bodykits;
			break;
		case MenuID::Customize_Parts_DamageCopLights:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageCopLights;
			MenuID = MenuID::Customize_Parts_RoofScoops;
			break;
		case MenuID::Customize_Parts_DamageCopSpoiler:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageCopSpoiler;
			MenuID = MenuID::Customize_Parts_Spoilers;
			break;
		case MenuID::Customize_Parts_DamageFrontWheel:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageFrontWheel;
			MenuID = MenuID::Customize_Parts_Rims;
			break;
		case MenuID::Customize_Parts_DamageLeftBrakelight:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageLeftBrakelight;
			MenuID = MenuID::Customize_Parts_Taillights;
			break;
		case MenuID::Customize_Parts_DamageRightBrakelight:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageRightBrakelight;
			MenuID = MenuID::Customize_Parts_Taillights;
			break;
		case MenuID::Customize_Parts_DamageLeftHeadlight:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageLeftHeadlight;
			MenuID = MenuID::Customize_Parts_Headlights;
			break;
		case MenuID::Customize_Parts_DamageRightHeadlight:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageRightHeadlight;
			MenuID = MenuID::Customize_Parts_Headlights;
			break;
		case MenuID::Customize_Parts_DamageHood:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageHood;
			MenuID = MenuID::Customize_Parts_Hoods;
			break;
		case MenuID::Customize_Parts_DamageBushguard:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageBushguard;
			MenuID = MenuID::Customize_Parts_Bodykits;
			break;
		case MenuID::Customize_Parts_DamageFrontBumper:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageFrontBumper;
			MenuID = MenuID::Customize_Parts_Bodykits;
			break;
		case MenuID::Customize_Parts_DamageRightDoor:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageRightDoor;
			MenuID = MenuID::Customize_Parts_Mirrors;
			break;
		case MenuID::Customize_Parts_DamageRightRearDoor:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageRightRearDoor;
			MenuID = MenuID::Customize_Parts_Mirrors;
			break;
		case MenuID::Customize_Parts_DamageTrunk:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageTrunk;
			MenuID = MenuID::Customize_Parts_Spoilers;
			break;
		case MenuID::Customize_Parts_DamageRearBumper:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageRearBumper;
			MenuID = MenuID::Customize_Parts_Spoilers;
			break;
		case MenuID::Customize_Parts_DamageRearLeftWindow:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageRearLeftWindow;
			MenuID = MenuID::Customize_Parts_Mirrors;
			break;
		case MenuID::Customize_Parts_DamageFrontLeftWindow:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageFrontLeftWindow;
			MenuID = MenuID::Customize_Parts_Mirrors;
			break;
		case MenuID::Customize_Parts_DamageFrontRightWindow:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageFrontRightWindow;
			MenuID = MenuID::Customize_Parts_Mirrors;
			break;
		case MenuID::Customize_Parts_DamageRearRightWindow:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageRearRightWindow;
			MenuID = MenuID::Customize_Parts_Mirrors;
			break;
		case MenuID::Customize_Parts_DamageLeftDoor:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageLeftDoor;
			MenuID = MenuID::Customize_Parts_Mirrors;
			break;
		case MenuID::Customize_Parts_DamageLeftRearDoor:
			DamagePartAngle = CarConfigs[CarTypeID].Cameras.PartsDamageLeftRearDoor;
			MenuID = MenuID::Customize_Parts_Mirrors;
			break;
		}

		BYTE* FEPkgAtBase = (BYTE*)cFEng_FindPackageAtBase(*(void**)cFEng_mInstance);
		if (FEPkgAtBase) result = FindScreenCameraInfo_Game(FindScreenInfo_Game(*(char**)(FEPkgAtBase + 0x0C), MenuID)); // FEPackage::Name
	}

	DWORD CustomAngle = 0;
	if (MenuID >= MenuID::Customize_Rims_Min && MenuID <= MenuID::Customize_Rims_Last) // Rims
	{
		if (SeparateRims)
		{
			switch (RimsToCustomize)
			{
			case -1:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRimsBrandRear;
				break;
			case 0:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRimsBrandAll;
				break;
			case 1:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRimsBrand;
				break;
			}
		}
		else
		{
			CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRimsBrand;
		}
	}
	else if (MenuID >= MenuID::Customize_Vinyls_Min && MenuID <= MenuID::Customize_Vinyls_Last) // Vinyls
	{
		CustomAngle = CarConfigs[CarTypeID].Cameras.VisualVinylsGroup;
	}
	else if (MenuID >= MenuID::Customize_Decals_Slot1 && MenuID <= MenuID::Customize_Decals_Slot8) // Decal slots
	{
		switch (*(int*)CustomizeDecals_CurrentDecalLocation) // 0x501 - 0x506
		{
		case MenuID::Customize_Decals_Windshield:
		default:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield1;                          // DECAL_FRONT_WINDOW_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield6;
				break;
			case MenuID::Customize_Decals_Slot7:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield7;
				break;
			case MenuID::Customize_Decals_Slot8:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield8;
				break;
			}
			break;
		case MenuID::Customize_Decals_RearWindow:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow1;                          // DECAL_REAR_WINDOW_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow6;
				break;
			case MenuID::Customize_Decals_Slot7:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow7;
				break;
			case MenuID::Customize_Decals_Slot8:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow8;
				break;
			}
			break;
		case MenuID::Customize_Decals_LeftDoor:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor1;                          // DECAL_LEFT_DOOR_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor6;
				break;
			}
			break;
		case MenuID::Customize_Decals_RightDoor:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor1;                         // DECAL_RIGHT_DOOR_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor6;
				break;
			}
			break;
		case MenuID::Customize_Decals_LeftQuarter:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter1;                          // DECAL_LEFT_QUARTER_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter6;
				break;
			case MenuID::Customize_Decals_Slot7:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter7;
				break;
			case MenuID::Customize_Decals_Slot8:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter8;
				break;
			}
			break;
		case MenuID::Customize_Decals_RightQuarter:
			switch (MenuID)
			{
			case MenuID::Customize_Decals_Slot1:
			default:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter1;                          // DECAL_RIGHT_QUARTER_TEX0
				break;
			case MenuID::Customize_Decals_Slot2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter2;
				break;
			case MenuID::Customize_Decals_Slot3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter3;
				break;
			case MenuID::Customize_Decals_Slot4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter4;
				break;
			case MenuID::Customize_Decals_Slot5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter5;
				break;
			case MenuID::Customize_Decals_Slot6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter6;
				break;
			case MenuID::Customize_Decals_Slot7:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter7;
				break;
			case MenuID::Customize_Decals_Slot8:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter8;
				break;
			}
			break;
		}
	}
	else
	{
		switch (MenuID)
		{
			default:
				CustomAngle = FindScreenCameraInfo_Game(ScreenInfo);
			break;
			// Parts sub menus
			case MenuID::Customize_Parts_Bodykits:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsBodyKits;
				break;
			case MenuID::Customize_Parts_Spoilers:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsSpoilers;
				break;
			case MenuID::Customize_Parts_Rims:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRims;
				break;
			case MenuID::Customize_Parts_Hoods:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsHoods;
				break;
			case MenuID::Customize_Parts_RoofScoops:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRoofScoops;
				break;
			case MenuID::Customize_Parts_Interior:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsInterior;
				break;
			case MenuID::Customize_Parts_Roof:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsRoof;
				break; 
			case MenuID::Customize_Parts_Brakes:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsBrakes;
				break; 
			case MenuID::Customize_Parts_Headlights:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsHeadlights;
				break;
			case MenuID::Customize_Parts_Taillights:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsTaillights;
				break;
			case MenuID::Customize_Parts_Mirrors:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsMirrors;
				break;
			case MenuID::Customize_Parts_Attachments:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachments;
				break;
			case MenuID::Customize_Parts_Damage:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsDamage;
				break;
			case MenuID::Customize_Parts_Attachment0:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment0;
				break;
			case MenuID::Customize_Parts_Attachment1:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment1;
				break;
			case MenuID::Customize_Parts_Attachment2:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment2;
				break;
			case MenuID::Customize_Parts_Attachment3:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment3;
				break;
			case MenuID::Customize_Parts_Attachment4:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment4;
				break;
			case MenuID::Customize_Parts_Attachment5:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment5;
				break;
			case MenuID::Customize_Parts_Attachment6:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment6;
				break;
			case MenuID::Customize_Parts_Attachment7:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment7;
				break;
			case MenuID::Customize_Parts_Attachment8:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment8;
				break;
			case MenuID::Customize_Parts_Attachment9:
				CustomAngle = CarConfigs[CarTypeID].Cameras.PartsAttachment9;
				break;
			case MenuID::Customize_Visual_Paint:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualPaint;
				break;
			case MenuID::Customize_Visual_Vinyls:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualVinyls;
				break;
			case MenuID::Customize_Visual_RimPaint:
				if (SeparateRims)
				{
					switch (RimsToCustomize)
					{
					case -1:
						CustomAngle = CarConfigs[CarTypeID].Cameras.VisualRimPaintRear;
						break;
					case 0:
						CustomAngle = CarConfigs[CarTypeID].Cameras.VisualRimPaintAll;
						break;
					case 1:
						CustomAngle = CarConfigs[CarTypeID].Cameras.VisualRimPaint;
						break;
					}
				}
				else
				{
					CustomAngle = CarConfigs[CarTypeID].Cameras.VisualRimPaint;
				}
				break;
			case MenuID::Customize_Visual_WindowTint:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualWindowTint;
				break;
			case MenuID::Customize_Visual_Decals:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecals;
				break;
			case MenuID::Customize_Visual_Numbers:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualNumbers;
				break;
			case MenuID::Customize_Visual_CustomGauges:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualCustomGauges;
				break;
			case MenuID::Customize_Visual_Driver:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDriver;
				break;
			case MenuID::Customize_Visual_LicensePlate:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualLicensePlate;
				break;
			case MenuID::Customize_Visual_Tires:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualTires;
				break;
			case MenuID::Customize_Visual_Neon:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualNeon;
				break;
			case MenuID::Customize_Decals_Windshield:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsWindshield;
				break;
			case MenuID::Customize_Decals_RearWindow:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRearWindow;
				break;
			case MenuID::Customize_Decals_LeftDoor:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftDoor;
				break;
			case MenuID::Customize_Decals_RightDoor:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightDoor;
				break;
			case MenuID::Customize_Decals_LeftQuarter:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsLeftQuarter;
				break;
			case MenuID::Customize_Decals_RightQuarter:
				CustomAngle = CarConfigs[CarTypeID].Cameras.VisualDecalsRightQuarter;
				break;
		}
	}

	if (MenuID == MenuID::Customize_Visual_Tires)
	{
		AnimateValue(*(float*)_CarSelectTireSteerAngle, -20.0f, 50.0f * (*(float*)_RealTimeElapsedFrame));
	}
	else
	{
		AnimateValue(*(float*)_CarSelectTireSteerAngle, CarSelectTireSteerAngle_Backup, 50.0f * (*(float*)_RealTimeElapsedFrame));
	}

	if (DamagePartAngle != 0 && DamagePartAngle != 0x82FC1624) CustomAngle = DamagePartAngle;

	if (CustomAngle != 0 && CustomAngle != 0x82FC1624) result = CustomAngle;
	return result;
}

bool CarInfo_IsSkinned_Traffic(int CarTypeID)
{
	if (ShouldRandomizeInTraffic(CarTypeID))
	{
		return 1;
	}

	return CarInfo_IsSkinned_Game(CarTypeID);
}

// ScalingLightFix
// The game turns local_world into its inverse rotation by transposing it (eInvertRotationMatrix), which is only right without scale.
// The tire's scale is its first transform, so each axis row carries its own scale: dividing the rows by their lengths removes it.
// The rows keep their signs, so mirrored left wheels (ecar WheelSpokeCount < 0) stay mirrored. D3DXMatrixDecompose moved the mirror
// into the scale instead, which lit those wheels from the wrong side.
void elCloneLightContext(DWORD* light_context, bMatrix4* local_world, bMatrix4* world_view, bVector4* camera_world_position, eView* view, DWORD* old_context)
{
	bMatrix4 matrix = *local_world;

	for (bVector4* axis : { &matrix.v0, &matrix.v1, &matrix.v2 })
	{
		float length = sqrtf(axis->x * axis->x + axis->y * axis->y + axis->z * axis->z);
		if (length > 0.0f)
		{
			axis->x /= length;
			axis->y /= length;
			axis->z /= length;
		}
	}

	elCloneLightContext_Game(light_context, &matrix, world_view, camera_world_position, view, old_context);
}

void RenderFrontEndCars(eView* view, int reflection)
{
	FrontEndRenderingCar* FECar;
	DWORD* TheFEManager;
	CarRenderInfo* _CarRenderInfo;
	RideInfo* TheRideInfo;
	CarPart* BodyKitCarPart;
	bMatrix4 CarMatrix;
	int MinLOD;
	bVector3 WorldPos;
	float ReflectionOffset;
	bVector3 feposoff = *(bVector3*)_feposoff;
	int mirrored = 0;
	float ExtraPitch = 0;
	bMatrix4 RotationMatrix;

	if (*(bool*)_DrawCars)
	{
		if (!reflection)
		{
			goto LABEL_4;
		}

		TheFEManager = FEManager_Get();
		if (FEManager_GetGarageType(TheFEManager) != 5)
		{
		LABEL_4:

			for (FECar = *(FrontEndRenderingCar**)_FrontEndRenderingCarList;
				FECar != (FrontEndRenderingCar*)_FrontEndRenderingCarList;
				FECar = FECar->GetNext())
			{
				_CarRenderInfo = FECar->RenderInfo;
				if (_CarRenderInfo && FECar->Visible)
				{
					MinLOD = _CarRenderInfo->mMinLodLevel;
					bCopy(&CarMatrix, &FECar->BodyMatrix);
					WorldPos.x = FECar->Position.x;
					WorldPos.y = FECar->Position.y;
					WorldPos.z = FECar->Position.z;

					if (reflection)
					{
						mirrored = 1;
						
						CarMatrix.v2.x = -CarMatrix.v2.x;
						CarMatrix.v2.y = -CarMatrix.v2.y;
						CarMatrix.v2.z = -CarMatrix.v2.z;

						// Get Reflection offset from ecar
						Attrib_Gen_ecar_LayoutStruct* eCarAttributes = _CarRenderInfo->mAttributes.GetLayout();
						ReflectionOffset = CarRenderInfo_GetReflectionOffset(_CarRenderInfo, eCarAttributes->ReflectionOffset);

						WorldPos.x += feposoff.x + CarMatrix.v2.x * ReflectionOffset;
						WorldPos.y += feposoff.y + CarMatrix.v2.y * ReflectionOffset;
						WorldPos.z += feposoff.z + CarMatrix.v2.z * ReflectionOffset;
					}

					// Extra Pitch
					RotationMatrix.v0.x = 1.0f;
					RotationMatrix.v1.y = 1.0f;
					RotationMatrix.v2.z = 1.0f;
					RotationMatrix.v3.w = 1.0f;
					ExtraPitch = FECar->ExtraPitch;
					eRotateY(&RotationMatrix, &RotationMatrix, bDegToShort(ExtraPitch));
					eMulMatrix(&CarMatrix, &RotationMatrix, &CarMatrix);
					CarMatrix.v3.x += CarMatrix.v2.x;
					CarMatrix.v3.y += CarMatrix.v2.y;
					CarMatrix.v3.z += CarMatrix.v2.z;

					CarRenderInfo_Render_Game(_CarRenderInfo, view, &WorldPos, &CarMatrix, FECar->TireMatrices, FECar->BrakeMatrices, FECar->TireMatrices, mirrored, 0, reflection, 1.0f, MinLOD, MinLOD);
				}
			}
		}
	}
}