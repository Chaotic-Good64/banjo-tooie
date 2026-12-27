#ifndef __BA_SUDIE_H__
#define __BA_SUDIE_H__

#include "common.h"
#include "ba/playerstate.h"
#include "ba/physics.h"
#include "ba/shake.h"
#include "ba/sudie.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "core1/1E2B200.h"
#include "core2/1E66990.h"
#include "core2/1E67DA0.h"
#include "core2/1E6B700.h"
#include "core2/1E6E870.h"
#include "core2/1E6F080.h"
#include "core2/1E75920.h"
#include "core2/1E76880.h"
#include "core2/1E78BF0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7D460.h"
#include "core2/1E9E480.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"
#include "nc/ba/die.h"
#include "player.h"

void _basudie_updateControlMode(PlayerState* );
void _basudie_startGlobalDeath(PlayerState* );
void _basudie_startFall(PlayerState* , f32 , f32 , f32 );
void _basudie_startCustomFall(PlayerState* , f32 , f32 , f32 , f32 );
void _basudie_startDeath(PlayerState* , f32 , f32 , f32 , f32 , f32 );
void _basudie_updateDeath(PlayerState* );
void _basudie_endDeath(PlayerState* );
int _basudie_isUnderwaterDeath(PlayerState* );
void _basudie_clearDeathCamera(PlayerState* );
void _basudie_startExplosiveDeath(PlayerState* , f32 );
void _basudie_updateExplosiveDeath(PlayerState* );
void _basudie_respondToInterrupt(PlayerState* );
void _basudie_updateTerminalVelocity(PlayerState* );

#endif // __BA_SUDIE_H__
