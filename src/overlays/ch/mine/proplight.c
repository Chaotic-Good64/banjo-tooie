#include "common.h"

extern ActorData D_80800240_chmineproplight;
ActorData* chmineproplight_getActorData()
{
    return &D_80800240_chmineproplight;
}
#include "core2/1EC8070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE4020.h"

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
} Struct_chmineproplight_prop;

s32 _gccubesearch_findPropsInRange(s32 *, s32 *, Struct_chmineproplight_prop **, s32, s32);
s32 _gsproplookup_getModelId(Struct_chmineproplight_prop *);
void actor_mark_delete(Actor *);
s32 func_80103140(Actor *, u16, u16);
f32 ml_normalizeAngle_f(f32);

void chmineproplight_init(Actor *actor) {
    s32 sp44;
    Struct_chmineproplight_prop *found;
    s32 position[3];
    Struct_chmineproplight_prop *prop;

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
        actor_setDrawListMask(actor, 5);
    } else {
        actor_mark_delete(actor);
    }
}

void modelRender_setModelVariant(u8);

void chmineproplight_draw(Actor *actor, GraphicsBuffers *arg1) {
    switch (actor_getDrawListIndex()) {
        case 2:
            func_800DF830(1);
            modelRender_drawModelToBuffer(arg1, actor->position, actor->rotation, actor->scale, NULL, asset_load(0x695));
            modelRender_setModelVariant(asset_getModelVariant(0x696));
            func_800DF830(1);
            modelRender_drawModelToBuffer(arg1, actor->position, actor->rotation, actor->scale, NULL, asset_load(0x696));
            break;
        case 0:
            func_80101870(actor, arg1);
            break;
    }
}

void chmineproplight_update(s32 arg0) 
{
}
