#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_choctopus_eh_arg2;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_choctopus_anim;

s32 _subaddiecustomhits_isOutsideRange(Actor *, f32 *, f32);
f32 actor_getBoundingSphere(Actor *, f32 *);
s32 position_isWithinRangeOf(f32 *, f32, f32 *);
void *func_80103D98(ActorMarker *);
f32 ml_getYawBetween(f32 *, f32 *);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 mlAbsF(f32);
f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);
s32 actor_getAnimMtxList(Actor *);
s32 vtxList_findHitbox(void *, f32 *, f32 *, f32, s32, s32, f32 *, f32, s32, s32);
s32 collision_getSourceKind();
Actor *actorList_getFromMarker(ActorMarker *);
void actor_setScale(Actor *, f32);
s32 _subaddiesect_findSection(Actor *);
void* actor_getAdditionalMem(Actor*, u32);
void actor_setAnimDuration(Actor*, f32);
void func_80102424(Actor*, s32);
void _subaddiesect_updateActorSection(Actor *, s32, s32);
void _suexpression_update(void *, ActorMarker *, s32);
void _suexpression_setPlayerGazeSuppression(void *, s32);
void _subaddieaudioloop_updateNear(Actor *, f32 *, s32, s32, s32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _subaddieDll_entrypoint_4(Actor *, s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 timer_reachedZero(f32 *);
void ml_lerpColor(s32 *, s32 *, s32 *, f32);
void modelRender_setEnvColorAndAlpha(s32, s32, s32, s32);
void actor_preDraw(Actor *);
void _choctopus_getCollisionCallbacks();

void choctopus_updateAlpha(Actor *this, s32 arg1);
void choctopus_handleHit(Actor *this, s32 arg1);
void choctopus_initExpression(s32 arg0);

void choctopus_update(Actor *actor);
void func_80105834(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void choctopus_free();
void *func_80108ED0();
void choctopus_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 choctopus_eventHandler(Actor *this, s32 event, Struct_choctopus_eh_arg2 arg2);
s32 choctopus_testCollision(ActorMarker *marker, f32 *position, f32 radius, s32 arg3, s32 flags);

s32 D_808008C0_choctopus[3] = { 0x0013052B, 0x00020018, 0x00000000 };

Struct_choctopus_anim D_808008CC_choctopus[5] = {
    { 0.0f, 0, 0 },
    { 1.0f, 370, 1 },
    { 1.0f, 370, 1 },
    { 1.0f, 370, 32 },
    { 1.0f, 370, 1 },
};

ActorData D_808008F4_choctopus = {
    /*0x0*/ 0x2F1,
    /*0x2*/ 0x35E,
    /*0x4*/ 0x6D0,
    /*0x6*/ 1,
    /*0x8*/ D_808008CC_choctopus,
    /*0xC*/ choctopus_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0x157C,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x528,
    /*0x28*/ choctopus_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ choctopus_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8030,
    /*0x3E*/ 0x2402,
    /*0x40*/ choctopus_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_8080093C_choctopus[5] = { 0x0013062C, 0x000A0066, 0x00167530, 0x000105DC, 0x11940000 };

s32 D_80800950_choctopus[4][3] = {
    { 52, 131, 66 },
    { 59, 178, 158 },
    { 76, 125, 150 },
    { 113, 117, 122 },
};

s32 D_80800980_choctopus[3] = { 32, 128, 255 };
s32 D_8080098C_choctopus[3] = { 0x001304A4, 0x0002000A, 0x00CC0000 };

void *D_80800998_choctopus[5] = {
    NULL,
    NULL,
    NULL,
    choctopus_testCollision,
    NULL,
};

ActorData* choctopus_getActorData()
{
    return &D_808008F4_choctopus;
}

void choctopus_init(Actor *this) {
    actor_setScale(this, this->scale * 0.8f);
    *(s32 *)((u8 *)this + 0x30) = _subaddiesect_findSection(this);
}

void choctopus_update(Actor *actor) {
    void *mem = actor_getAdditionalMem(actor, 1);
    s32 pad;

    _subaddiesect_updateActorSection(actor, *(s32 *)((u8 *)actor + 0x30), 2);
    if (mem != NULL) {
        _suexpression_update(mem, actor->marker, 0);
    }
    _subaddieaudioloop_updateNear(actor, actor->position, actor->unk70_10 == 1, 0x1194, D_8080093C_choctopus);
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            actor_setAnimDuration(actor, ml_map_f(actor->unk58, 0.0f, 1.25f, 30.0f, D_808008CC_choctopus[1].duration));
            if (timer_reachedZero(&actor->unk58)) {
                func_80102424(actor, 3);
                actor->unk58 = 8.0f;
            }
            break;
        case 3:
            if (timer_reachedZero(&actor->unk58)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808008C0_choctopus);
                func_80102424(actor, 4);
                actor_setAnimDuration(actor, 30.0f);
                actor->unk58 = 3.75f;
            }
            break;
        case 4:
            actor_setAnimDuration(actor, ml_map_f(actor->unk58, 0.0f, 3.75f, D_808008CC_choctopus[1].duration, 30.0f));
            if (timer_reachedZero(&actor->unk58)) {
                func_80102424(actor, 1);
                if (mem != NULL) {
                    _suexpression_setPlayerGazeSuppression(mem, 0);
                }
                _subaddieDll_entrypoint_4(actor, 0);
            }
            break;
    }
}

void choctopus_free()
{
    func_808007E4_choctopus();
}

void choctopus_updateAlpha(Actor *this, s32 arg1) {
    s32 alpha;
    s32 color[3];

    actor_preDraw(this);
    switch (this->unk70_10) {
        case 2:
            alpha = ml_map_f(*(f32 *)((u8 *)this + 0x58), 0, 1.25f, 255.0f, 0.0f);
            break;
        case 3:
            alpha = 0xFF;
            break;
        case 4:
            alpha = ml_map_f(*(f32 *)((u8 *)this + 0x58), 0.0f, 3.75f, 0, 255.0f);
            break;
        default:
            alpha = 0;
            break;
    }
    ml_lerpColor(color, D_80800950_choctopus[this->unk74_7 - 50], D_80800980_choctopus, alpha / 255.0f);
    modelRender_setEnvColorAndAlpha(color[0], color[1], color[2], 0xFF);
}

s32 choctopus_eventHandler(Actor *this, s32 event, Struct_choctopus_eh_arg2 arg2) {
    switch (event) {
        case 0x40:
            choctopus_handleHit(this, *(s32 *)&arg2);
            break;
        case 0x1F:
            choctopus_updateAlpha(this, *(s32 *)&arg2);
            break;
        case 0x29:
            choctopus_initExpression((s32)this);
            break;
        case 0x2A:
            func_808007E4_choctopus(this);
            break;
        case 0x1C:
            if (this->unk70_10 == 1) {
                return 2;
            }
            return 1;
        case 0x95:
            _subaddiecustomhits_setModelCallback(this, _choctopus_getCollisionCallbacks);
            break;
        default:
            return 0;
    }
    return 1;
}

void choctopus_handleHit(Actor *this, s32 arg1) {
    s32 isA = this->unk6C_0 == 1;
    s32 isB = collision_getSourceKind(0) == 5;
    void *mem;

    if (isA || isB) {
        mem = actor_getAdditionalMem(this, 1);
        switch (this->unk70_10) {
            case 1:
                func_80102424(this, 2);
                _subaddieDll_entrypoint_4(this, 1);
                *(f32 *)((u8 *)this + 0x58) = 1.25f;
                if (mem != NULL) {
                    _suexpression_setPlayerGazeSuppression(mem, 2);
                }
                _subaddieaudioquick_playSound(this, this->position, D_808008C0_choctopus);
                if (!isB) {
                    _subaddieaudioquick_playSound(this, this->position, D_8080098C_choctopus);
                }
                break;
            case 3:
                *(f32 *)((u8 *)this + 0x58) = 8.0f;
                break;
        }
    }
}

s32 choctopus_testCollision(ActorMarker *marker, f32 *position, f32 radius, s32 arg3, s32 flags) {
    Actor *actor = actorList_getFromMarker(marker);
    s32 unk78[1];
    s32 result;
    f32 center[3];
    f32 distance;
    f32 center2[3];
    f32 yaw;
    f32 angle;
    s32 unused;
    void *model;
    f32 reach;

    if (_subaddiecustomhits_isOutsideRange(actor, position, radius)) {
        return 0;
    }
    switch (collision_getSourceKind(unk78)) {
        case 2:
            reach = actor_getBoundingSphere(actor, center) * 0.8f;
            return position_isWithinRangeOf(center, radius + reach, position);
        case 5:
            reach = actor_getBoundingSphere(actor, center2) * 0.8f;
            result = position_isWithinRangeOf(center2, radius + reach, position);
            break;
        default:
            model = func_80103D98(marker);
            if (model == NULL) {
                return 0;
            }
            yaw = ml_getYawBetween(actor->position, position);
            angle = ml_balancedNormalizeAngle_diff_f(actor->rotation[1], yaw);
            distance = mlAbsF(angle);
            flags = 0;
            if (distance < 90.0f) {
                flags |= 8;
            }
            if (distance > 35.0f) {
                flags |= 2;
            }
            if (angle < 35.0f) {
                flags |= 0x10;
            }
            if (angle > -35.0f) {
                flags |= 4;
            }
            if (ml_get_dist_sq_horiz_vec3f(actor->position, position) > SQ(actor->scale * 800.0f)) {
                flags |= 0x201;
            }
            result = vtxList_findHitbox(model, actor->position, actor->rotation, actor->scale, 0, actor_getAnimMtxList(actor), position, radius, arg3, flags);
            break;
    }
    if (result) {
        actor->unk6C_0 = result;
    }
    return result;
}

void *choctopus_getCollisionCallbacks(void) {
    return D_80800998_choctopus;
}

void choctopus_initExpression(s32 arg0) {
    if (actor_getAdditionalMem(arg0, 1) == 0) {
        _suexpression_initActorData(arg0, 1, 0xB6);
        _suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1), 0x42A00000, 0x41F00000);
    }
}

int func_808007E4_choctopus(arg0)
    s32 arg0;
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_free(arg0, 1);
    }
}
