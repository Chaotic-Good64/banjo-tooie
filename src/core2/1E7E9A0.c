#include "core2/1E7E9A0.h"

void camera_setActivePlayerMode(s32 arg0)
{
    camera_setMode(activePlayer_getCameraIndex(),arg0);
}

void camera_getActivePlayerMode()
{
    camera_getMode(activePlayer_getCameraIndex());
}

void camera_enableAll()
{
    gcbound_setCameraEnabled();
}

void camera_placeAllAtStart()
{
    gcbound_placeCameras();
}

void func_800A5144()
{
    func_8010FD88(activePlayer_getCameraIndex());
}

void camera_getLookRotation(f32* arg0, f32* arg1, f32* arg2)
{
    ml_getAnglesBetween(arg1, arg2, arg0);
    arg0[0] = ml_normalizeAngle_f(-arg0[0]);
    arg0[2] = 0.0f;
}