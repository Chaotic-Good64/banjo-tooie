#include "ch/mrtannoy.h"

void chmrtannoy_playAlarmSound(void)
{
    gcsfx_playWithPitch(0x3E9, 0.75f, 0x7FFF);
    timed_playSfx(0.2f, 0x3E9, 0.58f, 0x7FFF);
}
