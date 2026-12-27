#include "common.h"
#include "gameflags.h"

typedef struct {
    ActorMarker *unk0;
    s32 unk4;
    s32 unk8;
} Struct_ch_clinker_sp1C;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chclinker_Anim;

typedef struct {
    s16 position[3];
    u8 pad6[6];
    u32 yaw : 9;
    u32 scale : 23;
} Struct_chclinker_prop;

typedef struct {
    u8 pad0[8];
    ActorMarker *unk8[2];
    f32 unk10[2];
    s32 unk18;
} Struct_chclinker_6A4;

typedef struct {
    s32 unk0;
    f32 unk4;
} Struct_chclinker_7BC;

typedef struct {
    s16 textId;
    s16 choice;
} Struct_chclinker_E1C_message;


void _gcfrontend_markEntryComplete(s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
s32 meter_isActive(s32);
s32 event_sendToActorByMarker(ActorMarker *, s32, s32);
void hud_hideItem(u32);
s32 func_800D2054(s32, s32, s32);
s32 func_800D211C(s32);
s32 player_getDistanceSqFromActor(Actor *);
void func_80101FDC(Actor *, u32);
void _chmrtannoy_playAlarmSound(void);
void comusic_restartTrack(s32, s32);
s32 character_checkInterruptWithValue(s32, s32, s32);
void func_80108B04(Actor *, u32);
s32 hud_setItemValue(u32, u32, u32);
void *actor_getAdditionalMem(Actor *, u32);
Actor *actorList_getFromMarker(ActorMarker *);
s32 game_isReplayMinigame();
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void func_80105834(Actor *);
void *func_80108ED0();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void func_80101870(Actor *arg0, void *arg1);
void func_800C4AF0(f32 *, void *);
void particleEmitter_spawnFromCommands(f32 *, s32, f32, s32, s32 *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void particleEmitter_setSphericalVelocityRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_emitN(s32, s32);
s32 timer_reachedZero(f32 *);
void modelRender_setAppendageVisibility(s32, s32);
s32 _gccubesearch_findPropsByActorId(s32, void **, s32);
Actor *actor_spawnWithYaw_s16(s32 id, s16 pos[3], u32 yaw);
s32 actor_isAnimAt(Actor *, f32);
void sfxsource_playPooled(s32, s32, f32[3], s32 *);
f32 time_getDelta(void);
f32 ml_min_f(f32, f32);
void func_800D24E8(s32, s32, s32);
s32 meter_isEmpty(s32);
s32 func_800C064C();
void character_setControlsLocked(u32, s32);
s32 character_getActiveIndex(void);
void _glcutDll_startCutscene(s32, u32);
void _gcfrontend_resetCurrentAction();
void _gcfrontend_resetAction();
void _bsfirstp_enterFirstPersonForPlayer();
void character_setDroneCallback(s32, void (*)(), s32);
s32 character_checkInterrupt(s32, u32);
void _capod_entrypoint_14(void);

void chclinker_actor2C1_init(s32 arg0);
void chclinker_actor2C1_update(Actor *arg0);
void chclinker_updateExplosion(Actor *arg0);
s32 chclinker_actor2C1_eventHandler(Actor *actor, ActorEventId event, s32 arg2);
void chclinker_setState(s32 arg0, s32 arg1);
void chclinker_actor2C1_draw(Actor *arg0, void *arg1);
void chclinker_snapToWall(Actor *this);
s32 chclinker_spawnTargets(Actor **arg0);
void chclinker_actor2BF_init(s32 arg0);
void chclinker_resetTargetCount(Actor *arg0);
void chclinker_addTargetRank(ActorMarker *arg0, Actor *arg1);
void chclinker_playTargetSounds(Actor *this);
void chclinker_actor2BF_update(Actor *this);
void chclinker_actor2BF_free(s32 arg0);
void chclinker_updateGameState(Actor *arg0, s32 arg1);
s32 chclinker_startDialogue(Actor *arg0, s32 arg1);
s32 chclinker_getScore(Actor *actor, s32 text, s32 choice);
void chclinker_updateDialogue(Actor *actor, s32 arg1, s32 arg2);
s32 chclinker_actor2BF_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chclinker_actor2C0_init(s32 arg0);
void chclinker_actor2C0_free(s32 arg0);
void chclinker_startTransition(Actor *actor, s32 arg1);
void chclinker_actor2C0_update(u8 *arg0);
s32 chclinker_actor2C0_eventHandler(Actor *this, s32 event, s32 arg2);

Struct_chclinker_Anim D_808013F0_chclinker[3] = {
    { 0.0f, 0, 0 },
    { 1.3f, 0x31B, 0 },
    { 1.3f, 0x31B, 0 },
};

s32 D_80801408_chclinker[4] = { 0x0013063D, 0x0001012C, 0x07D00016, 0x6D600000 };

s32 D_80801418_chclinker[11] = {
    0x001D09C9, 0x001F8040, 0x00000018, 0x00000000, 0x0F000F00, 0x00160010, 0x002501C0, 0x01C0002B,
    0x01330135, 0x00150000, 0x00660000,
};

s32 D_80801444_chclinker[18] = {
    0x0810001D, 0x084E0001, 0x0000FF6A, 0x00000000, 0xFED40000, 0x000B0001, 0x0001001E, 0xFFE20016,
    0x04000027, 0xFE0CFE0C, 0x01F401F4, 0x00240100, 0x02000015, 0x000000C2, 0x002B00C2, 0x01400004,
    0x00660007, 0x00020000,
};

s32 D_8080148C_chclinker[18] = {
    0x0410001D, 0x084E0001, 0x0000FF38, 0x00000000, 0xFE700000, 0x000B0001, 0x0001001E, 0xFFE20016,
    0x04000027, 0xFF06FF06, 0x00FA00FA, 0x00240080, 0x00C00015, 0x000000C2, 0x002B0100, 0x01820004,
    0x00660007, 0x00020000,
};

ActorData D_808014D4_chclinker = {
    /*0x0*/ 0x16C,
    /*0x2*/ 0x2C1,
    /*0x4*/ 0x84D,
    /*0x6*/ 1,
    /*0x8*/ D_808013F0_chclinker,
    /*0xC*/ chclinker_actor2C1_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chclinker_actor2C1_draw,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0xC,
    /*0x32*/ 0,
    /*0x34*/ chclinker_actor2C1_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2400,
    /*0x40*/ chclinker_actor2C1_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_8080151C_chclinker[6] = { 0x0013067B, 0x0001012C, 0x03E8000D, 0x00F3010C, 0x00164E20, 0x00000000 };
s32 D_80801534_chclinker[6] = { 0x0013067C, 0x0001012C, 0x03E8000D, 0x00F3010C, 0x00164E20, 0x00000000 };
u8 D_8080154C_chclinker[4] = { 4, 5, 0, 0 };

ActorData D_80801550_chclinker = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x2BF,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chclinker_actor2BF_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chclinker_actor2BF_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x1C,
    /*0x32*/ 0,
    /*0x34*/ chclinker_actor2BF_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chclinker_actor2BF_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801598_chclinker = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x2C0,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chclinker_actor2C0_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chclinker_actor2C0_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chclinker_actor2C0_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x202,
    /*0x40*/ chclinker_actor2C0_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chclinker_actor2C1_init(s32 arg0) {
    Struct_ch_clinker_sp1C *sp1C;
    s32 sp18;
    s32 temp_t7;

    sp1C = actor_getAdditionalMem(arg0, 0);
    chclinker_snapToWall(arg0);
    sp18 = game_isReplayMinigame();
    temp_t7 = collectable_isSpawned(0x35, 1) == 0;
    if ((sp18 != 0) || (temp_t7 != 0)) {
        sp1C->unk4 = 1;
        return;
    }
    sp1C->unk4 = 0;
    actor_disableCollision(arg0);
    func_80103110(arg0, 0);
}

void chclinker_actor2C1_update(Actor *arg0) {
    Struct_ch_clinker_sp1C *mem = actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
        case 1:
            chclinker_addTargetRank(mem->unk0, arg0);
            break;
        case 2:
            chclinker_updateExplosion(arg0);
            break;
    }
}

void chclinker_updateExplosion(Actor *arg0) {
    Struct_ch_clinker_sp1C *sp3C;
    s32 sp38;

    sp3C = actor_getAdditionalMem(arg0, 0);
    switch (sp3C->unk8) {
        case 0:
            func_800C4AF0(arg0->position, D_80801408_chclinker);
            particleEmitter_spawnFromCommands(arg0->position, 0, 1.0f, 1, D_80801418_chclinker);
            sp38 = func_800BABB8(0, arg0->position, NULL, 1.0f, D_80801444_chclinker);
            particleEmitter_setSphericalVelocityRange(sp38, -30, arg0->rotation[1] - 45.0f, 450, 30, arg0->rotation[1] + 45.0f, 600);
            particleEmitter_emitN(sp38, 8);
            sp38 = func_800BABB8(0, arg0->position, NULL, 1.0f, D_8080148C_chclinker);
            particleEmitter_setSphericalVelocityRange(sp38, -30, arg0->rotation[1] - 45.0f, 100, 30, arg0->rotation[1] + 45.0f, 200);
            particleEmitter_emitN(sp38, 4);
            arg0->unk58 = 0.1f;
            sp3C->unk8 = 1;
            break;
        case 1:
            if (timer_reachedZero(&arg0->unk58)) {
                sp3C->unk4 = 0;
                func_80103110(arg0, 0);
            }
            break;
    }
}

s32 chclinker_actor2C1_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    if (event == 0x40) {
        event_sendToActorsOfType(0x2BF, 0x4F, 0);
        chclinker_setState((s32)actor, 2);
    } else {
        return 0;
    }
    return 1;
}

void chclinker_setState(s32 arg0, s32 arg1) {
    Struct_ch_clinker_sp1C *sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0);
    if (arg1 == 2) {
        actor_disableCollision(arg0);
        _subaddieDll_entrypoint_4(arg0, 1);
        sp1C->unk8 = 0;
    }
    func_80101FDC(arg0, arg1);
}

void chclinker_actor2C1_draw(Actor *arg0, void *arg1) {
    modelRender_setAppendageVisibility(3, ((s32 *) actor_getAdditionalMem(arg0, 0))[1]);
    func_80101870(arg0, arg1);
}

void chclinker_snapToWall(Actor *this) {
    f32 front[3];
    f32 back[3];
    f32 hit[3];

    ml_vec3f_copy(front, this->position);
    ml_translateAngleDist(front, this->rotation[1], 100.0f);
    ml_vec3f_copy(back, this->position);
    ml_translateAngleDist(back, this->rotation[1], -200.0f);
    if (mapModel_checkFloorCollision(front, back, hit, this->unk14)) {
        ml_vec3f_copy(this->position, back);
        ml_translateAngleDist(this->position, this->rotation[1], 5.0f);
        actor_updateMarkerTransform(this);
        _subaddiezone_update(this);
    }
}

ActorData* chclinker_actor2C1_getActorData()
{
    return &D_808014D4_chclinker;
}

s32 chclinker_spawnTargets(Actor **arg0) {
    s32 pad[2];
    Struct_chclinker_prop *props[40];
    ActorMarker *marker;
    Actor *actor;
    Actor *spawned;
    s32 count;
    s32 i;

    actor = *arg0;
    marker = actor->marker;
    count = _gccubesearch_findPropsByActorId(0x2BA, (void **)props, 40);
    for (i = 0; i < count; i++) {
        spawned = actor_spawnWithYaw_s16(0x2C1, props[i]->position, props[i]->yaw);
        spawned->scale = props[i]->scale * 0.01f;
        *(ActorMarker **)actor_getAdditionalMem(spawned, 0) = marker;
    }
    actor = actorList_getFromMarker(marker);
    *(s32 *)actor_getAdditionalMem(actor, 0) = count;
    *arg0 = actor;
    return count ? TRUE : FALSE;
}

void chclinker_actor2BF_init(s32 arg0) {
    _susubgame_disableMeter(0);
}

void chclinker_resetTargetCount(Actor *arg0) {
    *(s32 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 0x18) = 0;
}

void chclinker_addTargetRank(ActorMarker *arg0, Actor *arg1) {
    Actor *actor = actorList_getFromMarker(arg0);
    Struct_chclinker_6A4 *mem = actor_getAdditionalMem(actor, 0);
    s32 distance = player_getDistanceSqFromActor(arg1);
    s32 rank = 0;
    s32 i;

    for (i = 0; i < mem->unk18; i++) {
        if (mem->unk10[i] < distance) {
            rank = i + 1;
        }
    }
    switch (rank) {
        case 0:
            mem->unk8[1] = mem->unk8[0];
            mem->unk10[1] = mem->unk10[0];
        case 1:
            mem->unk8[rank] = arg1->marker;
            mem->unk10[rank] = distance;
            mem->unk18++;
            if (mem->unk18 > 2) {
                mem->unk18 = 2;
            }
            break;
    }
}

void chclinker_playTargetSounds(Actor *this) {
    Struct_chclinker_6A4 *local = (Struct_chclinker_6A4 *)actor_getAdditionalMem(this, 0);
    Actor *actor;
    s32 i;

    for (i = 0; i < local->unk18; i++) {
        actor = actorList_getFromMarker(local->unk8[i]);
        if (actor_isAnimAt(actor, 0.25f)) {
            sfxsource_playPooled(D_8080154C_chclinker[i], 0, actor->position, D_8080151C_chclinker);
        }
        if (actor_isAnimAt(actor, 0.8f)) {
            sfxsource_playPooled(D_8080154C_chclinker[i], 0, actor->position, D_80801534_chclinker);
        }
    }
    local->unk18 = 0;
}

void chclinker_actor2BF_update(Actor *this) {
    Struct_chclinker_7BC *mem = actor_getAdditionalMem(this, 0);

    chclinker_playTargetSounds(this);
    switch (this->unk70_10) {
        case 2:
            func_800D24E8(0x103, mem->unk0, 0);
            if (meter_isEmpty(0)) {
                chclinker_updateGameState(this, 3);
            }
            break;
        case 3:
            func_800D24E8(0x103, mem->unk0, 0);
            break;
        case 6:
            mem->unk4 = ml_min_f(time_getDelta() + mem->unk4, 999.0f);
            func_800D24E8(0x103, mem->unk0, 0);
            hud_setItemValue(0xCC, (s32)mem->unk4, 0);
            break;
        case 7:
            break;
    }
}

void chclinker_actor2BF_free(s32 arg0)
{
    chclinker_updateGameState(arg0,0x5);
}

void chclinker_updateGameState(Actor *arg0, s32 arg1) {
    Struct_chclinker_7BC *mem = actor_getAdditionalMem(arg0, 0);
    s32 character;
    s32 pad[2];
    s32 text;

    if (arg1 != arg0->unk70_10) {
        switch (arg1) {
            case 2:
                _gcfrontend_markEntryComplete(0x6C);
                hud_setItemValue(0x103, mem->unk0, 0);
                func_800CE8D8(0, arg0->unk74_7, arg0->unk74_7);
                func_800CE88C(0, 1);
                break;
            case 4:
                comusic_restartTrack(0x10, -1);
                chclinker_startDialogue(arg0, 0x1372);
                if (meter_isActive(0)) {
                    func_800CE88C(0, 0);
                }
                if (arg0->unk3C) {
                    event_sendToActorByMarker(arg0->unk3C, 0x4F, 0);
                    arg0->unk3C = NULL;
                }
                break;
            case 5:
                hud_hideItem(0x103);
                if (game_isReplayMinigame()) {
                    hud_hideItem(0xCC);
                } else {
                    if (meter_isActive(0)) {
                        func_800CE88C(0, 0);
                    }
                    hud_hideItem(0xCC);
                }
                break;
            case 3:
                func_80108B04(arg0, 0);
                chclinker_startDialogue(arg0, 0x1371);
                break;
            case 9:
                character = character_getActiveIndex();
                character_setDroneCallback(character, NULL, 0);
                character_checkInterrupt(character, 0x8F);
                character_checkInterrupt(character, 0x62);
                character_checkInterruptWithValue(character, 0x61, 0);
                chclinker_startDialogue(arg0, func_800D211C(0x94) ? 0x137C : 0xCEC);
                character_setControlsLocked(character_getActiveIndex(), 1);
                break;
            case 6:
                mem->unk4 = 0.0f;
                hud_setItemValue(0x103, mem->unk0, 0);
                hud_setItemValue(0xCC, (s32) mem->unk4, 0);
                break;
            case 7:
                switch (func_800D2054(1, 0x94, mem->unk4)) {
                    case -1:
                        text = 0x137F;
                        break;
                    case 0:
                        text = 0x137E;
                        break;
                    case 1:
                        text = 0x137D;
                        break;
                }
                comusic_restartTrack(0x10, -1);
                chclinker_startDialogue(arg0, text);
                break;
            case 8:
                chclinker_startDialogue(arg0, 0xCEB);
                break;
        }
        func_80101FDC(arg0, arg1);
    }
}

s32 chclinker_startDialogue(Actor *arg0, s32 arg1) {
    s32 portrait;

    switch (arg1) {
        case 0x1372:
        default:
            portrait = 0x22;
            character_setControlsLocked(character_getActiveIndex(), 1);
            break;
        case 0x1371:
            portrait = 0x23;
            break;
        case 0x1373:
            portrait = 7;
            break;
        case 0xCEC:
        case 0x137C:
            portrait = 0x23;
            break;
        case 0xCEB:
            portrait = 0x144;
            break;
    }
    _chmrtannoy_playAlarmSound();
    _subaddiedialog_show(arg0->marker, arg1, portrait, arg0->position, 0xA3);
    return 1;
}

s32 chclinker_getScore(Actor *actor, s32 text, s32 choice) {
    f32 *mem=actor_getAdditionalMem(actor,0);
    switch (text) {
    case 0x137C:
        return func_800D211C(0x94);
    case 0x137D:
    case 0x137E:
    case 0x137F:
        return (s32)mem[1];
    default:
        return 0;
    }
}

void chclinker_updateDialogue(Actor *actor, s32 arg1, s32 arg2) {
    switch (func_800C064C()) {
        case 0x1372:
            _glcutDll_startCutscene(0x187, 0x87);
            break;
        case 0x137C:
            chclinker_startDialogue(actor, 0xCEC);
            break;
        case 0xCEC:
            character_setControlsLocked(character_getActiveIndex(), 0);
            chclinker_updateGameState(actor, 6);
            break;
        case 0x137D:
        case 0x137E:
        case 0x137F:
            chclinker_updateGameState(actor, 8);
            break;
        case 0xCEB:
            if (arg2 > 0) {
                _gcfrontend_resetAction();
            } else {
                _gcfrontend_resetCurrentAction();
            }
            break;
        case 0x1371:
        case 0x1373:
        case 0x1374:
        case 0x1375:
        case 0x1376:
        case 0x1377:
        case 0x1378:
        case 0x1379:
        case 0x137A:
        case 0x137B:
            break;
    }
}

s32 chclinker_actor2BF_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    s32 *mem = actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        case 0x49:
            if (chclinker_spawnTargets(&actor)) {
                actor_getAdditionalMem(actor, 0);
                chclinker_resetTargetCount(actor);
                if (game_isReplayMinigame()) {
                    chclinker_updateGameState(actor, 9);
                } else if (!collectable_isSpawned(0x35, 1)) {
                    chclinker_updateGameState(actor, 2);
                }
            }
            break;
        case 0x4F:
            if (--*mem) {
                comusic_restartTrack(0xE, -1);
            } else {
                chclinker_updateGameState(actor, game_isReplayMinigame() ? 7 : 4);
            }
            break;
        case 0x3D:
            actor->unk3C = ((Actor *) actor_spawnChild(0x178, &actor))->marker;
            break;
        case 0x30:
            return chclinker_getScore(actor, ((Struct_chclinker_E1C_message *) &arg2)->textId, ((Struct_chclinker_E1C_message *) &arg2)->choice);
        case 0x2E:
            chclinker_updateDialogue(actor, ((Struct_chclinker_E1C_message *) &arg2)->textId, ((Struct_chclinker_E1C_message *) &arg2)->choice);
            break;
        case 0x9F:
            chclinker_updateGameState(actor, 5);
            break;
        case 0x96:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            chclinker_updateGameState(actor, 8);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chclinker_actor2BF_getActorData()
{
    return &D_80801550_chclinker;
}

void chclinker_actor2C0_init(s32 arg0) 
{
}

void chclinker_actor2C0_free(s32 arg0) 
{
}

void chclinker_startTransition(Actor *actor, s32 arg1) {
    if (_glcutDll_isCutsceneActive(0x87)) {
        _capod_entrypoint_13(actor->marker, 0, 1, 0x900);
        func_80101FDC(actor, 3);
        do {
            actor->unk58 = 0.15f;
        } while (0);
        return;
    }
    switch (map_getReturnMap()) {
    case 1:
        if (ability_getValue(0x15)) {
            if ((character_getTransform(0) == 1) && (!flag_getAndSetValue(FLAG2_6BA_UNK, 1))) {
                func_80101FDC(actor, 2);
                _capod_entrypoint_13(actor->marker, 0, 5, 0x2020);
                character_setDroneCallback(character_getActiveIndex(), _bsfirstp_enterFirstPersonForPlayer, 0);
            }
        }
        break;

    case 2:
        func_80101FDC(actor, 4);
        _capod_entrypoint_13(actor->marker, 0, 3, 0x2000);
        break;
    }
}

void chclinker_actor2C0_update(u8 *arg0)
{
  u32 temp_t6;
  temp_t6 = (u16) (*((u16 *) (((s8 *) arg0) + 0x72)));
  temp_t6 = temp_t6 >> 0xA;
  switch (temp_t6)
  {
    case 3:
      temp_t6 = timer_reachedZero(arg0 + 0x58);
      if (temp_t6 != 0)
    {
      collectable_spawnItem(0x35, 1, 0, 1, 0);
      func_80101FDC(arg0, 1);
    }

    case 2:

    case 4:
      return;

  }

}

s32 chclinker_actor2C0_eventHandler(Actor *this, s32 event, s32 arg2) {
    switch (event) {
        case 0x49:
            chclinker_startTransition(this, arg2);
            return 1;
        case 0xB:
            if (this->unk70_10 == 4) {
                character_setControlsLocked(character_getActiveIndex(), 0);
                character_checkInterrupt(character_getActiveIndex(), 0x73);
                func_80101FDC(this, 1);
                if (!collectable_isSpawned(0x35, 1)) {
                    chclinker_startDialogue(this, 0x1373);
                }
            }
            return 3;
        case 0x2E:
            character_setControlsLocked(character_getActiveIndex(), 0);
            return 1;
        case 0x77:
            if (this->unk70_10 == 2) {
                character_checkInterrupt(arg2, 0x73);
                func_80101FDC(this, 1);
                _capod_entrypoint_14();
                character_checkInterrupt(character_getActiveIndex(), 0x99);
                return 1;
            }
            break;
    }
    return 0;
}

ActorData* chclinker_actor2C0_getActorData()
{
    return &D_80801598_chclinker;
}
