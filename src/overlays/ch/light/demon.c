#include "common.h"

extern ActorData D_80800140_chlightdemon;
ActorData* chlightdemon_actor12D_getActorData()
{
    return &D_80800140_chlightdemon;
}
void light_setPosition(s32, f32 *);

void chlightdemon_updatePath(Actor *arg0) {
    func_80105834(arg0);
    light_setPosition(*(s32 *)((u8 *)arg0 + 0x28), arg0->position);
}

void actor_setPathSpeed(s32, f32);

void chlightdemon_setPathSpeed(s32 arg0) {
    actor_setPathSpeed(arg0, 650.0f);
}

s32 light_createNew(void);
void light_setColors(s32, s32 *);
void light_setRange(s32, f32 *);
extern s32 D_80800188_chlightdemon[];
extern f32 D_80800194_chlightdemon[];

s32 chlightdemon_initLight(Actor *this, s32 event, s32 arg2) {
    if (event == 0x95) {
        this->actorData[4] = light_createNew();
        light_setRange(this->actorData[4], D_80800194_chlightdemon);
        light_setPosition(this->actorData[4], this->position);
        light_setColors(this->actorData[4], D_80800188_chlightdemon);
        return 1;
    }
    return 0;
}


void chlightdemon_pushPlayer(s32 arg0) {
    s32 sp1C;
    s32 temp_v0;

    temp_v0 = character_getActiveIndex();
    sp1C = temp_v0;
    if (character_getWallFlags(temp_v0) & 0x08000000) {
        func_800F796C(sp1C, 3);
    }
}

extern ActorData D_8080019C_chlightdemon;
ActorData* chlightdemon_actor1E0_getActorData()
{
    return &D_8080019C_chlightdemon;
}
