#include "common.h"

typedef struct {
    f32 position[3];
    f32 unkC;
    u8 unk10;
    u8 pad11[3];
} Struct_chdrips_mem;

typedef struct {
    f32 position[3];
    s16 radius;
} Struct_chdrips_node;

f32 rand_fBounded(f32, f32);
s32 gcbound_getRoutePointCount(s32);
Struct_chdrips_node *func_800CC63C(s32, s32);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
s32 _subaddie3d_findVerticalCollision(f32 *, f32, f32, f32 *);
s32 _subaddie3d_findVerticalSurface(f32 *, f32, f32, f32 *);
void actor_resizeAdditionalMem(Actor *, s32, s32);
void *actor_getAdditionalMem(Actor *, u32);
void actorMarker_mark_delete(ActorMarker *);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
void _fxripple_spawnAndEmit(s32, f32 *);
s32 func_800B53A4(s32);
void particleEmitter_setMinHeight(s32, s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32 *);
void particleEmitter_setSpawnBoxRange(s32, s32, s32, s32, s32, s32, s32);
void _chdrips_spawnRipple(s32, f32 *);
void _chdrips_spawnSplash(s32, f32 *);
int rand_percentChance(f32);
s32 rand_iBounded(s32, s32);
void particleEmitter_setPositionCallback(s32, s32);
void particleEmitter_emitN(s32, s32);

void chdrips_update(Actor *actor);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chdrips_free(Actor *actor);
void chdrips_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_80800610_chdrips = {
    /*0x0*/ 0x2E8,
    /*0x2*/ 0x371,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chdrips_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x5,
    /*0x28*/ chdrips_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdrips_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x202,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800658_chdrips[16] = {
    0x001D09DA, 0x0020FFFF, 0xFEB4001B, 0xFAECFAEC, 0x00070001, 0x00150000, 0x00CC0022, 0x0005000A,
    0x00050005, 0x002B0200, 0x02000016, 0x1000002C, 0xFFA600C8, 0xFFA6005A, 0x015E005A, 0x051A0000,
};

s32 D_80800698_chdrips[9] = {
    0x001D09F3, 0x0020FFFF, 0xFEB4001B, 0xFD44FD44, 0x00070001, 0x00220005, 0x000A0014, 0x00190000,
    0x00000000,
};

ActorData* chdrips_getActorData()
{
    return &D_80800610_chdrips;
}

void chdrips_spawnRipple(s32 arg0, f32 *arg1) {
    sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.0f, 1.4f) * 1023.0f) & 0x7FF) << 21) + 0xBBD53, arg1, 0x5DC012C);
    _fxripple_spawnAndEmit(0, arg1);
}

void chdrips_spawnSplash(s32 arg0, f32 *arg1) {
    s32 emitter;

    emitter = func_800B53A4(5);
    particleEmitter_setSpawnBoxRange(emitter, -50, 0, -50, 50, 0, 50);
    particleEmitter_setMinHeight(emitter, (s16)arg1[1]);
    func_800BABB8(emitter, arg1, NULL, 1.0f, D_80800658_chdrips);
    sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.0f, 1.4f) * 1023.0f) & 0x7FF) << 21) + 0xBBD52, arg1, 0x5DC012C);
}

void chdrips_update(Actor *actor) {
    Struct_chdrips_mem *mem;
    s32 emitter;

    if (rand_percentChance(actor->rotation[1] * 0.333f * 0.0027777778f)) {
        mem = actor_getAdditionalMem(actor, 0);
        emitter = func_800B53A4(1);
        mem += actor->unk6C_0;
        if (mem->unk10) {
            particleEmitter_setPositionCallback(emitter, (s32)_chdrips_spawnRipple);
        } else {
            particleEmitter_setPositionCallback(emitter, (s32)_chdrips_spawnSplash);
        }
        particleEmitter_setMinHeight(emitter, (s16)mem->unkC);
        func_800BABB8(emitter, mem->position, NULL, 1.0f, D_80800698_chdrips);
        particleEmitter_emitN(emitter, 1);
        actor->unk6C_0 = rand_iBounded(0, actor->unk74_7);
    }
}

void chdrips_init(Actor *actor) {
    Struct_chdrips_mem *mem;
    Struct_chdrips_node *node;
    s32 last;
    f32 ceiling;
    s32 i;

    if (actor->unk70_25 == 0) {
        actorMarker_mark_delete(actor->marker);
        return;
    }
    if ((s32)actor->unk74_7 < 51) {
        actor->unk74_7 = 60;
    }
    actor->unk74_7 = actor->unk74_7 - 50;
    actor_resizeAdditionalMem(actor, 0, actor->unk74_7 * sizeof(Struct_chdrips_mem));
    mem = actor_getAdditionalMem(actor, 0);
    last = gcbound_getRoutePointCount(actor->unk70_25 - 1);
    for (i = 0; i < (s32)actor->unk74_7; i++) {
        node = func_800CC63C(actor->unk70_25 - 1, rand_iBounded(0, last));
        ml_vec3f_getVecFromYaw(mem->position, rand_fBounded(0.0f, 359.0f), rand_fBounded(0.0f, node->radius));
        ml_vec3f_add(mem->position, node->position);
        if (!_subaddie3d_findVerticalCollision(mem->position, 0.0f, -5000.0f, &mem->unkC)) {
            mem->unkC = node->position[1];
        }
        if (!_subaddie3d_findVerticalSurface(mem->position, 0.0f, -5000.0f, &ceiling)) {
            ceiling = mem->unkC - 50.0f;
        }
        if (mem->unkC < ceiling) {
            mem->unkC = ceiling;
            mem->unk10 = TRUE;
        } else {
            mem->unk10 = FALSE;
        }
        mem++;
    }
}

void chdrips_free(Actor *actor) {
    actor_resizeAdditionalMem(actor, 0, 0);
}
