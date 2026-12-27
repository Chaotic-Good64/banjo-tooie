#include "common.h"
#include "gameflags.h"

s32 flag_getValue(s32 index);
void func_80101FDC(Actor *, u32);
Actor *_subaddiefind_findNearestActor(f32 *, s32, s32, s32);

Actor *actorList_getFromMarker(ActorMarker *);

s32 chgate1doors_break(Actor *actor, s32 event, volatile s32 arg2) {
    Actor *other;
    if (event == 0x40) {
        other = actorList_getFromMarker(actor->unk3C);
        if ((s32)actor->unk70_10 < 3) {
            func_80103110(actor, 1);
        }
        if ((s32)other->unk70_10 < 3) {
            func_80103110(other, 1);
        }
        actor_disableCollision(actor);
        actor_disableCollision(other);
        flag_setValueTrue(FLAG_0B1_UNK);
    } else {
        return 0;
    }
    return 1;
}

void chgate1doors_init(Actor *this) {
    Actor *other;

    if (flag_getValue(FLAG_0B1_UNK)) {
        this->rotation[1] = 90.0f;
        actor_disableCollision(this);
        func_80101FDC(this, 3);
        return;
    }
    other = _subaddiefind_findNearestActor(this->position, 0x129, -1, 0);
    if (other != NULL) {
        other->unk3C = this->marker;
        this->unk3C = other->marker;
    }
}


void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void _subaddieaudioquick_playSound(Actor*, f32[3], s32*);

void _subaddieDll_entrypoint_4(Actor*, u32);
s32 _subaddieaudioloop_update(Actor*, f32*, u32, u32*);
s32 actor_isNearIdealYaw(Actor*, f32);
void _subaddieaudioloop_freeActorSource(Actor*);
void actor_turnToIdealYaw(Actor*, f32);
void actor_spawnDustCloud(f32[3], s32, s32, s32, f32, s32, s32, s32);

extern s32 D_80800480_chgate1doors;
extern s32 D_80800494_chgate1doors;
extern u32 D_808004A8_chgate1doors;

void chgate1doors_update(Actor *actor) {
    f32 pos[3];

    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(FLAG_0B1_UNK)) {
                ml_vec3f_getVecFromYaw(pos, actor->rotation[1] - 180.0f, 400.0f);
                ml_vec3f_add(pos, actor->position);
                actor_spawnDustCloud(pos, 8, -40, 100, 2.15f, 0xB4, 0x3C, 0x50);
                _subaddieaudioquick_playSound(actor, actor->position, &D_80800480_chgate1doors);
                _subaddieaudioquick_playSound(actor, actor->position, &D_80800494_chgate1doors);
                func_80101FDC(actor, 2);
                _subaddieDll_entrypoint_4(actor, 1);
                actor->unk74_30 = FALSE;
                actor->unk58 = 0.0f;
            }
            break;
        case 2:
            actor->unk54 = 90.0f;
            _subaddieaudioloop_update(actor, actor->position, 1, &D_808004A8_chgate1doors);
            if (actor_isNearIdealYaw(actor, 2.0f)) {
                func_80101FDC(actor, 3);
                func_80103110(actor, 0);
                _subaddieaudioloop_freeActorSource(actor);
            } else {
                actor_turnToIdealYaw(actor, 1.0f);
            }
            break;
        case 3:
            break;
    }
}

void chgate1doors_initSecond(Actor *this) {
    Actor *other;

    if (flag_getValue(FLAG_0B1_UNK)) {
        this->rotation[1] = -90.0f;
        actor_disableCollision(this);
        func_80101FDC(this, 3);
        return;
    }
    other = _subaddiefind_findNearestActor(this->position, 0x128, -1, 0);
    if (other != NULL) {
        other->unk3C = this->marker;
        this->unk3C = other->marker;
    }
}

void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void actor_spawnDustCloud(f32[3], s32, s32, s32, f32, s32, s32, s32);
void func_80101FDC(Actor *, u32);
void actor_turnToIdealYaw(Actor *, f32);
s32 actor_isNearIdealYaw(Actor *, f32);

void chgate1doors_updateSecond(Actor *this) {
    f32 pos[3];

    switch (this->unk70_10) {
        case 1:
            if (flag_getValue(FLAG_0B1_UNK)) {
                ml_vec3f_getVecFromYaw(pos, this->rotation[1], 400.0f);
                ml_vec3f_add(pos, this->position);
                actor_spawnDustCloud(pos, 8, -40, 100, 2.15f, 0xB4, 0x3C, 0x50);
                func_80101FDC(this, 2);
                func_80103110(this, 1);
            }
            break;
        case 2:
            this->unk54 = -90.0f;
            if (actor_isNearIdealYaw(this, 2.0f)) {
                func_80101FDC(this, 3);
                func_80103110(this, 0);
            } else {
                actor_turnToIdealYaw(this, 1.0f);
            }
            break;
        case 3:
            break;
    }
}

extern ActorData D_808004B8_chgate1doors;
ActorData* chgate1doors_actor128_getActorData()
{
    return &D_808004B8_chgate1doors;
}
extern ActorData D_80800500_chgate1doors;
ActorData* chgate1doors_actor129_getActorData()
{
    return &D_80800500_chgate1doors;
}
