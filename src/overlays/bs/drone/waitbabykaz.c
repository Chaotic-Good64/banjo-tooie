#include "bs/drone/waitbabykaz.h"

void bsdronewaitbabykaz_entrypoint_0(s32 arg0) {}


void bsdronewaitbabykaz_entrypoint_1(s32 arg0) {
    s32 sp24;
    s32 sp20;

    _badata_getDroneAnim(arg0, &sp20, &sp24);
    baanim_playForDuration_loopSmooth(arg0, sp20, sp24);
    player_setUpdateTypes(arg0, 1, 1, 3, 2);
}

s16 bs_getInterruptType(s32);
void bainterrupt_applyDefaultReaction(s32);
s32 _character_findCharOfTransform(TransformationId);
s32 character_checkInterrupt(s32, u32);
void bs_setInterruptResponse(s32, s32);

void bsdronewaitbabykaz_updateInterruptResponse(s32 arg0) {
    s32 character;

    switch (bs_getInterruptType(arg0)) {
        case 0x20:
        case 0x21:
        case 0x24:
        case 0x2D:
        case 0x2E:
        case 0x2F:
        case 0x4E:
        case 0x51:
        case 0x52:
        case 0x59:
        case 0x5A:
        case 0x5B:
        case 0x5C:
            bainterrupt_applyDefaultReaction(arg0);
            character = _character_findCharOfTransform(0x11);
            if (character != -1) {
                character_checkInterrupt(character, 0x87);
            }
            bs_setInterruptResponse(arg0, 2);
            break;
        case 0x6B:
            bainterrupt_applyDefaultReaction(arg0);
            break;
        default:
            bainterrupt_applyDefaultReaction(arg0);
            break;
        case 0x15:
        case 0x1C:
        case 0x1D:
        case 0x1E:
            break;
    }
}

void bsdronewaitbabykaz_updateWait(s32 arg0) {
    s32 next_state = 0;

    if (_character_findCharOfTransform(0x11) == -1) {
        next_state = _badata_entrypoint_34(arg0);
    }
    bs_setState(arg0, next_state);
}
