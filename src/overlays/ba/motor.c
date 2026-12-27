#include "ba/motor.h"

void bamotor_playEven(PlayerState* self, f32 arg1, f32 arg2) {
	rumble_playEven(bakey_getControllerIndex(self), arg1, arg2);
}

void bamotor_play(PlayerState* self, f32 arg1, f32 arg2, f32 arg3) {
	rumble_play(bakey_getControllerIndex(self), arg1, arg2, arg3);
}

void bamotor_playForced(PlayerState* self, f32 arg1, f32 arg2, f32 arg3) {
	rumble_playForced(bakey_getControllerIndex(self), arg1, arg2, arg3);
}

void bamotor_playEnvelope(PlayerState* self, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
	rumble_playEnvelope(bakey_getControllerIndex(self), arg1, arg2, arg3, arg4, arg5, arg6);
}


