#include "ba/airbar.h"

void baairbar_updateDrain(PlayerState *self, s32 arg1) {
    if (flag_getValue(FLAG_0E9_MAGIC_SUNLIGHT_OXYGENATED_WATER) && _gclevel_hasLevelFlag(0x10)) 
    {
        return;
    }
    
    if (!player_isSelected(self)) 
    {
        return;
    }

    if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO) 
    {
        return;
    }

    switch (arg1) 
    {
        case 1:
            meter_stopAirDrain();
            break;

        case 2:
            meter_startAirDrain(1);
            break;
    }
}
