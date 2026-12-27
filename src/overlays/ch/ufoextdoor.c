#include "common.h"
#include "gameflags.h"

s32 character_getActionForTarget(s32, ActorMarker *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void _chexploder_queueAtPosition(void *, void *, u32);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void flag_setValueTrue(s32);

void func_80102EC0(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chufoextdoor_eventHandler(Actor *this, s32 arg1, s32 arg2);

s32 D_80800100_chufoextdoor[5] = { 0x001304A0, 0x000A00E6, 0x00166D60, 0x0002001B, 0x00000000 };

s32 D_80800114_chufoextdoor[13] = {
    0x001D09DD, 0x002B0300, 0x04000022, 0x01800200, 0x04800600, 0x00150000, 0x00990019, 0x00000007,
    0x002D0032, 0x004B0020, 0x80C8C0C0, 0x000E0050, 0x00640000,
};

ActorData D_80800148_chufoextdoor = {
    /*0x0*/ 0x37C,
    /*0x2*/ 0x49A,
    /*0x4*/ 0x93C,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0x3AB,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x804,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chufoextdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chufoextdoor_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3E: {
            ActorMarker *marker = *(ActorMarker **)&arg2;
            f32 position[3];

            if (marker->unk24_22 != 0) {
                return 0;
            }
            if (character_getActionForTarget(marker->unk18_5, this->marker) != 0x14) {
                return 0;
            }
            ml_vec3f_copy(position, this->position);
            ml_translateAngleDist(position, this->rotation[1], -100.0f);
            _chexploder_queueAtPosition(this, position, 0xE);
            particleEmitter_spawnFromCommands(this->position, position, 0.8f, 5, D_80800114_chufoextdoor);
            _subaddieaudioquick_playSound(this, this->position, D_80800100_chufoextdoor);
            flag_setValueTrue(FLAG_3AB_PHYSICAL_JRL_UfoDoorSmashed);
            return 1;
        }
    }
    return 0;
}

ActorData* chufoextdoor_getActorData()
{
    return &D_80800148_chufoextdoor;
}
