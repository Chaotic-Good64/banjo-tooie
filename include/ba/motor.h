#ifndef __BA_MOTOR_H__
#define __BA_MOTOR_H__

#include "common.h"
#include "ba/playerstate.h"
#include "ba/key.h"
#include "core1/1E2F380.h"

void _bamotor_playEven(PlayerState*, f32 , f32 );
void _bamotor_play(PlayerState *, f32, f32, f32);
void _bamotor_playForced(PlayerState*, f32, f32 , f32);
void _bamotor_playEnvelope(PlayerState*, f32, f32, f32, f32, f32, f32);


#endif
