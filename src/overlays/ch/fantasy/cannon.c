#include "common.h"
#include "gameflags.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 rotation[3];
    /* 0x18 */ f32 camera[3];
} Struct_chfantasycannon_Mem;

void _capod_entrypoint_1(f32 *, f32 *);
void _capod_entrypoint_2(ActorMarker *, u32, s32);
void _capod_entrypoint_3(u32);
void _capod_entrypoint_8(s32);
s32 _gccubesearch_findPropsByActorId(s32, void **, s32);
s32 _gspropctrl_getPosition(void *);
s32 _marker_getCharacterOnTop(ActorMarker *);
void _nodeprop_getPosition(void *, f32 *);
void _subaddieDll_entrypoint_4(Actor *, u32);
Actor *_subaddiefind_findActorByPropId(s32, s32);
void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
f32 actor_getAnimTimer(Actor *);
void *actor_getAdditionalMem(Actor *, u32);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
void actor_mark_delete(Actor *);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32 *);
s32 character_isStable(s32);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
f32 func_80013970(f32);
void camera_getLookRotation(f32 *, f32 *, f32 *);
s32 graphics_getWeatherEmitter(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 mapModel_checkFloorCollision(f32 *, f32 *, f32 *, s32);
void gcsfx_playPacked(u32);
void ml_getOffsetFromPitchYaw(f32 *, f32, f32, f32);
f32 ml_getYawBetween(f32 *, f32 *);
void character_popControlFlags(s32);
void character_pushControlFlags(s32, u32);
s32 character_getCameraIndex(s32);
s32 character_startDroneLaunch(s32, f32 *, f32, f32);
s32 character_checkInterrupt(s32, u32);
void character_setControlsLocked(u32, s32);
void character_warpToPosition(s32, f32 *);
void func_80102424(Actor *, s32);
void actor_disableMarkerCollision(Actor *);
void actor_enableMarkerCollision(Actor *);
void camera_getPositionRotation(s32, f32 *, f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_apply_scale(f32 *, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
f32 rand_f(void);
f32 sqrtf(f32);
s32 timer_reachedZero_dupe(f32 *);
s32 video_getFrameInterval(void);
void video_setFrameInterval(s32);

void chfantasycannon_setState(Actor *, s32);
void chfantasycannon_updateCamera(Actor *);
void chfantasycannon_findCameraPosition(Actor *);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfantasycannon_Anim;

void chfantasycannon_actor47D_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chfantasycannon_actor47D_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void chfantasycannon_actor47E_update(Actor *actor);
void chfantasycannon_actor47E_draw(Actor *actor, GraphicsBuffers *arg1);
void chfantasycannon_actor47E_init(Actor *actor);

Struct_chfantasycannon_Anim D_80800CC0_chfantasycannon[7] = {
    { 0.0f, 0, 0 },
    { 0.933f, 0x391, 73 },
    { 0.933f, 0x391, 9 },
    { 2.73f, 0x392, 74 },
    { 2.73f, 0x392, 10 },
    { 0.933f, 0x391, 73 },
    { 0.933f, 0x391, 73 },
};

s32 D_80800CF8_chfantasycannon[14] = {
    0x001D09DF, 0x00161200, 0x001BFC18, 0xFDA8000E, 0x0019003C, 0x00270000, 0x00000000, 0x012C0022,
    0x00400066, 0x00190066, 0x00150019, 0x0080002B, 0x00660080, 0x031A0000,
};

ActorData D_80800D30_chfantasycannon = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x47D,
    /*0x4*/ 0x892,
    /*0x6*/ 1,
    /*0x8*/ D_80800CC0_chfantasycannon,
    /*0xC*/ chfantasycannon_actor47D_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1F4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x9,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x24,
    /*0x32*/ 0,
    /*0x34*/ chfantasycannon_actor47D_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x6400,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800D78_chfantasycannon = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x47E,
    /*0x4*/ 0x92E,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfantasycannon_actor47E_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chfantasycannon_actor47E_draw,
    /*0x18*/ 0x258,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1808,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfantasycannon_actor47E_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chfantasycannon_isFlagSet(Actor *actor) {
    return flag_getValue(actor->unk74_7 + 0x55D);
}

void chfantasycannon_setFlag(Actor *actor) {
    flag_setValueTrue(actor->unk74_7 + 0x55D);
}

s32 cothemedll_syncMapTheme() {
    if (actor_isWithinActiveRegion() == 0) {
        return 0;
    }
    if (func_800F64DC(character_getActiveIndex()) == 0) {
        return 0;
    }
    return 1;
}

void chfantasycannon_spawnPlayerParticles(void) {
    f32 position[3];
    s32 emitter;

    emitter = graphics_getWeatherEmitter(0x1A);
    character_getCoords(character_getActiveIndex(), position);
    position[1] += 60.0f;
    func_800BABB8(emitter, position, NULL, 1.0f, D_80800CF8_chfantasycannon);
}

void chfantasycannon_actor47D_init(Actor *actor) {
    void *props[20];
    s32 found = FALSE;
    s32 count;
    s32 i;

    count = _gccubesearch_findPropsByActorId(0x47E, props, 20);
    if (!_subaddieDll_updateActorSurface(actor)) {
        actorMarker_mark_delete(actor->marker);
        return;
    }
    for (i = 0; i < count; i++) {
        if (_gspropctrl_getPosition(props[i]) == actor->unk74_7) {
            _nodeprop_getPosition(props[i], actor->actorDataf);
            ml_translateAngleDist(actor->actorDataf, ml_getYawBetween(actor->actorDataf, actor->position), -70.0f);
            actor->actorDataf[1] += 60.0f;
            found = TRUE;
            break;
        }
    }
    if (!found) {
        actorMarker_mark_delete(actor->marker);
        return;
    }
    chfantasycannon_findCameraPosition(actor);
    actor->unk64_19 = FALSE;
}

void chfantasycannon_actor47D_update(Actor *actor) {
    f32 radius;
    f32 position[3];
    f32 progress;

    switch (actor->unk70_10) {
        case 1:
            if (cothemedll_syncMapTheme(actor)) {
                chfantasycannon_setState(actor, 3);
            } else {
                radius = actor->scale * 226.0f * 0.75f;
                _sudeflect_updateSphereCollisions(actor->position, radius, radius, 0xE);
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->unk54)) {
                chfantasycannon_setState(actor, 3);
            }
            break;
        case 3:
            if (actor_isAnimAt(actor, 0.47f)) {
                gcsfx_playPacked(0x7FFB5E0D);
                chfantasycannon_setState(actor, 4);
            }
            if (actor_isAnimAt(actor, 0.16f)) {
                character_pushControlFlags(character_getActiveIndex(), 0x2E);
                actor->unk64_20 = FALSE;
            }
            if (actor_isAnimAt(actor, 0.01f)) {
                gcsfx_playPacked(0x665B5E0C);
            }
            if (actor_getAnimTimer(actor) <= 0.3f) {
                progress = ml_map_f(actor_getAnimTimer(actor), 0.0f, 0.16f, 0.0f, 1.0f);
                ml_vec3f_interpolate(position, &actor->actorDataf[4], actor->position, progress);
                position[1] += func_80013970(progress * 180.0f) * 300.0f;
                character_warpToPosition(character_getActiveIndex(), position);
            }
            break;
        case 4:
            if (actor_isAnimStopped(actor)) {
                chfantasycannon_setState(actor, 5);
            } else if (actor_getAnimTimer(actor) >= 0.5f) {
                chfantasycannon_spawnPlayerParticles();
                if (!actor->unk64_20 && actor_isAnimAt(actor, 0.5f)) {
                    actor->unk64_20 = TRUE;
                    character_popControlFlags(character_getActiveIndex());
                }
            }
            character_checkInterrupt(character_getActiveIndex(), 0x8C);
            chfantasycannon_updateCamera(actor);
            break;
        case 5:
            chfantasycannon_spawnPlayerParticles();
            if (character_isStable(character_getActiveIndex())) {
                chfantasycannon_setState(actor, 6);
            }
            character_checkInterrupt(character_getActiveIndex(), 0x8C);
            chfantasycannon_updateCamera(actor);
            break;
        case 6:
            if (timer_reachedZero_dupe(&actor->unk54)) {
                chfantasycannon_setState(actor, 1);
            } else {
                chfantasycannon_updateCamera(actor);
            }
            break;
    }
}

void chfantasycannon_setState(Actor *actor, s32 arg1) {
    Struct_chfantasycannon_Mem *mem;
    f32 rotation[3];
    f32 position[3];
    f32 launchSpeed;
    f32 speed;
    f32 gravity;
    Actor *other;
    f32 start[3];
    f32 offset[3];
    f32 above[3];
    f32 fall;

    mem = actor_getAdditionalMem(actor, 0);
    switch (arg1) {
        case 1:
            _subaddieDll_entrypoint_4(actor, 0);
            character_setControlsLocked(character_getActiveIndex(), 0);
            if (actor->unk64_19) {
                actor->unk64_19 = FALSE;
                _capod_entrypoint_3(0);
            }
            break;
        case 2:
            actor->unk54 = 1.0f;
            break;
        case 3:
            if (flag_getValue(FLAG_1E1_PHYSICAL_CCL_RainbowSpawned)) {
                other = _subaddiefind_findActorByPropId(0x40E, 0);
                if (other != NULL) {
                    actor_disableMarkerCollision(other);
                }
            }
            _subaddieDll_entrypoint_4(actor, 1);
            camera_getPositionRotation(character_getCameraIndex(character_getActiveIndex()), position, rotation);
            _capod_entrypoint_2(actor->marker, 0x2D, 0x10804);
            _capod_entrypoint_8(0);
            _capod_entrypoint_1(position, rotation);
            if (chfantasycannon_isFlagSet(actor)) {
                ml_vec3f_copy(mem->position, position);
                ml_vec3f_copy(mem->rotation, rotation);
            }
            character_setControlsLocked(character_getActiveIndex(), 1);
            actor->unk64_19 = TRUE;
            character_getCoords(character_getActiveIndex(), &actor->actorDataf[4]);
            *(s32 *)&actor->unk50 = video_getFrameInterval();
            video_setFrameInterval(4);
            break;
        case 4:
            if (chfantasycannon_isFlagSet(actor)) {
                ml_getOffsetFromPitchYaw(offset, 45.0f, ml_getYawBetween(actor->actorDataf, actor->position), 1250.0f);
                ml_vec3f_assign_value(start, actor->actorDataf[0] + offset[0], actor->actorDataf[1] + offset[1], actor->actorDataf[2] + offset[2]);
                character_warpToPosition(character_getActiveIndex(), start);
                gravity = -1250.0f;
                speed = 50.0f;
            } else {
                gravity = -800.0f;
                ml_vec3f_assign_value(above, actor->position[0], actor->position[1] + 350.0f, actor->position[2]);
                character_warpToPosition(character_getActiveIndex(), above);
                launchSpeed = 1700.0f;
                fall = -800.0f;
                speed = launchSpeed * launchSpeed - (actor->actorDataf[1] - above[1]) * (fall * 2.0f);
                if (speed > 0.0f) {
                    speed = sqrtf(speed);
                } else {
                    speed = launchSpeed;
                }
            }
            character_startDroneLaunch(character_getActiveIndex(), actor->actorDataf, speed, gravity);
            break;
        case 6:
            actor->unk54 = 0.25f;
            video_setFrameInterval(*(s32 *)&actor->unk50);
            chfantasycannon_setFlag(actor);
            if (flag_getValue(FLAG_1E1_PHYSICAL_CCL_RainbowSpawned)) {
                other = _subaddiefind_findActorByPropId(0x40E, 0);
                if (other != NULL) {
                    actor_enableMarkerCollision(other);
                }
            }
            break;
        case 5:
            break;
    }
    func_80102424(actor, arg1);
}

void chfantasycannon_updateCamera(Actor *actor) {
    f32 rotation[3];
    f32 position[3];
    f32 target[3];
    Struct_chfantasycannon_Mem *mem = actor_getAdditionalMem(actor, 0);

    if (chfantasycannon_isFlagSet(actor)) {
        if ((s32)actor->unk70_10 < 4) {
            _capod_entrypoint_1(mem->position, mem->rotation);
        } else {
            camera_getLookRotation(rotation, actor->actorDataf, mem->camera);
            _capod_entrypoint_1(mem->camera, rotation);
        }
    } else {
        character_getCoords(character_getActiveIndex(), target);
        ml_vec3f_interpolate(position, mem->camera, mem->position, ml_vec3f_distance_sq(target, actor->actorDataf) / ml_vec3f_distance_sq(actor->position, actor->actorDataf));
        camera_getLookRotation(rotation, target, position);
        _capod_entrypoint_1(position, rotation);
    }
}

void chfantasycannon_findCameraPosition(Actor *actor) {
    f32 yaw;
    f32 offset[3];
    f32 hit[3];
    s32 i;
    Struct_chfantasycannon_Mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    yaw = ml_getYawBetween(actor->position, actor->actorDataf) - 180.0f;
    for (i = 5; i >= 0; i++) {
        ml_getOffsetFromPitchYaw(offset, rand_f() * 10.0f + 25.0f, i * 12 + yaw, 2000.0f);
        ml_vec3f_sum(mem->camera, actor->actorDataf, offset);
        if (!mapModel_checkFloorCollision(actor->position, mem->camera, hit, 0)) {
            break;
        }
        ml_getOffsetFromPitchYaw(offset, rand_f() * 10.0f + 25.0f, i * -12 + yaw, 2000.0f);
        ml_vec3f_sum(mem->camera, actor->actorDataf, offset);
        if (!mapModel_checkFloorCollision(actor->position, mem->camera, hit, 0)) {
            break;
        }
    }
    ml_vec3f_sum(mem->position, mem->camera, actor->position);
    ml_vec3f_apply_scale(mem->position, 0.5f);
}

ActorData* chfantasycannon_actor47D_getActorData()
{
    return &D_80800D30_chfantasycannon;
}
void chfantasycannon_actor47E_draw(Actor *actor, GraphicsBuffers *arg1) {
    func_80101870(actor, arg1);
}

void chfantasycannon_actor47E_init(Actor *actor) {
    actor->rotation[1] = 0.0f;
    if (actor->unk74_7 == 0x38) {
        actor_mark_delete(actor);
    }
}

void chfantasycannon_actor47E_update(Actor *actor) {
    s32 character = _marker_getCharacterOnTop(actor->marker);

    if (character == 0) {
        if (timer_reachedZero_dupe(&actor->unk58) && !actor->unk64_20) {
            gcsfx_playPacked(0x731C5699);
            actor->unk58 = 0.5f;
        }
    }
    actor->unk64_20 = (character == 0);
}

ActorData* chfantasycannon_actor47E_getActorData()
{
    return &D_80800D78_chfantasycannon;
}
