#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x60];
    u32 unk64_31 : 14;
    u32 unk64_17 : 1;
    u32 unk64_16 : 17;
    u8 pad68[0xC];
    u8 unk74_7 : 7;
    u8 unk74_0 : 1;
} Struct_chflamer_1;

typedef struct {
    f32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8[3];
    s16 unkE;
    f32 unk10;
} Struct_chflamer_flame;
typedef struct {
    s32 light;
    s16 unk4;
    f32 unk8[3];
    u8 unk14;
    s16 count;
    s16 unk18;
    Struct_chflamer_flame flames[20];
    s32 unk1AC;
    f32 unk1B0;
    s32 unk1B4[2];
} Struct_chflamer_mem;
typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chflamer_arg2;

extern s32 _chflamer_spawnChild[];

void actorMarker_mark_delete(ActorMarker *);
s32 mapModel_getLightingType();
s32 ml_min_i(s32, s32);
int rand_percentChance(f32);
Actor *_subaddielink_getActor(s32 *);
s32 _subaddielink_findMarker(s32 *);
void *actor_getAdditionalMem(Actor *, u32);
s32 actor_hasStorageState(Actor *);
void ml_vec3f_copy(f32 *, f32 *);
s32 timer_reachedZero(f32 *);
s32 _chlightfader_updateLight(s32, f32, s32);
f32 time_getDelta(void);
void rare_memcpy(void* dst, void* src, int length);
void ml_vec3f_add(f32[3], f32[3]);
f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_set_length(f32 *, f32);
s32 light_createNew(void);
s32 _subaddievolume_getRandomPositions(Actor *, f32 (*)[3], s32, s32, s32 *);
s32 rand_iBounded(s32, s32);
void ml_vec3f_subtract(f32 dst[3], f32 src[3]);
void ml_vec3f_to_vec3s(s16 dst[3], f32 src[3]);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3s_to_vec3f(f32 *, s16 *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
f32 rand_fBounded(f32, f32);
void _subaddielink_setMarker(s32*, s32);
Actor* actorList_getFromMarker(ActorMarker *);
Actor* actor_spawnChild(s32, Actor**);
void _subaddielink_init(s32 *);
void light_setColors(s32, u32[3]);
void light_setPosition(s32, f32[3]);
void light_setNearFar(s32, f32, f32);
s32 coords_isSphereVisible(f32 *, f32);
void ml_scaleColor(u32 *, u32 *, f32);
f32 actor_getBoundingSphere(Actor *, f32 *);

void chflamer_removeChild(Actor *this);
s32 chflamer_addFlamesFromVolume(Actor *actor, Actor *target);
void chflamer_addFlame(Actor *actor, f32 position[3]);
void chflamer_updateSound(Actor *arg0);
void chflamer_updateLight(Actor *arg0, Actor *arg1);

void chflamer_update(Actor *actor);
void func_80105834(Actor *);
void chflamer_draw(Actor *actor, Gfx **gfx);
void chflamer_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chflamer_eventHandler(Actor *actor, s32 event, Struct_chflamer_arg2 arg2);

ActorData D_80800B20_chflamer = {
    /*0x0*/ 0x30B,
    /*0x2*/ 0x3A2,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chflamer_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chflamer_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x1BC,
    /*0x32*/ 0,
    /*0x34*/ chflamer_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chflamer_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800B68_chflamer[5] = { 0x00130483, 0x001636B0, 0x000E0133, 0x01700180, 0x00000000 };
u32 D_80800B7C_chflamer[3] = { 224, 224, 128 };

ActorData* chflamer_getActorData()
{
    return &D_80800B20_chflamer;
}

void chflamer_init(Actor *arg0) {
    Struct_chflamer_mem *local;
    Struct_chflamer_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    local = mem;
    mem->count = 0;
    mem->unk18 = 0;
    mem->unk1AC = 0;
    if (mapModel_getLightingType() > 0) {
        local->unk4 = 0x190;
    }
}

void chflamer_update(Actor *actor) {
    Struct_chflamer_mem *mem;
    Actor *target;
    s32 i;
    f32 delta;
    f32 distance;
    f32 speed;
    Struct_chflamer_flame *flame;
    f32 position[3];
    f32 offset[3];

    mem = actor_getAdditionalMem(actor, 0);
    target = _subaddielink_getActor(mem->unk1B4);
    if (target != NULL && !actor_hasStorageState(target)) {
        mem->unk1B0 = actor_getBoundingSphere(target, NULL);
        ml_vec3f_copy(actor->position, target->position);
        ml_vec3f_copy(actor->rotation, target->rotation);
        actor->scale = target->scale;
    }
    chflamer_updateSound(actor);
    switch (actor->unk70_10) {
        case 1:
            if (target == NULL || !target->unk74_24) {
                chflamer_removeChild(actor);
                target = NULL;
            }
            mem->unk18 += 2;
            if (mem->unk18 >= 20) {
                mem->unk18 = 20;
                actor->unk70_10 = 2;
            }
            break;
        case 2:
            if (timer_reachedZero(&actor->unk58) || target == NULL || !target->unk74_24) {
                chflamer_removeChild(actor);
                target = NULL;
            }
            break;
        case 3:
            mem->unk18--;
            if (mem->unk18 <= 0) {
                mem->unk18 = 0;
                if (mem->count == 0) {
                    if (mapModel_getLightingType() > 0) {
                        mem->light = _chlightfader_updateLight(mem->light, 1.0f, 2);
                    }
                    actorMarker_mark_delete(actor->marker);
                    return;
                }
            }
            break;
    }
    if (chflamer_addFlamesFromVolume(actor, target)) {
        delta = time_getDelta();
        distance = delta * 50.0f;
        speed = delta * 300.0f;
        flame = mem->flames;
        for (i = 0; i < mem->count;) {
            flame->unk0 += delta * 15.0f;
            if ((s32)flame->unk0 > 8) {
                mem->count--;
                if (mem->count > 0) {
                    rare_memcpy(flame, &mem->flames[mem->count], sizeof(Struct_chflamer_flame));
                }
                continue;
            }
            flame->unk4 = flame->unk4 + speed;
            flame->unk8[1] = flame->unk8[1] + delta * flame->unk4;
            ml_vec3s_to_vec3f(position, flame->unk8);
            ml_vec3f_add(position, actor->position);
            if (ml_get_dist_sq_horiz_vec3f(position, actor->position) > 1600.0f) {
                ml_getdiff_vec3f(offset, actor->position, position);
                offset[1] = 0.0f;
                ml_vec3f_set_length(offset, distance);
                flame->unk8[0] += offset[0];
                flame->unk8[2] += offset[2];
            }
            flame++;
            i++;
        }
    }
    if (mapModel_getLightingType() > 0) {
        chflamer_updateLight(actor, target);
    }
}

void chflamer_draw(Actor *actor, Gfx **gfx) {
    Struct_chflamer_mem *mem;
    Struct_chflamer_flame *flame;
    f32 scale;
    f32 size;
    s32 i;
    f32 sp68[3];
    f32 sp5C[3];
    s32 sprite;

    mem = actor_getAdditionalMem(actor, 0);
    sprite = asset_load(0x9CE);
    draw_setRenderMode(1);
    draw_setImageRenderState(gfx, sprite);
    scale = ml_map_f(mem->unk1B0, 50.0f, 200.0f, 0.6f, 1.6f) * 0.5f;
    flame = mem->flames;
    for (i = 0; i < mem->count; i++, flame++) {
        size = flame->unk10 * scale;
        ml_vec3s_to_vec3f(sp68, flame->unk8);
        ml_vec3f_add(sp68, actor->position);
        ml_vec3f_assign_value(sp5C, size, size, size);
        draw_drawImageAtPosition(gfx, (s32)flame->unk0, flame->unk6, sp68, sp5C, 0xC0);
    }
    draw_finishImage(gfx);
}

s32 chflamer_eventHandler(Actor *actor, s32 event, Struct_chflamer_arg2 arg2) {
    Struct_chflamer_mem *mem;

    switch (event) {
        case 0x95:
            mem = actor_getAdditionalMem(actor, 0);
            _subaddielink_findMarker(mem->unk1B4);
            if (mapModel_getLightingType() > 0) {
                mem->light = light_createNew();
                mem->unk14 = 0;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chflamer_updateEvent(Struct_chflamer_1 *this, ActorMarker *arg1) {
    void *unused = &arg1;

    if (!this->unk64_17 && !this->unk74_0) {
        if (arg1 != NULL && (*(u16 *)((u8 *)arg1 + 0x18) & 1)) {
            event_sendToActorByMarker(arg1, 0x92, 0);
        }
        this->unk74_0 = 1;
        event_sendToActor((Actor *)this, 0x2B, 1);
        _chbaddiesetup_addCallbackWithTwoArgs(_chflamer_spawnChild, (ActorMarker *)this->unk0, 0);
    }
}

void chflamer_spawnChild(ActorMarker *arg0, u8 arg1) {
    Actor *actor = actorList_getFromMarker(arg0);
    Actor *flame;

    if (!actor->unk64_17) {
        flame = actor_spawnChild(0x3A2, &actor);
        if (flame != NULL) {
            _subaddielink_setMarker(((Struct_chflamer_mem *)actor_getAdditionalMem(flame, 0))->unk1B4, (s32)arg0);
            flame->unk58 = rand_fBounded(4.0f, 6.0f);
            flame->unk70_10 = 1;
        }
    }
}

void chflamer_removeChild(Actor *this) {
    Struct_chflamer_mem *mem;
    Actor *other;

    mem = actor_getAdditionalMem(this, 0);
    other = _subaddielink_getActor(mem->unk1B4);
    if (other != NULL) {
        other->unk74_24 = FALSE;
        event_sendToActor(other, 0x2B, 0);
    }
    _subaddielink_init(mem->unk1B4);
    this->unk70_10 = 3;
}

s32 chflamer_addFlamesFromVolume(Actor *actor, Actor *target) {
    f32 positions[20][3];
    Struct_chflamer_mem *mem;
    s32 i;
    s32 added;
    s32 count;

    mem = actor_getAdditionalMem(actor, 0);
    added = 0;
    if (mem->count >= mem->unk18) {
        return 1;
    }
    while (mem->count < mem->unk18) {
        count = _subaddievolume_getRandomPositions(target, positions, 2, ml_min_i(20, mem->unk18 - mem->count), &mem->unk1AC);
        if (count >= 0) {
            added++;
        }
        if (count <= 0) {
            break;
        }
        for (i = 0; i < count; i++) {
            chflamer_addFlame(actor, positions[i]);
        }
    }
    return added;
}

void chflamer_addFlame(Actor *actor, f32 position[3]) {
    Struct_chflamer_mem *mem;
    Struct_chflamer_flame *flame;

    mem = actor_getAdditionalMem(actor, 0);
    if (mem->count < mem->unk18) {
        flame = &mem->flames[mem->count];
        flame->unk0 = 0.0f;
        flame->unk4 = rand_iBounded(30, 40);
        flame->unk10 = rand_fBounded(0.8f, 1.2f);
        flame->unk6 = rand_percentChance(0.5f);
        ml_vec3f_subtract(position, actor->position);
        ml_vec3f_to_vec3s(flame->unk8, position);
        mem->count++;
    }
}

void chflamer_updateSound(Actor *arg0) {
    _subaddieaudioloop_updateNear(arg0, arg0->position, 1, -1, D_80800B68_chflamer);
}

void chflamer_updateLight(Actor *arg0, Actor *arg1) {
    Struct_chflamer_mem *mem;
    f32 sp40[3];
    f32 sp3C;
    s32 pad;
    u32 sp2C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 != NULL) {
        sp3C = actor_getBoundingSphere(arg1, sp40) * 0.75f;
        mem->unk4 = sp3C;
    } else {
        sp3C = mem->unk4;
        ml_vec3f_copy(sp40, mem->unk8);
    }
    if (!mem->unk14 || coords_isSphereVisible(arg0->position, 3.0f * sp3C) || coords_isSphereVisible(mem->unk8, 3.0f * sp3C)) {
        ml_scaleColor(sp2C, D_80800B7C_chflamer, rand_fBounded(0.8f, 1.0f));
        ml_vec3f_copy(mem->unk8, sp40);
        light_setPosition(mem->light, sp40);
        light_setColors(mem->light, sp2C);
        light_setNearFar(mem->light, sp3C, 3.0f * sp3C);
    }
    mem->unk14 = 1;
}
