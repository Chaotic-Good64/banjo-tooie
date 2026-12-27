#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 (*unk4)(s32);
} Struct_chweather_410;

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chweather_actor;

s32 chweather_isActive(s32 arg0);
s32 chweather_isPlayerPastBackBoundary(s32 this);
s32 chweather_isPlayerPastFrontBoundary(s32 this);
s32 chweather_isPlayerPastEastBoundary(s32 this);
void chweather_updateState(Actor *);
void chweather_setState(Actor *, s32);
void func_8010A730(Actor *, GraphicsBuffers *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chweather_eventHandler(s32 arg0, s32 arg1, s32 arg2);
void chweather_actor20A_update(void);
void chweather_actor20B_update(void);

Struct_chweather_410 D_80800410_chweather[6] = {
    { 3, 1, chweather_isActive },
    { 3, 0, chweather_isPlayerPastBackBoundary },
    { 4, 1, chweather_isActive },
    { 4, 0, chweather_isPlayerPastFrontBoundary },
    { 5, 1, chweather_isActive },
    { 5, 0, chweather_isPlayerPastEastBoundary },
};

ActorData D_80800440_chweather = {
    /*0x0*/ 0x1C1,
    /*0x2*/ 0x204,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chweather_updateState,
    /*0x10*/ NULL,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x140,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chweather_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800488_chweather = {
    /*0x0*/ 0x1C1,
    /*0x2*/ 0x205,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chweather_updateState,
    /*0x10*/ NULL,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x140,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chweather_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808004D0_chweather = {
    /*0x0*/ 0x1C1,
    /*0x2*/ 0x206,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chweather_updateState,
    /*0x10*/ NULL,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x140,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chweather_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800518_chweather = {
    /*0x0*/ 0x1C1,
    /*0x2*/ 0x207,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chweather_updateState,
    /*0x10*/ NULL,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x140,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chweather_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800560_chweather = {
    /*0x0*/ 0x1C1,
    /*0x2*/ 0x208,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chweather_updateState,
    /*0x10*/ NULL,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x140,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chweather_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808005A8_chweather = {
    /*0x0*/ 0x1C1,
    /*0x2*/ 0x209,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chweather_updateState,
    /*0x10*/ NULL,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x140,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chweather_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808005F0_chweather = {
    /*0x0*/ 0x1C1,
    /*0x2*/ 0x20A,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chweather_actor20A_update,
    /*0x10*/ NULL,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chweather_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800638_chweather = {
    /*0x0*/ 0x1C1,
    /*0x2*/ 0x20B,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chweather_actor20B_update,
    /*0x10*/ NULL,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chweather_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chweather_isActive(s32 arg0) {
    return 1;
}

void player_getCachedCoords(f32 *);

s32 chweather_isPlayerPastBackBoundary(s32 this) {
    f32 plyr_pos[3];
    player_getCachedCoords(plyr_pos);
    return (plyr_pos[2] < -1700.0f);
}

s32 chweather_isPlayerPastFrontBoundary(s32 this) {
    f32 plyr_pos[3];
    player_getCachedCoords(plyr_pos);
    return (1700.0f < plyr_pos[2]);
}

s32 chweather_isPlayerPastEastBoundary(s32 this) {
    f32 plyr_pos[3];
    player_getCachedCoords(plyr_pos);
    return (1700.0f < plyr_pos[0]);
}

ActorData* chweather_actor204_getActorData()
{
    return &D_80800440_chweather;
}
ActorData* chweather_actor205_getActorData()
{
    return &D_80800488_chweather;
}
ActorData* chweather_actor206_getActorData()
{
    return &D_808004D0_chweather;
}
ActorData* chweather_actor207_getActorData()
{
    return &D_80800518_chweather;
}
ActorData* chweather_actor208_getActorData()
{
    return &D_80800560_chweather;
}
ActorData* chweather_actor209_getActorData()
{
    return &D_808005A8_chweather;
}
ActorData* chweather_actor20A_getActorData()
{
    return &D_808005F0_chweather;
}
ActorData* chweather_actor20B_getActorData()
{
    return &D_80800638_chweather;
}
void _fxrain_setIntensity(s32, f32, f32, f32, f32);

void chweather_setState(Actor *actor, s32 arg1) {
    s32 rain;
    Struct_chweather_410 *sp20;

    if (arg1 == 3) {
        _fxleaves_start(graphics_getLeafEmitter());
    }
    if (actor->unk70_10 == 3) {
        _fxleaves_stop(graphics_getLeafEmitter());
    }
    if (arg1 == 4) {
        rain = graphics_getRainEmitter();
        sp20 = D_80800410_chweather;
        sp20 += actor->unk6C_9 - 0x204;
        _fxrain_start(rain);
        if (sp20->unk2) {
            _fxrain_setIntensity(rain, 5.0f, 30.0f, 5.0f, 30.0f);
        }
    }
    if (actor->unk70_10 == 4) {
        _fxrain_stop(graphics_getRainEmitter());
    }
    if (arg1 == 5) {
        graphics_initWeather();
        weather_startSpawning();
    }
    if (actor->unk70_10 == 5) {
        graphics_initWeather();
        weather_stopSpawning();
    }
    actor->unk70_10 = arg1;
}

void chweather_updateState(Actor *actor) {
    Struct_chweather_410 *entry = (Struct_chweather_410 *)((u8 *)D_80800410_chweather + ((actor->unk6C_9 - 0x204) << 3));
    Struct_chweather_actor *weatherActor = (Struct_chweather_actor *)actor;

    if (weatherActor->unk72_10 == 2) {
        if (entry->unk4((s32)actor)) {
            chweather_setState(actor, entry->unk0);
        }
    }
    if (weatherActor->unk72_10 != 2 && !entry->unk4((s32)actor)) {
        chweather_setState(actor, 2);
    }
}

void chweather_actor20A_update(void) {
    if (actor_isWithinActiveRegion() != 0) {
        graphics_startWeather();
    }
}

void chweather_actor20B_update(void) {
    if (actor_isWithinActiveRegion() != 0) {
        graphics_resetWeather();
    }
}

s32 chweather_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        chweather_setState(arg0, 2);
        return 1;
    }
    return 0;
}
