#pragma once

#include "stdafx.h"
#include "stdio.h"

#include "bMatrix.h"
#include "VehicleRenderConnStruct.h"

#pragma pack(push, 1)

// HeliRenderConn (PC 0x1C0)
struct HeliRenderConn : VehicleRenderConn
{
	bMatrix4 mMatrices[4];                          // 0x0070
	bMatrix4 mGeomMatrix;                           // 0x0170
	unsigned int mLastRenderFrame;                  // 0x01B0
	unsigned int mLastVisibleFrame;                 // 0x01B4
	float mDistanceToView;                          // 0x01B8
	float mShadowScale;                             // 0x01BC
};

#pragma pack(pop)

static_assert(offsetof(HeliRenderConn, mMatrices) == 0x70, "HeliRenderConn::mMatrices");
static_assert(offsetof(HeliRenderConn, mGeomMatrix) == 0x170, "HeliRenderConn::mGeomMatrix");
static_assert(offsetof(HeliRenderConn, mShadowScale) == 0x1BC, "HeliRenderConn::mShadowScale");
static_assert(sizeof(HeliRenderConn) == 0x1C0, "HeliRenderConn size");
