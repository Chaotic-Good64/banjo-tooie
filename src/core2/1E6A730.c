#include "core2/1E6A730.h"

void player_spawnAirBubble(PlayerState *);
f32 rand_fBounded(f32, f32);

typedef struct { u8 pad0[4]; f32 unk4; f32 unk8; u8 unkC; u8 padD; u8 unkE; s8 unkF; f32 unk10; f32 unk14; } Struct_1E6A730_30;
#define A730_30(self) (*(Struct_1E6A730_30 **)((u8 *)(self) + 0x30))

s32 func_80090E40(void)
{
	return 0x18;
}

typedef struct {
    f32 unk0;
    u8 pad4[9];
    u8 unkD;
    u8 unkE;
    u8 unkF;
} Struct_80090E48;

extern s32 D_80117DB0[];

TransformationId activePlayer_getTransformation();
void func_80092DE4(PlayerState*, f32[3]);
void func_80092E5C(PlayerState*, f32[3]);
void basfx_playSecondWithVolume(PlayerState *, s32, f32, s32);
s32 player_spawnWaterBubbles(PlayerState *, f32[3], f32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);

void player_spawnAirBubble(PlayerState *arg0) {
    f32 sp34[3];
    Struct_80090E48 *temp_v1;

    if ((((Struct_80090E48 *)*(void **)((s8 *)arg0 + 0x30))->unkD == 0) || (activePlayer_getTransformation() != 1)) {
        func_80092E5C(arg0, sp34);
    } else {
        func_80092DE4(arg0, sp34);
    }
    func_800BABB8(player_spawnWaterBubbles(arg0, sp34, 0.0f), NULL, NULL, 1.0f, D_80117DB0);
    temp_v1 = *(void **)((s8 *)arg0 + 0x30);
    if ((temp_v1->unkF != 0) && (temp_v1->unk0 == 0.0f)) {
        temp_v1->unk0 = 0.12f;
        basfx_playSecondWithVolume(arg0, 0x3ED, rand_fBounded(0.5f, 0.7f), 0x1770);
    }
}

f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);

void player_resetBubblePattern(void *arg0) {
    f32 temp_f0;

    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 8)) = 0.0f;
    temp_f0 = rand_f();
    if (temp_f0 < 0.5f) {
        (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 4)) = rand_fBounded(0.6f, 0.7f);
        (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 0xC)) = 1;
        return;
    }
    if (temp_f0 < 0.7f) {
        (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 4)) = rand_fBounded(0.70f, 1.0f);
        (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 0xC)) = rand_iBounded(1, 4);
        return;
    }
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 4)) = rand_fBounded(2.3f, 2.6f);
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 0xC)) = rand_iBounded(6, 0xF);
}

void player_resetBubbleBurst(PlayerState *self) {
    A730_30(self)->unk8 = 0.0f;
    A730_30(self)->unk4 = 0.0f;
    A730_30(self)->unkC = 1;
}

void func_80091054(PlayerState* self)
{

}

void player_initWaterBubbles(PlayerState *arg0) {
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 0xC)) = 0;
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 4)) = 2.0f;
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 0xE)) = 0;
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 0x10)) = 0.0f;
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 0x14)) = 0.0f;
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x30))) + 0xF)) = 1;
    player_setWaterBubbleState(arg0, 1);
}

void player_setWaterBubbleState(PlayerState *arg0, s32 arg1) {
    if (A730_30(arg0)->unkE == 4) {
        A730_30(arg0)->unk4 = 0.0f;
        A730_30(arg0)->unkC = 0;
        A730_30(arg0)->unk14 = 0.0f;
        A730_30(arg0)->unk10 = A730_30(arg0)->unk14;
    }
    A730_30(arg0)->unkE = arg1;
}

void func_80091104(PlayerState *self, s32 arg1) {
    A730_30(self)->unkF = arg1;
}

s32 timer_reachedZero(f32*);
s32 player_getMovementMode(PlayerState*);
f32 time_getDelta(void);

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u8 unkC;
    u8 unkD;
    u8 unkE;
} Struct_1E6A730_91110;
#define A730_91110(self) (*(Struct_1E6A730_91110 **)((u8 *)(self) + 0x30))

void player_spawnAirBubble(PlayerState *);

void player_updateWaterBubbles(PlayerState *self) {
    f32 delta;

    timer_reachedZero(&A730_91110(self)->unk0);
    if (player_getMovementMode(self) == 2 && A730_91110(self)->unkE != 4) {
        delta = time_getDelta();
        if (A730_91110(self)->unkC) {
            A730_91110(self)->unk8 -= delta;
            if (A730_91110(self)->unk8 < 0.0f) {
                A730_91110(self)->unk8 = rand_fBounded(0.066f, 0.1f);
                A730_91110(self)->unkC--;
                player_spawnAirBubble(self);
            }
        }
        A730_91110(self)->unk4 -= delta;
        if (!(A730_91110(self)->unk4 > 0.0f)) {
            if (A730_91110(self)->unkE == 3) {
                player_resetBubbleBurst(self);
            } else {
                player_resetBubblePattern(self);
            }
            if (A730_91110(self)->unkE == 2) {
                A730_91110(self)->unkD = 1;
            } else if (rand_f() >= 0.5f) {
                A730_91110(self)->unkD = 0;
            } else {
                A730_91110(self)->unkD = 1;
            }
        }
    }
}

void particleEmitter_emitN(s32, s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void player_getRefPointPosition(PlayerState *, f32 *, s32);
void particleEmitter_setSpawnBoxRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_setStartSizeRange(s32, f32, f32);
void particleEmitter_setAlphaRange(s32, f32, f32);
void particleEmitter_setSizeRange(s32, f32, f32);
void particleEmitter_setVelocityRange(s32, s16, s16, s16, s16, s16, s16);

void player_spawnTrailBubbles(PlayerState *self, f32 arg1, s32 arg2, s32 arg3) {
    f32 scale;
    f32 position[3];
    s32 emitter;
    s32 count;
    s32 i;

    scale = ml_map_f(arg1, 5.0f, 20.0f, 4.0f, 0.7f);
    player_getRefPointPosition(self, position, arg3);
    A730_30(self)->unk10 += arg1 * time_getDelta();
    count = A730_30(self)->unk10;
    A730_30(self)->unk10 -= count;
    emitter = player_spawnWaterBubbles(self, position, 40.0f);
    particleEmitter_setVelocityRange(emitter, -60, -50, -60, 60, 100, 60);
    if (arg2) {
        particleEmitter_setSpawnBoxRange(emitter, -50, -70, -50, 50, 70, 50);
        particleEmitter_setStartSizeRange(emitter, 0.09f, 0.1f);
        particleEmitter_setAlphaRange(emitter, 0.2f, 0.22f);
    } else {
        particleEmitter_setStartSizeRange(emitter, 0.09f, 0.09f);
        particleEmitter_setAlphaRange(emitter, 0.12f, 0.12f);
    }
    particleEmitter_setSizeRange(emitter, scale, scale);
    for (i = 0; i < count; i++) {
        particleEmitter_emitN(emitter, 1);
    }
    if (arg1 > 3.0f) {
        arg1 = ml_map_f(arg1, 3.0f, 60.0f, 3.0f, 8.0f);
    }
    A730_30(self)->unk14 += arg1 * time_getDelta();
    count = A730_30(self)->unk14;
    A730_30(self)->unk14 -= count;
}

void player_spawnSwimBubbles(PlayerState *arg0, f32 arg1, s32 arg2) {
    player_spawnTrailBubbles(arg0, arg1, arg2, 4);
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_anim_s is not defined (only forward-declared) */
/* Warning: struct ba_attach_s is not defined (only forward-declared) */
/* Warning: struct ba_babykaz_s is not defined (only forward-declared) */
/* Warning: struct ba_backpack_s is not defined (only forward-declared) */
/* Warning: struct ba_bee_s is not defined (only forward-declared) */
/* Warning: struct ba_unknown_20_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_bounce_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_state_timer_list_s is not defined (only forward-declared) */
/* Warning: struct ba_key_s is not defined (only forward-declared) */
/* Warning: struct ba_cough_s is not defined (only forward-declared) */
/* Warning: struct ba_flag_s is not defined (only forward-declared) */
/* Warning: struct ba_input_s is not defined (only forward-declared) */
/* Warning: struct ba_unknown_C0_s is not defined (only forward-declared) */
/* Warning: struct ba_roll_s is not defined (only forward-declared) */
/* Warning: struct ba_yaw_s is not defined (only forward-declared) */
/* Warning: struct bs_state_s is not defined (only forward-declared) */
/* Warning: struct ba_stick_s is not defined (only forward-declared) */
/* Warning: struct ba_timer_s is not defined (only forward-declared) */
/* Warning: struct ba_translate_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */
