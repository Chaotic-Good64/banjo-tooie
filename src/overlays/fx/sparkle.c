#include "fx/sparkle.h"

void fxsparkle_spawnAtPosition(f32 *arg0, u32 arg1);

void fxsparkle_spawnAtShortPosition(s16 *arg0, s32 arg1) {
    f32 sp1C[3];

    ml_vec3s_to_vec3f(sp1C, arg0);
    fxsparkle_spawnAtPosition(sp1C, arg1);
}

s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
extern s32 *D_808003AC_fxsparkle[];

void fxsparkle_spawnAtPosition(f32 *arg0, u32 arg1) {
    s32 v = _fxspgold_emitAtPosition();
    s32 *p = D_808003AC_fxsparkle[arg1];

    if (p != NULL) {
        func_800BABB8(v, arg0, NULL, 1.0f, p);
    }
}

void fxsparkle_freeEmitter()
{
    _fxspgold_freeEmitter();
}


void fxsparkle_createEmitter(void) {
    _fxspgold_createEmitter();
}
