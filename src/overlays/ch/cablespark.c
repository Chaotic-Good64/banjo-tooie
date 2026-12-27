#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x18];
    s8 unk18;
    u8 pad19[0x3F];
    f32 unk58;
    u8 pad5C[0x1A];
    u16 unk76;
} Struct_ch_cablespark_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chcablespark_eh_arg2;

typedef struct {
    f32 v[2];
} Struct_chcablespark_A48;

typedef struct {
    u8 pad0[0x18];
    u8 unk18;
    u8 pad19[0x17];
    s32 unk30;
    u8 pad34[0x30];
    u8 pad64_1 : 7;
    u8 unk64_0 : 1;
} Struct_chcablespark_A48_a;

f32 character_getFirstHitSpherePosition(s32, f32 *);
s32 ml_isSphereTouchingSphere(f32 *, f32, f32 *, f32);
s32 ml_getPitchFromVector(f32 *, f32 *);
void ml_getOffsetFromPitchYaw(f32 *, f32, f32, f32);
s32 character_getActiveIndex(void);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, s32 *);
s32 timer_reachedZero_dupe(f32 *);
s32 _subaddiejoy_getButtonFrames(Actor *, s32);
void func_80101FDC(Actor *, u32);
int rand_percentChance(f32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_cross_product(f32 dst[3], f32 a[3], f32 b[3]);
void player_getCachedCoords(f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
s32 character_canReadInput(s32);
s32 character_checkInterrupt(s32, u32);
void _chelectricfence_spawnSpark(Actor*, f32*);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
f32 rand_fBounded(f32, f32);
void _subaddieDll_entrypoint_4(Actor*, u32);
s32 graphics_removeProjectedPoint(s32, u8);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void event_setVector(f32 *);
s32 actor_preDraw(Actor *);
void func_800DF830(s32);
void modelRender_setAppendageVisibility(s32, s32);
void* modelRender_drawModel(f32 position[3], f32 arg1[3], f32 scale, f32 arg3[3], s32 arg4);
void *asset_load(s32 a0);
void modelRender_setPreDrawCallback(s32(*)(Actor*), Actor*);
s32 actor_setSecondaryModel(ActorMarker*);
s32 modelRender_wasLastDrawVisible(void);
s32 graphics_refreshPointProjection(u8);
void coords_setTargetRotation(f32 *);
s32 rand_iBounded(s32, s32);
void camera_getCoords(f32[3]);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
f32 mlAbsF(f32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 ml_normalizeAngle_f(f32);
s32 light_createNew(void);
void light_setPosition(s32, f32[3]);
void light_setRange(s32, f32 *);
void light_setColors(s32, u32[3]);
void light_setFlags(s32, s32);
void light_setEnabled(s32, s32);
s32 graphics_addProjectedPoint(s32);
void graphics_setProjectedPosition(u8, f32 *);

void chcablespark_getRotation(Actor *arg0, f32 *arg1);
void chcablespark_updateFacing(Actor *arg0);
s32 chcablespark_isPlayerFar(Actor *arg0);
s32 chcablespark_isPowerActive(Actor *arg0);
void chcablespark_snapToWall(Actor *this);
s32 chcablespark_hitPlayer(Actor *arg0);
void chcablespark_initLight(Actor *this);

void chcablespark_update(Actor *this);
void func_80105834(Actor *);
void chcablespark_draw(Actor *arg0, s32 arg1);
void chcablespark_free(u8 *arg0);
void chcablespark_init(Struct_ch_cablespark_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chcablespark_eventHandler(Actor *this, s32 event, Struct_chcablespark_eh_arg2 arg2);

u32 D_80800B70_chcablespark[2][3] = {
    { 192, 192, 255 },
    { 128, 128, 160 },
};

ActorData D_80800B88_chcablespark = {
    /*0x0*/ 0x2A4,
    /*0x2*/ 0x33D,
    /*0x4*/ 0x6B9,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcablespark_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chcablespark_draw,
    /*0x18*/ 0x708,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chcablespark_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcablespark_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x6403,
    /*0x40*/ chcablespark_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800BD0_chcablespark[3] = { 0x0013050C, 0x000D010C, 0x01190000 };
Struct_chcablespark_A48 D_80800BDC_chcablespark = { { 250.0f, 400.0f } };

ActorData* chcablespark_getActorData()
{
    return &D_80800B88_chcablespark;
}

void chcablespark_update(Actor *this) {
    s32 timerDone;
    s32 playerFar;
    s32 playerHit;

    this->unk64_24 = FALSE;
    if (chcablespark_isPowerActive(this)) {
        this->unk64_24 = TRUE;
        _subaddieaudioloop_update(this, this->position, this->unk70_10 == 3, D_80800BD0_chcablespark);
        timerDone = timer_reachedZero_dupe(&this->unk58);
        switch (this->unk70_10) {
            case 1:
                if (this->unk64_29) {
                    if (timerDone && _subaddiejoy_getButtonFrames(this, 1) == 1) {
                        func_80101FDC(this, 2);
                        this->unk58 = 0.25f;
                    }
                } else if (timerDone && !chcablespark_isPlayerFar(this)) {
                    func_80101FDC(this, 3);
                    this->unk58 = rand_fBounded(0.8f, 1.2f);
                    chcablespark_updateFacing(this);
                    light_setEnabled(this->actorData[6], 1);
                }
                break;
            case 2:
                if (timerDone) {
                    func_80101FDC(this, 3);
                    this->unk58 = 1.0f;
                    chcablespark_updateFacing(this);
                    light_setEnabled(this->actorData[6], 1);
                }
                break;
            case 3:
                playerFar = this->unk64_29 ? FALSE : chcablespark_isPlayerFar(this);
                playerHit = chcablespark_hitPlayer(this);
                light_setColors(this->actorData[6], D_80800B70_chcablespark[rand_percentChance(0.35f)]);
                if (timerDone || playerFar || playerHit) {
                    func_80101FDC(this, 1);
                    if (this->unk64_29) {
                        this->unk58 = rand_fBounded(1.2f, 1.4f);
                    } else {
                        this->unk58 = 2.0f;
                    }
                    light_setEnabled(this->actorData[6], 0);
                }
                break;
        }
    }
}

void chcablespark_init(Struct_ch_cablespark_arg0 *arg0) {
    arg0->unk18 = 0;
    arg0->unk58 = rand_fBounded(0, 2.0f);
    if ((((u32) arg0->unk76 >> 7) == 0x35) && (chcablespark_isPowerActive(arg0) != 0)) {
        _subaddieDll_entrypoint_4(arg0, 1);
    }
    chcablespark_snapToWall(arg0);
}

void chcablespark_free(u8 *arg0)
{
  u8 temp_a1;
  temp_a1 = *((u8 *) (((s8 *) arg0) + 0x18));
  if (temp_a1 != 0)
  {
    graphics_removeProjectedPoint(temp_a1 & 0xFF, temp_a1);
  }
}

s32 chcablespark_eventHandler(Actor *this, s32 event, Struct_chcablespark_eh_arg2 arg2) {
    f32 vec[3];
    f32 scale;

    switch (event) {
        case 0xA:
            this->unk64_24 = chcablespark_isPowerActive(this);
            if (this->unk74_7 == 0x35) {
                this->unk64_24 = FALSE;
                if (chcablespark_isPowerActive(this)) {
                    _subaddieDll_entrypoint_4(this, 1);
                    return 1;
                }
            }
            break;
        case 0x95:
            chcablespark_initLight(this);
            return 1;
        case 0x97:
            scale = 1.0f / this->scale;
            ml_vec3f_getVecFromYaw(vec, this->rotation[1], 150.0f * scale);
            vec[1] += 175.0f * scale;
            event_setVector(vec);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void chcablespark_draw(Actor *arg0, s32 arg1) {
    f32 sp34[3];

    arg0->unk64_20 = (s32)arg0->unk64_20 ^ 1;
    func_800DF830(1);
    modelRender_setAppendageVisibility(4, chcablespark_isPowerActive(arg0) ? 1 : 2);
    modelRender_drawModel(arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(0x6BC));
    arg0->unk7C_12 = modelRender_wasLastDrawVisible();
    if (arg0->unk70_10 == 3) {
        chcablespark_getRotation(arg0, sp34);
        modelRender_setAppendageVisibility(1, rand_iBounded(0, 4));
        modelRender_setPreDrawCallback(actor_preDraw, arg0);
        modelRender_drawModel(arg0->position, sp34, arg0->scale, NULL, actor_setSecondaryModel(arg0->marker));
        if (graphics_refreshPointProjection(*(u8 *)&arg0->actorData[0]) == 1 && arg0->unk64_20 && arg0->unk7C_12) {
            coords_setTargetRotation(sp34);
            func_800DF830(0);
            modelRender_drawModel(arg0->position, sp34, arg0->scale, NULL, asset_load(0x6BB));
        }
    }
}

void chcablespark_getRotation(Actor *arg0, f32 *arg1) {
    f32 cameraPosition[3];
    f32 toCamera[3];
    f32 direction[3];
    f32 side[3];
    f32 angle;

    angle = 0.0f;
    camera_getCoords(cameraPosition);
    ml_getdiff_vec3f(toCamera, arg0->position, cameraPosition);
    ml_getOffsetFromPitchYaw(direction, arg0->actorDataf[5], arg0->actorDataf[4], 100.0f);
    if (arg0->position[1] < cameraPosition[1]) {
        ml_vec3f_cross_product(side, direction, toCamera);
    } else {
        ml_vec3f_cross_product(side, toCamera, direction);
    }
    ml_getPitchFromVector(side, &angle);
    arg1[0] = arg0->actorDataf[5];
    arg1[1] = arg0->actorDataf[4];
    arg1[2] = ml_normalizeAngle_f(angle - 90.0f);
}

void chcablespark_updateFacing(Actor *arg0) {
    f32 sp2C[3];
    f32 sp24[2];
    f32 sp20;
    f32 sp1C;

    camera_getCoords(sp2C);
    ml_getAnglesBetween(arg0->position, sp2C, sp24);
    sp24[1] = ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], sp24[1]);
    sp24[0] = -sp24[0];
    sp1C = (mlAbsF(sp24[1]) > 45.0f) ? 0.0f : ((sp24[1] > 0) ? 15.0f : -15.0f);
    sp20 = (mlAbsF(sp24[0]) > 45.0f) ? 0.0f : ((sp24[0] < 0) ? 15.0f : -15.0f);
    arg0->actorDataf[4] = ml_normalizeAngle_f(arg0->rotation[1] + sp1C);
    arg0->actorDataf[5] = ml_normalizeAngle_f(sp20);
}

s32 chcablespark_isPlayerFar(Actor *arg0) {
    f32 playerPosition[3];

    if (arg0->unk74_7 == 0x35) {
        return FALSE;
    }
    player_getCachedCoords(playerPosition);
    return ml_vec3f_distance_sq(arg0->position, playerPosition) > 1000000.0f;
}

s32 chcablespark_isPowerActive(Actor *arg0) {
    switch ((s32)arg0->unk74_7 - 0x32) {
    case 1:
        if (flag_getValue(FLAG_0EB_MAGIC_POWER_SAUCER_OF_PERIL) == 0) return 0;
        break;
    case 2:
        if (flag_getValue(FLAG_0EC_MAGIC_POWER_DODGEM_DOME) == 0) return 0;
        break;
    case 3:
        if (flag_getValue(FLAG_18C_UNK) == 0) return 0;
        break;
    default:
        break;
    }
    return 1;
}

void chcablespark_snapToWall(Actor *this) {
    f32 front[3];
    f32 back[3];
    f32 hit[3];

    ml_vec3f_copy(front, this->position);
    ml_translateAngleDist(front, this->rotation[1], 100.0f);
    ml_vec3f_copy(back, this->position);
    ml_translateAngleDist(back, this->rotation[1], -50.0f);
    if (mapModel_checkFloorCollision(front, back, hit, this->unk14)) {
        ml_vec3f_copy(this->position, back);
        ml_translateAngleDist(this->position, this->rotation[1], this->scale * 5.0f);
        actor_updateMarkerTransform(this);
    }
}

s32 chcablespark_hitPlayer(Actor *arg0) {
    f32 center[3];
    f32 radius;
    f32 playerPosition[3];
    f32 playerRadius;
    s32 character;

    character = character_getActiveIndex();
    if (!character_canReadInput(character)) {
        return FALSE;
    }
    playerRadius = character_getFirstHitSpherePosition(character, playerPosition);
    ml_vec3f_copy(center, arg0->position);
    ml_translateAngleDist(center, arg0->rotation[1], arg0->scale * 40.0f);
    radius = arg0->scale * 50.0f;
    if (ml_isSphereTouchingSphere(center, radius, playerPosition, playerRadius) && character_checkInterrupt(character, 0x51) == 2) {
        _chelectricfence_spawnSpark(arg0, playerPosition);
        return TRUE;
    }
    return FALSE;
}

void chcablespark_initLight(Actor *this) {
    Struct_chcablespark_A48 sp28 = D_80800BDC_chcablespark;

    sp28.v[0] *= this->scale;
    sp28.v[1] *= this->scale;
    ((Struct_chcablespark_A48_a *)this)->unk30 = light_createNew();
    light_setColors(((Struct_chcablespark_A48_a *)this)->unk30, D_80800B70_chcablespark[0]);
    light_setPosition(((Struct_chcablespark_A48_a *)this)->unk30, this->position);
    light_setFlags(((Struct_chcablespark_A48_a *)this)->unk30, 0xB);
    light_setRange(((Struct_chcablespark_A48_a *)this)->unk30, sp28.v);
    light_setEnabled(((Struct_chcablespark_A48_a *)this)->unk30, this->unk70_10 == 3);
    ((Struct_chcablespark_A48_a *)this)->unk18 = graphics_addProjectedPoint(1);
    graphics_setProjectedPosition(((Struct_chcablespark_A48_a *)this)->unk18, this->position);
    ((Struct_chcablespark_A48_a *)this)->unk64_0 = chcablespark_isPowerActive(this);
    if (this->unk74_7 == 0x35) {
        ((Struct_chcablespark_A48_a *)this)->unk64_0 = 0;
    }
}
