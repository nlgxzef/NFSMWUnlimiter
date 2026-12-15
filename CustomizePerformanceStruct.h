#pragma once

#pragma pack(push, 1)

struct CustomizePerformance : CustomizationScreen
{
	FEString* DescLines[3]; // 0x01BC
	FEImage* DescBullets[3]; // 0x01C8
	TwoStageSlider AccelSlider; // 0x01D4
	TwoStageSlider HandlingSlider; // 0x0218
	TwoStageSlider TopSpeedSlider; // 0x025C
};
static_assert(sizeof(CustomizePerformance) == 0x2A0, "CustomizePerformance size");
static_assert(offsetof(CustomizePerformance, DescLines) == 0x1BC, "CustomizePerformance::DescLines");
static_assert(offsetof(CustomizePerformance, DescBullets) == 0x1C8, "CustomizePerformance::DescBullets");
static_assert(offsetof(CustomizePerformance, AccelSlider) == 0x1D4, "CustomizePerformance::AccelSlider");
static_assert(offsetof(CustomizePerformance, HandlingSlider) == 0x218, "CustomizePerformance::HandlingSlider");
static_assert(offsetof(CustomizePerformance, TopSpeedSlider) == 0x25C, "CustomizePerformance::TopSpeedSlider");

#pragma pack(pop)
