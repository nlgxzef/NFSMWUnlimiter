#pragma once

#include "stdafx.h"
#include "stdio.h"

// Polymorphic game classes in this family (Sim::Connection, VehicleRenderConn, CarRenderConn,
// HeliRenderConn, PVehicle, HudResourceManager) are never constructed or destroyed by the mod,
// so their vtable pointers are modelled as explicit "DWORD* _vptr_X" members instead of C++
// virtual functions. This keeps the structs free of compiler-generated vtables, lets secondary
// interface vptrs (e.g. CarRenderConn::IAttributeable at 0x70) sit at their exact PC offsets,
// and keeps offsetof()/static_assert checks trivially valid under MSVC.

#pragma pack(push, 1)

// Sim::IServiceable (PC 0x8): IUnknown base (vptr + UTL::COM::Object* owner)
struct Sim_IServiceable
{
	DWORD* _vptr_IServiceable;                      // 0x0000 [1] = OnService(Sim::Packet*)
	void* _mCOMObject;                              // 0x0004 IUnknown::_mCOMObject
};

// Sim::Connection (PC 0x10)
struct Sim_Connection
{
	DWORD* _vptr_Connection;                        // 0x0000
	char _Countable_pad004[4];                      // 0x0004 UTL::Collections::Countable<Sim::Connection> (empty base, padded)
	Sim_IServiceable* mClient;                      // 0x0008
	bool mClosed;                                   // 0x000C
	char _pad00D[3];                                // 0x000D
};

#pragma pack(pop)

static_assert(offsetof(Sim_Connection, mClient) == 0x08, "Sim_Connection::mClient");
static_assert(offsetof(Sim_Connection, mClosed) == 0x0C, "Sim_Connection::mClosed");
static_assert(sizeof(Sim_Connection) == 0x10, "Sim_Connection size");
