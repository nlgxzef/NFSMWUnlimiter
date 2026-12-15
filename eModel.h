#include "stdio.h"
#include "InGameFunctions.h"

void __fastcall eModel_ReplaceLightMaterial(eModel* model, void* EDX_Unused, int NameHash, int LightMaterial)
{
    eSolid* Solid; // ecx
    eLightMaterialEntry* LightMaterialTable; // eax
    int NumLightMaterials; // ecx

    if (model) // Check if there is actually a model to begin with (to work around crashes)
    {
        Solid = model->Solid;                              // eSolid
        if (Solid)
        {
            if (LightMaterial)
            {
                LightMaterialTable = Solid->LightMaterialTable;// eLightMaterialEntry
                NumLightMaterials = Solid->NumLightMaterials;
                if (NumLightMaterials > 0)
                {
                    do
                    {
                        if (LightMaterialTable->NameHash == NameHash)
                            LightMaterialTable->LightMaterial = (eLightMaterial*)LightMaterial;
                        ++LightMaterialTable;
                        --NumLightMaterials;
                    } while (NumLightMaterials);
                }
            }
        }
    }
}