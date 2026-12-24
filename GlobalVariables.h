#pragma once

#define _CarTypeInfoArray 0x9B09D8
#define SingleCarTypeInfoBlockSize 0xD0
#define SingleCarPartSize 0xE

#define NumFECarRecords 200
#define NumFECustomizationRecords 75
#define NumFECareerRecords 25
#define NumCarSlots 139
#define CarNameLength 32
#define PresetNameLength 32
#define PresetFileLength 0x290

#define _nullString 0x890978
#define _SaveFolderNameString 0x901748
#define _CustomizeParts_TexturePackLoaded 0x9B9EB0
#define _CarViewer_haveLoadedOnce 0x9B9E64
#define _gCarCustomizeManager 0x9B9EC0
#define _FECarRecord 0x9B9EC4
#define _PhysicsUpgrades 0x9B9EC8
#define _FEDatabase 0x91CF90
#define _CarPartDB 0x9B26A8
#define _MasterCarPartPack 0x9B09D4
#define _CarPartTypeNameHashTable 0x9B09C4
#define _CarPartPartsTable 0x9B09CC
#define _CarPartModelsTable 0x9B09D0
// Typed accessors for game singletons at fixed addresses
#define gCarCustomizeManager ((CarCustomizeManager*)_gCarCustomizeManager)
#define gCarPartDB ((CarPartDatabase*)_CarPartDB)
#define g_pCustomizeMainPkg 0x905EA4
#define g_pCustomizePartsPkg 0x905EB0
#define g_pCustomizePerfPkg 0x905EB4
#define g_pCustomizeDecalsPkg 0x905EB8
#define g_pCustomizeSubPkg 0x905EA8
#define g_pCustomizeSubTopPkg 0x905EAC
#define g_pCustomizeSpoilerPkg 0x905ECC
#define g_pCustomizeRimsPkg 0x905EC0
#define g_pCustomizeHudColorPkg 0x905EC8
#define g_pCustomizePaintPkg 0x905EBC
#define g_pCustomizeHudPkg 0x905EC4
#define g_pCustomizeShoppingCartPkg 0x905ED0
#define SelectablePart_vtable 0x8B7518
#define SetStockPartOption_vtable 0x8B7564
#define cFEng_mInstance 0x91CADC
#define GRaceStatus_fObj 0x91E000
#define gEasterEggs 0x8F8408
#define g_bTestCareerCustomization 0x9B9E8D
#define g_bCustomizeInBackRoom 0x91D3D0
#define CustomizeDecals_CurrentDecalLocation 0x905ED8
#define TheFEMarkerManager 0x91D928
#define gFEMarkerManager ((FEMarkerManager*)TheFEMarkerManager)
#define _RealTimer 0x925B14
#define _RealTimeElapsedFrame 0x9259BC
#define _TheGameFlowManager 0x925E90
#define _FEGroup_vtbl 0x8A2E24
#define _CustomizePaintDatum_vtable 0x8B7580
#define _IsCollectorsEdition 0x8F8718
#define _UnlockAllThings 0x926124
#define _ShowAllPresetsInFE 0x926129
#define _TweakKitWheelOffsetFront 0x9B0960
#define _TweakKitWheelOffsetRear 0x9B0964
#define _Showcase_FromArgs 0x9B9E80
#define _Showcase_FromIndex 0x9B9E84
#define _Showcase_FromFilter 0x905E38
#define _Showcase_FromColor 0x9B9E3C
#define _DrawCars 0x903320
#define _DrawLightFlares 0x8F2918
#define _FrontEndRenderingCarList 0x9B27EC
#define _EnableReleasePrintf 0x90E630
#define _MemoryCard_s_pThis 0x91CB20
#define _gTradeInFactor 0x89F71C
#define _CarSelectTireSteerAngle 0x905E20
#define _UsePrecompositeVinyls 0x9B09FC
#define _StreamingTexturePackLoader 0x91A098
#define _StreamingSolidPackLoader 0x91A060
#define _WheelPivotTranslationAmount 0x903314
#define _WheelStandardWidth 0x903318
#define _WheelStandardRadius 0x90331C
#define _gFastMem 0x925B30
#define _ForceHeadlightsOn 0x9B092C
#define _ForceBrakelightsOn 0x9B0930
#define _ForceReverselightsOn 0x9B0934
#define flt_8B2EE8 0x8B2EE8
#define _UTL_Collections_Singleton_INIS_mInstance 0x9885C8
#define _cpr 0x903528
#define _cpb 0x90352C
#define _cpw 0x903530
#define _copWhitemul 0x903540
#define _gTWEAKER_NISLightPosX 0x9B097C
#define _gTWEAKER_NISLightPosY 0x9B0980
#define _gTWEAKER_NISLightPosZ 0x9B0984
#define _gTWEAKER_NISLightEnabled 0x9B0978
#define _gTWEAKER_NISLightIntensity 0x903548
#define _ShaperLightsCharacters 0x8F2F10
#define _ShaperLightsCharactersBackup 0x8F2FB0
#define _ShaperLightsBackRoom 0x8F2B50
#define _ShaperLightsCarLot 0x8F2BF0
#define _ShaperLightsCShop 0x8F2C90
#define _ShaperLightsQRace 0x8F2D30
#define _ShaperLightsSafehouse 0x8F2DD0
#define _ShaperLightsCarsInGame 0x8F2E70
#define _DrawCarShadow 0x903328
#define _EnableEnvMap 0x8F9334
#define _ForceCarLOD 0x903384
#define _ForceTireLOD 0x903388
#define _AlphaWritesEnabled 0x903310
#define _NISRaceDriverVisible 0x90330C
#define _NISCopCarDriverVisible 0x9B0920
#define _NISCopCarDoorOpenAmount 0x9AE8A0
#define _NISCopCarDoorClosedMarkers 0x9B2800
#define _NISCopCarDoorOpenMarkers 0x9B2AF0
#define _PrintQueryLightMat 0x9B0940
#define _PrintLightQuery 0x916008
#define _WorldTimeElapsed 0x925970
#define _eFrameCounter 0x982B78
#define _eMathIdentityMatrix 0x987AB0
#define _hack_man_matrix 0x987FC0
#define _CarScaleMatrix 0x9B34B0
#define _LeftTireRotateZMatrix 0x9B3600
#define _LeftTireMirrorMatrix 0x9B0BF0
#define _FaceCos 0x9B0994
#define _CarBodyLodSwapSize 0x8B2EBC
#define _TrafficCarBodyLodSwapSize 0x8B2ED0
#define _CarTwoPlayerLODFactor 0x8B2EE8
#define _DisableEnvMapSize 0x8B2EE4
#define _eViews 0x9195E0
#define _Lightslot 0x90354C
#define _feposoff 0x9053C0
#define _pi 0x9B27E0
#define CheatCanAddImpoundBox 0x9B9E79
#define CheatReleaseFromImpoundMarker 0x9B9E7A

bool BETACompatibility = 0;
bool HPCCompatibility = 0;

char AttachmentString[64];
char AttachmentDefaultString[64];
char CarTypeName[15];
char CarININame[MAX_PATH];
char RimBrandID[15];
char RimBrandString[64];
char RimBrandIcon[64];
char VinylBrandID[15];
char VinylBrandString[64];
char VinylBrandIcon[64];
char DecalMenuTexture[64];
char DecalMenuString[64];
char DecalMenuDefaultTexture[64];
char DecalMenuDefaultString[64];

int RenderFECarFlares = -1;

int RimsToCustomize = 0; // -1 = Rear, 0 = All, 1 = Front
int FilterDecalsByInitials = 1; // [Misc] FilterDecalsByInitials: 0 = off, 1 = letters, 2 = all + letters (CustomizeDecals.h)
int FilterPlatesByInitials = 1; // [Misc] FilterPlatesByInitials: 0 = off, 1 = letters, 2 = all + letters (CustomizeParts.h)
bool FilterPartsByMaterial = 1; // [Misc] FilterPartsByMaterial: standard / carbon fibre parts filter (CustomizeParts.h)

bool InShowcase = 0;

// Default values for Rim Brands if _RimBrands.ini is N/A
#define DefaultRimBrandCount 10
#define MaximumRimBrandCount 64

char* DefaultRimBrandNames[]
{
	(char*)"",
	(char*)"5ZIGEN",
	(char*)"ADR",
	(char*)"BBS",
	(char*)"ENKEI",
	(char*)"KONIG",
	(char*)"LOWENHART",
	(char*)"RACINGHART",
	(char*)"OZ",
	(char*)"VOLK",
	(char*)"ROJA"
};

DWORD DefaultRimBrandStrings[]
{
	CT_bStringHash("CO_RIM_BRAND_CUSTOM"),
	CT_bStringHash("CO_RIM_BRAND_5_ZIGEN"),
	CT_bStringHash("CO_RIM_BRAND_ADR"),
	CT_bStringHash("CO_RIM_BRAND_BBS"),
	CT_bStringHash("CO_RIM_BRAND_ENKEI"),
	CT_bStringHash("CO_RIM_BRAND_KONIG"),
	CT_bStringHash("CO_RIM_BRAND_LOWENHART"),
	CT_bStringHash("CO_RIM_BRAND_RACING_HART"),
	CT_bStringHash("CO_RIM_BRAND_OZ"),
	CT_bStringHash("CO_RIM_BRAND_VOLK"),
	CT_bStringHash("CO_RIM_BRAND_ROJA")
};

DWORD DefaultRimBrandTextures[]
{
	CT_bStringHash("VISUAL_RIMS_BRAND_CUSTOM"),
	CT_bStringHash("VISUAL_RIMS_BRAND_5ZIGEN"),
	CT_bStringHash("VISUAL_RIMS_BRAND_ADR"),
	CT_bStringHash("VISUAL_RIMS_BRAND_BBS"),
	CT_bStringHash("VISUAL_RIMS_BRAND_ENKEI"),
	CT_bStringHash("VISUAL_RIMS_BRAND_KONIG"),
	CT_bStringHash("VISUAL_RIMS_BRAND_LOWENHEART"),
	CT_bStringHash("VISUAL_RIMS_BRAND_RACINGHART"),
	CT_bStringHash("VISUAL_RIMS_BRAND_OZ"),
	CT_bStringHash("VISUAL_RIMS_BRAND_VOLK"),
	CT_bStringHash("VISUAL_RIMS_BRAND_RAJA")
};

// Default values for Vinyl Groups if _VinylGroups.ini is N/A
#define DefaultVinylGroupCount 9
#define MaximumVinylGroupCount 32

int DefaultVinylGroupIndexes[]
{
	31, 0, 1, 2, 3, 4, 5, 6, 7, 8
};

DWORD DefaultVinylGroupStrings[]
{
	CT_bStringHash("CO_VINYL_CUSTOM"),
	CT_bStringHash("CO_VINYL_FLAME"),
	CT_bStringHash("CO_VINYL_TRIBAL"),
	CT_bStringHash("CO_VINYL_STRIPE"),
	CT_bStringHash("CO_VINYL_RACE_FLAG"),
	CT_bStringHash("CO_VINYL_NATIONAL_FLAG"),
	CT_bStringHash("CO_VINYL_BODY"),
	CT_bStringHash("CO_VINYL_UNIQUE"),
	CT_bStringHash("CO_VINYL_CONTEST"),
	CT_bStringHash("CO_VINYL_SPECIAL")
};

DWORD DefaultVinylGroupTextures[]
{
	CT_bStringHash("VINYL_GROUP_CUSTOM"),
	CT_bStringHash("VINYL_GROUP_FLAMES"),
	CT_bStringHash("VINYL_GROUP_TRIBAL"),
	CT_bStringHash("VINYL_GROUP_STRIPES"),
	CT_bStringHash("VINYL_GROUP_RACING_FLAG"),
	CT_bStringHash("VINYL_GROUP_NATIONAL_FLAG"),
	CT_bStringHash("VINYL_GROUP_BODY"),
	CT_bStringHash("VINYL_GROUP_UNIQUE"),
	CT_bStringHash("VINYL_GROUP_CONTEST"),
	CT_bStringHash("VINYL_GROUP_SPECIAL")
};

bool DefaultVinylGroupAltCameras[]
{
	1, 0, 1, 1, 0, 1, 1, 1, 1, 1
};

// Default values for Paint Groups if _PaintGroups.ini is N/A
#define DefaultPaintBrandCount 7
#define MaximumPaintBrandCount 64

DWORD DefaultPaintBrandNames[]
{
	CT_bStringHash(""),
	CT_bStringHash("GLOSS"),
	CT_bStringHash("METAL"),
	CT_bStringHash("PEARL"),
	CT_bStringHash("TRAFFIC"),
	CT_bStringHash("COP"),
	CT_bStringHash("RIM"),
	CT_bStringHash("VINYL")
};

DWORD DefaultPaintBrandStrings[]
{
	CT_bStringHash("CP_FILTER_CUSTOM"),
	CT_bStringHash("CP_FILTER_GLOSS"),
	CT_bStringHash("CP_FILTER_METALLIC"),
	CT_bStringHash("CP_FILTER_PEARL"),
	CT_bStringHash("CP_FILTER_TRAFFIC"),
	CT_bStringHash("CP_FILTER_COP"),
	CT_bStringHash("CP_FILTER_RIM"),
	CT_bStringHash("CP_FILTER_VINYL")
};

bool UnifyPaints = 1;
DWORD DefaultPaintLightMaterial;

bool DefaultPaintBrandAvailableForBody[]
{ 1, 1, 1, 1, 1, 1, 0, 0 };

bool DefaultPaintBrandAvailableForRims[]
{ 0, 0, 0, 0, 0, 0, 1, 0 };

bool DefaultPaintBrandAvailableForVinyl[]
{ 0, 0, 0, 0, 0, 0, 0, 1 };

int PaintCarSlotIDsToLookFor[]
{
	CARSLOTID_BASE_PAINT,
	CARSLOTID_PAINT_RIM,
	CARSLOTID_VINYL_COLOUR0_0,
	CARSLOTID_HUD_BACKING_COLOUR
};

// Default values for Vinyl Groups if _CopDestroyedStrings.ini is N/A
#define DefaultCopDestroyedStringCount 11

DWORD DefaultCopDestroyedStringPVehicles[]
{
	CT_Attrib_StringToLowerCaseKey(""),
	CT_Attrib_StringToLowerCaseKey("copcross"),
	CT_Attrib_StringToLowerCaseKey("copsport"),
	CT_Attrib_StringToLowerCaseKey("copmidsize"),
	CT_Attrib_StringToLowerCaseKey("copghost"),
	CT_Attrib_StringToLowerCaseKey("copgto"),
	CT_Attrib_StringToLowerCaseKey("copgtoghost"),
	CT_Attrib_StringToLowerCaseKey("copsporthench"),
	CT_Attrib_StringToLowerCaseKey("copsportghost"),
	CT_Attrib_StringToLowerCaseKey("copsuv"),
	CT_Attrib_StringToLowerCaseKey("copsuvpatrol"),
	CT_Attrib_StringToLowerCaseKey("copsuvl")
};

DWORD DefaultCopDestroyedStrings[]
{
	CT_bStringHash("HUD_COPDESTROYED_DEFAULT"),
	CT_bStringHash("HUD_COPDESTROYED_COPCROSS"),
	CT_bStringHash("HUD_COPDESTROYED_COPCROSS"),
	CT_bStringHash("HUD_COPDESTROYED_COPMIDSIZE"),
	CT_bStringHash("HUD_COPDESTROYED_COPGHOST"),
	CT_bStringHash("HUD_COPDESTROYED_COPGTO"),
	CT_bStringHash("HUD_COPDESTROYED_COPGTOGHOST"),
	CT_bStringHash("HUD_COPDESTROYED_COPSPORTHENCH"),
	CT_bStringHash("HUD_COPDESTROYED_COPSPORTGHOST"),
	CT_bStringHash("HUD_COPDESTROYED_COPSUV"),
	CT_bStringHash("HUD_COPDESTROYED_COPSUV"),
	CT_bStringHash("HUD_COPDESTROYED_COPSUVL")
};


// _General.ini & CARNAME.ini
struct MainSection
{
	int InitiallyUnlocked;
	bool ForceLODA;
	int EngineType;
	bool ScaleBrakesWithRims;
	bool ListAttachmentsUnderParts;
	bool ListDamageUnderParts;
	bool NISCar;
};

struct TextureSection
{
	bool HeadlightOff;
	bool DamageLights;
	bool CentreBrake;
	bool Reverse;
	bool BrakelightOnfInGame;
	bool TireInnerMask;
};

struct CarRenderInfoSection
{
	bool NeonMarkers;
	bool RotatingBrakeDiscs;              // Was in [Main], still read from there
	bool UseDamageSlotsForCustomization;  // Was in [Main], still read from there
	// Markered parts without their marker aren't drawn instead of sitting at the car's origin
	bool HideNoMarkerSpoiler;              // The marker the spoiler is drawn on: SPOILER2 for USEMARKER2 when there is one, else SPOILER; upgraded spoilers only (stock ones are modelled in place)
	bool HideNoMarkerRoofScoop;            // ROOF_SCOOP
	bool HideNoMarkerFrontPlate;          // FRONT_LICENSE_PLATE, or a plate baked into the meshes (CalculatePlateMarkersFromMesh)
	bool HideNoMarkerRearPlate;           // REAR_LICENSE_PLATE, or a plate baked into the meshes (CalculatePlateMarkersFromMesh)
	bool CalculatePlateMarkersFromMesh;   // Plates without markers go on the plates baked into the meshes (LICENSEPLATE)
	bool DamageZoneTextures;              // Meshes textured DAMAGE0_FRONT etc. show the DAMAGE0 texture once their damage zone is damaged, hidden (DEFAULTALPHA) until then
	bool HideNoMarkerAttachment[10];       // HideNoMarkerAttachment0-9: not documented and not used yet, for when attachments get placed on markers
};

// Emitter group keys of the break effects, 0 for none (CarEffectPositions.h)
struct EffectsSection
{
	unsigned int Radiator;
	unsigned int Windshield;
	unsigned int WindowRear;
	unsigned int WindowLeftFront;
	unsigned int WindowLeftRear;
	unsigned int WindowRightFront;
	unsigned int WindowRightRear;
	unsigned int HeadlightLeft;
	unsigned int HeadlightRight;
	unsigned int HeadlightCentre;
	unsigned int BrakelightLeft;
	unsigned int BrakelightRight;
	unsigned int BrakelightCentre;
	unsigned int SideMirrorLeft;
	unsigned int SideMirrorRight;
	unsigned int LicensePlateFront;
	unsigned int LicensePlateRear;
	bool SideMirrorsFall;   // Broken mirrors and plates fall off (CarRenderInfoRenderRewrite only)
	bool LicensePlatesFall;
};

struct CategorySection
{
	bool Parts;
	bool Performance;
	bool Visual;
};

struct PartsSection
{
	bool BodyKits;
	bool Spoilers;
	bool Rims;
	bool RimsCustom;
	bool Hoods;
	bool RoofScoops;
	bool Interior;
	bool Roof;
	bool Brakes;
	bool Headlights;
	bool Taillights;
	bool Mirrors;
	int Attachments;
	bool DamageFrontWindow;
	bool DamageBody;
	bool DamageCopLights;
	bool DamageCopSpoiler;
	bool DamageFrontWheel;
	bool DamageLeftBrakelight;
	bool DamageRightBrakelight;
	bool DamageLeftHeadlight;
	bool DamageRightHeadlight;
	bool DamageHood;
	bool DamageBushguard;
	bool DamageFrontBumper;
	bool DamageRightDoor;
	bool DamageRightRearDoor;
	bool DamageTrunk;
	bool DamageRearBumper;
	bool DamageRearLeftWindow;
	bool DamageFrontLeftWindow;
	bool DamageFrontRightWindow;
	bool DamageRearRightWindow;
	bool DamageLeftDoor;
	bool DamageLeftRearDoor;
};

struct PerformanceSection
{
	bool Engine;
	bool Transmission;
	bool Chassis;
	bool Nitrous;
	bool Tires;
	bool Brakes;
	bool Induction;
};

struct VisualSection
{
	bool Paint;
	bool PaintCustom;
	bool Vinyls;
	bool VinylsCustom;
	bool RimPaint;
	bool WindowTint;
	bool Decals;
	bool DecalsWindshield;
	bool DecalsRearWindow;
	bool DecalsLeftDoor;
	bool DecalsRightDoor;
	bool DecalsLeftQuarter;
	bool DecalsRightQuarter;
	bool Numbers;
	bool CustomGauges;
	bool Driver;
	bool LicensePlate;
	bool Tires;
	bool Neon;
};

struct IconsSection
{
	DWORD Parts;
	DWORD PartsBodyKits;
	DWORD PartsSpoilers;
	DWORD PartsSpoilersCF;
	DWORD PartsRims;
	DWORD PartsRimsCustom;
	DWORD PartsHoods;
	DWORD PartsHoodsCF;
	DWORD PartsRoofScoops;
	DWORD PartsRoofScoopsCF;
	DWORD PartsInterior;
	DWORD PartsRoof;
	DWORD PartsBrakes;
	DWORD PartsHeadlights;
	DWORD PartsTaillights;
	DWORD PartsMirrors;
	DWORD PartsAttachments;
	DWORD PartsAttachment0;
	DWORD PartsAttachment1;
	DWORD PartsAttachment2;
	DWORD PartsAttachment3;
	DWORD PartsAttachment4;
	DWORD PartsAttachment5;
	DWORD PartsAttachment6;
	DWORD PartsAttachment7;
	DWORD PartsAttachment8;
	DWORD PartsAttachment9;
	DWORD PartsDamage; // Damage parts sub menu
	DWORD PartsDamageFrontWindow;
	DWORD PartsDamageBody;
	DWORD PartsDamageCopLights;
	DWORD PartsDamageCopSpoiler;
	DWORD PartsDamageFrontWheel;
	DWORD PartsDamageLeftBrakelight;
	DWORD PartsDamageRightBrakelight;
	DWORD PartsDamageLeftHeadlight;
	DWORD PartsDamageRightHeadlight;
	DWORD PartsDamageHood;
	DWORD PartsDamageBushguard;
	DWORD PartsDamageFrontBumper;
	DWORD PartsDamageRightDoor;
	DWORD PartsDamageRightRearDoor;
	DWORD PartsDamageTrunk;
	DWORD PartsDamageRearBumper;
	DWORD PartsDamageRearLeftWindow;
	DWORD PartsDamageFrontLeftWindow;
	DWORD PartsDamageFrontRightWindow;
	DWORD PartsDamageRearRightWindow;
	DWORD PartsDamageLeftDoor;
	DWORD PartsDamageLeftRearDoor;
	DWORD Performance;
	DWORD PerformanceEngine;
	DWORD PerformanceTransmission;
	DWORD PerformanceChassis;
	DWORD PerformanceNitrous;
	DWORD PerformanceTires;
	DWORD PerformanceBrakes;
	DWORD PerformanceTurbo;
	DWORD PerformanceSupercharger;
	DWORD Visual;
	DWORD VisualPaint;
	DWORD VisualVinyls;
	DWORD VisualVinylsCustom;
	DWORD VisualRimPaint;
	DWORD VisualWindowTint;
	DWORD VisualDecals;
	DWORD VisualDecalsWindshield;
	DWORD VisualDecalsWindshield1;
	DWORD VisualDecalsWindshield2;
	DWORD VisualDecalsWindshield3;
	DWORD VisualDecalsWindshield4;
	DWORD VisualDecalsWindshield5;
	DWORD VisualDecalsWindshield6;
	DWORD VisualDecalsWindshield7;
	DWORD VisualDecalsWindshield8;
	DWORD VisualDecalsRearWindow;
	DWORD VisualDecalsRearWindow1;
	DWORD VisualDecalsRearWindow2;
	DWORD VisualDecalsRearWindow3;
	DWORD VisualDecalsRearWindow4;
	DWORD VisualDecalsRearWindow5;
	DWORD VisualDecalsRearWindow6;
	DWORD VisualDecalsRearWindow7;
	DWORD VisualDecalsRearWindow8;
	DWORD VisualDecalsLeftDoor;
	DWORD VisualDecalsLeftDoor1;
	DWORD VisualDecalsLeftDoor2;
	DWORD VisualDecalsLeftDoor3;
	DWORD VisualDecalsLeftDoor4;
	DWORD VisualDecalsLeftDoor5;
	DWORD VisualDecalsLeftDoor6;
	DWORD VisualDecalsRightDoor;
	DWORD VisualDecalsRightDoor1;
	DWORD VisualDecalsRightDoor2;
	DWORD VisualDecalsRightDoor3;
	DWORD VisualDecalsRightDoor4;
	DWORD VisualDecalsRightDoor5;
	DWORD VisualDecalsRightDoor6;
	DWORD VisualDecalsLeftQuarter;
	DWORD VisualDecalsLeftQuarter1;
	DWORD VisualDecalsLeftQuarter2;
	DWORD VisualDecalsLeftQuarter3;
	DWORD VisualDecalsLeftQuarter4;
	DWORD VisualDecalsLeftQuarter5;
	DWORD VisualDecalsLeftQuarter6;
	DWORD VisualDecalsLeftQuarter7;
	DWORD VisualDecalsLeftQuarter8;
	DWORD VisualDecalsRightQuarter;
	DWORD VisualDecalsRightQuarter1;
	DWORD VisualDecalsRightQuarter2;
	DWORD VisualDecalsRightQuarter3;
	DWORD VisualDecalsRightQuarter4;
	DWORD VisualDecalsRightQuarter5;
	DWORD VisualDecalsRightQuarter6;
	DWORD VisualDecalsRightQuarter7;
	DWORD VisualDecalsRightQuarter8;
	DWORD VisualNumbers;
	DWORD VisualCustomGauges;
	DWORD VisualDriver;
	DWORD VisualLicensePlate;
	DWORD VisualTires;
	DWORD VisualNeon;
	DWORD BackroomParts;
	DWORD BackroomPartsBodyKits;
	DWORD BackroomPartsSpoilers;
	DWORD BackroomPartsSpoilersCF;
	DWORD BackroomPartsRims;
	DWORD BackroomPartsHoods;
	DWORD BackroomPartsHoodsCF;
	DWORD BackroomPartsRoofScoops;
	DWORD BackroomPartsRoofScoopsCF;
	DWORD BackroomPerformance;
	DWORD BackroomPerformanceEngine;
	DWORD BackroomPerformanceTransmission;
	DWORD BackroomPerformanceChassis;
	DWORD BackroomPerformanceNitrous;
	DWORD BackroomPerformanceTires;
	DWORD BackroomPerformanceBrakes;
	DWORD BackroomPerformanceTurbo;
	DWORD BackroomPerformanceSupercharger;
	DWORD BackroomVisual;
	DWORD BackroomVisualPaint;
	DWORD BackroomVisualVinyls;
	DWORD BackroomVisualDecals;
	DWORD BackroomVisualCustomGauges;
	DWORD PerformanceEngineStock;
	DWORD PerformanceEngineStreet;
	DWORD PerformanceEngineSuperStreet;
	DWORD PerformanceEngineRace;
	DWORD PerformanceEnginePro;
	DWORD PerformanceEngineSuperPro;
	DWORD PerformanceEngineUltimate;
	DWORD PerformanceEngineJunkman;
	DWORD PerformanceTransmissionStock;
	DWORD PerformanceTransmissionStreet;
	DWORD PerformanceTransmissionSuperStreet;
	DWORD PerformanceTransmissionRace;
	DWORD PerformanceTransmissionPro;
	DWORD PerformanceTransmissionSuperPro;
	DWORD PerformanceTransmissionUltimate;
	DWORD PerformanceTransmissionJunkman;
	DWORD PerformanceChassisStock;
	DWORD PerformanceChassisStreet;
	DWORD PerformanceChassisSuperStreet;
	DWORD PerformanceChassisRace;
	DWORD PerformanceChassisPro;
	DWORD PerformanceChassisSuperPro;
	DWORD PerformanceChassisUltimate;
	DWORD PerformanceChassisJunkman;
	DWORD PerformanceNitrousStock;
	DWORD PerformanceNitrousStreet;
	DWORD PerformanceNitrousSuperStreet;
	DWORD PerformanceNitrousRace;
	DWORD PerformanceNitrousPro;
	DWORD PerformanceNitrousSuperPro;
	DWORD PerformanceNitrousUltimate;
	DWORD PerformanceNitrousJunkman;
	DWORD PerformanceTiresStock;
	DWORD PerformanceTiresStreet;
	DWORD PerformanceTiresSuperStreet;
	DWORD PerformanceTiresRace;
	DWORD PerformanceTiresPro;
	DWORD PerformanceTiresSuperPro;
	DWORD PerformanceTiresUltimate;
	DWORD PerformanceTiresJunkman;
	DWORD PerformanceBrakesStock;
	DWORD PerformanceBrakesStreet;
	DWORD PerformanceBrakesSuperStreet;
	DWORD PerformanceBrakesRace;
	DWORD PerformanceBrakesPro;
	DWORD PerformanceBrakesSuperPro;
	DWORD PerformanceBrakesUltimate;
	DWORD PerformanceBrakesJunkman;
	DWORD PerformanceTurboStock;
	DWORD PerformanceTurboStreet;
	DWORD PerformanceTurboSuperStreet;
	DWORD PerformanceTurboRace;
	DWORD PerformanceTurboPro;
	DWORD PerformanceTurboSuperPro;
	DWORD PerformanceTurboUltimate;
	DWORD PerformanceTurboJunkman;
	DWORD PerformanceSuperchargerStock;
	DWORD PerformanceSuperchargerStreet;
	DWORD PerformanceSuperchargerSuperStreet;
	DWORD PerformanceSuperchargerRace;
	DWORD PerformanceSuperchargerPro;
	DWORD PerformanceSuperchargerSuperPro;
	DWORD PerformanceSuperchargerUltimate;
	DWORD PerformanceSuperchargerJunkman;
	DWORD PerformanceEngineLevel1Item1;
	DWORD PerformanceEngineLevel1Item2;
	DWORD PerformanceEngineLevel1Item3;
	DWORD PerformanceEngineLevel2Item1;
	DWORD PerformanceEngineLevel2Item2;
	DWORD PerformanceEngineLevel2Item3;
	DWORD PerformanceEngineLevel3Item1;
	DWORD PerformanceEngineLevel3Item2;
	DWORD PerformanceEngineLevel3Item3;
	DWORD PerformanceEngineLevel4Item1;
	DWORD PerformanceEngineLevel4Item2;
	DWORD PerformanceEngineLevel4Item3;
	DWORD PerformanceEngineLevel2Item1Rotary;
	DWORD PerformanceEngineLevel4Item1Rotary;
	DWORD PerformanceEngineLevel4Item3Castrol;
	DWORD PerformanceEngineJunkmanItem;
	DWORD PerformanceTransmissionLevel1Item1;
	DWORD PerformanceTransmissionLevel1Item2;
	DWORD PerformanceTransmissionLevel1Item3;
	DWORD PerformanceTransmissionLevel2Item1;
	DWORD PerformanceTransmissionLevel2Item2;
	DWORD PerformanceTransmissionLevel2Item3;
	DWORD PerformanceTransmissionLevel3Item1;
	DWORD PerformanceTransmissionLevel3Item2;
	DWORD PerformanceTransmissionLevel3Item3;
	DWORD PerformanceTransmissionLevel4Item1;
	DWORD PerformanceTransmissionLevel4Item2;
	DWORD PerformanceTransmissionLevel4Item3;
	DWORD PerformanceTransmissionJunkmanItem;
	DWORD PerformanceChassisLevel1Item1;
	DWORD PerformanceChassisLevel1Item2;
	DWORD PerformanceChassisLevel1Item3;
	DWORD PerformanceChassisLevel2Item1;
	DWORD PerformanceChassisLevel2Item2;
	DWORD PerformanceChassisLevel2Item3;
	DWORD PerformanceChassisLevel3Item1;
	DWORD PerformanceChassisLevel3Item2;
	DWORD PerformanceChassisLevel3Item3;
	DWORD PerformanceChassisJunkmanItem;
	DWORD PerformanceNitrousLevel1Item1;
	DWORD PerformanceNitrousLevel1Item2;
	DWORD PerformanceNitrousLevel1Item3;
	DWORD PerformanceNitrousLevel2Item1;
	DWORD PerformanceNitrousLevel2Item2;
	DWORD PerformanceNitrousLevel2Item3;
	DWORD PerformanceNitrousLevel3Item1;
	DWORD PerformanceNitrousLevel3Item2;
	DWORD PerformanceNitrousLevel3Item3;
	DWORD PerformanceNitrousJunkmanItem;
	DWORD PerformanceTiresLevel1Item1;
	DWORD PerformanceTiresLevel1Item2;
	DWORD PerformanceTiresLevel1Item3;
	DWORD PerformanceTiresLevel2Item1;
	DWORD PerformanceTiresLevel2Item2;
	DWORD PerformanceTiresLevel2Item3;
	DWORD PerformanceTiresLevel3Item1;
	DWORD PerformanceTiresLevel3Item2;
	DWORD PerformanceTiresLevel3Item3;
	DWORD PerformanceTiresJunkmanItem;
	DWORD PerformanceBrakesLevel1Item1;
	DWORD PerformanceBrakesLevel1Item2;
	DWORD PerformanceBrakesLevel1Item3;
	DWORD PerformanceBrakesLevel2Item1;
	DWORD PerformanceBrakesLevel2Item2;
	DWORD PerformanceBrakesLevel2Item3;
	DWORD PerformanceBrakesLevel3Item1;
	DWORD PerformanceBrakesLevel3Item2;
	DWORD PerformanceBrakesLevel3Item3;
	DWORD PerformanceBrakesLevel4Item1;
	DWORD PerformanceBrakesLevel4Item2;
	DWORD PerformanceBrakesLevel4Item3;
	DWORD PerformanceBrakesJunkmanItem;
	DWORD PerformanceTurboLevel1Item1;
	DWORD PerformanceTurboLevel1Item2;
	DWORD PerformanceTurboLevel1Item3;
	DWORD PerformanceTurboLevel2Item1;
	DWORD PerformanceTurboLevel2Item2;
	DWORD PerformanceTurboLevel2Item3;
	DWORD PerformanceTurboLevel3Item1;
	DWORD PerformanceTurboLevel3Item2;
	DWORD PerformanceTurboLevel3Item3;
	DWORD PerformanceTurboJunkmanItem;
	DWORD PerformanceSuperchargerLevel1Item1;
	DWORD PerformanceSuperchargerLevel1Item2;
	DWORD PerformanceSuperchargerLevel1Item3;
	DWORD PerformanceSuperchargerLevel2Item1;
	DWORD PerformanceSuperchargerLevel2Item2;
	DWORD PerformanceSuperchargerLevel2Item3;
	DWORD PerformanceSuperchargerLevel3Item1;
	DWORD PerformanceSuperchargerLevel3Item2;
	DWORD PerformanceSuperchargerLevel3Item3;
	DWORD PerformanceSuperchargerJunkmanItem;
};

struct NamesSection
{
	DWORD Parts;
	DWORD PartsBodyKits;
	DWORD PartsSpoilers;
	DWORD PartsRims;
	DWORD PartsRimsBrand;
	DWORD PartsRimsCustom;
	DWORD PartsHoods;
	DWORD PartsRoofScoops;
	DWORD PartsInterior;
	DWORD PartsRoof;
	DWORD PartsBrakes;
	DWORD PartsHeadlights;
	DWORD PartsTaillights;
	DWORD PartsMirrors;
	DWORD PartsAttachments;
	DWORD PartsAttachment0;
	DWORD PartsAttachment1;
	DWORD PartsAttachment2;
	DWORD PartsAttachment3;
	DWORD PartsAttachment4;
	DWORD PartsAttachment5;
	DWORD PartsAttachment6;
	DWORD PartsAttachment7;
	DWORD PartsAttachment8;
	DWORD PartsAttachment9;
	DWORD PartsDamage; // Damage parts sub menu
	DWORD PartsDamageFrontWindow;
	DWORD PartsDamageBody;
	DWORD PartsDamageCopLights;
	DWORD PartsDamageCopSpoiler;
	DWORD PartsDamageFrontWheel;
	DWORD PartsDamageLeftBrakelight;
	DWORD PartsDamageRightBrakelight;
	DWORD PartsDamageLeftHeadlight;
	DWORD PartsDamageRightHeadlight;
	DWORD PartsDamageHood;
	DWORD PartsDamageBushguard;
	DWORD PartsDamageFrontBumper;
	DWORD PartsDamageRightDoor;
	DWORD PartsDamageRightRearDoor;
	DWORD PartsDamageTrunk;
	DWORD PartsDamageRearBumper;
	DWORD PartsDamageRearLeftWindow;
	DWORD PartsDamageFrontLeftWindow;
	DWORD PartsDamageFrontRightWindow;
	DWORD PartsDamageRearRightWindow;
	DWORD PartsDamageLeftDoor;
	DWORD PartsDamageLeftRearDoor;
	DWORD PartsFilterNormal; // Parts filter labels (L1/R1, parts with carbon fibre versions)
	DWORD PartsFilterCarbon;
	DWORD Performance;
	DWORD PerformanceEngine;
	DWORD PerformanceTransmission;
	DWORD PerformanceChassis;
	DWORD PerformanceNitrous;
	DWORD PerformanceTires;
	DWORD PerformanceBrakes;
	DWORD PerformanceTurbo;
	DWORD PerformanceSupercharger;
	DWORD Visual;
	DWORD VisualPaint;
	DWORD VisualPaintCustom;
	DWORD VisualVinyls;
	DWORD VisualVinylsCustom;
	DWORD VisualVinylsGroup;
	DWORD VisualVinylsColor;
	DWORD VisualRimPaint;
	DWORD VisualWindowTint;
	DWORD VisualDecals;
	DWORD VisualDecalsPosition;
	DWORD VisualDecalsLocation;
	DWORD VisualDecalsWindshield;
	DWORD VisualDecalsWindshield1;
	DWORD VisualDecalsWindshield2;
	DWORD VisualDecalsWindshield3;
	DWORD VisualDecalsWindshield4;
	DWORD VisualDecalsWindshield5;
	DWORD VisualDecalsWindshield6;
	DWORD VisualDecalsWindshield7;
	DWORD VisualDecalsWindshield8;
	DWORD VisualDecalsRearWindow;
	DWORD VisualDecalsRearWindow1;
	DWORD VisualDecalsRearWindow2;
	DWORD VisualDecalsRearWindow3;
	DWORD VisualDecalsRearWindow4;
	DWORD VisualDecalsRearWindow5;
	DWORD VisualDecalsRearWindow6;
	DWORD VisualDecalsRearWindow7;
	DWORD VisualDecalsRearWindow8;
	DWORD VisualDecalsLeftDoor;
	DWORD VisualDecalsLeftDoor1;
	DWORD VisualDecalsLeftDoor2;
	DWORD VisualDecalsLeftDoor3;
	DWORD VisualDecalsLeftDoor4;
	DWORD VisualDecalsLeftDoor5;
	DWORD VisualDecalsLeftDoor6;
	DWORD VisualDecalsRightDoor;
	DWORD VisualDecalsRightDoor1;
	DWORD VisualDecalsRightDoor2;
	DWORD VisualDecalsRightDoor3;
	DWORD VisualDecalsRightDoor4;
	DWORD VisualDecalsRightDoor5;
	DWORD VisualDecalsRightDoor6;
	DWORD VisualDecalsLeftQuarter;
	DWORD VisualDecalsLeftQuarter1;
	DWORD VisualDecalsLeftQuarter2;
	DWORD VisualDecalsLeftQuarter3;
	DWORD VisualDecalsLeftQuarter4;
	DWORD VisualDecalsLeftQuarter5;
	DWORD VisualDecalsLeftQuarter6;
	DWORD VisualDecalsLeftQuarter7;
	DWORD VisualDecalsLeftQuarter8;
	DWORD VisualDecalsRightQuarter;
	DWORD VisualDecalsRightQuarter1;
	DWORD VisualDecalsRightQuarter2;
	DWORD VisualDecalsRightQuarter3;
	DWORD VisualDecalsRightQuarter4;
	DWORD VisualDecalsRightQuarter5;
	DWORD VisualDecalsRightQuarter6;
	DWORD VisualDecalsRightQuarter7;
	DWORD VisualDecalsRightQuarter8;
	DWORD VisualNumbers;
	DWORD VisualCustomGauges;
	DWORD VisualDriver;
	DWORD VisualLicensePlate;
	DWORD VisualTires;
	DWORD VisualNeon;
	DWORD BackroomParts;
	DWORD BackroomPerformance;
	DWORD BackroomVisual;
	DWORD PerformanceEngineStock;
	DWORD PerformanceEngineStreet;
	DWORD PerformanceEngineSuperStreet;
	DWORD PerformanceEngineRace;
	DWORD PerformanceEnginePro;
	DWORD PerformanceEngineSuperPro;
	DWORD PerformanceEngineUltimate;
	DWORD PerformanceEngineJunkman;
	DWORD PerformanceTransmissionStock;
	DWORD PerformanceTransmissionStreet;
	DWORD PerformanceTransmissionSuperStreet;
	DWORD PerformanceTransmissionRace;
	DWORD PerformanceTransmissionPro;
	DWORD PerformanceTransmissionSuperPro;
	DWORD PerformanceTransmissionUltimate;
	DWORD PerformanceTransmissionJunkman;
	DWORD PerformanceChassisStock;
	DWORD PerformanceChassisStreet;
	DWORD PerformanceChassisSuperStreet;
	DWORD PerformanceChassisRace;
	DWORD PerformanceChassisPro;
	DWORD PerformanceChassisSuperPro;
	DWORD PerformanceChassisUltimate;
	DWORD PerformanceChassisJunkman;
	DWORD PerformanceNitrousStock;
	DWORD PerformanceNitrousStreet;
	DWORD PerformanceNitrousSuperStreet;
	DWORD PerformanceNitrousRace;
	DWORD PerformanceNitrousPro;
	DWORD PerformanceNitrousSuperPro;
	DWORD PerformanceNitrousUltimate;
	DWORD PerformanceNitrousJunkman;
	DWORD PerformanceTiresStock;
	DWORD PerformanceTiresStreet;
	DWORD PerformanceTiresSuperStreet;
	DWORD PerformanceTiresRace;
	DWORD PerformanceTiresPro;
	DWORD PerformanceTiresSuperPro;
	DWORD PerformanceTiresUltimate;
	DWORD PerformanceTiresJunkman;
	DWORD PerformanceBrakesStock;
	DWORD PerformanceBrakesStreet;
	DWORD PerformanceBrakesSuperStreet;
	DWORD PerformanceBrakesRace;
	DWORD PerformanceBrakesPro;
	DWORD PerformanceBrakesSuperPro;
	DWORD PerformanceBrakesUltimate;
	DWORD PerformanceBrakesJunkman;
	DWORD PerformanceTurboStock;
	DWORD PerformanceTurboStreet;
	DWORD PerformanceTurboSuperStreet;
	DWORD PerformanceTurboRace;
	DWORD PerformanceTurboPro;
	DWORD PerformanceTurboSuperPro;
	DWORD PerformanceTurboUltimate;
	DWORD PerformanceTurboJunkman;
	DWORD PerformanceSuperchargerStock;
	DWORD PerformanceSuperchargerStreet;
	DWORD PerformanceSuperchargerSuperStreet;
	DWORD PerformanceSuperchargerRace;
	DWORD PerformanceSuperchargerPro;
	DWORD PerformanceSuperchargerSuperPro;
	DWORD PerformanceSuperchargerUltimate;
	DWORD PerformanceSuperchargerJunkman;
	DWORD PerformanceEngineLevel1Item1;
	DWORD PerformanceEngineLevel1Item2;
	DWORD PerformanceEngineLevel1Item3;
	DWORD PerformanceEngineLevel2Item1;
	DWORD PerformanceEngineLevel2Item2;
	DWORD PerformanceEngineLevel2Item3;
	DWORD PerformanceEngineLevel3Item1;
	DWORD PerformanceEngineLevel3Item2;
	DWORD PerformanceEngineLevel3Item3;
	DWORD PerformanceEngineLevel4Item1;
	DWORD PerformanceEngineLevel4Item2;
	DWORD PerformanceEngineLevel4Item3;
	DWORD PerformanceEngineLevel2Item1Rotary;
	DWORD PerformanceEngineLevel4Item1Rotary;
	DWORD PerformanceEngineLevel4Item3Castrol;
	DWORD PerformanceEngineJunkmanItem;
	DWORD PerformanceTransmissionLevel1Item1;
	DWORD PerformanceTransmissionLevel1Item2;
	DWORD PerformanceTransmissionLevel1Item3;
	DWORD PerformanceTransmissionLevel2Item1;
	DWORD PerformanceTransmissionLevel2Item2;
	DWORD PerformanceTransmissionLevel2Item3;
	DWORD PerformanceTransmissionLevel3Item1;
	DWORD PerformanceTransmissionLevel3Item2;
	DWORD PerformanceTransmissionLevel3Item3;
	DWORD PerformanceTransmissionLevel4Item1;
	DWORD PerformanceTransmissionLevel4Item2;
	DWORD PerformanceTransmissionLevel4Item3;
	DWORD PerformanceTransmissionJunkmanItem;
	DWORD PerformanceChassisLevel1Item1;
	DWORD PerformanceChassisLevel1Item2;
	DWORD PerformanceChassisLevel1Item3;
	DWORD PerformanceChassisLevel2Item1;
	DWORD PerformanceChassisLevel2Item2;
	DWORD PerformanceChassisLevel2Item3;
	DWORD PerformanceChassisLevel3Item1;
	DWORD PerformanceChassisLevel3Item2;
	DWORD PerformanceChassisLevel3Item3;
	DWORD PerformanceChassisJunkmanItem;
	DWORD PerformanceNitrousLevel1Item1;
	DWORD PerformanceNitrousLevel1Item2;
	DWORD PerformanceNitrousLevel1Item3;
	DWORD PerformanceNitrousLevel2Item1;
	DWORD PerformanceNitrousLevel2Item2;
	DWORD PerformanceNitrousLevel2Item3;
	DWORD PerformanceNitrousLevel3Item1;
	DWORD PerformanceNitrousLevel3Item2;
	DWORD PerformanceNitrousLevel3Item3;
	DWORD PerformanceNitrousJunkmanItem;
	DWORD PerformanceTiresLevel1Item1;
	DWORD PerformanceTiresLevel1Item2;
	DWORD PerformanceTiresLevel1Item3;
	DWORD PerformanceTiresLevel2Item1;
	DWORD PerformanceTiresLevel2Item2;
	DWORD PerformanceTiresLevel2Item3;
	DWORD PerformanceTiresLevel3Item1;
	DWORD PerformanceTiresLevel3Item2;
	DWORD PerformanceTiresLevel3Item3;
	DWORD PerformanceTiresJunkmanItem;
	DWORD PerformanceBrakesLevel1Item1;
	DWORD PerformanceBrakesLevel1Item2;
	DWORD PerformanceBrakesLevel1Item3;
	DWORD PerformanceBrakesLevel2Item1;
	DWORD PerformanceBrakesLevel2Item2;
	DWORD PerformanceBrakesLevel2Item3;
	DWORD PerformanceBrakesLevel3Item1;
	DWORD PerformanceBrakesLevel3Item2;
	DWORD PerformanceBrakesLevel3Item3;
	DWORD PerformanceBrakesLevel4Item1;
	DWORD PerformanceBrakesLevel4Item2;
	DWORD PerformanceBrakesLevel4Item3;
	DWORD PerformanceBrakesJunkmanItem;
	DWORD PerformanceTurboLevel1Item1;
	DWORD PerformanceTurboLevel1Item2;
	DWORD PerformanceTurboLevel1Item3;
	DWORD PerformanceTurboLevel2Item1;
	DWORD PerformanceTurboLevel2Item2;
	DWORD PerformanceTurboLevel2Item3;
	DWORD PerformanceTurboLevel3Item1;
	DWORD PerformanceTurboLevel3Item2;
	DWORD PerformanceTurboLevel3Item3;
	DWORD PerformanceTurboJunkmanItem;
	DWORD PerformanceSuperchargerLevel1Item1;
	DWORD PerformanceSuperchargerLevel1Item2;
	DWORD PerformanceSuperchargerLevel1Item3;
	DWORD PerformanceSuperchargerLevel2Item1;
	DWORD PerformanceSuperchargerLevel2Item2;
	DWORD PerformanceSuperchargerLevel2Item3;
	DWORD PerformanceSuperchargerLevel3Item1;
	DWORD PerformanceSuperchargerLevel3Item2;
	DWORD PerformanceSuperchargerLevel3Item3;
	DWORD PerformanceSuperchargerJunkmanItem;
};

struct CamerasSection
{
	DWORD PartsBodyKits;
	DWORD PartsSpoilers;
	DWORD PartsRims;
	DWORD PartsRimsBrand;
	DWORD PartsRimsBrandRear;
	DWORD PartsRimsBrandAll;
	DWORD PartsHoods;
	DWORD PartsRoofScoops;
	DWORD PartsInterior;
	DWORD PartsRoof;
	DWORD PartsBrakes;
	DWORD PartsHeadlights;
	DWORD PartsTaillights;
	DWORD PartsMirrors;
	DWORD PartsAttachments;
	DWORD PartsAttachment0;
	DWORD PartsAttachment1;
	DWORD PartsAttachment2;
	DWORD PartsAttachment3;
	DWORD PartsAttachment4;
	DWORD PartsAttachment5;
	DWORD PartsAttachment6;
	DWORD PartsAttachment7;
	DWORD PartsAttachment8;
	DWORD PartsAttachment9;
	DWORD PartsDamage; // Damage parts sub menu
	DWORD PartsDamageFrontWindow;
	DWORD PartsDamageBody;
	DWORD PartsDamageCopLights;
	DWORD PartsDamageCopSpoiler;
	DWORD PartsDamageFrontWheel;
	DWORD PartsDamageLeftBrakelight;
	DWORD PartsDamageRightBrakelight;
	DWORD PartsDamageLeftHeadlight;
	DWORD PartsDamageRightHeadlight;
	DWORD PartsDamageHood;
	DWORD PartsDamageBushguard;
	DWORD PartsDamageFrontBumper;
	DWORD PartsDamageRightDoor;
	DWORD PartsDamageRightRearDoor;
	DWORD PartsDamageTrunk;
	DWORD PartsDamageRearBumper;
	DWORD PartsDamageRearLeftWindow;
	DWORD PartsDamageFrontLeftWindow;
	DWORD PartsDamageFrontRightWindow;
	DWORD PartsDamageRearRightWindow;
	DWORD PartsDamageLeftDoor;
	DWORD PartsDamageLeftRearDoor;
	DWORD VisualPaint;
	DWORD VisualVinyls;
	DWORD VisualVinylsGroup;
	DWORD VisualRimPaint;
	DWORD VisualRimPaintRear;
	DWORD VisualRimPaintAll;
	DWORD VisualWindowTint;
	DWORD VisualDecals;
	DWORD VisualDecalsWindshield;
	DWORD VisualDecalsWindshield1;
	DWORD VisualDecalsWindshield2;
	DWORD VisualDecalsWindshield3;
	DWORD VisualDecalsWindshield4;
	DWORD VisualDecalsWindshield5;
	DWORD VisualDecalsWindshield6;
	DWORD VisualDecalsWindshield7;
	DWORD VisualDecalsWindshield8;
	DWORD VisualDecalsRearWindow;
	DWORD VisualDecalsRearWindow1;
	DWORD VisualDecalsRearWindow2;
	DWORD VisualDecalsRearWindow3;
	DWORD VisualDecalsRearWindow4;
	DWORD VisualDecalsRearWindow5;
	DWORD VisualDecalsRearWindow6;
	DWORD VisualDecalsRearWindow7;
	DWORD VisualDecalsRearWindow8;
	DWORD VisualDecalsLeftDoor;
	DWORD VisualDecalsLeftDoor1;
	DWORD VisualDecalsLeftDoor2;
	DWORD VisualDecalsLeftDoor3;
	DWORD VisualDecalsLeftDoor4;
	DWORD VisualDecalsLeftDoor5;
	DWORD VisualDecalsLeftDoor6;
	DWORD VisualDecalsRightDoor;
	DWORD VisualDecalsRightDoor1;
	DWORD VisualDecalsRightDoor2;
	DWORD VisualDecalsRightDoor3;
	DWORD VisualDecalsRightDoor4;
	DWORD VisualDecalsRightDoor5;
	DWORD VisualDecalsRightDoor6;
	DWORD VisualDecalsLeftQuarter;
	DWORD VisualDecalsLeftQuarter1;
	DWORD VisualDecalsLeftQuarter2;
	DWORD VisualDecalsLeftQuarter3;
	DWORD VisualDecalsLeftQuarter4;
	DWORD VisualDecalsLeftQuarter5;
	DWORD VisualDecalsLeftQuarter6;
	DWORD VisualDecalsLeftQuarter7;
	DWORD VisualDecalsLeftQuarter8;
	DWORD VisualDecalsRightQuarter;
	DWORD VisualDecalsRightQuarter1;
	DWORD VisualDecalsRightQuarter2;
	DWORD VisualDecalsRightQuarter3;
	DWORD VisualDecalsRightQuarter4;
	DWORD VisualDecalsRightQuarter5;
	DWORD VisualDecalsRightQuarter6;
	DWORD VisualDecalsRightQuarter7;
	DWORD VisualDecalsRightQuarter8;
	DWORD VisualNumbers;
	DWORD VisualCustomGauges;
	DWORD VisualDriver;
	DWORD VisualLicensePlate;
	DWORD VisualTires;
	DWORD VisualNeon;
};

struct StockPartsSection
{
	bool CustomStockParts;
	DWORD Parts[NumCarSlots];
};

struct RandomPartsSection
{
	int ForceCustomizationLevel;
	int CustomRandomParts;
	int RandomRearRimProbability;
	int NumbersProbability;
	bool MatchSideDecals;
	bool RandomizeInTraffic;
	bool Parts[NumCarSlots];
};

struct FECoolingSection
{
	float BodyKits;
	float Spoilers;
	float Rims;
	float Hoods;
	float RoofScoops;
	float Interior;
	float Roof;
	float Brakes;
	float Headlights;
	float Taillights;
	float Mirrors;
	float Attachment0;
	float Attachment1;
	float Attachment2;
	float Attachment3;
	float Attachment4;
	float Attachment5;
	float Attachment6;
	float Attachment7;
	float Attachment8;
	float Attachment9;
	float Paint;
	float Vinyls;
	float RimPaint;
	float WindowTint;
	float Decals;
	float Driver;
	float LicensePlate;
	float Tires;
	float Neon;
};

struct CarConfig
{
	CarTypeInfo* pCarTypeInfo;
	MainSection Main;
	TextureSection Textures;
	CarRenderInfoSection CarRenderInfo;
	EffectsSection Effects;
	CategorySection Category;
	PartsSection Parts;
	PerformanceSection Performance;
	VisualSection Visual;
	IconsSection Icons;
	NamesSection Names;
	CamerasSection Cameras;
	StockPartsSection StockParts;
	RandomPartsSection RandomParts;
	FECoolingSection FECooling;
};

CarConfig DefaultCarConfig;
struct CarConfigList : std::vector<CarConfig>
{
	template <class T>
	CarConfig& operator[](T CarTypeID)
	{
		size_t Index = (size_t)CarTypeID; // a negative id becomes a huge one

		return Index < size() ? std::vector<CarConfig>::operator[](Index) : DefaultCarConfig;
	}

	CarConfigList& operator=(std::vector<CarConfig>&& Other)
	{
		std::vector<CarConfig>::operator=(std::move(Other));
		return *this;
	}
};

CarConfigList CarConfigs;

// Damage part menus ([CarRenderInfo] UseDamageSlotsForCustomization), one per damage slot from CARSLOTID_DAMAGE_FRONT_WINDOW.
// [Parts] Damage<Slot> enables them, [Icons], [Names] and [Cameras] PartsDamage<Slot> set them up. An empty camera is the closest regular part menu's (FindScreenCameraInfo).
bool IsDamagePartMenu(int MenuID)
{
	return MenuID >= MenuID::Customize_Parts_DamageFirst && MenuID <= MenuID::Customize_Parts_DamageLast;
}

bool CarConfig_HasDamagePartMenus(CarConfig& TheCarConfig)
{
	if (!TheCarConfig.CarRenderInfo.UseDamageSlotsForCustomization) return false;

	PartsSection& Parts = TheCarConfig.Parts;
	return Parts.DamageFrontWindow
		|| Parts.DamageBody
		|| Parts.DamageCopLights
		|| Parts.DamageCopSpoiler
		|| Parts.DamageFrontWheel
		|| Parts.DamageLeftBrakelight
		|| Parts.DamageRightBrakelight
		|| Parts.DamageLeftHeadlight
		|| Parts.DamageRightHeadlight
		|| Parts.DamageHood
		|| Parts.DamageBushguard
		|| Parts.DamageFrontBumper
		|| Parts.DamageRightDoor
		|| Parts.DamageRightRearDoor
		|| Parts.DamageTrunk
		|| Parts.DamageRearBumper
		|| Parts.DamageRearLeftWindow
		|| Parts.DamageFrontLeftWindow
		|| Parts.DamageFrontRightWindow
		|| Parts.DamageRearRightWindow
		|| Parts.DamageLeftDoor
		|| Parts.DamageLeftRearDoor;
}

bool HasDamagePartMenus(int CarTypeID)
{
	return CarConfig_HasDamagePartMenus(CarConfigs[CarTypeID]);
}

// _FNGFixes.ini
struct Child
{
	char Prefix[64];
};

struct FNGFix
{
	char FNGName[64];
	char ObjectPrefix[64];
	int NumberOfObjects;
	std::vector<Child> Children;
};

std::vector<FNGFix> FNGFixes;

// _CopDestroyedStrings.ini
struct CopDestroyedString
{
	DWORD PVehicle;
	DWORD StringHash;
};

std::vector<CopDestroyedString> CopDestroyedStrings;

// _BonusCars.ini
struct BonusCar
{
	char PresetName[32];
	DWORD CarRecordID;
	DWORD Category;
	bool CEOnly;
	int UnlockConditionType;
	int Blacklist;
	DWORD UnlockConditionStringHash;
};

BonusCar DefaultBonusCar;
std::vector<BonusCar> BonusCars;

// _RimBrands.ini
struct RimBrand
{
	DWORD BrandNameHash;
	DWORD StringHash;
	DWORD TextureHash;
	bool NoRimSize;
	char BrandName[32];
};

std::vector<RimBrand> RimBrands;

// _VinylGroups.ini
struct VinylGroup
{
	int Index;
	DWORD StringHash;
	DWORD TextureHash;
	bool UseAltCamera;
};

std::vector<VinylGroup> VinylGroups;

// _PaintGroups.ini
struct PaintGroup
{
	DWORD BrandNameHash;
	DWORD StringHash;
	bool AvailableForBody;
	bool AvailableForRims;
	bool AvailableForVinyl;
};

std::vector<PaintGroup> PaintGroups;
int RimPaintStockGroupID = -1; // Rim paint "Stock" group (LoadPaintGroups), -1 if the list was full

int AvailablePaintGroups[MaximumPaintBrandCount];

SelectablePart* Showcase_FromColor[MaximumPaintBrandCount]; // 0x9B9E3C (only has 3 spaces)
DWORD SelectedPaints[MaximumPaintBrandCount]; // CustomizePaint[112]
SelectablePart* SelectedPaintParts[MaximumPaintBrandCount]; // CustomizePaint[181]

float CarSelectTireSteerAngle_Backup;

std::filesystem::path CurrentWorkingDirectory;

DWORD ColorHashes[3][4] = {
	{0x0000D99A, 0x02DDC8F0, 0x00136707, 0x026E1AC5}, // RED, GREEN, BLUE, ALPHA
	{0x001C0D0C, 0x5E96E722, 0x02804819, 0x50317397}, // RED2, GREEN2, BLUE2, ALPHA2
	{0x368A1A6A, 0x00BA7DC0, 0x07C4C1D7, 0x004ACF95} // DISPRED, DISPGREEN, DISPBLUE, DISPALPHA
};