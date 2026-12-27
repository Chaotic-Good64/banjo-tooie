#include "common.h"

extern s32 D_8012C800;
extern s32 func_800E9320();

void midiSoundPlayer_initSystem(void) {
    (*(s32 *)((s8 *)(&D_8012C800) + 0)) = 0x32;
    (*(s32 *)((s8 *)(&D_8012C800) + 4)) = 0x100;
    (*(s16 *)((s8 *)(&D_8012C800) + 0x10)) = 0x40;
    (*(s32 *)((s8 *)(&D_8012C800) + 8)) = 0x18;
    (*(s32 *)((s8 *)(&D_8012C800) + 0xC)) = audioMgr_getHeap(&D_8012C800);
    midiSoundPlayer_init(&D_8012C800);
}

void midiSoundPlayer_startSoundChain(s16, u16, u8, f32, u8, s32, s32);

void midiSoundPlayer_play(s32 arg0, f32 arg1, u16 arg2, u8 arg3, u8 arg4, s32 arg5) {
    midiSoundPlayer_startSoundChain(arg0 + 1, arg2, arg3, arg1, arg4, 0, arg5);
}

void midiSoundPlayer_postEvent(s32, s32, s32);

void midiSoundPlayer_setChannelPitch(s32 arg0, f32 arg1) {
    midiSoundPlayer_postEvent(arg0, 0x10, *(s32 *)&arg1);
}

void midiSoundPlayer_postEvent(s32, s32, s32);

void midiSoundPlayer_setVolume(s32 arg0, u16 arg1) {
    if (arg1 > 0x7FFF) {
        arg1 = 0x7FFF;
    }
    midiSoundPlayer_postEvent(arg0, 8, arg1);
}

void midiSoundPlayer_setChannelFxMix(s32 arg0,s32 arg1)
{
    midiSoundPlayer_postEvent(arg0,0x100,arg1);
}

void midiSoundPlayer_setPan(s32 arg0,s32 arg1)
{
    midiSoundPlayer_postEvent(arg0,0x4,arg1);
}


void midiSoundPlayer_stopActiveSoundChain(s32 arg0) {
    if ((arg0 != 0) && (func_80020760() != 0)) {
        midiSoundPlayer_stopSoundChain(arg0);
    }
}

void func_800DC508()
{
    func_80020760();
}


void func_800DC528(void) {
    func_800E9054(0);
}

s32 midiSoundPlayer_isSoundFree(void) {
    s32 *state = (s32 *)func_800E9320();
    if (state[1] == -1) {
        return 1;
    }
    return 0;
}
