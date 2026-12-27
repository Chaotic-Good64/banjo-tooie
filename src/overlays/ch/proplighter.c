#include "common.h"

extern ActorData D_808001A0_chproplighter;
ActorData* chproplighter_getActorData()
{
    return &D_808001A0_chproplighter;
}
void ml_vec3f_to_vec3i(s32 dst[3], f32 src[3]);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
f32 ml_normalizeAngle_f(f32);
s32 func_80103140(Actor*, u32, u16);
void actor_setScale(Actor*, f32);
void actor_updateMarkerTransform(Actor*);
void actor_copySpawnSettings(Actor*, Actor*);
s32 actor_updateGroundShadow(Actor*);
void actor_enableMarkerCollision(Actor*);
void actor_mark_delete(Actor*);

typedef struct {
    u32 unk0_16 : 16;
    u32 unk2 : 8;
    u32 unk3 : 8;
    s16 position[3];
    u32 unkA : 8;
    u32 padB_6 : 2;
    u32 unkB_5 : 1;
    u32 unkB_4 : 1;
    u32 padB_0 : 4;
} Struct_chproplighter_prop;

s32 actor_updateShadowFromFloor(Actor *);
s32 _gccubesearch_findPropsInRange(s32 *, s32 *, Struct_chproplighter_prop **, s32, s32);
s32 _gsproplookup_getModelId(Struct_chproplighter_prop *);

void chproplighter_init(Actor *actor) {
    s32 sp44;
    Struct_chproplighter_prop *found;
    s32 position[3];
    Struct_chproplighter_prop *prop;

    ml_vec3f_to_vec3i(position, actor->position);
    if (_gccubesearch_findPropsInRange(position, &sp44, &found, 2, 500)) {
        prop = found;
        prop->unkB_5 = TRUE;
        prop->unkB_4 = FALSE;
        ml_vec3s_to_vec3f(actor->position, prop->position);
        actor->rotation[1] = ml_normalizeAngle_f(2.0f * prop->unk2);
        actor->rotation[0] = ml_normalizeAngle_f(2.0f * prop->unk3);
        func_80103140(actor, (u16)_gsproplookup_getModelId(prop), 0);
        actor_setScale(actor, prop->unkA * 0.01f);
        actor_updateMarkerTransform(actor);
        actor_copySpawnSettings(actor, actor);
        if (!actor_updateShadowFromFloor(actor)) {
            actor_updateGroundShadow(actor);
        }
        actor_enableMarkerCollision(actor);
    } else {
        actor_mark_delete(actor);
    }
}

void chproplighter_update(s32 arg0) {

}
