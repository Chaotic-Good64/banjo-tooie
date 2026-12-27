#include "common.h"

void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
s32 chtntblockage_getFlagIndex(u8 *);
void chtntblockage_spawnExplosion(u8 *);
void _chtntdetonator_linkOrDelete(Actor *, s32);

void chtntblockage_update(Actor *this);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chtntblockage_init();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtntblockage_eventHandler(Actor *, ActorEventId, s32);

ActorData D_80800240_chtntblockage = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x145,
    /*0x4*/ 0x692,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtntblockage_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x804,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtntblockage_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chtntblockage_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800288_chtntblockage[5] = { 0x0013043F, 0x000A00E6, 0x00166D60, 0x000104E2, 0x09C40000 };

s32 D_8080029C_chtntblockage[28] = {
    0x0510001D, 0x09DD002B, 0x08000A00, 0x00220180, 0x02000480, 0x06000015, 0x00000026, 0x00190000,
    0x0007002D, 0x0032004B, 0x0020DEA7, 0x71C0000A, 0xFF9C0019, 0xFF9C0064, 0x004B0064, 0x051A0F10,
    0x00160002, 0x001D0688, 0x0014002D, 0x02580320, 0x001BFCE0, 0xFDA80022, 0x03800600, 0x02000300,
    0x001E0064, 0x0064000D, 0x00640F1A, 0x00000000,
};

ActorData* chtntblockage_getActorData()
{
    return &D_80800240_chtntblockage;
}
typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chtntblockage;

f32 time_getDelta(void);
void func_800C4AF0(f32 *, void *);

void chtntblockage_update(Actor *this) {
    if (((Struct_chtntblockage *)this)->unk72_10 == 2) {
        *(f32 *)((u8 *)this + 0x58) += time_getDelta();
        if (0.5f < *(f32 *)((u8 *)this + 0x58)) {
            func_800C4AF0(this->position, D_80800288_chtntblockage);
            actor_mark_delete(this);
        }
    }
}

void chtntblockage_init()
{
    _subaddiefade_setColorFromIndex();
}

s32 chtntblockage_getFlagIndex(u8 *arg0) {
    return ((u32) *(u16 *)(arg0 + 0x76) >> 7) + 0x4C;
}

s32 chtntblockage_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    f32 position[3];

    switch (event) {
        case 5:
            ml_vec3f_copy(position, actor->position);
            ml_translateAngleDist(position, actor->rotation[1], -300.0f);
            position[1] -= 110.0f;
            _chexploder_queueAtPosition(actor, position, 0);
            break;
        case 0x90:
            chtntblockage_spawnExplosion((u8 *)actor);
            break;
        case 0x95:
            _chtntdetonator_linkOrDelete(actor, chtntblockage_getFlagIndex((u8 *)actor));
            break;
        default:
            return 0;
    }
    return 1;
}

void chtntblockage_spawnExplosion(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = actorList_getFromMarker(event_getPointerArg());
    _chexploder_setScaledCollisionRadius(temp_v0, 0x32);
    _chexploder_setVelocityRange(temp_v0, 0x44960000, 0x44AF0000);
    _chexploder_setImpactSoundPreset(temp_v0, 4);
    _chexploder_setParticleEffect(temp_v0, 1, 0x3F99999A);
    func_800BABB8(0, arg0 + 4, temp_v0 + 0x18, (*(s32 *)((s8 *)(arg0) + 0x38)), D_8080029C_chtntblockage);
    flag_setValueTrue(chtntblockage_getFlagIndex(arg0));
    func_80101FDC(arg0, 2);
    func_80103110(arg0, 1);
}
