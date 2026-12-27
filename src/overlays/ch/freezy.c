#include "common.h"

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
    u8 pad3C[0x3D];
    u8 unk79;
} Struct_ch_freezy_arg0;

typedef struct {
    u8 pad0[0x78];
    u32 pad78_3 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} Struct_chfreezy_update_link;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chfreezy_eventHandler_arg2;

typedef struct {
    u8 pad0[0x64];
    u32 pad64_18 : 14;
    u32 unk64_17 : 1;
    u32 pad64_0 : 17;
    u8 pad68[0xC];
    u8 pad74_1 : 7;
    u8 unk74_0 : 1;
    u8 pad75[3];
    u32 pad78_3 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} Struct_chfreezy_1;

void _fxtwinkle_spawn(f32 *, s32);
void camera_getCoords(f32[3]);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
f32 rand_fBounded(f32, f32);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
s32 timer_secondsToTicks(f32);
void _sufreezy_spawnImpact(ActorMarker *, s32);
f32 ml_moveTowards_f(f32, f32, f32);
void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
s32 timer_reachedZero(f32 *);
void _sufreezy_disableCollision(ActorMarker *, s32);
void _sufreezy_setImpactDelay(ActorMarker *, s32);
void _sufreezy_hitLinkedActor(ActorMarker *, s32);
s32 _subaddielink_findMarker(void *);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);
void actor_setAnimPaused(Actor *, s32);
void _chbaddiesetup_addCallbackWithFiveArgs(s32, s32, s32, s32, s32, s32);
void _chfreezy_spawnFreezeShell();
Actor *_chnewfreezy_spawnIceShell(ActorMarker *, s32, s32, s32);
u32 actor_getDrawListMask(Actor *);
f32 actorMarker_getCollisionRadius(ActorMarker *);

void chfreezy_updateLinkedActorState(Struct_ch_freezy_arg0 *arg0);
void chfreezy_copyActorTransform(Actor *arg0, Actor *arg1, s32 arg2);
void chfreezy_copyActorScale(Actor *arg0, Actor *arg1, s32 arg2);
void chfreezy_spawnTwinkle(Actor *actor);
void chfreezy_removeFrozenActor(s32 arg0);

void chfreezy_update(Actor *this);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chfreezy_init(Struct_ch_freezy_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfreezy_eventHandler(Actor *this, s32 arg1, Struct_chfreezy_eventHandler_arg2 arg2);

ActorData D_80800700_chfreezy = {
    /*0x0*/ 0x2F6,
    /*0x2*/ 0x363,
    /*0x4*/ 0x75D,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfreezy_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x10,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0x8,
    /*0x34*/ chfreezy_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0,
    /*0x40*/ chfreezy_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800748_chfreezy[6] = { 0x001304DC, 0x000D0100, 0x014C0015, 0x00000080, 0x00660000, 0x00000000 };

ActorData* chfreezy_getActorData()
{
    return &D_80800700_chfreezy;
}

void chfreezy_init(Struct_ch_freezy_arg0 *arg0) {
    _sufreezy_init();
    arg0->unk38 = 0.2f;
}

void chfreezy_updateLinkedActorState(Struct_ch_freezy_arg0 *arg0) {
    actor_setDrawListMask(_subaddielink_getActor(actor_getAdditionalMem(arg0, 1)), (u32) arg0->unk79 >> 4);
}

void chfreezy_update(Actor *this) {
    Actor *link = (Actor *)_subaddielink_getActor(actor_getAdditionalMem(this, 1));

    if (this->unk64_17) {
        return;
    }
    if (link == NULL || link->unk64_17) {
        chfreezy_removeFrozenActor(this);
        return;
    }
    this->scale = ml_moveTowards_f(this->scale, *(f32 *)((u8 *)this + 0x50), (*(f32 *)((u8 *)this + 0x50) - this->scale) * 0.1f);
    if (!((Struct_chfreezy_update_link *)link)->unk78_2) {
        chfreezy_removeFrozenActor(this);
        return;
    }
    _sudeflect_updateSphereCollisions(this->position, 0.0f, this->scale * 100.0f, 2);
    chfreezy_spawnTwinkle(this);
    if (timer_reachedZero((f32 *)((u8 *)this + 0x58))) {
        _sufreezy_spawnImpact(this->marker, 0x10);
        chfreezy_removeFrozenActor(this);
    }
}

s32 chfreezy_eventHandler(Actor *this, s32 arg1, Struct_chfreezy_eventHandler_arg2 arg2) {
    switch (arg1) {
        case 0x3E:
            chfreezy_updateLinkedActorState((Struct_ch_freezy_arg0 *)this);
            _sufreezy_disableCollision(this->marker, *(s32 *)&arg2);
            _sufreezy_spawnImpact(this->marker, 0x10);
            chfreezy_removeFrozenActor(this);
            break;
        case 0x3F:
            _sufreezy_setImpactDelay(this->marker, *(s32 *)&arg2);
            break;
        case 0x40:
            chfreezy_updateLinkedActorState((Struct_ch_freezy_arg0 *)this);
            _sufreezy_hitLinkedActor(this->marker, *(s32 *)&arg2);
            _sufreezy_spawnImpact(this->marker, 0x10);
            actor_mark_delete(this);
            break;
        case 0x95:
            if (!_subaddielink_findMarker(actor_getAdditionalMem(this, 1))) {
                actor_mark_delete(this);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chfreezy_startFreeze(Actor *this, s16 *arg1) {
    s32 x;
    s32 y;
    s32 z;

    if (((Struct_chfreezy_1 *)this)->unk64_17) {
        return;
    }
    if (((Struct_chfreezy_1 *)this)->unk74_0) {
        ((Struct_chfreezy_1 *)this)->unk74_0 = 0;
        _subaddieaudioquick_playSound(this, this->position, D_80800748_chfreezy);
        return;
    }
    if (((Struct_chfreezy_1 *)this)->unk64_17 || ((Struct_chfreezy_1 *)this)->unk78_2) {
        return;
    }
    x = arg1[0];
    y = arg1[1];
    z = arg1[2];
    ((Struct_chfreezy_1 *)this)->unk78_2 = 1;
    actor_setAnimPaused(this, 1);
    actor_disableCollision(this);
    event_sendToActor(this, 3, 0);
    _sufreezy_playSound(this);
    _chbaddiesetup_addCallbackWithFiveArgs((s32)_chfreezy_spawnFreezeShell, (s32)this->marker, 0, x, y, z);
}

void chfreezy_spawnFreezeShell(ActorMarker *marker, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Actor *actor = actorList_getFromMarker(marker);
    Actor *s = _chnewfreezy_spawnIceShell(actor->marker, arg2, arg3, arg4);

    if (s == NULL) {
        s = actor_spawnChild(0x363, &actor);
    } else {
        actor = actorList_getFromMarker(marker);
    }
    if (s != NULL) {
        _subaddielink_setMarker(actor_getAdditionalMem(s, 1), (s32)marker);
        chfreezy_copyActorTransform(s, actor, arg1);
        s->unk79_4 = actor_getDrawListMask(actor);
        actor_setDrawListMask(actor, 1);
    }
}

void chfreezy_copyActorTransform(Actor *arg0, Actor *arg1, s32 arg2) {
    if ((*(u32 *)(*(u32 *)arg0 + 0x24) >> 22) == 0x2F6) {
        ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x44), (f32 *)((u8 *)arg1 + 0x44));
        actor_getCenterPosition(arg1, (f32 *)((u8 *)arg0 + 4));
        chfreezy_copyActorScale(arg0, arg1, arg2);
    }
}

void chfreezy_copyActorScale(Actor *arg0, Actor *arg1, s32 arg2) {
    f32 first;
    f32 factor;
    if (arg0->marker->unk24_22 != 0x2F6) return;
    first = actorMarker_getCollisionRadius(arg1->marker);
    factor = actorMarker_getCollisionRadius(arg0->marker) / *(f32 *)((u8 *)arg0 + 0x38);
    *(f32 *)((u8 *)arg0 + 0x50) = first / factor;
    if (arg2 != 0) *(f32 *)((u8 *)arg0 + 0x38) = *(f32 *)((u8 *)arg0 + 0x50);
}

void chfreezy_spawnTwinkle(Actor *actor) {
    f32 sparkle[3];
    f32 camera[3];
    f32 offset[3];
    f32 rotation[2];
    s32 i;

    if (actor->unk6C_0 != 0) {
        actor->unk6C_0--;
    }
    if (actor->unk7C_12 && !(actor->unk58 < 1.0f) && actor->unk6C_0 == 0) {
        camera_getCoords(camera);
        ml_getAnglesBetween(actor->position, camera, rotation);
        for (i = 0; i < 2; i++) {
            rotation[i] += rand_fBounded(0.0f, 160.0f) - 80.0f;
        }
        ml_getOffsetFromRotation(offset, rotation, actor->scale * 100.0f);
        ml_vec3f_sum(sparkle, actor->position, offset);
        _fxtwinkle_spawn(sparkle, 0x9E5);
        actor->unk6C_0 = timer_secondsToTicks(rand_fBounded(0.5f, 0.8f));
    }
}

void chfreezy_removeFrozenActor(s32 arg0) {
    _sufreezy_resetLinkedActor();
    actor_mark_delete(arg0);
}
