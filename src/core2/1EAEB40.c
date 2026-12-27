#include "common.h"

typedef struct { u8 unk0; u8 unk1; s16 unk2; } Struct_8012B430;
#define D_8012B430_s (*(Struct_8012B430 *)&D_8012B430)
extern u8 D_8012B430;
void ncbaspline_resetTextSoundState(void);

void func_800D5250()
{
    ncbaspline_resetTextSoundState();
}

extern s8 D_8012B431;

void ncbaspline_resetTextSoundEvent(void) {
    D_8012B431 = 0;
}

void ncbaspline_setTextSoundIndex(s32 arg0) {
    D_8012B430_s.unk0 = arg0 + 1;
    D_8012B430_s.unk1 = 1;
}

u8 ncbaspline_hasTextSoundEvent(void) {
    return (u8) D_8012B431;
}


u8 ncbaspline_getActiveIndex(void) {
    return D_8012B430;
}

void ncbaspline_resetTextSoundState(void) {
    D_8012B430_s.unk1 = 0;
    D_8012B430_s.unk2 = -1;
    D_8012B430_s.unk0 = 0;
}

extern s16 D_8012B432;

void ncbaspline_setTextSoundId(s32 arg0) {
    ncbaspline_resetTextSoundState();
    D_8012B432 = (s16) arg0;
}

s16 ncbaspline_getTextSoundId(void) {
    return D_8012B432;
}

void func_800D5300(s32 arg0, s32 arg1) {
}
void func_800D530C(s32 arg0, s32 arg1) {
}
typedef struct {
    u8 pad0[8];
    u16 unk8;
    u8 padA;
    u8 unkB;
    u32 unkC;
} Struct_800D5318;

extern void (*D_8011B680[])(Struct_800D5318 *, s32);
extern void (*D_8011B7C0[])(Struct_800D5318 *, s32);
s32 func_8001211C(void);
s32 _gspropctrl_getPropFrame(Struct_800D5318 *);
s32 _gspropctrl_getCallbackIndex(Struct_800D5318 *);
s32 _gspropctrl_getDispatchIndex(Struct_800D5318 *);
void _gspropctrl_setLastCallbackFrame(Struct_800D5318 *, s32);
void _gcsectionskip_trySectionTransition(Struct_800D5318 *, s32, s32, s32, s32);

void gsPropCtrl_update(Struct_800D5318 *arg0, s32 arg1) {
    s32 frame;

    switch (_gspropctrl_getPropFrame(arg0)) {
    case 3:
        frame = func_8001211C();
        if (_gspropctrl_getCallbackIndex(arg0) + 1 != frame) {
            D_8011B680[_gspropctrl_getDispatchIndex(arg0)](arg0, arg1);
        }
        _gspropctrl_setLastCallbackFrame(arg0, frame);
        break;
    case 5:
        _gcsectionskip_trySectionTransition(arg0, arg0->unk8 + 0xA0, arg0->unkC & 0x7FFFFF, arg0->unkB, arg1);
        break;
    case 4:
        D_8011B7C0[_gspropctrl_getDispatchIndex(arg0)](arg0, arg1);
        break;
    }
}

s32 ncbaspline_getTriggerOffset(s32 arg0) {
    return arg0 - 0x16;
}

s32 ncbaspline_getNodeOffset(s32 arg0) {
    return arg0 + 0x9A;
}
