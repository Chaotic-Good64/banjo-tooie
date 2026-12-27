#include "common.h"
#include "gameflags.h"

extern ActorData D_80800648_chloggo;
ActorData* chloggo_actor435_getActorData()
{
    return &D_80800648_chloggo;
}
extern ActorData D_80800690_chloggo;
ActorData* chloggo_actor436_getActorData()
{
    return &D_80800690_chloggo;
}

void chloggo_init(s32 arg0) {
    ml_vec3s_to_vec3f(arg0 + 0x18, _nodeprop_findByActorIdAndActorPosition(0x201, arg0));
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        func_80102424(arg0, 4);
        return;
    }
    if (collectable_isSpawned(0x10, 4) != 0) {
        actor_disableCollision(arg0);
        return;
    }
    actor_setCollision(arg0, flag_getValue(FLAG_169_UNK));
}

s32 character_getActionForTarget(s32, ActorMarker*);
u32 character_getActiveIndex(void);
void chloggo_launchPlayer(Actor *);
s32 _subaddiedialog_tryStartDialogSet(Actor *, f32 *, s32 *, s32 *, s32);
extern s32 D_808005E0_chloggo[];
extern s32 D_80800610_chloggo[];
extern s32 D_808006D8_chloggo;

s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, u32);
extern u32 D_808006F8_chloggo[];
extern u32 D_80800740_chloggo[];
extern u32 D_80800710_chloggo[];
extern u32 D_80800728_chloggo[];

void chloggo_updateAnimationSounds(Actor *);

void chloggo_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            chloggo_updateAnimationSounds(actor);
            if (collectable_isSpawned(0x10, 4)) {
                _subaddiedialog_tryStartDialogSet(actor, actor->position, &D_808006D8_chloggo, D_80800610_chloggo, 2);
            } else {
                _subaddiedialog_tryStartDialogSet(actor, actor->position, &D_808006D8_chloggo, D_808005E0_chloggo, 6);
            }
            break;
        case 2:
        case 4:
            chloggo_updateAnimationSounds(actor);
            break;
        case 3:
            if (character_getActionForTarget(character_getActiveIndex(), actor->marker) != 0xB) {
                chloggo_launchPlayer(actor);
            }
            break;
    }
    actor->unk94_30 = FALSE;
}

void collectable_spawnItem(u32, s32, f32*, u32, ActorMarker*);
void _capod_entrypoint_13(ActorMarker*, ActorMarker*, u32, u32); 
s32 actor_enableCollision(Actor*);
s32 character_getActionForTarget(s32, ActorMarker*);
u32 character_getActiveIndex(void);
void chloggo_launchPlayer(Actor *);
s32 _subaddiedialog_tryStartDialogSet(Actor *, f32 *, s32 *, s32 *, s32);
extern s32 D_808005E0_chloggo[];
extern s32 D_80800610_chloggo[];
extern s32 D_808006D8_chloggo;

s32 _subaddiedialog_findDialogOption(Actor *, s32, s32 *, s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _capod_entrypoint_14(void);
extern s32 D_808006E8_chloggo;

s32 chloggo_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    ActorMarker *marker;

    switch (arg1) {
        case 0x2E:
            switch (*(s16 *)&arg2) {
                case 0x1343:
                case 0x1380:
                    collectable_spawnItem(0x10, 4, actor->actorDataf, 1, 0);
                    _subaddieaudioquick_playSound(actor, actor->position, &D_808006E8_chloggo);
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(actor->marker, 0, 6, 0x2030);
                    break;
                case 0x1367:
                    _capod_entrypoint_14();
                    func_80102424(actor, 1);
                    break;
                default:
                    if (_subaddiedialog_findDialogOption(actor, *(s16 *)&arg2, D_808005E0_chloggo, 6) == 1) {
                        actor_enableCollision(actor);
                    }
                    func_80102424(actor, 1);
                    break;
            }
            break;
        case 0x3E:
            marker = (ActorMarker *)arg2;
            if (marker->unk18_16) {
                return 0;
            }
            if (character_getActionForTarget(marker->unk18_5, actor->marker) == 0xB && actor->unk70_10 != 3) {
                func_80102424(actor, 3);
            }
            break;
        case 0x40:
            chloggo_launchPlayer(actor);
            break;
        case 0xB:
            if (arg2 == 6) {
                _subaddiedialog_show(actor->marker, 0x1367, 6, actor->position, 0xAD);
            }
            return 3;
        case 0x91:
            actor->unk94_30 = TRUE;
            break;
        default:
            return 0;
    }
    return 1;
}

void ml_translateAngleDist(f32 *, f32, f32);
void chloggo_launchPlayer(Actor *arg0) {
    s32 sp28;
    s32 var_a1;
    f32 sp34;
    s32 temp_a1;
    s32 sp2C;
    temp_a1 = (s32)((u8 *)arg0 + 4);
    sp2C = character_getActiveIndex();
    sp28 = temp_a1;
    ml_vec3f_copy(&sp34, (f32 *)temp_a1);
    ml_translateAngleDist(&sp34, *(f32 *)((u8 *)arg0 + 0x48) - 40.0f, 200.0f);
    character_launchToPosition(sp2C, &sp34);
    if (character_includedInTransformMask(sp2C, 0x201) != 0) {
        var_a1 = 0x1343;
    } else {
        var_a1 = 0x1380;
    }
    _subaddiedialog_show(arg0->marker, var_a1, 6, (void *)sp28, 0xAD);
    func_80102424(arg0, 2);
    actor_disableCollision(arg0);
    _capod_entrypoint_13(arg0->marker, 0, 3, 0x30);
}

void chloggo_updateAnimationSounds(Actor *actor) {
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_808006F8_chloggo, 0x3DB851EC);
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800740_chloggo, 0x3E23D70A);
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800710_chloggo, 0x3E6147AE);
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800728_chloggo, 0x3F19999A);
}


void chloggo_removeDuringCutscene(s32 arg0) {
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        actor_mark_delete(arg0);
    }
}

void ml_translateAngleDist(f32 *, f32, f32);

s32 chloggo_updateEvent(Actor *this, s32 arg1, s32 arg2) {
    f32 v[3];

    switch (arg1) {
        case 0x40:
            ml_vec3f_copy(v, this->position);
            ml_translateAngleDist(v, *(f32 *)((u8 *)this + 0x48), -200.0f);
            _chexploder_queueAtPosition(this, v, 0xF);
            flag_setValueTrue(FLAG_181_UNK);
            break;
        case 0x90:
            _chexploder_setImpactSoundPreset((s32)actorList_getFromMarker(event_getPointerArg()), 1);
            break;
        default:
            return 0;
    }
    return 1;
}
