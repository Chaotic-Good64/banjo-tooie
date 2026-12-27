#include "common.h"

typedef struct {
    s16 position[3];
    u16 unk6;
} Struct_ch2dbaddy_coaster;

typedef struct {
    u8 pad0[0x78];
    u32 pad78_3 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} Struct_ch2dbaddy_eh_78;

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
} Struct_ch2dbaddy_eh_arg2;

typedef struct {
    u8 pad[0x64];
    u32 hi : 2;
    u32 b : 1;
    u32 lo : 29;
} BF_w64_29;

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_ch2dbaddy_72b;

s32 _sucoaster_init(Actor *, s32);
s32 _sucoaster_updateTarget(Actor *);
void _sucoaster_setState(Actor *, s32);
void _sucoaster_updateMovement(Actor *, s32, f32);
void actor_setRandomIdealYaw(Actor *, f32, f32, f32);
void _sucoaster_update(Actor *);
void _sucoaster_updateExpression(Actor *);
void actor_setCollisionScale(Actor*, f32);
void actor_setScale(Actor *, f32);
void ml_vec3f_to_vec3s(s16 dst[3], f32 src[3]);
s32 actor_disableCollision(Actor *);
f32 func_8010CD28(Actor *);
void func_80102BF8(Actor *, f32, f32, f32);
s32 actor_setCollision(Actor *, s32);
s32 actor_isAnimStopped(Actor *);
f32 actor_getAnimTimer(Actor *);
s32 _subaddierouteDll_isUpdateFrame(Actor *);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
f32 func_80102D78(Actor *, f32 *);
s32 timer_secondsToTicks(f32);
void actor_setAnimSmoothTransition(Actor*, s32);
s32 _sucoaster_eventHandler(Actor *, s32, s32);
void actor_setModelKeepAnimCtrl(Actor *, s32, s32);
void event_setPointerArg(void *);
Struct_ch2dbaddy_coaster *_sucoaster_getRouteData(Actor *);
f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);
s32 _subaddiejoy_getButtonFrames(Actor*, s32);
void _sucoaster_setTargetSpeed(Actor *, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, void *);
void _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);

s32 ch2dbaddy_isNearCoaster(Actor *actor);
s32 func_8080041C_ch2dbaddy(void *arg0);
s32 func_80800468_ch2dbaddy(Actor *actor);
void ch2dbaddy_updateCoasterEventState(void *arg0);
void ch2dbaddy_updateCoasterState(Actor *this);
s32 ch2dbaddy_handleCoasterStateEvent(Actor *actor, s32 arg1, s32 arg2);
void ch2dbaddy_setCoasterState(Actor *this, s32 state);
void ch2dbaddy_playStateSound(Actor *arg0);
void ch2dbaddy_setCoasterModel(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_ch2dbaddy_Anim;

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 Model;
    s16 unk6;
    void *unk8;
    void (*update_func)(Actor* actor);
    void (*unk10_func)(Actor* actor);
    void (*unk14_func)(Actor* arg0, GraphicsBuffers* arg1);
    u16 unk18;
    u16 unk1A;
    f32 unk1C;
    s16 unk20;
    u16 unk22;
 union {
  struct {
   s16 unk24;
   s16 unk26;
  };
  s32 unk24w;
 };
    void (*destroy_func)(Actor* actor);
    void* (*unk2C_func)();
    u16 unk30;
    u16 unk32;
    void (*init_func)(Actor* actor);
 Actor* (*unk38_func)(void* arg0, s32 arg1, void* arg2, s32 arg3, Prop* arg4);
 union {
  struct {
   s16 unk3C;
   s16 unk3E;
  };
  s32 unk3Cw;
 };
    s32 (*eventHandler)(Actor* actor, ActorEventId arg1, s32 arg2);
    void *unk44;
} Struct_ch2dbaddy_ActorData;

void ch2dbaddy_update(Actor *actor);
void func_80105834(Actor *);
void _sucoaster_draw(Actor *, GraphicsBuffers *);
void _sucoaster_free(Actor *);
void *_sucoasterhit_getActorData();
void ch2dbaddy_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 ch2dbaddy_eventHandler(Actor *this, s32 event, s32 arg2);

s32 D_80800970_ch2dbaddy[5] = { 0x00130001, 0x000E0001, 0x000D0001, 0x00100001, 0x00130003 };

Struct_ch2dbaddy_Anim D_80800984_ch2dbaddy[23] = {
    { 0.0f, 0, 0 },
    { 5.2f, 0x380, 1 },
    { 5.2f, 0x380, 1 },
    { 1.0f, 0x37C, 1 },
    { 1.0f, 0x37C, 1 },
    { 1.0f, 0x37C, 1 },
    { 1.0f, 0x37C, 1 },
    { 0.0f, 0, 0 },
    { 1.0f, 0x37C, 1 },
    { 0.71f, 0x37D, 2 },
    { 1.0f, 0x37C, 1 },
    { 0.5f, 0x37F, 2 },
    { 1.4f, 0x1EA, 2 },
    { 1.4f, 0x1EA, 132 },
    { 5.2f, 0x380, 1 },
    { 1.0f, 0x37C, 32 },
    { 0.0f, 0, 0 },
    { 1.25f, 0x37B, 68 },
    { 1.0f, 0x37C, 1 },
    { 1.25f, 0x37B, 68 },
    { 1.25f, 0x37B, 2 },
    { 1.0f, 0x37C, 1 },
    { 1.12f, 0x37E, 2 },
};

u8 D_80800A3C_ch2dbaddy[96] = {
    0, 0, 0, 18, 64, 102, 102, 102,
    0, 19, 0, 0, 0, 0, 0, 28,
    63, 230, 102, 102, 0, 30, 0, 0,
    0, 0, 0, 14, 63, 230, 102, 102,
    0, 16, 0, 0, 0, 0, 0, 43,
    64, 12, 204, 205, 0, 30, 0, 0,
    0, 0, 0, 42, 64, 12, 204, 205,
    0, 16, 0, 0, 0, 0, 0, 26,
    64, 12, 204, 205, 2, 24, 0, 0,
    0, 0, 0, 12, 64, 12, 204, 205,
    2, 10, 0, 0, 0, 0, 0, 70,
    64, 115, 51, 51, 2, 68, 0, 0,
};

Struct_ch2dbaddy_ActorData D_80800A9C_ch2dbaddy = {
    /*0x0*/ 0x2F7,
    /*0x2*/ 0x464,
    /*0x4*/ 0,
    /*0x6*/ 19,
    /*0x8*/ D_80800984_ch2dbaddy,
    /*0xC*/ ch2dbaddy_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _sucoaster_draw,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4307,
    /*0x26*/ 0x329,
    /*0x28*/ _sucoaster_free,
    /*0x2C*/ _sucoasterhit_getActorData,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ ch2dbaddy_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8432,
    /*0x3E*/ 0x541D,
    /*0x40*/ ch2dbaddy_eventHandler,
    /*0x44*/ D_80800970_ch2dbaddy,
};

u8 D_80800AE4_ch2dbaddy[16] = {
    0, 19, 5, 32, 0, 13, 0, 243,
    1, 12, 0, 24, 0, 0, 0, 0,
};

u32 D_80800AF4_ch2dbaddy[3] = { 0x001305EC, 0x000D00F3, 0x010C0000 };
s16 D_80800B00_ch2dbaddy[4] = { 0x0818, 0x0819, 0x081A, 0x0000 };

ActorData* ch2dbaddy_getActorData()
{
    return &D_80800A9C_ch2dbaddy;
}

void ch2dbaddy_init(Actor *actor) {
    if (_sucoaster_init(actor, 0xA)) {
        Struct_ch2dbaddy_coaster *coaster;

        actor_setCollisionScale(actor, 0.55f);
        actor_setScale(actor, actor->scale * 0.6f);
        coaster = _sucoaster_getRouteData(actor);
        ch2dbaddy_setCoasterModel(actor);
        ml_vec3f_to_vec3s(coaster->position, actor->position);
        actor->unk64_16 = FALSE;
        actor_disableCollision(actor);
    }
}

void ch2dbaddy_update(Actor *actor) {
    _sucoaster_update(actor);
    if (((Struct_ch2dbaddy_eh_78 *)actor)->unk78_2) {
        return;
    }
    switch (actor->unk70_10) {
        case 2:
        case 3:
        case 8:
            if (func_80800468_ch2dbaddy(actor)) {
                _sucoaster_setState(actor, 0x16);
                actor->actorDataf[3] = 0.0f;
            }
            break;
        case 0x13:
            _sucoaster_updateExpression(actor);
            if (func_8080041C_ch2dbaddy(actor)) {
                ch2dbaddy_setCoasterState(actor, 0x14);
            }
            break;
        case 0x14:
            ch2dbaddy_playStateSound(actor);
            actor->unk54 = func_8010CD28(actor);
            func_80102BF8(actor, 0.2f, 60.0f, 300.0f);
            actor_setCollision(actor, actor->unk64_20);
            actor->unk64_20 = TRUE;
            if (actor_isAnimStopped(actor)) {
                _sucoaster_setState(actor, actor->unk64_29 ? 2 : 8);
            }
            break;
        case 0x16:
            _sucoaster_updateExpression(actor);
            if (actor_getAnimTimer(actor) > 0.6f) {
                actor_disableCollision(actor);
            }
            if (actor_isAnimStopped(actor)) {
                ch2dbaddy_setCoasterState(actor, 0x13);
            }
            break;
        case 0x15:
            _sucoaster_updateExpression(actor);
            if (!_sucoaster_updateTarget(actor)) {
                if (ch2dbaddy_isNearCoaster(actor)) {
                    _sucoaster_setState(actor, 0x16);
                    actor->actorDataf[3] = 0.0f;
                    break;
                }
                if (_subaddierouteDll_isUpdateFrame(actor)) {
                    f32 position[3];

                    ml_vec3s_to_vec3f(position, _sucoaster_getRouteData(actor)->position);
                    actor->unk54 = func_80102D78(actor, position);
                }
            }
            _sucoaster_updateMovement(actor, 0x5802, 30.0f);
            break;
    }
}

s32 ch2dbaddy_eventHandler(Actor *this, s32 event, s32 arg2) {
    s32 ret;

    switch (event) {
        case 1:
        case 2:
            ret = _sucoaster_eventHandler(this, event, arg2);
            if (!((Struct_ch2dbaddy_eh_78 *)this)->unk78_2) {
                if (this->unk64_29) {
                    ch2dbaddy_updateCoasterEventState(this);
                } else {
                    ch2dbaddy_updateCoasterState(this);
                }
                return 1;
            }
            break;
        case 0x42:
            ret = ch2dbaddy_handleCoasterStateEvent(this, ((Struct_ch2dbaddy_eh_arg2 *)&arg2)->unk0, ((Struct_ch2dbaddy_eh_arg2 *)&arg2)->unk2);
            break;
        case 0x95:
            actor_setModelKeepAnimCtrl(this, _sucoaster_getRouteData(this)->unk6, 0);
            ret = _sucoaster_eventHandler(this, event, arg2);
            break;
        case 0x38:
            event_setPointerArg(D_80800A3C_ch2dbaddy);
            return 8;
        default:
            ret = _sucoaster_eventHandler(this, event, arg2);
            break;
    }
    return ret;
}

s32 ch2dbaddy_isNearCoaster(Actor *actor) {
    f32 pos[3];

    ml_vec3s_to_vec3f(pos, _sucoaster_getRouteData(actor)->position);
    return ml_get_dist_sq_horiz_vec3f(actor->position, pos) < 10000.0f;
}

s32 func_8080041C_ch2dbaddy(void *arg0) {
    if (((BF_w64_29 *)(arg0))->b) {
        return _subaddiejoy_getButtonFrames(arg0, 0) == 1;
    }
    return _sucoaster_updateTarget(arg0) == 1;
}

s32 func_80800468_ch2dbaddy(Actor *actor) {
    if (actor->unk64_29) {
        return _subaddiejoy_getButtonFrames(actor, 0) == 1;
    }
    return 0;
}

void ch2dbaddy_updateCoasterEventState(void *arg0) {
    u32 temp_t6;

    temp_t6 = (u32)*(u16 *)((s8 *)(arg0) + 0x72) >> 0xA;
    if (temp_t6 != 0x13) {
        if (temp_t6 == 0x15) {
            _sucoaster_setState(arg0, 3);
        }
    } else {
        ch2dbaddy_setCoasterState(arg0, 0x14);
    }
}

void ch2dbaddy_updateCoasterState(Actor *this) {
    s32 n;

    switch (((Struct_ch2dbaddy_72b *)this)->unk72_10) {
        case 2:
        case 3:
        case 8:
            n = _subaddieDll_updateSurfaceRegion(this) ? 0x15 : 0xE;
            _sucoaster_setTargetSpeed(this, 200.0f);
            _sucoaster_setState(this, n);
            break;
    }
}

s32 ch2dbaddy_handleCoasterStateEvent(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg2) {
        case 0:
            if (actor->unk70_10 == 0x13) {
                return 0;
            }
            switch (arg1) {
                case 2:
                case 3:
                    ch2dbaddy_setCoasterState(actor, 0x15);
                    return 0;
                case 4:
                    ch2dbaddy_setCoasterState(actor, 0x15);
                    return 0;
                case 5:
                case 8:
                case 9:
                case 0x12:
                    return 1;
                case 7:
                    _sucoaster_setState(actor, 8);
                    return 0;
            }
            break;
        case 2:
        case 7:
            ch2dbaddy_setCoasterState(actor, 0x15);
            return 0;
        case 3:
            actor->unk6C_0 = timer_secondsToTicks(2.0f);
            actor_setRandomIdealYaw(actor, actor->unk54, 70.0f, 120.0f);
            if (actor->unk70_10 == 8) {
                ch2dbaddy_setCoasterState(actor, 0x15);
            }
            return 0;
        case 4:
            if (actor->unk70_10 != 0x13) {
                return 1;
            }
            break;
        case 1:
        case 6:
            return 1;
        case 5:
            ch2dbaddy_setCoasterState(actor, 0xC);
            return 0;
        case 8:
            if (arg1 == 0x11) {
                actor_setAnimSmoothTransition(actor, 0);
            }
            return 1;
        case 9:
            if (actor->unk64_29) {
                _sucoaster_setState(actor, 2);
                return 0;
            }
            return 1;
    }
    return 0;
}

void ch2dbaddy_setCoasterState(Actor *this, s32 state) {
    Struct_ch2dbaddy_coaster *coaster = _sucoaster_getRouteData(this);

    switch (state) {
        case 0xC:
            actor_disableCollision(this);
            _sucoaster_setState(this, state);
            break;
        case 0x15:
            _sucoaster_setState(this, state);
            _sucoaster_setTargetSpeed(this, 200.0f);
            break;
        case 0x13:
            _sucoaster_setState(this, state);
            actor_disableCollision(this);
            if (!this->unk64_29) {
                ch2dbaddy_setCoasterModel(this);
                actor_setModelKeepAnimCtrl(this, coaster->unk6, 0);
            }
            this->unk64_16 = FALSE;
            break;
        case 0x14:
            _sucoaster_setState(this, state);
            this->unk64_16 = TRUE;
            this->unk64_20 = FALSE;
            actor_disableCollision(this);
            _subaddieaudioquick_playSound(this, this->position, D_80800AE4_ch2dbaddy);
            break;
    }
}

void ch2dbaddy_playStateSound(Actor *arg0) {
    _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80800AF4_ch2dbaddy, 0.1f);
}

void ch2dbaddy_setCoasterModel(Actor *actor) {
    Struct_ch2dbaddy_coaster *data = _sucoaster_getRouteData(actor);

    data->unk6 = D_80800B00_ch2dbaddy[rand_iBounded(0, 3)];
}
