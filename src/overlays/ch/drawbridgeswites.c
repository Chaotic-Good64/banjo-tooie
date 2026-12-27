#include "common.h"

void chdrawbridgeswitches_setSwitchFlags(s32 arg0, s32 arg1, s32 arg2) {
    _chswitch_initWithAnimation(arg0, arg1);
    _chswitch_setFlags(arg0, arg2);
}


void chdrawbridgeswitches_updateEvent(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    switch (arg1) {                                 /* irregular */
    case 7:
        event_sendToActorsOfType(0x49F, arg3, 0);
        _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
        return;
    case 8:
        event_sendToActorsOfType(0x49F, arg4, 0);
        _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
        return;
    default:
        _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
        return;
    }
}

void chdrawbridgeswitches_setFirstSwitch(s32 arg0) {
    chdrawbridgeswitches_setSwitchFlags(arg0, 0xA20, 0x200);
}

void chdrawbridgeswitches_updateFirstEvent(s32 arg0, s32 arg1, s32 arg2) {
    chdrawbridgeswitches_updateEvent(arg0, arg1, arg2, 0x69, 0x68);
}

extern ActorData D_80800210_chdrawbridgeswitches;
ActorData* chdrawbridgeswitches_actor4A0_getActorData()
{
    return &D_80800210_chdrawbridgeswitches;
}
void chdrawbridgeswitches_setSecondSwitch(s32 arg0) {
    chdrawbridgeswitches_setSwitchFlags(arg0, 0xA21, 0x400);
}

void chdrawbridgeswitches_updateSecondEvent(s32 arg0, s32 arg1, s32 arg2) {
    chdrawbridgeswitches_updateEvent(arg0, arg1, arg2, 0x6B, 0x6A);
}

extern ActorData D_80800258_chdrawbridgeswitches;
ActorData* chdrawbridgeswitches_actor4A1_getActorData()
{
    return &D_80800258_chdrawbridgeswitches;
}

void chdrawbridgeswitches_setThirdSwitch(s32 arg0) {
    chdrawbridgeswitches_setSwitchFlags(arg0, 0x58E, 1);
    _chswitch_entrypoint_9(arg0);
}

void chdrawbridgeswitches_updateThirdEvent(s32 arg0, s32 arg1, s32 arg2)
{
  if (arg1 == 7)
  {
    event_sendToActorsOfType(0x395, 7, 0, arg1);
  }
  _chswitch_actor33F_eventHandler(arg0, arg1 & 0xFFFFFFFF, arg2, arg1);
}

extern ActorData D_808002A0_chdrawbridgeswitches;
ActorData* chdrawbridgeswitches_actor53D_getActorData()
{
    return &D_808002A0_chdrawbridgeswitches;
}
