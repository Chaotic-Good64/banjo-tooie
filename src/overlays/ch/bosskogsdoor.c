#include "common.h"
#include "gameflags.h"

s32 _subaddieaudioloop_update(Actor *, f32 *, u32, s32 *);
s32 flag_getValue(s32);
s32 timer_reachedZero_dupe(f32 *);
void flag_setValueTrue(s32);
void _subaddieaudioloop_freeActorSource(Actor *);
s32 timer_reachedValueInc(f32 *, f32);
f32 actor_getModelHeight(Actor *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void _capod_entrypoint_13(ActorMarker*, ActorMarker*, u32, u32);
void func_80101FDC(Actor*, u32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void func_80103110(Actor*, u32);
s32 actor_isAnimAt(Actor*, f32);
s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32*);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimStopped(Actor*);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
f32 time_getDelta(void);
u32 character_getActiveIndex(void);
void actor_updateModelAnimation(Actor *);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chbosskogsdoor_Anim;

void chbosskogsdoor_actor3FD_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chbosskogsdoor_actor3FD_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chbosskogsdoor_actor3FD_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chbosskogsdoor_actor3FC_update(Actor *actor);
void *func_80108ED0();
void chbosskogsdoor_actor3FC_init(void *arg0);
s32 chbosskogsdoor_actor3FC_eventHandler(Actor *actor, s32 arg1, s32 arg2);

s32 D_808008B0_chbosskogsdoor[14] = {
    0x001D09CD, 0x001BFC18, 0xFCE0002D, 0x012C0190, 0x00161100, 0x00180000, 0x00041E00, 0x23000022,
    0x00400059, 0x00190033, 0x00150000, 0x00CC002B, 0x00800080, 0x00000000,
};

s32 D_808008E8_chbosskogsdoor[4] = { 0x00130528, 0x000A00C0, 0x000100C8, 0x17700000 };
s32 D_808008F8_chbosskogsdoor[3] = { 0x001304A0, 0x000A0099, 0x00000000 };
s32 D_80800904_chbosskogsdoor[2] = { 0x001304CE, 0x00000000 };
s32 D_8080090C_chbosskogsdoor[3] = { 0x001304E2, 0x000A0066, 0x00000000 };

ActorData D_80800918_chbosskogsdoor = {
    /*0x0*/ 0x118,
    /*0x2*/ 0x3FD,
    /*0x4*/ 0x880,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chbosskogsdoor_actor3FD_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chbosskogsdoor_actor3FD_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x402,
    /*0x40*/ chbosskogsdoor_actor3FD_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chbosskogsdoor_Anim D_80800960_chbosskogsdoor[5] = {
    { 0.0f, 0, 0 },
    { 0.5f, 0xD4, 68 },
    { 1.0f, 0xD4, 66 },
    { 0.5f, 0xD4, 132 },
    { 0.5f, 0xD4, 132 },
};

s32 D_80800988_chbosskogsdoor[3] = { 0x00130456, 0x000A00CC, 0x00000000 };
s32 D_80800994_chbosskogsdoor[3] = { 0x0013051B, 0x000A0080, 0x00000000 };
s32 D_808009A0_chbosskogsdoor[4] = { 0x0013051C, 0x000A0133, 0x000100C8, 0x17700000 };

s32 D_808009B0_chbosskogsdoor[15] = {
    0x001D09C9, 0x002B0200, 0x03000022, 0x01000180, 0x03000400, 0x00150000, 0x0033000D, 0x00640019,
    0x00000007, 0x002CFFEC, 0x00140014, 0x00140028, 0x00140020, 0x826E6080, 0x00000000,
};

ActorData D_808009EC_chbosskogsdoor = {
    /*0x0*/ 0x119,
    /*0x2*/ 0x3FC,
    /*0x4*/ 0x87E,
    /*0x6*/ 1,
    /*0x8*/ D_80800960_chbosskogsdoor,
    /*0xC*/ chbosskogsdoor_actor3FC_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC08,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chbosskogsdoor_actor3FC_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2400,
    /*0x40*/ chbosskogsdoor_actor3FC_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chbosskogsdoor_actor3FD_init(Actor *actor) {
    if (flag_getValue(FLAG_1B8_UNK)) {
        actor->unk58 = actor->unk74_7 / 10.0f;
        func_80101FDC(actor, 9);
    } else {
        actor->unk58 = 0.0f;
    }
    actor->actorDataf[7] = actor->position[1];
}

void chbosskogsdoor_actor3FD_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->actorDataf[5])) {
                func_80101FDC(actor, 3);
                flag_setValueTrue(FLAG_1B8_UNK);
            }
            break;
        case 3:
            _subaddieaudioloop_update(actor, actor->position, 1, D_8080090C_chbosskogsdoor);
            actor->actorDataf[2] += 1200.0f * time_getDelta();
            if (actor->actorDataf[2] > -220.0f) {
                actor->actorDataf[2] = -220.0f;
                func_80101FDC(actor, 4);
            }
            particleEmitter_spawnFromCommands(actor->actorDataf, actor->actorDataf, 1.0f, 1, D_808008B0_chbosskogsdoor);
            break;
        case 4:
            _subaddieaudioloop_update(actor, actor->position, 1, D_8080090C_chbosskogsdoor);
            actor->actorDataf[1] += 1200.0f * time_getDelta();
            if (actor->actorDataf[1] > 2480.0f) {
                actor->actorDataf[1] = 2480.0f;
                func_80101FDC(actor, 5);
            }
            particleEmitter_spawnFromCommands(actor->actorDataf, actor->actorDataf, 1.0f, 1, D_808008B0_chbosskogsdoor);
            break;
        case 5:
            _subaddieaudioloop_update(actor, actor->position, 1, D_8080090C_chbosskogsdoor);
            actor->actorDataf[2] += 1200.0f * time_getDelta();
            if (actor->actorDataf[2] > 0.0f) {
                actor->actorDataf[2] = 0.0f;
                func_80101FDC(actor, 6);
            }
            particleEmitter_spawnFromCommands(actor->actorDataf, actor->actorDataf, 1.0f, 1, D_808008B0_chbosskogsdoor);
            break;
        case 6:
            _subaddieaudioloop_update(actor, actor->position, 1, D_8080090C_chbosskogsdoor);
            actor->actorDataf[1] -= 1200.0f * time_getDelta();
            if (actor->actorDataf[1] < 2204.0f) {
                func_80101FDC(actor, 7);
                _subaddieaudioquick_playSound(actor, actor->position, D_80800904_chbosskogsdoor);
                _subaddieaudioloop_freeActorSource(actor);
            }
            particleEmitter_spawnFromCommands(actor->actorDataf, actor->actorDataf, 1.0f, 4, D_808008B0_chbosskogsdoor);
            break;
        case 7:
            if (timer_reachedValueInc(&actor->unk58, actor->unk74_7 / 10.0f)) {
                func_80101FDC(actor, 8);
                _subaddieaudioloop_freeActorSource(actor);
                _subaddieaudioquick_playSound(actor, actor->position, D_808008F8_chbosskogsdoor);
            } else {
                _subaddieaudioloop_update(actor, actor->position, 1, D_808008E8_chbosskogsdoor);
            }
            break;
        case 8:
            break;
        case 9:
            func_80103110(actor, 0);
            break;
    }
    actor->position[1] = actor->actorDataf[7] + ml_map_f(actor->unk58, 0.0f, actor->unk74_7 / 10.0f, 0.0f, actor_getModelHeight(actor));
}

s32 chbosskogsdoor_actor3FD_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    if (arg1 == 0x49) {
        if (arg2 == 0x40) {
            _capod_entrypoint_13(actor->marker, NULL, 1, 0x930);
            func_80101FDC(actor, 2);
            ml_vec3f_assign_value(actor->actorDataf, -7472.0f, 2405.0f, -1240.0f);
            actor->actorDataf[5] = 5.0f;
            return 1;
        }
        return 0;
    }
    return 0;
}

ActorData* chbosskogsdoor_actor3FD_getActorData()
{
    return &D_80800918_chbosskogsdoor;
}

void chbosskogsdoor_actor3FC_init(void *arg0) {
    if (flag_getValue(FLAG_1B8_UNK) != 0) {
        func_80102424(arg0, 4);
        ((Actor *)(arg0))->unk74_30 = 1;
        return;
    }
    func_80102424(arg0, 1);
}

void chbosskogsdoor_actor3FC_update(Actor *actor) {
    f32 position[3];

    switch (actor->unk70_10) {
        case 1:
            if (actor->unk64_20) {
                func_80102424(actor, 2);
                _subaddieaudioquick_playSound(actor, actor->position, D_80800994_chbosskogsdoor);
                actor->actorDataf[4] = 0.0f;
            } else {
                func_80103110(actor, 0);
            }
            break;
        case 2:
            if (actor_isAnimAt(actor, 0.35f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80800988_chbosskogsdoor);
            } else if (actor_isAnimAt(actor, 0.4f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808009A0_chbosskogsdoor);
                particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 4, D_808009B0_chbosskogsdoor);
            }
            if (actor_getAnimTimer(actor) > 0.4f) {
                ml_vec3f_assign_value(position, -247.0f, actor->actorDataf[4] + 150.0f, 1720.0f);
                actor->actorDataf[4] += 1200.0f * time_getDelta();
                particleEmitter_spawnFromCommands(position, position, 1.0f, 2, D_808008B0_chbosskogsdoor);
            }
            if (actor_isAnimStopped(actor)) {
                actor->unk58 = 2.0f;
                func_80102424(actor, 3);
            }
            break;
        case 3:
        case 4:
            break;
    }
}

s32 chbosskogsdoor_actor3FC_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x91:
            if (character_includedInTransformMask(character_getActiveIndex(), 0x40)) {
                if (flag_getValue(FLAG3_A06_UNK) && actor->unk70_10 == 1) {
                    actor->unk64_20 = TRUE;
                    func_80103110(actor, 1);
                    _capod_entrypoint_13(actor->marker, 0, 0x18, 0x810);
                    return 1;
                }
            } else if (!actor->unk74_30) {
                _subaddiedialog_show(actor->marker, 0x1354, 6, actor->position, 0);
                actor->unk74_30 = TRUE;
            }
            return 1;
        case 0x95:
            func_80102424(actor, actor->unk70_10);
            actor_updateModelAnimation(actor);
            return 1;
        case 0xB:
            if (arg2 == 0x18) {
                _capod_entrypoint_14();
                func_80102424(actor, 4);
                _glcutDll_startCutscene(0x10F, 0x40);
                return 4;
            }
            return 3;
    }
    return 0;
}

ActorData* chbosskogsdoor_actor3FC_getActorData()
{
    return &D_808009EC_chbosskogsdoor;
}
