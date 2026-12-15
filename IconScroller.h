#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

unsigned int __fastcall IconScroller_GetOptionIndexWithID(IconScroller* _IconScroller, void* EDX_Unused, unsigned int OptionID)
{
	if (!OptionID || !_IconScroller) return 1; // return if invalid
	if (!_IconScroller->pCurrentNode) return 1; // return if there is only one
	
	bNode* Option = _IconScroller->pCurrentNode; // &pCurrentNode->Next

	for (int index = 1; (Option && Option->Next != _IconScroller->Options.HeadNode.Next); index++)
	{
		if ((WORD)static_cast<CustomizeMainOption*>(static_cast<IconOption*>(Option))->Category == OptionID) return index; // Menu ID (low word)
		else Option = Option->Next; // ->Next
	}

	return 1;
}