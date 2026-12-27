#include "common.h"

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    s32 unk28;
} Struct_chtorpedo_B8;

typedef struct {
    s8 unk0;
} Struct_chtorpedo_1E0;

typedef struct {
    u8 pad0[0x30];
    s32 unk30;
} Struct_ch_torpedo_temp_v0;

typedef struct {
    u8 pad0[0x14];
    f32 unk14[3];
    f32 unk20;
    f32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} Struct_chtorpedo_entrypoint_0;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    void (*unk2C)(s32, s32, s32);
    s32 unk30;
} Struct_chtorpedo_eventHandler;

void *actor_getAdditionalMem(Actor *, u32);
f32 time_getDelta(void);
s32 actor_updateMovement(Actor *, s32);
void actor_getVectorB(f32[3]);
s32 actor_enableCollision(Actor *);
void collision_setSource(s32, s32);
ActorMarker *actor_findNearestAlongPath(ActorMarker *, f32 *, f32 *, f32);
void collision_clearSource();
s32 actor_disableCollision(Actor *);
s32 player_findCharacterHitBySegment(f32 arg0[3], f32 arg1[3], f32 arg2, s32 arg3);
void actor_mark_delete(Actor *);
s32 _fxairbub_spawnBubbles(f32 *, f32, f32, f32);
s32 _fxdlsmoke_spawnAtPosition(f32 *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void func_800E1610(s32, f32, f32, f32[3]);
void ml_vec3f_getVectorOfMagnitude(f32[3], f32[3], f32);
void ml_vec3f_add(f32[3], f32[3]);
s32 _chlightfader_updateLight(s32, f32, s32);
s32 light_createNew(void);
void light_setColors(s32, u32[3]);
void light_setPosition(s32, f32[3]);
void light_setNearFar(s32, f32, f32);
void func_80109BEC(f32 *, f32, s32, s32, s32, ActorMarker *);
s32 func_8010CC10(f32 *, f32);
void _sumissilehome_setTurnSpeed(Actor *, void *, f32);
void _sumissilehome_findTarget(Actor *, void *, f32, f32);
Actor *actor_spawnWithYaw_f32(u32, f32 *, s32);
s32 collision_findLineHit(f32 *, f32 *, f32 *, s32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_set_length(f32 *, f32);
void ml_vec3f_copy(f32 *, f32 *);

void chtorpedo_spawnTrail(Actor *this, Actor *arg1);
void chtorpedo_spawnImpact(Actor *this);
void chtorpedo_setState(Actor *this, s32 arg1);
void chtorpedo_updateRotation(Actor *actor);

void chtorpedo_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chtorpedo_free(s32 *arg0);
void *func_80108ED0();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtorpedo_eventHandler(Actor *this, s32 arg1, s32 arg2);

s32 D_80800840_chtorpedo[29] = {
    0x000C0023, 0x002B0200, 0x0280002D, 0x00140028, 0x00220014, 0x001E0023, 0x0030041A, 0x000C002D,
    0x002B0180, 0x0200002D, 0x00320046, 0x00220021, 0x0026002E, 0x003A061A, 0x000C0037, 0x002B0100,
    0x0180002D, 0x00460050, 0x00220028, 0x00350040, 0x004C071A, 0x000C003C, 0x002D0050, 0x005A002B,
    0x00800100, 0x0022003D, 0x0040004A, 0x0059081A, 0x00000000,
};

s32 D_808008B4_chtorpedo[16] = {
    0x0610001D, 0x09D60015, 0x00190099, 0x00320002, 0x00161000, 0x001E001E, 0x001E000E, 0x0032003C,
    0x00190000, 0x00000022, 0x009900CC, 0x01800200, 0x002A0008, 0x000800B3, 0x00B3000F, 0x00000000,
};

s32 D_808008F4_chtorpedo[9] = {
    0x002B0066, 0x008C0022, 0x000C000C, 0x001C001C, 0x002CFFD8, 0xFFD8FFD8, 0x00280028, 0x0028011A,
    0x00000000,
};

s32 D_80800918_chtorpedo[14] = {
    0x00220033, 0x00660100, 0x0166002B, 0x00730073, 0x00180000, 0x00132600, 0x26000022, 0x00260033,
    0x009900B3, 0x002CFFD8, 0xFFD8FFD8, 0x00280028, 0x0028011A, 0x00000000,
};

u32 D_80800950_chtorpedo[3] = { 255, 192, 64 };

ActorData D_8080095C_chtorpedo = {
    /*0x0*/ 0x27A,
    /*0x2*/ 0x168,
    /*0x4*/ 0x627,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtorpedo_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chtorpedo_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x34,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chtorpedo_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chtorpedo_spawnTrail(Actor *this, Actor *arg1) {
    if (this->position[1] < *(f32 *)((u8 *)arg1 + 0x24)) {
        func_800BABB8(_fxairbub_spawnBubbles(this->position, 5.0f, this->position[1] + 200.0f, 1.0f), this->position, NULL, 1.0f, D_808008F4_chtorpedo);
    } else {
        func_800BABB8(_fxdlsmoke_spawnAtPosition(this->position), this->position, NULL, 1.0f, D_80800918_chtorpedo);
    }
}

void chtorpedo_spawnImpact(Actor *this) {
    Struct_chtorpedo_B8 *local = (Struct_chtorpedo_B8 *)actor_getAdditionalMem(this, 0);
    f32 pos[3];

    if (local->unk28 == 0) {
        func_800E1610(0, 20.0f, 0.6f, this->position);
        ml_vec3f_getVectorOfMagnitude(pos, &this->actorDataf[4], -70.0f);
        ml_vec3f_add(pos, this->position);
        func_800BABB8(0, pos, NULL, 1.0f, D_808008B4_chtorpedo);
        ml_vec3f_getVectorOfMagnitude(pos, &this->actorDataf[4], -50.0f);
        ml_vec3f_add(pos, this->position);
        if (this->position[1] < local->unk24) {
            func_800BABB8(_fxairbub_spawnBubbles(pos, 100.0f, pos[1] + 200.0f, 1.0f), pos, this->position, 1.0f, D_80800840_chtorpedo);
        }
    }
}

void chtorpedo_setState(Actor *this, s32 arg1) {
    s32 light;
    s32 index;
    f32 position[3];

    if (arg1 != this->unk70_10) {
        func_80101FDC(this, arg1);
        switch (this->unk70_10) {
            case 3:
                light = light_createNew();
                light_setColors(light, D_80800950_chtorpedo);
                light_setPosition(light, this->position);
                light_setNearFar(light, 300.0f, 750.0f);
                collision_setSource(6, this);
                func_80109BEC(this->position, 150.0f, 2, 0, 0, this->marker);
                if (func_8010CC10(this->position, 150.0f)) {
                    ml_vec3f_getVectorOfMagnitude(position, &this->actorDataf[4], -200.0f);
                    ml_vec3f_add(position, this->position);
                    func_8010CCE0();
                    while ((index = func_8010CCEC()) != -1) {
                        character_tryPositionalDamageInterrupt(index, ((Struct_chtorpedo_1E0 *)actor_getAdditionalMem(this, 0))->unk0, 1, 7, position);
                    }
                }
                _chlightfader_updateLight(light, 1.0f, 1);
                collision_clearSource();
                chtorpedo_spawnImpact(this);
                break;
        }
    }
}

void chtorpedo_updateRotation(Actor *actor) {
    f32 result[2];

    ml_getPitchYawFromVector((f32 *)((u8 *)actor + 0x28), result);
    *(f32 *)((u8 *)actor + 0x44) = -result[0];
    *(f32 *)((u8 *)actor + 0x48) = result[1];
}

void chtorpedo_free(s32 *arg0) {
    Struct_ch_torpedo_temp_v0 *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    if ((*(s32 (**)(s32, s32, s32))((s8 *)(temp_v0) + 0x2C)) != NULL) {
        (*(s32 (**)(s32, s32, s32))((s8 *)(temp_v0) + 0x2C))(*arg0, 5, temp_v0->unk30);
    }
}

void chtorpedo_update(Actor *actor) {
    f32 time;
    f32 delta;
    s32 target;
    s32 surface;
    s32 hit;
    Struct_chtorpedo_entrypoint_0 *mem;
    s32 pad;

    mem = (Struct_chtorpedo_entrypoint_0 *)actor_getAdditionalMem(actor, 0);
    time = mem->unk20;
    delta = time_getDelta();

    switch (actor->unk70_10) {
        case 2:
            _sumissilehome_update(actor, mem);
            surface = actor_updateMovement(actor, 0x100004);
            if (surface == 0x20) {
                actor_getVectorB(actor->position);
            }
            chtorpedo_updateRotation(actor);
            actor->rotation[2] += delta * 1200.0f;
            chtorpedo_spawnTrail(actor, (Actor *)mem);
            actor_enableCollision(actor);
            collision_setSource(6, actor);
            target = actor_findNearestAlongPath(actor->marker, mem->unk14, actor->position, 40.0f);
            collision_clearSource();
            actor_disableCollision(actor);
            hit = target != 0;
            if (player_findCharacterHitBySegment(mem->unk14, actor->position, 40.0f, *(s8 *)mem) != -1) {
                hit = TRUE;
            }
            if (surface == 0x20 || hit || time > 3.0f) {
                chtorpedo_setState(actor, 3);
            }
            break;
        case 3:
            actor_mark_delete(actor);
            break;
    }
    mem->unk20 = time + delta;
    ml_vec3f_copy(mem->unk14, actor->position);
}

ActorMarker *chtorpedo_spawn(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3, s32 arg4, f32 arg5) {
    Struct_chtorpedo_entrypoint_0 *mem;
    f32 sp30[3];
    Actor *actor;
    f32 sp20[3];

    if (collision_findLineHit(arg1, arg0, sp30, 0x20020)) {
        ml_getdiff_vec3f(sp20, arg1, arg0);
        ml_vec3f_set_length(sp20, 1.0f);
        ml_vec3f_add(arg0, sp20);
    }
    actor = actor_spawnWithYaw_f32(0x168, arg0, 0);
    mem = (Struct_chtorpedo_entrypoint_0 *)actor_getAdditionalMem(actor, 0);
    actor->actorDataf[7] = 0.0f;
    ml_vec3f_copy(&actor->actorDataf[4], arg2);
    chtorpedo_updateRotation(actor);
    ml_vec3f_copy(mem->unk14, arg0);
    mem->unk20 = 0.0f;
    mem->unk2C = arg3;
    mem->unk30 = arg4;
    mem->unk24 = arg5;
    mem->unk28 = 0;
    actor_disableCollision(actor);
    _sumissilehome_init(actor, mem);
    _sumissilehome_setExcludedPlayer(actor, mem, arg4);
    if (map_getCurrent() == 0x181) {
        _sumissilehome_setTargetProp(actor, mem, 0x1C7);
    } else {
        if (1) {
        }
        if (map_hasSectionFlag(0x20)) {
            _sumissilehome_setPlayerHomingEnabled(actor, mem, 1);
        }
    }
    _sumissilehome_setTurnSpeed(actor, mem, 4000.0f);
    _sumissilehome_findTarget(actor, mem, 4000.0f, 1200.0f);
    chtorpedo_setState(actor, 2);
    return actor->marker;
}

s32 chtorpedo_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    Struct_chtorpedo_eventHandler *local = (Struct_chtorpedo_eventHandler *)actor_getAdditionalMem(this, 0);

    switch (arg1) {
    case 0x2C:
        local->unk2C = NULL;
        actor_mark_delete(this);
        return 1;
    case 0x5:
        chtorpedo_setState(this, 3);
        return 1;
    case 0x95:
        actor_setFlags(this, 0x10);
        return 1;
    case 0x78:
        if (local->unk2C != NULL) {
            local->unk2C(*(s32 *)this, 0x78, local->unk30);
            local->unk2C = NULL;
        }
        actor_mark_delete(this);
        return 1;
    case 0x98:
        local->unk28 = 1;
        break;
    default:
        return 0;
    }
    return 1;
}

ActorData* chtorpedo_getActorData()
{
    return &D_8080095C_chtorpedo;
}
