#pragma once

#include "Physics.h"

struct SelectablePart;
struct CarPart;

typedef void(__thiscall* SelectablePart_dtor_t)(SelectablePart* that, BYTE b);
SelectablePart_dtor_t SelectablePart_dtor = (SelectablePart_dtor_t)0x7A9F00;

struct SelectablePart : bTNode<SelectablePart>
{
	CarPart* ThePart;
	int CarSlotID;
	unsigned int UpgradeLevel;
	Physics_Upgrades_Type PhysicsType;
	bool PerformancePkg;
	eCustomizePartState PartState;
	int Price;
	bool JunkmanPart;

	virtual ~SelectablePart()
	{
		SelectablePart_dtor(this, 0);
	}
};
static_assert(sizeof(SelectablePart) == 0x2C, "SelectablePart size");
static_assert(offsetof(SelectablePart, Next) == 0x4, "SelectablePart::Next");
static_assert(offsetof(SelectablePart, Prev) == 0x8, "SelectablePart::Prev");
static_assert(offsetof(SelectablePart, ThePart) == 0xC, "SelectablePart::ThePart");
static_assert(offsetof(SelectablePart, CarSlotID) == 0x10, "SelectablePart::CarSlotID");
static_assert(offsetof(SelectablePart, UpgradeLevel) == 0x14, "SelectablePart::UpgradeLevel");
static_assert(offsetof(SelectablePart, PhysicsType) == 0x18, "SelectablePart::PhysicsType");
static_assert(offsetof(SelectablePart, PerformancePkg) == 0x1C, "SelectablePart::PerformancePkg");
static_assert(offsetof(SelectablePart, PartState) == 0x20, "SelectablePart::PartState");
static_assert(offsetof(SelectablePart, Price) == 0x24, "SelectablePart::Price");
static_assert(offsetof(SelectablePart, JunkmanPart) == 0x28, "SelectablePart::JunkmanPart");
