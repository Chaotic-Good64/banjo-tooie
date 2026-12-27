#include "ch/gold/fish.h"
#include "gameflags.h"
#include "su/baddiedialog.h"

typedef struct {
    f32 target[3];
    f32 scale;
    f32 origin[3];
    f32 surfaceY;
} Struct_chgoldfish_local;
typedef struct {
    u8 pad0[8];
    s32 unk8;
} Struct_chgoldfish_hit;

void player_pushOutOfActorSphere(Actor *);
f32 rand_fBounded(f32, f32);
f32 ml_mapNormal_f(f32, f32, f32);
f32 actor_getModelHeight(Actor *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void _subaddiefade_startFadeOut(Actor *);
f32 mapModel_getFloorY(f32 *);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
s32 _fxairbub_spawnBubbles(f32[3], f32, f32, f32);
void _fxripple_spawnAndEmit(s32, f32 *);
void _fxsplash25d_spawn(f32 *);
s32 _fxsplash_spawn(f32 *, f32);
void particleEmitter_emitN(s32, s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
f32 func_80013970(f32);
f32 ml_easeAngle(f32, f32, f32, f32, f32);
s32 timer_reachedZero_dupe(f32 *);

void chgoldfish_setState(Actor *actor, s32 state);
s32 chgoldfish_spawnParticles(Actor *actor);
void chgoldfish_spawnSplash(f32 *position);
f32 chgoldfish_updatePosition(Actor *this, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 arg5);
s32 chgoldfish_isGroundClear(Actor *actor, f32 *arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chgoldfish_Anim;

void chgoldfish_update(Actor *actor);
void chgoldfish_init(Actor *actor);
s32 chgoldfish_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

Struct_chgoldfish_Anim D_80800CC0_chgoldfish[12] = {
    { 0.0f, 0, 0 },
    { 2.0f, 0x1B7, 73 },
    { 2.0f, 0x1B7, 73 },
    { 0.5f, 0x1B7, 73 },
    { 0.5f, 0x1B7, 73 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 2.0f, 0x1B7, 73 },
    { 2.0f, 0x1B7, 73 },
    { 2.0f, 0x1B7, 73 },
    { 2.0f, 0x1B7, 73 },
    { 2.0f, 0x1B7, 73 },
};

subaddiedialog_UnkStruct0 D_80800D20_chgoldfish = { 831, 400, 0x15BE, 0x15C1, 513, 0x1208, 0, 103, 0, 14, 2, 60, 0 };
f32 D_80800D3C_chgoldfish[4] = { 50.0f, 50.0f, 50.0f, 0.0f };

s16 D_80800D4C_chgoldfish[36] = {
    0x001D, 0x09DE, 0x0015, 0x0019, 0x001C, 0x000A, 0xFFF4, 0x0000,
    0xFFF4, 0x000C, 0x0002, 0x000C, 0x001B, 0xFE70, 0xFCE0, 0x0022,
    0x0033, 0x0040, 0x000C, 0x000C, 0x002C, 0xFFEC, 0x0032, 0xFFEC,
    0x0014, 0x00FA, 0x0014, 0x0027, 0x0190, 0x0190, 0x0320, 0x0320,
    0x002B, 0x0066, 0x0080, 0x0000,
};

ActorData D_80800D94_chgoldfish = {
    /*0x0*/ 0x10C,
    /*0x2*/ 0x3EF,
    /*0x4*/ 0x6FA,
    /*0x6*/ 1,
    /*0x8*/ D_80800CC0_chgoldfish,
    /*0xC*/ chgoldfish_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x20,
    /*0x26*/ 0x101,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chgoldfish_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x400,
    /*0x40*/ chgoldfish_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chgoldfish_init(Actor *actor) {
    if (flag_getValue(FLAG_1BF_PROGRESS_ROYSTEN_RESCUED)) {
        actorMarker_mark_delete(actor->marker);
        return;
    }
    if (flag_getValue(FLAG_1DA_PHYSICAL_IoH_RoystenBoulderBroken)) {
        chgoldfish_setState(actor, 6);
    } else if (flag_getValue(FLAG_51E_FTT_ROYSTEN_APPROACHED)) {
        chgoldfish_setState(actor, 3);
    }
    actor->actorDataf[3] = actor->scale;
    actor->rotation[2] = 90.0f;
    chgoldfish_isGroundClear(actor, actor->position);
}

void chgoldfish_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 2:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            player_pushOutOfActorSphere(actor);
            break;
    }
    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(FLAG_51E_FTT_ROYSTEN_APPROACHED)) {
                chgoldfish_setState(actor, 2);
            } else {
                _subaddiedialog_tryStartConfiguredDialog(actor, (s32)actor->position, (s32 *)&D_80800D20_chgoldfish);
            }
            break;
        case 2:
            if (!flag_getValue(FLAG_1DA_PHYSICAL_IoH_RoystenBoulderBroken)) {
                flag_setValueTrue(FLAG_1DA_PHYSICAL_IoH_RoystenBoulderBroken);
                _subaddiedialog_show(actor->marker, 0x15BF, 0xE, actor->position, 0x67);
            }
            break;
        case 3:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor->unk54 = rand_fBounded(0.0f, 360.0f);
                if (actor->rotation[2] == 90.0f) {
                    actor->unk50 = 270.0f;
                } else {
                    actor->unk50 = 90.0f;
                }
                ml_vec3f_copy(&actor->actorDataf[4], actor->position);
                gcbound_getRandomPoint(actor->unk70_25 - 1, actor->actorDataf);
                if (chgoldfish_isGroundClear(actor, actor->actorDataf)) {
                    chgoldfish_setState(actor, 4);
                }
            }
            break;
        case 4:
            if (chgoldfish_updatePosition(actor, &actor->actorDataf[4], actor->actorDataf, actor->position, 0.5f, 50.0f) == 1.0f) {
                chgoldfish_setState(actor, 3);
            }
            break;
        case 5: {
            f32 progress;

            activePlayer_getBodyPointPosition(1, actor->actorDataf);
            progress = chgoldfish_updatePosition(actor, &actor->actorDataf[4], actor->actorDataf, actor->position, 1.0f, 150.0f);
            if (progress == 1.0f) {
                func_80090708(0);
                chgoldfish_setState(actor, 6);
            }
            actor->scale = (1.0f - progress * 0.5f) * ((Struct_chgoldfish_local *)actor->actorData)->scale;
            chgoldfish_spawnParticles(actor);
            break;
        }
        case 6:
            activePlayer_getCoords(actor->position);
            actor->position[1] += 200.0f;
            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor->unk58 = 40.0f;
                _subaddiedialog_show(actor->marker, rand_iBounded(0x15C2, 0x15C5), 0xE, actor->position, 0x67);
            }
            if (character_isInSpecialState(character_getActiveIndex())) {
                chgoldfish_setState(actor, 7);
            }
            break;
        case 7: {
            f32 progress;
            f32 previousY;

            previousY = actor->position[1];
            progress = chgoldfish_updatePosition(actor, &actor->actorDataf[4], actor->actorDataf, actor->position, 1.0f, 200.0f);
            actor->rotation[0] = func_80013970(ml_mapNormal_f(progress, 270.0f, 540.0f)) * 70.0f;
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chgoldfish_setState(actor, 8);
            }
            if (actor->position[1] <= actor->actorDataf[7] && actor->actorDataf[7] < previousY) {
                chgoldfish_spawnSplash(actor->position);
            }
            actor->scale = actor->actorDataf[3] * progress;
            break;
        }
        case 8:
            if (player_turnActorToward(actor, 6, -1)) {
                chgoldfish_setState(actor, 9);
            }
            break;
        case 9:
        case 10:
            break;
    }
}

s32 chgoldfish_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
	s16 split0 = ((s16*)&arg2)[0];
	s16 split2 = ((s16*)&arg2)[1];

	switch (arg1)
	{
		//Dialog End
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			switch (split0)
			{
			case 0x15BF:
				chgoldfish_setState(arg0, 3);
				break;
			case 0x15C0:
				ability_setValueAndNotify(0x30, !flag_getValue(FLAG2_648_UNK));
				chgoldfish_setState(arg0, 0xA);
				break;
			default:
				break;
			}
			return 1;
		case 0x2F:

			switch (split0)
			{
			case 0x15C0:
				if (split2 == 1 && flag_getValue(FLAG2_649_UNK))
				{
					meter_setAirUpgraded();
				}
				break;
			}
			return 1;
		case 0x52:
			_gcdialogcamera_setScaledView(D_80800D3C_chgoldfish, arg0->scale);
			return 1;
		case EVENT_3E_ACTOR_TOUCHED:
			if (((arg0->unk70_10 == 3) || (arg0->unk70_10 == 4)) && (character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK) != 0))
			{
				chgoldfish_setState(arg0, 5);
			}
			return 1;
		default:
			break;
	}
	return 0 * split0;
}

void chgoldfish_setState(Actor *actor, s32 state) {
    switch (state) {
        case 3:
            actor->unk58 = 1.0f;
            func_80102424(actor, 3);
            break;
        case 4:
            actor->unk58 = 0.5f;
            func_80102424(actor, 4);
            break;
        case 5:
            func_800FC6B0(0xE);
            activePlayer_getBodyPointPosition(1, actor->actorDataf);
            ml_vec3f_copy(&actor->actorDataf[4], actor->position);
            actor->unk58 = 1.0f;
            actor->unk54 = activePlayer_getYaw();
            actor->unk50 = 0;
            func_80090708(1);
            func_80102424(actor, 5);
            break;
        case 6:
            actor->unk64_16 = FALSE;
            actor->unk58 = 40.0f;
            func_80102424(actor, 6);
            break;
        case 7: {
            f32 top[3];
            f32 normal[3];
            s32 i;
            Struct_chgoldfish_hit *hit;

            actor->unk58 = 1.0f;
            activePlayer_getBodyPointPosition(1, &actor->actorDataf[4]);
            actor->unk54 = activePlayer_getYaw();
            for (i = 0; i < 4; i++) {
                ml_getHorizontalOffsetByYaw(actor->actorDataf, actor->unk54, 300.0f);
                ml_vec3f_add(actor->actorDataf, &actor->actorDataf[4]);
                ml_vec3f_copy(top, actor->actorDataf);
                top[1] = actor->actorDataf[5] + 500.0f;
                actor->actorDataf[1] = actor->actorDataf[5] - 500.0f;
                actor->rotation[2] = actor->unk50 = 0.0f;
                hit = (Struct_chgoldfish_hit *)mapModel_checkFloorCollision(top, actor->actorDataf, normal, 0);
                if (hit != NULL) {
                    if (floor_getSurfaceType(hit->unk8) == 4) {
                        actor->actorDataf[7] = actor->actorDataf[1];
                        ml_vec3f_copy(top, actor->actorDataf);
                        actor->actorDataf[1] -= 3.0f * actor_getModelHeight(actor);
                        if (!mapModel_checkFloorCollision(top, actor->actorDataf, normal, 0)) {
                            actor->unk64_16 = TRUE;
                            func_80102424(actor, 7);
                            return;
                        }
                    }
                    actor->unk54 += 90.0f;
                }
            }
            break;
        }
        case 8:
            func_800FC6B0(0xE);
            actor->unk54 = func_8010CD28(actor);
            character_setControlStateWithPosition(character_getActiveIndex(), 1, actor->position);
            func_80102424(actor, 8);
            break;
        case 9:
            _subaddiedialog_show(actor->marker, 0x15C0, 0x4E, actor->position, 0x67);
            func_80102424(actor, 9);
            break;
        case 10:
            character_setControlState(character_getActiveIndex(), 0);
            _subaddiefade_startFadeOut(actor);
            func_80102424(actor, 10);
            break;
        default:
            func_80102424(actor, state);
            break;
    }
}

s32 chgoldfish_spawnParticles(Actor *actor) {
    return particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 1, D_80800D4C_chgoldfish);
}

void chgoldfish_spawnSplash(f32 *position) {
    f32 sp3C[3];
    f32 sp38;
    s32 emitter;

    sp38 = mapModel_getFloorY(position);
    sp3C[0] = position[0];
    sp3C[1] = sp38;
    sp3C[2] = position[2];
    sfxsource_playPackedAtPosition(0x7FFB5C09, position, 0x04B000FA);
    emitter = _fxsplash_spawn(sp3C, 35.0f);
    _fxripple_spawnAndEmit(3, sp3C);
    particleEmitter_setVelocityRange((unkStruct800BA198 *)emitter, -350, 300, -350, 350, 500, 350);
    particleEmitter_emitN(emitter, 10);
    particleEmitter_setVelocityRange((unkStruct800BA198 *)emitter, -150, 500, -150, 150, 800, 150);
    particleEmitter_emitN(emitter, 10);
    _fxsplash25d_spawn(sp3C);
    sp3C[1] -= 30.0f;
    emitter = _fxairbub_spawnBubbles(sp3C, 20.0f, sp38, 1.0f);
    particleEmitter_setVelocityRange((unkStruct800BA198 *)emitter, -60, -250, -60, 60, -150, 60);
    particleEmitter_emitN(emitter, 8);
}

f32 chgoldfish_updatePosition(Actor *this, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 arg5) {
    f32 t;

    timer_reachedZero_dupe((f32 *)((u8 *)this + 0x58));
    t = ml_map_f(*(f32 *)((u8 *)this + 0x58), arg4, 0.0f, 0.0f, 1.0f);
    ml_vec3f_interpolate(arg3, arg1, arg2, t);
    arg3[1] += func_80013970(t * 180.0f) * arg5;
    *(f32 *)((u8 *)this + 0x48) = ml_easeAngle(*(f32 *)((u8 *)this + 0x48), *(f32 *)((u8 *)this + 0x54), 0.5f, 0.1f, 10.0f);
    *(f32 *)((u8 *)this + 0x4C) = ml_easeAngle(*(f32 *)((u8 *)this + 0x4C), *(f32 *)((u8 *)this + 0x50), 0.5f, 0.1f, 10.0f);
    return t;
}

s32 chgoldfish_isGroundClear(Actor *actor, f32 *arg1)
{
  f32 *new_var;
  f32 *new_var3;
  f32 sp2C;
  int new_var2;
  short new_var4;
  f32 sp20;
  new_var3 = arg1;
  ml_vec3f_assign_value(&sp2C, *((f32 *) (((s8 *) new_var3) + 0)), arg1[1] + 300.0f, new_var3[2]);
  arg1[1] -= 300.0f;
  new_var = arg1;
  if (mapModel_checkFloorCollision(&sp2C, new_var, &sp20, new_var4 = 0) != 0)
  {
    arg1[1] += 20.0f;
    return 1;
  }
  new_var2 = 0;
  return new_var2;
}

ActorData* chgoldfish_getActorData()
{
    return &D_80800D94_chgoldfish;
}
