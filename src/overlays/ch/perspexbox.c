#include "common.h"

s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void func_800FC6B0(s32);
extern s32 D_80800090_chperspexbox[];
extern s32 D_80800124_chperspexbox;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chperspexbox_arg2;

s32 chperspexbox_break(Actor *this, s32 arg1, Struct_chperspexbox_arg2 arg2) {
    if (arg1 == 7) {
        func_800BABB8(0, this->position, this->position, *(f32 *)((u8 *)this + 0x38), D_80800090_chperspexbox);
        _subaddieaudioquick_playSound(this, this->position, &D_80800124_chperspexbox);
        func_800FC6B0(0x18);
        actor_mark_delete(this);
        return 1;
    }
    return 0;
}

extern ActorData D_80800138_chperspexbox;
ActorData* chperspexbox_getActorData()
{
    return &D_80800138_chperspexbox;
}
