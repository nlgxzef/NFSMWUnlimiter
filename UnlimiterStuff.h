#include "stdafx.h"
#include "stdio.h"
#include <string>
#include "includes\injector\injector.hpp"
#include "includes\ini.h"

int ForceLightFlaresOn, ManuID, CarArraySize, CarCount, CarPartCount, CarPartPartsTableSize, ReplacementCar, TrafficCarCount, RacerNamesCount, FrameDelay, CarSkinCount;
bool ManuHook, DisappearingWheelsFix, SecondaryLogoFix, ExpandMemoryPools, AddOnCopsDamageFix, HoodTrunkHingeMarkers, ForceStockPartsOnAddOnOpponents, ChallengeSeriesOpponentNameFix, CopDestroyedStringHook, DisableTextureReplacement, MyCarsBackroom, EnableFNGFixes, RandomHook, RideHeightFix, BonusCarsHook, CarSkinFix, LightMaterialCrashFix, DisableNeon, DisableLightFlareColors, DisableKitWheelModifications, ExitWorkaround, Presitter, TestCareerCustomization, LimitAdjusterCompatibility, RandomizeTraffic, ForceSignalsOn, ForceLightsOnInFE, ScalingLightFix, LightTextureSwapInFE, SeparateRims, DisableCameraAutoCenter, StockCarsHook, StockCarsShowDebugName, CopBrightLightsOrderFix, BartenderCompatibility, MempoolulatorCompatibility, ChloeCompatibility, CopSpoilerDamageFix, CareerSpecialFlagsFix, CarRenderInfoRenderRewrite, UnpaintedRimsUseStockMaterials, BrakesUseOwnLightContext, BrakesFollowEnvMapSwitch, NoEdgeOnTireLOD, FullWheelCamber, SpoilerUsesBodyRenderFlags, MirrorLeftTireTreads, DisableExtraPositionMarkers, DisableCalculatePlateMarkersFromMesh, TraceTrafficPaint, RepaintReusedTraffic, AnySizeWheelComposite;
int AnySizeSkinComposite; // -1: refuse vinyls of other sizes than the skin, 0: off (the game's own code), 1: scale them
int NoFullDamageAfterTotaled; // 0: off, 1: racers only, 2: all cars

#include "InGameFunctions.h"
#include "GlobalVariables.h"
#include "CustomizeMain.h"
#include "CustomizeSub.h"
#include "DetailsPane.h"
#include "CustomizeParts.h"
#include "CustomizePerformance.h"
#include "CustomizeRims.h"
#include "CustomizeSpoiler.h"
#include "CustomizePaint.h"
#include "CustomizeDecals.h"
#include "CustomizeHUDColor.h"
#include "CustomizeShoppingCart.h"
#include "FEShoppingCartItem.h"
#include "CarRenderInfo.h"
#include "ExtraPositionMarkers.h"
#include "CollisionGeometry.h"
#include "RideInfo.h"
#include "TrafficPaintTrace.h"
#include "PursuitBoard.h"
#include "GRacerInfo.h"
#include "CarCustomizeManager.h"
#include "CarPart.h"
#include "CarPartDatabase.h"
#include "SimConnection.h"
#include "FEPackage.h"
#include "FEPlayerCarDB.h"
#include "FECarRecord.h"
#include "FECustomizationRecord.h"
#include "UIQRCarSelect.h"
#include "QuickRaceUnlocker.h"
#include "UnlockSystem.h"
#include "eModel.h"
#include "FrontEndRenderingCar.h"
#include "GarageMainScreen.h"
#include "Showcase.h"
#include "TireState.h"
#include "CarRenderConn.h"
#include "VehicleRenderConn.h"
#include "ProfileFiles.h"
#include "Presitter.h"
#include "UnlimiterCarStableFile.h"
#include "UserProfile.h"
#include "MemcardCallbacks.h"
#include "HudResourceManager.h"
#include "Game.h"
#include "Helpers.h"
#include "UnlimiterData.h"
#include "CodeCaves.h"

int Init()
{
	CurrentWorkingDirectory = std::filesystem::current_path();

	auto UnlimiterSettings = CurrentWorkingDirectory / "NFSMWUnlimiterSettings.ini";
	mINI::INIFile NFSMWUnlimiterSettingsINIFile(UnlimiterSettings.string());
	mINI::INIStructure Settings;
	NFSMWUnlimiterSettingsINIFile.read(Settings);

	// Main
	ReplacementCar = mINI_ReadInteger(Settings, "Main", "ReplacementModel", 1);
	//TrafficCarCount = mINI_ReadInteger(Settings, "Main", "TrafficCarCount", 10);
	ManuHook = mINI_ReadInteger(Settings, "Main", "EnableManufacturerHook", 1) != 0;
	MyCarsBackroom = mINI_ReadInteger(Settings, "Main", "MyCarsBackroom", 1) != 0;
	CopDestroyedStringHook = mINI_ReadInteger(Settings, "Main", "EnableCopDestroyedStringHook", 1) != 0;
	RandomHook = mINI_ReadInteger(Settings, "Main", "EnableRandomPartsHook", 1) != 0;
	BonusCarsHook = mINI_ReadInteger(Settings, "Main", "EnableBonusCarsHook", 0) != 0;
	Presitter = mINI_ReadInteger(Settings, "Main", "EnablePresitter", 1) != 0;
	int RandomizeTrafficMode = mINI_ReadInteger(Settings, "Main", "RandomizeTraffic", 0);
	RandomizeTraffic = RandomizeTrafficMode != 0;
	RepaintReusedTraffic = RandomizeTrafficMode >= 2; // Traffic cars placed again get a new paint
	SeparateRims = mINI_ReadInteger(Settings, "Main", "SeparateRims", mINI_ReadInteger(Settings, "Main", "SeperateRims", 1)) != 0; // Backwards compatibility for typo in ini
	AnySizeWheelComposite = mINI_ReadInteger(Settings, "Main", "AnySizeWheelComposite", 1) != 0;
	AnySizeSkinComposite = mINI_ReadInteger(Settings, "Main", "AnySizeSkinComposite", 1);

	// StockCars
	StockCarsHook = mINI_ReadInteger(Settings, "StockCars", "EnableStockCarsHook", mINI_ReadInteger(Settings, "Main", "EnableStockCarsHook", 1)) != 0; // Older ini files have it in [Main]
	StockCarsListOptions[UnlimiterStableCarGroup_StockPlayerUsable] = mINI_ReadInteger(Settings, "StockCars", "ListStockCars", 1);
	StockCarsListOptions[UnlimiterStableCarGroup_DebugPlayerUsable] = mINI_ReadInteger(Settings, "StockCars", "ListDebugCars", 0);
	StockCarsListOptions[UnlimiterStableCarGroup_NonPlayerUsable] = mINI_ReadInteger(Settings, "StockCars", "ListNonPlayerUsableCars", 0);
	StockCarsListOptions[UnlimiterStableCarGroup_WithoutModel] = mINI_ReadInteger(Settings, "StockCars", "ListCarsWithoutModel", 0);
	// Failsafe: with no group to list, use the stock cars of the profile itself (vanilla)
	if (!StockCarsListOptions[UnlimiterStableCarGroup_StockPlayerUsable] && !StockCarsListOptions[UnlimiterStableCarGroup_DebugPlayerUsable]
		&& !StockCarsListOptions[UnlimiterStableCarGroup_NonPlayerUsable] && !StockCarsListOptions[UnlimiterStableCarGroup_WithoutModel]) StockCarsHook = false;
	StockCarsShowDebugName = mINI_ReadInteger(Settings, "StockCars", "ShowDebugName", 0) != 0;

	// Fixes
	DisappearingWheelsFix = mINI_ReadInteger(Settings, "Fixes", "DisappearingWheelsFix", 1) != 0;
	SecondaryLogoFix = mINI_ReadInteger(Settings, "Fixes", "SecondaryLogoFix", 1) != 0;
	AddOnCopsDamageFix = mINI_ReadInteger(Settings, "Fixes", "AddOnCopsDamageFix", 1) != 0;
	HoodTrunkHingeMarkers = mINI_ReadInteger(Settings, "Fixes", "HoodTrunkHingeMarkers", 0) != 0;
	ChallengeSeriesOpponentNameFix = mINI_ReadInteger(Settings, "Fixes", "ChallengeSeriesOpponentNameFix", 1) != 0;
	LightMaterialCrashFix = mINI_ReadInteger(Settings, "Fixes", "LightMaterialCrashFix", 0) != 0;
	RideHeightFix = mINI_ReadInteger(Settings, "Fixes", "RideHeightFix", 1) != 0;
	EnableFNGFixes = mINI_ReadInteger(Settings, "Fixes", "FNGFix", 0) != 0;
	CarSkinFix = mINI_ReadInteger(Settings, "Fixes", "CarSkinFix", 1) != 0;
	ScalingLightFix = mINI_ReadInteger(Settings, "Fixes", "ScalingLightFix", 0) != 0;
	CopBrightLightsOrderFix = mINI_ReadInteger(Settings, "Fixes", "CopBrightLightsOrderFix", 1) != 0;
	CopSpoilerDamageFix = mINI_ReadInteger(Settings, "Fixes", "CopSpoilerDamageFix", 1) != 0;
	CareerSpecialFlagsFix = mINI_ReadInteger(Settings, "Fixes", "CareerSpecialFlagsFix", 1) != 0;
	NoFullDamageAfterTotaled = mINI_ReadInteger(Settings, "Fixes", "NoFullDamageAfterTotaled", 2);

	// Misc
	ExpandMemoryPools = mINI_ReadInteger(Settings, "Misc", "ExpandMemoryPools", 1) != 0;
	FrameDelay = mINI_ReadInteger(Settings, "Misc", "FrameDelay", -1);
	ForceStockPartsOnAddOnOpponents = mINI_ReadInteger(Settings, "Misc", "ForceStockPartsOnAddOnOpponents", 0) != 0;
	ForceLightsOnInFE = mINI_ReadInteger(Settings, "Misc", "ForceLightsOnInFE", 0) != 0;
	LightTextureSwapInFE = mINI_ReadInteger(Settings, "Misc", "LightTextureSwapInFE", 1) != 0;
	CarSkinCount = mINI_ReadInteger(Settings, "Misc", "CarSkinCount", 20);
	DisableCameraAutoCenter = mINI_ReadInteger(Settings, "Misc", "DisableCameraAutoCenter", 0) != 0;
	FilterDecalsByInitials = min(max(mINI_ReadInteger(Settings, "Misc", "FilterDecalsByInitials", 1), 0), 2);
	FilterPlatesByInitials = min(max(mINI_ReadInteger(Settings, "Misc", "FilterPlatesByInitials", 1), 0), 2);
	FilterPartsByMaterial = mINI_ReadInteger(Settings, "Misc", "FilterPartsByMaterial", 1) != 0;
	CarRenderInfoRenderRewrite = mINI_ReadInteger(Settings, "Misc", "CarRenderInfoRenderRewrite", 0) != 0;

	// CarRenderInfoRenderRewrite
	UnpaintedRimsUseStockMaterials = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "UnpaintedRimsUseStockMaterials", 1) != 0;
	BrakesUseOwnLightContext = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "BrakesUseOwnLightContext", 1) != 0;
	BrakesFollowEnvMapSwitch = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "BrakesFollowEnvMapSwitch", 1) != 0;
	NoEdgeOnTireLOD = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "NoEdgeOnTireLOD", 1) != 0;
	FullWheelCamber = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "FullWheelCamber", 1) != 0;
	SpoilerUsesBodyRenderFlags = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "SpoilerUsesBodyRenderFlags", 1) != 0;
	MirrorLeftTireTreads = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "MirrorLeftTireTreads", 1) != 0;

	// Neon
	NeonLineWidthUnderglow = mINI_ReadFloat(Settings, "Neon", "LineWidthUnderglow", 0.0175f);
	NeonLineWidthEngine = mINI_ReadFloat(Settings, "Neon", "LineWidthEngine", 0.0175f);
	NeonLineWidthCabin = mINI_ReadFloat(Settings, "Neon", "LineWidthCabin", 0.0175f);
	NeonLineWidthTrunk = mINI_ReadFloat(Settings, "Neon", "LineWidthTrunk", 0.0175f);
	NeonHaloWidthEngine = mINI_ReadFloat(Settings, "Neon", "HaloWidthEngine", 10.0f);
	NeonHaloAlphaEngine = mINI_ReadFloat(Settings, "Neon", "HaloAlphaEngine", 0.3f);
	NeonHaloWidthTrunk = mINI_ReadFloat(Settings, "Neon", "HaloWidthTrunk", 3.5f);
	NeonHaloAlphaTrunk = mINI_ReadFloat(Settings, "Neon", "HaloAlphaTrunk", 0.35f);

	// Debug
	DisableTextureReplacement = mINI_ReadInteger(Settings, "Debug", "DisableTextureReplacement", 0) != 0;
	DisableNeon = mINI_ReadInteger(Settings, "Debug", "DisableNeon", 0) != 0;
	DisableLightFlareColors = mINI_ReadInteger(Settings, "Debug", "DisableLightFlareColors", 0) != 0;
	DisableExtraPositionMarkers = mINI_ReadInteger(Settings, "Debug", "DisableExtraPositionMarkers", 0) != 0;
	DisableCalculatePlateMarkersFromMesh = mINI_ReadInteger(Settings, "Debug", "DisableCalculatePlateMarkersFromMesh", 0) != 0;
	TraceTrafficPaint = mINI_ReadInteger(Settings, "Debug", "TraceTrafficPaint", 0) != 0;
	DisableKitWheelModifications = mINI_ReadInteger(Settings, "Debug", "DisableKitWheelModifications", 0) != 0;
	ExitWorkaround = mINI_ReadInteger(Settings, "Debug", "ExitWorkaround", 1) != 0;
	TestCareerCustomization = mINI_ReadInteger(Settings, "Debug", "TestCareerCustomization", 0) != 0;
	ForceSignalsOn = mINI_ReadInteger(Settings, "Debug", "ForceSignalsOn", 0) != 0;
	ForceLightFlaresOn = mINI_ReadInteger(Settings, "Debug", "ForceLightFlaresOn", 0);

	// Check compatibility
	BETACompatibility = GetModuleHandleA("NFSMWBeta.asi") ? 1 : 0;
	HPCCompatibility = GetModuleHandleA("NFSMWHPC.asi") ? 1 : 0;
	MempoolulatorCompatibility = GetModuleHandleA("Mempoolulator.asi") ? 1 : 0;
	LimitAdjusterCompatibility = (GetModuleHandleA("NFSMWLimitAdjuster.asi") || GetModuleHandleA("NFSMWOpenLimitAdjuster_gcp.asi")) ? 1 : 0;
	BartenderCompatibility = GetModuleHandleA("NFSMWBartender.asi") ? 1 : 0;
	ChloeCompatibility = (GetModuleHandleA("NFSMWChloeCollection_gcp.asi") || GetModuleHandleA("NFSMWMultiLayerVinyls_gcp.asi")) ? 1 : 0;

	// Count Cars Automatically
	//injector::MakeJMP(0x756AA7, LoaderCarInfo_DoUnlimiterStuffCodeCave1, true); // LoaderCarInfo
	//injector::MakeJMP(0x756BC7, LoaderCarInfo_DoUnlimiterStuffCodeCave2, true); // LoaderCarInfo
	hb_LoaderCarInfo.fun = *(LoaderCarInfo_t*)0x8F7E08;
	injector::WriteMemory(0x8F7E08, &LoaderCarInfo_Hook, true); // LoaderTable

	injector::MakeJMP(0x7398D0, CarPartDatabase_GetCarType, true); // 9 references

	// Car Type Unlimiter
	injector::MakeJMP(0x6690BB, PVehicle_Resource_ctor_CarCountCodeCave, true);
	injector::MakeJMP(0x7398A6, sub_7398A0_CarCountCodeCave, true);
	injector::MakeJMP(0x73995B, GetCarTypeInfoFromHash_CarCountCodeCave, true);
	injector::MakeJMP(0x7515FB, sub_7515D0_CarCountCodeCave, true);
	injector::MakeJMP(0x759913, RideInfo_FillWithPreset_CarCountCodeCave, true);
	injector::MakeJMP(0x75E6F4, CarRenderConn_Construct_CarCountCodeCave, true);
	injector::MakeJMP(0x75E7B4, HeliRenderConn_Construct_CarCountCodeCave, true);
	injector::MakeJMP(0x7B3877, DebugCarCustomizeScreen_BuildOptionsLists_CarCountCodeCave, true);

	// Fix crash if the model doesn't exist (Model will be invisible)
	injector::MakeJMP(0x75C712, CarLoader_Load_ReplacementCarCodeCave, true);

	// Manufacturer logo hook
	if (ManuHook)
	{
		injector::MakeCALL(0x591337, FECarRecord_GetManufacturerName, true); // FECarRecord::GetManuLogoHash
		injector::MakeCALL(0x59125E, FECarRecord_GetManufacturerName, true); // FECarRecord::GetLogoHash
		injector::MakeCALL(0x59117F, FECarRecord_GetManufacturerName, true); // FECarRecord::GetNameHash
	}
	
	// Extra Customization Stuff
	{
		// Hook customize main
		injector::MakeCALL(0x7BFCEC, CustomizeMain_BuildOptionsList, true); // CustomizeMain::SwitchRooms
		injector::MakeCALL(0x7C0055, CustomizeMain_BuildOptionsList, true); // CustomizeMain::Setup
		injector::WriteMemory(0x8B808C, &CustomizeMain_NotificationMessage, true); // CustomizeMain::vtable
		injector::WriteMemory(0x8B8094, &CustomizeMain_RefreshHeader, true); // CustomizeMain::vtable

		//injector::MakeNOP(0x7B123D, 2, true); // CustomizeMain::RefreshHeader - Backroom HUD Widget (BMWM3GTRE46)
		//injector::MakeNOP(0x7BFF49, 6, true); // CustomizeMain::NotificationMessage - Switch to Backroom Menu (BMWM3GTRE46)
		//injector::MakeNOP(0x7B92DC, 6, true); // CustomizePerformance::Setup - Backroom Performance Parts (BMWM3GTRE46)
		//injector::MakeNOP(0x7BC28C, 2, true); // CustomizeSub::SetupVisual - Rim Paint (BMWM3GTRE46)

		injector::WriteMemory(0x8B8058, &CustomizeSub_NotificationMessage, true); // CustomizeSub::vtable
		injector::WriteMemory(0x8B8064, &CustomizeSub_Setup, true);
		injector::MakeCALL(0x7C29D7, CustomizeSub_Setup, true); // Add new options
		injector::MakeJMP(0x7A5F40, FEShoppingCartItem_GetCarPartCatHash, true); // Add the new names for shopping cart, 18 calls

		// Camera Hook
		injector::MakeCALL(0x7B9FDC, FindScreenInfo, true); // GarageMainScreen::HandleTick
		injector::MakeCALL(0x7B9FE4, FindScreenCameraInfo, true); // GarageMainScreen::HandleTick
		injector::MakeJMP(0x7A2380, GarageMainScreen_HandleJoyEvents_CamUserRotateCodeCave, true); // Disable cam rotation via keyboard, GarageMainScreen::HandleJoyEvents
		injector::WriteMemory<BYTE>(0x7BA070, 0x4B, true); // Check angle's (ebx+5a) cam_user_rotate instead of screen's (eax+5a), GarageMainScreen::HandleTick

		// Showcase mode check
		injector::MakeCALL(0x570D56, Showcase_ctor_Hook, true); // CreateShowcase
		injector::MakeCALL(0x7AEA93, Showcase_dtor_Hook, true); // Showcase::~Showcase

		// Texture caves
		if (!DisableTextureReplacement)
		{
			//injector::MakeJMP(0x737E26, CarRenderInfo_UpdateCarReplacementTextures_TextureReplacementCodeCave, true); // Add texture replacements to the table
			//injector::MakeJMP(0x75230D, GetUsedCarTextureInfo_InteriorTextureCodeCave, true); // Allow custom texture names for interior in UsedCarTexture table
			injector::MakeCALL(0x74E49B, CarRenderInfo_UpdateLightStateTextures, true); // CarRenderInfo::Render
			injector::MakeCALL(0x75FC48, CarRenderInfo_UpdateCarReplacementTextures, true); // CarRenderInfo::ctor
			injector::MakeJMP(0x751860, GetUsedCarTextureInfo, true); // 5 references

			injector::MakeJMP(0x74DA9F, 0x74DADD, true); // Free up texture replacement slots #47-72 instead of assigning unused leftover decal stuff, CarRenderInfo::UpdateDecalTextures
			// Resize TexturesToLoadPerm and Temp
			injector::WriteMemory<int>(0x739F0C, MaxPermTex * 4, true); // PrintUsedCarTextureInfo (0 references)
			injector::WriteMemory<int>(0x752917, 12 + MaxPermTex * 4, true); // LoadedSkin::GetTextureHashes (esp+0x168)
			injector::WriteMemory<int>(0x75BD7F, 1576 + MaxPermTex * 4, true); // CarLoader::AllocateRideInfo (esp+0x784)
		}
		
		// Fix headlight and taillight texture changing
		injector::WriteMemory<int>(0x751B8B, 0xC4, true); // RideInfo + 0xC4 = LEFT_HEADLIGHT
		injector::WriteMemory<int>(0x751B91, 0xBC, true); // RideInfo + 0xBC = LEFT_BRAKELIGHT

		// Implement new part changing
		injector::MakeJMP(0x756E90, RideInfo_SetPart, true); // RideInfo::SetPart
		injector::MakeJMP(0x7594A0, RideInfo_SetStockParts, true); // (9 references)

		// Customization setup for new ids
		injector::WriteMemory(0x8B7EA8, &CustomizeParts_NotificationMessage, true); // CustomizeParts::vtable
		injector::WriteMemory(0x8B7EB0, &CustomizeParts_RefreshHeader, true); // CustomizeParts::vtable
		injector::WriteMemory(0x8B7EB4, &CustomizeParts_Setup, true); // CustomizeParts::vtable
		injector::MakeCALL(0x7C01D3, CustomizeParts_dtor_Hook, true); // CustomizeParts::~CustomizeParts(bool)
		injector::MakeCALL(0x7C01B0, CustomizeParts_Setup, true); // CustomizeParts::CustomizeParts

		// Spoiler
		injector::WriteMemory(0x8B7FCC, &CustomizeSpoiler_Setup, true); // CustomizeSpoiler::vtable
		injector::WriteMemory(0x8B7FC0, &CustomizeSpoiler_NotificationMessage, true); // CustomizeSpoiler::vtable, no group switching without a spoiler marker
		injector::WriteMemory(0x8B7FC8, &CustomizeSpoiler_RefreshHeader, true); // CustomizeSpoiler::vtable, empty groups: 0/0 and no part details
		injector::MakeCALL(0x7C0248, CustomizeSpoiler_Setup, true); // CustomizeSpoiler::CustomizeSpoiler
		injector::MakeJMP(0x7B76C0, CustomizeSpoiler_BuildPartOptionListFromFilter, true); // 4 references

		// Performance
		injector::MakeCALL(0x7B3277, CustomizePerformance_GetPerfPkgDesc, true); // CustomizePerformance::RefreshHeader
		injector::WriteMemory(0x8B7F30, &CustomizePerformance_RefreshHeader, true); // CustomizePerformance::vtable
		injector::WriteMemory(0x8B7F34, &CustomizePerformance_Setup, true); // CustomizePerformance::vtable
		injector::MakeCALL(0x7BE470, CustomizePerformance_Setup, true); // CustomizePerformance::CustomizePerformance

		// CarCustomizeManager
		injector::MakeJMP(0x7A50E0, CarCustomizeManager_IsCategoryNew, true); // 10 references
		injector::MakeJMP(0x7A4FF0, CarCustomizeManager_IsPartNew, true); // 3 references
		injector::MakeJMP(0x7A4E50, CarCustomizeManager_IsPartLocked, true); // 11 references
		injector::MakeJMP(0x7B60E0, CarCustomizeManager_IsRimCategoryLocked, true); // 2 references
		injector::MakeJMP(0x7B6250, CarCustomizeManager_IsVinylCategoryLocked, true); // 2 references
		injector::MakeJMP(0x7BAD10, CarCustomizeManager_IsCategoryLocked, true); // 8 references
		injector::MakeJMP(0x7AF4F0, CarCustomizeManager_GetCarPartList, true); // 10 references

		// Remove locked & new status from new categories
		// injector::MakeNOP(0x7A50F9, 6, true); // CarCustomizeManager::IsCategoryNew, Parts category
		// injector::MakeJMP(0x7A50F9, CarCustomizeManager_IsCategoryNew_PartsCodeCave, true); // CarCustomizeManager::IsCategoryNew, Parts category
		// injector::MakeNOP(0x7A51D9, 6, true); // CarCustomizeManager::IsCategoryNew, Visual category
		// injector::MakeJMP(0x7A51D9, CarCustomizeManager_IsCategoryNew_VisualCodeCave, true); // CarCustomizeManager::IsCategoryNew, Visual category
		// injector::MakeNOP(0x7BAD34, 6, true); // CarCustomizeManager::IsCategoryLocked, Parts category
		// injector::MakeJMP(0x7BAD34, CarCustomizeManager_IsCategoryLocked_PartsCodeCave, true); // CarCustomizeManager::IsCategoryLocked, Parts category
		// injector::MakeNOP(0x7BAEE0, 6, true); // CarCustomizeManager::IsCategoryLocked, Visual category
		// injector::MakeJMP(0x7BAEE0, CarCustomizeManager_IsCategoryLocked_VisualCodeCave, true); // CarCustomizeManager::IsCategoryLocked, Visual category

		// Paint
		injector::WriteMemory(0x8B806C, &CustomizePaint_NotificationMessage, true); // CustomizePaint::vtable
		injector::WriteMemory(0x8B8074, &CustomizePaint_RefreshHeader, true); // CustomizePaint::vtable
		injector::MakeCALL(0x7C2ADF, CustomizePaint_Setup, true); // CustomizePaint::CustomizePaint
		injector::WriteMemory(0x8B8078, &CustomizePaint_Setup, true); // CustomizePaint::vtable
		injector::MakeJMP(0x7B8040, CustomizePaint_BuildSwatchList, true); // 6 references
		//injector::MakeCALL(0x7C0612, CustomizePaint_ScrollFilters, true); // CustomizePaint::NotificationMessage
		//injector::MakeCALL(0x7C0926, CustomizePaint_ScrollFilters, true); // CustomizePaint::NotificationMessage
		injector::MakeCALL(0x7C0AF9, CustomizePaint_SetupVinylColor, true); // CustomizePaint::Setup
		injector::WriteMemory(0x7AEB22, &Showcase_FromColor, true); // CarCustomizeManager::RelinquishControl
		injector::WriteMemory(0x7C3784, &Showcase_FromColor, true); // CarCustomizeManager::TakeControl
		injector::MakeCALL(0x7600EB, CarPart_GetLightMaterialNameHash, true); // CarRenderInfo::CarRenderInfo (Body Paint default light material)
		injector::MakeCALL(0x760157, CarPart_GetLightMaterialNameHash, true); // CarRenderInfo::CarRenderInfo (Rim Paint default light material)
		injector::MakeCALL(0x56F3CE, CarPartDatabase_NewGetCarPart_Hook, true); // FECustomizationRecord::BecomePreset (fix UnifyPaints)
		injector::MakeCALL(0x759958, CarPartDatabase_NewGetCarPart_Hook, true); // RideInfo::FillWithPreset (fix UnifyPaints)

		// Decals
		injector::MakeJMP(0x7A7030, CustomizeDecals_GetSlotIDFromCategory, true); // 3 references
		injector::WriteMemory<int>(0x7BCF14, 0x608, true); // CustomizationScreen::CustomizationScreen
		injector::WriteMemory(0x8B7F04, &CustomizeDecals_RefreshHeader, true); // CustomizeDecals::vtable, INITIAL text
		injector::MakeJMP(0x7B83A0, CustomizeDecals_BuildDecalList, true); // CustomizeDecals::BuildDecalList, colour and initial filters (Setup, NotificationMessage)
		injector::WriteMemory(0x8B7EFC, &CustomizeDecals_NotificationMessage, true); // CustomizeDecals::vtable, L1/R1 initials, PAD_BUTTON4 black/white

		// HUD Color
		injector::WriteMemory(0x8B7ED0, &CustomizeHUDColor_RefreshHeader, true); // CustomizeHUDColor::vtable
		injector::MakeCALL(0x7BD874, CustomizeHUDColor_ScrollColors, true); // CustomizeHUDColor::NotificationMessage
		injector::MakeCALL(0x7BD8B9, CustomizeHUDColor_ScrollColors, true); // CustomizeHUDColor::NotificationMessage
		injector::MakeCALL(0x7BD8F7, CustomizeHUDColor_BuildColorOptions_Hook, true); // CustomizeHUDColor::NotificationMessage
		injector::MakeCALL(0x7BDABA, CustomizeHUDColor_BuildColorOptions_Hook, true); // CustomizeHUDColor::NotificationMessage

		// Shopping Cart Text
		injector::MakeCALL(0x7BB17B, FEShoppingCartItem_DrawPartName, true); // FEShoppingCartItem::Draw

		// LOD Forcing option
		injector::MakeJMP(0x751540, CarPart_GetModelNameHash, true); // 6 references

		// Rims (Counts are initialized in UnlimiterData.h)
		injector::MakeNOP(0x7A539F, 6, true); // CarCustomizeManager::IsCategoryNew, Rims category
		injector::MakeJMP(0x7A539F, CarCustomizeManager_IsCategoryNew_RimsCodeCave, true); // CarCustomizeManager::IsCategoryNew, Rims category
		injector::WriteMemory(0x8B7FE0, &CustomizeRims_NotificationMessage, true); // CustomizeRims::vtable
		injector::WriteMemory(0x8B7FE8, &CustomizeRims_RefreshHeader, true); // CustomizeRims::vtable
		injector::WriteMemory(0x8B7FEC, &CustomizeRims_Setup, true); // CustomizeRims::vtable
		injector::MakeCALL(0x7C039E, CustomizeRims_Setup, true); // CustomizeRims::CustomizeRims
		injector::MakeCALL(0x7BDB3A, CustomizeRims_BuildRimsList, true); // CustomizeRims::ScrollRimSizes
		injector::MakeCALL(0x7BDB4F, CustomizeRims_BuildRimsList, true); // CustomizeRims::ScrollRimSizes
		
		// Vinyls (Counts are initialized in UnlimiterData.h)

		// Composite rims and skins from textures of any size
		// AnySizeSkinComposite scales (1) or refuses (-1) vinyls of other sizes than the skin
		if (AnySizeSkinComposite)
		{
			injector::MakeCALL(0x749947, CompositeSkin8_AnySize, true); // CompositeSkin
			injector::MakeCALL(0x74999C, CompositeSkin32_AnySize, true); // CompositeSkin
			injector::MakeCALL(0x749961, DumpPreComp_AnySize, true); // CompositeSkin
			injector::MakeCALL(0x74997F, DumpPreComp_AnySize, true); // CompositeSkin
		}

		// 4th vinyl remap colour, driven by purple
		injector::MakeCALL(0x7497C3, CompositeSkin_GetRemapPalette, true); // CompositeSkin(RideInfo*), REMAP
		injector::MakeCALL(0x73AFFB, GetBlendColour_RemapColours, true); // RemapColour
		injector::MakeCALL(0x73B225, GetBlendColour_RemapColours, true); // CompositeSkin32
		injector::MakeCALL(0x748E73, GetBlendColour_RemapColours, true); // CompositeSkin(SkinCompositeParams*), vinyl texels
		injector::MakeCALL(0x74905F, GetBlendColour_RemapColours, true); // CompositeSkin(SkinCompositeParams*), vinyl palette

		// Fix rear rims
		injector::MakeCALL(0x7498D0, CompositeRim, true); // CompositeSkin
		hb_GetTempCarSkinTextures.fun = injector::MakeCALL(0x751A85, GetTempCarSkinTextures, true).get(); // GetUsedCarTextureInfo
		injector::WriteMemory<DWORD>(0x7529CD, 0x154, true); // LoadedWheel::LoadedWheel, Seperate rear rims and fix them in game
		injector::MakeJMP(0x74F3BE, CarRenderInfo_Render_PaintRimsCodeCave, true); // CarRenderInfo::Render, paints both rims and puts stock materials back on unpainted ones
		injector::MakeCALL(0x7B1691, CarCustomizeManager_CanTradeIn, true); // CustomizationScreen::RefreshHeader, no trade-in for rear rim paint
		injector::MakeCALL(0x7B588B, CarCustomizeManager_CanTradeIn, true); // CarCustomizeManager::AddToCart
		injector::MakeCALL(0x7B58DF, CarCustomizeManager_CanTradeIn, true); // CarCustomizeManager::AddToCart
		injector::MakeCALL(0x74F9F8, CarRenderInfo_RenderPart_RearRim, true); // CarRenderInfo::Render, rear right rim with rear rim paint
		injector::MakeCALL(0x74FA49, CarRenderInfo_RenderPart_RearRim, true); // CarRenderInfo::Render, rear right rim (extra rear tire offset)
		injector::MakeCALL(0x74FC53, CarRenderInfo_RenderPart_RearRim, true); // CarRenderInfo::Render, rear left rim
		injector::MakeCALL(0x74FCA2, CarRenderInfo_RenderPart_RearRim, true); // CarRenderInfo::Render, rear left rim (extra rear tire offset)

		// Custom part costs
		injector::MakeJMP(0x7AEF70, CarCustomizeManager_GetPartPrice, true); // 4 references
		injector::MakeCALL(0x7B16BE, UnlockSystem_GetCarPartCost, true); // CustomizationScreen::RefreshHeader

		// Custom unlock conditions
		injector::MakeCALL(0x7A4F96, UnlockSystem_IsCarPartUnlocked, true); // CarCustomizeManager::IsPartLocked
		injector::MakeCALL(0x7AF673, UnlockSystem_IsCarPartUnlocked, true); // CarCustomizeManager::GetCarPartList

		// Text
		injector::MakeJMP(0x7B8556, CustomizeDecals_BuildDecalList_GetUnlockHashCodeCave, true); // CustomizeDecals::BuildDecalList
		// Parts, Spoilers, Rims, Paints and Decals are done in their respective build functions
		// Performance parts cannot have CarPart attributes

		// Custom FECooling (heat level multipliers)
		injector::MakeJMP(0x7AF330, CarCustomizeManager_UpdateHeatOnVehicle, true); // 4 references

		// Damage lights
		injector::MakeCALL(0x74293C, CarRenderInfo_SetPlayerDamage_Hook, true); // CarRenderInfo::SetDamageInfo

		injector::MakeJMP(0x69C300, DamageVehicle_OnImpactCodeCave, true); // DamageVehicle::OnImpact: light damage, last hit zone

		// Totaled cars are only damaged where they were hit
		if (NoFullDamageAfterTotaled)
		{
			injector::MakeJMP(0x69C57E, DamageVehicle_DestroyCodeCave, true); // DamageVehicle::Destroy
			injector::WriteMemory<unsigned char>(0x68CCEF, 0xEB, true); // DamageRacer::IsLightDamaged: not every light when totaled
		}

		// Damage zone textures
		injector::MakeCALL(0x7564E5, CarRenderInfo_SetDamageInfo_Hook, true); // CarRenderConn::Update

		// Fix Service Crash
		injector::MakeJMP(0x6E9E40, Sim_Connection_Service_NullCheckCodeCave, true); //Sim::Connection::Service

		// Neon
		if (!DisableNeon)
		{
			injector::MakeJMP(0x75FC83, CarRenderInfo_ctor_CarShadowCodeCave, true); // CarRenderInfo::CarRenderInfo
			hb_CarRenderInfo_DrawAmbientShadow.fun = injector::MakeCALL(0x74E839, CarRenderInfo_DrawAmbientShadow_Hook, true).get(); // CarRenderInfo::Render
			injector::MakeJMP(0x744491, CarRenderInfo_DrawAmbientShadow_ShadowColorCodeCave, true);

			// CarRenderInfo::DrawAmbientShadow: vanilla values, changed only for the neon pass
			injector::WriteMemory<float*>(0x744021, &FrontShadowSize, true);
			injector::WriteMemory<float*>(0x744013, &RearShadowSize, true);
			injector::WriteMemory<float*>(0x744003, &LeftShadowSize, true); // left
			injector::WriteMemory<float*>(0x743FF2, &RightShadowSize, true); // right
			injector::WriteMemory<float*>(0x74406A, &ShadowSunMultiplier, true);
			injector::WriteMemory<float*>(0x74435D, &ShadowGroundLift, true);
			injector::WriteMemory<float*>(0x7443C7, &ShadowGroundLift, true);
		}

		// CarRenderInfoExtra
		injector::MakeCALL(0x744828, VehicleRenderConn_RefreshRenderInfo_Hook, true); // RefreshAllFrontEndCarRenderInfos
		injector::MakeJMP(0x744DC3, VehicleRenderConn_RefreshRenderInfo_Hook, true);
		injector::MakeCALL(0x745175, VehicleRenderConn_RefreshRenderInfo_Hook, true); // RefreshAllRenderInfo
		injector::MakeCALL(0x6649ED, LoadGlobalChunks_LoadPlatesPack, true); // LoadGlobalChunks: also load CARS\PLATES\GEOMETRY.BIN for the plate model (after SpeedReflect's packs)
		injector::MakeJMP(0x6E4147, eSolidPlatInterface_LoaderPlatChunks_PlateVertexColorsCodeCave, true); // eSolidPlatInterface::LoaderPlatChunks: white plate vertex colours
		// After every CarRenderInfo::UpdateCarParts: neon lines between the car's neon markers, the license plate's texture table
		hb_CarRenderInfo_UpdateCarParts.fun = injector::MakeCALL(0x75FC79, CarRenderInfo_UpdateCarParts_Hook, true).get(); // CarRenderInfo::CarRenderInfo
		injector::MakeCALL(0x756511, CarRenderInfo_UpdateFlashing_Hook, true); // CarRenderConn::Update, license plate driver names and the flashers of cars blinking after a reset
		// Each car's racer slot into its CarRenderInfoExtra (license plate driver names), and the signals of cars that are totaled or have a blown engine on (flashers)
		injector::WriteMemory(0x8AD868, &DrawCar_OnService_Hook, true); // DrawCar::vtable
		injector::WriteMemory(0x8AD958, &DrawCar_OnService_Hook, true); // DrawTraffic::vtable
		injector::MakeCALL(0x6B736C, DrawCar_OnService_Hook, true); // sub_6B7360 (from DrawRaceCar::OnService)
		injector::MakeJMP(0x75875F, CarRenderInfo_UpdateCarParts_Hook, true); // VehiclePartDamageBehaviour::ApplyDamage
		injector::MakeCALL(0x75A810, CarRenderInfo_UpdateCarParts_Hook, true); // VehiclePartDamageBehaviour::DamageVehicle
		injector::MakeJMP(0x75A893, CarRenderInfo_UpdateCarParts_Hook, true); // VehiclePartDamageBehaviour::UnitTest
		injector::MakeJMP(0x75C3F1, CarRenderInfo_UpdateCarParts_Hook, true); // VehiclePartDamageBehaviour::Reset
		injector::MakeJMP(0x7559BB, CarRenderInfo_UpdateCarParts_CarbonPartsCodeCave, true); // CarRenderInfo::UpdateCarParts, carbon fibre texture table for any IsCarbonFibreSlot part, not only the hood

		hb_CarRenderInfo_ctor.fun = injector::MakeCALL(0x760682, CarRenderInfo_ctor_Hook, true).get(); // sub_7605B0
		injector::MakeCALL(0x760A23, CarRenderInfo_ctor_Hook, true); // FrontEndRenderingCar::ReInit
		hb_CarRenderInfo_dtor.fun = injector::MakeCALL(0x759123, CarRenderInfo_dtor_Hook, true).get();
		injector::MakeCALL(0x759155, CarRenderInfo_dtor_Hook, true); // FrontEndRenderingCar::~FrontEndRenderingCar
		injector::MakeCALL(0x75C536, CarRenderInfo_dtor_Hook, true); // VehicleRenderConn::Unload
		injector::MakeCALL(0x7609D7, CarRenderInfo_dtor_Hook, true); // FrontEndRenderingCar::ReInit

		// Light flares (light flare colors) and neon lines on cars, in game and in the frontend
		if (!DisableLightFlareColors || !DisableNeon)
		{
			injector::MakeCALL(0x744EEA, CarRenderInfo_RenderFlaresAndNeonLines, true); // VehicleRenderConn::RenderFlares

			injector::MakeCALL(0x6DAF96, RenderFEFlares, true); // sub_6DAE20
			injector::MakeCALL(0x6DE616, RenderFEFlares, true); // sub_6DE300
			hb_RenderFEFlares.fun = injector::MakeCALL(0x6DF34F, RenderFEFlares, true).get(); // sub_6DE300
		}

		// Light Flare Colors
		if (!DisableLightFlareColors)
		{
			injector::MakeCALL(0x75FD31, CarRenderInfo_CreateCarLightFlares, true); // CarRenderInfo::CarRenderInfo
			injector::MakeCALL(0x7450E8, CarRenderInfo_RenderFlaresOnCar, true); // VehicleRenderConn::RenderFlares (NOS trail)


			hb_eRenderLightFlare.fun = injector::MakeJMP(0x743235, CarRenderInfo_RenderFlaresOnCar_RenderLightFlareCodeCave, true).get(); // CarRenderInfo::RenderFlaresOnCar

			injector::MakeCALL(0x7429EB, CarRenderInfo_RenderTextureHeadlights_Hook, true); // CarRenderInfo::Render

			// CarRenderInfo::RenderTextureHeadlights
			injector::MakeRangedNOP(0x738241, 0x73826D, true);
			injector::MakeJMP(0x738241, CarRenderInfo_RenderTextureHeadlights_HeadlightsColorCodeCave, true);

			// UpdateLightFlareParameters - Fix bright cop light flares getting swapped
			if (CopBrightLightsOrderFix)
			{
				injector::WriteMemory<DWORD>(0x5026B5, 0x299E454, true); // coplightbrightblue -> coplightbrightred
				injector::WriteMemory<DWORD>(0x5026BD, 0x93007A08, true); // coplightbrightred -> coplightbrightblue
			}
		}

		if (!DisableKitWheelModifications)
		{
			// Apply attributes by hooking CarRenderInfo functions
			injector::MakeCALL(0x760187, CarRenderInfo_UpdateWheelYRenderOffset, true); // CarRenderInfo::CarRenderInfo
			injector::MakeJMP(0x76018C, 0x76020A, true); // Disable vanilla brake markers code as it's now handled in UpdateWheelYRenderOffset

			// Fix tire skid offset and width
			injector::WriteMemory(0x8B5268, &CarRenderConn_OnLoaded, true); // CarRenderConn::vtable (Fix offsets)
			injector::MakeJMP(0x746F33, CarRenderConn_UpdateTires_DoSkidsCodeCave, true); // CarRenderConn::UpdateTires (Fix skid width)

			// Camber
			injector::MakeJMP(0x74EFCF, CarRenderInfo_Render_CamberFrontCodeCave, true); // CarRenderInfo::Render
			injector::MakeJMP(0x74EFE8, CarRenderInfo_Render_CamberRearCodeCave, true); // CarRenderInfo::Render
			injector::MakeNOP(0x74EFC3, 2, true); // CarRenderInfo::Render, Allow camber for LODs

			// FECompressions
			injector::MakeCALL(0x7A9748, FrontEndRenderingCar_LookupWheelPosition, true);

			// Radius
			injector::MakeCALL(0x7A9769, FrontEndRenderingCar_LookupWheelRadius, true);

			// Ride Height
			injector::MakeJMP(0x007471AD, CarRenderConn_UpdateRenderMatrix_RideHeightCodeCave, true); // CarRenderConn::UpdateRenderMatrix

			// Extra Pitch
			injector::MakeJMP(0x74717A, CarRenderConn_UpdateRenderMatrix_ExtraPitchCodeCave, true); // CarRenderConn::UpdateRenderMatrix
			
			// Extra Rear Tire Offset
			injector::MakeJMP(0x74F2FF, CarRenderInfo_Render_ExtraRearTireOffsetCodeCave, true); // CarRenderInfo::Render

			// Reflection Offset & Extra Pitch pt.2
			injector::MakeCALL(0x6DEF16, RenderFrontEndCars, true);
			injector::MakeCALL(0x6DEF96, RenderFrontEndCars, true);

			// Fix lighting
			if (ScalingLightFix)
			{
				injector::MakeCALL(0x74F62E, elCloneLightContext, true); // CarRenderInfo::Render
				injector::MakeCALL(0x74F7D6, elCloneLightContext, true); // CarRenderInfo::Render
				injector::MakeCALL(0x74F968, elCloneLightContext, true); // CarRenderInfo::Render
				injector::MakeCALL(0x74FBC4, elCloneLightContext, true); // CarRenderInfo::Render
			}

			// Scale brakes with rims
			injector::MakeJMP(0x74FFD1, CarRenderInfo_Render_ScaleBrakesFrontLeftCodeCave, true); // CarRenderInfo::Render
			injector::MakeJMP(0x750181, CarRenderInfo_Render_ScaleBrakesFrontRightCodeCave, true); // CarRenderInfo::Render
			injector::MakeJMP(0x75033B, CarRenderInfo_Render_ScaleBrakesRearRightCodeCave, true); // CarRenderInfo::Render
			injector::MakeJMP(0x7504AC, CarRenderInfo_Render_ScaleBrakesRearLeftCodeCave, true); // CarRenderInfo::Render
			injector::MakeJMP(0x75051A, CarRenderInfo_Render_ScaleBrakesRearLeftFECodeCave, true); // CarRenderInfo::Render
		}
		
	}

	// CarRenderInfo::Render rewrite
	if (CarRenderInfoRenderRewrite)
	{
		injector::MakeJMP(0x74E160, CarRenderInfo_Render, true); // RenderFrontEndCars, CarRenderConn::OnRender (x2), HeliRenderConn::OnRender
		injector::MakeJMP(0x6DACA0, eViewPlatInterface_Render_SkipBrakeStripsCodeCave, true); // eViewPlatInterface::Render, hides rotor or caliper strips for RotatingBrakeDiscs
	}
	else
	{
		// [CarRenderInfo] HideNoMarkerSpoiler, HideNoMarkerRoofScoop in the game's renderer (the rewrite checks them itself)
		injector::MakeJMP(0x74EE46, CarRenderInfo_Render_SpoilerWithoutMarkerCodeCave, true); // CarRenderInfo::Render, spoiler at the car's origin
		injector::MakeJMP(0x74EF04, CarRenderInfo_Render_RoofScoopWithoutMarkerCodeCave, true); // CarRenderInfo::Render, roof scoop at the car's origin
		injector::MakeJMP(0x74E9F1, CarRenderInfo_Render_CarbonPartsCodeCave, true); // CarRenderInfo::Render, carbon fibre light material for any IsCarbonFibreSlot part, not only the hood
		injector::WriteMemory<BYTE>(0x74ECBB, 0xEB, true); // CarRenderInfo::Render, license plates on every LOD (its model is the LOD A one already), not up to mMaxLicenseLodLevel
	}

	if (MyCarsBackroom || TestCareerCustomization)
	{
		injector::MakeJMP(0x7A65C0, CustomizeMain_SetScreenNames, true); // 2 references

		// Shopping cart screen switching fix
		injector::MakeJMP(0x7A60E0, CustomizeShoppingCart_ExitShoppingCart, true); // 3 references
	}
	
	// Check the ini file for destroyed cops messages
	if (CopDestroyedStringHook && !BartenderCompatibility)
	{
		injector::WriteMemory(0x8A2454, &PursuitBoard_SetNumCopsDestroyed, true);
	}

	// Hook SetRandomParts function to allow randomization for new parts
	if (RandomHook)
	{
		injector::MakeCALL(0x5E8FE0, RideInfo_SetRandomParts, true); // GRacerInfo::CreateVehicle
		injector::MakeCALL(0x7B4907, RideInfo_SetRandomParts, true); // UIQRBrief::NotificationMessage
	}

	// Fix Invisible Wheels
	if (DisappearingWheelsFix)
		injector::WriteMemory<BYTE>(0x74251D, 0x01, true);

	// 2nd logo fix
	if (SecondaryLogoFix)
	{
		if (!StockCarsHook) injector::MakeRangedNOP(0x591273, 0x591279, true);
	}

	// Expand Memory Pools (ty Berkay and Aero_)
	if ((ExpandMemoryPools || CarSkinFix || RandomizeTraffic) && !LimitAdjusterCompatibility && !MempoolulatorCompatibility)
	{
		injector::WriteMemory<short>(0x5F7396, 0x2C80, true); // GManager::PreloadTransientVaults (0x2C8000)
		injector::WriteMemory<short>(0x5F73B2, 0x2C80, true);

		injector::WriteMemory<BYTE>(0x665FDC, 0x80, true); // InitializeEverything (0x8000)

		injector::WriteMemory<DWORD>(0x8F5790, 0x0BE6E0, true); // FEngMemoryPoolSize (InitFEngMemoryPool)
		injector::WriteMemory<DWORD>(0x8F7EF0, 0x01CC00, true); // CarLoaderPoolSizes

		// Fixes disappearing objects
		injector::WriteMemory<uint32_t>(0x5009D2, 0xFA000, true);
		injector::WriteMemory<uint32_t>(0x5009DC, 0xFA000, true);
		injector::WriteMemory<uint32_t>(0x500A01, 0xFA000, true);
		injector::WriteMemory<uint32_t>(0x500A12, 0xFA000, true);
	}

	// Custom Frame Delay
	if (FrameDelay > -1)
	{
		injector::MakeJMP(0x642EB1, sub_642E60_CustomFrameDelayCodeCave, true);
	}

	// Add-on cops: damage parts, the NIS car and helicopters by car types and configs instead of vanilla car type IDs
	if (AddOnCopsDamageFix)
	{
		injector::MakeRangedNOP(0x7603EE, 0x760419, true); // CarRenderInfo::CarRenderInfo
		injector::MakeJMP(0x7603EE, CarRenderInfo_ctor_AddOnCopsDamageFixCodeCave, true);
		injector::MakeJMP(0x760210, CarRenderInfo_ctor_NISCarCodeCave, true); // NIS door markers
		injector::MakeJMP(0x743FBF, CarRenderInfo_DrawAmbientShadow_HeliScaleCodeCave, true); // Helicopter shadow
		injector::MakeJMP(0x7443EF, CarRenderInfo_DrawAmbientShadow_HeliCornersCodeCave, true);
	}

	// Damaged hoods and trunks open around their HOOD and TRUNK markers instead of the hardcoded hinges
	if (HoodTrunkHingeMarkers)
	{
		injector::WriteMemory(0x8B522C, &VehiclePartDamageBehaviour_Init_Hook, true); // VehiclePartDamageBehaviour::vtable: Init
	}

	// Add cop spoiler to damage behavior slot zone map (Top, Rear (Left & Right))
	if (CopSpoilerDamageFix)
	{
		injector::WriteMemory(0x75F14C, &VehiclePartDamageBehaviour_mSlotZoneMapList, true); //VehiclePartDamageBehaviour::VehiclePartDamageBehaviour
	}

	// CareerSettings::LoadFromBuffer ORs the saved SpecialFlags into the ones already there (the console versions copy them),
	// so a profile loaded over another one kept the flags of the previous profile. Load them as they are saved instead.
	if (CareerSpecialFlagsFix)
	{
		injector::WriteMemory<WORD>(0x5ACA4A, 0xC931, true); // CareerSettings::LoadFromBuffer: mov ecx, [ebp+4] -> xor ecx, ecx
		injector::WriteMemory<BYTE>(0x5ACA4C, 0x90, true); // nop
	}

	// Always add both ride height values, not just when it's close enough (from chassis and ecar) (ty rx)
	if (RideHeightFix)
	{
		injector::MakeRangedNOP(0x7470AC, 0x7470B2, true); // CarRenderConn::UpdateRenderMatrix
	}

	// (Attempt to) fix a crash with replacing light materials
	if (LightMaterialCrashFix)
	{
		injector::MakeJMP(0x501640, eModel_ReplaceLightMaterial, true); // eModel::ReplaceLightMaterial (18 references)
	}
	
	// Racer names count
	injector::MakeCALL(0x66617F, GRacerInfo_CountRandomNames, true);  // InitializeEverything

	// Fix challenge series character names
	if (ChallengeSeriesOpponentNameFix)
	{
		injector::MakeRangedNOP(0x601FD9, 0x601FE2, true); // GRaceStatus::AddRacer
	}

	// Engine Types
	injector::MakeCALL(0x7A727B, CarCustomizeManager_IsCastrolCar, true); // CustomizePerformance::GetPerfPkgDesc
	injector::MakeCALL(0x7A72AB, CarCustomizeManager_IsRotaryCar, true);

	// Clone objects in FNG where needed
	if (EnableFNGFixes)
	{
		injector::MakeCALL(0x5C4D64, CloneObjectstoShowMoreItemsInMenu, true); // FEPackageReader::Load
	}

	// Bonus Cars Hook
	if (BonusCarsHook)
	{
		// Done in UnlimiterData.h, LoadBonusCars

		// Skip RefreshBonusCarsList function, use regular checks instead. (Fixes crashes)
		injector::WriteMemory<BYTE>(0x7BF7E5, 0xEB, true); // UIQRCarSelect::RefreshCarList
		injector::WriteMemory<BYTE>(0x7BF95B, 0x01, true); // UIQRCarSelect::RefreshCarList, skip sorting by unlocks if the category is Bonus
		// LAN / Online
		injector::WriteMemory<BYTE>(0x55657D, 0xEB, true); // UIOLGameRoomCarSelect::RefreshCarList
		injector::WriteMemory<BYTE>(0x556677, 0x01, true); // UIOLGameRoomCarSelect::RefreshCarList, skip sorting by unlocks if the category is Bonus

	}

	// Stock Cars Hook
	if (StockCarsHook)
	{
		//injector::MakeCALL(0x7BFA09, UIQRCarSelect_RefreshCarList, true); // UIQRCarSelect::ScrollLists (already hooked)
		injector::MakeCALL(0x7C1D3C, UIQRCarSelect_RefreshCarList, true); // UIQRCarSelect::NotificationMessage
		injector::MakeCALL(0x7C1F96, UIQRCarSelect_RefreshCarList, true); // UIQRCarSelect::NotificationMessage
		injector::MakeCALL(0x7C297D, UIQRCarSelect_RefreshCarList, true); // UIQRCarSelect::Setup

		injector::MakeJMP(0x7ADA50, UIQRCarSelect_RefreshHeader, true); // UIQRCarSelect::RefreshHeader (9 refs)
		
		// test (dankjewel AI)
		//injector::MakeCALL(0x7C1E70, sub_4061B0_Hook, true); // UIQRCarSelect::NotificationMessage
		//injector::MakeCALL(0x7C2232, sub_4061B0_Hook, true); // UIQRCarSelect::NotificationMessage
		//injector::MakeCALL(0x7C2714, sub_4061B0_Hook, true); // UIQRCarSelect::NotificationMessage
		//injector::MakeCALL(0x7C2589, sub_4061B0_Hook, true); // UIQRCarSelect::NotificationMessage (my cars)
		//
		//injector::MakeJMP(0x4061B0, sub_4061B0_Hook, true); // wild

		// New method to set stock cars
		// the game uses FEPlayerCarDB::Default to set the stock cars, so we need to hook it to set our own list of stock cars.
		injector::MakeCALL(0x5AB51B, FEPlayerCarDB_Default, true); // UserProfile::Default
		injector::MakeCALL(0x5AB9F4, FEPlayerCarDB_Default, true); // cFrontendDatabase::DefaultProfile
		// Get customization record from Unlimiter stable if necessary
		injector::MakeJMP(0x5910E0, FEPlayerCarDB_BuildRideForPlayer_Unlimiter, true); // 22 refs
		injector::MakeCALL(0x7BA209, UIQRBrief_Setup_GetCarByIndex, true); // UIQRBrief::Setup (Quick Play random car)
		injector::MakeCALL(0x7C2EC9, UIQRCarSelect_Setup_Hook, true); // UIQRCarSelect::UIQRCarSelect, reset selected cars that aren't listed anymore

		// New list and region (unused by default) scrollers
		injector::MakeJMP(0x7BF970, UIQRCarSelect_ScrollLists, true); // UIQRCarSelect::ScrollLists (4 refs)
		injector::MakeJMP(0x7BA760, UIQRCarSelect_ScrollRegions, true); // UIQRCarSelect::ScrollRegions (0 refs)

		// Create new career and my cars + support cloning presets as new cars (to sell presets in car lot)
		injector::MakeCALL(0x599D14, FEPlayerCarDB_CreateCar, true); // FEPlayerCarDB::CreateNewCustomCar
		injector::MakeCALL(0x599D45, FEPlayerCarDB_CreateCar, true); // FEPlayerCarDB::CreateNewCareerCar
		injector::MakeRangedNOP(0x7A73ED, 0x7A73F3, true);
		injector::MakeJMP(0x7A73ED, CarDatum_NotificationMessage_NewCustomCarCodeCave, true); // CarDatum::NotificationMessage - Copy cars that aren't our own tuned ones
		injector::MakeRangedNOP(0x7C2573, 0x7C2579, true);
		injector::MakeJMP(0x7C2573, UIQRCarSelect_NotificationMessage_NewCustomCarCodeCave, true); // UIQRCarSelect::NotificationMessage - My cars, same

		// Car record lookups: the profile's stable first, then the Unlimiter stable
		injector::MakeJMP(0x56ECC0, FEPlayerCarDB_GetCarRecordByHandle_Hook, true); // FEPlayerCarDB::GetCarRecordByHandle (34 refs)
		injector::MakeJMP(0x58A5F0, CareerUnlocker_IsCarUnlocked, true); // CareerUnlocker::IsCarUnlocked (inlined lookup)
		injector::MakeJMP(0x57C068, HudResourceManager_ChooseLoadableTextures_StockCarsCodeCave, true); // HudResourceManager::ChooseLoadableTextures (inlined lookup)
		injector::MakeCALL(0x58A55C, QuickRaceUnlocker_IsCarUnlocked, true); // OnlineUnlocker::IsCarUnlocked (inlined lookup in the vanilla one)
		injector::MakeCALL(0x58AA19, QuickRaceUnlocker_IsCarUnlocked, true); // UnlockSystem::IsCarUnlocked
		injector::MakeCALL(0x58AA47, QuickRaceUnlocker_IsCarUnlocked, true); // UnlockSystem::IsCarUnlocked

		// Crash workaround
		//injector::MakeRangedNOP(0x7ADF97, 0x7ADF9A, true);
		//injector::MakeRangedNOP(0x7ADF9D, 0x7ADF9F, true);
		//injector::MakeJMP(0x7ADF9F, 0x7AE2E9, true); // UIQRCarSelect::RefreshHeader, prevent null pointer dereference
		//injector::MakeCALL(0x7C2239, FEPlayerCarDB_BuildRideForPlayer_Unlimiter, true); // UIQRCarSelect::RefreshHeader
	}

	if (ExitWorkaround)
	{
		injector::WriteMemory<BYTE>(0x6C21FC, 0xEB, true);
	}

	if (TestCareerCustomization)
	{
		injector::WriteMemory<BYTE>(g_bTestCareerCustomization, 1, true);
		injector::MakeJMP(0x7BABDD, 0x7BAC6D, true); // CarCustomizeManager::Checkout (Don't deduct user's cash)
		injector::WriteMemory<BYTE>(0x7BB594, 0xEB, true); // CustomizeCategoryScreen::AddCustomOption (Ignore backroom parts without markers)
		injector::WriteMemory<BYTE>(0x7B0185, 0xEB, true); // CustomizeShoppingCart::CanCheckout (Allow checkout when there isn't enough cash)
	}

	// Debug Car Customize crashed on cars whose pvehicle isn't in the database
	injector::MakeJMP(0x581BF0, FECarRecord_GetDebugName_Hook, true); // FECarRecord::GetDebugName

	// Profile files: features that keep files next to the profile get them saved/loaded/deleted with it.
	// Presitter: Dump/load presets when the profile is saved/loaded to work issues around with DBCarPart changes.
	// StockCarsHook: Handles of the Unlimiter stable cars, so the selected cars stay the same cars.
	if (Presitter || StockCarsHook)
	{
		// Saving
		injector::WriteMemory(0x89CD88, &MemcardCallbacks_SaveDone, true); // MemcardCallbacks::vtable
		hb_MemcardCallbacks_SaveDone.fun = injector::MakeCALL(0x560EC9, MemcardCallbacks_SaveDone, true).get(); // IJoyHelper::EmulateMemoryCardLibrary


		// Loading
		injector::MakeCALL(0x5ACDEB, UserProfile_LoadFromBuffer, true); // cFrontendDatabase::LoadUserProfileFromBuffer
		injector::MakeCALL(0x5ACE01, UserProfile_LoadFromBuffer, true); // cFrontendDatabase::LoadUserProfileFromBuffer
		hb_UserProfile_LoadFromBuffer.fun = injector::MakeCALL(0x5ACE74, UserProfile_LoadFromBuffer, true).get(); // cFrontendDatabase::RestoreFromBackupDB

		// Deleting
		hb_rmdir.fun = injector::MakeCALL(0x7F58EB, ProfileFiles_Delete, true).get(); // RealmcIface::MemcardInterfaceImpl::ProcessDelete
	}

	// Random Traffic Colors
	if (RandomizeTraffic)
	{
		injector::MakeCALL(0x75D2F6, RideInfo_SetStockParts_Traffic, true); // VehicleRenderConn::Load
		injector::MakeCALL(0x6690C1, CarInfo_IsSkinned_Traffic, true); // PVehicle::Resource::Resource
		injector::MakeCALL(0x75D285, CarInfo_IsSkinned_Traffic, true); // VehicleRenderConn::Load
		if (RepaintReusedTraffic) VehicleRenderConn_TrafficRepaint_Init(); // New paint for traffic cars placed again (RandomizeTraffic = 2)
	}

	// Car Skin Fix (Requires CarSkinCount (20) x dummy skin and wheel textures in CARS\TEXTURES.BIN)
	if ((CarSkinFix || RandomizeTraffic) && !LimitAdjusterCompatibility)
	{
		// VehicleRenderConn::Load
		injector::MakeRangedNOP(0x75D291, 0x75D298, true); // Skip precomposite skins
		VehicleRenderConn_SkinSlots_Init(); // Slots 1 to CarSkinCount

		/*
		// RideInfo::SetCompositeNameHash
		injector::MakeRangedNOP(0x747F2B, 0x747F3B, true); // Skip precomposite skins
		injector::MakeJMP(0x747F2B, 0x747F3B, true);
		injector::WriteMemory<unsigned char>(0x747F22, CarSkinCount, true); // 4 -> 20
		*/

		injector::MakeCALL(0x75D2EE, RideInfo_SetCompositeNameHash, true); // VehicleRenderConn::Load
		injector::MakeCALL(0x7A27CB, RideInfo_SetCompositeNameHash, true); // GarageCarLoader::LoadRideInfo
	}

	// Replacement texture table fixups (182 -> 240): every eModel::AttachReplacementTextureTable takes a slot, the game crashes once they run out.
	// 6 tables per car fit 20 cars in vanilla, but the license plate table is a 7th one. The limit adjusters expand it their own way.
	if (!LimitAdjusterCompatibility)
	{
		static DWORD ReplacementTextureTableFixups[240 * 2]; // eReplacementTextureTable*, short NumEntries, short RefCount
		memcpy(ReplacementTextureTableFixups, (void*)0x914B60, 182 * 8); // whatever got in before us
		DWORD FixupsStart = (DWORD)ReplacementTextureTableFixups;
		DWORD FixupsEnd = FixupsStart + sizeof(ReplacementTextureTableFixups);

		injector::WriteMemory<DWORD>(0x4FB606 + 1, FixupsStart, true); // AddReplacementTextureTableFixup
		injector::WriteMemory<DWORD>(0x4FB624 + 1, FixupsEnd, true);
		injector::WriteMemory<DWORD>(0x4FB654 + 1, FixupsStart, true); // RemoveReplacementTextureTableFixup
		injector::WriteMemory<DWORD>(0x4FB667 + 1, FixupsEnd, true);
		injector::WriteMemory<DWORD>(0x4FB697 + 1, FixupsStart, true); // eFixupReplacementTexturesAfterUnloading
		injector::WriteMemory<DWORD>(0x4FB6D3 + 1, FixupsEnd, true);
		injector::WriteMemory<DWORD>(0x5013E5 + 1, FixupsStart, true); // eFixupReplacementTextureTables
		injector::WriteMemory<DWORD>(0x50145C + 2, FixupsEnd, true);
	}

	if (DisableCameraAutoCenter)
	{
		injector::MakeJMP(0x476FFA, SelectCarCameraMover_SetZoomSpeed_DisableAutoCenterCodeCave, true); // Disable rotation before user's input
	}

	// Position markers from CARS\<CAR>\MARKERS.ini
	if (!DisableExtraPositionMarkers) ExtraPositionMarkers_Init();
	CarEffectPositions_Init(); // Effect position markers
	CollisionGeometry_Init(); // Vehicles with no collision bounds
	if (TraceTrafficPaint) TrafficPaintTrace_Init();

	// Assign unused marker data
	injector::WriteMemory<DWORD>(0x906074, 0x11132EDC, true); // MARKER_NAME_PAINT
	injector::WriteMemory<DWORD>(0x90607C, 0x812407DF, true); // MARKER_NAME_DESCRIPTION_PAINT
	injector::WriteMemory<DWORD>(0x906058, 0x11132EDC, true); // MARKER_NAME_DECALS
	injector::WriteMemory<DWORD>(0x906060, 0x812407DF, true); // MARKER_NAME_DESCRIPTION_DECALS
	if (BETACompatibility) // Move gauges to parts
	{
		injector::WriteMemory<DWORD>(0x906094, 0x4F7990C7, true); // MARKER_CATEGORY_PARTS
		injector::WriteMemory<DWORD>(0x90609C, 0x2D078425, true); // MARKER_CATEGORY_DESC_PARTS
	}

#ifdef _DEBUG
	injector::WriteMemory<BYTE>(_EnableReleasePrintf, 1, true); //Enable release printf
#endif

	return 0;
}