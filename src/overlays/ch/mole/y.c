#include "common.h"

typedef struct {
    f32 unk0[4];
} Struct_chmoley_times;

void modelRender_setAppendageVisibility(s32, s32);
void *actor_getAdditionalMem(Actor *, u32);
Actor *actorList_getFromMarker(ActorMarker *);
ActorMarker *_chmolehill_getMoleMarker(Actor *);
void _chmolehill_setState(Actor *, s32);
void _chmolehill_setLinkedMoleState(Actor *, s32);
s32 event_sendToActorByMarker(ActorMarker *, s32, s32);
void _gcdialogcamera_setScaledView(f32 *, f32);
void _suexpression_update(void *, ActorMarker *, u32);
void *_suexpression_initActorData(Actor *, u32, s16);
void _suexpression_free(Actor *, u32);
void _suexpression_setGazeAngleLimits(void *, f32, f32);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
f32 actor_getAnimTimer(Actor *);
s32 actor_getAnimIndex(Actor *);
void *actor_getAnimCtrl(Actor *);
int rand_percentChance(f32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, s16 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s16 *);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, s16 *, f32);
s32 actor_findReachedAnimTime(Actor *, f32 *);
void func_80102424(Actor *, s32);
void comusic_fadeTrack(s32, s32, s32);
void comusic_stopTrackWhenSilent(s32);

s32 chmoley_isAnimationFinished(Actor *this);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chmoley_Anim;

void chmoley_update(Actor *actor);
void func_80105834(Actor *);
void chmoley_draw(Actor *actor, s32 arg1);
void chmoley_free(Actor* arg0);
void chmoley_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chmoley_eventHandler(Actor *actor, s32 arg1, s32 arg2);

s16 D_80800A90_chmoley[12] = {
    0x0013, 0x0614, 0x000D, 0x0173, 0x018C, 0x0016, 0x6D60, 0x0001,
    0x01F4, 0x09C4, 0x0000, 0x0000,
};

s16 D_80800AA8_chmoley[12] = {
    0x0013, 0x05A4, 0x000D, 0x0173, 0x018C, 0x0016, 0x3A98, 0x0001,
    0x01F4, 0x09C4, 0x0000, 0x0000,
};

s16 D_80800AC0_chmoley[12] = {
    0x0013, 0x0449, 0x000D, 0x0166, 0x018C, 0x0016, 0x1F40, 0x0001,
    0x01F4, 0x09C4, 0x0000, 0x0000,
};

s16 D_80800AD8_chmoley[12] = {
    0x0013, 0x0449, 0x000D, 0x0159, 0x0180, 0x0016, 0x1F40, 0x0001,
    0x01F4, 0x09C4, 0x0000, 0x0000,
};

s16 D_80800AF0_chmoley[12] = {
    0x0013, 0x0402, 0x000D, 0x00F3, 0x010C, 0x0016, 0x5DC0, 0x0001,
    0x01F4, 0x09C4, 0x0000, 0x0000,
};

s16 D_80800B08_chmoley[12] = {
    0x0013, 0x062D, 0x000D, 0x00F3, 0x010C, 0x0016, 0x55F0, 0x0001,
    0x01F4, 0x09C4, 0x0000, 0x0000,
};

s16 D_80800B20_chmoley[12] = {
    0x0013, 0x062E, 0x000D, 0x00F3, 0x010C, 0x0016, 0x55F0, 0x0001,
    0x01F4, 0x09C4, 0x0000, 0x0000,
};

s16 D_80800B38_chmoley[10] = {
    0x0013, 0x0653, 0x0016, 0x6D60, 0x0001, 0x01F4, 0x09C4, 0x0020,
    0x0000, 0x0000,
};

s16 D_80800B4C_chmoley[10] = {
    0x0013, 0x0679, 0x000A, 0x0133, 0x0016, 0x4650, 0x0001, 0x05DC,
    0x09C4, 0x0000,
};

Struct_chmoley_Anim D_80800B60_chmoley[14] = {
    { 0.0f, 0, 0 },
    { 1.7f, 0x2BE, 68 },
    { 1.7f, 0x2BE, 2 },
    { 1.6f, 0x2C1, 2 },
    { 4.7f, 0x2BF, 2 },
    { 0.7f, 0x2BC, 1 },
    { 1.3f, 0x2BB, 2 },
    { 0.8f, 0x2C2, 2 },
    { 0.9f, 0x2C3, 2 },
    { 4.0f, 0x2C4, 1 },
    { 9.5f, 0x2C8, 1 },
    { 6.0f, 0x2C9, 2 },
    { 4.0f, 0x2C4, 1 },
    { 9.5f, 0x2C8, 513 },
};

f32 D_80800BD0_chmoley[4] = { 150.0f, 65.0f, 65.0f, 25.0f };
Struct_chmoley_times D_80800BE0_chmoley = { { 0.6999f, 0.7399f, 0.7699f, -1.0f } };
Struct_chmoley_times D_80800BF0_chmoley = { { 0.8799f, 0.8999f, 0.9175f, -1.0f } };
Struct_chmoley_times D_80800C00_chmoley = { { 0.1899f, 0.2399f, 0.2699f, -1.0f } };

ActorData D_80800C10_chmoley = {
    /*0x0*/ 0xB7,
    /*0x2*/ 0x18F,
    /*0x4*/ 0x7D6,
    /*0x6*/ 1,
    /*0x8*/ D_80800B60_chmoley,
    /*0xC*/ chmoley_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chmoley_draw,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x14C,
    /*0x28*/ chmoley_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmoley_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ chmoley_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chmoley_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    if (actor->unk64_17) {
        return 0;
    }
    switch (arg1) {
        case 0x2E:
        case 0x2F:
        case 0x30:
            return event_sendToActorByMarker(_chmolehill_getMoleMarker(actorList_getFromMarker(actor->unk3C)), arg1, arg2);
        case 0x52:
            _gcdialogcamera_setScaledView(D_80800BD0_chmoley, 1.0f);
            break;
        default:
            return 0;
    }
    return 1;
}

void chmoley_draw(Actor *actor, s32 arg1) {
    if (actor->unk64_20) {
        modelRender_setAppendageVisibility(3, 1);
        modelRender_setAppendageVisibility(5, 0);
    } else {
        modelRender_setAppendageVisibility(3, 0);
        modelRender_setAppendageVisibility(5, 1);
    }
    if (actor->unk64_19) {
        modelRender_setAppendageVisibility(4, 1);
        modelRender_setAppendageVisibility(6, 0);
        modelRender_setAppendageVisibility(7, 1);
    } else {
        modelRender_setAppendageVisibility(4, 0);
        modelRender_setAppendageVisibility(6, 1);
        modelRender_setAppendageVisibility(7, 0);
    }
    modelRender_setAppendageVisibility(8, 0);
    func_80101870(actor, arg1);
}

s32 chmoley_isAnimationFinished(Actor *this) {
    if (actor_getAnimCtrl(this) == NULL) {
        return TRUE;
    }
    switch (actor_getAnimIndex(this)) {
        case 0x2BC:
        case 0x2C8:
            return TRUE;
        case 0x2BF:
            if (actor_isAnimAt(this, 0.0909f)) {
                this->unk64_19 = TRUE;
            } else if (actor_isAnimAt(this, 0.8295f)) {
                this->unk64_19 = FALSE;
            }
            if (actor_isAnimStopped(this)) {
                return TRUE;
            }
            break;
        default:
            if (actor_isAnimAt(this, 0.999f)) {
                return TRUE;
            }
            break;
    }
    return FALSE;
}

void chmoley_update(Actor *actor) {
    _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
    switch (actor->unk79_4) {
        case 0:
        case 1:
        case 3:
        case 4:
            break;
        case 2:
            if (chmoley_isAnimationFinished(actor)) {
                _chmolehill_setState(actor, 0);
                _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 6);
            }
            break;
        case 5:
            if (chmoley_isAnimationFinished(actor)) {
                _chmolehill_setState(actor, 0);
                _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 5);
            }
            break;
        case 6:
            if (chmoley_isAnimationFinished(actor)) {
                _chmolehill_setState(actor, 0);
                _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 10);
            }
            break;
    }
    switch (actor->unk70_10) {
        case 2:
            if (actor_isAnimAt(actor, 0.583f)) {
                actor->unk64_20 = TRUE;
            } else if (actor_isAnimAt(actor, 0.931f)) {
                actor->unk64_20 = FALSE;
            }
            if (actor_isAnimStopped(actor)) {
                _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 10);
            }
            break;
        case 7:
            if (actor_isAnimStopped(actor)) {
                _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 9);
            }
            break;
        case 8:
            if (actor_isAnimStopped(actor)) {
                _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 1);
            }
            break;
        case 6:
            if (actor_isAnimAt(actor, 0)) {
                _subaddiedialog_show(actor->marker, 0xDBD, 4, actor->position, 0x6F);
            } else if (actor_isAnimStopped(actor)) {
                if (rand_percentChance(0.099990845f)) {
                    _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 11);
                } else {
                    _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 3);
                }
            }
            break;
        case 3:
            if (actor_isAnimStopped(actor)) {
                _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 1);
            }
            break;
        case 11:
            if (actor_isAnimAt(actor, 0.0921f)) {
                actor->unk64_20 = TRUE;
            } else if (actor_isAnimStopped(actor)) {
                actor->unk64_20 = FALSE;
                _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 1);
            }
            break;
        case 10:
            if (actor_isAnimAt(actor, 0.999f) && rand_percentChance(0.25f)) {
                _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 4);
            }
            break;
        case 4:
            if (actor_isAnimAt(actor, 0.0909f)) {
                actor->unk64_19 = TRUE;
            } else if (actor_isAnimAt(actor, 0.8295f)) {
                actor->unk64_19 = FALSE;
            } else if (actor_isAnimAt(actor, 0.999f)) {
                _chmolehill_setLinkedMoleState(actorList_getFromMarker(actor->unk3C), 10);
            }
            break;
    }
    if (actor_getAnimCtrl(actor) != NULL) {
        switch (actor_getAnimIndex(actor)) {
            case 0x2C9: {
                f32 timer;

                timer = actor_getAnimTimer(actor);
                if (timer >= 0.6f && timer <= 0.7f) {
                    _subaddieaudioloop_update(actor, actor->position, 1, D_80800B4C_chmoley);
                }
                _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800A90_chmoley, 0.16f);
                _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800AA8_chmoley, 0.3f);
                break;
            }
            case 0x2C8: {
                Struct_chmoley_times times0 = D_80800BE0_chmoley;
                Struct_chmoley_times times1 = D_80800BF0_chmoley;
                Struct_chmoley_times times2 = D_80800C00_chmoley;

                if (actor_findReachedAnimTime(actor, times0.unk0)) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_80800AC0_chmoley);
                } else if (actor_findReachedAnimTime(actor, times1.unk0)) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_80800AD8_chmoley);
                } else if (actor_findReachedAnimTime(actor, times2.unk0)) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_80800AF0_chmoley);
                }
                break;
            }
            case 0x2BC:
                if (actor_isAnimAt(actor, 0.24f)) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_80800B08_chmoley);
                }
                if (actor_isAnimAt(actor, 0.74f)) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_80800B20_chmoley);
                }
                break;
            case 0x2BF:
            case 0x2C4:
                break;
            case 0x2BB:
                if (actor_isAnimAt(actor, 0.26f)) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_80800B38_chmoley);
                }
                break;
        }
    }
}

void chmoley_free(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}

void chmoley_init(Actor *actor) {
    actor->scale = 0.5f;
    _suexpression_initActorData(actor, 1, 0x6F);
    _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 0.0f, 0.0f);
}

void chmoley_setHoleType(Actor *actor, s32 arg1) {
    actor->unk79_4 = arg1;
}

void chmoley_setState(Actor *actor, s32 state) {
    if (actor->unk70_10 == state) {
        return;
    }
    if (actor->unk70_10 == 5) {
        comusic_fadeTrack(0x3A, 0, 0x7D0);
        comusic_stopTrackWhenSilent(0x3A);
    }
    func_80102424(actor, state);
    switch (actor->unk70_10) {
        default:
            actor->unk64_16 = TRUE;
            break;
        case 5:
            comusic_fadeTrack(0x3A, -1, 0x7D0);
            break;
        case 1:
            actor->unk64_16 = FALSE;
            break;
    }
}

ActorData* chmoley_getActorData()
{
    return &D_80800C10_chmoley;
}
