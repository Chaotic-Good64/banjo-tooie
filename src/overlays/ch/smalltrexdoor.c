#include "common.h"
#include "props.h"

u32 character_getActiveIndex(void);
s32 character_getActionForTarget(s32, ActorMarker *);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);
s32 character_getTransform(s32);
void func_80101FDC(Actor *, u32);
void ml_vec3f_copy(f32 [3], f32 [3]);
s32 mapModel_checkFloorCollision(f32 [3], f32 [3], f32 [3], s32);
void character_getCoords(s32, f32[3]);
f32 ml_vec3f_distance(f32[3], f32[3]);
f32 actor_getModelRadius(Actor *);
void _chdoormake_moveToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_entrypoint_6(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);

void chsmalltrexdoor_update(Actor *this);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chsmalltrexdoor_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chsmalltrexdoor_eventHandler(Actor *, ActorEventId, s32);

ActorData D_808002E0_chsmalltrexdoor = {
    /*0x0*/ 0xAC,
    /*0x2*/ PROP_28F_SMALL_TREX_DOOR,
    /*0x4*/ 0x888,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chsmalltrexdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chsmalltrexdoor_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x6402,
    /*0x40*/ chsmalltrexdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chsmalltrexdoor_init(Actor *actor) {
    f32 sp44[3];
    f32 sp38[3];
    f32 dist;

    if (character_getTransform(character_getActiveIndex()) == 0x12) {
        character_getCoords(character_getActiveIndex(), sp44);
        if (ml_vec3f_distance(sp44, actor->position) < 500.0f) {
            actor->unk64_20 = 1;
            func_80101FDC(actor, 4);
        }
    }
    ml_vec3f_copy(sp44, actor->position);
    sp44[1] += 100.0f;
    actor->position[1] -= 100.0f;
    mapModel_checkFloorCollision(sp44, actor->position, sp38, 0);
    dist = actor_getModelRadius(actor);
    actor->position[1] += dist;
    _chdoormake_moveToOffset(actor, actor->rotation[1] + 90.0f, 0.0f, actor->scale * 200.0f, 10, -1);
    _chdoormake_setMotionSpeed(actor, 1.0f);
    _chdoormake_entrypoint_6(actor, 0.5f);
    _chdoormake_setPreset(actor, 5);
}

f32 ml_vec3f_distance(f32[3], f32[3]);
void character_getCoords(s32, f32[3]);
f32 ml_getYawBetween(f32[3], f32[3]);
f32 ml_absBalancedNormalizeAngle_diff_f(f32, f32);
void _chdoor_update(Actor *);
s32 timer_reachedZero_dupe(f32 *);

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chsmalltrexdoor_update;

void chsmalltrexdoor_update(Actor *this) {
    f32 pos[3];
    f32 yaw;

    if ((((Struct_chsmalltrexdoor_update *)this)->unk72_10 == 4) && timer_reachedZero_dupe((f32 *)((u8 *)this + 0x34))) {
        character_getCoords(character_getActiveIndex(), pos);
        yaw = ml_getYawBetween(this->position, pos);
        if (ml_vec3f_distance(pos, this->position) < 400.0f) {
            if (30.0f < ml_absBalancedNormalizeAngle_diff_f(*(f32 *)((u8 *)this + 0x48) - 90.0f, yaw)) {
                event_sendToActor(this, 8, 0);
            }
        } else {
            event_sendToActor(this, 8, 0);
        }
    }
    _chdoor_update(this);
}

s32 chsmalltrexdoor_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    if ((event == 0x1D || event == 0x1E) && character_getActionForTarget(character_getActiveIndex(), actor->marker) == 0x18) {
        *(f32 *)((u8 *)actor + 0x34) = 4.0f;
        return _chdoor_eventHandler(actor, 7, 0);
    }
    return _chdoor_eventHandler(actor, event, arg2);
}

ActorData* chsmalltrexdoor_getActorData()
{
    return &D_808002E0_chsmalltrexdoor;
}
