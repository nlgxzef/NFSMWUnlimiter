#pragma once

#pragma pack(push, 1)

struct CustomizeShoppingCart : UIWidgetMenu
{
	CustomizeMeter HeatMeter; // 0x0124
};
static_assert(sizeof(CustomizeShoppingCart) == 0x174, "CustomizeShoppingCart size");
static_assert(offsetof(CustomizeShoppingCart, HeatMeter) == 0x124, "CustomizeShoppingCart::HeatMeter");

#pragma pack(pop)
