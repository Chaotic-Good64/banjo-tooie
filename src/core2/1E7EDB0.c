#include "common.h"


void camera_copyFixedPosition(s32 arg0) {
    s32 temp_v0;

    temp_v0 = camera_getFixPosRot(activePlayer_getCameraIndex());
    if (temp_v0 != 0) {
        _ncfixposrot_getAnglesToTarget(temp_v0, arg0);
    }
}

void camera_setFixedPosition(s32 arg0)
{
    _ncfixposrot_setTarget(activePlayer_getCameraIndex(),arg0);
}


void camera_clearFixedPositionMode(void) {
    _ncfixposrot_clearMode(activePlayer_getCameraIndex());
}
