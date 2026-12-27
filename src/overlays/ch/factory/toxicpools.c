#include "common.h"
#include "gameflags.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
} Struct_factory_toxicpools_sp1C;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xC];
} Struct_chfactorytoxicpools_3;

typedef struct {
    s16 unk0;
    s16 pad2;
    f32 unk4[3];
    f32 unk10[3];
} Struct_chfactorytoxicpools_57C_e;

typedef struct {
    s16 unk0;
    s16 unk2;
    Struct_chfactorytoxicpools_57C_e entries[1];
} Struct_chfactorytoxicpools_57C;

extern s32 _chfactorytoxicpools_adjustHeight;

s32 gcbound_findPointInRegion(f32 *, s32, s32);
void *actor_getAdditionalMem(Actor *, u32);
void _chswitch_update(Actor *);
s32 timer_reachedZero(f32 *);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
void func_80103110(Actor *, u32);
s32 actor_disableCollision(Actor *);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void func_800C4AF0(f32 *, void *);
s32 mapModel_getSectionId(s32);
void _idworldmake_replaceId(s32, s32, s32, s32);
s32 _chswitch_actor33F_eventHandler(Actor *, s32, s32);
void _chswitch_updateTimedState(Actor *);
void character_setControlState(s32, s32);
void character_setControlStateWithPosition(s32, s32, f32 *);
void _capod_entrypoint_14(void);
void _glcutDll_startCutscene(s32, u32);
s32 character_isInToxicWater(s32);
s32 character_getMoveCategory(s32);
s32 character_getMovementMode(s32);
s32 character_checkInterruptWithPositionAndValue(s32, s32, f32 *, s32);
void func_80101FDC(Actor *, u32);
f32 character_getGroundHeight(s32);
void ml_vec3f_copy(f32 *, f32 *);
s32 character_getCurrentHealth(s32);
s32 _gccubesearch_findPropsByActorId(s32, void **, s32);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
s32 func_800CBC3C(f32 *);
void ml_vec3f_clear(f32 vec[3]);
s32 _subaddieaudioquick_playSound(s32, s32 *, s32 *);
s32 character_getActiveIndex();
s32 character_getCoords(s32, s32 *);
s32 particleEmitter_spawnFromCommands(s32 *, s32 *, s32, s32, s32 *);
s32 ml_vec3f_sum(s32 *, s32 *, s32 *);

void chfactorytoxicpools_updateId(Actor *arg0);
void chfactorytoxicpools_startGlide(s32 *arg0);
void chfactorytoxicpools_spawnParticles(s32 arg0);

extern u8 D_8011A270[];
void chfactorytoxicpools_actor3C4_update(Actor *actor);
void func_80102EC0(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chfactorytoxicpools_actor3C4_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfactorytoxicpools_actor3C4_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chfactorytoxicpools_actor3C5_update(Actor *actor);
void *_chswitch_getContactCallbacks();
void chfactorytoxicpools_actor3C5_init(s32 arg0);
s32 chfactorytoxicpools_actor3C5_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chfactorytoxicpools_actor432_update(Actor *actor);
void func_8010A730(Actor *, GraphicsBuffers *);
void chfactorytoxicpools_actor432_init(Actor *this);

ActorData D_80800940_chfactorytoxicpools = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x3C4,
    /*0x4*/ 0x7C1,
    /*0x6*/ 1,
    /*0x8*/ D_8011A270,
    /*0xC*/ chfactorytoxicpools_actor3C4_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0x8,
    /*0x34*/ chfactorytoxicpools_actor3C4_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chfactorytoxicpools_actor3C4_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800988_chfactorytoxicpools = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x3C5,
    /*0x4*/ 0x749,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A298,
    /*0xC*/ chfactorytoxicpools_actor3C5_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x80C,
    /*0x28*/ NULL,
    /*0x2C*/ _chswitch_getContactCallbacks,
    /*0x30*/ 0,
    /*0x32*/ 0x8,
    /*0x34*/ chfactorytoxicpools_actor3C5_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2410,
    /*0x40*/ chfactorytoxicpools_actor3C5_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808009D0_chfactorytoxicpools = {
    /*0x0*/ 0x34,
    /*0x2*/ 0x432,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactorytoxicpools_actor432_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0xE4,
    /*0x32*/ 0,
    /*0x34*/ chfactorytoxicpools_actor432_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2602,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800A18_chfactorytoxicpools[8] = { 0x0013056A, 0x0018000A, 0x00C0000C, 0x00000733, 0x00C0010C, 0x00150033, 0x074C0080, 0x00140000 };

s32 D_80800A38_chfactorytoxicpools[15] = {
    0x001D095C, 0x002C0000, 0x001E0000, 0x0000003C, 0x0000001B, 0x000A0014, 0x00220019, 0x0033000C,
    0x00190015, 0x003300CC, 0x000B0014, 0x00780014, 0xFFFB002B, 0x01CC0233, 0x00000000,
};

s32 D_80800A74_chfactorytoxicpools[15] = {
    0x001D09DD, 0x001B002B, 0x0046002D, 0x001D0030, 0x000B0012, 0x002D001E, 0x00000020, 0xC6FF97A5,
    0x00160200, 0x00150033, 0x00B3002B, 0x02020268, 0x002200CC, 0x013301CC, 0x02330000,
};

s32 D_80800AB0_chfactorytoxicpools[6] = { 0x001304DC, 0x000D0100, 0x014C0015, 0x00000080, 0x00660002, 0x00000000 };
s32 D_80800AC8_chfactorytoxicpools[3] = { 0x00000000, 0xC3020000, 0x00000000 };

ActorData* chfactorytoxicpools_actor3C4_getActorData()
{
    return &D_80800940_chfactorytoxicpools;
}

ActorData* chfactorytoxicpools_actor3C5_getActorData()
{
    return &D_80800988_chfactorytoxicpools;
}

ActorData* chfactorytoxicpools_actor432_getActorData()
{
    return &D_808009D0_chfactorytoxicpools;
}

void chfactorytoxicpools_actor3C4_init(s32 arg0) {
    Struct_factory_toxicpools_sp1C *sp1C;
    s32 sp18;

    sp1C = actor_getAdditionalMem(arg0, 1);
    sp18 = flag_getValue(FLAG_18E_UNK);
    if (_chswitch_initWithAnimation(arg0, FLAG_18E_UNK) != 0) {
        func_80103110(arg0, 0);
    }
    sp1C->unk4 = 8.0f;
    if (sp18 != 0) {
        sp1C->unk0 = 0x384;
    } else {
        sp1C->unk0 = 0;
    }
    if (sp18 != 0) {
        sp1C->unk2 = 2;
    } else {
        sp1C->unk2 = 0;
    }
    if (sp18 != 0) {
        actor_disableCollision(arg0);
    }
}

void chfactorytoxicpools_actor3C4_update(Actor *actor) {
    Struct_factory_toxicpools_sp1C *pool = actor_getAdditionalMem(actor, 1);
    s32 done;

    switch (pool->unk2) {
        case 0:
            _chswitch_update(actor);
            break;
        case 1:
            done = timer_reachedZero(&pool->unk4);
            pool->unk0 = ml_mapEaseInOut_f(pool->unk4, 0.0f, 8.0f, 900.0f, 0.0f);
            if (done) {
                pool->unk2 = 2;
                func_80103110(actor, 0);
            }
            break;
    }
    chfactorytoxicpools_updateId(actor);
}

s32 chfactorytoxicpools_actor3C4_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_factory_toxicpools_sp1C *pool;

    switch (arg1) {
        case 7:
            pool = actor_getAdditionalMem(actor, 1);
            func_80103110(actor, 1);
            actor_disableCollision(actor);
            pool->unk2 = 1;
            _capod_entrypoint_13(actor->marker, 0, 0, 0x10);
            func_800C4AF0(actor->position, D_80800A18_chfactorytoxicpools);
            break;
        case 0x95:
            _idworldmake_replaceId(mapModel_getSectionId(1), 0x659, 1, 1);
            chfactorytoxicpools_updateId(actor);
        default:
            return _chswitch_actor33F_eventHandler(actor, arg1, arg2);
    }
    return 1;
}

void chfactorytoxicpools_updateId(Actor *arg0) {
    s16 *sp1C;

    sp1C = actor_getAdditionalMem(arg0, 1);
    _idwibble_setOffset(_idworld_getSectionWobbleData(mapModel_getSectionId(1), 1), *sp1C);
}

void chfactorytoxicpools_actor3C5_init(s32 arg0) {
    Struct_factory_toxicpools_sp1C *sp1C;
    s32 sp18;

    sp1C = actor_getAdditionalMem(arg0, 1);
    sp18 = flag_getValue(FLAG_166_UNK);
    _chswitch_initStateFromFlag(arg0, FLAG_166_UNK);
    sp1C->unk4 = 1.0f;
    if (sp18 != 0) {
        sp1C->unk2 = 2;
    } else {
        sp1C->unk2 = 0;
    }
    if (sp18 != 0) {
        actor_disableCollision(arg0);
    }
    actor_updateShadowFromFloor(arg0);
}

void chfactorytoxicpools_actor3C5_update(Actor *actor) {
    Struct_factory_toxicpools_sp1C *pool = actor_getAdditionalMem(actor, 1);

    switch (pool->unk2) {
        case 0:
            _chswitch_updateTimedState(actor);
            break;
        case 1:
            if (timer_reachedZero(&pool->unk4)) {
                func_80103110(actor, 0);
                pool->unk2 = 2;
                character_setControlState(character_getActiveIndex(), 0);
                _capod_entrypoint_13(actor->marker, 0, 0x12, 0x2030);
            }
            break;
    }
}

s32 chfactorytoxicpools_actor3C5_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_factory_toxicpools_sp1C *pool;

    switch (arg1) {
        case 0x95:
            chfactorytoxicpools_startGlide(actor);
            break;
        case 7:
            pool = actor_getAdditionalMem(actor, 1);
            func_80103110(actor, 1);
            actor_disableCollision(actor);
            pool->unk2 = 1;
            character_setControlStateWithPosition(character_getActiveIndex(), 2, actor->position);
            break;
        case 0xB:
            _capod_entrypoint_14();
            _glcutDll_startCutscene(0x1A7, 0x2A);
            return 4;
        default:
            return 0;
    }
    return 1;
}

void chfactorytoxicpools_startGlide(s32 *arg0) {
    s32 temp_v0;

    temp_v0 = mapModel_getSectionId(1);
    if (temp_v0 != 0) {
        _idworldmake_replaceId(temp_v0, 0x7D, 2, 1);
        _glid_applyRangeCallbacks(temp_v0, 2, &_chfactorytoxicpools_adjustHeight, *arg0);
    }
}

void chfactorytoxicpools_adjustHeight(s32 arg0, Struct_chfactorytoxicpools_3 *src, Struct_chfactorytoxicpools_3 *dst, s32 count) {
    s32 off = flag_getValue(FLAG_166_UNK) ? -300 : 0;
    Struct_chfactorytoxicpools_3 *end = src + count;

    for (; src < end; src++, dst++) {
        dst->unk2 = src->unk2 + off;
    }
}

void chfactorytoxicpools_actor432_init(Actor *this) {
    Struct_chfactorytoxicpools_57C *mem = actor_getAdditionalMem(this, 0);
    s16 *list[8];
    s32 pad;
    f32 pos[3];
    s32 i;

    mem->unk2 = _gccubesearch_findPropsByActorId(0x154, (void **)list, 8);
    for (i = 0; i < mem->unk2; i++) {
        ml_vec3s_to_vec3f(pos, list[i]);
        mem->entries[i].unk0 = func_800CBC3C(pos);
        ml_vec3f_clear(mem->entries[i].unk10);
        ml_vec3f_copy(mem->entries[i].unk4, pos);
    }
    mem->unk0 = -1;
    *(f32 *)((u8 *)this + 0x58) = 1.2f;
}

void chfactorytoxicpools_actor432_update(Actor *actor) {
    Struct_chfactorytoxicpools_57C *mem = actor_getAdditionalMem(actor, 0);
    s32 player;
    s32 i;
    f32 height;
    f32 position[3];
    s32 state;
    s32 stable;
    s32 onGround;

    switch (actor->unk70_10) {
        case 1:
            player = character_getActiveIndex();
            if (character_isInToxicWater(player)) {
                state = character_getMoveCategory(player);
                stable = character_getMovementMode(player);
                if (state != 0xC && state != 0xE && stable && timer_reachedZero(&actor->unk58)) {
                    character_checkInterruptWithPositionAndValue(player, 0x52, mem->entries[mem->unk0].unk10, 1);
                    func_80101FDC(actor, 2);
                    chfactorytoxicpools_spawnParticles(actor);
                    actor->unk58 = 2.5f;
                }
            } else {
                character_getCoords(player, position);
                for (i = 0; i < mem->unk2; i++) {
                    height = character_getGroundHeight(player);
                    if (onGround = (height != -18000.0f)) {
                        position[1] = height;
                    } else {
                        position[1] = mem->entries[i].unk10[1];
                    }
                    if (gcbound_findPointInRegion(position, mem->entries[i].unk0, 0) != -1) {
                        if (!onGround) {
                            ml_vec3f_copy(mem->entries[i].unk10, mem->entries[i].unk4);
                        } else {
                            ml_vec3f_copy(mem->entries[i].unk10, position);
                        }
                        mem->unk0 = i;
                    }
                }
                actor->unk58 = 1.2f;
            }
            break;
        case 2:
            if (timer_reachedZero(&actor->unk58)) {
                if (character_getCurrentHealth(character_getActiveIndex()) > 0) {
                    func_80101FDC(actor, 1);
                    actor->unk58 = 1.2f;
                }
            }
            break;
    }
}

void chfactorytoxicpools_spawnParticles(s32 arg0)
{
  s32 *new_var3;
  s32 *new_var5;
  s32 sp34;
  s32 *new_var4;
  s32 *new_var;
  s32 sp28;
  s32 *new_var2;
  new_var3 = &sp34;
  new_var = (new_var5 = D_80800AC8_chfactorytoxicpools);
  character_getCoords(character_getActiveIndex(), &sp28);
  particleEmitter_spawnFromCommands(&sp28, NULL, 0x3F800000 ^ 0, 8, D_80800A38_chfactorytoxicpools);
  new_var4 = &sp28;
  ml_vec3f_sum(new_var3, new_var4, new_var);
  particleEmitter_spawnFromCommands(new_var2 = &sp28, new_var3, 0x3F800000, 4, D_80800A74_chfactorytoxicpools);
  _subaddieaudioquick_playSound(arg0, new_var2, D_80800AB0_chfactorytoxicpools);
}
