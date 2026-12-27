#include "common.h"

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
} Struct_chhillbilly_72;

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chhillbilly_72b;

typedef struct {
    s16 unk0;
    u8 unk2;
} Struct_chhillbilly_arg2;

typedef struct {
    u8 pad[0x2A];
    u8 hi : 2;
    u8 b : 1;
    u8 lo : 5;
} BF_b2A_5;

void _sucoaster_updateMovement(Actor *, s32, f32);
void sucoaster_update(Actor *actor);
s32 _subaddieskeleton_getReferenceOrActorPosition(ActorMarker *, s32, f32[3]);
void ml_vec3f_to_vec3s(s16 dst[3], f32 src[3]);
void _sucoaster_setState(Actor *, s32);
f32 func_8010CD28(Actor *);
void func_80102BF8(Actor *, f32, f32, f32);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
s32 actor_isAnimStopped(Actor *);
void sucoaster_updateExpression(Actor *arg0);
s32 sucoaster_updateTarget(Actor *arg0);
s32 _subaddierouteDll_isUpdateFrame(Actor *);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
f32 func_80102D78(Actor *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
s32 timer_secondsToTicks(f32);
void actor_setRandomIdealYaw(Actor *, f32, f32, f32);
void actor_setAnimSmoothTransition(Actor*, s32);
s32 main_getFrameCountBits(s32);
s16 *_sucoaster_getRouteData(Actor *);
f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);
s32 _subaddiejoy_getButtonFrames(Actor*, s32);
void _sucoaster_setTargetSpeed(void **, f32);
s32 actor_disableCollision(Actor*);
s32 actor_setModelKeepAnimCtrl(Actor *, u16, u16);
s32 func_80103140(Actor *, u16, u16);
void actor_setCollisionScale(Actor *, f32);

s32 chhillbilly_isNearRoutePoint(Actor *actor);
void chhillbilly_spawnRouteParticle(Actor *actor);
s32 chhillbilly_isTargetReached(void *arg0);
s32 chhillbilly_isJoyTargetReached(Actor *actor);
void chhillbilly_handleCoasterEvent(Actor *this);
void chhillbilly_updateCoasterSpeed(Actor *this);
s32 chhillbilly_handleStateEvent(Actor *actor, s32 arg1, s32 arg2);
void chhillbilly_setState(void **arg0, s32 arg1);
void chhillbilly_spawnCoasterDust(Actor *actor);
void chhillbilly_setModel(Actor *this, s32 arg1, s32 arg2);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chhillbilly_Anim;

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
} Struct_chhillbilly_ActorData;

void chhillbilly_update(Actor *actor);
void func_80105834(Actor *);
void chhillbilly_drawCoasterActor(Actor *actor, GraphicsBuffers *buffers);
void _sucoaster_free(Actor *);
void *_sucoasterhit_getActorData();
void chhillbilly_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chhillbilly_eventHandler(Actor *actor, s32 arg1, s32 arg2);

s32 D_80800B40_chhillbilly[5] = { 0x00160001, 0x000E0001, 0x000D0001, 0x00100001, 0x00160001 };

s32 D_80800B54_chhillbilly[21] = {
    0x0000002A, 0x3FA00000, 0x002B0000, 0x0000001E, 0x3FA66666, 0x021C0000, 0x00000010, 0x3FA66666,
    0x020E0000, 0x0000001C, 0x3FA66666, 0x010E0000, 0x00000014, 0x3F99999A, 0x02180000, 0x00000006,
    0x3F99999A, 0x020A0000, 0x00000001, 0x3FC00000, 0x01120000,
};

Struct_chhillbilly_Anim D_80800BA8_chhillbilly[23] = {
    { 0.0f, 0, 0 },
    { 0.6f, 0x21D, 1 },
    { 0.6f, 0x21D, 1 },
    { 1.5f, 0x21A, 1 },
    { 1.0f, 0x21A, 1 },
    { 1.5f, 0x21A, 1 },
    { 1.5f, 0x21A, 1 },
    { 0.0f, 0, 0 },
    { 1.5f, 0x21A, 1 },
    { 1.2f, 0x3E1, 2 },
    { 1.5f, 0x21A, 1 },
    { 0.5f, 0x3E2, 2 },
    { 1.4f, 0x21B, 2 },
    { 1.4f, 0x21B, 132 },
    { 0.6f, 0x21D, 1 },
    { 1.5f, 0x21A, 32 },
    { 0.0f, 0, 0 },
    { 1.1f, 0x21C, 1 },
    { 1.5f, 0x21A, 1 },
    { 0.9f, 0x218, 2 },
    { 1.1f, 0x219, 2 },
    { 0.8f, 0x21A, 1 },
    { 1.1f, 0x21C, 1 },
};

Struct_chhillbilly_ActorData D_80800C60_chhillbilly = {
    /*0x0*/ 0x1A1,
    /*0x2*/ 0x150,
    /*0x4*/ 0x78A,
    /*0x6*/ 22,
    /*0x8*/ D_80800BA8_chhillbilly,
    /*0xC*/ chhillbilly_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chhillbilly_drawCoasterActor,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4305,
    /*0x26*/ 0x361,
    /*0x28*/ _sucoaster_free,
    /*0x2C*/ _sucoasterhit_getActorData,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chhillbilly_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8432,
    /*0x3E*/ 0x541D,
    /*0x40*/ chhillbilly_eventHandler,
    /*0x44*/ D_80800B40_chhillbilly,
};

s32 D_80800CA8_chhillbilly[3] = { 0x001304CF, 0x000D00F3, 0x010C0000 };

s32 D_80800CB4_chhillbilly[15] = {
    0x001D078A, 0x00270064, 0x00C800C8, 0x0190001B, 0xFCE0FD44, 0x00150000, 0x0066002B, 0x03000400,
    0x002CFF6A, 0x012CFF6A, 0x00960190, 0x00960007, 0x00030004, 0x00800016, 0x01820000,
};

s32 D_80800CF0_chhillbilly[16] = {
    0x001D06A4, 0x00161182, 0x001BFDA8, 0xFDA80027, 0xFDA8FDA8, 0x02580258, 0x002D0096, 0x00C80022,
    0x000C0019, 0x00000000, 0x002B0099, 0x00CC0015, 0x000000B3, 0x000B0032, 0x003CFFF6, 0xFFEC0000,
};

ActorData* chhillbilly_getActorData()
{
    return &D_80800C60_chhillbilly;
}

void chhillbilly_init(Actor *actor) {
    s16 *data;

    if (_sucoaster_init(actor, 12)) {
        data = _sucoaster_getRouteData(actor);
        ml_vec3f_to_vec3s(data + 3, actor->position);
        ml_vec3f_to_vec3s(data, actor->position);
    }
}

void chhillbilly_update(Actor *actor) {
    f32 jointPosition[3];
    f32 target[3];

    _sucoaster_update(actor);
    if (actor->unk7A_2) {
        return;
    }
    _subaddieskeleton_getReferenceOrActorPosition(actor->marker, 4, jointPosition);
    ml_vec3f_to_vec3s(_sucoaster_getRouteData(actor), jointPosition);
    switch (actor->unk70_10) {
        case 2:
        case 3:
        case 8:
            if (chhillbilly_isJoyTargetReached(actor)) {
                _sucoaster_setState(actor, 0x14);
                actor->actorDataf[3] = 0.0f;
            }
            break;
        case 0x13:
            chhillbilly_spawnCoasterDust(actor);
            actor->unk54 = func_8010CD28(actor);
            func_80102BF8(actor, 0.2f, 60.0f, 300.0f);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800CA8_chhillbilly, 0.2f);
            if (actor_isAnimStopped(actor)) {
                _sucoaster_setState(actor, actor->unk74_24 ? 0x12 : (actor->unk64_29 ? 2 : 8));
            }
            break;
        case 0x14:
            _sucoaster_updateExpression(actor);
            if (actor_isAnimStopped(actor)) {
                chhillbilly_setModel(actor, 0x78A, 0);
                _sucoaster_setState(actor, 0x16);
            }
            break;
        case 0x15:
            _sucoaster_updateExpression(actor);
            if (!_sucoaster_updateTarget(actor)) {
                if (chhillbilly_isNearRoutePoint(actor)) {
                    _sucoaster_setState(actor, 0x14);
                    actor->actorDataf[3] = 0.0f;
                    break;
                }
                if (_subaddierouteDll_isUpdateFrame(actor)) {
                    ml_vec3s_to_vec3f(target, _sucoaster_getRouteData(actor) + 3);
                    actor->unk54 = func_80102D78(actor, target);
                }
            }
            _sucoaster_updateMovement(actor, 0x5802, 30.0f);
            break;
        case 0x16:
            if (chhillbilly_isTargetReached(actor)) {
                chhillbilly_setModel(actor, 0x789, 0);
                _sucoaster_setState(actor, 0x13);
            }
            break;
    }
}

void chhillbilly_drawCoasterActor(Actor *actor, GraphicsBuffers *buffers) {
    modelRender_setAppendageVisibility(3, actor->marker->unk28_13 ? 0 : 1);
    _sucoaster_draw(actor, buffers);
}

s32 chhillbilly_isNearRoutePoint(Actor *actor) {
    f32 pos[3];

    ml_vec3s_to_vec3f(pos, _sucoaster_getRouteData(actor) + 3);
    return ml_get_dist_sq_horiz_vec3f(actor->position, pos) < 10000.0f;
}

void chhillbilly_spawnRouteParticle(Actor *actor) {
    f32 position[3];

    if (actor->unk70_10 == 0x16) {
        ml_vec3f_copy(position, actor->position);
    } else {
        ml_vec3s_to_vec3f(position, _sucoaster_getRouteData(actor));
    }
    particleEmitter_spawnFromCommands(position, NULL, actor->scale, 1, D_80800CB4_chhillbilly);
}

s32 chhillbilly_isTargetReached(void *arg0) {
    if (((BF_w64_29 *)(arg0))->b) {
        return _subaddiejoy_getButtonFrames(arg0, 0) == 1;
    }
    if (((Actor *)(arg0))->unk74_24) {
        return 1;
    }
    return _sucoaster_updateTarget() == 1;
}

s32 chhillbilly_isJoyTargetReached(Actor *actor) {
    if (actor->unk64_29) {
        return _subaddiejoy_getButtonFrames(actor, 0) == 1;
    }
    return 0;
}

void chhillbilly_handleCoasterEvent(Actor *this) {
    switch (((Struct_chhillbilly_72 *)this)->unk72_10) {
        case 0x15:
            _sucoaster_setState(this, 3);
            break;
        case 0x16:
            chhillbilly_setModel(this, 0x789, 0);
            _sucoaster_setState(this, 0x13);
            break;
    }
}

void chhillbilly_updateCoasterSpeed(Actor *this) {
    s32 n;

    switch (((Struct_chhillbilly_72b *)this)->unk72_10) {
        case 2:
        case 3:
        case 8:
            n = _subaddieDll_updateSurfaceRegion(this) ? 0x15 : 0xE;
            _sucoaster_setTargetSpeed((void **)this, 200.0f);
            _sucoaster_setState(this, n);
            break;
    }
}

s32 chhillbilly_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    s32 ret;
    s32 temp;

    switch (arg1) {
    case 1:
    case 2:
        ret = _sucoaster_eventHandler(actor, arg1, arg2);
        if (!actor->unk7A_2) {
            if (actor->unk64_29) {
                chhillbilly_handleCoasterEvent(actor);
            } else {
                chhillbilly_updateCoasterSpeed(actor);
            }
            return 1;
        }
        break;
    case 0x42:
        ret = chhillbilly_handleStateEvent(actor, ((Struct_chhillbilly_arg2 *)&arg2)->unk0, ((Struct_chhillbilly_arg2 *)&arg2)->unk2);
        break;
    case 0x8F:
        temp = arg2;
        if (temp == 0 || temp == 4) {
            chhillbilly_setModel(actor, 0x78A, 0);
            actor->marker->unk28_13 = FALSE;
        }
        ret = 1;
        break;
    case 0x95:
        chhillbilly_setModel(actor, (actor->unk70_10 == 0x16 || actor->unk70_10 == 0x10) ? 0x78A : 0x789, 1);
        ret = _sucoaster_eventHandler(actor, arg1, arg2);
        break;
    case 0x38:
        event_setPointerArg(D_80800B54_chhillbilly);
        return 7;
    default:
        ret = _sucoaster_eventHandler(actor, arg1, arg2);
        break;
    }
    return ret;
}

s32 chhillbilly_handleStateEvent(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg2) {
        case 0:
            if (actor->unk70_10 == 0x16) {
                return 0;
            }
            switch (arg1) {
                case 2:
                case 3:
                    chhillbilly_setState(actor, (actor->marker->unk14 == 0x78A) ? 0x16 : 0x15);
                    return 0;
                case 4:
                    chhillbilly_setState(actor, 0x15);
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
            chhillbilly_setState(actor, 0x15);
            return 0;
        case 3:
            actor->unk6C_0 = timer_secondsToTicks(2.0f);
            actor_setRandomIdealYaw(actor, actor->unk54, 70.0f, 120.0f);
            if (actor->unk70_10 == 8) {
                chhillbilly_setState(actor, 0x15);
            }
            return 0;
        case 4:
            if (actor->marker->unk14 == 0x789) {
                return 1;
            }
            break;
        case 1:
        case 6:
            return 1;
        case 5:
            chhillbilly_setState(actor, 0xC);
            return 0;
        case 8:
            if (arg1 == 0x11) {
                chhillbilly_setModel(actor, 0x78A, 0);
                actor_setAnimSmoothTransition(actor, 0);
            }
            actor->marker->unk28_13 = FALSE;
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

void chhillbilly_setState(void **arg0, s32 arg1) {
    void *temp_v0;

    switch (arg1) {                                 /* irregular */
    case 12:
        chhillbilly_spawnRouteParticle(arg0);
        chhillbilly_setModel(arg0, 0x789, 0);
        actor_disableCollision(arg0);
        _sucoaster_setState(arg0, 0xC);
        temp_v0 = *arg0;
        ((BF_b2A_5 *)(temp_v0))->b = 1;
        return;
    case 21:
        _sucoaster_setState(arg0, 0x15);
        _sucoaster_setTargetSpeed(arg0, 200.0f);
        return;
    case 22:
        _sucoaster_setState(arg0, 0x16);
        return;
    }
}

void chhillbilly_spawnCoasterDust(Actor *actor) {
    f32 above[3];
    f32 position[3];

    if (actor->unk7C_12 && !main_getFrameCountBits(1)) {
        ml_vec3s_to_vec3f(position, _sucoaster_getRouteData(actor));
        ml_vec3f_copy(above, position);
        above[1] -= 20.0f;
        particleEmitter_spawnFromCommands(position, above, 1.0f, 3, D_80800CF0_chhillbilly);
    }
}

void chhillbilly_setModel(Actor *this, s32 arg1, s32 arg2) {
    if (arg2) {
        actor_setModelKeepAnimCtrl(this, arg1, *(u16 *)((u8 *)this->marker + 0x16));
    } else {
        func_80103140(this, arg1, *(u16 *)((u8 *)this->marker + 0x16));
    }
    switch (arg1) {
        case 0x789:
            actor_setCollisionScale(this, 0.75f);
            break;
        case 0x78A:
            actor_setCollisionScale(this, 1.0f);
            break;
    }
}
