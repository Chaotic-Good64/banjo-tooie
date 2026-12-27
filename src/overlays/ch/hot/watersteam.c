#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chhotwatersteam_upd;

s32 coords_isSphereVisible(f32 *, f32);
void ml_vec3f_copy(f32 *, f32 *);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
s32 timer_reachedZero(f32 *);
f32 rand_fBounded(f32, f32);

void chhotwatersteam_checkSteamPoint(Actor *this);
s32 chhotwatersteam_isSteamAllowed(Actor *self);

void chhotwatersteam_update(Actor *this);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chhotwatersteam_init(s32 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chhotwatersteam_eventHandler(s32 arg0, s32 arg1, s32 arg2);

ActorData D_80800240_chhotwatersteam = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x46F,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chhotwatersteam_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x5,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chhotwatersteam_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chhotwatersteam_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800288_chhotwatersteam[12] = {
    0x001D09DD, 0x00161200, 0x002D0014, 0x0028001B, 0x00FA015E, 0x60020022, 0x00990100, 0x03000380,
    0x00150000, 0x0099002B, 0x01000180, 0x00000000,
};

ActorData* chhotwatersteam_getActorData()
{
    return &D_80800240_chhotwatersteam;
}

void chhotwatersteam_init(s32 *arg0) {
    if (chhotwatersteam_isSteamAllowed((Actor *) arg0) == 0) {
        actorMarker_mark_delete(*arg0);
    }
}

void chhotwatersteam_update(Actor *this) {
    if (!chhotwatersteam_isSteamAllowed(this)) {
        actorMarker_mark_delete(this->marker);
        return;
    }
    switch (((Struct_chhotwatersteam_upd *)this)->unk72_10) {
        case 1:
            chhotwatersteam_checkSteamPoint(this);
            break;
        case 2:
            if (timer_reachedZero((f32 *)((u8 *)this + 0x58))) {
                func_80101FDC(this, 1);
            }
            break;
    }
}

s32 chhotwatersteam_eventHandler(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}

void chhotwatersteam_checkSteamPoint(Actor *this) {
    f32 position[3];

    gcbound_getRandomPoint(this->unk70_25 - 1, position);
    position[1] = this->position[1];
    if (chhotwatersteam_spawnSteamColumn(this, position)) {
        func_80101FDC(this, 2);
        this->unk58 = rand_fBounded(0.3f, 0.4f);
    }
}

int chhotwatersteam_spawnSteamColumn(Actor *this, f32 *position) {
    f32 end[3];
    f32 start[3];

    if (coords_isSphereVisible(position, 500.0f)) {
        ml_vec3f_copy(end, position);
        end[1] -= 400.0f;
        ml_vec3f_copy(start, position);
        start[1] -= 20.0f;
        particleEmitter_spawnFromCommands(start, end, 1.0f, 1, D_80800288_chhotwatersteam);
        return 1;
    }
    return 0;
}

s32 chhotwatersteam_isSteamAllowed(Actor *self) {
    if (self->unk74_7 == 0x33) {
        return !flag_getValue(FLAG_31B_PROGRESS_HFP_WATER_COOLED);
    }
    return 1;
}
