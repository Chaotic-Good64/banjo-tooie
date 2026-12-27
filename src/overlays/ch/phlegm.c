#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x64];
    u32 pad64_21 : 11;
    u32 unk64_20 : 1;
    u32 pad64_0 : 20;
} Struct_chphlegm_24;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chphlegm_5E4_arg2;

s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 func_80103140(Actor *, u32, u16);
s32 collision_findLineHit(f32 *, f32 *, f32 *, s32);
f32 func_800F3780(f32, void *, s16);
s32 _suchase_isNearestActor(Actor *);
s32 actor_updateMovement(Actor *, s32);
f32 time_getDelta(void);
f32 ml_normalizeAngle_f(f32);
s32 actor_disableCollision(Actor *);
f32 ml_vec3f_magnitude(f32 *);
void actor_mark_delete(Actor *);
Actor *actor_spawnChild(s32, Actor **);
void actor_setScale(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
s32 actor_enableCollision(Actor *);
void func_80102424(Actor *, s32);
s16 player_canCachedPlayerReadInput(void);
f32 _subaddiejoy_updateStickMovement(Actor *, f32 *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
s32 timer_reachedZero_dupe(f32 *);
s32 _subaddiefind_findActorsByPropId(s32, Actor **, s32);
f32 actor_getAnimTimer(Actor *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void activePlayer_getCoords(f32 *);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_set_length(f32 *, f32);
int rand_percentChance(f32);
f32 func_8010CD28(Actor *);
f32 rand_fBounded(f32, f32);
void _chbaddiesetup_addCallbackWithFiveArgs(s32, s32, s32, s32, s32, s32);
void _chexploder_queueAtMarkerPosition(Actor *, f32 *, s32);
void _chexploder_setAppendageVisibility(Actor *, s32, s32);
void _chexploder_setActivePieces(Actor *, void *);
void actor_getCenterPosition(Actor *, f32 *);
s32 _subaddiefind_countActorsByPropId(s32);
void _subaddiefade_startFadeOut(Actor *);
void *event_getPointerArg(void);
void _spawnQueue_bundleWithYaw_f32();
void particleEmitter_setAsset(s32, s32);
void player_getCachedCoords(f32*);
s32 gctransitionDll_isMapTransitionActive();
void func_80101FDC(Actor*, u32);
s32 character_getFloorProperties(s32);
u32 character_getActiveIndex(void);
s32 flag_getValue(GameFlag index);
int position_isWithinRangeOf(f32*, f32, f32[3]);
void flag_setValueTrue(GameFlag);
s32 _subaddiedialog_show(ActorMarker*, u32, u32, f32*, u32);
void func_80108B04(Actor*, u32);
s32 timer_reachedZero(f32*);

void chphlegm_spawnParticles(Actor *this, f32 arg1, s32 arg2);
void chphlegm_spawnScaledParticles(Actor *this, s32 arg1);
void chphlegm_spawnRock(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chphlegm_Anim;

void chphlegm_actor398_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chphlegm_actor398_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chphlegm_actor398_eventHandler(Actor *actor, s32 event, Struct_chphlegm_5E4_arg2 arg2);
void chphlegm_actor399_update(Actor *actor);
void chphlegm_actor399_draw(s32 arg0, s32 arg1);
void chphlegm_actor399_init(Actor *this);
s32 chphlegm_actor399_eventHandler(Actor *this, s32 event, Struct_chphlegm_5E4_arg2 arg2);
void chphlegm_actor3A0_update(Actor *arg0);
void func_8010A730(Actor *, GraphicsBuffers *);
void chphlegm_actor3A0_init(s32 arg0);
s32 chphlegm_actor3A0_eventHandler(Actor *actor, s32 event, Struct_chphlegm_5E4_arg2 arg2);

Struct_chphlegm_Anim D_80800B40_chphlegm[3] = {
    { 0.0f, 0, 0 },
    { 0.87f, 0x1BC, 2 },
    { 0.55f, 0x1BD, 1 },
};

ActorData D_80800B58_chphlegm = {
    /*0x0*/ 0x2FB,
    /*0x2*/ 0x398,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chphlegm_actor398_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0x752F,
    /*0x1C*/ 0.8f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x14,
    /*0x26*/ 0x404,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chphlegm_actor398_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8040,
    /*0x3E*/ 0,
    /*0x40*/ chphlegm_actor398_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800BA0_chphlegm = {
    /*0x0*/ 0x2FC,
    /*0x2*/ 0x399,
    /*0x4*/ 0x6DD,
    /*0x6*/ 1,
    /*0x8*/ D_80800B40_chphlegm,
    /*0xC*/ chphlegm_actor399_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chphlegm_actor399_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.8f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x314,
    /*0x26*/ 0x524,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chphlegm_actor399_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0xF,
    /*0x40*/ chphlegm_actor399_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800BE8_chphlegm = {
    /*0x0*/ 0x30A,
    /*0x2*/ 0x3A0,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chphlegm_actor3A0_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0xE5,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chphlegm_actor3A0_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chphlegm_actor3A0_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80800C30_chphlegm[8] = { 0.0f, 0.75f, 0.3f, 0.5f, 0.8f, 1.0f, 1.0f, 0.75f };

u8 D_80800C50_chphlegm[12] = {
    0, 68, 0, 69, 0, 70, 0, 71,
    0, 72, 255, 255,
};

s32 D_80800C5C_chphlegm[11] = {
    0x00140016, 0x17820022, 0x00190033, 0x000C0019, 0x002B0099, 0x00CC002D, 0x02580320, 0x00070000,
    0x000E000A, 0x00140A1A, 0x00000000,
};

s32 D_80800C88_chphlegm[4] = { 0x0013041F, 0x0002000D, 0x00F3010C, 0x00000000 };

s32 D_80800C98_chphlegm[11] = {
    0x00161200, 0x00220019, 0x0033000C, 0x0019002B, 0x004C0066, 0x00150019, 0x0099000E, 0x000A001E,
    0x001BFE70, 0xFED4021A, 0x00000000,
};

s32 D_80800CC4_chphlegm[5] = { 0x00130538, 0x00020016, 0x7530000D, 0x00F3010C, 0x00000000 };
f32 D_80800CD8_chphlegm[3] = { 0.0f, 8000.0f, -1500.0f };

ActorData* chphlegm_actor398_getActorData()
{
    return &D_80800B58_chphlegm;
}

ActorData* chphlegm_actor399_getActorData()
{
    return &D_80800BA0_chphlegm;
}

ActorData* chphlegm_actor3A0_getActorData()
{
    return &D_80800BE8_chphlegm;
}

void chphlegm_actor398_init(Actor *this) {
    if (rand_percentChance(0.5f)) {
        *(f32 *)((u8 *)this + 0x50) = 600.0f;
    } else {
        *(f32 *)((u8 *)this + 0x50) = -600.0f;
    }
    if (rand_percentChance(0.5f)) {
        *(f32 *)((u8 *)this + 0x54) = 50.0f;
    } else {
        *(f32 *)((u8 *)this + 0x54) = -50.0f;
    }
    if (((Struct_chphlegm_24 *)this)->unk64_20) {
        actor_disableCollision(this);
    }
}

void chphlegm_actor398_update(Actor *actor) {
    s32 collision;
    f32 delta;
    s32 model;

    switch (actor->unk70_10) {
        case 1:
            collision = actor_updateMovement(actor, 0x404007);
            delta = time_getDelta();
            model = actor->unk64_20 ? 0x95C : 0x95D;
            chphlegm_spawnScaledParticles(actor, model);
            actor->rotation[0] = ml_normalizeAngle_f(actor->rotation[0] + delta * actor->unk50);
            actor->rotation[1] = ml_normalizeAngle_f(actor->rotation[1] + delta * actor->unk54);
            if (collision & 0x28) {
                chphlegm_spawnParticles(actor, -20.0f, model);
                actor_disableCollision(actor);
                func_80101FDC(actor, 2);
                _subaddiefade_startFadeOut(actor);
                if (actor->unk64_20) {
                    func_80108B04(actor, 0);
                }
            }
            if (!actor->unk64_19 && (actor->position[1] < -2000.0f || ml_vec3f_magnitude(actor->position) > 20000.0f)) {
                actor_mark_delete(actor);
            }
            break;
        case 2:
            actor->position[1] -= actor->scale * time_getDelta() * 25.0f;
            break;
    }
}

s32 chphlegm_actor398_eventHandler(Actor *actor, s32 event, Struct_chphlegm_5E4_arg2 arg2) {
    Actor *other;
    ActorMarker *marker;

    switch (event) {
        case 0x3D:
            other = actor_spawnChild(0x399, &actor);
            actor_setScale(other, actor->scale);
            break;
        case 0x40:
            marker = *(ActorMarker **)&arg2;
            actor_disableCollision(actor);
            chphlegm_spawnParticles(actor, 0.0f, 0x95D);
            if (marker->unk24_22) {
                actor_mark_delete(actor);
            }
            break;
        case 0x95:
            func_80103140(actor, (u16)(actor->unk64_20 ? 0x6DC : 0x876), 0);
            break;
        default:
            return 0;
    }
    return 1;
}

void chphlegm_actor399_init(Actor *this) {
    u8 *p = (u8 *)this;

    *(f32 *)(p + 0x48) = *(f32 *)(p + 0x54) = func_8010CD28(this);
    *(f32 *)(p + 0x24) = *(f32 *)(p + 0x38) * 150.0f;
    *(f32 *)(p + 0x58) = rand_fBounded(0.8f, 1.0f);
}

void chphlegm_actor399_update(Actor *actor) {
    f32 above[3];
    f32 position[3];
    f32 unused[3];
    f32 distance;
    Actor *others[10];
    s32 count;
    s32 total;
    s32 i;
    f32 speed;

    switch (actor->unk70_10) {
        case 1:
            if (actor_isAnimStopped(actor)) {
                actor_enableCollision(actor);
                func_80102424(actor, 2);
            }
            break;
        case 2:
            if (!player_canCachedPlayerReadInput()) {
                break;
            }
            if (actor->unk64_29) {
                speed = _subaddiejoy_updateStickMovement(actor, &actor->unk54, 3);
            } else {
                speed = 1.0f;
                actor->unk54 = func_8010CD28(actor);
            }
            func_80102BF8(actor, 0.15f, 120.0f, 360.0f);
            if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG) && timer_reachedZero_dupe(&actor->unk58)) {
                total = _subaddiefind_findActorsByPropId(0x399, others, 10);
                count = total;
                for (i = 0; i < total; i++) {
                    if (!others[i]->unk64_30) {
                        count--;
                    }
                }
                if (actor->unk64_29 || count < 4 || _suchase_isNearestActor(actor)) {
                    distance = time_getDelta() * (actor->actorDataf[3] * speed) * func_800F3780(actor_getAnimTimer(actor), D_80800C30_chphlegm, 4);
                    ml_vec3f_copy(position, actor->position);
                    ml_translateAngleDist(position, actor->rotation[1], distance);
                    position[1] -= 80.0f;
                    ml_vec3f_copy(above, position);
                    above[1] = actor->position[1] + 100.0f;
                    if (collision_findLineHit(above, position, unused, actor->unk14)) {
                        ml_vec3f_copy(actor->position, position);
                    }
                }
            }
            break;
    }
}

s32 chphlegm_actor399_eventHandler(Actor *this, s32 event, Struct_chphlegm_5E4_arg2 arg2) {
    s32 pos[3];
    Actor *exploder;

    switch (event) {
        case 0x40:
            if (_subaddiefind_countActorsByPropId(this->unk6C_9) == 1) {
                actor_getCenterPosition(this, (f32 *)pos);
                _chbaddiesetup_addCallbackWithFiveArgs((s32)_spawnQueue_bundleWithYaw_f32, 3, pos[0], pos[1], pos[2], *(s32 *)&this->rotation[1]);
            }
            chphlegm_spawnParticles(this, -10.0f, 0x95C);
            _chexploder_queueAtMarkerPosition(this, (**(Actor ***)&arg2)->position, 0x1C);
            break;
        case 0x90:
            exploder = actorList_getFromMarker(event_getPointerArg());
            _chexploder_setAppendageVisibility(exploder, 3, 0);
            _chexploder_setAppendageVisibility(exploder, 4, 1);
            _chexploder_setActivePieces(exploder, D_80800C50_chphlegm);
            _subaddiefade_startFadeOut(exploder);
            break;
        default:
            return 0;
    }
    return 1;
}

void chphlegm_actor399_draw(s32 arg0, s32 arg1) {
    modelRender_setAppendageVisibility(3, 1);
    modelRender_setAppendageVisibility(4, 0);
    func_80101870(arg0, arg1);
}

void chphlegm_spawnParticles(Actor *this, f32 arg1, s32 arg2) {
    f32 v[3];
    s32 p;

    ml_vec3f_copy(v, this->position);
    v[1] += *(f32 *)((u8 *)this + 0x38) * arg1;
    p = func_800B53A4(0xA);
    particleEmitter_setAsset(p, arg2);
    func_800BABB8(p, this->position, v, *(f32 *)((u8 *)this + 0x38), D_80800C5C_chphlegm);
    _subaddieaudioquick_playSound(this, this->position, D_80800C88_chphlegm);
}

void chphlegm_spawnScaledParticles(Actor *this, s32 arg1) {
    s32 p;

    p = func_800B53A4(2);
    particleEmitter_setAsset(p, arg1);
    func_800BABB8(p, this->position, NULL, this->scale, D_80800C98_chphlegm);
}

void chphlegm_actor3A0_init(s32 arg0) 
{
}

void chphlegm_actor3A0_update(Actor *arg0) {
    s32 floor;

    player_getCachedCoords(arg0->actorDataf);
    switch (arg0->unk70_10) {
        case 1:
            if (!gctransitionDll_isMapTransitionActive()) {
                func_80101FDC(arg0, 2);
            }
            break;
        case 2:
            floor = character_getFloorProperties(character_getActiveIndex());
            if (!flag_getValue(FLAG_1A6_UNK) && position_isWithinRangeOf(arg0->position, 1000.0f, arg0->actorDataf)) {
                flag_setValueTrue(FLAG_1A6_UNK);
                _subaddiedialog_show(arg0->marker, 0x1800, 4, NULL, 0x57);
            }
            if ((floor & 0x08000000) && activePlayer_canReadInput()) {
                if (!flag_getValue(FLAG_170_UNK)) {
                    flag_setValueTrue(FLAG_170_UNK);
                    _subaddiedialog_show(arg0->marker, 0x17FF, 4, NULL, 0x57);
                    func_80101FDC(arg0, 4);
                } else {
                    func_80108B04(arg0, 0);
                    func_80101FDC(arg0, 3);
                    arg0->unk58 = rand_fBounded(3.0f, 4.0f);
                }
            }
            break;
        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                func_80101FDC(arg0, 2);
            }
            break;
    }
}

s32 chphlegm_actor3A0_eventHandler(Actor *actor, s32 event, Struct_chphlegm_5E4_arg2 arg2) {
    switch (event) {
        case 0x3D:
            chphlegm_spawnRock(actor);
            break;
        case 0x2E:
            func_80101FDC(actor, 2);
            break;
        case 0x95:
            func_80101FDC(actor, 1);
            break;
        default:
            return 0;
    }
    return 1;
}

void chphlegm_spawnRock(Actor *actor) {
    f32 end[3];
    f32 start[3];
    f32 player[3];
    Actor *rock;

    _subaddieaudioquick_playSound(actor, D_80800CD8_chphlegm, D_80800CC4_chphlegm);
    activePlayer_getCoords(player);
    ml_vec3f_copy(start, player);
    ml_vec3f_copy(end, player);
    end[1] += 2500.0f;
    rock = func_80108528(0x398, end, 0, &actor);
    actor_setScale(rock, rand_fBounded(3.0f, 4.0f));
    ml_getdiff_vec3f(&rock->actorDataf[4], start, end);
    ml_vec3f_set_length(&rock->actorDataf[4], 3500.0f);
    rock->unk64_19 = TRUE;
}
