#pragma once

#pragma pack(push, 1)

struct CarCustomizeManager
{
	int EntryPoint; // 0x0000 eCustomizeEntryPoint
	FECarRecord* TuningCar; // 0x0004
	Attrib_Gen_pvehicle ThePVehicle; // 0x0008
	char PreviewRecord[0x198]; // 0x001C FECustomizationRecord
	bTList<ShoppingCartItem> ShoppingCart; // 0x01B4
	int NumPartsInCart; // 0x01BC
	SelectablePart* TheTempColoredPart; // 0x01C0

	FECustomizationRecord* GetPreviewRecord() { return (FECustomizationRecord*)PreviewRecord; }
};
static_assert(sizeof(CarCustomizeManager) == 0x1C4, "CarCustomizeManager size");
static_assert(offsetof(CarCustomizeManager, EntryPoint) == 0x0, "CarCustomizeManager::EntryPoint");
static_assert(offsetof(CarCustomizeManager, TuningCar) == 0x4, "CarCustomizeManager::TuningCar");
static_assert(offsetof(CarCustomizeManager, ThePVehicle) == 0x8, "CarCustomizeManager::ThePVehicle");
static_assert(offsetof(CarCustomizeManager, PreviewRecord) == 0x1C, "CarCustomizeManager::PreviewRecord");
static_assert(offsetof(CarCustomizeManager, ShoppingCart) == 0x1B4, "CarCustomizeManager::ShoppingCart");
static_assert(offsetof(CarCustomizeManager, NumPartsInCart) == 0x1BC, "CarCustomizeManager::NumPartsInCart");
static_assert(offsetof(CarCustomizeManager, TheTempColoredPart) == 0x1C0, "CarCustomizeManager::TheTempColoredPart");

#pragma pack(pop)
