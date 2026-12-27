#include "common.h"
#include "gameflags.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 (*unkC)(ActorMarker *, f32 *, f32, s32, s32);
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Struct_chanemone_CustomHits;

s16 player_hasTarget(void);
u32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
void _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);
void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
void _subaddieaudioloop_updateNear(Actor *, f32 *, s32, s32, s32 *);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
s32 actor_isAnimStopped(Actor *);
void func_80102424(Actor *, s32);
s32 timer_reachedZero(f32 *);
void _subaddieDll_entrypoint_4(Actor *, u32);
s32 actor_enableCollision(Actor *);
s32 actor_getBoneOverrides(ActorMarker *, u32);
void boneList_addRotation(s32, u8, f32, f32, f32, f32);
f32 time_getDelta(void);
void player_getCachedCoords(f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
f32 ml_balancedNormalizeAngle_f(f32);
f32 ml_clamp_f(f32, f32, f32);
f32 ml_easeAngle(f32, f32, f32, f32, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 actor_disableCollision(Actor *);
Actor *actorList_getFromMarker(ActorMarker *);
s16 collision_getSourceKind(s32 *);
void ml_vec3s_to_vec3f(f32 *, s16 *);
void ml_vec3f_add(f32 *, f32 *);
int position_isWithinRangeOf(f32 *, f32, f32 *);
void *func_80103D98(ActorMarker *);
s32 actor_getAnimMtxList(Actor *);
s32 vtxList_findHitbox(void *, f32 *, f32 *, f32, s32, s32, f32 *, f32, s32, s32);
f32 ml_getYawBetween(f32 *, f32 *);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 ml_normalizeAngle_f(f32);
s32 _subaddiecustomhits_setModelCallback(Actor *, void *);
Struct_chanemone_CustomHits *_chanemone_getCustomHits(void);
void actor_setScale(Actor*, f32);
f32 rand_fBounded(f32, f32);
s32 _subaddiesect_findSection(Actor*);
void _subaddiesect_snapToSection(Actor*, s32, s32);

void chanemone_updateAim(Actor *actor);
void chanemone_handleHit(Actor *actor, s32 arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chanemone_Anim;

void chanemone_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chanemone_init(Actor *actor);
void func_80107C2C(void);
s32 chanemone_eventHandler(Actor *actor, s32 event, s32 arg2);
s32 chanemone_testCollision(ActorMarker *marker, f32 *arg1, f32 arg2, s32 arg3, s32 arg4);

Struct_chanemone_Anim D_808008B0_chanemone[5] = {
    { 0.0f, 0, 0 },
    { 0.8f, 0x14E, 1 },
    { 1.5f, 0x14F, 2 },
    { 1.5f, 0x14F, 132 },
    { 2.6f, 0x150, 2 },
};

ActorData D_808008D8_chanemone = {
    /*0x0*/ 0x2F2,
    /*0x2*/ 0x35F,
    /*0x4*/ 0x6D2,
    /*0x6*/ 1,
    /*0x8*/ D_808008B0_chanemone,
    /*0xC*/ chanemone_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1194,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x28,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chanemone_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8030,
    /*0x3E*/ 0x6450,
    /*0x40*/ chanemone_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800920_chanemone[5] = { 0x00130636, 0x000A00E6, 0x00010320, 0x07D00016, 0x46500000 };
u32 D_80800934_chanemone[4] = { 0x001305C0, 0x000D0080, 0x00990018, 0x00000000 };
u32 D_80800944_chanemone[4] = { 0x00130637, 0x000D0080, 0x00990018, 0x00000000 };
s32 D_80800954_chanemone[4] = { 0x001304B7, 0x000D00B3, 0x00CC0016, 0x6D600000 };
Struct_chanemone_CustomHits D_80800964_chanemone = { 0, 0, 0, chanemone_testCollision, 0, 0, 0 };

ActorData* chanemone_getActorData()
{
    return &D_808008D8_chanemone;
}

void chanemone_update(Actor *actor) {
    s32 flags = 4;
    s32 active = actor->unk70_10 != 3;

    chanemone_updateAim(actor);
    if (player_hasTarget()) {
        if (actor->unk70_10 != 1) {
            flags = 0x1E;
        }
        if (character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
            flags |= 2;
        }
    }
    if (active) {
        _sudeflect_updateCylinderCollisions(actor->position, actor->scale * 850.0f, 0, actor->scale * 600.0f, flags);
        _sudeflect_updateSphereCollisions(actor->position, actor->scale * 800.0f, actor->scale * 600.0f, flags);
    } else {
        _sudeflect_updateSphereCollisions(actor->position, actor->scale * 250.0f, actor->scale * 700.0f, flags);
    }
    _subaddieaudioloop_updateNear(actor, actor->position, actor->unk70_10 == 1, 2000, D_80800920_chanemone);
    switch (actor->unk70_10) {
        case 2:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800934_chanemone, 0.2f);
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 3);
                actor->unk58 = 6.0f;
            }
            break;
        case 3:
            if (timer_reachedZero(&actor->unk58)) {
                func_80102424(actor, 4);
            }
            break;
        case 4:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800944_chanemone, 0.6f);
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 1);
                _subaddieDll_entrypoint_4(actor, 0);
                actor_enableCollision(actor);
            }
            break;
    }
}

void chanemone_init(Actor *actor) {
    s32 section;

    actor_setScale(actor, actor->scale * 0.5f);
    actor->unk54 = 0.0f;
    actor->actorDataf[4] = 0.0f;
    actor->unk50 = 0.0f;
    actor->actorDataf[5] = 0.0f;
    actor->actorDataf[7] = rand_fBounded(0.5f, 2.0f);
    section = _subaddiesect_findSection(actor);
    actor->actorData[6] = section;
    _subaddiesect_snapToSection(actor, section, 0);
}

s32 chanemone_eventHandler(Actor *actor, s32 event, s32 arg2) {
    s32 model;

    switch (event) {
        case 0x3F:
            chanemone_handleHit(actor, *(s32 *)&arg2);
            break;
        case 0x95:
            _subaddiecustomhits_setModelCallback(actor, _chanemone_getCustomHits);
            break;
        case 0x9C:
            model = actor_getBoneOverrides(actor->marker, 1);
            if (model) {
                boneList_addRotation(model, 0x64, 1.0f, actor->actorDataf[5], actor->actorDataf[4], 0.0f);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chanemone_updateAim(Actor *actor) {
    f32 delta;
    f32 playerPosition[3];
    f32 position[3];
    f32 angles[2];

    delta = time_getDelta();
    if (player_hasTarget()) {
        player_getCachedCoords(playerPosition);
        ml_vec3f_copy(position, actor->position);
        position[1] += actor->scale + 200.0f;
        ml_translateAngleDist(position, actor->rotation[1], actor->scale * 300.0f);
        if (ml_vec3f_distance_sq(playerPosition, position) < 2250000.0f) {
            ml_getAnglesBetween(position, playerPosition, angles);
            actor->unk54 = angles[1] - actor->rotation[1];
            actor->unk50 = -angles[0];
        } else if (timer_reachedZero(&actor->actorDataf[7])) {
            actor->unk54 = rand_fBounded(-60.0f, 60.0f);
            actor->unk50 = rand_fBounded(-50.0f, 50.0f);
            actor->actorDataf[7] = rand_fBounded(0.5f, 2.0f);
        }
    } else {
        actor->unk50 = actor->unk54 = 0.0f;
    }
    actor->unk54 = ml_clamp_f(ml_balancedNormalizeAngle_f(actor->unk54), -60.0f, 60.0f);
    actor->unk50 = ml_clamp_f(ml_balancedNormalizeAngle_f(actor->unk50), -50.0f, 50.0f);
    actor->actorDataf[4] = ml_easeAngle(actor->actorDataf[4], actor->unk54, 0.1f, 4.0f * delta, 60.0f * delta);
    actor->actorDataf[5] = ml_easeAngle(actor->actorDataf[5], actor->unk50, 0.1f, 4.0f * delta, 60.0f * delta);
}

void chanemone_handleHit(Actor *actor, s32 arg1) {
    if (&arg1) {}
    if ((s32)actor->unk6C_0 == 1) {
        switch (actor->unk70_10) {
            case 1:
            case 4:
                _subaddieaudioquick_playSound(actor, actor->position, D_80800954_chanemone);
                func_80102424(actor, 2);
                _subaddieDll_entrypoint_4(actor, 1);
                actor_disableCollision(actor);
                break;
            case 3:
                actor->unk58 = 6.0f;
                break;
        }
    }
}

s32 chanemone_testCollision(ActorMarker *marker, f32 *arg1, f32 arg2, s32 arg3, s32 arg4) {
    Actor *actor;
    s32 hit;
    s32 sp64;
    f32 position[3];

    actor = actorList_getFromMarker(marker);
    switch (collision_getSourceKind(&sp64)) {
        case 2:
            ml_vec3s_to_vec3f(position, marker->unk1E);
            ml_vec3f_add(position, actor->position);
            return position_isWithinRangeOf(position, actor->unk68 * 0.8f * actor->scale + arg2, arg1);
        case 5: {
            void *model = func_80103D98(marker);

            if (model == NULL) {
                return 0;
            }
            hit = vtxList_findHitbox(model, actor->position, actor->rotation, actor->scale, 0, actor_getAnimMtxList(actor), arg1, arg2, arg3, 0x1E);
            break;
        }
        default: {
            f32 angle;
            void *model = func_80103D98(marker);

            if (model == NULL) {
                return 0;
            }
            angle = ml_normalizeAngle_f(ml_balancedNormalizeAngle_diff_f(ml_getYawBetween(actor->position, arg1), actor->rotation[1]));
            if (angle < 90.0f) {
                arg4 = 0xC;
            } else if (angle < 180.0f) {
                arg4 = 0x18;
            } else if (angle < 270.0f) {
                arg4 = 0x12;
            } else {
                arg4 = 6;
            }
            hit = vtxList_findHitbox(model, actor->position, actor->rotation, actor->scale, 0, actor_getAnimMtxList(actor), arg1, arg2, arg3, arg4);
            break;
        }
    }
    if (hit) {
        actor->unk6C_0 = hit;
    }
    return hit;
}

Struct_chanemone_CustomHits *chanemone_getCustomHits(void) {
    return &D_80800964_chanemone;
}
