#include "common.h"

typedef struct {
    u8 pad0[0x48];
    f32 unk48;
    u8 pad4C[0x22];
    u16 unk6E_15 : 7;
    u16 unk6E_8 : 9;
} Struct_chintrocam_init;

s32 _capod_hasUcamPassedTime(f32);
void _indrv_audio_playEvent(ActorMarker *, s32, s32);

void chintrocam_update(Actor *actor);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chintrocam_free(s32 arg0);
void chintrocam_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chintrocam_eventHandler(s32 arg0, s32 arg1, s32 arg2);

ActorData D_80800A20_chintrocam = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1A0,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chintrocam_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0x4,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chintrocam_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chintrocam_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chintrocam_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chintrocam_init(Actor *actor) {
    ((Struct_chintrocam_init *)actor)->unk6E_8 = map_getCurrent();
    _capod_entrypoint_13(actor->marker, NULL, (s32)actor->rotation[1], 0x6822);
}

void chintrocam_free(s32 arg0) 
{
}

void chintrocam_update(Actor *actor) {
    switch (actor->unk6C_0) {
        case 0x17E:
        case 0x199:
            break;
        case 0xA1:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x5D, -2);
            }
            break;
        case 0xA2:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x5D, -2);
            }
            if (_capod_hasUcamPassedTime(1400.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x24, -2);
            }
            break;
        case 0xA3:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x5D, -2);
            }
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x25, -2);
            }
            if (_capod_hasUcamPassedTime(2300.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x28, -2);
            }
            if (_capod_hasUcamPassedTime(2800.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x2A, -2);
            }
            break;
        case 0xA4:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x5D, -2);
            }
            if (_capod_hasUcamPassedTime(4200.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x68, -2);
            }
            if (_capod_hasUcamPassedTime(4200.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x69, -2);
            }
            if (_capod_hasUcamPassedTime(4195.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6A, -2);
            }
            break;
        case 0xA5:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x5D, -2);
            }
            if (_capod_hasUcamPassedTime(550.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x56, -2);
            }
            break;
        case 0xA6:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x5D, -2);
            }
            if (_capod_hasUcamPassedTime(3085.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x2F, -2);
            }
            if (_capod_hasUcamPassedTime(3200.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x31, -2);
            }
            if (_capod_hasUcamPassedTime(3400.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x32, -2);
            }
            break;
        case 0xA9:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x63, -2);
            }
            break;
        case 0xAC:
            if (_capod_hasUcamPassedTime(2100.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x5E, -2);
            }
            if (_capod_hasUcamPassedTime(2640.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x5F, -2);
            }
            if (_capod_hasUcamPassedTime(2640.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x60, -2);
            }
            if (_capod_hasUcamPassedTime(2640.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x61, -2);
            }
            if (_capod_hasUcamPassedTime(2650.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x62, -2);
            }
            break;
        case 0x18E:
            if (_capod_hasUcamPassedTime(1000.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6B, -2);
            }
            break;
        case 0x18C:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6C, -2);
            }
            if (_capod_hasUcamPassedTime(2900.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6D, -2);
            }
            if (_capod_hasUcamPassedTime(9250.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6E, -2);
            }
            if (_capod_hasUcamPassedTime(9250.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6F, -2);
            }
            if (_capod_hasUcamPassedTime(9450.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x75, -2);
            }
            if (_capod_hasUcamPassedTime(9450.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x76, -2);
            }
            break;
        case 0x18F:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x70, -2);
            }
            if (_capod_hasUcamPassedTime(830.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x71, -2);
            }
            break;
        case 0x190:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x72, -2);
            }
            break;
        case 0x194:
            if (_capod_hasUcamPassedTime(3500.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x70, -2);
            }
            if (_capod_hasUcamPassedTime(3500.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6E, -2);
            }
            if (_capod_hasUcamPassedTime(3500.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6F, -2);
            }
            if (_capod_hasUcamPassedTime(4200.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x75, -2);
            }
            if (_capod_hasUcamPassedTime(4220.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x76, -2);
            }
            break;
        case 0x197:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x70, -2);
            }
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6E, -2);
            }
            if (_capod_hasUcamPassedTime(625.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x71, -2);
            }
            break;
        case 0x198:
            if (_capod_hasUcamPassedTime(1.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x71, -2);
            }
            if (_capod_hasUcamPassedTime(320.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6E, -2);
            }
            break;
        case 0x195:
            if (_capod_hasUcamPassedTime(2900.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x70, -2);
            }
            if (_capod_hasUcamPassedTime(2900.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6E, -2);
            }
            if (_capod_hasUcamPassedTime(2930.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x6F, -2);
            }
            if (_capod_hasUcamPassedTime(2950.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x75, -2);
            }
            if (_capod_hasUcamPassedTime(2970.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x76, -2);
            }
            break;
        case 0x193:
            if (_capod_hasUcamPassedTime(150.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x73, -2);
            }
            if (_capod_hasUcamPassedTime(150.0f)) {
                _indrv_audio_playEvent(actor->marker, 0x74, -2);
            }
            break;
        case 0x196:
            if (_capod_hasUcamPassedTime(4800.0f)) {
                _indrv_audio_playEvent(actor->marker, 0xAD, -2);
            }
            break;
    }
}

s32 chintrocam_eventHandler(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}

ActorData* chintrocam_getActorData()
{
    return &D_80800A20_chintrocam;
}
