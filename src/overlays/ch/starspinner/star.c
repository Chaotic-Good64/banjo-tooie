#include "common.h"
#include "gameflags.h"

extern f32 B_80800710_chstarspinnerstar[];

s32 _chstarspinnerctrl_updateStarLight(Actor *, s32, s32);
void func_80101FDC(Actor *, u32);
s32 _glcutDll_isSpecialCutsceneActive(void);
s32 flag_getValue(s32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, s32 *);
f32 time_getDelta(void);
f32 ml_normalizeAngle_f(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void sfxsource_setSoundListPitch(f32);
void _subaddieaudioloop_setPitch(Actor *, f32);
f32 mlAbsF(f32);
void ml_vec3f_copy(f32 *, f32 *);
Actor *_subaddiefind_findNearestActor(f32 *, s32, s32, s32);

s32 chstarspinnerstar_moveVertically(Actor *arg0, f32 arg1);
void chstarspinnerstar_updateTextureOffset(void **arg0, s32 arg1);
s32 chstarspinnerstar_getLightPosition(Actor *arg0);

void chstarspinnerstar_update(Actor *this);
void func_80105834(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void chstarspinnerstar_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chstarspinnerstar_eventHandler(Actor *this, ActorEventId event, s32 arg2);

ActorData D_808006B0_chstarspinnerstar = {
    /*0x0*/ 0x1BF,
    /*0x2*/ 0x336,
    /*0x4*/ 0x779,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chstarspinnerstar_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4C00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chstarspinnerstar_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x412,
    /*0x40*/ chstarspinnerstar_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808006F8_chstarspinnerstar[4] = { 0x001304E0, 0x000A00CC, 0x00161B58, 0x00000000 };

ActorData* chstarspinnerstar_getActorData()
{
    return &D_808006B0_chstarspinnerstar;
}

void chstarspinnerstar_update(Actor *this) {
    f32 delta = time_getDelta();
    s32 blocked;
    s32 moving;
    f32 pitch;

    moving = flag_getValue(FLAG_0EA_MAGIC_POWER_STAR_SPINNER) || _glcutDll_isSpecialCutsceneActive();
    blocked = moving;
    this->actorData[6] = _chstarspinnerctrl_updateStarLight(this, chstarspinnerstar_getLightPosition(this), this->actorData[6]);
    switch (this->unk70_10) {
        case 1:
            if (blocked != 0 && this->unk64_20) {
                func_80101FDC(this, 2);
                this->unk58 = 1.5f;
            }
            break;
        case 2:
            this->actorDataf[7] = this->actorDataf[4] * (flag_getValue(FLAG2_679_UNK) ? 30 : 80);
            this->rotation[1] = ml_normalizeAngle_f(delta * this->actorDataf[7] + this->rotation[1]);
            chstarspinnerstar_moveVertically(this, delta);
            if (!this->unk64_20 || !(blocked != 0)) {
                this->unk58 -= delta;
                if (this->unk58 < 0.0f || !(blocked != 0)) {
                    if (this->actorDataf[5] > 0.0f) {
                        this->actorDataf[5] = -this->actorDataf[5];
                    }
                    func_80101FDC(this, 3);
                }
            } else {
                this->unk58 = 1.5f;
            }
            break;
        case 3:
            this->actorDataf[7] = this->actorDataf[4] * (flag_getValue(FLAG2_679_UNK) ? 30 : 80);
            this->rotation[1] = ml_normalizeAngle_f(delta * this->actorDataf[7] + this->rotation[1]);
            if (chstarspinnerstar_moveVertically(this, delta)) {
                this->position[1] = this->actorDataf[1];
                func_80101FDC(this, 1);
            }
            if (this->unk64_20 && blocked != 0) {
                func_80101FDC(this, 2);
                this->unk58 = 1.5f;
            }
            break;
    }
    this->unk64_20 = FALSE;
    moving = blocked != 0 && (s32) this->unk70_10 >= 2;
    if (moving || (!moving && this->unk5F)) {
        pitch = ml_map_f(this->position[1] - this->actorDataf[1], 0.0f, 1900.0f, 0.8f, 1.2f);
        sfxsource_setSoundListPitch(pitch);
        _subaddieaudioloop_update(this, this->position, moving, D_808006F8_chstarspinnerstar);
        _subaddieaudioloop_setPitch(this, pitch);
    }
}

void chstarspinnerstar_init(Actor *this) {
    this->unk3C = _subaddiefind_findNearestActor(this->position, 0x337, -1, 0)->marker;
    this->actorData[6] = _chstarspinnerctrl_spawnLight(this, chstarspinnerstar_getLightPosition(this));
    this->unk54 = this->rotation[1];
    ml_vec3f_copy(this->actorDataf, this->position);
    if (this->rotation[1] == 1) {
        this->actorDataf[4] = -1.0f;
    } else {
        this->actorDataf[4] = 1.0f;
    }
    this->rotation[1] = 0.0f;
    this->actorDataf[5] = 1.0f;
    if (map_getCurrent() != 0xE6) {
        actor_disableMarkerCollision(this);
    }
}

s32 chstarspinnerstar_eventHandler(Actor *this, ActorEventId event, s32 arg2) {
    switch (event) {
        case 0x91:
            this->unk64_20 = TRUE;
            break;
        case 0x1F:
            chstarspinnerstar_updateTextureOffset((void **) this, *(s32 *) &arg2);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 chstarspinnerstar_moveVertically(Actor *arg0, f32 arg1) {
    f32 target;
    f32 step;
    f32 distance;
    f32 maxStep;

    if (arg0->actorDataf[5] < 0.0f) {
        target = arg0->actorDataf[1];
    } else {
        target = arg0->actorDataf[1] + 1900.0f;
    }
    step = (target - arg0->position[1]) * 0.05f;
    distance = mlAbsF(step);
    maxStep = arg0->actorDataf[5] * (flag_getValue(FLAG2_679_UNK) ? 400 : 1000) * arg1;
    if (distance < 4.0f) {
        if (step < 0.0f) {
            step = -4.0f;
        } else {
            step = 4.0f;
        }
    } else if (mlAbsF(maxStep) < distance) {
        step = maxStep;
    }
    arg0->position[1] += step;
    if (arg0->actorDataf[5] < 0.0f) {
        if (arg0->position[1] < arg0->actorDataf[1]) {
            arg0->actorDataf[5] = -arg0->actorDataf[5];
            return 1;
        }
    } else if (arg0->actorDataf[1] + 1900.0f < arg0->position[1]) {
        arg0->actorDataf[5] = -arg0->actorDataf[5];
        return 1;
    }
    return 0;
}

void chstarspinnerstar_updateTextureOffset(void **arg0, s32 arg1) {
    u8 sp1F;
    s32 temp_v0;

    actor_preDraw();
    temp_v0 = asset_getModelVariant((*(u16 *)((s8 *)(*arg0) + 0x14)));
    sp1F = temp_v0;
    if ((temp_v0 != 0) && (flag_getValue(FLAG_0EA_MAGIC_POWER_STAR_SPINNER) == 0) && (_glcutDll_isSpecialCutsceneActive() == 0)) {
        modelRender_setTextureOffset(sp1F, 0, 0);
    }
}

s32 chstarspinnerstar_getLightPosition(Actor *arg0) {
    ml_vec3f_copy(B_80800710_chstarspinnerstar, arg0->position);
    B_80800710_chstarspinnerstar[1] = B_80800710_chstarspinnerstar[1];
    return (s32)B_80800710_chstarspinnerstar;
}
