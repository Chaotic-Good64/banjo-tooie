#include "common.h"

void chminegrill2switches_setSwitchFlags(s32 arg0, s32 arg1, s32 arg2) {
    _chswitch_initWithAnimation(arg0, arg1);
    _chswitch_setFlags(arg0, arg2);
}

s32 _chswitch_actor33F_eventHandler(s32, s32, s32);           /* extern */
s32 event_sendToActorsOfType(s32, s32, s32);                /* extern */

void chminegrill2switches_updateEvent(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg1 == 7) {
        event_sendToActorsOfType(0x4C2, arg3, 0);
        _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
        return;
    }
    _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
}

void chminegrill2switches_setFirstSwitch(s32 arg0) {
    chminegrill2switches_setSwitchFlags(arg0, 0xA26, 0x200);
}

void chminegrill2switches_updateFirstEvent(s32 arg0, s32 arg1, s32 arg2) {
    chminegrill2switches_updateEvent(arg0, arg1, arg2, 0x7A, 0x79);
}

extern ActorData D_80800150_chminegrill2switches;
ActorData* chminegrill2switches_actor49D_getActorData()
{
    return &D_80800150_chminegrill2switches;
}
void chminegrill2switches_setSecondSwitch(s32 arg0) {
    chminegrill2switches_setSwitchFlags(arg0, 0xA28, 0x400);
}

void chminegrill2switches_updateSecondEvent(s32 arg0, s32 arg1, s32 arg2) {
    chminegrill2switches_updateEvent(arg0, arg1, arg2, 0x7C, 0x7B);
}

extern ActorData D_80800198_chminegrill2switches;
ActorData* chminegrill2switches_actor49E_getActorData()
{
    return &D_80800198_chminegrill2switches;
}
