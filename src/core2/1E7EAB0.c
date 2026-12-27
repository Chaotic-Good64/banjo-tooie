#include "common.h"

void playerCamera_start()
{
    _plcamera_resetToCurrentView(character_getActiveIndex());
}

void playerCamera_setMode(s32 arg0)
{
    _plcamera_setCameraState(character_getActiveIndex(),arg0);
}

void playerCamera_setState(s32 arg0)
{
    _plcamera_setCameraActive(character_getActiveIndex(),arg0);
}

void playerCamera_setTarget(s32 arg0)
{
    _plcamera_setCameraPosition(character_getActiveIndex(),arg0);
}

void playerCamera_setSpeed(s32 arg0)
{
    _plcamera_setCameraRotation(character_getActiveIndex(),arg0);
}

void _plcamera_entrypoint_6(s32, s32, s32, s32, f32);

void playerCamera_startDeflect(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
    _plcamera_entrypoint_6(character_getActiveIndex(), arg0, arg1, arg2, arg3);
}


void playerCamera_startSimpleDeflect(s32 arg0, s32 arg1, s32 arg2) {
    _plcamera_entrypoint_7(character_getActiveIndex(), arg0, arg1, arg2);
}
