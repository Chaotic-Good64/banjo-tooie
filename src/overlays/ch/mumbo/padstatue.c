#include "common.h"

void chmumbopadstatue_init(s32 arg0) 
{
}
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void func_800C4AF0(f32 *, void *);
extern s32 D_808000A0_chmumbopadstatue[];
extern s32 D_8080010C_chmumbopadstatue;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chmumbopadstatue_arg2;

s32 chmumbopadstatue_break(Actor *this, s32 arg1, Struct_chmumbopadstatue_arg2 arg2) {
    f32 *pos;

    if (arg1 == 0x40) {
        pos = this->position;
        _chexploder_queueAtPosition(this, pos, 0xC);
        func_800BABB8(0, pos, pos, *(f32 *)((u8 *)this + 0x38), D_808000A0_chmumbopadstatue);
        func_800C4AF0(pos, &D_8080010C_chmumbopadstatue);
        return 1;
    }
    return 0;
}

extern ActorData D_80800120_chmumbopadstatue;
ActorData* chmumbopadstatue_getActorData()
{
    return &D_80800120_chmumbopadstatue;
}
