#include "common.h"


s32 chmumboskullfakearchpanellava_getFlag(void) {
    if (map_getCurrent() == 0x134) {
        return 0x39C;
    }
    if (map_getCurrent() == 0xEF) {
        return 0x39D;
    }
    return 0;
}


void chmumboskullfakearchpanellava_removeIfBroken(s32 arg0) {
    if (flag_getValue(chmumboskullfakearchpanellava_getFlag()) != 0) {
        actor_mark_delete(arg0);
    }
}

s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void func_800C4AF0(f32 *, void *);
extern s32 D_80800160_chmumboskullfakearchpanellava[];
extern s32 D_808001CC_chmumboskullfakearchpanellava;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chmumboskullfakearchpanellava_arg2;

s32 chmumboskullfakearchpanellava_break(Actor *this, s32 arg1, Struct_chmumboskullfakearchpanellava_arg2 arg2) {
    f32 *pos;

    if (arg1 == 0x40) {
        pos = this->position;
        _chexploder_queueAtPosition(this, pos, 0xC);
        func_800BABB8(0, pos, pos, *(f32 *)((u8 *)this + 0x38), D_80800160_chmumboskullfakearchpanellava);
        func_800C4AF0(pos, &D_808001CC_chmumboskullfakearchpanellava);
        flag_setValueTrue(chmumboskullfakearchpanellava_getFlag());
    } else {
        return 0;
    }
    return 1;
}

extern ActorData D_808001E0_chmumboskullfakearchpanellava;
ActorData* chmumboskullfakearchpanellava_entrypoint_0()
{
    return &D_808001E0_chmumboskullfakearchpanellava;
}

void chmumboskullfakearchpanellava_actor495_init(s32 arg0) {
    ml_vec3f_clear(arg0 + 4);
}

extern ActorData D_80800228_chmumboskullfakearchpanellava;
ActorData* chmumboskullfakearchpanellava_entrypoint_1()
{
    return &D_80800228_chmumboskullfakearchpanellava;
}
