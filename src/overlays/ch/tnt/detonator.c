#include "common.h"

void chtntdetonator_checkPlayerProximity(Actor *);
void player_getCachedCoords(f32 *);
s32 player_getCachedTransformation(void);
int ml_vec3f_is_zero(f32 *);
f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);
s32 activePlayer_checkInterruptWithMarker(s32, ActorMarker *);
void draw_setDistanceCheck(s32);
void draw_drawScaledImageAtPosition(GraphicsBuffers *, void *, s32, s32, f32 *, f32 *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
Actor *_subaddiefind_linkNearestActor(Actor *, s32, s32);
s32 chtntdetonator_linkOrDelete(Actor *, s32);

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
} Struct_tnt_detonator_arg0;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chtntdetonator_Anim;

void chtntdetonator_update(Actor *this);
void func_80105834(Actor *);
void chtntdetonator_draw(Actor *, GraphicsBuffers *);
void chtntdetonator_init(Struct_tnt_detonator_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtntdetonator_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_chtntdetonator_Anim D_80800690_chtntdetonator[3] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x9B, 68 },
    { 1.0f, 0x9B, 2 },
};

ActorData D_808006A8_chtntdetonator = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x149,
    /*0x4*/ 0x6A1,
    /*0x6*/ 1,
    /*0x8*/ D_80800690_chtntdetonator,
    /*0xC*/ chtntdetonator_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chtntdetonator_draw,
    /*0x18*/ 0x320,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x6,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtntdetonator_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8018,
    /*0x3E*/ 0x2402,
    /*0x40*/ chtntdetonator_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808006F0_chtntdetonator[5] = { 0x00130413, 0x000A00E6, 0x00180001, 0x04E209C4, 0x00000000 };

s32 D_80800704_chtntdetonator[20] = {
    0x001D06A3, 0x002CFC18, 0x0190FC18, 0x03E8028A, 0x03E8000A, 0xFFEC0000, 0xFFEC0014, 0x004B0014,
    0x001BFCE0, 0xFC180004, 0x00990007, 0x0002002B, 0x01800200, 0x00150026, 0x00CC0027, 0x00C800C8,
    0x01900190, 0x00220099, 0x00B30066, 0x00800000,
};

s32 D_80800754_chtntdetonator[15] = {
    0x001D09E2, 0x00161000, 0x00040099, 0x00070004, 0x00150000, 0x00CC002B, 0x01800200, 0x0022004C,
    0x00590026, 0x0033002C, 0xFF060190, 0xFF0600FA, 0x025800FA, 0x001BF830, 0xFB500000,
};

s16 D_80800790_chtntdetonator[4] = { 10, 12, 6, 14 };
u32 D_80800798_chtntdetonator[3] = { 0x001304E2, 0x00166D60, 0x00000000 };

ActorData* chtntdetonator_getActorData()
{
    return &D_808006A8_chtntdetonator;
}
void actor_setScale(Actor*, f32);
void _subaddiefade_setColorFromIndex(Actor*);
void actor_enableMarkerCollision(Actor*);

void chtntdetonator_init(Struct_tnt_detonator_arg0 *arg0) {
    actor_setScale(arg0, arg0->unk38 * 0.5f);
    _subaddiefade_setColorFromIndex(arg0);
    actor_enableMarkerCollision(arg0);
}

void chtntdetonator_updateLoopSound(Actor *);
void chtntdetonator_explode(Actor *);
s32 actor_isAnimStopped(Actor *);
f32 time_getDelta(void);

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chtntdetonator_update;

void chtntdetonator_update(Actor *this) {
    Actor *other;

    chtntdetonator_updateLoopSound(this);
    switch (((Struct_chtntdetonator_update *)this)->unk72_10) {
        case 1:
            chtntdetonator_checkPlayerProximity(this);
            break;
        case 2:
            *(f32 *)((u8 *)this + 0x50) += time_getDelta() * 40.0f;
            if (14.0f <= *(f32 *)((u8 *)this + 0x50)) {
                *(f32 *)((u8 *)this + 0x50) = 0.0f;
            }
            if (actor_isAnimStopped(this)) {
                chtntdetonator_explode(this);
                other = (*(ActorMarker **)((u8 *)this + 0x3C) != NULL) ? actorList_getFromMarker(*(ActorMarker **)((u8 *)this + 0x3C)) : NULL;
                if (other != NULL) {
                    event_sendToActor(other, 5, 0);
                }
                actor_mark_delete(this);
            }
            break;
    }
}

void chtntdetonator_draw(Actor *actor, GraphicsBuffers *gfx) {
    f32 scale[3];

    func_80101870(actor, gfx);
    if (actor->unk7C_12) {
        refPoints_getPosition(refPoints_getBuffer(), 4, actor->actorDataf);
        if (actor->unk70_10 == 2) {
            void *image = asset_load(0x9C6);
            ml_vec3f_assign_value(scale, 0.4f, 0.4f, 0.4f);
            draw_setRenderMode(1);
            draw_setDistanceCheck(1);
            draw_drawScaledImageAtPosition(gfx, image, (s32)actor->unk50, 0, actor->actorDataf, scale);
        }
    }
}

void chtntdetonator_checkPlayerProximity(Actor *actor) {
    f32 position[3];

    if (player_getCachedTransformation() != 0xF || ml_vec3f_is_zero(actor->actorDataf)) {
        return;
    }
    player_getCachedCoords(position);
    if (ml_get_dist_sq_horiz_vec3f(actor->actorDataf, position) < 4900.0f) {
        if (position[1] < actor->actorDataf[1] + 140.0f) {
            if (actor->actorDataf[1] + -50.0f < position[1]) {
                activePlayer_checkInterruptWithMarker(0x42, actor->marker);
            }
        }
    }
}

s32 *_fxgenlist_getExplosionCommands(void);
s32 func_800E1610(s32, f32, f32, f32 *);
void rumble_playEven(s32, f32, f32);

s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void func_800C4AF0(f32 *, void *);

void chtntdetonator_explode(Actor *this) {
    f32 v[3];

    ml_vec3f_copy(v, this->position);
    v[1] += 270.0f;
    particleEmitter_spawnFromCommands(v, NULL, 1.5f, 1, _fxgenlist_getExplosionCommands());
    chtntdetonator_spawnDebrisParticles(this);
    chtntdetonator_spawnBlastParticles(this);
    func_800C4AF0(this->position, D_808006F0_chtntdetonator);
    func_800E1610(0, 30.0f, 0.9f, this->position);
    rumble_playEven(0, 3.0f, 0.25f);
}

int chtntdetonator_spawnBlastParticles(Actor *actor) {
    return particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 0xC, D_80800704_chtntdetonator);
}

int chtntdetonator_spawnDebrisParticles(Actor *actor) {
    return particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 0xF, D_80800754_chtntdetonator);
}

Actor *_subaddiefind_findActorByPropId(s32, s32);

s32 chtntdetonator_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Actor *target;
    s16 text;
    s32 instance;
    ActorMarker *marker;
    Actor *speaker;

    switch (arg1) {
    case 5:
        target = (actor->unk3C != NULL) ? actorList_getFromMarker(actor->unk3C) : NULL;
        text = -1;
        switch (target->unk6C_9) {
        case 0x145:
            instance = target->unk74_7 - 0x32;
            text = D_80800790_chtntdetonator[instance];
            break;
        case 0x14B:
            text = 0;
            break;
        case 0x14A:
            text = 0x41;
            break;
        }
        if (text != -1) {
            marker = NULL;
            if (target->unk6C_9 == 0x145) {
                instance = target->unk74_7 - 0x32;
                if (instance == 2) {
                    speaker = _subaddiefind_findActorByPropId(0x2A3, 0);
                    if (speaker != NULL) {
                        marker = speaker->marker;
                    }
                }
            }
            _capod_entrypoint_13(actor->marker, marker, text, 0x10);
        }
        func_80102424(actor, 2);
        _subaddieDll_entrypoint_4(actor, 1);
        break;
    case 6:
        event_setVector(ml_vec3f_is_zero(actor->actorDataf) ? actor->position : actor->actorDataf);
        break;
    default:
        return 0;
    }
    return 1;
}

s32 _subaddieaudioloop_update(Actor *, u32 *, s32, u32 *);

void chtntdetonator_updateLoopSound(Actor *arg0) {
    s32 temp_t7;

    temp_t7 = arg0->unk70_10 == 2;
    if ((temp_t7 != 0) || ((temp_t7 == 0) && (arg0->unk5F != 0))) {
        _subaddieaudioloop_update(arg0, arg0->actorData, temp_t7, D_80800798_chtntdetonator);
    }
}

s32 chtntdetonator_linkOrDelete(Actor *actor, s32 flag) {
    Actor *found;
    Actor *other;

    if (flag_getValue(flag) != 0) {
        found = _subaddiefind_linkNearestActor(actor, 0x149, 0x320);
        if (found != (Actor *)-1) {
            actorMarker_mark_delete(actor->unk3C);
        }
        actor_mark_delete(actor);
        return 0;
    }
    found = _subaddiefind_linkNearestActor(actor, 0x149, 0x320);
    other = found != NULL ? actorList_getFromMarker(actor->unk3C) : NULL;
    if (other != NULL) {
        other->unk3C = actor->marker;
    }
    return 1;
}

