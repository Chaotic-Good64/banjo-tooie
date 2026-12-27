#include "ch/hellterskelter.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
} Struct_chhellterskelter_4D0;

void _chshockjump_spawnDebris(ActorMarker *);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 timer_reachedZero_dupe(f32 *);
f32 rand_fBounded(f32, f32);
u32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
s32 character_canReadInput(s32);
s32 character_pushOutOfSphere(s32, f32 *, f32, f32);
s32 player_isCachedWithinRange(f32 *, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _subaddieaudioloop_updateNear(Actor *, f32 *, s32, s32, s32 *);
void func_80101FDC(Actor *, u32);
s32 actor_hasPassedPathProgress(Actor*, f32);
s32 actor_isAtPathEnd(Actor *);
void actor_mark_delete(Actor *);
s32 _nodeprop_findByActorIdAndActorPosition(s32, Actor *);
void ml_vec3s_to_vec3f(f32 *, s16 *);
void func_80108B04(Actor *, u32);
s32 _capod_hasUcamPassedTime(f32 arg0);
s32 _subaddiefind_linkActorByVariant(Actor *, s32, s32);
Struct_chhellterskelter_4D0 *actor_getPathState(Actor *);
s32 rand_percentChance(f32);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void ml_translateAngleDist(f32 *, f32, f32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
Actor *actor_spawnWithPitchYaw(s32 id, f32 *pos, f32 *rot);
Actor *func_80108528(s32 id, f32 *pos, s32 arg2, Actor **ref);
void actor_setPathSpeed(Actor *, f32);
void actor_setScale(Actor *, f32);
void _subaddiefade_startFadeIn(Actor *);
void _chappearfx_queueSpawn(Actor *, u32, u32, f32);

void chhellterskelter_spawnTrailParticles(Actor *this);
void chhellterskelter_playImpactEffects(Actor *this);
void chhellterskelter_playEndEffects(Actor *this);
void chhellterskelter_spawnActor(Actor *this, s32 id);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chhellterskelter_Anim;

void chhellterskelter_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chhellterskelter_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chhellterskelter_eventHandler(Actor *this, s32 event, s32 arg2);
extern u8 D_8011A270[];
void _chswitch_update(Actor *);
void chhellterskelter_actor33B_init(s32 arg0);
void chhellterskelter_actor33B_eventHandler(s32 actor, s32 event, s32 arg2);
void func_80102EC0(Actor *);
void chhellterskelter_updatePathAndFall(Actor *actor);
void *func_80108ED0();
void chhellterskelter_actor33A_init(s32 arg0);

Struct_chhellterskelter_Anim D_808007B0_chhellterskelter[3] = {
    { 0.0f, 0, 0 },
    { 10.53f, 0x100, 0x400 },
    { 10.53f, 0x100, 0 },
};

ActorData D_808007C8_chhellterskelter = {
    /*0x0*/ 0x2A0,
    /*0x2*/ 0x339,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chhellterskelter_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chhellterskelter_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chhellterskelter_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800810_chhellterskelter = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x33B,
    /*0x4*/ 0x752,
    /*0x6*/ 1,
    /*0x8*/ D_8011A270,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chhellterskelter_actor33B_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chhellterskelter_actor33B_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800858_chhellterskelter = {
    /*0x0*/ 0x2A1,
    /*0x2*/ 0x33A,
    /*0x4*/ 0x6B8,
    /*0x6*/ 1,
    /*0x8*/ D_808007B0_chhellterskelter,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chhellterskelter_updatePathAndFall,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1120,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chhellterskelter_actor33A_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x400,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808008A0_chhellterskelter[3] = { 0x0013063C, 0x000D00F3, 0x010C0000 };
s32 D_808008AC_chhellterskelter[5] = { 0x00130410, 0x000D00C0, 0x00D90018, 0x0001012C, 0x04B00000 };

s32 D_808008C0_chhellterskelter[13] = {
    0x001D09DD, 0x001B0096, 0x00FA0020, 0xC0C0C07F, 0x00160008, 0x00220099, 0x00B300D9, 0x00E60015,
    0x00000080, 0x001E0005, 0x000A002B, 0x00C00133, 0x00000000,
};

s32 D_808008F4_chhellterskelter[12] = {
    0x001D09D3, 0x00140016, 0x00000007, 0x00010016, 0x1000002D, 0x01900258, 0x00220019, 0x0033000C,
    0x0019000B, 0x000A0028, 0x000AFFF6, 0x00000000,
};

s32 D_80800924_chhellterskelter[5] = { 0x0013060F, 0x000D00F3, 0x010C0001, 0x01F407D0, 0x00000000 };

s32 D_80800938_chhellterskelter[15] = {
    0x0810001D, 0x09DD002D, 0x02580320, 0x000B0014, 0x0032000A, 0x0000001F, 0xC0C0C000, 0x00220099,
    0x01000200, 0x02800015, 0x00000099, 0x002A0000, 0x000A00CC, 0x0100000F, 0x00000000,
};

s32 D_80800974_chhellterskelter[7] = { 0x001304DC, 0x000D00CC, 0x00E60015, 0x00800066, 0x00330001, 0x01F407D0, 0x00000000 };

ActorData* chhellterskelter_actor339_getActorData()
{
    return &D_808007C8_chhellterskelter;
}

ActorData* chhellterskelter_actor33B_getActorData()
{
    return &D_80800810_chhellterskelter;
}

ActorData* chhellterskelter_actor33A_getActorData()
{
    return &D_80800858_chhellterskelter;
}

void chhellterskelter_init(Actor *this) {
    s32 topNode;
    s32 bottomNode;

    topNode = _nodeprop_findByActorIdAndActorPosition(0x154, this);
    bottomNode = _nodeprop_findByActorIdAndActorPosition(0x320, this);
    ml_vec3s_to_vec3f(this->actorDataf, (s16 *)topNode);
    ml_vec3s_to_vec3f(&this->actorDataf[4], (s16 *)bottomNode);
    if (flag_getValue(FLAG3_A4B_UNK)) {
        this->unk64_20 = FALSE;
        func_80108B04(this, 0x210);
    }
}

void chhellterskelter_update(Actor *actor) {
    if (actor->unk64_19 && !flag_getValue(FLAG3_A4B_UNK)) {
        if (!flag_getAndSetValue(FLAG2_6A2_UNK, 1)) {
            _capod_entrypoint_13(actor->marker, NULL, 5, 0x10);
        }
        _chshockjump_spawnDebris(actor->unk3C);
        actor->unk3C = NULL;
        actor->unk64_19 = FALSE;
    }
    if (timer_reachedZero_dupe(&actor->unk58)) {
        func_80108B04(actor, 0x33A);
        actor->unk58 = rand_fBounded(6.0f, 8.0f);
    }
}

s32 chhellterskelter_eventHandler(Actor *this, s32 event, s32 arg2) {
    switch (event) {
        case 0x3D:
            chhellterskelter_spawnActor(this, arg2);
            return 1;
        case 0xE:
            if (arg2 == 1 && _capod_hasUcamPassedTime(0.9f)) {
                this->unk64_20 = TRUE;
                func_80108B04(this, 0x210);
            }
            return 3;
        case 0xA:
            if (!flag_getAndSetValue(FLAG2_6A1_UNK, 1)) {
                _capod_entrypoint_13(this->marker, 0, 1, 0x10);
                return 1;
            }
            this->unk64_20 = FALSE;
            func_80108B04(this, 0x210);
            return 1;
        case 0x95:
            if (this->unk3C == NULL) {
                _subaddiefind_linkActorByVariant(this, 0x210, 0);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chhellterskelter_actor33B_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG3_A4B_UNK);
}

void chhellterskelter_actor33B_eventHandler(s32 actor, s32 event, s32 arg2) {
    if (event == 7) {
        event_sendToActorsOfType(0x339, 0xA, 0, event);
    }
    _chswitch_actor33F_eventHandler(actor, event, arg2);
}

void chhellterskelter_actor33A_init(s32 arg0) 
{
}

void chhellterskelter_updatePathAndFall(Actor *actor) {
    f32 y = actor->position[1];
    s32 character = character_getActiveIndex();
    s32 near;
    Struct_chhellterskelter_4D0 *path;

    if (character_includedInTransformMask(character, 0x8000) || !character_canReadInput(character)) {
        character_pushOutOfSphere(character, actor->position, 50.0f, 80.0f);
    }
    func_80105834(actor);
    chhellterskelter_spawnTrailParticles(actor);
    if (!actor->unk64_20 && player_isCachedWithinRange(actor->position, 0x190)) {
        _subaddieaudioquick_playSound(actor, actor->position, D_808008A0_chhellterskelter);
        actor->unk64_20 = TRUE;
    }
    switch (actor->unk70_10) {
        case 1:
            near = player_isCachedWithinRange(actor->position, 0x5DC);
            path = actor_getPathState(actor);
            if (near || (!near && actor->unk5F)) {
                _subaddieaudioloop_updateNear(actor, actor->position, near, 0x4B0, D_808008AC_chhellterskelter);
            }
            if (path->unkC > 0.94f) {
                func_80101FDC(actor, 2);
            }
            break;
        case 2:
            if (y > -110.0f && actor->position[1] <= -110.0f) {
                chhellterskelter_playImpactEffects(actor);
            }
            if (actor_hasPassedPathProgress(actor, 0.985f)) {
                chhellterskelter_playEndEffects(actor);
            }
            if (actor_isAtPathEnd(actor)) {
                actor_mark_delete(actor);
            }
            break;
    }
}

void chhellterskelter_spawnTrailParticles(Actor *this) {
    if (!(actor_getPathState(this)->unkC > 0.9f) && rand_percentChance(0.1f)) {
        particleEmitter_spawnFromCommands(this->position, NULL, 1.0f, 1, D_808008C0_chhellterskelter);
    }
}

void chhellterskelter_playImpactEffects(Actor *this) {
    f32 v[3];

    ml_vec3f_copy(v, this->position);
    v[1] -= 100.0f;
    ml_translateAngleDist(v, *(f32 *)((u8 *)this + 0x48) + 180.0f, 50.0f);
    particleEmitter_spawnFromCommands(this->position, v, 1.0f, 0xA, D_808008F4_chhellterskelter);
    _subaddieaudioquick_playSound(this, this->position, D_80800924_chhellterskelter);
}

void chhellterskelter_playEndEffects(Actor *this) {
    f32 v[3];

    ml_vec3f_copy(v, this->position);
    v[1] -= 100.0f;
    ml_translateAngleDist(v, *(f32 *)((u8 *)this + 0x48) + 180.0f, 50.0f);
    func_800BABB8(0, this->position, v, 1.0f, D_80800938_chhellterskelter);
    _subaddieaudioquick_playSound(this, this->position, D_80800974_chhellterskelter);
}

void chhellterskelter_spawnActor(Actor *this, s32 id) {
    switch (id) {
        case 0x33A: {
            f32 rot[2];
            Actor *spawned;
            ActorMarker *marker;

            marker = this->marker;
            rot[0] = 0.0f;
            rot[1] = this->rotation[1];
            spawned = actor_spawnWithPitchYaw(id, this->actorDataf, rot);
            this = actorList_getFromMarker(marker);
            actor_setScale(spawned, this->scale);
            actor_setPathSpeed(spawned, 700.0f);
            break;
        }
        case 0x210: {
            Actor *spawned;

            spawned = func_80108528(id, &this->actorDataf[4], 0, &this);
            actor_setScale(spawned, 0.7f);
            if (this->unk64_20) {
                _subaddiefade_startFadeIn(spawned);
                _chappearfx_queueSpawn(spawned, 0x22, 1, 1.0f);
            }
            this->unk64_20 = FALSE;
            this->unk64_19 = TRUE;
            this->unk3C = spawned->marker;
            break;
        }
    }
}
