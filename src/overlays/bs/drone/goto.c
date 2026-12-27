#include "bs/drone/goto.h"

void bsdronegoto_resetHorizontalVelocity();
void func_80800148_bsdronegoto(s32 arg0);
void func_80800150_bsdronegoto(void *this);
void func_8080032C_bsdronegoto(u8 *arg0);

void bsdronegoto_setPhase(u8 *this, s32 arg1) {
    switch (*(s32 *)(this + 0x190)) {
        case 1:
            func_80800148_bsdronegoto((s32)this);
            break;
        case 2:
            func_8080032C_bsdronegoto(this);
            break;
    }
    *(s32 *)(this + 0x190) = arg1;
    switch (arg1) {
        case 1:
            bsdronegoto_resetHorizontalVelocity(this);
            break;
        case 2:
            func_80800150_bsdronegoto(this);
            break;
    }
}


s32 bsdronegoto_isNotTransformation() {
    return player_getTransformation() != 0x12;
}

void bsdronegoto_resetHorizontalVelocity()
{
    baphysics_reset_horizontal_velocity();
}

void func_808000E0_bsdronegoto(self) void *self; {
    int ready;
    baphysics_reset_horizontal_velocity(self);
    ready = bsdronegoto_isNotTransformation(self) && player_inWater(self);
    if (ready || player_isStable(self)) bsdronegoto_setPhase(self, 2);
}

void func_80800148_bsdronegoto(s32 arg0) {}

void _badata_getGotoAnim(void *self, s32 *assetId, f32 *arg2);
void baanim_playForDuration_loopSmooth(void *self, s32 anim_id, f32 duration);
void _badrone_getGotoTarget(void *self, f32 *arg1, f32 *arg2, f32 *arg3);
void _bamovegoto_init(void *self);
void _bamovegoto_setDuration(void *self, f32);
void _bamovegoto_setSpeed(void *self, f32);
void _bamovegoto_setTargetPosition(void *self, f32 *);
void _bamovegoto_startMovement(void *self);
void player_setUpdateTypes(void *, s32, s32, s32, s32);
s32 _badrone_isGravityEnabled(void *self);
void func_800961A0(void *, s32);
void _bamovegoto_setMovementMode(void *self, s32);
void _bamovegoto_setGravityEnabled(void *self, s32);
s32 func_80095898(void *self);

void func_80800150_bsdronegoto(void *this) {
    f32 duration;
    f32 speed;
    f32 target[3];
    s32 anim;

    _badata_getGotoAnim(this, &anim, &duration);
    baanim_playForDuration_loopSmooth(this, anim, duration);
    _badrone_getGotoTarget(this, target, &duration, &speed);
    _bamovegoto_init(this);
    _bamovegoto_setTargetPosition(this, target);
    if (duration != 0.0f) {
        _bamovegoto_setMovementMode(this, 1);
        _bamovegoto_setDuration(this, duration);
    } else {
        _bamovegoto_setMovementMode(this, 2);
        _bamovegoto_setSpeed(this, speed);
    }
    player_setUpdateTypes(this, 1, 1, 3, 0);
    *(s32 *)((u8 *)this + 0x198) = func_80095898(this);
    if (_badrone_isGravityEnabled(this)) {
        func_800961A0(this, 0);
        _bamovegoto_setGravityEnabled(this, 1);
    } else {
        func_800961A0(this, 1);
    }
    _bamovegoto_startMovement(this);
}

void baphysics_get_velocity_vec3f(void *, f32 *);
s32 ml_getYawFromVector(f32 *, f32 *);
void yaw_setIdeal(void *, f32);
void func_8009FF00(void *);
s32 _bamovegoto_isFinished(void *);
s32 _badrone_isReturnToControlEnabled(void *);
s32 bs_isUncontrolled(void *);
s32 _badata_getFirstPersonRestState(void *);
s32 _badata_entrypoint_34(void *);
void bs_setState(void *, s32);
void _badrone_runCallback(void *);
void func_8080026C_bsdronegoto(self) void *self; {
    typedef struct { u8 pad[0x194]; s32 complete; } Drone;
    f32 yaw;
    f32 velocity[3];
    s32 state;
    baphysics_get_velocity_vec3f(self, velocity);
    if (ml_getYawFromVector(velocity, &yaw)) yaw_setIdeal(self, yaw);
    func_8009FF00(self);
    if (_bamovegoto_isFinished(self)) {
        if (((Drone *)self)->complete == 0) {
            ((Drone *)self)->complete++;
            if (_badrone_isReturnToControlEnabled(self) == 1) {
                state = bs_isUncontrolled(self) ? _badata_getFirstPersonRestState(self) : _badata_entrypoint_34(self);
                bs_setState(self, state);
            }
            _badrone_runCallback(self);
        }
    }
}

void func_8080032C_bsdronegoto(u8 *arg0) {
    func_800961A0(arg0, *(s32 *)(arg0 + 0x198));
}


typedef struct {
    u8 pad0[0x190];
    s32 unk190;
    s32 unk194;
} Struct_drone_goto_arg0;

void bsdronegoto_enter(Struct_drone_goto_arg0 *arg0) {
    arg0->unk190 = 0;
    arg0->unk194 = 0;
    _gcgoto_setTransitionActive(1);
    bs_pushControlFlags(arg0, 0x3F);
    if ((player_isStable(arg0) == 0) && (_badata_entrypoint_14(arg0) != 0)) {
        bsdronegoto_setPhase(arg0, 1);
        return;
    }
    bsdronegoto_setPhase(arg0, 2);
}


void bsdronegoto_update(Struct_drone_goto_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->unk190;
    switch (temp_v0) {                              /* irregular */
    case 1:
        func_808000E0_bsdronegoto();
        return;
    case 2:
        func_8080026C_bsdronegoto();
        return;
    }
}

void bsdronegoto_exit(s32 arg0) {
    bsdronegoto_setPhase(arg0, 0);
    bs_popControlFlags(arg0);
    _gcgoto_setTransitionActive(0);
}


void bsdronegoto_handleInterrupt(void *arg0) {
    s32 temp_v0;

    if ((*(s32 *)((s8 *)(arg0) + 0x194)) != 0) {
        bainterrupt_applyDefaultReaction();
        return;
    }
    temp_v0 = bs_getInterruptType();
    switch (temp_v0) {                              /* irregular */
    case 0x56:
    case 0x5D:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x95:
    case 0x96:
        bainterrupt_applyDefaultReaction(arg0);
        return;
    case 0x8F:
        _bamovegoto_teleportToTarget(arg0);
        bs_setInterruptResponse(arg0, 2);
        return;
    default:
        bainterrupt_handleInterrupt(arg0);
        return;
    }
}
