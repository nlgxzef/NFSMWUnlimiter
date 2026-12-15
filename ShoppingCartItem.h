#pragma once

#pragma pack(push, 1)

struct ShoppingCartItem : bTNode<ShoppingCartItem>
{
	SelectablePart* ToBuy; // 0x000C
	SelectablePart* TradeIn; // 0x0010
	bool bActive; // 0x0014
	char _pad015[0x3];

	virtual ~ShoppingCartItem() {}
};
static_assert(sizeof(ShoppingCartItem) == 0x18, "ShoppingCartItem size");
static_assert(offsetof(ShoppingCartItem, ToBuy) == 0xC, "ShoppingCartItem::ToBuy");
static_assert(offsetof(ShoppingCartItem, TradeIn) == 0x10, "ShoppingCartItem::TradeIn");
static_assert(offsetof(ShoppingCartItem, bActive) == 0x14, "ShoppingCartItem::bActive");

#pragma pack(pop)
