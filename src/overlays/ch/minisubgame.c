#include "common.h"
#include "gameflags.h"

#define MAX_TARGETS 60

// Additional memory of the subgame actor: where the targets can appear
typedef struct {
    /* 0x000 */ f32 position[MAX_TARGETS][3];
    /* 0x2D0 */ u8 state[MAX_TARGETS]; // 0: free, 1: target there, 2: was hit
    /* 0x30C */ u8 subgame[0x18];      // used by su/subgame
} MiniSubgame;

// One row per kind of target
typedef struct {
    /* 0x0 */ u16 modelId;
    /* 0x2 */ s16 minRadius;
    /* 0x4 */ s16 maxRadius;
    /* 0x6 */ s16 minTime;
    /* 0x8 */ s16 maxTime;
    /* 0xA */ s16 bobHeight;
} TargetInfo;

// Argument of the events, two halves of one word
typedef struct {
    s16 unk0;
    s16 unk2;
} EventArg_chminisubgame;

extern Prop *B_80801590_chminisubgame[];

f32 func_80013970(f32);
s32 func_80090270(void);
s32 func_8009055C(s32, s32);
void func_80090708(s32);
s32 func_800B53A4(s32);
void func_800BA670(s32, s32);
s32 func_800BABB8(s32, f32[3], f32 *, f32, s32[]);
void func_800BF99C(s32, s32, s32);
void func_800C4AF0(f32 *, void *);
void func_800CE88C(s32, s32);
void func_800CE8D8(s32, f32, s32);
s32 func_800D2054(s32, s32, s32);
s32 func_800D211C(s32);
void func_800D24E8(s32, s32, s32);
void func_800D2770(s32, s32);
s32 func_800E1610(s32, f32, f32, f32 *);
s32 func_800F7A2C(s32, s32, f32 *);
void func_800FC6B0(s32);
void func_800FDC28(u32);
void func_80101FDC(Actor *, u32);
void func_80102424(Actor *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
f32 func_80102D78(Actor *, f32 *);
s32 func_80103140(Actor *, u32, u16);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void func_80108B04(Actor *, u32);
s32 func_8010C9B0(f32 *pos, s32 range);
s32 func_8010CC10(f32 *, f32);
void func_8010CCE0(void);
s32 func_8010CCEC(void);
void func_8010D600(f32 *);
s32 actor_disableCollision(Actor *);
void *actor_getAdditionalMem(Actor *, u32);
void actor_mark_delete(Actor *);
Actor *actorList_getFromMarker(ActorMarker *);
void activePlayer_getCoords(f32 *);
void camera_getCoords(f32[3]);
s32 collectable_isCollected(s32, s32);
s32 collectable_isSpawned(s32, s32);
void collectable_spawnItem(u32, s32, f32 *, u32, ActorMarker *);
s32 event_sendToActorByMarker(ActorMarker *, s32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 flag_getValue(GameFlag index);
void flag_setValueFalse(GameFlag);
void flag_setValueTrue(GameFlag);
s32 game_isReplayMinigame();
s32 meter_isEmpty(s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
f32 ml_vec3f_distance(f32[3], f32[3]);
void particleEmitter_emitN(s32, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
int rand_percentChance(f32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);
s32 timer_reachedZero_dupe(f32 *);
void _capod_entrypoint_19(f32[3]);
void _chscorepoints_queueSpawn(s32, s32, f32 *, s32);
s32 _gccubesearch_findPropsByActorId(s32, Prop **, s32);
void _gcfrontend_markEntryComplete(s32);
void _gcfrontend_resetCurrentAction();
void _gcfrontend_resetAction();
u32 _gcgoto_warpToMap(u32, u32);
void _nodeprop_getPosition(Prop *, f32[3]);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void _subaddiefade_startFadeIn(Actor *);
s32 _subaddiemulti_getPlayerIndex(ActorMarker *);
void _susubgame_init(Actor *, void *, s32);
s32 _susubgame_getState(Actor *, void *);
s32 _susubgame_handleDialogCamera(Actor *, void *, s32, u32);
void _susubgame_stopCameras(Actor *, void *);
void _susubgame_setPlayerViews(Actor *, void *, s32, s32, s32);
void _susubgame_switchPlayerToUcam(Actor *, void *, s32, s32, s32);
void _susubgame_disableMeter(s32);
s32 func_80800AAC_chminisubgame(Actor *this);
void func_80800BA8_chminisubgame(Actor *actor, s32 textId, s32 answer);
void func_808011DC_chminisubgame(Actor *actor, s32 arg1, s32 count);
void func_80801248_chminisubgame(Actor *this);

void func_808000C8_chminisubgame(Actor *actor);
void func_80102EC0(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void func_80800430_chminisubgame(Actor *actor);
void func_80800018_chminisubgame(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 func_80800484_chminisubgame(Actor *actor, s32 event, s32 arg2);
void func_80800EC8_chminisubgame(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
s32 func_80801058_chminisubgame(Actor *actor, s32 event, ActorMarker *arg2);

TargetInfo D_80801400_chminisubgame[3] = {
    { 0x76E, 200, 300, 70, 70, 50 },
    { 0x76F, 200, 300, 70, 70, 75 },
    { 0x770, 200, 300, 70, 70, 100 },
};

ActorData D_80801424_chminisubgame = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4AD,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_808000C8_chminisubgame,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ func_80800430_chminisubgame,
    /*0x2C*/ NULL,
    /*0x30*/ 0x324,
    /*0x32*/ 0,
    /*0x34*/ func_80800018_chminisubgame,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ func_80800484_chminisubgame,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080146C_chminisubgame = {
    /*0x0*/ 0x1C7,
    /*0x2*/ 0x4AE,
    /*0x4*/ 0x76E,
    /*0x6*/ 3,
    /*0x8*/ NULL,
    /*0xC*/ func_80800EC8_chminisubgame,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x104,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0,
    /*0x40*/ func_80801058_chminisubgame,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808014B4_chminisubgame[15] = {
    0x01130016, 0x10000015, 0x000000CC, 0x002B0133, 0x01990022, 0x01000100, 0x00660099, 0x000E000A,
    0x0014002D, 0x04B005DC, 0x001BFF9C, 0xFF380027, 0x00C800C8, 0x01900190, 0x00000000,
};

s32 D_808014F0_chminisubgame[17] = {
    0x0710001D, 0x09D60015, 0x00020099, 0x00161200, 0x000E00DC, 0x00F00026, 0x00000000, 0xFF9C0000,
    0x00000064, 0x00190001, 0x00010022, 0x01330199, 0x03330400, 0x002A000A, 0x000A0080, 0x008C000F,
    0x00000000,
};

s32 D_80801534_chminisubgame[17] = {
    0x0510001D, 0x09D60015, 0x00020099, 0x00161200, 0x000E003C, 0x00780026, 0x00000000, 0xFF9C0000,
    0x00000064, 0x00190000, 0x00000022, 0x01330199, 0x04000599, 0x002A0008, 0x00080066, 0x0066000F,
    0x00000000,
};

s32 D_80801578_chminisubgame[5] = { 0x00130413, 0x001B0018, 0x000103E8, 0x17700000, 0x00000000 };

ActorData* chminisubgame_entrypoint_0()
{
    return &D_80801424_chminisubgame;
}

ActorData* chminisubgame_entrypoint_1()
{
    return &D_8080146C_chminisubgame;
}

void func_80800018_chminisubgame(Actor *actor) {
    MiniSubgame *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    actor->actorData[6] = _gccubesearch_findPropsByActorId(0x1C0, B_80801590_chminisubgame, MAX_TARGETS);
    for (i = 0; i < (s32)actor->actorData[6]; i++) {
        _nodeprop_getPosition(B_80801590_chminisubgame[i], mem->position[i]);
    }
    _susubgame_init(actor, mem->subgame, 0);
    _susubgame_disableMeter(0);
}

void func_808000C8_chminisubgame(Actor *actor) {
    s32 textId;
    s32 textFlags;
    s32 music;
    s32 result;
    MiniSubgame *mem;
    s32 index;
    s32 kind;
    f32 chance;
    EventArg_chminisubgame spawn;

    switch (actor->unk70_10) {
        if (music) {}
        case 2:
            func_800D24E8(0xFC, actor->actorData[4], 0);
            if (meter_isEmpty(0)) {
                textFlags = 4;
                result = func_800D2054(0, 0x88, actor->actorData[4]);
                mem = actor_getAdditionalMem(actor, 0);
                func_800BF99C(0, 0x5AA, 1);
                func_80090708(2);
                _susubgame_setPlayerViews(actor, mem->subgame, 5, 1, 0);
                event_sendToActorsOfType(0x4AE, 0x3E, 0);
                if (game_isReplayMinigame()) {
                    if (result == 1) {
                        textId = 0x104A;
                        music = 0x16;
                    } else if (result == 0) {
                        textId = 0x104B;
                        music = 0x17;
                    } else {
                        textId = 0x104C;
                        music = 0x17;
                    }
                } else if (!collectable_isSpawned(0x1F, 1) && (s32)actor->actorData[4] >= 60) {
                    textId = 0x1030;
                    textFlags = 0x44;
                    music = 0x16;
                } else {
                    textFlags = 6;
                    if (!collectable_isSpawned(0x1F, 1)) {
                        switch (actor->actorData[4]) {
                            default:
                                textId = 0x1032;
                                music = 0x17;
                                break;
                            case 0:
                                textId = 0x1034;
                                music = 0x17;
                                break;
                            case 1:
                                textId = 0x1046;
                                music = 0x17;
                                break;
                        }
                    } else if (result == 1) {
                        textId = 0x1031;
                        music = 0x16;
                    } else {
                        textId = (actor->actorData[4] != 0) ? 0x1033 : 0x1034;
                        music = 0x17;
                    }
                }
                func_800FDC28(0);
                func_800FC6B0(music);
                _subaddiedialog_show(actor->marker, textId, textFlags, NULL, 0x22);
                func_80101FDC(actor, 3);
                break;
            }
            /* fallthrough */
        case 1:
            if ((s32)actor->actorData[5] < 15 && rand_percentChance(0.2f)) {
                index = func_80800AAC_chminisubgame(actor);
                kind = 0;
                chance = rand_f();
                if (chance < 0.1666666f) {
                    kind = 2;
                } else if (chance < 0.5f) {
                    kind = 1;
                }
                if (index != -1) {
                    spawn.unk0 = kind;
                    spawn.unk2 = index;
                    func_80108B04(actor, *(u32 *)&spawn);
                }
            }
            break;
        case 5:
            if (collectable_isCollected(0x1F, 1) && timer_reachedZero_dupe(&actor->actorDataf[0])) {
                MiniSubgame *mem2 = actor_getAdditionalMem(actor, 0);

                func_80090708(2);
                _susubgame_setPlayerViews(actor, mem2->subgame, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0xCEB, 0x46, NULL, 0x22);
                func_80101FDC(actor, 3);
            }
            break;
    }
}

void func_80800430_chminisubgame(Actor *actor) {
    MiniSubgame *mem = actor_getAdditionalMem(actor, 0);

    _susubgame_disableMeter(0);
    if (_susubgame_getState(actor, mem->subgame)) {
        _susubgame_stopCameras(actor, mem->subgame);
    }
}

s32 func_80800484_chminisubgame(Actor *actor, s32 event, s32 arg2) {
    MiniSubgame *mem;
    Actor *target;
    s32 index;
    s32 kind;
    f32 position[3];
    f32 camera[3];
    EventArg_chminisubgame spawn;

    mem = actor_getAdditionalMem(actor, 0);
    switch (event) {
        case 0x95:
            if (collectable_isSpawned(0x1F, 1) && !collectable_isCollected(0x1F, 1)) {
                func_80101FDC(actor, 5);
                actor->actorDataf[0] = 0.5f;
                break;
            }
            func_80090708(2);
            flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
            if (game_isReplayMinigame()) {
                _susubgame_setPlayerViews(actor, mem->subgame, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0x1049, 6, NULL, 0x22);
            } else if (flag_getValue(FLAG2_6E5_UNK)) {
                _susubgame_setPlayerViews(actor, mem->subgame, 5, 1, 0);
                _subaddiedialog_show(actor->marker, 0x102D, 6, NULL, 0x22);
            } else {
                _susubgame_switchPlayerToUcam(actor, mem->subgame, 5, 0x20, 0);
                _subaddiedialog_show(actor->marker, !collectable_isSpawned(0x1F, 1) ? 0x102C : 0x102D, 6, NULL, 0x22);
            }
            break;
        case 0x3D: // spawn a target, index -1 is the one shown during the explanation
            index = ((EventArg_chminisubgame *)&arg2)->unk2;
            kind = ((EventArg_chminisubgame *)&arg2)->unk0;
            if (index < 0) {
                ml_vec3f_copy(position, actor->position);
            } else {
                ml_vec3f_copy(position, mem->position[index]);
                mem->state[index] = 1;
                actor->actorData[5]++;
            }
            target = func_80108528(0x4AE, position, 0, &actor);
            target->unk3C = actor->marker;
            if (index >= 0) {
                camera_getCoords(camera);
                target->rotation[1] = func_80102D78(actor, camera);
            }
            target->unk6C_0 = kind;
            target->actorData[7] = index;
            func_80103140(target, D_80801400_chminisubgame[kind].modelId, 0);
            target->actorDataf[3] = rand_fBounded(D_80801400_chminisubgame[kind].minRadius, D_80801400_chminisubgame[kind].maxRadius);
            target->unk58 = target->actorDataf[5] = rand_fBounded(D_80801400_chminisubgame[kind].minTime, D_80801400_chminisubgame[kind].maxTime);
            target->actorDataf[6] = target->position[1];
            target->actorDataf[4] = 0.0f;
            target->unk50 = D_80801400_chminisubgame[kind].bobHeight;
            if (index < 0) {
                actor->unk3C = target->marker;
            }
            if (index >= 0 || target->unk6C_0 == 2) {
                _subaddiefade_startFadeIn(target);
            }
            return 1;
        case 0x2E:
            func_80800BA8_chminisubgame(actor, ((EventArg_chminisubgame *)&arg2)->unk0, ((EventArg_chminisubgame *)&arg2)->unk2);
            break;
        case 0x30:
            switch (((EventArg_chminisubgame *)&arg2)->unk0) {
                case 0x1032:
                    return actor->actorData[4];
                case 0x102C:
                    return 60;
                case 0x1033:
                case 0x104C:
                    if (((EventArg_chminisubgame *)&arg2)->unk2 == 0) {
                        return actor->actorData[4];
                    }
                    break;
            }
            return func_800D211C(0x88);
        case 0x2F:
            spawn.unk0 = ((EventArg_chminisubgame *)&arg2)->unk2 - 1;
            spawn.unk2 = -1;
            if (((EventArg_chminisubgame *)&arg2)->unk2 == 3) {
                _susubgame_switchPlayerToUcam(actor, mem->subgame, 9, 0xA0, 0);
            }
            func_80108B04(actor, *(u32 *)&spawn);
            if (actor->unk3C) {
                event_sendToActorByMarker(actor->unk3C, 0x3E, 0);
                actor->unk3C = NULL;
            }
            break;
        case 0xE:
            if (arg2 == 9 && actor->unk3C) {
                _capod_entrypoint_19(actorList_getFromMarker(actor->unk3C)->position);
            }
            return 3;
        case 0xB:
            if (arg2 == 1) {
                func_80090708(0);
                _susubgame_stopCameras(actor, mem->subgame);
                func_80101FDC(actor, 5);
                actor->actorDataf[0] = 0.5f;
                return 4;
            }
            return 3;
        case 0x57:
            return _susubgame_handleDialogCamera(actor, mem->subgame, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0x96:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            func_800BF99C(0, 0x5AA, 1);
            event_sendToActorsOfType(0x4AE, 0x3E, 0);
            _subaddiedialog_show(actor->marker, 0xCEB, 0x46, NULL, 0x22);
            func_80101FDC(actor, 3);
            break;
        default:
            return 0;
    }
    return 1;
}

// The target at this position is gone
void func_80800A64_chminisubgame(Actor *actor, s32 index) {
    MiniSubgame *mem;

    mem = actor_getAdditionalMem(actor, 0);
    actor->actorData[5]--;
    mem->state[index] = 2;
}

s32 func_80800AAC_chminisubgame(Actor *this) {
    MiniSubgame *mem = actor_getAdditionalMem(this, 0);
    f32 pos[3];
    s32 i;
    s32 r;

    activePlayer_getCoords(pos);
    for (i = 0; i < (s32)this->actorData[6]; i++) {
        r = rand_iBounded(0, (s32)this->actorData[6]);
        if (1200.0f < ml_vec3f_distance(mem->position[r], pos)) {
            if (mem->state[r] == 2) {
                mem->state[r] = 0;
            } else if (mem->state[r] == 0) {
                return r;
            }
        }
    }
    return -1;
}

// A text of the dialogue was closed, answer is 1 for yes
void func_80800BA8_chminisubgame(Actor *actor, s32 textId, s32 answer) {
    MiniSubgame *mem;
    s32 nextText;
    s32 textFlags;
    s32 map;
    s32 exit;

    mem = actor_getAdditionalMem(actor, 0);
    nextText = 0; textFlags = 4;
    switch (textId) {
        case 0x102C:
        case 0x102D:
        case 0x1049:
            _susubgame_setPlayerViews(actor, mem->subgame, 5, 1, 0);
            if (flag_getValue(FLAG2_6E5_UNK) || game_isReplayMinigame()) {
                nextText = 0xCEC;
            } else {
                nextText = 0x102E;
                textFlags = 0x46;
            }
            break;
        case 0x102E:
            if (answer == 1) {
                nextText = 0x102F;
                textFlags = 0x46;
                _susubgame_switchPlayerToUcam(actor, mem->subgame, 0xD, 0x20, 0);
            } else {
                nextText = 0xCEC;
            }
            break;
        case 0x102F:
            if (actor->unk3C) {
                event_sendToActorByMarker(actor->unk3C, 0x3E, 0);
                actor->unk3C = NULL;
            }
            nextText = 0xCEC;
            _susubgame_setPlayerViews(actor, mem->subgame, 5, 1, 0);
            break;
        case 0xCEC: // start of the game
            _susubgame_stopCameras(actor, mem->subgame);
            actor->actorData[5] = 0;
            actor->actorData[4] = 0;
            func_800D2770(0xFC, 0);
            func_800FDC28(0xC);
            func_8009055C(0x85, 1);
            func_80090708(0);
            func_80101FDC(actor, 2);
            func_800CE8D8(0, 60.0f, 60);
            func_800CE88C(0, 1);
            _gcfrontend_markEntryComplete(0x6A);
            flag_setValueTrue(FLAG2_6E5_UNK);
            flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
            func_800BF99C(0, 0x5AA, 0);
            break;
        case 0x1030: // won
            collectable_spawnItem(0x1F, 1, NULL, 1, NULL);
            _susubgame_switchPlayerToUcam(actor, mem->subgame, 1, 0, 0);
            break;
        case 0x1031:
        case 0x1032:
        case 0x1033:
        case 0x1034:
        case 0x104A:
        case 0x104B:
        case 0x104C:
            nextText = 0xCEB;
            textFlags = 0x46;
            break;
        case 0xCEB: // play again?
            if (game_isReplayMinigame()) {
                if (answer == 1) {
                    _gcfrontend_resetAction();
                } else {
                    _gcfrontend_resetCurrentAction();
                }
            } else {
                if (answer == 1) {
                    map = 0x181;
                    exit = 1;
                } else {
                    map = 0x1A9;
                    exit = 0x1B;
                }
                func_8009055C(0x85, 0);
                func_80090708(0);
                func_80101FDC(actor, 4);
                _gcgoto_warpToMap(map, exit);
            }
            break;
    }
    if (nextText) {
        _subaddiedialog_show(actor->marker, nextText, textFlags, NULL, 0x22);
    }
}

void func_80800EC8_chminisubgame(Actor *actor) {
    f32 sp34[3];
    f32 sp28[3];

    switch (actor->unk70_10) {
        case 3:
            if ((s32) actor->actorData[7] >= 0) {
                camera_getCoords(sp34);
                actor->unk54 = func_80102D78(actor, sp34);
                func_80102BF8(actor, 0.1f, 4.0f, 180.0f);
            }
            if (!flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
                func_80102424(actor, 1);
            }
            break;
        case 1:
            if (actor->unk58 < 5.0f) {
                func_80102424(actor, 2);
            }
            /* fallthrough */
        case 2:
            func_8010D600(sp28);
            actor->unk54 = func_80102D78(actor, sp28);
            func_80102BF8(actor, 0.1f, 4.0f, 180.0f);
            actor->actorDataf[4] += (240.0f + (actor->unk58 / actor->actorDataf[5]) * -120.0f) * time_getDelta();
            actor->position[1] = actor->actorDataf[6] + func_80013970(actor->actorDataf[4]) * actor->unk50;
            if (timer_reachedZero(&actor->unk58) || func_8010C9B0(actor->position, actor->actorDataf[3])) {
                func_80801058_chminisubgame(actor, 0x3E, NULL);
            }
            break;
    }
}

s32 func_80801058_chminisubgame(Actor *actor, s32 event, ActorMarker *arg2) {
    Actor *parent = NULL;
    ActorMarker *marker;
    s32 player;
    s32 points;
    f32 *scorePosition;
    Actor *self;
    f32 *position;
    s32 other;

    switch (event) {
        case 0x40:
            marker = *(ActorMarker **)&arg2;
            player = _subaddiemulti_getPlayerIndex(marker);
            points = actor->unk6C_0 + 1;

            // The identity masks keep self and scorePosition in separate IDO registers.
            do {
                parent = actorList_getFromMarker(actor->unk3C);
                self = (Actor *)((u32)actor & 0xFFFFFFFFU);
                scorePosition = self->position;
                parent->actorData[4] += points;
                if (self) {}
                _chscorepoints_queueSpawn(points, player, (f32 *)((u32)scorePosition & 0xFFFFFFFFU), 1);
            } while (0);

            if (marker->unk18_16) {
                event_sendToActorByMarker(marker, 0x98, 0);
            }
            // fall through
        case 0x3E:
            if (parent == NULL) {
                parent = actorList_getFromMarker(actor->unk3C);
            }
            actor_disableCollision(actor);
            if (!flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
                position = actor->position;
                if (func_8010CC10(position, actor->actorDataf[3])) {
                    func_8010CCE0();
                    while ((other = func_8010CCEC()) != -1) {
                        func_800F7A2C(other, 7, position);
                    }
                }
            }
            func_80801248_chminisubgame(actor);
            if ((s32)actor->actorData[7] >= 0) {
                func_80800A64_chminisubgame(parent, actor->actorData[7]);
            }
            actor_mark_delete(actor);
            return 1;
        default:
            return 0;
        case 0x29:
        case 0x2A:
            break;
    }
    return 1;
}

void func_808011DC_chminisubgame(Actor *actor, s32 arg1, s32 count) {
    s32 emitter = func_800B53A4(count);
    func_800BA670(emitter, arg1);
    func_800BABB8(emitter, actor->position, actor->position, actor->scale, D_808014B4_chminisubgame);
    particleEmitter_emitN(emitter, count);
}

void func_80801248_chminisubgame(Actor *this) {
    if (!func_80090270() && (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG) || !meter_isEmpty(0))) {
        func_800E1610(0, 20.0f, 0.6f, this->position);
        func_800C4AF0(this->position, D_80801578_chminisubgame);
    }
    func_808011DC_chminisubgame(this, (this->unk6C_0 * 3) + 0x9A4, 2);
    func_808011DC_chminisubgame(this, (this->unk6C_0 * 3) + 0x9A5, 6);
    func_808011DC_chminisubgame(this, (this->unk6C_0 * 3) + 0x9A6, 4);
    func_800BABB8(0, this->position, NULL, 1.0f, D_808014F0_chminisubgame);
    func_800BABB8(0, this->position, NULL, 1.0f, D_80801534_chminisubgame);
}
