#pragma once

#pragma pack(push, 1)

struct FEGeometryModels
{
	unsigned int mModelCastsShadowMapFlags; // 0x0000
	unsigned int mModelCurrGenOnly; // 0x0004
	unsigned int mModelNextGenOnly; // 0x0008
	int mNumModels; // 0x000C
	eModel* mModels; // 0x0010
};
static_assert(sizeof(FEGeometryModels) == 0x14, "FEGeometryModels size");
static_assert(offsetof(FEGeometryModels, mModelCastsShadowMapFlags) == 0x0, "FEGeometryModels::mModelCastsShadowMapFlags");
static_assert(offsetof(FEGeometryModels, mModelCurrGenOnly) == 0x4, "FEGeometryModels::mModelCurrGenOnly");
static_assert(offsetof(FEGeometryModels, mModelNextGenOnly) == 0x8, "FEGeometryModels::mModelNextGenOnly");
static_assert(offsetof(FEGeometryModels, mNumModels) == 0xC, "FEGeometryModels::mNumModels");
static_assert(offsetof(FEGeometryModels, mModels) == 0x10, "FEGeometryModels::mModels");

struct GarageMainScreen : MenuScreen
{
	GarageCarLoader* TheGarageCarLoader; // 0x002C
	int LoadingReason; // 0x0030 eSetRideInfoReasons
	FrontEndRenderingCar* RenderingCar; // 0x0034
	FEGeometryModels mGeometryModels; // 0x0038
	SelectCarCameraMover* pCameraMover; // 0x004C
	int Player; // 0x0050
	int CarState; // 0x0054
	bool CameraPushRequested; // 0x0058
	char _pad059[0x3];
	unsigned int DesiredCamKey; // 0x005C
	ActionQueue* mActionQ[1]; // 0x0060
	FEString* pCarName; // 0x0064
	FEString* pPlayerName; // 0x0068
	int HideEntireScreen; // 0x006C
	int ViewID; // 0x0070
	unsigned int mScreenKeyCamIsSetTo; // 0x0074
	bool bUserRotate; // 0x0078
	char _pad079[0x3];
	float mOrbitV; // 0x007C
	float mOrbitH; // 0x0080
	float mZoom; // 0x0084
	int mCustomizationCategory; // 0x0088
};
static_assert(sizeof(GarageMainScreen) == 0x8C, "GarageMainScreen size");
static_assert(offsetof(GarageMainScreen, TheGarageCarLoader) == 0x2C, "GarageMainScreen::TheGarageCarLoader");
static_assert(offsetof(GarageMainScreen, LoadingReason) == 0x30, "GarageMainScreen::LoadingReason");
static_assert(offsetof(GarageMainScreen, RenderingCar) == 0x34, "GarageMainScreen::RenderingCar");
static_assert(offsetof(GarageMainScreen, mGeometryModels) == 0x38, "GarageMainScreen::mGeometryModels");
static_assert(offsetof(GarageMainScreen, pCameraMover) == 0x4C, "GarageMainScreen::pCameraMover");
static_assert(offsetof(GarageMainScreen, Player) == 0x50, "GarageMainScreen::Player");
static_assert(offsetof(GarageMainScreen, CarState) == 0x54, "GarageMainScreen::CarState");
static_assert(offsetof(GarageMainScreen, CameraPushRequested) == 0x58, "GarageMainScreen::CameraPushRequested");
static_assert(offsetof(GarageMainScreen, DesiredCamKey) == 0x5C, "GarageMainScreen::DesiredCamKey");
static_assert(offsetof(GarageMainScreen, mActionQ) == 0x60, "GarageMainScreen::mActionQ");
static_assert(offsetof(GarageMainScreen, pCarName) == 0x64, "GarageMainScreen::pCarName");
static_assert(offsetof(GarageMainScreen, pPlayerName) == 0x68, "GarageMainScreen::pPlayerName");
static_assert(offsetof(GarageMainScreen, HideEntireScreen) == 0x6C, "GarageMainScreen::HideEntireScreen");
static_assert(offsetof(GarageMainScreen, ViewID) == 0x70, "GarageMainScreen::ViewID");
static_assert(offsetof(GarageMainScreen, mScreenKeyCamIsSetTo) == 0x74, "GarageMainScreen::mScreenKeyCamIsSetTo");
static_assert(offsetof(GarageMainScreen, bUserRotate) == 0x78, "GarageMainScreen::bUserRotate");
static_assert(offsetof(GarageMainScreen, mOrbitV) == 0x7C, "GarageMainScreen::mOrbitV");
static_assert(offsetof(GarageMainScreen, mOrbitH) == 0x80, "GarageMainScreen::mOrbitH");
static_assert(offsetof(GarageMainScreen, mZoom) == 0x84, "GarageMainScreen::mZoom");
static_assert(offsetof(GarageMainScreen, mCustomizationCategory) == 0x88, "GarageMainScreen::mCustomizationCategory");

#pragma pack(pop)
