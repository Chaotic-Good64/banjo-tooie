#include "common.h"

typedef struct { u8 pad0[0x76]; u16 unk76_15 : 9; u16 unk76_6 : 7; u8 pad78[4]; s16 unk7C; u8 pad7E[0x17]; u8 unk95_7 : 7; u8 unk95_0 : 1; } Struct_chtntbox;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chtntbox_Anim;

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 Model;
    s16 unk6;
    void *unk8;
    void (*update_func)(Actor* actor);
    void (*unk10_func)(Actor* actor);
    void (*unk14_func)(Actor* arg0, GraphicsBuffers* arg1);
    u16 unk18;
    u16 unk1A;
    f32 unk1C;
    s16 unk20;
    u16 unk22;
 union {
  struct {
   s16 unk24;
   s16 unk26;
  };
  s32 unk24w;
 };
    void (*destroy_func)(Actor* actor);
    void* (*unk2C_func)();
    u16 unk30;
    u16 unk32;
    void (*init_func)(Actor* actor);
 Actor* (*unk38_func)(void* arg0, s32 arg1, void* arg2, s32 arg3, Prop* arg4);
 union {
  struct {
   s16 unk3C;
   s16 unk3E;
  };
  s32 unk3Cw;
 };
    s32 (*eventHandler)(Actor* actor, ActorEventId arg1, s32 arg2);
    void *unk44;
} Struct_chtntbox_ActorData;

void chtntbox_update(Actor *this);
void func_80105834(Actor *);
void chtntbox_drawModel(Actor *, GraphicsBuffers *);
void chtntbox_spawnChildBox(Actor *);
void *func_80108ED0();
void chtntbox_init(Struct_chtntbox *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtntbox_eventHandler(Actor *, ActorEventId, s32);
void chtntbox_updateProjectile(Actor *actor);
void func_80101870(Actor *, GraphicsBuffers *);

s32 D_808008D0_chtntbox[9] = {
    0x000C0050, 0x00230200, 0x002B0100, 0x01190015, 0x00B300CC, 0x001D09BB, 0x00180000, 0x00090C00,
    0x0C000000,
};

s32 D_808008F4_chtntbox[17] = {
    0x001D09EA, 0x000E000F, 0x0014002D, 0x02580320, 0x001BFB50, 0xFC180024, 0x00230042, 0x002A0000,
    0x000200CC, 0x01330015, 0x00000059, 0x00160004, 0x00190001, 0x00060027, 0xFED4FED4, 0x012C012C,
    0x00000000,
};

s32 D_80800938_chtntbox[5] = { 0x00130413, 0x000D00E6, 0x01000001, 0x03E81964, 0x00000000 };

Struct_chtntbox_Anim D_8080094C_chtntbox[5] = {
    { 0.0f, 0, 0 },
    { 1.2f, 0x1EC, 68 },
    { 1.2f, 0x1EC, 2 },
    { 0.0f, 0, 0 },
    { 1.2f, 0x1EC, 68 },
};

s32 D_80800974_chtntbox[5] = { 0x00010000, 0x00000000, 0x00000000, 0x00030000, 0x00040000 };

Struct_chtntbox_ActorData D_80800988_chtntbox = {
    /*0x0*/ 0x9,
    /*0x2*/ 0x119,
    /*0x4*/ 0x68F,
    /*0x6*/ 1,
    /*0x8*/ D_8080094C_chtntbox,
    /*0xC*/ chtntbox_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chtntbox_drawModel,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x838,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtntbox_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x2411,
    /*0x40*/ chtntbox_eventHandler,
    /*0x44*/ D_80800974_chtntbox,
};

ActorData D_808009D0_chtntbox = {
    /*0x0*/ 0x3E,
    /*0x2*/ 0x200,
    /*0x4*/ 0x64B,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtntbox_updateProjectile,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.8f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x10,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800A18_chtntbox[9] = {
    0x001D06A3, 0x0014002D, 0x02580320, 0x00220066, 0x00800033, 0x004C001E, 0x00140014, 0x000D003C,
    0x00000000,
};

s32 D_80800A3C_chtntbox[15] = {
    0x001D09DD, 0x002B0100, 0x01660022, 0x01800200, 0x04800500, 0x00150000, 0x00990027, 0xFF9CFF9C,
    0x00640064, 0x00190000, 0x0007002D, 0x00FA015E, 0x0020C0C0, 0xC0C0011A, 0x00000000,
};

s32 D_80800A78_chtntbox[2] = { 0x001304AC, 0x00000000 };

s32 D_80800A80_chtntbox[18] = {
    0x01100015, 0x00000033, 0x002CFFE2, 0x003CFFE2, 0x001E0064, 0x001E001B, 0xFFEC001E, 0x000AFFF6,
    0x0000FFF6, 0x000A0000, 0x000A0022, 0x000F0019, 0x0023002E, 0x002B004C, 0x00800015, 0x006600B3,
    0x00160004, 0x00000000,
};

s32 D_80800AC8_chtntbox[4] = { 255, 255, 224, 0 };

ActorData* chtntbox_entrypoint_0()
{
    return &D_80800988_chtntbox;
}
ActorData* chtntbox_getActorData()
{
    return &D_808009D0_chtntbox;
}
void chtntbox_init(Struct_chtntbox *arg0) {
    arg0->unk7C = arg0->unk76_15 * 10 + 0x320;
    arg0->unk95_0 = 1;
}

f32 time_getDelta(void);
s32 actor_isAnimAt(Actor *, f32);
s32 func_8010C9B0(f32 *pos, s32 range);
s32 _subaddiejoy_getButtonFrames(Actor *, s32);
void func_80108B04(Actor *, u32);

void chtntbox_update(Actor *this) {
    s32 triggered;

    switch (this->unk70_10) {
        case 1:
            if (this->unk58 > 0.0f) {
                this->unk58 -= time_getDelta();
                break;
            }
            if (this->unk64_29) {
                triggered = _subaddiejoy_getButtonFrames(this, 1) == 1;
            } else {
                triggered = func_8010C9B0(this->position, this->unk74_7 * 10);
            }
            if (triggered) {
                func_80102424(this, 2);
            }
            break;
        case 2:
            if (actor_isAnimAt(this, 0.3f)) {
                func_80108B04(this, 0);
            }
            if (actor_isAnimStopped(this)) {
                func_80102424(this, 1);
                this->unk58 = 0.8f;
            }
            break;
    }
}

s32 player_isHitSphereNearActor(Actor *, s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void rumble_playEven(s32, f32, f32);
u32 character_getActiveIndex(void);
s32 actor_setStorageState(Actor*, s32);
void actor_mark_delete(Actor*);
void particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, void *);
void func_800E1610(s32, f32, f32, f32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void chtntbox_spawnDebris(Actor *, f32 *);
void chtntbox_spawnLight(s32, f32);

void chtntbox_spawnExplosion(Actor *actor, s32 arg1) {
    f32 sp34[3];

    ml_vec3f_copy(sp34, actor->position);
    sp34[1] += 80.0f;
    particleEmitter_spawnFromCommands(sp34, NULL, actor->scale * 1.2f, 4, D_808008D0_chtntbox);
    particleEmitter_spawnFromCommands(sp34, sp34, actor->scale * 1.2f, 0x10, D_808008F4_chtntbox);
    particleEmitter_spawnFromCommands(sp34, sp34, actor->scale, 0xA, D_80800A18_chtntbox);
    chtntbox_spawnDebris(actor, sp34);
    chtntbox_spawnLight((s32)sp34, 1.2f);
    _subaddieaudioquick_playSound(actor, sp34, D_80800938_chtntbox);
    func_800E1610(0, 20.0f, 0.9f, sp34);
    rumble_playEven(0, 2.0f, 0.25f);
    if (player_isHitSphereNearActor(actor, actor->scale * 300.0f)) {
        character_tryPositionalDamageInterrupt(character_getActiveIndex(), -1, 2, 5, actor->position);
    }
    if (!actor_setStorageState(actor, 3)) {
        actor_mark_delete(actor);
    }
}

s32 chtntbox_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    void *unused = &arg2;

    switch (event) {
    case 0x40:
        chtntbox_spawnExplosion(actor, arg2);
        break;
    case 0x3D:
        chtntbox_spawnChildBox(actor);
        break;
    default:
        return 0;
    }
    return 1;
}

void actor_setRenderSettings(Actor *);
void func_800DF830(s32);
s32 _subaddiefade_getAlpha(Actor *);
void modelRender_setEnvAlpha(s32);
f32 *actor_getRenderRotation(Actor *);
void *asset_load(s32);
void modelRender_drawModel(f32 *, f32 *, f32, f32 *, s32);
void chtntbox_drawModel(Actor *actor, GraphicsBuffers *gfx) {
    void *asset;
    f32 *rotation;
    s32 fade;

    func_80101870(actor, gfx);
    if (!actor->unk7C_12) {
        return;
    }
    actor_setRenderSettings(actor);
    func_800DF830(3);
    fade = _subaddiefade_getAlpha(actor);
    modelRender_setEnvAlpha(fade);
    rotation = actor_getRenderRotation(actor);
    asset = asset_load(0x6AC);
    modelRender_drawModel(actor->position, rotation, actor->scale * 0.25f, NULL, (s32)asset);
}

s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
f32 rand_fBounded(f32, f32);

void chtntbox_spawnDebris(Actor *this, f32 *pos) {
    s32 e = func_800B53A4(8);
    f32 sp60[3];
    s32 i;

    for (i = 0; i < 8; i++) {
        ml_vec3f_getVecFromYaw(sp60, i * 45.0f, rand_fBounded(60.0f, 80.0f));
        ml_vec3f_add(sp60, pos);
        func_800BABB8(e, sp60, pos, 0.6f, D_80800A3C_chtntbox);
    }
}

Actor *actor_spawnChild(s32, Actor **);
void player_getCachedCoords(f32 *);
f32 actor_getModelRadius(Actor *);
f32 ml_get_dist_horiz_vec3f(f32 *, f32 *);
f32 ml_max_f(f32, f32);
f32 func_80102D78(Actor *, f32 *);
f32 sqrtf(f32);
void ml_getOffsetFromPitchYaw(f32 *, f32, f32, f32);
void _subaddiefade_getColor(Actor *, s32 *);
void _subaddiefade_setColor(Actor *, s32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);

void chtntbox_spawnChildBox(Actor *this) {
    Actor *box;
    f32 dist;
    f32 dy;
    s32 pad2[2];
    f32 speed;
    s32 fade[4];

    box = actor_spawnChild(0x200, &this);
    player_getCachedCoords(box->actorDataf);
    box->position[1] += 180.0f;
    speed = actor_getModelRadius(this);
    dist = ml_max_f(speed, ml_get_dist_horiz_vec3f(box->position, box->actorDataf));
    dy = box->position[1] - box->actorDataf[1];
    if (dy <= -dist) {
        dy = dist - 10.0f;
    }
    box->rotation[1] = func_80102D78(box, box->actorDataf);
    ml_getOffsetFromPitchYaw(&box->actorDataf[4], 45.0f, box->rotation[1], sqrtf((dist * dist * 3800.0f) / (dist + dy)));
    _subaddiefade_getColor(this, fade);
    _subaddiefade_setColor(box, fade);
    _subaddieaudioquick_playSound(this, box->position, D_80800A78_chtntbox);
}

s32 player_isHitSphereNearActor(Actor *, s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void rumble_playEven(s32, f32, f32);
void actor_mark_delete(Actor*);
s32 actor_updateMovement(Actor *, s32);
void particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, void *);
void func_800E1610(s32, f32, f32, f32 *);
s32 mapModel_isInsideBounds(f32 *);
void chtntbox_spawnSmoke(Actor *);
void chtntbox_spawnLight(s32, f32);

void chtntbox_updateProjectile(Actor *actor) {
    f32 delta = time_getDelta();
    f32 sp30[3];

    actor->rotation[0] += 750.0f * delta;
    actor->rotation[2] += 40.0f * delta;
    chtntbox_spawnSmoke(actor);
    if (actor_updateMovement(actor, 0x400007) & 0x20) {
        ml_vec3f_copy(sp30, actor->position);
        sp30[1] += 80.0f;
        particleEmitter_spawnFromCommands(sp30, NULL, actor->scale, 4, D_808008D0_chtntbox);
        particleEmitter_spawnFromCommands(sp30, sp30, actor->scale, 0x10, D_808008F4_chtntbox);
        chtntbox_spawnLight((s32)sp30, 1.0f);
        _subaddieaudioquick_playSound(actor, sp30, D_80800938_chtntbox);
        func_800E1610(0, 20.0f, 0.9f, actor->position);
        rumble_playEven(0, 2.0f, 0.25f);
        if (player_isHitSphereNearActor(actor, 0xA0)) {
            func_80090494(5, actor->position);
        }
        actor_mark_delete(actor);
    } else if (!mapModel_isInsideBounds(actor->position)) {
        actor_mark_delete(actor);
    } else {
        actor->actorDataf[5] += -3800.0f * delta;
    }
}

s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void particleEmitter_setAsset(s32, s32);

void chtntbox_spawnSmoke(Actor *this) {
    s32 e = func_800BABB8(0, this->position, NULL, 1.4f, D_80800A80_chtntbox);

    particleEmitter_setAsset(e, (func_8001211C() & 1) ? 0x9E3 : 0x9E2);
    particleEmitter_emitN(e, 1);
}

s32 light_createNew(void);
void light_setPosition(s32, f32[3]);
void light_setColors(s32, u32[3]);
void light_setNearFar(s32, f32, f32);
s32 _chlightfader_updateLight(s32, f32, s32);

void chtntbox_spawnLight(s32 arg0, f32 arg1) {
    s32 temp_v0;

    temp_v0 = light_createNew();
    light_setPosition(temp_v0, arg0);
    light_setColors(temp_v0, D_80800AC8_chtntbox);
    light_setNearFar(temp_v0, arg1 * 400.0f, arg1 * 800.0f);
    _chlightfader_updateLight(temp_v0, 1.4f, 5);
}
