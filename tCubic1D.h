#pragma once

#pragma pack(push, 1)

struct tCubic1D
{
	float Val; // 0x0000
	float dVal; // 0x0004
	float ValDesired; // 0x0008
	float dValDesired; // 0x000C
	float Coeff[4]; // 0x0010
	float time; // 0x0020
	float duration; // 0x0024
	short state; // 0x0028
	short flags; // 0x002A
};
static_assert(sizeof(tCubic1D) == 0x2C, "tCubic1D size");
static_assert(offsetof(tCubic1D, Val) == 0x0, "tCubic1D::Val");
static_assert(offsetof(tCubic1D, dVal) == 0x4, "tCubic1D::dVal");
static_assert(offsetof(tCubic1D, ValDesired) == 0x8, "tCubic1D::ValDesired");
static_assert(offsetof(tCubic1D, dValDesired) == 0xC, "tCubic1D::dValDesired");
static_assert(offsetof(tCubic1D, Coeff) == 0x10, "tCubic1D::Coeff");
static_assert(offsetof(tCubic1D, time) == 0x20, "tCubic1D::time");
static_assert(offsetof(tCubic1D, duration) == 0x24, "tCubic1D::duration");
static_assert(offsetof(tCubic1D, state) == 0x28, "tCubic1D::state");
static_assert(offsetof(tCubic1D, flags) == 0x2A, "tCubic1D::flags");

#pragma pack(pop)
