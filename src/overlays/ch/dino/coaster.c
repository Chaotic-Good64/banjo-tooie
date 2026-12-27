#include "ch/dino/coaster.h"

extern s32 D_80800468_chdinocoaster;
extern ActorData D_808004E0_chdinocoaster;
extern f32 D_80800544_chdinocoaster[];

ActorData* chdinocoaster_getActorData()
{
    return &D_808004E0_chdinocoaster;
}
void chdinocoaster_init(Actor *arg0) {
    _sucoaster_init(arg0, 0);
    actor_setScale(arg0, arg0->scale * 1.25f);
    arg0->unk50 = 0.0f;
    ((f32 *) arg0)[10] = 0.0f;
}

extern s32 D_80800528_chdinocoaster[];
f32 ml_easeAngle(f32, f32, f32, f32, f32);
s32 ml_isAngleWithin(f32, f32, f32);
void func_80102BF8(Actor *, f32, f32, f32);
void chdinocoaster_updateSlopeRotation(Actor *);
f32 time_getDelta(void);

void chdinocoaster_update(Actor *arg0) {
    f32 delta;

    switch (arg0->unk70_10) {
        case 0x13:
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.1f, 1.5f, 400.0f);
            _sucoaster_pushPlayersAway(arg0);
            break;
        case 0x14:
            delta = time_getDelta();
            arg0->rotation[1] = ml_easeAngle(arg0->rotation[1], arg0->actorDataf[5], 0.12f, delta * 8.0f, delta * 200.0f);
            if (ml_isAngleWithin(arg0->rotation[1], arg0->actorDataf[5], 4.0f)) {
                _sucoaster_setState(arg0, 3);
            }
            _sucoaster_pushPlayersAway(arg0);
            break;
        case 9:
            if (actor_isAnimAt(arg0, 0.4f)) {
                arg0->actorDataf[3] = 800.0f;
            }
            _sucoaster_update(arg0);
            break;
        default:
            if (!_subaddiedialog_tryStartConfiguredDialog(arg0, (s32)arg0->position, D_80800528_chdinocoaster)) {
                _sucoaster_update(arg0);
            } else {
                arg0->actorDataf[5] = arg0->rotation[1];
                actor_disableCollision(arg0);
            }
            break;
    }
    chdinocoaster_updateSlopeRotation(arg0);
}

s32 chdinocoaster_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
	f32 sp2C[3];
	s16* split = (s16*)&arg2;
	switch (arg1)
	{
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			func_80101FDC(arg0, 0x14U);
			actor_enableCollision((s32)arg0);
			if (split[0] == 0x17B8)
			{
				activePlayer_learnAbility(0x20);
			}
			break;
		case 0x38:
			event_setPointerArg(&D_80800468_chdinocoaster);
			return 0xA;
		case 0x52:
			ml_vec3f_assign_value(sp2C, 0.0f, func_8010CD28(arg0), 0.0f);
			_gcdialogcamera_setScaledView(D_80800544_chdinocoaster, arg0->scale);
			_gcdialogcamera_setFocusRotation(sp2C);
			break;
		case EVENT_95_ACTOR_SPAWNED:
			arg0->unk64_20 = 0;
		default:
			return _sucoaster_eventHandler(arg0, arg1, arg2);
	}
	return 1;
}

void actor_getGroundNormal(Actor *, f32 *);
s32 ml_getSlopeRotation(f32 *, f32 *, f32, f32);
f32 ml_stepAngleTowards(f32, f32, f32);
f32 time_getDelta(void);

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
    u8 pad2C[0x18];
    f32 unk44;
    f32 yaw;
    f32 unk4C;
    f32 unk50;
    u8 pad54[0x10];
    u32 pad64_21 : 11;
    u32 unk64_20 : 1;
    u32 pad64_0 : 20;
} Struct_chdinocoaster_2CC;

void chdinocoaster_updateSlopeRotation(Actor *this) {
    f32 sp34[3];
    f32 sp28[3];
    f32 dt;

    actor_getGroundNormal(this, sp28);
    if (ml_getSlopeRotation(sp34, sp28, ((Struct_chdinocoaster_2CC *)this)->yaw, 1.0f)) {
        ((Struct_chdinocoaster_2CC *)this)->unk50 = sp34[0];
        ((Struct_chdinocoaster_2CC *)this)->unk28 = sp34[2];
    } else {
        ((Struct_chdinocoaster_2CC *)this)->unk28 = ((Struct_chdinocoaster_2CC *)this)->unk50 = 0.0f;
    }
    if (!((Struct_chdinocoaster_2CC *)this)->unk64_20) {
        ((Struct_chdinocoaster_2CC *)this)->unk64_20 = 1;
        ((Struct_chdinocoaster_2CC *)this)->unk44 = ((Struct_chdinocoaster_2CC *)this)->unk50;
        ((Struct_chdinocoaster_2CC *)this)->unk4C = ((Struct_chdinocoaster_2CC *)this)->unk28;
    } else {
        dt = time_getDelta();
        ((Struct_chdinocoaster_2CC *)this)->unk44 = ml_stepAngleTowards(((Struct_chdinocoaster_2CC *)this)->unk44, ((Struct_chdinocoaster_2CC *)this)->unk50, dt * 30.0f);
        ((Struct_chdinocoaster_2CC *)this)->unk4C = ml_stepAngleTowards(((Struct_chdinocoaster_2CC *)this)->unk4C, ((Struct_chdinocoaster_2CC *)this)->unk28, dt * 30.0f);
    }
}
