#include "common.h"

void _chbaddiesetup_addCallbackWithFiveArgs(s32, s32, s32, s32, s32, s32);
void *refPoints_getBuffer(void);
void refPoints_getPosition(void *, s32, f32 *);
void particleEmitter_setColorRgba(s32, s32 *);
void func_800BA670(s32, s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void _spawnQueue_bundleWithYaw_f32();
f32 time_getDelta(void);
u32 character_getActiveIndex(void);
f32 character_getCoordVertical(s32);
s32 _subaddiejoy_getButtonFrames(Actor *, s32);
s32 actor_isWithinHorizontalRangeOfPlayer(f32 *, s32);
void func_80102424(Actor *, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
s32 actor_setStorageState(Actor *, s32);
f32 actor_getAnimTimer(Actor *);
s32 actor_hasStorageState(Actor *);
void modelRender_setAppendageVisibility(s32, s32);
void func_80101870(Actor *, GraphicsBuffers *);
s32 func_800B53A4(s32);
void particleEmitter_emitN(s32, s32);
s32 func_8001211C(void);
s32 actor_disableCollision(Actor *);
s32 actor_shouldDropReward(Actor *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void event_setVector(f32 *);

void chwallsnakebaddy_die(Actor *actor, ActorMarker *arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chwallsnakebaddy_Anim;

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
} Struct_chwallsnakebaddy_ActorData;

void chwallsnakebaddy_update(Actor *actor);
void func_80105834(Actor *);
void chwallsnakebaddy_draw(Actor *actor, GraphicsBuffers *buffers);
void *func_80108ED0();
void chwallsnakebaddy_init();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chwallsnakebaddy_eventHandler(Actor *actor, s32 event, s32 arg2);

Struct_chwallsnakebaddy_Anim D_808006A0_chwallsnakebaddy[8] = {
    { 0.0f, 0, 0 },
    { 2.2f, 0x1A5, 68 },
    { 2.2f, 0x1A5, 2 },
    { 2.2f, 0x1A6, 2 },
    { 2.7f, 0x1A4, 2 },
    { 2.7f, 0x1AB, 2 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
};

s32 D_808006E0_chwallsnakebaddy[5] = { 0x00010000, 0x00000000, 0x00000000, 0x00060004, 0x00070000 };
s32 D_808006F4_chwallsnakebaddy[3] = { 0x001304B7, 0x00167D00, 0x00000000 };
s32 D_80800700_chwallsnakebaddy[4] = { 0x001304B6, 0x00167D00, 0x000D00F3, 0x010C0000 };
s32 D_80800710_chwallsnakebaddy[4] = { 0x001304B7, 0x00167FF8, 0x000A00CC, 0x00000000 };

s32 D_80800720_chwallsnakebaddy[12] = {
    0x001D09DD, 0x002B0199, 0x01CC0022, 0x01800200, 0x02000280, 0x00150000, 0x00260019, 0x00000007,
    0x002CFFCE, 0x000AFFCE, 0x00320032, 0x00320000,
};

s16 D_80800750_chwallsnakebaddy[6] = { 0x06E0, 0x06E1, 0x06E2, 0x06E4, 0x06E3, 0x0000 };
u8 D_8080075C_chwallsnakebaddy[8] = { 8, 2, 2, 2, 1, 0, 0, 0 };

s32 D_80800764_chwallsnakebaddy[10] = {
    0x002B0200, 0x0280002D, 0x015E01C2, 0x002700C8, 0x00C80190, 0x0190001B, 0xFC18FCE0, 0x002300CC,
    0x000C0014, 0x00000000,
};

s32 D_8080078C_chwallsnakebaddy[3] = { 0x000C0064, 0x0020468E, 0x00BE0000 };
s32 D_80800798_chwallsnakebaddy[1] = { 0x5F960AE6 };
s32 D_8080079C_chwallsnakebaddy[3] = { 0x0013041F, 0x00164268, 0x00000000 };
s32 D_808007A8_chwallsnakebaddy[3] = { 0x00130415, 0x00164268, 0x00000000 };

Struct_chwallsnakebaddy_ActorData D_808007B4_chwallsnakebaddy = {
    /*0x0*/ 0x159,
    /*0x2*/ 0x111,
    /*0x4*/ 0x666,
    /*0x6*/ 1,
    /*0x8*/ D_808006A0_chwallsnakebaddy,
    /*0xC*/ chwallsnakebaddy_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chwallsnakebaddy_draw,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x22,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chwallsnakebaddy_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8030,
    /*0x3E*/ 0x2411,
    /*0x40*/ chwallsnakebaddy_eventHandler,
    /*0x44*/ D_808006E0_chwallsnakebaddy,
};

void chwallsnakebaddy_update(Actor *actor) {
    f32 height;

    switch (actor->unk70_10) {
        case 1:
            if (actor->unk58 > 0.0f) {
                actor->unk58 -= time_getDelta();
            } else {
                height = character_getCoordVertical(character_getActiveIndex());
                if ((actor->unk64_29 && (_subaddiejoy_getButtonFrames(actor, 1) == 1)) || (!actor->unk64_29 && actor_isWithinHorizontalRangeOfPlayer(actor->position, actor->unk74_7))) {
                    if ((height <= actor->position[1]) ? (actor->position[1] - 500.0f <= height) : (height <= actor->position[1] + 360.0f)) {
                        func_80102424(actor, (height <= actor->position[1]) ? 2 : 3);
                        _subaddieaudioquick_playSound(actor, actor->position, D_808006F4_chwallsnakebaddy);
                    }
                }
            }
            break;
        case 2:
        case 3:
            if (actor_isAnimAt(actor, 0.18f) || actor_isAnimAt(actor, 0.31f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80800700_chwallsnakebaddy);
            }
            if (actor_isAnimAt(actor, 0.6f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80800710_chwallsnakebaddy);
            }
            if (actor_isAnimAt(actor, 0.999f)) {
                func_80102424(actor, 1);
                actor->unk58 = 0.4f;
            }
            break;
        case 4:
        case 5:
            if (actor_isAnimStopped(actor)) {
                actor_setStorageState(actor, 3);
            }
            if (actor_getAnimTimer(actor) > 0.7f) {
                actor->unk64_19 = FALSE;
            }
            break;
    }
}

void chwallsnakebaddy_draw(Actor *actor, GraphicsBuffers *buffers) {
    s32 i;
    s32 emitter;
    f32 position[3];
    s32 dying;
    s32 smoke;
    s32 pad;

    dying = ((actor->unk70_10 == 4) || (actor->unk70_10 == 5)) ? TRUE : FALSE;
    modelRender_setAppendageVisibility(3, ((actor->unk70_10 == 1) || actor_hasStorageState(actor)) ? FALSE : TRUE);
    modelRender_setAppendageVisibility(4, dying ^ 1);
    modelRender_setAppendageVisibility(5, dying);
    func_80101870(actor, buffers);
    if (actor->unk7C_12) {
        if (actor->unk64_20) {
            actor->unk64_20 = FALSE;
            actor->unk64_19 = TRUE;
            refPoints_getPosition(refPoints_getBuffer(), 4, position);
            for (i = 0; i < 5; i++) {
                emitter = func_800B53A4(D_8080075C_chwallsnakebaddy[i]);
                func_800BA670(emitter, D_80800750_chwallsnakebaddy[i]);
                func_800BABB8(emitter, position, position, actor->scale, D_80800764_chwallsnakebaddy);
                particleEmitter_emitN(emitter, D_8080075C_chwallsnakebaddy[i]);
            }
            emitter = func_800B53A4(5);
            func_800BABB8(emitter, position, NULL, actor->scale, D_80800720_chwallsnakebaddy);
            func_800BABB8(emitter, position, NULL, actor->scale, D_8080078C_chwallsnakebaddy);
            particleEmitter_emitN(emitter, 5);
        }
        if (actor->unk64_19) {
            if (actor_hasStorageState(actor)) {
                actor->unk64_19 = FALSE;
            }
            refPoints_getPosition(refPoints_getBuffer(), 4, position);
            if ((func_8001211C() & 1) == 1) {
                smoke = func_800B53A4(1);
                func_800BABB8(smoke, position, NULL, actor->scale * 0.35f, D_80800720_chwallsnakebaddy);
                particleEmitter_setColorRgba(smoke, D_80800798_chwallsnakebaddy);
                particleEmitter_emitN(smoke, 1);
            }
        }
    }
}

void chwallsnakebaddy_die(Actor *actor, ActorMarker *arg1) {
    f32 position[3];

    actor->unk64_20 = TRUE;
    actor_disableCollision(actor);
    func_80102424(actor, (actor->unk70_10 == 2) ? 4 : 5);
    _subaddieaudioquick_playSound(actor, actor->position, D_8080079C_chwallsnakebaddy);
    _subaddieaudioquick_playSound(actor, actor->position, D_808007A8_chwallsnakebaddy);
    if (actor_shouldDropReward(actor)) {
        ml_vec3f_copy(position, actor->position);
        ml_translateAngleDist(position, actor->rotation[1], 60.0f);
        _chbaddiesetup_addCallbackWithFiveArgs((s32)_spawnQueue_bundleWithYaw_f32, 3, *(s32 *)&position[0], *(s32 *)&position[1], *(s32 *)&position[2], *(s32 *)&actor->rotation[1]);
    }
}

s32 chwallsnakebaddy_eventHandler(Actor *actor, s32 event, s32 arg2) {
    f32 direction[3];

    switch (event) {
        case 0x40:
            chwallsnakebaddy_die(actor, *(ActorMarker **)&arg2);
            break;
        case 0x97:
            ml_vec3f_getVecFromYaw(direction, actor->rotation[1], 150.0f);
            event_setVector(direction);
            break;
        default:
            return 0;
    }
    return 1;
}

void chwallsnakebaddy_init()
{
    actor_updateShadowFromFloor();
}

ActorData* chwallsnakebaddy_getActorData()
{
    return &D_808007B4_chwallsnakebaddy;
}
