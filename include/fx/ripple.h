#ifndef __FX_RIPPLE_H__
#define __FX_RIPPLE_H__

#include "common.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1EC8070.h"
#include "core2/1ED4440.h"

void _fxripple_spawnAndEmit(s32,f32*);
void _fxripple_spawnAndEmitOnSurface(s32, f32*, s32);
void _fxripple_spawnRipple(s32, f32*);
void _fxripple_entrypoint_3(s32, f32*, s32);
void _fxripple_setHeight(f32);

#endif
