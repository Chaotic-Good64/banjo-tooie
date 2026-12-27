#include "common.h"
#include "gameflags.h"

#define FIREFX_LINK_COUNT 16

typedef struct {
    f32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8[3];
    s16 padE;
    f32 unk10;
} Struct_chfirefx_Flame;

typedef struct {
    s32 light;
    f32 unk4;
    s16 flameCount;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u16 unk10;
    s16 unk12;
    u16 unk14;
    u16 unk16;
    s32 unk18[2];
    Struct_chfirefx_Flame flames[1];
} Struct_chfirefx_Mem;

typedef struct {
    s32 unk0;
    s32 count;
    s32 links[FIREFX_LINK_COUNT][2];
} Struct_chfirefx_Group;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chfirefx_EventArg;

void *actor_getAdditionalMem(Actor *, u32);
void *asset_load(s32);
void camera_getCoords(f32[3]);
u32 character_getActiveIndex(void);
u32 *actor_resizeAdditionalMem(Actor *, u32, u32);
void func_80103110(Actor *, u32);
s32 player_isCachedWithinRange(f32 *, s32);
s32 player_isHitSphereNearActor(Actor *, s32);
void player_getCachedCoords(f32 *);
void camera_getTargetPosition(f32 *);
void sfxsource_play(u8);
u8 sfxsource_playSoundList();
void light_setNearFar(s32, f32, f32);
void light_setFlags(s32, s32);
void draw_setRenderMode(u32);
void draw_setImageRenderState(Gfx **, void *);
s32 draw_drawImageAtPosition(Gfx **, s32, s32, f32[3], f32[3], s32);
void draw_finishImage(Gfx **);
s32 coords_isSphereVisible(f32 *, f32);
f32 ml_getYawBetween(f32[3], f32[3]);
void ml_scaleColor(u32 *, u32 *, f32);
s32 func_800F6438(u32);
s32 character_canReadInput(s32);
int character_isUsingWonderwing(s32);
s32 character_checkInterrupt(s32, u32);
s32 light_createNew(void);
void light_setColors(s32, u32[3]);
void light_setPosition(s32, f32[3]);
s32 map_getCurrent(void);
f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 ml_max_f(f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_set_length(f32[3], f32);
void ml_vec3f_to_vec3s(s16[3], f32[3]);
void ml_vec3s_to_vec3f(f32[3], s16[3]);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
int rand_percentChance(f32);
void rare_memcpy(void *, void *, int);
void sfxsource_set_fade_distances(u8, f32, f32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);
void _chhotwaterpoolbits_spawnSplash(Actor *, f32);
s32 _chlightfader_updateLight(s32, f32, s32);
void _subaddieaudioloop_freeActorSource(Actor *);
Actor *_subaddiefind_findActorByPropId(s32, s32);
void _subaddielink_init(s32 *);
void _subaddielink_setMarker(s32 *, ActorMarker *);
void _subaddielink_findMarker(s32 *);
Actor *_subaddielink_getActor(s32 *);
s32 _subaddiezone_isActorInZone(Actor *);

ActorData *chfirefx_actor3AC_getActorData(void);
ActorData *chfirefx_actor289_getActorData(void);
void chfirefx_initFlameData(Actor *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4);
void chfirefx_updateFlameSpread(Actor *arg0);
void chfirefx_draw(Actor *arg0, Gfx **arg1);
s32 chfirefx_actor3AC_eventHandler(Actor *arg0, s32 arg1, Struct_chfirefx_EventArg arg2);
void chfirefx_setDistances(Actor *arg0, s16 arg1, s16 arg2);
s32 chfirefx_spawnFlames(Actor *arg0);
void chfirefx_updateSound(Actor *actor);
void chfirefx_updateLight(Actor *arg0);
void chfirefx_updateGroupSound(Actor *arg0);
void chfirefx_addToGroup(Actor *arg0, Actor *arg1);

void _chfirefx_updateFlameSpread(Actor *);
void func_80105834(Actor *);
void _chfirefx_draw(Actor *, GraphicsBuffers *);
void chfirefx_actor3AC_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 _chfirefx_actor3AC_eventHandler(Actor *, ActorEventId, s32);
void chfirefx_update(Actor *arg0);
void func_80102EC0(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chfirefx_init(Actor *arg0);

ActorData D_80801200_chfirefx = {
    /*0x0*/ 0x314,
    /*0x2*/ 0x3AC,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 2,
    /*0x8*/ NULL,
    /*0xC*/ _chfirefx_updateFlameSpread,
    /*0x10*/ func_80105834,
    /*0x14*/ _chfirefx_draw,
    /*0x18*/ 0xED8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfirefx_actor3AC_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x6402,
    /*0x40*/ _chfirefx_actor3AC_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801248_chfirefx = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x289,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfirefx_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x88,
    /*0x32*/ 0,
    /*0x34*/ chfirefx_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2E02,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s16 D_80801290_chfirefx[12] = {
    0x0013, 0x0483, 0x0206, 0x0007, 0x0016, 0x1F40, 0x000E, 0x0133,
    0x0170, 0x0180, 0x0003, 0x0000,
};

u32 D_808012A8_chfirefx[3] = { 255, 192, 64 };

ActorData *chfirefx_actor3AC_getActorData(void) {
    return &D_80801200_chfirefx;
}

ActorData *chfirefx_actor289_getActorData(void) {
    return &D_80801248_chfirefx;
}

void chfirefx_actor3AC_init(Actor *arg0) {
    s32 flags;

    flags = 0xD;
    if (arg0->unk74_6) {
        flags = 0x2D;
    }
    arg0->unk74_6 = FALSE;
    chfirefx_initFlameData(arg0, arg0->scale, arg0->unk74_7, arg0->rotation[1], flags);
}

void chfirefx_initFlameData(Actor *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    Struct_chfirefx_Mem *mem;
    Actor *other;

    mem = (Struct_chfirefx_Mem *)actor_resizeAdditionalMem(arg0, 0, arg3 * sizeof(Struct_chfirefx_Flame) + 0x20);
    mem->unkC = arg3;
    mem->unk4 = arg1;
    mem->unkA = mem->flameCount = 0;
    mem->unkE = 0;
    mem->unk10 = arg4;
    mem->unk12 = arg2;
    mem->unk14 = arg1 * 150.0f;
    mem->unk16 = arg1 * 850.0f;
    if ((arg4 & 8) && arg2 <= 70.0f) {
        mem->unkE = 1;
    }
    if (arg4 & 0x10) {
        mem->unkE = 1;
    }
    other = _subaddiefind_findActorByPropId(0x289, 0);
    _subaddielink_setMarker(mem->unk18, other ? other->marker : NULL);
    arg0->unk64_20 = map_getCurrent() == 0xED;
}

void chfirefx_updateFlameSpread(Actor *arg0) {
    Struct_chfirefx_Mem *mem;
    s32 character;
    s32 i;
    f32 dt;
    f32 push;
    f32 fade;
    Struct_chfirefx_Flame *flames;
    Struct_chfirefx_Flame *flame;
    f32 sp54[3];
    f32 sp48[3];

    mem = actor_getAdditionalMem(arg0, 0);
    character = character_getActiveIndex();
    timer_reachedZero(&arg0->unk58);
    switch ((s32)arg0->unk70_10) {
        case 2:
            mem->unkA += 2;
            if (mem->unkA >= mem->unkC) {
                mem->unkA = mem->unkC;
            }
            if ((mem->unk10 & 4) && func_800F6438(character) && !character_isUsingWonderwing(character) && character_canReadInput(character)
                && player_isHitSphereNearActor(arg0, mem->unk12) && character_checkInterrupt(character, 0x51) == 2) {
                _chhotwaterpoolbits_spawnSplash(arg0, 0.75f);
            }
            break;
        case 1:
            mem->unkA -= 2;
            if (mem->unkA < 0) {
                mem->unkA = 0;
            }
            break;
    }
    if (chfirefx_spawnFlames(arg0)) {
        dt = time_getDelta();
        push = mem->unk4 * dt * 50.0f;
        fade = mem->unk4 * dt * 400.0f;
        flame = flames = mem->flames;
        for (i = 0; i < mem->flameCount;) {
            flame->unk0 += dt * 15.0f;
            if ((s32)flame->unk0 >= 9) {
                mem->flameCount--;
                if (mem->flameCount > 0) {
                    rare_memcpy(flame, &flames[mem->flameCount], sizeof(Struct_chfirefx_Flame));
                }
                continue;
            }
            flame->unk4 += fade;
            flame->unk8[1] += dt * flame->unk4;
            ml_vec3s_to_vec3f(sp54, flame->unk8);
            ml_vec3f_add(sp54, arg0->position);
            if (ml_get_dist_sq_horiz_vec3f(sp54, arg0->position) > (0.4f * mem->unk12) * (0.4f * mem->unk12)) {
                ml_getdiff_vec3f(sp48, arg0->position, sp54);
                sp48[1] = 0.0f;
                ml_vec3f_set_length(sp48, push);
                flame->unk8[0] += sp48[0];
                flame->unk8[2] += sp48[2];
            }
            flame++;
            i++;
        }
    }
    if (mem->unk10 & 1) {
        chfirefx_updateLight(arg0);
    }
    chfirefx_updateGroupSound(arg0);
}

void chfirefx_draw(Actor *arg0, Gfx **arg1) {
    Struct_chfirefx_Mem *temp_v0;
    f32 *temp_s5;
    Struct_chfirefx_Flame *var_s0;
    s32 var_s2;
    f32 sp6C[3];
    f32 sp60[3];
    f32 temp_f20;
    void *temp_s1;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_s5 = arg0->position;
    if (coords_isSphereVisible(temp_s5, ml_max_f(75.0f, temp_v0->unk12) * 2.5f * 0.6f)) {
        arg0->unk7C_12 = TRUE;
        if (temp_v0->flameCount != 0) {
            var_s0 = temp_v0->flames;
            temp_s1 = asset_load(0x9CE);
            draw_setRenderMode(1);
            draw_setImageRenderState(arg1, temp_s1);
            draw_setDistanceCheck(1);
            for (var_s2 = 0; var_s2 < temp_v0->flameCount; var_s2++, var_s0++) {
                temp_f20 = var_s0->unk10 * temp_v0->unk4 * 0.5f;
                ml_vec3s_to_vec3f(sp6C, var_s0->unk8);
                ml_vec3f_add(sp6C, temp_s5);
                ml_vec3f_assign_value(sp60, temp_f20, temp_f20, temp_f20);
                draw_drawImageAtPosition(arg1, (s32) var_s0->unk0, var_s0->unk6, sp6C, sp60, 0xC0);
            }
            draw_finishImage(arg1);
        }
    }
}

s32 chfirefx_actor3AC_eventHandler(Actor *arg0, s32 arg1, Struct_chfirefx_EventArg arg2) {
    Struct_chfirefx_Mem *mem;

    switch (arg1) {
        case 0x95:
            mem = actor_getAdditionalMem(arg0, 0);
            _subaddielink_findMarker(mem->unk18);
            mem->light = 0;
            if (mem->unk10 & 1) {
                chfirefx_updateLight(arg0);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chfirefx_setDistances(Actor *arg0, s16 arg1, s16 arg2) {
    Struct_chfirefx_Mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_v0->unk14 = arg1;
    temp_v0->unk16 = arg2;
}

s32 chfirefx_spawnFlames(Actor *arg0) {
    Struct_chfirefx_Mem *mem;
    s32 i;
    f32 sp8C[3];
    f32 sp80[3];
    Struct_chfirefx_Flame *flame;
    f32 yaw;
    f32 offset;

    mem = actor_getAdditionalMem(arg0, 0);
    i = 0;
    if (mem->flameCount >= mem->unkA) {
        return 1;
    }
    if (mem->unkE == 1) {
        if (arg0->unk58 != 0.0f) {
            return 1;
        }
        arg0->unk58 = 0.06f;
    }
    camera_getCoords(sp8C);
    while (mem->flameCount < mem->unkA && i < 2) {
        flame = &mem->flames[mem->flameCount];
        flame->unk0 = 0.0f;
        flame->unk4 = rand_iBounded(30, 40) * mem->unk4;
        flame->unk10 = rand_fBounded(0.8f, 1.2f);
        flame->unk6 = rand_percentChance(0.5f);
        yaw = ml_getYawBetween(arg0->position, sp8C);
        offset = rand_fBounded(-90.0f, 90.0f);
        ml_vec3f_getVecFromYaw(sp80, offset + yaw, rand_fBounded(mem->unk12 * 0.25f, mem->unk12));
        ml_vec3f_to_vec3s(flame->unk8, sp80);
        i++;
        mem->flameCount++;
    }
    return 1;
}

void chfirefx_updateSound(Actor *actor) {
    Struct_chfirefx_Mem *mem;
    f32 sp30[3];
    s32 audible;

    mem = actor_getAdditionalMem(actor, 0);
    audible = actor->unk70_10 == 2;
    if (actor->unk64_20) {
        audible &= !flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    }
    camera_getTargetPosition(sp30);
    if (audible && mem->unk16 * mem->unk16 < ml_vec3f_distance_sq(sp30, actor->position)) {
        audible = FALSE;
    }
    if (audible) {
        if (actor->unk5F == 0) {
            actor->unk5F = sfxsource_playSoundList(actor->unk5F, actor->position, D_80801290_chfirefx);
        }
        if (actor->unk5F != 0) {
            sfxsource_playSoundList(actor->unk5F, actor->position, NULL);
            sfxsource_set_fade_distances(actor->unk5F, (u32) mem->unk14, (u32) mem->unk16);
            sfxsource_play(actor->unk5F);
        }
    } else {
        _subaddieaudioloop_freeActorSource(actor);
    }
}

void chfirefx_updateLight(Actor *arg0) {
    Struct_chfirefx_Mem *mem;
    f32 sp48[3];
    s32 isNew;
    s32 visible;

    mem = actor_getAdditionalMem(arg0, 0);
    isNew = FALSE;
    if (mem->flameCount == 0) {
        if (mem->light != 0) {
            mem->light = _chlightfader_updateLight(mem->light, 1.6f, 1);
        }
        return;
    }
    if (mem->light == 0) {
        s32 kind = 9;

        mem->light = light_createNew();
        if (!(mem->unk10 & 0x20)) {
            kind = 0xB;
        }
        light_setFlags(mem->light, kind);
        light_setNearFar(mem->light, ml_max_f(75.0f, mem->unk12) * 2.5f, ml_max_f(75.0f, mem->unk12) * 2.5f * 3.0f);
        ml_vec3f_copy(sp48, arg0->position);
        sp48[1] += mem->unk12 * 0.4f;
        light_setPosition(mem->light, sp48);
        isNew = TRUE;
    }
    visible = arg0->unk7C_12 || player_isCachedWithinRange(arg0->position, ml_max_f(75.0f, mem->unk12) * 2.5f * 3.0f);
    if (arg0->unk78 && !_subaddiezone_isActorInZone(arg0)) {
        visible = FALSE;
    }
    if (isNew || visible) {
        u32 color[3];

        if (!arg0->unk74_5) {
            ml_vec3f_copy(sp48, arg0->position);
            sp48[1] += mem->unk12 * 0.4f;
            light_setPosition(mem->light, sp48);
        }
        ml_scaleColor(color, D_808012A8_chfirefx, rand_fBounded(0.8f, 1.0f));
        light_setColors(mem->light, color);
    }
}

void chfirefx_updateGroupSound(Actor *arg0) {
    Struct_chfirefx_Mem *mem;
    Actor *group;

    mem = actor_getAdditionalMem(arg0, 0);
    group = _subaddielink_getActor(mem->unk18);
    if (group == NULL || arg0->unk70_10 != 2) {
        chfirefx_updateSound(arg0);
    } else {
        chfirefx_addToGroup(group, arg0);
    }
}

void chfirefx_init(Actor *arg0) {
    Struct_chfirefx_Group *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < FIREFX_LINK_COUNT; i++) {
        _subaddielink_init(mem->links[i]);
    }
    mem->count = 0;
    mem->unk0 = arg0->rotation[1];
}

void chfirefx_update(Actor *arg0) {
    Actor *fires[FIREFX_LINK_COUNT];
    Struct_chfirefx_Group *mem;
    s32 i;
    s32 count;
    f32 distances[FIREFX_LINK_COUNT];
    f32 sp48[3];
    s32 j;
    f32 distance;
    Actor *fire;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0, count = 0; i < mem->count; i++) {
        fires[count] = _subaddielink_getActor(mem->links[i]);
        if (fires[count] != NULL) {
            count++;
        }
    }
    func_80103110(arg0, 0);
    mem->count = 0;
    if (count != 0) {
        if (mem->unk0 >= count) {
            for (i = 0; i < count; i++) {
                chfirefx_updateSound(fires[i]);
            }
        } else {
            player_getCachedCoords(sp48);
            for (i = 0; i < count; i++) {
                distances[i] = ml_vec3f_distance_sq(sp48, fires[i]->position);
            }
            for (j = 1; j < count; j++) {
                for (i = j; i > 0 && distances[i] < distances[i - 1]; i--) {
                    distance = distances[i];
                    fire = fires[i];
                    distances[i] = distances[i - 1];
                    distances[i - 1] = distance;
                    fires[i] = fires[i - 1];
                    fires[i - 1] = fire;
                    continue;
                }
            }
            for (i = 0; i < mem->unk0; i++) {
                chfirefx_updateSound(fires[i]);
            }
        }
    }
}

void chfirefx_addToGroup(Actor *arg0, Actor *arg1) {
    Struct_chfirefx_Group *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddielink_setMarker(mem->links[mem->count++], arg1->marker);
    func_80103110(arg0, 1);
}
