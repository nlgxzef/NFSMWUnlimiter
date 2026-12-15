#pragma once

#pragma pack(push, 1)

struct FEShoppingCartItem : FEStatWidget
{
	FEImage* pCheckIcon; // 0x004C
	FEString* pTradeInPrice; // 0x0050
	ShoppingCartItem* TheItem; // 0x0054
};
static_assert(sizeof(FEShoppingCartItem) == 0x58, "FEShoppingCartItem size");
static_assert(offsetof(FEShoppingCartItem, pCheckIcon) == 0x4C, "FEShoppingCartItem::pCheckIcon");
static_assert(offsetof(FEShoppingCartItem, pTradeInPrice) == 0x50, "FEShoppingCartItem::pTradeInPrice");
static_assert(offsetof(FEShoppingCartItem, TheItem) == 0x54, "FEShoppingCartItem::TheItem");

#pragma pack(pop)
