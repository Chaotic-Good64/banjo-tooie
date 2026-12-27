#include "common.h"

void chTalTorpWall_init(s32 arg0) 
{
}
typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chTalTorpWall_arg2;

extern s32 D_80800080_chTalTorpWall;

s32 chTalTorpWall_break(Actor *this, s32 arg1, Struct_chTalTorpWall_arg2 arg2) {
    if (arg1 == 0x40) {
        _chexploder_queueAtPosition(this, this->position, 0xE);
        _subaddieaudioquick_playSound(this, this->position, &D_80800080_chTalTorpWall);
        flag_setValueTrue(0x3AA);
        return 1;
    }
    return 0;
}

extern ActorData D_80800098_chTalTorpWall;
ActorData* chTalTorpWall_getActorData()
{
    return &D_80800098_chTalTorpWall;
}
