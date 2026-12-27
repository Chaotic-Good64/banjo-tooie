#include "ch/fireicestorm.h"
#include "gameflags.h"

void chfireicestorm_spawnIceTrail(Actor *this);
void chfireicestorm_explodeProjectile(Actor *);
s32 func_800E1610(s32, f32, f32, f32 *);
void rumble_playEven(s32, f32, f32);

extern ActorData D_80800EA8_chfireicestorm;
ActorData* chfireicestorm_actor4FC_getActorData()
{
    return &D_80800EA8_chfireicestorm;
}
extern ActorData D_80800EF0_chfireicestorm;
ActorData* chfireicestorm_actor4FD_getActorData()
{
    return &D_80800EF0_chfireicestorm;
}
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
void chfireicestorm_setState(Actor *, s32);
s32 game_isDemoActive();

void chfireicestorm_init(Actor *this) {
    s32 pad[3];
    f32 position[3];
    s32 defeated;
    s32 introduced;

    flag_setValueFalse(FLAG3_9FB_UNK);
    if (this->unk74_7 != 0x32) {
        this->unk64_20 = TRUE;
    } else {
        this->unk64_20 = FALSE;
    }
    defeated = this->unk64_20 ? FLAG_1D5_PROGRESS_CHILLY_WILLY_DEFEATED : FLAG_1D6_PROGRESS_CHILLI_BILLI_DEFEATED;
    introduced = this->unk64_20 ? FLAG_43E_FTT_HFP_INTRO_TEXT_CHILLY_WILLY : FLAG_43F_FTT_HFP_INTRO_TEXT_CHILLI_BILLI;
    if (game_isDemoActive()) {
        flag_setValueFalse(defeated);
        flag_setValueTrue(introduced);
    }
    if (flag_getValue(defeated)) {
        actor_mark_delete(this);
        return;
    }
    if (game_isDemoActive()) {
        this->unk58 = 5.0f;
    } else {
        this->unk58 = 30.0f;
    }
    if (flag_getValue(introduced)) {
        chfireicestorm_setState(this, 3);
    }
    this->unk64_19 = flag_getValue(FLAG_049_PHYSICAL_HFP_StoneBuildingBroken) || this->unk64_20;
    if (!this->unk64_19) {
        _subaddiemarker_findPoints(this, 0x320, 0x32, position, 1);
        ml_vec3f_copy(this->actorDataf, position);
        _subaddiemarker_findPoints(this, 0x320, 0x33, position, 1);
        ml_vec3f_copy(&this->actorDataf[4], position);
    }
}

u32 character_getActiveIndex(void);
s32 character_canReadInput(s32);
s32 character_getFloorProperties(s32);
s32 timer_reachedZero_dupe(f32*);
s32 _subaddiedialog_isPlayerAvailable();
s32 timer_reachedZero(f32*);
s32 game_isDemoActive();
void func_80108B04(Actor*, u32);
s32 chfireicestorm_startDialogue(Actor *, s32, s32);
s32 func_808009C8_chfireicestorm(Actor *);
void chfireicestorm_playBossSounds(s32);
void chfireicestorm_setState(Actor *, s32);
f32 rand_fBounded(f32, f32);

void chfireicestorm_update(Actor *arg0) {
    s32 index;

    index = character_getActiveIndex();
    if (!character_canReadInput(index) || (character_getFloorProperties(index) & 0x20000000)) {
        return;
    }
    switch (arg0->unk70_10) {
        case 1:
            if (timer_reachedZero_dupe(&arg0->unk58) && _subaddiedialog_isPlayerAvailable()
                && chfireicestorm_startDialogue(arg0, arg0->unk64_20 ? 0x12D0 : 0x12CF, 4)) {
                chfireicestorm_playBossSounds(arg0);
                chfireicestorm_setState(arg0, 2);
            }
            break;
        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                chfireicestorm_playBossSounds(arg0);
                chfireicestorm_setState(arg0, 4);
            }
            break;
        case 4:
            if (!flag_getValue(FLAG2_6CD_UNK) && !game_isDemoActive()) {
                if (timer_reachedZero(&arg0->unk58)) {
                    chfireicestorm_setState(arg0, 3);
                } else if (timer_reachedZero(&arg0->actorDataf[3]) && !func_808009C8_chfireicestorm(arg0)) {
                    func_80108B04(arg0, 0);
                    arg0->actorDataf[3] = rand_fBounded(3.0f, 4.0f);
                }
            }
            break;
    }
}

void chfireicestorm_actor4FC_free(s32 arg0)
{
    flag_setValueFalse(FLAG3_9FB_UNK);
}

Actor *chfireicestorm_spawnCutsceneProjectile(Actor *);
void chfireicestorm_updateExit(Actor *);
void chfireicestorm_setState(Actor *, s32);
Actor *chfireicestorm_spawnProjectile(Actor *);
typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chfireicestorm_384;
void flag_setValueTrue(GameFlag);

s32 chfireicestorm_updateEvent(Actor *actor, s32 arg1, Struct_chfireicestorm_384 arg2) {
    switch (arg1) {
    case 0x2E:
        switch (arg2.unk0) {
        case 0x12CF:
            flag_setValueTrue(FLAG_43F_FTT_HFP_INTRO_TEXT_CHILLI_BILLI);
            break;

        case 0x12D0:
            flag_setValueTrue(FLAG_43E_FTT_HFP_INTRO_TEXT_CHILLY_WILLY);
            break;
        }

        chfireicestorm_setState(actor, 4);
        return 1;

    case 0x3D:
        switch (*((s32 *)(&arg2))) {
        case 0:
            if (!flag_getValue(FLAG2_6CD_UNK)) {
                chfireicestorm_spawnProjectile(actor);
                return 1;
            }
            break;

        case 1:
            chfireicestorm_spawnCutsceneProjectile(actor);

        default:
            return 1;
        }

        break;

    case 0x95:
        chfireicestorm_updateExit(actor);
        return 1;

    default:
        return 0;
    }

    return 1;
}

void chfireicestorm_updateExit(Actor *this) {
    s32 remove;
    s32 open;
    s32 state;
    s32 door1;
    s32 door2;

    remove = FALSE;
    open = FALSE;
    state = map_getReturnMap();
    if (this->unk64_20) {
        if (state == 6) {
            remove = TRUE;
        }
        if (state == 0xA) {
            remove = TRUE;
            open = TRUE;
        }
    }
    if (open) {
        door1 = mapModel_getSectionId(0);
        door2 = mapModel_getSectionId(1);
        if (door1) {
            _idworldmake_replaceId(door1, 0x596, 1, 1);
        }
        if (door2) {
            _idworldmake_replaceId(door2, 0x65E, 2, 1);
        }
    }
    if (remove) {
        actor_mark_delete(this);
    }
}

s32 game_isDemoActive();
f32 rand_fBounded(f32, f32);

void chfireicestorm_setState(Actor *this, s32 arg1) {
    s32 v = 0;

    func_80101FDC(this, arg1);
    switch (arg1) {
        case 3:
            if (game_isDemoActive()) {
                *(f32 *)((u8 *)this + 0x58) = 5.0f;
            } else {
                *(f32 *)((u8 *)this + 0x58) = 30.0f;
            }
            break;
        case 4:
            v = 1;
            *(f32 *)((u8 *)this + 0x58) = 15.0f;
            *(f32 *)((u8 *)this + 0x24) = rand_fBounded(3.0f, 4.0f);
            break;
    }
    flag_setValue(FLAG3_9FB_UNK, v);
}

f32 rand_fBounded(f32, f32);
void character_getBoundingSphere(s32, f32 *);
void actor_setScale(Actor *, f32);
s32 func_80103140(Actor *, u32, u16);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void sfxsource_playPooled(s32, s32, f32[3], s32 *);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_set_length(f32 vec[3], f32 target_length);
extern s32 D_80800E80_chfireicestorm[];
extern s32 D_80800E94_chfireicestorm[];

Actor *chfireicestorm_spawnProjectile(Actor *arg0) {
    Actor *actor;
    f32 target[3];
    f32 position[3];

    character_getBoundingSphere(character_getActiveIndex(), target);
    ml_vec3f_copy(position, target);
    position[0] += rand_fBounded(-100.0f, 100.0f);
    position[1] += 2500.0f;
    position[2] += rand_fBounded(-100.0f, 100.0f);
    actor = func_80108528(0x4FD, position, 0, &arg0);
    actor->unk64_20 = arg0->unk64_20;
    actor_setScale(actor, rand_fBounded(0.95f, 1.25f));
    ml_getdiff_vec3f(&actor->actorDataf[4], target, position);
    ml_vec3f_set_length(&actor->actorDataf[4], rand_fBounded(2750.0f, 3250.0f));
    ml_vec3f_assign_value(actor->actorDataf, rand_fBounded(50.0f, 100.0f), 0.0f, rand_fBounded(5.0f, 10.0f));
    func_80103140(actor, (u16)(arg0->unk64_20 ? 0x814 : 0x815), actor->marker->unk16);
    sfxsource_playPooled(4, actor->unk70_0, position, actor->unk64_20 ? D_80800E94_chfireicestorm : D_80800E80_chfireicestorm);
    return arg0;
}

void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _subaddieDll_updateMarkerTransform(Actor *);
s32 actor_disableCollision(Actor *);
void actor_setScale(Actor *, f32);
s32 func_80103140(Actor *, u32, u16);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void sfxsource_playPooled(s32, s32, f32[3], s32 *);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_set_length(f32 vec[3], f32 target_length);
extern s32 D_80800E80_chfireicestorm[];

Actor *chfireicestorm_spawnCutsceneProjectile(Actor *arg0) {
    Actor *actor;
    f32 sp38[3];
    f32 sp2C[3];

    ml_vec3f_copy(sp2C, arg0->actorDataf);
    ml_vec3f_copy(sp38, &arg0->actorDataf[4]);
    actor = func_80108528(0x4FD, sp2C, 0, &arg0);
    actor->unk3C = arg0->marker;
    actor->unk64_20 = FALSE;
    actor->unk64_19 = TRUE;
    actor_setScale(actor, 2.0f);
    actor_disableCollision(actor);
    _subaddieDll_updateMarkerTransform(actor);
    ml_getdiff_vec3f(&actor->actorDataf[4], sp38, sp2C);
    ml_vec3f_set_length(&actor->actorDataf[4], 2000.0f);
    ml_vec3f_assign_value(actor->actorDataf, rand_fBounded(50.0f, 100.0f), 0.0f, rand_fBounded(5.0f, 10.0f));
    func_80103140(actor, 0x815, actor->marker->unk16);
    if (!actor->unk64_19) {
        sfxsource_playPooled(4, actor->unk70_0, sp2C, D_80800E80_chfireicestorm);
    }
    _capod_entrypoint_13(actor->marker, NULL, 0x27, 0x10);
    return arg0;
}


void chfireicestorm_playBossSounds(s32 arg0) {
    sfxsource_playOneShot(0x605, 0x3F4CCCCD, 0x7FFF);
    sfxsource_playOneShot(0x604, 0x3F800000, 0x7FFF);
}

typedef struct {
    u8 pad0[0x64];
    u32 unk64_31 : 11;
    u32 unk64_20 : 1;
    u32 unk64_19 : 20;
} Struct_chfireicestorm_64;

s32 chfireicestorm_startDialogue(Actor *this, s32 arg1, s32 arg2) {
    s32 val;

    if (((Struct_chfireicestorm_64 *)this)->unk64_20) {
        val = 0x75;
    } else {
        val = 0x76;
    }
    return _subaddiedialog_show(this->marker, arg1, arg2, NULL, val);
}

s32 func_808009C8_chfireicestorm(Actor *actor) {
    if (actor->unk64_19) {
        return 0;
    }
    if (flag_getValue(0xA24) != 0) {
        func_80101FDC(actor, 5);
        func_80108B04(actor, 1);
        actor->unk64_19 = TRUE;
        return 1;
    }
    return 0;
}

void chfireicestorm_actor4FD_init(u8 *arg0) {
    *(f32 *)(arg0 + 0x58) = 8.0f;
}

extern s32 D_80800F38_chfireicestorm;
f32 time_getDelta(void);
s32 collision_findLineHit(f32[3], f32[3], f32[3], s32);
void ml_getScaledVec3f(f32[3], f32[3], f32);

void chfireicestorm_updateProjectile(Actor *arg0) {
    s32 sp64;
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp30;

    if (arg0->unk70_10 == 1) {
        sp30 = time_getDelta();
        ml_getScaledVec3f(sp58, &arg0->actorDataf[4], sp30);
        ml_vec3f_sum(sp4C, arg0->position, sp58);
        sp64 = collision_findLineHit(arg0->position, sp4C, sp34, 0x20020);
        ml_vec3f_copy(arg0->position, sp4C);
        if (arg0->unk64_19) {
            _subaddieaudioloop_updateNear(arg0, arg0->position, 1, 0x5DC, &D_80800F38_chfireicestorm);
        }
        if (sp64) {
            if (arg0->unk64_19) {
                event_sendToActorsOfType(0x4A4, 0x40, 0);
            }
            chfireicestorm_explodeProjectile(arg0);
        } else if (timer_reachedZero(&arg0->unk58)) {
            _subaddiefade_startFadeOut(arg0);
        }
        ml_getScaledVec3f(sp40, arg0->actorDataf, sp30);
        ml_vec3f_add(arg0->rotation, sp40);
        if (arg0->unk64_20) {
            chfireicestorm_spawnIceTrail(arg0);
        } else {
            chfireicestorm_spawnProjectileParticles(arg0);
        }
    }
}

s32 _capod_hasUcamPassedTime(f32);
extern f32 D_80800F4C_chfireicestorm[2];
extern s32 D_80800F54_chfireicestorm[];

s32 chfireicestorm_updateProjectileEvent(Actor *actor, s32 arg1, s32 arg2) {
    Actor *other;
    s32 player;
    s32 i;
    ActorMarker *marker;
    void *unused = &arg2;

    switch (arg1) {
        case 0x90:
            other = actorList_getFromMarker(event_getPointerArg());
            _chexploder_setAppendageVisibility(other, 1, 2);
            _subaddiefade_startFadeOut(other);
            break;
        case 0x3E:
            marker = (ActorMarker *)arg2;
            chfireicestorm_explodeProjectile(actor);
            if (marker->unk24_22 == 0) {
                player = marker->unk18_5;
                if (func_800F6438(player) && character_canReadInput(player)) {
                    character_checkInterrupt(player, 0x51);
                }
            }
            break;
        case 0xE:
            for (i = 0; i < 2; i++) {
                if (_capod_hasUcamPassedTime(D_80800F4C_chfireicestorm[i])) {
                    sfxsource_playPooled(4, actor->unk70_0, actor->position, D_80800F54_chfireicestorm);
                    return 3;
                }
            }
            return 3;
        case 0xB:
            chfireicestorm_setState(actorList_getFromMarker(actor->unk3C), 4);
            actor_mark_delete(actor);
            return 3;
        default:
            return 0;
    }
    return 1;
}

extern s32 D_80800F7C_chfireicestorm[];
extern s32 D_80800F68_chfireicestorm[];

void chfireicestorm_explodeProjectile(Actor *actor) {
    s32 mode;
    s32 *data;

    mode = 0x14;
    if (!actor->unk64_19) {
        mode = 0x1C;
    }
    _chexploder_queueAtPosition(actor, actor->position, mode);
    func_800E1610(2, 150.0f, 0.85f, actor->position);
    rumble_playEven(0, 2.0f, 0.3f);
    if (actor->unk64_20) {
        data = D_80800F68_chfireicestorm;
    } else {
        data = D_80800F7C_chfireicestorm;
    }
    sfxsource_playPooled(4, *(u32 *)((u8 *)actor + 0x70) & 1, actor->position, data);
    func_80101FDC(actor, 2);
}

int particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32*);

extern s32 D_80800F94_chfireicestorm[];

int chfireicestorm_spawnProjectileParticles(Actor *actor) {
    return particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 1, D_80800F94_chfireicestorm);
}

extern s32 D_80800FCC_chfireicestorm[];
extern s32 D_80800FFC_chfireicestorm[];

void chfireicestorm_spawnIceTrail(Actor *this) {
    particleEmitter_spawnFromCommands(this->position, NULL, this->scale, 1, D_80800FCC_chfireicestorm);
    particleEmitter_spawnFromCommands(this->position, NULL, this->scale, 2, D_80800FFC_chfireicestorm);
}
