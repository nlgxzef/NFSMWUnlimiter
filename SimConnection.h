#include "stdio.h"
#include "InGameFunctions.h"

void __declspec(naked) Sim_Connection_Service_NullCheckCodeCave()
{
	_asm
	{
		mov eax, [ecx]Sim_Connection.mClient
		test eax, eax
		jz NoService
		mov edx, [eax]Sim_IServiceable._vptr_IServiceable
		test edx, edx
		jz NoService

		push esi
		mov esi, [esp+8]
		push esi
		push ecx
		mov ecx, eax
		call dword ptr ds: [edx+4] // Sim::IServiceable::OnService
		pop esi
		retn 4

		NoService:
			xor al,al
			retn 4
	}
}