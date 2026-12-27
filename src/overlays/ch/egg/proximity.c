#include "ch/egg/proximity.h"

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
    u8 pad3C[0xC];
    f32 unk48;
} Struct_egg_proximity_temp_v0;

typedef struct {
    f32 unk0;
    u8 pad4[0x4];
    f32 unk8;
} Struct_egg_proximity_arg2;

typedef struct {
    u8 pad0[0x30];
    f32 unk30;
} Struct_egg_proximity_arg1;

typedef struct {
    u8 pad0[0x39];
    u8 unk39_7 : 1;
    u8 pad39_0 : 7;
} Struct_cheggproximity_eh;

typedef struct {
    u8 pad0[0x78];
    u16 pad78_2 : 14;
    u16 unk78_0 : 2;
    u8 pad7A[0x21];
    u8 unk9B;
} Struct_cheggproximity;

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
    u8 pad2C[4];
    f32 unk30;
} Struct_cheggproximity_1CC;

typedef struct {
    u8 pad0[0x38];
    u32 unk38_24 : 8;
    u32 unk38_23 : 1;
    u32 unk38_22 : 1;
    u32 pad38_0 : 22;
} Struct_cheggproximity_update;

typedef struct {
    u8 pad[0x39];
    u8 b : 1;
    u8 lo : 7;
} BF_b39_7;

typedef struct {
    f32 height[8];
    f32 distance[8];
    s32 unk40[8];
    s32 unk60[8];
    f32 unk80[8];
    s32 closest;
    s32 unkA4;
    s32 unkA8;
} Struct_cheggproximity_players;
typedef struct {
    u8 pad0[0x3A];
    s16 owner;
} Struct_cheggproximity_mem;

void *actor_getAdditionalMem(Actor *, u32);
s32 func_800F6438(u32);
s32 character_isUninterruptible(u32);
void character_getCoords(s32, f32[3]);
f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);
void character_interruptWithValues(u32, s32, s32);
void _sueggmisc_playEggEffect(f32[3], s32);
void actor_mark_delete(Actor *);
void _sueggmove_findCollision(s32);
Actor* _suegg_spawn(s32, s32, s32);
f32 func_80013B7C(f32, f32);
void _sueggmove_setBounceEnabled(Actor*, s32);
void _sueggmove_setGravityLimits(Actor*, f32, f32);
void _sueggmove_setPosition(Actor*, s32);
void _suegg_setAnimationSpeed(Actor*, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void _fxegg_spawnSmoke(f32 *, f32 *, f32);
void _suegg_getPosition(Actor *, s32 *);
f32 time_getDelta(void);
s32 _suegg_updateCollisionWithHits(Actor*);
s32 event_sendToActorsOfType(s32 propId, s32 eventId, s32);
void _chbaddiesetup_addCallbackWithArg(s32*, s32);
void _cheggproximity_breakEgg(void *);
void func_80101FDC(Actor*, u32);
s32 actor_enableCollision(Actor*);
void _suegg_playSound(Actor*);
void sfxsource_playPooled(s32, s32, f32 *, s32 *);
s32 character_getMaxCharacters();
void _bamotor_playEven(void *, f32, f32);
void *character_getPlayerState(s32);

void cheggproximity_updateEffects(Actor *this);
void cheggproximity_updateEgg(s32 arg0, Struct_egg_proximity_arg1 *arg1);
void cheggproximity_updateEggCollision(s32 arg0, void *arg1);
void cheggproximity_updateTimeout(s32 arg0, s32 arg1);
void cheggproximity_updateFade(s32 arg0, s32 arg1);
void cheggproximity_updateAlpha(Actor *actor, void *arg1);
void cheggproximity_updatePlayerCollision(Actor *arg0, void *arg1);
void cheggproximity_setState(Actor *arg0, s32 arg1);
void cheggproximity_findClosestPlayer(Actor *actor);
void cheggproximity_updatePlayerEffects(Actor *this);
s32 cheggproximity_breakEggForPlayer(Actor *actor);

void cheggproximity_update(Actor *arg0);
void func_80105834(Actor *);
void cheggproximity_draw(Actor *this, Gfx **gfx, Mtx **mtx, Vtx **vtx);
void _suegg_free(Actor *);
void *func_80108ED0();
void _suegg_init(Actor *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 cheggproximity_eventHandler(Actor *this, s32 arg1, s32 arg2);

ActorData D_80800CE0_cheggproximity = {
    /*0x0*/ 0x16D,
    /*0x2*/ 0x160,
    /*0x4*/ 0x9C5,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ cheggproximity_update,
    /*0x10*/ func_80105834,
    /*0x14*/ cheggproximity_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ _suegg_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x4C,
    /*0x32*/ 0xAC,
    /*0x34*/ _suegg_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x10,
    /*0x40*/ cheggproximity_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800D28_cheggproximity[5] = { 0x0013065E, 0x001636B0, 0x0001012C, 0x07D00000, 0x00000000 };

ActorData* cheggproximity_getActorData()
{
    return &D_80800CE0_cheggproximity;
}

void *cheggproximity_spawnEgg(s32 arg0, s32 arg1, Struct_egg_proximity_arg2 *arg2, s32 arg3) {
    Struct_egg_proximity_temp_v0 *temp_v0;

    _sueggmove_findCollision(arg0);
    temp_v0 = _suegg_spawn(0x160, arg1, arg3);
    temp_v0->unk38 = 0.25f;
    temp_v0->unk48 = func_80013B7C(arg2->unk0, arg2->unk8);
    _sueggmove_setBounceEnabled(temp_v0, 0);
    _sueggmove_setGravityLimits(temp_v0, 0, -22000.0f);
    _sueggmove_setPosition(temp_v0, arg2);
    _suegg_setAnimationSpeed(temp_v0, 30.0f);
    return temp_v0;
}

s32 cheggproximity_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    Struct_cheggproximity_eh *mem = actor_getAdditionalMem(this, 0);

    switch (arg1) {
        case 0x4F:
            actor_mark_delete(this);
            return 1;
        case 0x45:
        case 0x78:
            *(s32 *)((u8 *)actor_getAdditionalMem(this, 1) + 0xA4) = 1;
            break;
        case 0x40:
            cheggproximity_setState(this, 6);
            mem->unk39_7 = 1;
            break;
        default:
            return 0;
    }
    return 1;
}

void cheggproximity_draw(Actor *this, Gfx **gfx, Mtx **mtx, Vtx **vtx) {
    s32 v = ((Struct_cheggproximity *)this)->unk78_0;

    if (((Struct_cheggproximity *)this)->unk9B != 0xFF) {
        ((Struct_cheggproximity *)this)->unk78_0 = 1;
    }
    _subaddiedraw25d_drawActor(this, gfx, mtx, vtx);
    ((Struct_cheggproximity *)this)->unk78_0 = v;
}

void cheggproximity_updateEffects(Actor *this) {
    Struct_cheggproximity_1CC *mem = actor_getAdditionalMem(this, 0);
    f32 step;
    f32 sp64[3];
    s32 sp58[3];

    mem->unk28 -= time_getDelta();
    step = ml_map_f(mem->unk30, 0, 2.0f, 0.0333f, 0.1f);
    _suegg_getPosition(this, sp58);
    while (mem->unk28 <= 0.0f) {
        mem->unk28 += step;
        ml_vec3f_copy(sp64, this->position);
        _fxegg_spawnSmoke(this->position, (f32 *)sp58, *(f32 *)((u8 *)this + 0x38));
    }
}

void cheggproximity_breakEgg(void *arg0)
{
  s32 sp24;
  s32 temp_v0;
  s32 sp1C;
  temp_v0 = actorList_getFromMarker();
  sp24 = temp_v0;
  sp1C = (s32) (*((s16 *) (((s8 *) actor_getAdditionalMem(temp_v0, 0)) + 0x3A)));
  _cheggsplode_spawnBlast(&sp24, sp1C, _gcegg_getTypeFromPropId(((u32) (*((u32 *) (((s8 *) arg0) - -0x24)))) >> 0x16));
  _suegg_removeActor(sp24, 0);
}

void cheggproximity_update(Actor *arg0) {
    Struct_cheggproximity_update *mem = actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
        case 1:
            if (!_suegg_updateCollisionWithHits(arg0)) {
                cheggproximity_updateEgg(arg0, mem);
            }
            break;
        case 2:
            if (!_suegg_updateCollisionWithHits(arg0)) {
                cheggproximity_updateEggCollision(arg0, mem);
            }
            break;
        case 3:
            cheggproximity_updateTimeout(arg0, mem);
            break;
        case 4:
            cheggproximity_updateFade(arg0, mem);
            break;
        case 5:
            cheggproximity_updateAlpha(arg0, mem);
            break;
        case 6:
            cheggproximity_updatePlayerCollision(arg0, mem);
            break;
    }
    if (mem->unk38_23 && !mem->unk38_22) {
        if (((Struct_cheggproximity_players *) actor_getAdditionalMem(arg0, 1))->unkA8) {
            event_sendToActorsOfType(0x2C4, 0x74, arg0->marker);
        }
        if (arg0->unk70_10 == 6) {
            _chbaddiesetup_addCallbackWithArg(_cheggproximity_breakEgg, arg0->marker);
        } else {
            actor_mark_delete(arg0);
        }
    }
}

void cheggproximity_updateEgg(s32 arg0, Struct_egg_proximity_arg1 *arg1) {
    if (ml_vec3f_is_zero(arg0 + 0x28) != 0) {
        cheggproximity_setState(arg0, 3);
        return;
    }
    cheggproximity_updateEffects(arg0);
    _suegg_update(arg0);
    if (arg1->unk30 > 0.19999695f) {
        cheggproximity_setState(arg0, 2);
    }
}

void cheggproximity_updateEggCollision(s32 arg0, void *arg1) {
    if (ml_vec3f_is_zero(arg0 + 0x28) != 0) {
        cheggproximity_setState(arg0, 3);
        return;
    }
    cheggproximity_updateEffects(arg0);
    _suegg_update(arg0);
    if (_suegg_isEggTimedOut(arg0) != 0) {
        ((BF_b39_7 *)(arg1))->b = 1;
    }
}

void cheggproximity_updateTimeout(s32 arg0, s32 arg1) {
    if ((*(s32 *)((s8 *)(actor_getAdditionalMem(arg0, 1)) + 0xA4)) == 0) {
        cheggproximity_findClosestPlayer(arg0);
        if ((cheggproximity_breakEggForPlayer(arg0) == 0) && (timer_reachedZero(arg1 + 0x30) != 0)) {
            cheggproximity_setState(arg0, 4);
        }
    }
}

void cheggproximity_updateFade(s32 arg0, s32 arg1) {
    if ((*(s32 *)((s8 *)(actor_getAdditionalMem(arg0, 1)) + 0xA4)) == 0) {
        cheggproximity_findClosestPlayer(arg0);
        if ((cheggproximity_breakEggForPlayer(arg0) == 0) && (timer_reachedZero(arg1 + 0x30) != 0)) {
            cheggproximity_setState(arg0, 5);
        }
    }
}

void cheggproximity_updateAlpha(Actor *actor, void *arg1) {
    cheggproximity_findClosestPlayer(actor);
    cheggproximity_updatePlayerEffects(actor);
    if (actor->alpha <= 0x78) {
        cheggproximity_setState(actor, 6);
    } else {
        actor->alpha -= 8;
    }
}

void cheggproximity_updatePlayerCollision(Actor *arg0, void *arg1) {
    void *mem = actor_getAdditionalMem(arg0, 1);
    s32 index = *(s32 *)((u8 *)mem + 0xA0);
    cheggproximity_findClosestPlayer(arg0);
    cheggproximity_updatePlayerEffects(arg0);
    if (((s32 *)mem)[index + 0x10] == 1) ((Struct_cheggproximity_eh *)arg1)->unk39_7 = 1;
}

void cheggproximity_setState(Actor *arg0, s32 arg1) {
    Struct_egg_proximity_arg1 *mem = actor_getAdditionalMem(arg0, 0);
    Struct_cheggproximity_players *mem1 = actor_getAdditionalMem(arg0, 1);
    s32 i;

    func_80101FDC(arg0, arg1);
    switch (arg1) {
        case 1:
            mem1->unkA8 = 0;
            break;
        case 2:
            _sueggmove_setGravityLimits(arg0, -3000.0f, -22000.0f);
            break;
        case 3:
            actor_enableCollision(arg0);
            mem1->unkA8 = 1;
            _suegg_playSound(arg0);
            mem->unk30 = 1.0f;
            event_sendToActorsOfType(0x2C4, 0x73, arg0->marker);
            break;
        case 4:
            mem->unk30 = 3.5f;
            break;
        case 5:
            for (i = 0; i < 8; i++) {
                mem1->unk60[i] = -1;
                mem1->unk40[i] = -1;
            }
            sfxsource_playPooled(4, arg0->unk70_0, arg0->position, D_80800D28_cheggproximity);
            break;
        case 6:
            break;
    }
}

void cheggproximity_findClosestPlayer(Actor *actor) {
    Struct_cheggproximity_mem *mem = actor_getAdditionalMem(actor, 0);
    Struct_cheggproximity_players *players = actor_getAdditionalMem(actor, 1);
    s32 closest = -1;
    s32 i;
    s32 zone;
    f32 position[3];
    f32 height;
    f32 distance;

    for (i = 0; i < character_getMaxCharacters(); i++) {
        zone = -1;
        if ((actor->unk70_10 == 3 && i == mem->owner) || players->unkA4) {
            continue;
        }
        if (func_800F6438(i) && !character_isUninterruptible(i)) {
            character_getCoords(i, position);
            distance = ml_get_dist_sq_horiz_vec3f(position, actor->position);
            height = position[1] - actor->position[1];
            players->distance[i] = distance;
            players->height[i] = height;
            if (!(distance > 160000.0f)) {
                if (distance > 90000.0f) {
                    zone = 0;
                } else if (distance > 3600.0f) {
                    zone = 1;
                } else {
                    zone = 2;
                }
            }
            switch (zone) {
                case 2:
                    if (-height < 175.0f && height < 100.0f) {
                        break;
                    }
                    zone = 1;
                case 1:
                    if (-height < 300.0f && height < 300.0f) {
                        break;
                    }
                    zone = 0;
                case 0:
                    if (-height < 400.0f && height < 400.0f) {
                        break;
                    }
                    zone = -1;
                    break;
            }
            if (zone != -1) {
                if (closest < 0) {
                    closest = i;
                } else if (players->distance[i] < players->distance[closest]) {
                    closest = i;
                }
            }
        }
        players->unk60[i] = players->unk40[i];
        players->unk40[i] = zone;
    }
    players->closest = closest;
}

void cheggproximity_updatePlayerEffects(Actor *this) {
    Struct_cheggproximity_players *mem = actor_getAdditionalMem(this, 1);
    s32 i;

    if (mem->unkA4) {
        return;
    }
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (mem->unk40[i] != -1) {
            if (mem->unk60[i] == -1) {
                mem->unk80[i] = 1.0f;
                _bamotor_playEven(character_getPlayerState(i), 1.0f, 0.25f);
            } else if (timer_reachedZero(&mem->unk80[i])) {
                mem->unk80[i] = 1.0f;
                _bamotor_playEven(character_getPlayerState(i), 1.0f, 0.25f);
            }
        }
    }
}

s32 cheggproximity_breakEggForPlayer(Actor *actor) {
    Struct_cheggproximity_players *players = actor_getAdditionalMem(actor, 1);
    s32 closest = players->closest;

    if (closest >= 0 && players->unk40[closest] == 2) {
        if (((Struct_cheggproximity_players *)actor_getAdditionalMem(actor, 1))->unkA8) {
            event_sendToActorsOfType(0x2C4, 0x74, actor->marker);
        }
        character_interruptWithValues(closest, 0x45, 1);
        _sueggmisc_playEggEffect(actor->position, 6);
        actor_mark_delete(actor);
        return 1;
    }
    return 0;
}
