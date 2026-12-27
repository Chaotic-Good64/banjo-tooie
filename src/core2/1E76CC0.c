#define MERGE_OWN_func_8009DC98
#include "core2/1E76CC0.h"
void basfx_adjustForDragonKazooie(s32 *, f32 *);
s32 bs_getDragonKazooieState(void);
extern s16 D_80119210[];
s32 basfx_isSpecialSoundState(PlayerState *);
void sfxsource_setPosition(u8, s32);
void sfxsource_reset(u8);
void sfxsource_setDistanceFalloff(u8, s32);
void sfxsource_setPositional(u8, s32);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void sfxsource_playFilteredAtPosition(s32, f32, s32, f32 *, f32, f32);
void sfxsource_playAtPositionUnfiltered(s32, f32, u32, f32 *, f32, f32);
void sfxsource_setDistanceMode(u8, s32);
void func_800C33DC(u8, s32);
void sfxSource_setunk43_7ByIndex(u8, s32);
void sfxsource_setSfxId(u8, s32);
void sfxsource_setVolume(u8, s32);
void sfxsource_play(u8);
void sfxsource_setPitch(u8, f32);

void basfx_playOnSource(PlayerState *, u8, s32, f32, s32);
f32 rand_fBounded(f32, f32);

s32 func_8009D3D0() 
{
    return 0x20;
}

s32 basfx_isSpecialSoundState(PlayerState *arg0)
{
    return bs_hasCurrentStateFlags(arg0,0x2);
}


void basfx_playAndFreeSoundSource(s32 arg0, s32 arg1) {
    PlayerState *sp1C;
    PlayerState *temp_v0;

    temp_v0 = character_getPlayerState(arg1);
    sp1C = temp_v0;
    basfx_playWorldSound(temp_v0, 0x411, (*(f32 *)((s8 *)(temp_v0->sfx) + 0x14)), 0x55F0);
    sfxsource_freeSfxsourceByIndex(sp1C->sfx->unk1);
    sp1C->sfx->unk1 = 0;
}

s32 basfx_playSoundListAtPlayer(PlayerState *self, u8 arg1, s16 *arg2) {
    f32 pos[3];

    player_getCoords(self, pos);
    if (arg1 == 0) {
        arg1 = sfxsource_playSoundList(arg1, pos, D_80119210);
    }
    return sfxsource_playSoundList(arg1, pos, arg2);
}

void basfx_playSoundAtPlayer(PlayerState *self, void *arg1) {
    f32 pos[3];

    player_getCoords(self, pos);
    func_800C4AF0(pos, arg1);
}


void basfx_init(PlayerState *arg0) {
    (*(s32 *)((s8 *)(arg0->sfx) + 0x18)) = 0;
    arg0->sfx->unk1C = 1;
    (*(s32 *)((s8 *)(arg0->sfx) + 8)) = 0;
    (*(s32 *)((s8 *)(arg0->sfx) + 0xC)) = 0;
    (*(s32 *)((s8 *)(arg0->sfx) + 0x10)) = 0;
    arg0->sfx->unk0 = sfxsource_new();
    sfxSource_setunk43_7ByIndex(arg0->sfx->unk0, 3);
    sfxsource_setDistanceMode(arg0->sfx->unk0, 0);
    sfxsource_setDistanceFalloff(arg0->sfx->unk0, 0);
    (*(f32 *)((s8 *)(arg0->sfx) + 0x14)) = 1.0f;
    arg0->sfx->unk1 = 0;
    arg0->sfx->unk2 = sfxsource_new();
    sfxsource_setDistanceMode(arg0->sfx->unk2, 0);
    sfxsource_setDistanceFalloff(arg0->sfx->unk2, 0);
    arg0->sfx->unk3 = sfxsource_new();
    sfxsource_setDistanceMode(arg0->sfx->unk3, 0);
    sfxsource_setDistanceFalloff(arg0->sfx->unk3, 0);
    arg0->sfx->pad4[0] = 0;
}

void basfx_free(PlayerState *arg0)
{
  s32 id = arg0->sfx->unk1;
  if (id != 0)
  {
    sfxsource_freeSfxsourceByIndex(id & 0xFF);
  }
  sfxsource_freeSfxsourceByIndex(arg0->sfx->unk0);
  sfxsource_freeSfxsourceByIndex(arg0->sfx->unk3);
  id = arg0->sfx->unk2;
  sfxsource_freeSfxsourceByIndex(id);
  if (arg0->sfx->pad4[0] != 0)
  {
    sfxsource_freeSfxsourceByIndex(arg0->sfx->pad4[0]);
  }
}

typedef struct {
    u8 pad0[0x14];
    f32 unk14;
} Struct_8009D658;

void sfxsource_setPosition(u8, s32);
void sfxsource_setPitch(u8, f32);
f32 rand_f(void);
f32 ml_max_f(f32, f32);
f32 ml_min_f(f32, f32);

void basfx_updateSlideSound(PlayerState *arg0) {
    f32 sp2C[3];

    if (arg0->sfx->unk1 == 0) {
        arg0->sfx->unk1 = sfxsource_new();
        sfxsource_setSfxId(arg0->sfx->unk1, 0x410);
        sfxsource_setStopCallback(arg0->sfx->unk1, basfx_playAndFreeSoundSource, arg0->unk184);
        sfxsource_setVolume(arg0->sfx->unk1, 0x6D60);
        sfxSource_setunk43_7ByIndex(arg0->sfx->unk1, 2);
        sfxsource_setDistanceMode(arg0->sfx->unk1, 0);
        sfxsource_setDistanceFalloff(arg0->sfx->unk1, 0);
    }
    player_getCoords(arg0, sp2C);
    ((Struct_8009D658 *)arg0->sfx)->unk14 += rand_f() * 0.1f - 0.05f;
    ((Struct_8009D658 *)arg0->sfx)->unk14 = ml_max_f(((Struct_8009D658 *)arg0->sfx)->unk14, 0.9f);
    ((Struct_8009D658 *)arg0->sfx)->unk14 = ml_min_f(((Struct_8009D658 *)arg0->sfx)->unk14, 1.5f);
    sfxsource_setPosition(arg0->sfx->unk1, (s32)sp2C);
    sfxsource_setPitch(arg0->sfx->unk1, ((Struct_8009D658 *)arg0->sfx)->unk14);
    sfxsource_play(arg0->sfx->unk1);
}

extern s16 D_80119208[];
f32 rand_fBounded(f32, f32);

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Struct_8009D7A4;

void basfx_playNextSound(PlayerState *arg0, f32 arg1, f32 arg2) {
    basfx_playWithVolume(arg0, D_80119208[(*(Struct_8009D7A4 **)((u8 *)arg0 + 0x104))->unk18], rand_fBounded(arg1, arg2), 0x61A8);
    (*(Struct_8009D7A4 **)((u8 *)arg0 + 0x104))->unk18++;
    if ((*(Struct_8009D7A4 **)((u8 *)arg0 + 0x104))->unk18 >= 3) {
        (*(Struct_8009D7A4 **)((u8 *)arg0 + 0x104))->unk18 = 0;
    }
}

void basfx_playRandomSound(PlayerState *arg0, f32 arg1) {
    s32 sfx = (rand_f() < 0.5f) ? 0x585 : 0x586;

    basfx_play(arg0, sfx, arg1);
}

void func_8009D874(PlayerState *arg0) {
    basfx_play(arg0, 0x442E, 1.117f);
}

typedef struct {
    u8 unk0;
    u8 pad1[7];
    u32 unk8;
} Struct_8009D89C_sfx;

extern s16 D_80119200[];

void basfx_playNextHurtSound(PlayerState *arg0, f32 arg1) {
    f32 position[3];

    player_getCoords(arg0, position);
    sfxsource_setPosition(arg0->sfx->unk0, (s32)position);
    sfxsource_setSfxId(arg0->sfx->unk0, D_80119200[((Struct_8009D89C_sfx *)arg0->sfx)->unk8]);
    sfxsource_setPitch(arg0->sfx->unk0, arg1);
    sfxsource_play(arg0->sfx->unk0);
    ((Struct_8009D89C_sfx *)arg0->sfx)->unk8++;
    if (((Struct_8009D89C_sfx *)arg0->sfx)->unk8 >= 4) {
        ((Struct_8009D89C_sfx *)arg0->sfx)->unk8 = 0;
    }
}

void sfxsource_setPosition(u8, s32);

void basfx_playOnPlayerSource(void *arg0, s32 arg1, f32 arg2, s32 arg3) {
    u8 pad_stack[8];
    s32 sp24;

    basfx_adjustForDragonKazooie(&arg1, &arg2);
    player_getCoords(arg0, &sp24);
    sfxsource_setPosition(*(*(u8 **)((s8 *)(arg0) + 0x104)), &sp24);
    sfxsource_setSfxId(*(*(u8 **)((s8 *)(arg0) + 0x104)), arg1);
    sfxsource_setPitch(*(*(u8 **)((s8 *)(arg0) + 0x104)), arg2);
    sfxsource_setVolume(*(*(u8 **)((s8 *)(arg0) + 0x104)), arg3);
    sfxsource_play(*(*(u8 **)((s8 *)(arg0) + 0x104)));
}


void basfx_playStateSoundSequence(PlayerState *arg0) {
    f32 sp2C;
    s32 sp28;
    s32 sp24;
    BaSfx *temp_v0;

    if (_badata_getStateSoundEntry(arg0, (*(s32 *)((s8 *)(arg0->sfx) + 0xC)), &sp28, &sp2C, &sp24) == 0) {
        (*(s32 *)((s8 *)(arg0->sfx) + 0xC)) = 0;
    } else {
        temp_v0 = arg0->sfx;
        (*(s32 *)((s8 *)(temp_v0) + 0xC)) = (s32) ((*(s32 *)((s8 *)(temp_v0) + 0xC)) + 1);
    }
    basfx_playOnPlayerSource(arg0, sp28, sp2C, sp24);
}


void basfx_playReactionSound(PlayerState *arg0) {
    f32 sp2C;
    s32 sp28;
    s32 sp24;
    BaSfx *temp_v0;

    if (_badata_getReactionState(arg0, (*(s32 *)((s8 *)(arg0->sfx) + 0xC)), &sp28, &sp2C, &sp24) == 0) {
        (*(s32 *)((s8 *)(arg0->sfx) + 0xC)) = 0;
    } else {
        temp_v0 = arg0->sfx;
        (*(s32 *)((s8 *)(temp_v0) + 0xC)) = (s32) ((*(s32 *)((s8 *)(temp_v0) + 0xC)) + 1);
    }
    basfx_playOnPlayerSource(arg0, sp28, sp2C, sp24);
}

void basfx_adjustForDragonKazooie(s32 *arg0, f32 *arg1) {
    s32 temp_v0;
    s32 sp18;

    temp_v0 = *arg0;
    sp18 = *arg0 & ~0xFFF;
    *arg0 = temp_v0 & 0xFFF;
    if ((sp18 == 0x4000) && (bs_getDragonKazooieState() != 0)) {
        *arg1 -= 0.2f;
    }
}

void basfx_playWorldSound(PlayerState *self, s32 sfx, f32 volume, s32 arg3) {
    f32 pos[3];

    basfx_adjustForDragonKazooie(&sfx, &volume);
    player_getCoords(self, pos);
    if (basfx_isSpecialSoundState(self)) {
        sfxsource_playFilteredAtPosition(sfx, volume, arg3, pos, 250.0f, 5400.0f);
    } else {
        sfxsource_playAtPositionUnfiltered(sfx, volume, arg3, pos, 250.0f, 5400.0f);
    }
}

void basfx_playWorldSoundRandom(PlayerState *self, s32 sfx, f32 min, f32 max, s32 arg4) {
    basfx_playWorldSound(self, sfx, rand_fBounded(min, max), arg4);
}

void basfx_playWorldSoundDefaultVolume(PlayerState *self, s32 sfx, f32 volume) {
    f32 pos[3];

    basfx_adjustForDragonKazooie(&sfx, &volume);
    player_getCoords(self, pos);
    if (basfx_isSpecialSoundState(self)) {
        sfxsource_playFilteredAtPosition(sfx, volume, 0x55F0, pos, 250.0f, 5400.0f);
    } else {
        sfxsource_playAtPositionUnfiltered(sfx, volume, 0x55F0, pos, 250.0f, 5400.0f);
    }
}

void basfx_playWorldSoundRandomDefaultVolume(PlayerState *self, s32 sfx, f32 min, f32 max) {
    basfx_playWorldSoundRandom(self, sfx, min, max, 0x55F0);
}

void basfx_playOnSource(PlayerState *self, u8 source, s32 sfx, f32 volume, s32 arg4) {
    f32 pos[3];

    basfx_adjustForDragonKazooie(&sfx, &volume);
    player_getCoords(self, pos);
    sfxsource_reset(source);
    sfxsource_setDistanceFalloff(source, 0);
    if (basfx_isSpecialSoundState(self)) {
        sfxsource_setDistanceMode(source, 1);
    } else {
        sfxsource_setDistanceMode(source, 0);
    }
    if ((u8) self->sfx->unk1C) {
        sfxsource_setPosition(source, (s32) pos);
    } else {
        sfxsource_setPositional(source, 0);
    }
    func_800C33DC(source, 0);
    sfxSource_setunk43_7ByIndex(source, 3);
    sfxsource_setSfxId(source, sfx);
    sfxsource_setPitch(source, volume);
    sfxsource_setVolume(source, arg4);
    sfxsource_play(source);
}

u8 basfx_getPrimarySoundSource(PlayerState *self) {
    return self->sfx->unk2;
}

void basfx_updateSourcePosition(PlayerState *self) {
    f32 pos[3];

    player_getCoords(self, pos);
    sfxsource_setPosition(self->sfx->unk3, (s32)pos);
}

void basfx_isPrimarySoundPlaying(PlayerState *self) {
    sfxsource_isPlaying(self->sfx->unk2);
}

void basfx_play(PlayerState *self, s32 sfx, f32 arg2) {
    basfx_playOnSource(self, self->sfx->unk2, sfx, arg2, 0x55F0);
}

void basfx_playRandom(PlayerState *arg0, s32 arg1, f32 arg2, f32 arg3) {
    basfx_playOnSource(arg0, arg0->sfx->unk2, arg1, rand_fBounded(arg2, arg3), 0x55F0);
}

f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);

void basfx_playRandomPitchAndVolume(PlayerState *arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    s32 pad_top;
    f32 sp20;

    sp20 = rand_fBounded(arg2, arg3);
    basfx_playOnSource(arg0, arg0->sfx->unk2, arg1, sp20, rand_iBounded(arg4, arg5));
}

void basfx_playWithVolume(PlayerState *self, s32 sfx, f32 arg2, s32 arg3) {
    basfx_playOnSource(self, self->sfx->unk2, sfx, arg2, arg3);
}

void basfx_playSecond(PlayerState *self, s32 sfx, f32 arg2) {
    basfx_playOnSource(self, self->sfx->unk3, sfx, arg2, 0x55F0);
}

void basfx_playSecondWithVolume(PlayerState *arg0, s32 arg1, f32 arg2, s32 arg3)
{
    u8 new_var;
    new_var = arg0->sfx->unk3;
    basfx_playOnSource(arg0, new_var, arg1, arg2, arg3);
}

f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);

void basfx_playSecondRandomPitchAndVolume(PlayerState *arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    s32 pad_top;
    f32 sp20;

    sp20 = rand_fBounded(arg2, arg3);
    basfx_playOnSource(arg0, arg0->sfx->unk3, arg1, sp20, rand_iBounded(arg4, arg5));
}

void func_8009E02C(PlayerState *arg0) {
    basfx_playWithVolume(arg0, 0x417, 0.8f, 0x7FFF);
}

void basfx_playDeathSound(PlayerState *arg0) {
    basfx_playWithVolume(arg0, 0x417, 0.8f, 0x4650);
}

void basfx_playLandingSound(PlayerState *arg0) {
    basfx_playWithVolume(arg0, 0x417, 1.0f, 0x36B0);
}

void basfx_setPositional(PlayerState *self, s32 arg1) {
    self->sfx->unk1C = arg1;
}

void basfx_stopSoundSource(PlayerState *self) {
    sfxsource_stop(self->sfx->unk0);
}

void basfx_stopLoopingSound(PlayerState *self) {
    sfxsource_stop(self->sfx->unk2);
}

void basfx_stopFlightSound(PlayerState *self) {
    sfxsource_stop(self->sfx->unk3);
}
