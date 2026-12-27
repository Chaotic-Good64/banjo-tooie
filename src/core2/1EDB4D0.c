#include "core2/1EDB4D0.h"
void* actor_getStateTable(Actor* arg0);
s32 actor_isStateAnimDifferent(Actor*, u32);

typedef struct {
    u16 unk0[4];
}UNK80102394;


typedef struct { f32 unk0; u16 unk4; u16 unk6; } Struct_80102394;
f32 anctrl_getDuration(AnimCtrl *);
void anctrl_setPreviousTimer(AnimCtrl *, f32);


s32 actor_setStateAnimation(Actor *actor, u32 index) {
    Struct_80102394 *list = actor_getStateTable(actor);
    AnimCtrl *anctrl;

    actor->unk70_10 = index;
    if (list == NULL) {
        return FALSE;
    }
    if (list[index].unk4 != 0) {
        anctrl = actor_getAnimCtrl(actor);
        if (anctrl == NULL) {
            anctrl = actor_newOwnAnimCtrl(actor);
            anctrl_reset(anctrl);
        }
        if (anctrl_getPlaybackType(anctrl) == 3) {
            anctrl_setPlaybackType(anctrl, 2);
        }
        anctrl_setIndex(anctrl, list[index].unk4);
        anctrl_setDuration(anctrl, list[index].unk0);
        anctrl_setDirection(anctrl, 1);
        return TRUE;
    }
    actor_freeAnimCtrl(actor);
    return TRUE;
}

// Sets how long the actor's current animation lasts (if it has one).
void actor_setAnimDuration(Actor *arg0, f32 arg1) {
    AnimCtrl *temp_v0;

    temp_v0 = actor_getAnimCtrl(arg0);
    if (temp_v0 != NULL) {
        anctrl_setDuration(temp_v0, arg1);
    }
}

f32 actor_getAnimDuration(Actor *actor) {
    AnimCtrl *anctrl = actor_getAnimCtrl(actor);

    if (anctrl != NULL) {
        return anctrl_getDuration(anctrl);
    }
    return 0.0f;
}

void actor_playAnimOnce(Actor *arg0) {
    AnimCtrl *temp_v0;

    temp_v0 = actor_getAnimCtrl(arg0);
    if (temp_v0 != NULL) {
        anctrl_setPlaybackType(temp_v0, 1);
    }
}

void actor_loopAnim(Actor *arg0) {
    AnimCtrl *temp_v0;

    temp_v0 = actor_getAnimCtrl(arg0);
    if (temp_v0 != NULL) {
        anctrl_setPlaybackType(temp_v0, 2);
    }
}


void func_80101DAC(Actor *arg0, s32 arg1) {
    AnimCtrl *temp_v0;

    temp_v0 = actor_getAnimCtrl(arg0);
    if (temp_v0 != NULL) {
        anctrl_setTransitionMode(temp_v0, arg1);
    }
}

// Has the actor's current animation finished? (FALSE if it has none.)
s32 actor_isAnimStopped(Actor *actor) {
    AnimCtrl *anctrl = actor_getAnimCtrl(actor);

    if (anctrl == NULL) {
        return 0;
    }
    return anctrl_isStopped(anctrl);
}

// Is the actor's animation at (or just past) this point in time?
s32 actor_isAnimAt(Actor *actor, f32 time) {
    AnimCtrl *anctrl = actor_getAnimCtrl(actor);

    if (anctrl == NULL) {
        return 0;
    }
    return anctrl_isAt(anctrl, time);
}

s32 actor_findReachedAnimTime(Actor *actor, f32 *times) {
    f32 *cursor = times;
    s32 index = 0;

    if (*cursor != -1.0f) {
        do {
            if (actor_isAnimAt(actor, *cursor)) {
                return index + 1;
            }
            index++;
            cursor++;
        } while (*cursor != -1.0f);
    }
    return 0;
}

void actor_setAnimTimer(Actor *actor, f32 arg1) {
    AnimCtrl *anctrl = actor_getAnimCtrl(actor);

    if (anctrl != NULL) {
        anctrl_setAnimTimer(anctrl, arg1);
        anctrl_setPreviousTimer(anctrl, arg1);
    }
}

// Where the actor's animation is right now (0.0 if it has none).
f32 actor_getAnimTimer(Actor *actor) {
    AnimCtrl *anctrl = actor_getAnimCtrl(actor);

    if (anctrl != NULL) {
        return anctrl_getAnimTimer(anctrl);
    }
    return 0.0f;
}

s32 actor_isStateAnimDifferent(Actor *actor, u32 index) {
    UNK80102394 *list = actor_getStateTable(actor);
    AnimCtrl *anctrl = actor_getAnimCtrl(actor);

    if (anctrl == NULL) {
        return 1;
    }
    if (list != NULL) {
        return anctrl_getIndex(anctrl) != list[index].unk0[2];
    }
    return 1;
}

void func_80101FDC(Actor* arg0, u32 arg1)
{
    s32 sp1C;
    AnimCtrl* temp_v0;

    sp1C = actor_isStateAnimDifferent(arg0, arg1);
    if (actor_setStateAnimation(arg0, arg1) != 0)
    {
        temp_v0 = actor_getAnimCtrl(arg0);
        if ((temp_v0 != NULL) && (sp1C != 0))
        {
            anctrl_start(temp_v0);
        }
    }
}

f32 actor_getStateDuration(Actor *actor, s32 i) {
    Struct_80102394 *list = (Struct_80102394 *)actor_getStateTable(actor);

    if (list == NULL) {
        return 0.0f;
    }
    return list[i].unk0;
}

void actor_setAnimTransitionDuration(Actor *arg0, f32 arg1) {
    AnimCtrl *temp_v0;

    temp_v0 = actor_getAnimCtrl(arg0);
    if (temp_v0 != NULL) {
        anctrl_setTransitionDuration(temp_v0, arg1);
    }
}

void actor_setDefaultAnimTransition(Actor *actor) {
    AnimCtrl *anctrl = actor_getAnimCtrl(actor);

    if (anctrl != NULL) {
        anctrl_setTransitionDuration(anctrl, 0.2f);
    }
}

// Turn smooth blending into the next animation on (arg == 1) or off.
void actor_setAnimSmoothTransition(Actor *actor, s32 arg1) {
    AnimCtrl *anctrl = actor_getAnimCtrl(actor);

    if (anctrl != NULL) {
        anctrl_setSmoothTransition(anctrl, arg1 == 1 ? TRUE : FALSE);
    }
}

s32 actor_trySetStateAtFrame(Actor *arg0, s32 arg1, s32 arg2, f32 arg3, s32 arg4) {
    if ((main_getFrameCountBits(arg1) == arg2) && (rand_percentChance(arg3) != 0)) {
        if (arg4 != -1) {
            func_80102424(arg0, arg4);
        }
        return 1;
    }
    return 0;
}

void actor_setAnimPaused(Actor *actor, s32 arg1) {
    if (arg1) {
        actor->unk74_27 = FALSE;
    } else {
        actor->unk74_27 = TRUE;
    }
}

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[2];
} Struct_1EDB4D0_21BC;

int actor_hasStateAnim(Actor *arg0, s32 arg1) {
    Struct_1EDB4D0_21BC *p = actor_getStateTable(arg0);

    return (p != NULL) && (p[arg1].unk4 != 0);
}


void actor_updateModelAnimation(Actor *arg0) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 *sp20;
    s32 sp1C;
    AnimCtrl *sp18;
    AnimCtrl *temp_v0;

    temp_v0 = actor_getAnimCtrl(arg0);
    sp18 = temp_v0;
    if (temp_v0 != NULL) {
        sp2C = marker_loadModel(arg0->marker);
        anctrl_updateAnimation(sp18);
        sp24 = func_8008B4D4(sp18);
        sp20 = modelRender_getAnimMtxList();
        sp1C = actor_getModelVtxList(arg0, sp2C);
        sp28 = modelbin_getVertexAnimationList(sp2C);
        animMtxList_build(sp20, modelbin_getSkeleton((void *) sp2C), sp24);
        _dbanim_updateVertices(sp28, sp1C, *sp20);
        if ((*(u8 *)((s8 *)(arg0) + 0x70)) & 1) {
            _dbanim_updateVertices(sp28, actor_getSecondaryVtxList(arg0, sp2C), *sp20);
        }
        func_800DF41C(0);
        modelRender_setAnimMtxList(0);
    }
}

// Which animation the actor is playing (0 if none).
s32 actor_getAnimIndex(Actor *actor) {
    AnimCtrl *anctrl = actor_getAnimCtrl(actor);

    if (anctrl != NULL) {
        return anctrl_getIndex(anctrl);
    }
    return 0;
}

s32 actor_isAnimTimerInRange(Actor *actor, f32 start, f32 end) {
    AnimCtrl *anctrl = actor_getAnimCtrl(actor);
    f32 timer;

    if (anctrl != NULL) {
        timer = anctrl_getAnimTimer(anctrl);
        return (start <= timer && timer <= end) ? TRUE : FALSE;
    }
    return FALSE;
}

void* actor_getStateTable(Actor* arg0)
{
    if (arg0->unk79_3)
    {
        event_sendToActor(arg0, 0x99, 0);
        return event_getPointerArg();
    }
    return actor_getActorData(arg0)->unk8;
}

u16 actor_getStateFlags(Actor *actor, s32 i) {
    Struct_80102394 *list = (Struct_80102394 *)actor_getStateTable(actor);

    if (list == NULL) {
        return 0;
    }
    return list[i].unk6;
}

void func_80102424(Actor* arg0, s32 arg1)
{
    UNK80102394* sp24;
    AnimCtrl* sp20;
    s32 var_a1;
    s32 sp18;

    sp24 = actor_getStateTable(arg0);
    sp20 = actor_getAnimCtrl(arg0);
    if ((sp20 != NULL) && (sp24 != NULL))
    {
        s32 test = sp24[arg1].unk0[3] & 0x200;
        anctrl_setSmoothTransition(sp20, test ? 0 : 1);
    }
    func_80101FDC(arg0, arg1);
    sp20 = actor_getAnimCtrl(arg0);
    if (sp20 != NULL)
    {
        sp18 = sp24[arg1].unk0[3];
        if (sp18 & 1)
        {
            anctrl_setPlaybackType(sp20, 2);

            anctrl_setTransitionMode(sp20, sp18 & 0x100 ? 0 : 1);
        }
        if (sp18 & 2)
        {
            anctrl_setPlaybackType(sp20, 1);
        }
        if (sp18 & 4)
        {
            anctrl_setPlaybackType(sp20, 3);
        }
        if (sp18 & 8)
        {
            anctrl_setDirection(sp20, 1);
        }
        if (sp18 & 0x10)
        {
            anctrl_setDirection(sp20, 0);
        }
        if (sp18 & 0x800)
        {

            if (rand_percentChance(0.5f) != 0)
            {
                var_a1 = 1;
            }
            else
            {
                var_a1 = 0;
            }
            anctrl_setDirection(sp20, var_a1);
        }
        if (sp18 & 0x40)
        {
            anctrl_setAnimTimer(sp20, 0.0f);
        }
        if (sp18 & 0x80)
        {
            anctrl_setAnimTimer(sp20, 0.999f);
        }
        if (sp18 & 0x400)
        {
            anctrl_setAnimTimer(sp20, rand_f());
        }
        actor_setAnimPaused(arg0, sp18 & 0x20 ? 1 : 0);
    }
}

s32 actor_getBoneOverrides(ActorMarker *marker, u32 arg1) {
    s32 result;
    s32 sp20;
    s16 sp1E;
    s16 id;

    id = marker->unk10;
    result = 0;
    if (id != 0 && arg1 != 0) {
        sp20 = animMtxList_getFromId(id);
        result = animMtxList_getBoneOverrides(sp20);
        if (result == 0) {
            sp1E = boneList_newHandle(arg1);
            animMtxList_setBoneOverrides(sp20, sp1E);
            result = boneList_getFromHandle(sp1E);
        }
        boneList_reset(result);
        boneList_setBlend(result, 1.0f);
    }
    return result;
}

void actor_setAnimDurationByDistance(Actor *actor, Struct_801026CC arg1, f32 distance) {
    f32 duration;

    if (cheat_isActive(8)) {
        distance *= 1.5f;
    }
    if (distance < 100.0f) {
        duration = arg1.base;
    } else {
        duration = arg1.base + (distance - 100.0f) * arg1.step;
    }
    if (duration < arg1.min) {
        duration = arg1.min;
    }
    actor_setAnimDuration(actor, duration);
}
