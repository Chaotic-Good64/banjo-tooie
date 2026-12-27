#include "common.h"

#include "ba/van.h"

#include "core2/1E6A730.h"
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1EB2840.h"
#include "core2/1E9A960.h"
#include "core2/1EBA250.h"
#include "core2/1ECA640.h"

extern s32 D_808002F0_bavan; // 02 06 00 13 05 06 00 0A  01 00 00 00 00 00 00 00  

s32 bavan_getStructSize(void) {
    return sizeof(BaVan);
}

void bavan_update(PlayerState *self) {
    f32 sp1C[3];
    basfx_play(self, 0x505, 1.0f);
    player_getCoords(self, sp1C);
    event_sendToNearbyCubes(sp1C, 0x19, self->unk184);
}

void bavan_freeSound(PlayerState *self) {
    sfxsource_freeSfxsourceByIndex(self->van->unk10);
    self->van->unk10 = 0;
}

void bavan_initSound(PlayerState *self) {
    self->van->unk0 = 0.0f;
    self->van->unk4 = 0.0f;
    self->van->unk8 = 0.0f;
    self->van->unkC = 0.0f;
    self->van->unk10 = basfx_playSoundListAtPlayer(self, 0, &D_808002F0_bavan);
    self->van->unk14 = 1.0f;
    sfxsource_setPositional(self->van->unk10, 0);
    sfxsource_setPan(self->van->unk10, 0x40);
    sfxsource_play(self->van->unk10);
}

void bavan_setTurnSpeed(PlayerState *self, f32 arg1) {
    self->van->unk14 = arg1;
}

void bavan_setTurnAngle(PlayerState *self, f32 arg1) {
    self->van->unk4 = ml_clamp_abs_f(arg1, 50.0f);
}

void bavan_setModelSpinSpeed(PlayerState *self, f32 arg1) {
    self->van->unkC = arg1;
}

void bavan_setModelSpinAngle(PlayerState *self, f32 arg1) {
    self->van->unk8 = arg1;
}

void bavan_updateMovementEffects(PlayerState *self) {
    Unkfunc_800E0960_1 *tmp_s1;
    f32 sp38[3];
    f32 dt;
    
    dt = time_getDelta();
    self->van->unk8 += self->van->unkC* dt;
    self->van->unk0 = ml_moveTowards_f(self->van->unk0, self->van->unk4, dt*200.0f);
    tmp_s1 = player_getBoneOverrides(self);
    boneList_setBlend(tmp_s1, 1.0f);
    boneList_addRotation(tmp_s1, 0x2A, 1.0f, self->van->unk8, self->van->unk0, 0.0f);
    boneList_addRotation(tmp_s1, 0x2B, 1.0f, self->van->unk8, self->van->unk0, 0.0f);
    boneList_addRotation(tmp_s1, 0x2C, 1.0f, self->van->unk8, 0.0f, 0.0f);
    boneList_addRotation(tmp_s1, 0x2D, 1.0f, self->van->unk8, 0.0f, 0.0f);
    player_getCoords(self, sp38);
    sfxsource_setPositional(self->van->unk10, 0);
    sfxsource_setPan(self->van->unk10, 0x40);
    sfxsource_setPitch(self->van->unk10, self->van->unk14);
    sfxsource_play(self->van->unk10);
}
