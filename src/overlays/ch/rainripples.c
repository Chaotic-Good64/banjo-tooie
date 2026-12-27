#include "common.h"

s32 graphics_getRainIntensity();
f32 time_getDelta(void);
s32 gcbound_getRoutePointCount(s32);
s32 graphics_getWeatherEmitter(s32);
f32 *func_800CC63C(s32, s32);
void ml_vec3f_copy(f32 *, f32 *);
f32 rand_fBounded(f32, f32);
void ml_translateAngleDist(f32 *, f32, f32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 mapModel_checkFloorCollision(f32 *, f32 *, f32 *, s32);

f32 chrainripples_getGroundHeight(u8 *this);

void chrainripples_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chrainripples_init(u8 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_80800290_chrainripples = {
    /*0x0*/ 0xA5,
    /*0x2*/ 0x3DF,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chrainripples_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chrainripples_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808002D8_chrainripples[10] = {
    0x001D09DB, 0x00161201, 0x002B00CC, 0x01000015, 0x00000080, 0x00220019, 0x00190099, 0x0100001F,
    0xFFFFFE00, 0x011A0000,
};

ActorData* chrainripples_getActorData()
{
    return &D_80800290_chrainripples;
}

void chrainripples_init(u8 *arg0) {
    *(f32 *)(arg0 + 0x2C) = chrainripples_getGroundHeight(arg0) + 4.0f;
}

void chrainripples_update(Actor *actor) {
    s32 rain;
    s32 count;
    s32 total;
    s32 emitter;
    s32 i;
    s16 *node;
    f32 position[3];
    f32 delta;

    rain = graphics_getRainIntensity();
    if (rain && _fxrain_isVisible(rain)) {
        delta = time_getDelta();
        count = delta * actor->unk74_7;
        total = gcbound_getRoutePointCount(actor->unk70_25 - 1);
        emitter = 0;
        if (count) {
            emitter = graphics_getWeatherEmitter(3);
        }
        for (i = 0; i < count; i++) {
            node = func_800CC63C(actor->unk70_25 - 1, actor->actorData[4]);
            ml_vec3f_copy(position, (f32 *)node);
            ml_translateAngleDist(position, rand_fBounded(0.0f, 359.0f), rand_fBounded(0.0f, node[6]));
            position[1] = actor->actorDataf[5];
            func_800BABB8(emitter, position, NULL, 1.0f, D_808002D8_chrainripples);
            actor->actorData[4]++;
            if ((s32)actor->actorData[4] >= total) {
                actor->actorData[4] = 0;
            }
        }
    }
}

f32 chrainripples_getGroundHeight(u8 *this) {
    f32 top[3];
    f32 bottom[3];
    f32 hit[3];

    ml_vec3f_copy(top, (f32 *)(this + 4));
    ml_vec3f_copy(bottom, (f32 *)(this + 4));
    top[1] += 100.0f;
    bottom[1] -= 100.0f;
    if (mapModel_checkFloorCollision(top, bottom, hit, 0x1F00)) {
        return bottom[1];
    }
    return ((f32 *)(this + 4))[1];
}
