#include "common.h"

void chchompaslunch_drawAppendages(Actor *);

extern ActorData D_808003E0_chchompaslunch;
ActorData* chchompaslunch_getActorData()
{
    return &D_808003E0_chchompaslunch;
}
void chchompaslunch_init(Actor *actor) {
    if (!_glcutDll_isSpecialCutsceneActive()) {
        actor_mark_delete(actor);
    }
    actor->unk58 = 8.0f;
    actor->unk6C_0 = rand_iBounded(0, 3);
}

void chchompaslunch_updateEatingSounds(Actor *);
void chchompaslunch_updateSound(s32);

void chchompaslunch_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            chchompaslunch_updateEatingSounds(actor);
            if (timer_reachedZero(&actor->unk58)) {
                func_80102424(actor, 2);
            }
            break;
        case 2:
            chchompaslunch_updateSound((s32)actor);
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 3);
            }
            break;
        case 3:
            actor_playFootstep(actor, 0);
            break;
    }
}

s32 chchompaslunch_eventHandler(Actor *actor, ActorEventId event, volatile s32 arg2) {
    switch (event) {
    case 0x1F:
        chchompaslunch_drawAppendages(actor);
        break;
    case 0xBC:
        actor_mark_delete(actor);
        break;
    default:
        return 0;
    }
    return 1;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct_chchompaslunch_428;

extern Struct_chchompaslunch_428 D_80800428_chchompaslunch[];

void chchompaslunch_drawAppendages(Actor *this) {
    actor_preDraw(this);
    modelRender_setAppendageVisibility(4, D_80800428_chchompaslunch[this->unk6C_0].unk0);
    modelRender_setAppendageVisibility(5, D_80800428_chchompaslunch[this->unk6C_0].unk2);
    modelRender_setAppendageVisibility(6, D_80800428_chchompaslunch[this->unk6C_0].unk4);
    modelRender_setAppendageVisibility(7, 0);
    modelRender_setAppendageVisibility(8, D_80800428_chchompaslunch[this->unk6C_0].unk6);
}

extern f32 D_80800468_chchompaslunch[];
extern f32 D_80800478_chchompaslunch[];
extern s16 D_80800488_chchompaslunch[];
extern s16 D_80800490_chchompaslunch[];
extern s16 D_80800498_chchompaslunch;
extern u32 D_8080044C_chchompaslunch;
extern u32 D_80800458_chchompaslunch;
f32 rand_fBounded(f32, f32);
s32 actor_isAnimAt(Actor *, f32);
void sfxsource_setSfxId(u8 id, s32);
void sfxsource_setVolume(u8 id, s32);
void sfxsource_setPitch(u8 id, f32);
void sfxsource_play(u8 id);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
s32 _subaddieaudioquick_playAtAnimTimes(Actor *, f32 *, u32 *, u32 *);

void chchompaslunch_updateEatingSounds(Actor *this) {
    s32 i;

    if (this->unk5F == 0) {
        this->unk5F = sfxsource_playSoundList(0, this->position, &D_80800498_chchompaslunch);
    }
    for (i = 0; i < 4; i++) {
        if (actor_isAnimAt(this, D_80800468_chchompaslunch[i])) {
            sfxsource_setSfxId(this->unk5F, D_80800488_chchompaslunch[i]);
            sfxsource_setPitch(this->unk5F, D_80800478_chchompaslunch[i] + rand_fBounded(-0.02f, 0.02f));
            sfxsource_setVolume(this->unk5F, D_80800490_chchompaslunch[i]);
            sfxsource_play(this->unk5F);
            break;
        }
    }
    if (this->unk6C_0 == 0) {
        _subaddieaudioquick_playAtAnimTimes(this, this->position, &D_8080044C_chchompaslunch, &D_80800458_chchompaslunch);
    }
}

void _subaddieaudioquick_playAtAnimTime(Actor*, f32*, u32*, f32);
extern s32 D_808004A4_chchompaslunch;

void chchompaslunch_updateSound(s32 arg0) {
    _subaddieaudioquick_playAtAnimTime(arg0, arg0 + 4, &D_808004A4_chchompaslunch, 0);
}
