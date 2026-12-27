#include "common.h"
#include "gameflags.h"
#include "props.h"

typedef struct {
    f32 time;
    f32 value;
    u8 unk8;
} Struct_chfantasysafe_key;

s32 _subaddiedialog_tryStartDialogSet(Actor *, f32 *, s32 *, s32 *, s32);
s32 timer_reachedZero_dupe(f32 *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void flag_setValueTrue(s32);
void _subaddieaudioloop_freeActorSource(Actor *);
void func_800FC6B0(s32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void func_80103110(Actor *, u32);
f32 timer_countUp(f32 *);
void gcsfx_playPacked(u32);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
f32 ml_mapNormal_f(f32, f32, f32);
s32 actor_getBoneOverrides(ActorMarker *, u32);
void boneList_addRotation(s32, u8, f32, f32, f32, f32);
int func_800DB9B0(void);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 actor_preDraw(Actor *);
void modelRender_setAppendageVisibility(s32, s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 _glcutDll_isSpecialCutsceneActive();
void func_80101FDC(Actor*, u32);
s32 flag_getValue(s32 index);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfantasysafe_Anim;

void chfantasysafe_update(Actor *actor);
void func_80105834(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chfantasysafe_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfantasysafe_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void player_pushOutOfActorSphere(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);

Struct_chfantasysafe_Anim D_80800960_chfantasysafe[7] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x4A, 68 },
    { 1.0f, 0x4A, 68 },
    { 1.0f, 0x4A, 68 },
    { 1.0f, 0x4A, 68 },
    { 1.0f, 0x4A, 68 },
    { 1.0f, 0x4A, 68 },
};

f32 D_80800998_chfantasysafe[5] = { 135.0f, 720.0f, 320.0f, 640.0f, 120.0f };

s32 D_808009AC_chfantasysafe[10] = {
    0x00000001, 0x13DB0100, 0x00000601, 0x13DC0200, 0x00000200, 0x14570100, 0x00000400, 0x14580100,
    0xFFFEDFFF, 0x120B0300,
};

s32 D_808009D4_chfantasysafe[2] = { 0x001304C7, 0x00000000 };
s32 D_808009DC_chfantasysafe[6] = { 0x03880000, 0x03E80069, 0x0000000F, 0x00000100, 0x00130521, 0x00000000 };
u32 D_808009F4_chfantasysafe[2] = { 0x00130507, 0x00000000 };
u32 D_808009FC_chfantasysafe[3] = { 0x001304A1, 0x000A0099, 0x00000000 };

Struct_chfantasysafe_key D_80800A08_chfantasysafe[12] = {
    { 0.0f, 0.0f, 0 },
    { 2.0f, 1.0f, 1 },
    { 2.5f, 0.0f, 0 },
    { 3.0f, 0.25f, 2 },
    { 3.5f, 0.0f, 0 },
    { 4.0f, 0.5f, 4 },
    { 4.5f, 0.0f, 0 },
    { 5.0f, 0.75f, 8 },
    { 5.5f, 0.0f, 0 },
    { 6.25f, 1.0f, 0 },
    { 7.0f, 0.0f, 15 },
    { 100.0f, 0.0f, 15 },
};

u32 D_80800A98_chfantasysafe[2] = { 0x00130507, 0x00000000 };

ActorData D_80800AA0_chfantasysafe = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x417,
    /*0x4*/ 0x8DA,
    /*0x6*/ 1,
    /*0x8*/ D_80800960_chfantasysafe,
    /*0xC*/ chfantasysafe_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0xC20,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfantasysafe_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chfantasysafe_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800AE8_chfantasysafe = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x50D,
    /*0x4*/ 0x930,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ player_pushOutOfActorSphere,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x12C,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfantasysafe_init(Actor *actor) {
    ml_vec3f_assign_value(actor->position, 4539.4f, -748.6f, 2277.6f);
    if (_glcutDll_isSpecialCutsceneActive()) {
        actor->unk79_4 = 0;
        actor->actorData[4] = 0;
        actor->unk50 = actor->actorDataf[3] = actor->actorDataf[7] = 0.0f;
        actor->unk54 = 0.0f;
        actor->unk58 = 0.0f;
        actor->rotation[1] = 228.0f;
        func_80101FDC(actor, 6);
    } else if (flag_getValue(FLAG_38D_PHYSICAL_CCL_SUPERSTASH_OPENED)) {
        actor->rotation[1] = 360.0f;
        actor->unk50 = 0.0f;
        actor->unk54 = 110.0f;
        func_80101FDC(actor, 5);
    } else {
        actor->unk50 = actor->actorDataf[3] = actor->actorDataf[7] = D_80800998_chfantasysafe[(flag_getValue(FLAG_389_PHYSICAL_CCL_SUPERSTASH_HIT_1_SWITCH) ? 1 : 0) + (flag_getValue(FLAG_38A_PHYSICAL_CCL_SUPERSTASH_HIT_9_SWITCH) ? 1 : 0) + (flag_getValue(FLAG_38B_PHYSICAL_CCL_SUPERSTASH_HIT_8_SWITCH) ? 1 : 0) + (flag_getValue(FLAG_38C_PHYSICAL_CCL_SUPERSTASH_HIT_4_SWITCH) ? 1 : 0)];
        actor->unk54 = 0.0f;
        actor->rotation[1] = 228.0f;
    }
}

void chfantasysafe_update(Actor *actor) {
    s32 door;
    s32 song;
    f32 progress;

    switch (actor->unk70_10) {
        case 1:
            _subaddiedialog_tryStartDialogSet(actor, actor->position, D_808009DC_chfantasysafe, D_808009AC_chfantasysafe, 5);
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                if ((flag_getValue(FLAG_389_PHYSICAL_CCL_SUPERSTASH_HIT_1_SWITCH) ? 1 : 0) + (flag_getValue(FLAG_38A_PHYSICAL_CCL_SUPERSTASH_HIT_9_SWITCH) ? 1 : 0) + (flag_getValue(FLAG_38B_PHYSICAL_CCL_SUPERSTASH_HIT_8_SWITCH) ? 1 : 0) + (flag_getValue(FLAG_38C_PHYSICAL_CCL_SUPERSTASH_HIT_4_SWITCH) ? 1 : 0) >= 3) {
                    actor->unk58 = 1.0f;
                    func_80101FDC(actor, 3);
                    song = 0x10;
                    _subaddiedialog_show(actor->marker, 0x13DD, 0, actor->position, 0);
                } else {
                    func_80101FDC(actor, 1);
                    song = 0xE;
                }
                flag_setValueTrue(actor->unk6C_0 + FLAG_389_PHYSICAL_CCL_SUPERSTASH_HIT_1_SWITCH);
                _subaddieaudioloop_freeActorSource(actor);
                func_800FC6B0(song);
                actor->unk50 = actor->actorDataf[7] = actor->actorDataf[3];
            } else {
                _subaddieaudioloop_update(actor, actor->position, 1, D_808009F4_chfantasysafe);
                actor->unk50 = ml_map_f(actor->unk58, 2.0f, 0.0f, actor->actorDataf[7], actor->actorDataf[3]);
            }
            break;
        case 3:
            actor->unk54 = ml_map_f(actor->unk58, 1.0f, 0.0f, 0.0f, 110.0f);
            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor->unk54 = 110.0f;
                actor->unk58 = 3.0f;
                func_80101FDC(actor, 4);
                _subaddieaudioquick_playSound(actor, actor->position, D_808009D4_chfantasysafe);
            }
            break;
        case 4:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_80101FDC(actor, 5);
                flag_setValueTrue(FLAG_38D_PHYSICAL_CCL_SUPERSTASH_OPENED);
                _subaddieaudioloop_freeActorSource(actor);
                _subaddieaudioquick_playSound(actor, actor->position, D_808009D4_chfantasysafe);
            } else {
                _subaddieaudioloop_update(actor, actor->position, 1, D_808009FC_chfantasysafe);
            }
            actor->rotation[1] = ml_map_f(actor->unk58, 3.0f, 0.0f, 228.0f, 360.0f);
            break;
        case 5:
            func_80103110(actor, 0);
            break;
        case 6:
            timer_countUp(&actor->unk58);
            if (actor->unk58 > D_80800A08_chfantasysafe[actor->actorData[4] + 1].time) {
                actor->actorData[4]++;
                if (D_80800A08_chfantasysafe[actor->actorData[4]].value == 0.0f) {
                    gcsfx_playPacked(0x66538CA0);
                    gcsfx_playPacked(0x4CB38CA1);
                } else {
                    gcsfx_playPacked(0x66538CA1);
                }
                actor->unk79_4 = D_80800A08_chfantasysafe[actor->actorData[4]].unk8;
            }
            progress = ml_mapEaseInOut_f(actor->unk58, D_80800A08_chfantasysafe[actor->actorData[4]].time, D_80800A08_chfantasysafe[actor->actorData[4] + 1].time, D_80800A08_chfantasysafe[actor->actorData[4]].value, D_80800A08_chfantasysafe[actor->actorData[4] + 1].value);
            actor->rotation[1] = ml_mapNormal_f(progress, 228.0f, 360.0f);
            actor->unk54 = ml_mapNormal_f(progress, 0.0f, 110.0f);
            actor->unk50 = ml_mapNormal_f(progress, 0.0f, 360.0f);
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800A98_chfantasysafe);
            break;
    }
    door = actor_getBoneOverrides(actor->marker, 2);
    if (door) {
        boneList_addRotation(door, 0x2A, 1.0f, 0, 0.0f, actor->unk54);
        boneList_addRotation(door, 0x2B, 1.0f, 0, 0.0f, actor->unk50);
    }
}

s32 chfantasysafe_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    s32 index;
    s32 sound;

    switch (arg1) {
        case 0x49:
            index = arg2 - 0x51;
            sound = (func_800DB9B0() ? 0x100 : 0) | 0x810;
            if (index < 4 && index >= 0) {
                actor->unk58 = 2.0f;
                func_80101FDC(actor, 2);
                actor->unk6C_0 = index;
                actor->actorDataf[7] = actor->unk50 = D_80800998_chfantasysafe[index];
                actor->actorDataf[3] = D_80800998_chfantasysafe[index + 1];
                if ((flag_getValue(FLAG_389_PHYSICAL_CCL_SUPERSTASH_HIT_1_SWITCH) ? 1 : 0) + (flag_getValue(FLAG_38A_PHYSICAL_CCL_SUPERSTASH_HIT_9_SWITCH) ? 1 : 0) + (flag_getValue(FLAG_38B_PHYSICAL_CCL_SUPERSTASH_HIT_8_SWITCH) ? 1 : 0) + (flag_getValue(FLAG_38C_PHYSICAL_CCL_SUPERSTASH_HIT_4_SWITCH) ? 1 : 0) >= 3) {
                    _capod_entrypoint_13(actor->marker, NULL, 0, sound);
                } else {
                    _capod_entrypoint_13(actor->marker, NULL, 2, sound);
                }
                return 1;
            }
            return 0;
        case 0x1F:
            actor_preDraw(actor);
            if (_glcutDll_isSpecialCutsceneActive()) {
                modelRender_setAppendageVisibility(1, actor->unk79_4 & 1 ? 1 : 0);
                modelRender_setAppendageVisibility(2, actor->unk79_4 & 2 ? 1 : 0);
                modelRender_setAppendageVisibility(3, actor->unk79_4 & 4 ? 1 : 0);
                modelRender_setAppendageVisibility(4, actor->unk79_4 & 8 ? 1 : 0);
            } else {
                modelRender_setAppendageVisibility(1, flag_getValue(FLAG_389_PHYSICAL_CCL_SUPERSTASH_HIT_1_SWITCH) ? 1 : 0);
                modelRender_setAppendageVisibility(2, flag_getValue(FLAG_38A_PHYSICAL_CCL_SUPERSTASH_HIT_9_SWITCH) ? 1 : 0);
                modelRender_setAppendageVisibility(3, flag_getValue(FLAG_38B_PHYSICAL_CCL_SUPERSTASH_HIT_8_SWITCH) ? 1 : 0);
                modelRender_setAppendageVisibility(4, flag_getValue(FLAG_38C_PHYSICAL_CCL_SUPERSTASH_HIT_4_SWITCH) ? 1 : 0);
            }
            return 1;
        default:
            return 0;
    }
}

ActorData* chfantasysafe_actor417_getActorData()
{
    return &D_80800AA0_chfantasysafe;
}

ActorData* chfantasysafe_actor50D_getActorData()
{
    return &D_80800AE8_chfantasysafe;
}
