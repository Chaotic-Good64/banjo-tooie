#include "common.h"

typedef struct Struct_fxstep {
    s32 unk0;
    f32 unk4[3];
    f32 unk10;
    u8 pad14[0x10];
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27;
} Struct_fxstep;

typedef struct {
    u8 pad0[0x14];
    void (*unk14)(void *, s32, s32);
    s32 unk18;
} Struct_fxstep_344;

typedef struct {
    u8 pad0[0x1C];
    void (*unk1C)(void *, s32, s32);
    s32 unk20;
} Struct_fxstep_3B4;

typedef struct {
    u8 pad0[0x24];
    u8 unk24;
    u8 unk25;
} Struct_fxstep0;

typedef struct {
    s16 id;
    s16 unk2;
    s16 unk4;
    f32 unk8;
    f32 unkC;
    f32 variance;
    s16 unk14;
} Struct_fxstep_pair;

typedef struct {
    s16 id;
    s16 sfx_id;
    f32 volume;
    f32 variance;
    s16 unkC;
} Struct_fxstep_single;

s32 floor_getSurfaceType(s32);
void sfxsource_setPosition(u8, f32 *);
void sfxsource_setSfxId(u8, s32);
void sfxsource_setPitch(u8, f32);
void sfxsource_setVolume(u8, s32);
void sfxsource_play(u8);
f32 rand_fBounded(f32, f32);
void sfxsource_freeSfxsourceByIndex(u8);
u8 sfxsource_new(void);
void sfxSource_setunk43_7ByIndex(u8 id, s32);
void sfxsource_setDistanceMode(u8 id, s32);
void ml_vec3f_clear(f32 *);
void sfxsource_set_fade_distances(u8, f32, f32);

s32 fxstep_getSurfaceType(Struct_fxstep *this);
void fxstep_playSound(Struct_fxstep *this, s32 sfx_id, f32 volume, f32 variance, s32 parameter);
void fxstep_playSurfaceSound(Struct_fxstep *this, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 variance, s32 parameter);
s32 fxstep_findPairSound(Struct_fxstep *this, f32 arg1, f32 arg2, s32 arg3);
s32 fxstep_findSingleSound(Struct_fxstep *this, f32 arg1, f32 arg2, s32 arg3);
void fxstep_updatePair(u8 *arg0, f32 arg1, f32 arg2, s32 arg3);
void fxstep_updateSingle(u8 *arg0, f32 arg1, f32 arg2, s32 arg3);
void fxstep_setLandingCallback(Struct_fxstep *arg0, s32 arg1, s32 arg2);
void fxstep_setSurface(Struct_fxstep *this, s32 arg1, f32 arg2);
void fxstep_setPairCallback(Struct_fxstep *arg0, s32 arg1, s32 arg2);
s32 fxstep_findSound(s32 arg0, s32 arg1, s32 *sfx_id, s32 *arg3, f32 *volume);

Struct_fxstep_pair D_80800830_fxstep[26] = {
    { 1, 0x404, 0x404, 1.0f, 1.2f, 0.05f, 0x2328 },
    { 2, 0x403, 0x403, 1.0f, 1.2f, 0.05f, 0xBB8 },
    { 3, 0x405, 0x405, 1.0f, 1.2f, 0.05f, 0x2AF8 },
    { 4, 0x40A, 0x40A, 1.0f, 1.2f, 0.05f, 0x32C8 },
    { 5, 0x419, 0x419, 1.0f, 1.2f, 0.05f, 0x2328 },
    { 6, 0x402, 0x402, 1.0f, 1.2f, 0.05f, 0x1B58 },
    { 7, 0x41B, 0x41B, 1.0f, 1.0f, 0.05f, 0x2710 },
    { 8, 0x401, 0x401, 0.7f, 0.8f, 0.05f, 0x4268 },
    { 11, 0x40A, 0x40A, 0.5f, 0.55f, 0.01f, 0x3E80 },
    { 9, 0x459, 0x459, 1.0f, 1.1f, 0.05f, 0x5208 },
    { 10, 0x45A, 0x45A, 1.0f, 1.1f, 0.05f, 0x5208 },
    { 12, 0x482, 0x482, 0.85f, 0.89f, 0.05f, 0x5208 },
    { 13, 1008, 1008, 0.96f, 1.04f, 0.02f, 0x2710 },
    { 14, 0x40A, 0x40A, 1.2f, 1.35f, 0.05f, 0x32C8 },
    { 15, 0x46F, 0x46F, 0.95f, 1.1f, 0.05f, 0x3E80 },
    { 16, 0x41B, 0x41B, 1.0f, 1.0f, 0.05f, 0x2328 },
    { 17, 0x4AE, 0x4AE, 1.0f, 1.0f, 0.05f, 0x2328 },
    { 18, 0x4BC, 0x4BC, 1.0f, 1.0f, 0.05f, 0x2328 },
    { 19, 0x56E, 0x56E, 1.0f, 1.1f, 0.05f, 0x2AF8 },
    { 21, 0x40A, 0x40A, 1.0f, 1.2f, 0.05f, 0x32C8 },
    { 22, 0x56E, 0x56E, 1.0f, 1.1f, 0.05f, 0x32C8 },
    { 23, 0x5C2, 0x5C2, 1.4f, 1.5f, 0.05f, 0x61A8 },
    { 26, 0x4D5, 0x4D5, 1.0f, 1.5f, 0.05f, 0x61A8 },
    { 20, 0x60F, 0x60F, 1.0f, 1.2f, 0.05f, 0x2AF8 },
    { 24, 0x402, 0x402, 1.0f, 1.2f, 0.05f, 0x1B58 },
    { 0, 0, 0, 0.0f, 0.0f, 0.0f, 0 },
};

Struct_fxstep_single D_80800AA0_fxstep[23] = {
    { 1, 0x44A, 1.0f, 0.05f, 0x2EE0 },
    { 2, 0x44E, 1.0f, 0.05f, 0xBB8 },
    { 3, 0x405, 1.0f, 0.05f, 0x36B0 },
    { 4, 0x40A, 1.0f, 0.05f, 0x32C8 },
    { 5, 0x450, 1.0f, 0.05f, 0x2AF8 },
    { 6, 0x44C, 1.0f, 0.05f, 0x2710 },
    { 7, 0x41B, 1.0f, 0.05f, 0x4268 },
    { 8, 0x401, 0.7f, 0.05f, 0x4268 },
    { 11, 0x40A, 0.5f, 0.03f, 0x4268 },
    { 9, 0x459, 1.0f, 0.05f, 0x55F0 },
    { 10, 0x45A, 1.0f, 0.05f, 0x55F0 },
    { 12, 0x482, 0.9f, 0.05f, 0x55F0 },
    { 16, 0x41B, 1.0f, 0.05f, 0x55F0 },
    { 17, 0x4AE, 1.0f, 0.05f, 0x55F0 },
    { 18, 0x4BC, 1.0f, 0.05f, 0x55F0 },
    { 19, 0x56E, 1.0f, 0.05f, 0x7FFF },
    { 21, 0x40A, 1.0f, 0.05f, 0x32C8 },
    { 22, 0x56E, 0.85f, 0.05f, 0x6D60 },
    { 23, 0x5C2, 1.4f, 0.05f, 0x7D00 },
    { 26, 0x4D5, 1.0f, 0.05f, 0x7D00 },
    { 20, 0x60F, 1.0f, 0.05f, 0x36B0 },
    { 24, 0x44C, 1.0f, 0.05f, 0x2710 },
    { 0, 0, 0.0f, 0.0f, 0 },
};

s32 fxstep_getSurfaceType(Struct_fxstep *this) {
    f32 delta = this->unk10 - this->unk4[1];
    if (delta > 0.0f && delta < 60.0f) {
        return 4;
    }
    if (this->unk0 == 0) {
        return 0;
    }
    return floor_getSurfaceType(this->unk0);
}

void fxstep_playSound(Struct_fxstep *this, s32 sfx_id, f32 volume, f32 variance, s32 parameter) {
    f32 range = variance * 0.5f;
    f32 randomized = rand_fBounded(volume - range, volume + range);
    u8 id;
    if (this->unk26 != 0) {
        id = this->unk24;
    } else {
        id = this->unk25;
    }
    sfxsource_setPosition(id, this->unk4);
    sfxsource_setSfxId(id, sfx_id);
    sfxsource_setPitch(id, randomized);
    sfxsource_setVolume(id, parameter);
    sfxsource_play(id);
    this->unk26 ^= 1;
}

void fxstep_playSurfaceSound(Struct_fxstep *this, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 variance, s32 parameter) {
    f32 volume;
    f32 range;
    s32 sfx_id;
    u8 id;

    if (this->unk26 != 0) {
        volume = arg3;
    } else {
        volume = arg4;
    }
    range = variance * 0.5f;
    volume = rand_fBounded(volume - range, volume + range);
    if (this->unk26 != 0) {
        sfx_id = arg1;
    } else {
        sfx_id = arg2;
    }
    if (this->unk26 != 0) {
        id = this->unk24;
    } else {
        id = this->unk25;
    }
    sfxsource_setPosition(id, this->unk4);
    sfxsource_setSfxId(id, sfx_id);
    sfxsource_setPitch(id, volume);
    sfxsource_setVolume(id, parameter);
    sfxsource_play(id);
    this->unk26 ^= 1;
}

s32 fxstep_findPairSound(Struct_fxstep *this, f32 arg1, f32 arg2, s32 arg3) {
    s32 i;

    for (i = 0; D_80800830_fxstep[i].id != 0; i++) {
        if (D_80800830_fxstep[i].id == arg3) {
            fxstep_playSurfaceSound(this, D_80800830_fxstep[i].unk2, D_80800830_fxstep[i].unk4, D_80800830_fxstep[i].unk8 + arg1, D_80800830_fxstep[i].unkC + arg1, D_80800830_fxstep[i].variance, D_80800830_fxstep[i].unk14 * arg2);
            return 1;
        }
    }
    return 0;
}

s32 fxstep_findSingleSound(Struct_fxstep *this, f32 arg1, f32 arg2, s32 arg3) {
    s32 i;

    for (i = 0; D_80800AA0_fxstep[i].id != 0; i++) {
        if (D_80800AA0_fxstep[i].id == arg3) {
            fxstep_playSound(this, D_80800AA0_fxstep[i].sfx_id, D_80800AA0_fxstep[i].volume + arg1, D_80800AA0_fxstep[i].variance, D_80800AA0_fxstep[i].unkC * arg2);
            return 1;
        }
    }
    return 0;
}

void fxstep_updatePair(u8 *arg0, f32 arg1, f32 arg2, s32 arg3) {
    s32 v = fxstep_getSurfaceType(arg0);

    if (arg3) {
        fxstep_findPairSound(arg0, arg1, arg2, v);
    }
    if (((Struct_fxstep_344 *)arg0)->unk14 != NULL) {
        ((Struct_fxstep_344 *)arg0)->unk14(arg0, v, ((Struct_fxstep_344 *)arg0)->unk18);
    }
}

void fxstep_updateSingle(u8 *arg0, f32 arg1, f32 arg2, s32 arg3) {
    s32 v = fxstep_getSurfaceType(arg0);

    if (arg3) {
        fxstep_findSingleSound(arg0, arg1, arg2, v);
    }
    if (((Struct_fxstep_3B4 *)arg0)->unk1C != NULL) {
        ((Struct_fxstep_3B4 *)arg0)->unk1C(arg0, v, ((Struct_fxstep_3B4 *)arg0)->unk20);
    }
}

void fxstep_freeState(Struct_fxstep0 *this) {
    sfxsource_freeSfxsourceByIndex(this->unk24);
    sfxsource_freeSfxsourceByIndex(this->unk25);
    heap_free(this);
}

Struct_fxstep *fxstep_init(void) {
    Struct_fxstep *this = (Struct_fxstep *) heap_alloc(sizeof(Struct_fxstep));
    this->unk26 = 0;
    this->unk27 = 1;

    this->unk24 = sfxsource_new();
    sfxSource_setunk43_7ByIndex(this->unk24, 3);
    sfxsource_setDistanceMode(this->unk24, 0);

    this->unk25 = sfxsource_new();
    sfxSource_setunk43_7ByIndex(this->unk25, 3);
    sfxsource_setDistanceMode(this->unk25, 0);

    ml_vec3f_clear(this->unk4);
    fxstep_setLandingCallback(this, 0, 0);
    fxstep_setSurface(this, 0, 0.0f);
    fxstep_setPairCallback(this, 0, 0);

    return this;
}

void fxstep_setPairIndex(u8 *arg0, s32 arg1) {
    *(u8 *)(arg0 + 0x26) = arg1;
}

void fxstep_setEnabled(u8 *arg0, s32 arg1) {
    *(u8 *)(arg0 + 0x27) = arg1;
}

void fxstep_setLandingCallback(Struct_fxstep *arg0, s32 arg1, s32 arg2) {
    (*(s32 *)((s8 *)(arg0) + 0x1C)) = arg1;
    (*(s32 *)((s8 *)(arg0) + 0x20)) = arg2;
}

void fxstep_setSurface(Struct_fxstep *this, s32 arg1, f32 arg2) {
    *(s32 *)this = arg1;
    *(f32 *)((u8 *)this + 0x10) = arg2;
}

void fxstep_setPosition(s32 arg0) {
    ml_vec3f_copy(arg0 + 4);
}

void fxstep_setPairCallback(Struct_fxstep *arg0, s32 arg1, s32 arg2) {
    (*(s32 *)((s8 *)(arg0) + 0x14)) = arg1;
    (*(s32 *)((s8 *)(arg0) + 0x18)) = arg2;
}

void fxstep_updateConfiguredSingle(u8 *arg0, f32 arg1, f32 arg2) {
    fxstep_updateSingle(arg0, arg1, arg2, arg0[0x27]);
}

void fxstep_updateSilentSingle(u8 *arg0) {
    fxstep_updateSingle(arg0, 0.0f, 1.0f, 0);
}

void fxstep_playLandingSound(u8 *arg0, s32 arg1) {
    fxstep_findSingleSound(arg0, 0.0f, 1.0f, arg1);
}

void fxstep_updateConfiguredPair(u8 *arg0, f32 arg1, f32 arg2) {
    fxstep_updatePair(arg0, arg1, arg2, arg0[0x27]);
}

void fxstep_updateSilentPair(u8 *arg0) {
    fxstep_updatePair(arg0, 0.0f, 1.0f, 0);
}

void fxstep_playConfiguredSurfaceSound(u8 *arg0, s32 arg1) {
    if (arg0[0x27] != 0) {
        fxstep_findPairSound(arg0, 0.0f, 1.0f, arg1);
    }
}

void fxstep_playSoundAtPosition(Struct_fxstep *this, s32 arg1, f32 *pos, s32 arg3, s32 arg4) {
    s32 sfx_id;
    s32 sp38;
    f32 volume;
    u8 id;

    if (fxstep_findSound(this, arg1, &sfx_id, &sp38, &volume)) {
        id = sfxsource_new();
        sfxSource_setunk43_7ByIndex(id, 1);
        sfxsource_setPosition(id, pos);
        sfxsource_setSfxId(id, sfx_id);
        sfxsource_setPitch(id, rand_fBounded(-0.05f, 0.05f) + volume);
        sfxsource_setVolume(id, sp38);
        sfxsource_set_fade_distances(id, arg3, arg4);
        sfxsource_play(id);
    }
}

s32 fxstep_findSound(s32 arg0, s32 arg1, s32 *sfx_id, s32 *arg3, f32 *volume) {
    s32 i;

    for (i = 0; D_80800830_fxstep[i].id != 0; i++) {
        if (D_80800830_fxstep[i].id == arg0) {
            if (arg1 != 0) {
                *volume = D_80800830_fxstep[i].unk8;
                *sfx_id = D_80800830_fxstep[i].unk2;
            } else {
                *volume = D_80800830_fxstep[i].unkC;
                *sfx_id = D_80800830_fxstep[i].unk4;
            }
            *volume += rand_fBounded(-0.05f, 0.05f);
            *arg3 = D_80800830_fxstep[i].unk14;
            return 1;
        }
    }
    return 0;
}
