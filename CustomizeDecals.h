#include "stdio.h"
#include "InGameFunctions.h"

int __fastcall CustomizeDecals_GetSlotIDFromCategory(CustomizeDecals* _CustomizeDecals, void* EDX_Unused)
{
    int result; // eax

    switch (*(int*)CustomizeDecals_CurrentDecalLocation)
    {
    case MenuID::Customize_Decals_Windshield:
    default:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX5;
            break;
        case MenuID::Customize_Decals_Slot7:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX6;
            break;
        case MenuID::Customize_Decals_Slot8:
            result = CARSLOTID_DECAL_FRONT_WINDOW_TEX7;
            break;
        }
        break;
    case MenuID::Customize_Decals_RearWindow:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX5;
            break;
        case MenuID::Customize_Decals_Slot7:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX6;
            break;
        case MenuID::Customize_Decals_Slot8:
            result = CARSLOTID_DECAL_REAR_WINDOW_TEX7;
            break;
        }
        break;
    case MenuID::Customize_Decals_LeftDoor:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_LEFT_DOOR_TEX5;
            break;
        }
        break;
    case MenuID::Customize_Decals_RightDoor:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_RIGHT_DOOR_TEX5;
            break;
        }
        break;
    case MenuID::Customize_Decals_LeftQuarter:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX5;
            break;
        case MenuID::Customize_Decals_Slot7:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX6;
            break;
        case MenuID::Customize_Decals_Slot8:
            result = CARSLOTID_DECAL_LEFT_QUARTER_TEX7;
            break;
        }
        break;
    case MenuID::Customize_Decals_RightQuarter:
        switch (_CustomizeDecals->Category)
        {
        case MenuID::Customize_Decals_Slot1:
        default:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX0;
            break;
        case MenuID::Customize_Decals_Slot2:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX1;
            break;
        case MenuID::Customize_Decals_Slot3:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX2;
            break;
        case MenuID::Customize_Decals_Slot4:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX3;
            break;
        case MenuID::Customize_Decals_Slot5:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX4;
            break;
        case MenuID::Customize_Decals_Slot6:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX5;
            break;
        case MenuID::Customize_Decals_Slot7:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX6;
            break;
        case MenuID::Customize_Decals_Slot8:
            result = CARSLOTID_DECAL_RIGHT_QUARTER_TEX7;
            break;
        }
        break;
    }
    return result;
}

// 0x7B8556
void __declspec(naked) CustomizeDecals_BuildDecalList_GetUnlockHashCodeCave()
{
    _asm
    {
        mov edx, esi // SelectablePart
        //mov edx, dword ptr ds : [edx + 0x0C] // SelectablePart->CarPart
        call CarCustomizeManager_GetUnlockHash_CarPart

        push 0x7B855B
        retn
    }
}