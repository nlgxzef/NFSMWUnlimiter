#pragma once

#pragma pack(push, 1)

struct Timer
{
	int PackedTime; // 0x0000
};
static_assert(sizeof(Timer) == 0x4, "Timer size");
static_assert(offsetof(Timer, PackedTime) == 0x0, "Timer::PackedTime");

#pragma pack(pop)
