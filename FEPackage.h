#include "stdio.h"
#include "InGameFunctions.h"
#include "includes\ini.h"

char ObjectName[64], ObjectPrefix[64];
char FNGFixName[8], FNGChildName[8];

// 0x5C4D64
bool __fastcall CloneObjectstoShowMoreItemsInMenu(FEPackage* _FEPackage, void* edx_unused, DWORD* FEGameInterface)
{
	bool result = FEPackage_Startup(_FEPackage, FEGameInterface);
	int i;
	FEObject* CloneTarget, * CloneDest, * CloneChild, * CloneChildLast;

	auto FNGFixesPath = CurrentWorkingDirectory / "UnlimiterData" / "_FNGFixes.ini";
	mINI::INIFile FNGFixesINIFile(FNGFixesPath.string());
	mINI::INIStructure FNGFixesINI;
	FNGFixesINIFile.read(FNGFixesINI);

	int FNGFixesCount = mINI_ReadInteger(FNGFixesINI, "FNGFixes", "NumberOfFNGFixes", -1);
	if (FNGFixesCount == -1) return result;

	for (int FNGFixID = 1; FNGFixID <= FNGFixesCount; FNGFixID++)
	{
		sprintf(FNGFixName, "FNG%d", FNGFixID);
		if (stricmp(_FEPackage->name,mINI_ReadString(FNGFixesINI, FNGFixName, "FNGName", "")) == 0)
		{
			int NewNumberOfObjects = mINI_ReadInteger(FNGFixesINI, FNGFixName, "NumberOfObjects", -1);

			sprintf(ObjectPrefix, mINI_ReadString(FNGFixesINI, FNGFixName, "ObjectPrefix", ""));
			strcat(ObjectPrefix, "%d");

			// Get Last available object
			for (i = 1; i <= NewNumberOfObjects; i++)
			{
				sprintf(ObjectName, ObjectPrefix, i);
				CloneTarget = (FEObject*)FEPackage_FindObjectByHash(_FEPackage, bStringHash(ObjectName));
				if (!CloneTarget)
				{
					i--;
					sprintf(ObjectName, ObjectPrefix, i);
					CloneTarget = (FEObject*)FEPackage_FindObjectByHash(_FEPackage, bStringHash(ObjectName));
					break;
				}
			}

			// Make enough clones of that object
			if (CloneTarget)
			{
				for (int j = 1; (i + j) <= NewNumberOfObjects; j++)
				{
					CloneDest = (FEObject*)(*(DWORD * (__thiscall**)(DWORD*, bool))((DWORD)CloneTarget->vtable + 4))((DWORD*)CloneTarget, false); // FE...::Clone

					sprintf(ObjectName, ObjectPrefix, i + j);
					CloneDest->NameHash = bStringHash(ObjectName); // FEObject -> NameHash
					CloneDest->Cached = 0; // FEObject -> Cached (Fix crash at FERenderObject::Clear)
					//FEMinList_AddNode(&(FEPackage[17]), (DWORD*)(FEPackage[20]), CloneDest); // &FEPackage -> Objects, FEPackage -> Objects.Tail

					CloneDest->prev = CloneTarget; // FEobject -> Prev
					CloneDest->next = CloneTarget->next; // FEObject -> Next
					CloneTarget->next = CloneDest; // FEObject -> Next

					// FEObject -> objects.NumElements
					_FEPackage->Objects.numElements++;

					// Check for children if it's a group
					if ((DWORD)CloneDest->vtable == _FEGroup_vtbl)
					{
						int ChildrenCount = ((FEGroup*)CloneDest)->Children.numElements; // FEGroup -> children.NumElements
						CloneChild = (FEObject*)((FEGroup*)CloneDest)->Children.head; // FEGroup -> children.Head
						CloneChildLast = (FEObject*)((FEGroup*)CloneDest)->Children.tail; // FEGroup -> children.Tail

						for (int c = 1; c <= ChildrenCount; c++)
						{
							if (CloneChild)
							{
								sprintf(FNGChildName, "Child%d", c);

								sprintf(ObjectPrefix, mINI_ReadString(FNGFixesINI, FNGFixName, FNGChildName, ""));
								if (strcmp(ObjectPrefix, ""))
								{
									strcat(ObjectPrefix, "%d");
									sprintf(ObjectName, ObjectPrefix, i + j);
									CloneChild->NameHash = bStringHash(ObjectName); // FEObject -> NameHash
								}

								if (CloneChild == CloneChildLast) break;

								CloneChild = (FEObject*)CloneChild->next; // FEObject -> Next
							}
						}
					}

					// Clone the new object for the next one
					CloneTarget = CloneDest;
				}
			}

			FEPackage_ConnectObjectResources(_FEPackage);
			FEPackage_BuildMouseObjectStateList(_FEPackage);
		}
	}

	return result;
}