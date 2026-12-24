#include "stdio.h"
#include "InGameFunctions.h"

#include "CarCustomizeManager.h"
#include "FEShoppingCartItem.h"

DWORD __fastcall CustomizePerformance_GetPerfPkgDesc(CustomizePerformance* _CustomizePerformance, void* EDX_Unused, int PerformancePartType, int UpgradePackage, int UpgradePart, bool IsTurbo)
{
    unsigned int result = 0; // eax

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    if (UpgradePackage)
    {
        switch (PerformancePartType)
        {
        case 0: // Tires
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel3Item3;
                    break;
                }
                break;
            }
            break;
        case 1: // Brakes
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel3Item3;
                    break;
                }
                break;
            case 4:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel4Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel4Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel4Item3;
                    break;
                }
                break;
            }
            break;
        case 2: // Suspension
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel3Item3;
                    break;
                }
                break;
            }
            break;
        case 3: // Transmission
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel3Item3;
                    break;
                }
                break;
            case 4:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel4Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel4Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel4Item3;
                    break;
                }
                break;
            }
            break;
        case 4: // Engine
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarCustomizeManager_IsRotaryCar(gCarCustomizeManager, 0)
                        ? CarConfigs[CarTypeID].Names.PerformanceEngineLevel2Item1Rotary
                        : CarConfigs[CarTypeID].Names.PerformanceEngineLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel3Item3;
                    break;
                }
                break;
            case 4:
                switch (UpgradePart)
                {
                case 1:
                    result = CarCustomizeManager_IsRotaryCar(gCarCustomizeManager, 0)
                        ? CarConfigs[CarTypeID].Names.PerformanceEngineLevel4Item1Rotary
                        : CarConfigs[CarTypeID].Names.PerformanceEngineLevel4Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel4Item2;
                    break;
                case 3:
                    result = CarCustomizeManager_IsCastrolCar(gCarCustomizeManager, 0)
                        ? CarConfigs[CarTypeID].Names.PerformanceEngineLevel4Item3Castrol
                        : CarConfigs[CarTypeID].Names.PerformanceEngineLevel4Item3;
                    break;
                }
                break;
            }
            break;
        case 5: // Turbo/Supercharger
            if (IsTurbo)
            {
                switch (UpgradePackage)
                {
                case 1:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Names.PerformanceTurboLevel1Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Names.PerformanceTurboLevel1Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Names.PerformanceTurboLevel1Item3;
                        break;
                    }
                    break;
                case 2:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Names.PerformanceTurboLevel2Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Names.PerformanceTurboLevel2Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Names.PerformanceTurboLevel2Item3;
                        break;
                    }
                    break;
                case 3:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Names.PerformanceTurboLevel3Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Names.PerformanceTurboLevel3Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Names.PerformanceTurboLevel3Item3;
                        break;
                    }
                    break;
                }
            }
            else
            {
                switch (UpgradePackage)
                {
                case 1:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel1Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel1Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel1Item3;
                        break;
                    }
                    break;
                case 2:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel2Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel2Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel2Item3;
                        break;
                    }
                    break;
                case 3:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel3Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel3Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel3Item3;
                        break;
                    }
                    break;
                }
            }
            break;
        case 6: // Nitrous
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel3Item3;
                    break;
                }
                break;
            }
            break;
        }
    }
    else // Junkman Package
    {
        switch (PerformancePartType)
        {
        case 0: // Tires
            result = CarConfigs[CarTypeID].Names.PerformanceTiresJunkmanItem; // PD_TIRES_JUNKMAN
            break;
        case 1: // Brakes
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesJunkmanItem; // PD_BRAKES_JUNKMAN
            break;
        case 2: // Suspension
            result = CarConfigs[CarTypeID].Names.PerformanceChassisJunkmanItem; // PD_CHASSIS_JUNKMAN
            break;
        case 3: // Transmission
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionJunkmanItem; // PD_TRANSMISSION_JUNKMAN
            break;
        case 4: // Engine
            result = CarConfigs[CarTypeID].Names.PerformanceEngineJunkmanItem; // PD_ENGINE_JUNKMAN
            break;
        case 5: // Turbo/Supercharger
            result = IsTurbo ? CarConfigs[CarTypeID].Names.PerformanceTurboJunkmanItem // PD_TURBO_JUNKMAN
            : CarConfigs[CarTypeID].Names.PerformanceSuperchargerJunkmanItem; // PD_SUPERCHARGER_JUNKMAN
            break;
        case 6: // Nitrous
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousJunkmanItem; // PD_NITROUS_JUNKMAN
            break;
        }
    }
    if (result == -1) result = 0;
    return result;
}

DWORD __fastcall CustomizePerformance_GetPerfPkgBrand(CustomizePerformance* _CustomizePerformance, void* EDX_Unused, int PerformancePartType, int UpgradePackage, int UpgradePart, bool IsTurbo)
{
    unsigned int result = -1; // eax

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    if (UpgradePackage)
    {
        switch (PerformancePartType)
        {
        case 0: // Tires
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel3Item3;
                    break;
                }
                break;
            }
            break;
        case 1: // Brakes
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel3Item3;
                    break;
                }
                break;
            case 4:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel4Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel4Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel4Item3;
                    break;
                }
                break;
            }
            break;
        case 2: // Suspension
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel3Item3;
                    break;
                }
                break;
            }
            break;
        case 3: // Transmission
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel3Item3;
                    break;
                }
                break;
            case 4:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel4Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel4Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel4Item3;
                    break;
                }
                break;
            }
            break;
        case 4: // Engine
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarCustomizeManager_IsRotaryCar(gCarCustomizeManager, 0)
                        ? CarConfigs[CarTypeID].Icons.PerformanceEngineLevel2Item1Rotary
                        : CarConfigs[CarTypeID].Icons.PerformanceEngineLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel3Item3;
                    break;
                }
                break;
            case 4:
                switch (UpgradePart)
                {
                case 1:
                    result = CarCustomizeManager_IsRotaryCar(gCarCustomizeManager, 0)
                        ? CarConfigs[CarTypeID].Icons.PerformanceEngineLevel4Item1Rotary
                        : CarConfigs[CarTypeID].Icons.PerformanceEngineLevel4Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel4Item2;
                    break;
                case 3:
                    result = CarCustomizeManager_IsCastrolCar(gCarCustomizeManager, 0)
                        ? CarConfigs[CarTypeID].Icons.PerformanceEngineLevel4Item3Castrol
                        : CarConfigs[CarTypeID].Icons.PerformanceEngineLevel4Item3;
                    break;
                }
                break;
            }
            break;
        case 5: // Turbo/Supercharger
            if (IsTurbo)
            {
                switch (UpgradePackage)
                {
                case 1:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Icons.PerformanceTurboLevel1Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Icons.PerformanceTurboLevel1Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Icons.PerformanceTurboLevel1Item3;
                        break;
                    }
                    break;
                case 2:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Icons.PerformanceTurboLevel2Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Icons.PerformanceTurboLevel2Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Icons.PerformanceTurboLevel2Item3;
                        break;
                    }
                    break;
                case 3:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Icons.PerformanceTurboLevel3Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Icons.PerformanceTurboLevel3Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Icons.PerformanceTurboLevel3Item3;
                        break;
                    }
                    break;
                }
            }
            else
            {
                switch (UpgradePackage)
                {
                case 1:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel1Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel1Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel1Item3;
                        break;
                    }
                    break;
                case 2:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel2Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel2Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel2Item3;
                        break;
                    }
                    break;
                case 3:
                    switch (UpgradePart)
                    {
                    case 1:
                        result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel3Item1;
                        break;
                    case 2:
                        result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel3Item2;
                        break;
                    case 3:
                        result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel3Item3;
                        break;
                    }
                    break;
                }
            }
            break;
        case 6: // Nitrous
            switch (UpgradePackage)
            {
            case 1:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel1Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel1Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel1Item3;
                    break;
                }
                break;
            case 2:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel2Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel2Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel2Item3;
                    break;
                }
                break;
            case 3:
                switch (UpgradePart)
                {
                case 1:
                    result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel3Item1;
                    break;
                case 2:
                    result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel3Item2;
                    break;
                case 3:
                    result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel3Item3;
                    break;
                }
                break;
            }
            break;
        }
    }
    else // Junkman Package
    {
        switch (PerformancePartType)
        {
        case 0: // Tires
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresJunkmanItem;
            break;
        case 1: // Brakes
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesJunkmanItem;
            break;
        case 2: // Suspension
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisJunkmanItem;
            break;
        case 3: // Transmission
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionJunkmanItem;
            break;
        case 4: // Engine
            result = CarConfigs[CarTypeID].Icons.PerformanceEngineJunkmanItem;
            break;
        case 5: // Turbo/Supercharger
            result = IsTurbo ? CarConfigs[CarTypeID].Icons.PerformanceTurboJunkmanItem
            : CarConfigs[CarTypeID].Icons.PerformanceSuperchargerJunkmanItem;
            break;
        case 6: // Nitrous
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousJunkmanItem;
            break;
        default:
            result = -1;
            break;
        }
    }

    if (result == -1) result = CustomizePerformance_GetPerfPkgBrand_Game(_CustomizePerformance, PerformancePartType, UpgradePackage, UpgradePart - 1);

    return result;
}

unsigned int CustomizePerformance_GetPerfPkgLevelIconHash(int PerfPkgType, int PerfPkgLevel)
{
    unsigned int result; // eax

    // Get CarType Info
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    int CarTypeID = FECarRecord_GetType(TheFECarRecord);

    switch (PerfPkgType)
    {
    case 0: // Tires
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresPro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresJunkman;
            break;
        }
        break;
    case 1: // Brakes
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesPro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesJunkman;
            break;
        }
        break;
    case 2: // Suspension
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisPro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisJunkman;
            break;
        }
        break;
    case 3: // Transmission
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionPro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionJunkman;
            break;
        }
        break;
    case 4: // Engine
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Icons.PerformanceEngineStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceEngineStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceEngineSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceEngineRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Icons.PerformanceEnginePro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Icons.PerformanceEngineSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Icons.PerformanceEngineUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Icons.PerformanceEngineJunkman;
            break;
        }
        break;
    case 5: // Turbo/Supercharger
        if (CarCustomizeManager_IsTurbo(gCarCustomizeManager))
        {
            switch (PerfPkgLevel)
            {
            case 0:
            default:
                result = CarConfigs[CarTypeID].Icons.PerformanceTurboStock;
                break;
            case 1:
                result = CarConfigs[CarTypeID].Icons.PerformanceTurboStreet;
                break;
            case 2:
                result = CarConfigs[CarTypeID].Icons.PerformanceTurboSuperStreet;
                break;
            case 3:
                result = CarConfigs[CarTypeID].Icons.PerformanceTurboRace;
                break;
            case 4:
                result = CarConfigs[CarTypeID].Icons.PerformanceTurboPro;
                break;
            case 5:
                result = CarConfigs[CarTypeID].Icons.PerformanceTurboSuperPro;
                break;
            case 6:
                result = CarConfigs[CarTypeID].Icons.PerformanceTurboUltimate;
                break;
            case 7:
                result = CarConfigs[CarTypeID].Icons.PerformanceTurboJunkman;
                break;
            }
        }
        else
        {
            switch (PerfPkgLevel)
            {
            case 0:
            default:
                result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerStock;
                break;
            case 1:
                result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerStreet;
                break;
            case 2:
                result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerSuperStreet;
                break;
            case 3:
                result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerRace;
                break;
            case 4:
                result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerPro;
                break;
            case 5:
                result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerSuperPro;
                break;
            case 6:
                result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerUltimate;
                break;
            case 7:
                result = CarConfigs[CarTypeID].Icons.PerformanceSuperchargerJunkman;
                break;
            }
        }
        break;
    case 6: // Nitrous
        switch (PerfPkgLevel)
        {
        case 0:
        default:
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousStock;
            break;
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousStreet;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousSuperStreet;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousRace;
            break;
        case 4:
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousPro;
            break;
        case 5:
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousSuperPro;
            break;
        case 6:
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousUltimate;
            break;
        case 7:
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousJunkman;
            break;
        }
        break;
    }

    return result;
}

void __fastcall CustomizePerformance_RefreshHeader(CustomizePerformance* _CustomizePerformance, void* EDX_Unused)
{
    int BrandID = 0;
    float EstimatedValues[3];

    DWORD Attrib[8];
    Attrib[6] = 0x883128;
    Attrib[7] = -1;

    TwoStageSlider* Slider1 = &_CustomizePerformance->AccelSlider;
    TwoStageSlider* Slider2 = &_CustomizePerformance->HandlingSlider;
    TwoStageSlider* Slider3 = &_CustomizePerformance->TopSpeedSlider;

    DWORD PackageLevelHash = CT_bStringHash("PN_LEVEL_0");

    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;

    if (bList_TraversebList(&_CustomizePerformance->Options.Options, 0) == _CustomizePerformance->Options.iNumBookEnds)
    {
        cSlider_SetValue(Slider1, 0.5f);
        cSlider_SetValue(Slider2, 0.33f);
        cSlider_SetValue(Slider3, 0.17f);
        TwoStageSlider_Draw(Slider1);
        TwoStageSlider_Draw(Slider2);
        TwoStageSlider_Draw(Slider3);

        for (BrandID = 1; BrandID <= 3; BrandID++)
        {
            FEngSetInvisible(_CustomizePerformance->DescLines[BrandID - 1]);
            FEngSetInvisible(_CustomizePerformance->DescBullets[BrandID - 1]);
            FEObject* BrandIconObj = FEngFindObject(_CustomizePerformance->PackageFilename, FEngHashString("BRAND_ICON_%d", BrandID));
            FEngSetInvisible(BrandIconObj);
        }

    }
    else
    {
        SelectablePart* SelectedPart = (SelectablePart*)CustomizationScreen_GetSelectedPart(_CustomizePerformance);
        int PackageLevel = SelectedPart->UpgradeLevel;
        int PackageType = SelectedPart->PhysicsType;
        CarCustomizeManager_PreviewPerfPkg(gCarCustomizeManager, PackageType, PackageLevel);

        EstimatedValues[0] = 0.0f;
        EstimatedValues[1] = 0.0f;
        EstimatedValues[2] = 0.0f;
        Physics_Info_EstimatePerformance((Attrib_Gen_pvehicle*)_PhysicsUpgrades, EstimatedValues);

        cSlider_SetValue(Slider1, EstimatedValues[2]);
        cSlider_SetValue(Slider2, EstimatedValues[1]);
        cSlider_SetValue(Slider3, EstimatedValues[0]);
        TwoStageSlider_Draw(Slider1);
        TwoStageSlider_Draw(Slider2);
        TwoStageSlider_Draw(Slider3);

        switch (SelectedPart->UpgradeLevel)
        {
        case 0: // Stock
            PackageLevelHash = FEShoppingCartItem_GetPerfPkgLevelHash(PackageType, 0);
            FEngSetInvisible(FEngFindObject(_CustomizePerformance->PackageFilename, 0x957FC90)); // Info area
            FEngSetInvisible(FEngFindObject(_CustomizePerformance->PackageFilename, 0x21DCC127)); // Info area bg
            break;
        case 7: // Junkman
            PackageLevelHash = FEShoppingCartItem_GetPerfPkgLevelHash(PackageType, 7);
            FEngSetVisible(FEngFindObject(_CustomizePerformance->PackageFilename, 0x957FC90)); // Info area
            FEngSetVisible(FEngFindObject(_CustomizePerformance->PackageFilename, 0x21DCC127)); // Info area bg
            break;
        default:
            PackageLevelHash = FEShoppingCartItem_GetPerfPkgLevelHash(PackageType, 6 - Physics_Upgrades_GetMaxLevel((Attrib_Gen_pvehicle*)_PhysicsUpgrades, PackageType) + PackageLevel);
            FEngSetVisible(FEngFindObject(_CustomizePerformance->PackageFilename, 0x957FC90)); // Info area
            FEngSetVisible(FEngFindObject(_CustomizePerformance->PackageFilename, 0x21DCC127)); // Info area bg
            break;
        }

        if (SelectedPart->UpgradeLevel) // Not stock
        {
            int MaxPackages = CarCustomizeManager_GetMaxPackages(gCarCustomizeManager, PackageType);
            int NumPartsInPackage = 3;

            int RealPackageLevel = MaxPackages + PackageLevel - Physics_Upgrades_GetMaxLevel((Attrib_Gen_pvehicle*)_PhysicsUpgrades, PackageType);
            if (CustomizeIsInBackRoom() || PackageLevel == 7) // Junkman
            {
                PackageLevel = 0;
                RealPackageLevel = 0;
                NumPartsInPackage = 1;
            }

            for (BrandID = 1; BrandID <= 3; BrandID++)
            {
                bool IsTurbo = CarCustomizeManager_IsTurbo(gCarCustomizeManager);
                DWORD PerfPkgDesc = CustomizePerformance_GetPerfPkgDesc(_CustomizePerformance, EDX_Unused, PackageType, RealPackageLevel, BrandID, IsTurbo);

                if (DoesStringExist(PerfPkgDesc))
                {
                    FEngSetVisible(_CustomizePerformance->DescLines[BrandID - 1]);
                    FEngSetVisible(_CustomizePerformance->DescBullets[BrandID - 1]);
                    FEngSetLanguageHash_obj(_CustomizePerformance->DescLines[BrandID - 1], PerfPkgDesc);
                }
                else
                {
                    FEngSetInvisible(_CustomizePerformance->DescLines[BrandID - 1]);
                    FEngSetInvisible(_CustomizePerformance->DescBullets[BrandID - 1]);
                }
                Attrib_Gen_frontend_frontend((Attrib_Instance*)Attrib, TheFECarRecord->FEKey, 0, 0);
                Attrib[7] = 3;

                DWORD BrandIconTexHash = CustomizePerformance_GetPerfPkgBrand(_CustomizePerformance, EDX_Unused, PackageType, RealPackageLevel, BrandID, IsTurbo);
                DWORD BrandIconObjHash = FEngHashString("BRAND_ICON_%d", BrandID);
                FEObject* BrandIconObj = FEngFindObject(_CustomizePerformance->PackageFilename, BrandIconObjHash);
                TextureInfo* BrandIconTexInfo = GetTextureInfo(BrandIconTexHash, 0, 0);

                if (BrandIconTexInfo)
                {
                    FEngSetVisible(BrandIconObj);
                    FEngSetTextureHash_obj((FEImage*)BrandIconObj, BrandIconTexHash);
                }
                else
                {
                    FEngSetInvisible(BrandIconObj);
                }
                Attrib[7] = -1;
                Attrib_Instance_dtInstance((Attrib_Instance*)Attrib);

                if (BrandID > NumPartsInPackage)
                {
                    FEngSetInvisible(_CustomizePerformance->DescLines[BrandID - 1]);
                    FEngSetInvisible(_CustomizePerformance->DescBullets[BrandID - 1]);
                    FEngSetInvisible(BrandIconObj);
                }
            }
        }
    }

    CustomizationScreen_RefreshHeader(_CustomizePerformance);
    FEngSetLanguageHash_obj(_CustomizePerformance->pOptionName, PackageLevelHash);

    // An empty list: 0/0, no cost, heat or package name
    DWORD EmptyListObjects[] = { EMPTY_LIST_PRICE_GROUP, EMPTY_LIST_HEAT_GROUP, _CustomizePerformance->pOptionName ? ((FEObject*)_CustomizePerformance->pOptionName)->NameHash : 0 };
    CustomizationScreen_RefreshEmptyList(_CustomizePerformance, EmptyListObjects, EmptyListObjects[2] ? 3 : 2);
}

void __fastcall CustomizePerformance_Setup(CustomizePerformance* _CustomizePerformance, void* EDX_Unused)
{
    const char* FEngPackage; // ebx MAPDST
    int DetailTextLineHash; // eax
    int PerformanceDetailsIconHash; // eax
    int PerformancePartType; // ebp
    unsigned int UnlockHash; // ebx MAPDST
    SelectablePart* ASelectablePart; // eax MAPDST
    SelectablePart* v20; // edi
    int MaxPackages; // ebx
    int MaxLevel; // eax
    bool IsLocked; // al
    UserProfile* v25; // eax
    bool InstalledPart; // zf
    int CarType; // eax
    int UpgradeLevel; // edi
    ShoppingCartItem* PerfPartInCart; // eax
    int unk_0a; // [esp+60h] [ebp-78h]
    int v46; // [esp+64h] [ebp-74h]
    bTList<SelectablePart> PartList; // [esp+68h] [ebp-70h] BYREF

    CustomizationScreen_ResetEmptyList();

    DWORD TheAttrib[5]; // [esp+88h] [ebp-50h] BYREF
    DWORD TheSelectablePartBuf[sizeof(SelectablePart) / sizeof(DWORD)]; // [esp+9Ch] [ebp-3Ch] BYREF, raw storage: the game vtable is written below, no C++ ctor/dtor
    SelectablePart* TheSelectablePart = (SelectablePart*)TheSelectablePartBuf;
    int i; // [esp+D4h] [ebp-4h]

    // Get car and customization record
    cFrontendDatabase* FEDatabase = *(cFrontendDatabase**)_FEDatabase;
    FECarRecord* TheFECarRecord = *(FECarRecord**)_FECarRecord;
    FECustomizationRecord* CustomizationRecord = (FECustomizationRecord*)FEPlayerCarDB_GetCustomizationRecordByHandle(FEDatabase->CurrentUserProfiles[0]->GetPlayersCarStable(), TheFECarRecord->Customization);

    if ((*(BYTE*)&FEDatabase->FEGameMode & 1) == 0 && !*(bool*)g_bTestCareerCustomization)
        cFEng_QueuePackageMessage(*(int**)cFEng_mInstance, 0xDE511657, _CustomizePerformance->PackageFilename, 0);

    FEngPackage = _CustomizePerformance->PackageFilename;

    for (i = 1; i <= 3; i++) // Initialize part icon and strings (3)
    {
        DetailTextLineHash = FEngHashString("DETAIL_TEXT_LINE%d", i);
        _CustomizePerformance->DescLines[i - 1] = (FEString*)FEngFindString(FEngPackage, DetailTextLineHash);

        PerformanceDetailsIconHash = FEngHashString("PERFORMANCE_DETAILS_ICON%d", i);
        _CustomizePerformance->DescBullets[i - 1] = (FEImage*)FEngFindImage(FEngPackage, PerformanceDetailsIconHash);
    }


    float CurrAccel = CarCustomizeManager_GetPerformanceRating(gCarCustomizeManager, 2, 1);
    float PreviewAccel = CarCustomizeManager_GetPerformanceRating(gCarCustomizeManager, 2, 0);
    TwoStageSlider_Init(&_CustomizePerformance->AccelSlider, FEngPackage, "ACCELERATION", 0.0, 1.0, 0.0, CurrAccel, PreviewAccel, 160.0);

    float CurrHandling = CarCustomizeManager_GetPerformanceRating(gCarCustomizeManager, 1, 1);
    float PreviewHandling = CarCustomizeManager_GetPerformanceRating(gCarCustomizeManager, 1, 0);
    TwoStageSlider_Init(&_CustomizePerformance->HandlingSlider, FEngPackage, "HANDLING", 0.0, 1.0, 0.0, CurrHandling, PreviewHandling, 160.0);

    float CurrTopSpeed = CarCustomizeManager_GetPerformanceRating(gCarCustomizeManager, 0, 1);
    float PreviewTopSpeed = CarCustomizeManager_GetPerformanceRating(gCarCustomizeManager, 0, 0);
    TwoStageSlider_Init(&_CustomizePerformance->TopSpeedSlider, FEngPackage, "TOPSPEED", 0.0, 1.0, 0.0, CurrTopSpeed, PreviewTopSpeed, 160.0);


    switch (_CustomizePerformance->Category)
    {
    case MenuID::Customize_Performance_Engine:
    default:
        PerformancePartType = 4;
        break;
    case MenuID::Customize_Performance_Transmission:
        PerformancePartType = 3;
        break;
    case MenuID::Customize_Performance_Chassis:
        PerformancePartType = 2;
        break;
    case MenuID::Customize_Performance_Nitrous:
        PerformancePartType = 6;
        break;
    case MenuID::Customize_Performance_Tires:
        PerformancePartType = 0;
        break;
    case MenuID::Customize_Performance_Brakes:
        PerformancePartType = 1;
        break;
    case MenuID::Customize_Performance_Induction:
        PerformancePartType = 5;
        break;
    }

    _CustomizePerformance->DisplayHelper.TitleHash = FEShoppingCartItem_GetPerfPkgCatHash(PerformancePartType);

    // Init part list (done by the bTList constructor)

    // Stock Part (TODO: Fix stock on backroom so the user can remove a junkman part)
    if (!CustomizeIsInBackRoom())
    {
        ASelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
        if (ASelectablePart)
        {
            *(DWORD*)ASelectablePart = SelectablePart_vtable; // vptr
            ASelectablePart->ThePart = 0;
            ASelectablePart->CarSlotID = CARSLOTID_MODEL_FIRST;
            ASelectablePart->UpgradeLevel = 0;
            ASelectablePart->PhysicsType = (Physics_Upgrades_Type)PerformancePartType;
            ASelectablePart->PerformancePkg = 1; // IsPerformancePart
            ASelectablePart->PartState = CPS_AVAILABLE;
            ASelectablePart->Price = 0;
            ASelectablePart->JunkmanPart = 0; // IsJunkman
        }
        else
        {
            ASelectablePart = 0;
        }
        CustomizationScreen_AddPartOption(_CustomizePerformance, ASelectablePart, CustomizePerformance_GetPerfPkgLevelIconHash(PerformancePartType, 0), 0, 0, 0, 0);
    }
    
    // Junkman
    if (CustomizeIsInBackRoom())
    {
        UnlockHash = 0;
        
        ASelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
        if (ASelectablePart)
        {
            *(DWORD*)ASelectablePart = SelectablePart_vtable; // vptr
            ASelectablePart->ThePart = 0;
            ASelectablePart->CarSlotID = CARSLOTID_MODEL_FIRST;
            ASelectablePart->UpgradeLevel = 7;
            ASelectablePart->PhysicsType = (Physics_Upgrades_Type)PerformancePartType;
            ASelectablePart->PerformancePkg = 1; // IsPerformancePart
            ASelectablePart->PartState = CPS_AVAILABLE;
            ASelectablePart->Price = 0;
            ASelectablePart->JunkmanPart = 1; // IsJunkman
        }
        else
        {
            ASelectablePart = 0;
        }
        CustomizationScreen_AddPartOption(_CustomizePerformance, ASelectablePart, CustomizePerformance_GetPerfPkgLevelIconHash(PerformancePartType, 7), 7u, 0, UnlockHash, 0);

        if (CarCustomizeManager_IsPartInstalled(gCarCustomizeManager, ASelectablePart))
        {
            ASelectablePart->PartState = (eCustomizePartState)(ASelectablePart->PartState & 0xF | 0x10);
        }
        else if (CarCustomizeManager_IsPartInCart(gCarCustomizeManager, ASelectablePart))
        {
            ASelectablePart->PartState = (eCustomizePartState)(ASelectablePart->PartState & 0xF | 0x20);
        }
    }
    else
    {
        CarCustomizeManager_GetPerformancePartsList(gCarCustomizeManager, PerformancePartType, &PartList);
    }

    // Other parts
    for (unk_0a = 1; !PartList.IsEmpty(); ++unk_0a)
    {
        v20 = PartList.RemoveHead();

        MaxPackages = CarCustomizeManager_GetMaxPackages(gCarCustomizeManager, PerformancePartType);
        v46 = v20->UpgradeLevel;
        MaxLevel = Physics_Upgrades_GetMaxLevel((Attrib_Gen_pvehicle*)_PhysicsUpgrades, PerformancePartType);
        UnlockHash = CarCustomizeManager_GetUnlockHash(gCarCustomizeManager, _CustomizePerformance->Category, MaxPackages + v46 - MaxLevel);
        IsLocked = CarCustomizeManager_IsPartLocked(gCarCustomizeManager, EDX_Unused, v20, 0);
        CustomizationScreen_AddPartOption(_CustomizePerformance, v20, CustomizePerformance_GetPerfPkgLevelIconHash(PerformancePartType, 6 + v46 - MaxLevel), unk_0a, 0, UnlockHash, IsLocked);
    }

    v25 = FEDatabase->CurrentUserProfiles[0];
    if ((((v25->TheCareerSettings.SpecialFlags & 0x2000) != 0 && (*(BYTE*)&FEDatabase->FEGameMode & 1) == 0)
        || v25->CareerModeHasBeenCompletedAtLeastOnce)
        && Physics_Upgrades_CanInstallJunkman((Attrib_Gen_pvehicle*)_PhysicsUpgrades, PerformancePartType)
        && !CustomizeIsInBackRoom())
    {
        ASelectablePart = (SelectablePart*)j_malloc(sizeof(SelectablePart));
        if (ASelectablePart)
        {
            *(DWORD*)ASelectablePart = SelectablePart_vtable; // vptr
            ASelectablePart->ThePart = 0;
            ASelectablePart->CarSlotID = CARSLOTID_MODEL_FIRST;
            ASelectablePart->UpgradeLevel = 7;
            ASelectablePart->PhysicsType = (Physics_Upgrades_Type)PerformancePartType;
            ASelectablePart->PerformancePkg = 1; // IsPerformancePart
            ASelectablePart->PartState = CPS_AVAILABLE;
            ASelectablePart->Price = 0;
            ASelectablePart->JunkmanPart = 1; // IsJunkman
        }
        else
        {
            ASelectablePart = 0;
        }
        CustomizationScreen_AddPartOption(_CustomizePerformance, ASelectablePart, CustomizePerformance_GetPerfPkgLevelIconHash(PerformancePartType, 7), 7u, 0, 0, 0);

        if (ASelectablePart)
        {
            if (ASelectablePart->PerformancePkg)
            {
                if (ASelectablePart->JunkmanPart)
                {
                    if (CarCustomizeManager_IsJunkmanInstalled(gCarCustomizeManager, ASelectablePart->PhysicsType))
                    {
                    LABEL_46:
                        ASelectablePart->PartState = (eCustomizePartState)(ASelectablePart->PartState & 0xF | 0x10);
                        goto LABEL_51;
                    }
                    goto LABEL_49;
                } 
                InstalledPart = ASelectablePart->UpgradeLevel == *(BYTE*)&CustomizationRecord->InstalledPhysics.Part[ASelectablePart->PhysicsType];
            }
            else
            {
                CarType = FECarRecord_GetType(TheFECarRecord);
                InstalledPart = FECustomizationRecord_GetInstalledPart(CustomizationRecord, CarType, ASelectablePart->CarSlotID) == ASelectablePart->ThePart;
            }
            if (InstalledPart)
                goto LABEL_46;
        }
    LABEL_49:
        if (CarCustomizeManager_IsPartInCart(gCarCustomizeManager, ASelectablePart))
        {
            ASelectablePart->PartState = (eCustomizePartState)(ASelectablePart->PartState & 0xF | 0x20);
        }
    }
LABEL_51:
    if (CustomizeIsInBackRoom() && ((*(BYTE*)&FEDatabase->FEGameMode & 1) != 0 || *(bool*)g_bTestCareerCustomization))
    {
        if (_CustomizePerformance->bFadeInIconsImmediately)
        {
            _CustomizePerformance->Options.bDelayUpdate = 0;
            _CustomizePerformance->Options.bFadingIn = 1;
            _CustomizePerformance->Options.bFadingOut = 0;
            *(DWORD*)&_CustomizePerformance->Options.fCurFadeTime = 0; // 0.0f
        }
        (*(void(__thiscall**)(IconScroller*, int))((BYTE*)_CustomizePerformance->Options.vtable + 64))(&_CustomizePerformance->Options, 1); // IconScroller::SetInitialPos
    }
    else
    {
        UpgradeLevel = *(BYTE*)&CustomizationRecord->InstalledPhysics.Part[ASelectablePart->PhysicsType];
        *(DWORD*)TheSelectablePart = (DWORD)SelectablePart_vtable; // vptr
        TheSelectablePart->ThePart = 0;
        TheSelectablePart->CarSlotID = CARSLOTID_MODEL_FIRST;
        TheSelectablePart->UpgradeLevel = 0;
        TheSelectablePart->PhysicsType = (Physics_Upgrades_Type)PerformancePartType;
        TheSelectablePart->PerformancePkg = 1;
        TheSelectablePart->PartState = CPS_AVAILABLE;
        TheSelectablePart->Price = 0;
        TheSelectablePart->JunkmanPart = 0;
        PerfPartInCart = CarCustomizeManager_IsPartTypeInCart(gCarCustomizeManager, TheSelectablePart);

        if (PerfPartInCart)
            UpgradeLevel = PerfPartInCart->ToBuy->UpgradeLevel;

        if (_CustomizePerformance->bFadeInIconsImmediately)
        {
            _CustomizePerformance->Options.bDelayUpdate = 0;
            _CustomizePerformance->Options.bFadingIn = 1;
            _CustomizePerformance->Options.bFadingOut = 0;
            *(DWORD*)&_CustomizePerformance->Options.fCurFadeTime = 0; // 0.0f
        }
        (*(void(__thiscall**)(IconScroller*, int))((BYTE*)_CustomizePerformance->Options.vtable + 64))(&_CustomizePerformance->Options, UpgradeLevel + 1); // IconScroller::SetInitialPos
    }
    (*(void(__thiscall**)(CustomizePerformance*))((BYTE*)_CustomizePerformance->vtable + 12))(_CustomizePerformance);
    PartList.DeleteAllElements(); // same as the game's ~bTList<SelectablePart> (0x7B3F00)
}