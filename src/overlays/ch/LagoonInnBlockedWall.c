#include "common.h"
#include "gameflags.h"
s32 timer_reachedZero(f32 *);
s32 character_getActiveIndex(void);
s32 map_getCurrent(void);
s32 character_setControlState(s32, s32);
void _glcutDll_startCutscene(s32, s32);
void _chexploder_queueAtPosition(Actor *, f32 *, s32);
void flag_setValueTrue(GameFlag);
void actor_disableCollision(Actor *);
void actor_mark_delete(Actor *);
void func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void func_800C4AF0(f32 *, s32 *);
void character_setControlStateWithPosition(s32, s32, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chLagoonInnBlockedWall_arg2;

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 Model;
    s16 unk6;
    void *unk8;
    void (*update)(Actor *);
    void (*unk10)(Actor *);
    void (*unk14)(Actor *, GraphicsBuffers *);
    u16 unk18;
    u16 unk1A;
    f32 unk1C;
    s16 unk20;
    u16 unk22;
    s16 unk24;
    s16 unk26;
    void (*unk28)(Actor *);
    void *(*unk2C)(void);
    u16 unk30;
    u16 unk32;
    void (*unk34)(Actor *);
    Actor *(*unk38)(void *, s32, void *, s32, Prop *);
    void (*unk3C)(Actor *);
    s32 (*eventHandler)(Actor *, ActorEventId, s32);
    s16 unk44;
    s16 unk46;
} Struct_chLagoonInnBlockedWall_Data;

void chLagoonInnBlockedWall_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chLagoonInnBlockedWall_init();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chLagoonInnBlockedWall_eventHandler(Actor *actor, s32 arg1, Struct_chLagoonInnBlockedWall_arg2 arg2);
void func_80102EC0(Actor *);
void _bsbtrot_ttrotWalk_init(Actor *);
s32 chLagoonInnBlockedWall_spawnBreakEffects(Actor *this, s32 arg1, s32 arg2);

s32 D_80800400_chLagoonInnBlockedWall[27] = {
    0x0610001D, 0x09DD002B, 0x02000300, 0x00220180, 0x02000480, 0x06000015, 0x00000026, 0x00190000,
    0x0007002D, 0x00320064, 0x0020DEA7, 0x71C0000A, 0xFF9C0019, 0xFF9C0064, 0x004B0064, 0x061A1910,
    0x001D06A0, 0x0014002D, 0x01900258, 0x001BFCE0, 0xFDA80022, 0x00B300CC, 0x00B300B3, 0x001E0032,
    0x0032000D, 0x004B191A, 0x00000000,
};

s32 D_8080046C_chLagoonInnBlockedWall[5] = { 0x00130413, 0x000A00E6, 0x00166D60, 0x00011964, 0x19640000 };

ActorData D_80800480_chLagoonInnBlockedWall = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x488,
    /*0x4*/ 0x8EF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chLagoonInnBlockedWall_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0x3A9,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x400,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chLagoonInnBlockedWall_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chLagoonInnBlockedWall_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808004C8_chLagoonInnBlockedWall[19] = {
    0x002CFE5C, 0x019AFE5C, 0x01E0035C, 0x01E0001B, 0xFB50FC18, 0x001EFFEC, 0x00140024, 0x00350063,
    0x002A0000, 0x000200CC, 0x01330015, 0x00000059, 0x00160004, 0x001D09EA, 0x00190001, 0x00060027,
    0xFED4FED4, 0x012C012C, 0x00000000,
};

s32 D_80800514_chLagoonInnBlockedWall[5] = { 0x00130413, 0x000D00E6, 0x01000001, 0x03E81964, 0x00000000 };

s32 D_80800528_chLagoonInnBlockedWall[9] = {
    0x000C0050, 0x00230300, 0x002B0180, 0x01A60015, 0x00B300CC, 0x001D09BB, 0x00180000, 0x00090C00,
    0x0C000000,
};

s32 D_8080054C_chLagoonInnBlockedWall[9] = {
    0x001D06A3, 0x0014002D, 0x02580320, 0x00220066, 0x00800033, 0x004C001E, 0x00140014, 0x000D003C,
    0x00000000,
};

Struct_chLagoonInnBlockedWall_Data D_80800570_chLagoonInnBlockedWall = { 886, 0x491, 0x6AA, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f, 937, 0, 0, 0x800, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C, _bsbtrot_ttrotWalk_init, chLagoonInnBlockedWall_spawnBreakEffects, 0, 0 };

void chLagoonInnBlockedWall_update(Actor *actor) {
    f32 position[3];

    switch (actor->unk70_10) {
        case 3:
            if (timer_reachedZero(&actor->unk58)) {
                ml_vec3f_copy(position, actor->position);
                ml_translateAngleDist(position, actor->rotation[1], -100.0f);
                _chexploder_queueAtPosition(actor, position, 3);
                flag_setValueTrue(FLAG_3A9_PHYSICAL_JRL_SecretWallDestroyed);
            }
            break;
        case 2:
            if (timer_reachedZero(&actor->unk58)) {
                character_setControlState(character_getActiveIndex(), 0);
                _glcutDll_startCutscene(0x1A7, 0x32);
                actor_mark_delete(actor);
            }
            break;
    }
}

void chLagoonInnBlockedWall_init()
{
    actor_enableMarkerCollision();
}

s32 chLagoonInnBlockedWall_eventHandler(Actor *actor, s32 arg1, Struct_chLagoonInnBlockedWall_arg2 arg2) {
    f32 position[3];

    switch (arg1) {
        case 0x49:
            if (_glcutDll_isCutsceneActive(0x32)) {
                actor->unk58 = 0.4f;
                func_80103110(actor, 1);
                func_80101FDC(actor, 3);
                _capod_entrypoint_13(actor->marker, 0, 0x1C, 0x910);
                return 1;
            }
            break;
        case 0x5:
            actor_disableCollision(actor);
            ml_vec3f_copy(position, actor->position);
            ml_translateAngleDist(position, actor->rotation[1], 100.0f);
            _chexploder_queueAtPosition(actor, position, 3);
            character_setControlStateWithPosition(character_getActiveIndex(), 2, actor->position);
            return 1;
        case 0x90:
            if (map_getCurrent() == 0xED) {
                func_80101FDC(actor, 2);
                func_80103110(actor, 1);
                actor->unk58 = 0.8f;
            } else {
                actor_mark_delete(actor);
            }
            func_800BABB8(0, actor->position, actor->position, actor->scale, D_80800400_chLagoonInnBlockedWall);
            func_800C4AF0(actor->position, D_8080046C_chLagoonInnBlockedWall);
            return 1;
    }
    return 0;
}

ActorData* chLagoonInnBlockedWall_getActorData()
{
    return &D_80800480_chLagoonInnBlockedWall;
}
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void actor_spawnDustPuffs(Actor *, s32, s32, s32, f32, s32, s32, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void actor_mark_delete(Actor *);
void ml_vec3f_copy(f32 *, f32 *);

void chLagoonInnBlockedWall_removeWithEffects(Actor *actor, s32 arg1) {
    f32 pos[3];

    ml_vec3f_copy(pos, actor->position);
    pos[1] += 80.0f;
    particleEmitter_spawnFromCommands(pos, NULL, actor->scale * 1.2f, 8, D_80800528_chLagoonInnBlockedWall);
    particleEmitter_spawnFromCommands(pos, NULL, actor->scale * 1.2f, 0x10, D_808004C8_chLagoonInnBlockedWall);
    particleEmitter_spawnFromCommands(pos, pos, actor->scale, 0xF, D_8080054C_chLagoonInnBlockedWall);
    actor_spawnDustPuffs(actor, 8, -0x28, 0xC8, 1.85f, 0xB4, 0x3C, 0x50);
    _subaddieaudioquick_playSound(actor, pos, D_80800514_chLagoonInnBlockedWall);
    actor_mark_delete(actor);
    event_sendToActorsOfType(0x488, 5, 0);
}

s32 chLagoonInnBlockedWall_spawnBreakEffects(Actor *this, s32 arg1, s32 arg2) {
    s32 *unused = &arg2;

    if (arg1 == 0x40) {
        chLagoonInnBlockedWall_removeWithEffects(this, arg2);
        return 1;
    }
    return 0;
}

ActorData* chLagoonInnBlockedWall_entrypoint_1()
{
    return (ActorData *)&D_80800570_chLagoonInnBlockedWall;
}
