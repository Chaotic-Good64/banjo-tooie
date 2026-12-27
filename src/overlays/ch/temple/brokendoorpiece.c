#include "ch/temple/brokendoorpiece.h"

void chtemplebrokendoorpiece_init(s32 arg0) 
{
}
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
extern s32 D_80800114_chtemplebrokendoorpiece[];
extern s32 D_80800100_chtemplebrokendoorpiece;

void chtemplebrokendoorpiece_spawnBreakEffects(Actor *this) {
    func_800BABB8(0, this->position, this->position, *(f32 *)((u8 *)this + 0x38), D_80800114_chtemplebrokendoorpiece);
    _subaddieaudioquick_playSound(this, this->position, &D_80800100_chtemplebrokendoorpiece);
    flag_setValueTrue(0xC9);
}

void ml_translateAngleDist(f32 *, f32, f32);
void _chexploder_queueAtPosition(Actor *, f32 *, s32);

s32 chtemplebrokendoorpiece_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    f32 v[3];

    if (arg1 == 0x40) {
        ml_vec3f_copy(v, this->position);
        ml_translateAngleDist(v, *(f32 *)((u8 *)this + 0x48), 400.0f);
        v[1] -= 100.0f;
        _chexploder_queueAtPosition(this, v, 0xC);
        chtemplebrokendoorpiece_spawnBreakEffects(this);
    } else {
        return 0;
    }
    return 1;
}

extern ActorData D_8080015C_chtemplebrokendoorpiece;
ActorData* chtemplebrokendoorpiece_getActorData()
{
    return &D_8080015C_chtemplebrokendoorpiece;
}
