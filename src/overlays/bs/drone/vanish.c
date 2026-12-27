#include "bs/drone/vanish.h"
typedef struct player_state_s PlayerState;

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
} Struct_bsdronevanish_188;

typedef struct {
    u8 pad0[0x188];
    Struct_bsdronevanish_188 *unk188;
} Struct_bsdronevanish_2A4;

void player_getCoords_Dupe(PlayerState *, f32 *);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
extern s32 D_80800560_bsdronevanish;
extern s32 D_8080056C_bsdronevanish;
f32 _batimer_get(void *, s32);
s32 _batimer_decrement(void *, s32);


void bsdronevanish_setPhase(void *arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 1:
        _batimer_set(arg0, 0, 0x3E99999A);
        break;
    case 2:
        comusic_playTrackNoRestart(0x1C, -1);
        comusic_stopTrackWhenSilent(0x1C);
        _batimer_set(arg0, 0, 0x3ECCCCCD);
        break;
    case 3:
        player_setModelDrawEnabled(arg0, 0);
        comusic_fadeTrack(0x1C, 0, 0x7D0);
        _batimer_set(arg0, 0, 0x40000000);
        break;
    }
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x188))) + 0x18)) = (s8) arg1;
}

void bsdronevanish_updateEmitterPositions(PlayerState *self) {
    Struct_bsdronevanish_2A4 *state = (Struct_bsdronevanish_2A4 *)self;
    f32 position[3];
    player_getCoords_Dupe(self, position + 1);
    func_800BABB8(state->unk188->unk4, position + 1, NULL, 1.0f, &D_80800560_bsdronevanish);
    func_800BABB8(state->unk188->unk0, position + 1, NULL, 1.0f, &D_80800560_bsdronevanish);
    position[2] += 130.0f;
    func_800BABB8(state->unk188->unk4, position + 1, NULL, 1.0f, &D_8080056C_bsdronevanish);
    func_800BABB8(state->unk188->unk0, position + 1, NULL, 1.0f, &D_8080056C_bsdronevanish);
}

s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
extern s32 D_80800578_bsdronevanish;

void bsdronevanish_setEmitterAsset(s32 arg0, s32 arg1) {
    func_800BABB8(arg0, 0, 0, 1.0f, &D_80800578_bsdronevanish);
    particleEmitter_setAsset(arg0, arg1);
}

typedef struct { u8 pad0[0x188]; s32 *state; } Struct_bsdronevanish_state;
void bsdronevanish_freeEmitters(Struct_bsdronevanish_state *arg0) {
    partEmitMgr_freeEmitter(arg0->state[1]);
    partEmitMgr_freeEmitter(arg0->state[0]);
}


void bsdronevanish_initEmitters(void *arg0) {
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x188))) + 0x10)) = 0.0f;
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x188))) + 8)) = 0.0f;
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x188))) + 0xC)) = 1.0f;
    (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x188))) + 0)) = func_800B53A4(0x3C);
    bsdronevanish_setEmitterAsset((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x188))) + 0)), 0x9E5);
    (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x188))) + 4)) = func_800B53A4(0x3C);
    bsdronevanish_setEmitterAsset((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x188))) + 4)), 0x9E2);
}

f32 time_getDelta(void);

void bsdronevanish_updateParticles(Struct_bsdronevanish_2A4 *self) {
    self->unk188->unk10 -= time_getDelta();
    while (self->unk188->unk10 < 0.0f) {
        bsdronevanish_updateEmitterPositions(self);
        self->unk188->unk8 += 0.02f * self->unk188->unkC;
        self->unk188->unk10 += 0.02f;
    }
}


void bsdronevanish_enter(void *arg0) {
    s32 sp2C;
    s32 sp28;

    _bastatemem_alloc(arg0, 0x1C);
    _badata_getDroneAnim(arg0, &sp28, &sp2C);
    baanim_playForDuration_loopSmooth(arg0, sp28, sp2C);
    player_setUpdateTypes(arg0, 1, 1, 3, 7);
    player_setCollisionMode(arg0, 6);
    bsdronevanish_initEmitters(arg0);
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x188))) + 0x18)) = 0;
    bsdronevanish_setPhase(arg0, 1);
}

f32 ml_map_f(f32, f32, f32, f32, f32);

void bsdronevanish_update(void *arg0) {
    s32 next_state = 0;
    s32 done;

    switch (*(u8 *)((u8 *)(*(void **)((u8 *)arg0 + 0x188)) + 0x18)) {
        case 1:
            bsdronevanish_updateParticles(arg0);
            if (_batimer_decrement(arg0, 0)) {
                bsdronevanish_setPhase(arg0, 2);
            }
            break;
        case 2:
            bsdronevanish_updateParticles(arg0);
            done = _batimer_decrement(arg0, 0);
            player_setModelAlpha(arg0, (s32)ml_map_f(_batimer_get(arg0, 0), 0.0f, 0.4f, 0.0f, 255.0f));
            if (done) {
                bsdronevanish_setPhase(arg0, 3);
            }
            break;
        case 3:
            if (_batimer_decrement(arg0, 0)) {
                next_state = _badata_entrypoint_34(arg0);
            }
            break;
    }
    bs_setState(arg0, next_state);
}


void bsdronevanish_exit(s32 arg0) {
    bsdronevanish_freeEmitters((u8 *)arg0);
    player_setCollisionMode(arg0, 1);
    player_updateTransformationModel(arg0);
    _bastatemem_free(arg0);
}
