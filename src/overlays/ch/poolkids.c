#include "ch/poolkids.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14[3];
    s16 unk1A[3];
    f32 unk20;
    s16 unk24;
    s16 unk26;
    s16 unk28[3];
    s16 unk2E[3];
} Struct_chpoolkids_B68;

typedef union {
    s32 word;
    struct {
        s16 id;
        s16 value;
    } half;
} Union_chpoolkids_arg2;

void _glid_applyRangeCallbacks(s32, s32, void *, ActorMarker *);
void _chpoolkids_setVertexAlpha(s32, Vtx *, Vtx *, s32, ActorMarker *);
void *modelbin_getMorphList(s32);
void _dbmorph_applyTargets(void *, void *, void *, s32, void *);
void _glidmake_getMeshBounds(s32, s32, s16 *, s16 *);
void _idworldmake_replaceId(s32, s32, s32, s32);
s32 _gcmapsects_isLoaded(s16);
s32 coords_isShortBoxVisibleWithMirror(s16 *, s16 *);

void chpoolkids_setSpawnPosition(Actor* arg0);
void chpoolkids_updatePoolState(Actor* arg0);
void chpoolkids_setDialogResult(Actor* arg0, s32 arg1, s32 arg2);
void chpoolkids_facePlayer(Actor* arg0);
void chpoolkids_spawnRipple(Actor* arg0);
void chpoolkids_spawnSplash(Actor* arg0, f32 arg1);
void chpoolkids_playSounds(Actor* arg0);
void chpoolkids_updateLoopSound(Actor* arg0);
void chpoolkids_initPoolAppearance(Actor *arg0);
void chpoolkids_spawnParticles(Actor *arg0);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chpoolkids_Anim;

void chpoolkids_actor3A3_update(Actor* arg0);
void chpoolkids_initSection(Actor* arg0);
s32 chpoolkids_updateEvent(Actor *arg0, s32 arg1, Union_chpoolkids_arg2 arg2);
void chpoolkids_actor3A4_update(Actor* arg0);
void chpoolkids_actor3CD_update(Actor *arg0);
s32 chpoolkids_actor3CD_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

s32 D_808012B0_chpoolkids[10] = {
    0x00000001, 0x10140100, 0x00000601, 0x10160200, 0x00000200, 0x10610100, 0x00000400, 0x10620100,
    0xFFFEDFFF, 0x120B0300,
};

s32 D_808012D8_chpoolkids[8] = { 0x00000201, 0x10180100, 0x00000601, 0x101A0200, 0x00000400, 0x10650100, 0xFFFEDFFF, 0x120B0300 };
s32 D_808012F8_chpoolkids[8] = { 0x00000201, 0x101C0100, 0x00000601, 0x101E0200, 0x00000400, 0x10670100, 0xFFFEDFFF, 0x120B0300 };

s32 D_80801318_chpoolkids[10] = {
    0x00000001, 0x10150100, 0x00000601, 0x10170200, 0x00000200, 0x10630100, 0x00000400, 0x10640100,
    0xFFFEDFFF, 0x120B0300,
};

s32 D_80801340_chpoolkids[8] = { 0x00000401, 0x10190100, 0x00000601, 0x101B0200, 0x00000200, 0x10660100, 0xFFFEDFFF, 0x120B0300 };
s32 D_80801360_chpoolkids[8] = { 0x00000401, 0x101D0100, 0x00000601, 0x101F0200, 0x00000200, 0x10680100, 0xFFFEDFFF, 0x120B0300 };

Struct_chpoolkids_Anim D_80801380_chpoolkids[7] = {
    { 0.0f, 0, 0 },
    { 11.33f, 0x2B9, 0 },
    { 11.33f, 0x2B9, 0 },
    { 11.33f, 0x2B9, 0 },
    { 11.33f, 0x2B9, 0 },
    { 11.33f, 0x2B9, 0 },
    { 10.9f, 0x2C0, 0 },
};

Struct_chpoolkids_Anim D_808013B8_chpoolkids[7] = {
    { 0.0f, 0, 0 },
    { 6.03f, 0x2BA, 0 },
    { 6.03f, 0x2BA, 0 },
    { 6.03f, 0x2BA, 0 },
    { 6.03f, 0x2BA, 0 },
    { 6.03f, 0x2BA, 0 },
    { 5.0f, 0x2B4, 0 },
};

ActorData D_808013F0_chpoolkids = {
    /*0x0*/ 0x30C,
    /*0x2*/ 0x3A3,
    /*0x4*/ 0x7D4,
    /*0x6*/ 1,
    /*0x8*/ D_80801380_chpoolkids,
    /*0xC*/ chpoolkids_actor3A3_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chpoolkids_initSection,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8410,
    /*0x3E*/ 0x6492,
    /*0x40*/ chpoolkids_updateEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801438_chpoolkids = {
    /*0x0*/ 0x30D,
    /*0x2*/ 0x3A4,
    /*0x4*/ 0x7D5,
    /*0x6*/ 1,
    /*0x8*/ D_808013B8_chpoolkids,
    /*0xC*/ chpoolkids_actor3A4_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chpoolkids_initSection,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8410,
    /*0x3E*/ 0x6492,
    /*0x40*/ chpoolkids_updateEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801480_chpoolkids = {
    /*0x0*/ 0x32D,
    /*0x2*/ 0x3CD,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chpoolkids_actor3CD_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x34,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2602,
    /*0x40*/ chpoolkids_actor3CD_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808014C8_chpoolkids[4] = { 0x01680000, 0x00FA00A0, 0x0000000C, 0x06320200 };
s32 D_808014D8_chpoolkids[4] = { 0x01CE0000, 0x00FA00A1, 0x0000000C, 0x06320200 };
f32 D_808014E8_chpoolkids[4] = { 140.0f, 100.0f, 100.0f, 40.0f };
f32 D_808014F8_chpoolkids[4] = { 140.0f, 150.0f, 150.0f, 40.0f };
f32 D_80801508_chpoolkids[3] = { -15700.0f, 8189.0f, -7000.0f };
f32 D_80801514_chpoolkids[3] = { -14800.0f, 8189.0f, -8000.0f };
s32 D_80801520_chpoolkids[3] = { 0x00130409, 0x000D00F3, 0x010C0000 };
u32 D_8080152C_chpoolkids[4] = { 0x00130524, 0x000D00F3, 0x010C0016, 0x46500000 };
u32 D_8080153C_chpoolkids[4] = { 0x0013041D, 0x000D00B3, 0x00CC0016, 0x46500000 };
u32 D_8080154C_chpoolkids[4] = { 0x0013055E, 0x000D00F3, 0x010C0016, 0x46500000 };
u32 D_8080155C_chpoolkids[4] = { 0x001303FF, 0x000D00F3, 0x010C0016, 0x46500000 };
u32 D_8080156C_chpoolkids[4] = { 0x00130402, 0x000D00F3, 0x010C0016, 0x5DC00000 };
u32 D_8080157C_chpoolkids[6] = { 0x3E4CCCCD, 0x3EB33333, 0x3F0A3D71, 0x3F47AE14, 0x3F7D70A4, 0xBF800000 };
s32 D_80801594_chpoolkids[3] = { 0x0013062C, 0x00164650, 0x00000000 };

s16 D_808015A0_chpoolkids[38] = {
    0x001D, 0x09DD, 0x001B, 0x01C2, 0x0226, 0x002D, 0x00C8, 0x00FA,
    0x000B, 0x0028, 0x0050, 0x000A, 0xFFF6, 0x0016, 0x0600, 0x0032,
    0x0000, 0x0033, 0x0002, 0x0027, 0xFF9C, 0xFF9C, 0x0064, 0x0064,
    0x0022, 0x0091, 0x00AB, 0x00F8, 0x010F, 0x0015, 0x000C, 0x00A6,
    0x002B, 0x0099, 0x00B3, 0x8002, 0x011A, 0x0000,
};

f32 D_808015EC_chpoolkids[3] = { -15300.0f, 8200.0f, -8200.0f };
s32 D_808015F8_chpoolkids[1] = { 0 };

ActorData* chpoolkids_actor3A3_getActorData()
{
    return &D_808013F0_chpoolkids;
}

ActorData* chpoolkids_actor3A4_getActorData()
{
    return &D_80801438_chpoolkids;
}

ActorData* chpoolkids_actor3CD_getActorData()
{
    return &D_80801480_chpoolkids;
}

void chpoolkids_initSection(Actor* arg0)
{
    u32 temp_v0;

    temp_v0 = _subaddiesect_findSection(arg0);
    arg0->actorData[6] = temp_v0;
    _subaddiesect_snapToSection(arg0, temp_v0, 1);
}

void chpoolkids_actor3A3_update(Actor* arg0)
{
    s32 pad;
    f32 temp_f0;

    if (actor_getAnimCtrl(arg0) != NULL)
    {
        if (actor_getAnimIndex(arg0) == 0x2B9)
        {
            temp_f0 = actor_getAnimTimer(arg0);
            (f32)arg0->actorData[5] = func_80013970(ml_map_f(temp_f0, 0.75f, 0.99f, 0.0f, 180.0f));
            if ((temp_f0 > 0.33f) && (temp_f0 < 0.52f))
            {
                arg0->unk74_0 = 2;
            }
            else
            {
                arg0->unk74_0 = 1;
            }
        }
        else
        {
            arg0->unk74_0 = 1;
            (f32)arg0->actorData[5] = 0;
        }
    }
    activePlayer_pushOutOfSphere(arg0->position, 60.0f, 60.0f);
    switch (arg0->unk70_10)
    {
    case 1:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_tryStartDialogSet(arg0, arg0->position, (s32)D_808014C8_chpoolkids, (s32)D_808012B0_chpoolkids, 5);
        chpoolkids_playSounds(arg0);
        return;
    case 2:
        chpoolkids_playSounds(arg0);
        return;
    case 3:
        chpoolkids_playSounds(arg0);
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            _glcutDll_finishMapTransition();
            return;
        }
    default:
        return;
    case 4:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_tryStartDialogSet(arg0, arg0->position, (s32)D_808014C8_chpoolkids, (s32)D_808012D8_chpoolkids, 4);
        chpoolkids_playSounds(arg0);
        return;
    case 5:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_tryStartDialogSet(arg0, arg0->position, (s32)D_808014C8_chpoolkids, (s32)D_808012F8_chpoolkids, 4);
        chpoolkids_playSounds(arg0);
        return;
    case 6:
        chpoolkids_spawnRipple(arg0);
        chpoolkids_spawnSplash(arg0, 0.55f);
        break;
    }
}

void chpoolkids_actor3A4_update(Actor* arg0)
{
    activePlayer_pushOutOfSphere(arg0->position, 60.0f, 60.0f);
    switch (arg0->unk70_10)
    {
    case 1:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_tryStartDialogSet(arg0, arg0->position, D_808014D8_chpoolkids, D_80801318_chpoolkids, 5);
        chpoolkids_updateLoopSound(arg0);
        return;
    case 2:
        chpoolkids_updateLoopSound(arg0);
        return;
    case 4:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_tryStartDialogSet(arg0, arg0->position, D_808014D8_chpoolkids, D_80801340_chpoolkids, 4);
        chpoolkids_updateLoopSound(arg0);
        return;
    case 5:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_tryStartDialogSet(arg0, arg0->position, D_808014D8_chpoolkids, D_80801360_chpoolkids, 4);
        chpoolkids_updateLoopSound(arg0);
        return;
    case 6:
        chpoolkids_facePlayer(arg0);
        chpoolkids_spawnRipple(arg0);
        chpoolkids_spawnSplash(arg0, 0.9f);
    default:
        return;
    }
}

s32 chpoolkids_updateEvent(Actor *arg0, s32 arg1, Union_chpoolkids_arg2 arg2) {
    s32 isCold;
    s32 isDrained;
    f32 weights[2];
    s32 model;

    switch (arg1) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            chpoolkids_setDialogResult(arg0, arg2.half.id, arg2.half.value);
            return 1;
        case 0xC:
            isCold = flag_getValue(FLAG_166_UNK);
            isDrained = flag_getValue(FLAG_167_PHYSICAL_HFP_DrainedHotPool);
            if (isCold && isDrained) {
                _subaddiedialog_show(arg0->marker, 0x1022, 6, arg0->position, 0xA0);
            } else if (isCold) {
                _subaddiedialog_show(arg0->marker, 0x1021, 6, arg0->position, 0xA0);
            } else {
                _subaddiedialog_show(arg0->marker, 0x1020, 6, arg0->position, 0xA0);
            }
            return 3;
        case 0x1F:
            model = arg2.word;
            weights[0] = weights[1] = arg0->actorDataf[5];
            _dbmorph_applyTargets(modelbin_getMorphList(model), actor_getMorphVtxBuffer(arg0, model), modelbin_getVtxList(model), 1, weights);
            actor_preDraw(arg0);
            break;
        case 0x49:
            if (arg0->unk6C_9 != 0x3A3) {
                return 0;
            }
            if (_glcutDll_isCutsceneActive(0x2A)) {
                _capod_entrypoint_13(arg0->marker, NULL, 0x1F, 0x2830);
                return 1;
            }
            if (_glcutDll_isCutsceneActive(0x29)) {
                _capod_entrypoint_13(arg0->marker, NULL, 0x2A, 0x2830);
                return 1;
            }
            return 0;
        case 0x95:
            chpoolkids_updatePoolState(arg0);
            break;
        case 0x52:
            _gcdialogcamera_setScaledView(arg0->unk6C_9 == 0x3A3 ? D_808014E8_chpoolkids : D_808014F8_chpoolkids, arg0->scale);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void chpoolkids_setSpawnPosition(Actor* arg0)
{
    func_80102424(arg0, 6);
    switch (arg0->unk6C_9)
    {
    case 0x3A3:
        ml_vec3f_copy(arg0->position, D_80801508_chpoolkids);
        break;
    case 0x3A4:
        ml_vec3f_copy(arg0->position, D_80801514_chpoolkids);
        actor_setAnimSmoothTransition(arg0, 0);
        func_80101DAC(arg0, 0);
        break;
    }
    if (_glcutDll_isSpecialCutsceneActive() == 0)
    {
        ml_translateAngleDist(arg0->position, rand_fBounded(0.0f, 359.0f), rand_fBounded(0.0f, 200.0f));
    }
    actor_updateMarkerTransform(arg0);
}

void chpoolkids_updatePoolState(Actor* arg0)
{
    s32 sp24;
    s32 sp20;
    s32 sp1C;

    sp1C = 0;
    sp24 = flag_getValue(FLAG_166_UNK);
    sp20 = flag_getValue(FLAG_167_PHYSICAL_HFP_DrainedHotPool);
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        chpoolkids_setSpawnPosition(arg0);
    }
    else if ((_glcutDll_isCutsceneActive(0x2AU) != 0) || (_glcutDll_isCutsceneActive(0x29U) != 0))
    {
        sp1C = 1;
    }
    else if ((sp24 != 0) && (sp20 == 0))
    {
        func_80102424(arg0, 4);
    }
    else if ((sp24 == 0) && (sp20 != 0))
    {
        func_80102424(arg0, 5);
    }
    else if ((sp24 != 0) && (sp20 != 0))
    {
        chpoolkids_setSpawnPosition(arg0);
    }
    if (sp1C != 0)
    {
        flag_setValueFalse(FLAG_168_UNK);
        flag_setValueFalse(FLAG_1CE_UNK);
    }
}

void chpoolkids_setDialogResult(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x1020:
    case 0x1021:
        _capod_entrypoint_14();
        _glcutDll_finishMapTransition();
        return;
    case 0x1022:
        collectable_setJiggySpawnedAndCollected(0x22U, TYPE_1_JIGGY, 0U);
        arg0->unk58 = 4.5f;
        func_80102424(arg0, 3);
        return;
    default:
        func_80102424(arg0, arg0->actorData[4]);
        return;
    }
}

void chpoolkids_facePlayer(Actor* arg0)
{
    f32 sp1C[3];

    if (_glcutDll_isSpecialCutsceneActive() == 0)
    {
        func_8010D600(sp1C);
        arg0->unk54 = func_80102D78(arg0, sp1C);
        func_80102BF8(arg0, 0.15f, 4.0f, 120.0f);
    }
}

void chpoolkids_spawnRipple(Actor* arg0)
{
    timer_reachedZero(&arg0->unk58);
    if (arg0->unk58 <= 0.0f)
    {
        _fxripple_spawnAndEmit(3, arg0->position);
        arg0->unk58 = rand_fBounded(0.6f, 1.2f);
    }
}

void chpoolkids_spawnSplash(Actor* arg0, f32 arg1)
{
    f32 sp34[3];
    s32 temp_v0;

    if (actor_isAnimAt(arg0, arg1) != 0)
    {
        ml_vec3f_copy(sp34, arg0->position);
        _subaddieaudioquick_playSound(arg0, sp34, D_80801520_chpoolkids);
        _fxripple_spawnAndEmit(3, sp34);
        _fxsplash25d_spawn(sp34);
        temp_v0 = _fxsplash_spawn(sp34, 35.0f);
        particleEmitter_setVelocityRange(temp_v0, -0x15E, 0x12C, -0x15E, 0x15E, 0x1F4, 0x15E);
        particleEmitter_emitN(temp_v0, 6);
        particleEmitter_setVelocityRange(temp_v0, -0x96, 0x1F4, -0x96, 0x96, 0x320, 0x96);
        particleEmitter_emitN(temp_v0, 6);
        sp34[1] -= 30.0f;
        temp_v0 = _fxairbub_spawnBubbles(sp34, 20.0f, arg0->position[1], 1.0f);
        particleEmitter_setVelocityRange(temp_v0, -0x3C, -0xFA, -0x3C, 0x3C, -0x96, 0x3C);
        particleEmitter_emitN(temp_v0, 4);
    }
}

void chpoolkids_playSounds(Actor* arg0)
{
    f32* temp_s1;

    temp_s1 = arg0->position;
    _subaddieaudioquick_playAtAnimTime(arg0, temp_s1, D_8080152C_chpoolkids, 0.4f);
    _subaddieaudioquick_playAtAnimTime(arg0, temp_s1, D_8080153C_chpoolkids, 0.18f);
    _subaddieaudioquick_playAtAnimTime(arg0, temp_s1, D_8080154C_chpoolkids, 0.73f);
    _subaddieaudioquick_playAtAnimTime(arg0, temp_s1, D_8080155C_chpoolkids, 0.77f);
}

void chpoolkids_updateLoopSound(Actor* arg0)
{
    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_8080156C_chpoolkids, D_8080157C_chpoolkids);
}

void chpoolkids_actor3CD_update(Actor *arg0) {
    Struct_chpoolkids_B68 *temp_s0;
    s32 temp_t6;
    s32 sp34;
    s32 sp30;
    s32 sp2C;

    temp_s0 = actor_getAdditionalMem(arg0, 0);
    if (_gcmapsects_isLoaded(temp_s0->unk0)) {
        temp_t6 = temp_s0->unk10 == 0;
        if (temp_t6 || (!temp_t6 && arg0->unk5F != 0)) {
            _subaddieaudioloop_updateNear(arg0, (s32) arg0->position, temp_t6, -1, D_80801594_chpoolkids);
        }
        switch (temp_s0->unk2) {
            case 1:
                sp34 = timer_reachedZero(&temp_s0->unk4);
                temp_s0->unkC = ml_mapEaseInOut_f(temp_s0->unk4, 0.0f, 4.0f, 1.0f, 0.0f);
                if (sp34) {
                    temp_s0->unk10 = 1;
                    temp_s0->unk2 = 0;
                }
                break;
            case 2:
                sp30 = timer_reachedZero(&temp_s0->unk4);
                chpoolkids_spawnParticles(arg0);
                mapModel_setAppendageVisibility(3, 1);
                temp_s0->unk20 = ml_mapEaseInOut_f(temp_s0->unk4, 0.0f, 2.1f, 1.0f, 0.0f);
                if (sp30) {
                    temp_s0->unk24 = 1;
                    temp_s0->unk2 = 0;
                }
                break;
        }
        if (!(temp_s0->unk10 != 0 && temp_s0->unk24 != 0)) {
            sp2C = mapModel_getSectionId(1);
            if (sp2C != 0) {
                if (temp_s0->unk24 == 0 && coords_isShortBoxVisibleWithMirror(temp_s0->unk28, temp_s0->unk2E)) {
                    _glid_applyRangeCallbacks(sp2C, 1, &_chpoolkids_setVertexAlpha, arg0->marker);
                }
                if (temp_s0->unk10 == 0 && coords_isShortBoxVisibleWithMirror(temp_s0->unk14, temp_s0->unk1A)) {
                    _glid_applyRangeCallbacks(sp2C, 2, &_chpoolkids_setVertexAlpha, arg0->marker);
                }
            }
        }
    }
}

s32 chpoolkids_actor3CD_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95)
    {
        chpoolkids_initPoolAppearance(arg0);
        return 1;
    }
    return 0;
}

void chpoolkids_initPoolAppearance(Actor *arg0) {
    Struct_chpoolkids_B68 *mem = actor_getAdditionalMem(arg0, 0);
    s32 isCold = flag_getValue(FLAG_166_UNK);
    s32 isDrained = flag_getValue(FLAG_167_PHYSICAL_HFP_DrainedHotPool);
    s32 model;

    mem->unk0 = _gcmapsects_findByBounds(arg0->position);
    mem->unk2 = 0;
    mem->unk4 = 0.0f;
    mem->unk8 = 0.0f;
    mem->unk20 = 0.0f;
    mem->unkC = 0.0f;
    if (_glcutDll_isSpecialCutsceneActive()) {
        isCold = 1;
        isDrained = 1;
    }
    if (isCold) {
        mem->unkC = 1.0f;
    }
    if (isDrained) {
        mem->unk20 = 1.0f;
    }
    if (_glcutDll_isCutsceneActive(0x2A)) {
        mem->unk2 = 1;
        mem->unkC = 0.0f;
        mem->unk8 = mem->unk4 = 4.0f;
        _subaddieDll_entrypoint_4(arg0, 1);
    } else if (_glcutDll_isCutsceneActive(0x29)) {
        mem->unk2 = 2;
        mem->unk20 = 0.0f;
        mem->unk8 = mem->unk4 = 6.0f;
        _subaddieDll_entrypoint_4(arg0, 1);
    }
    mem->unk10 = (mem->unkC == 1.0f) ? 1 : 0;
    mem->unk24 = (mem->unk20 == 1.0f) ? 1 : 0;
    mapModel_setAppendageVisibility(3, 0);
    mapModel_setAppendageVisibility(2, mem->unk10 ? 0 : 1);
    model = mapModel_getSectionId(1);
    _glidmake_getMeshBounds(model, 1, mem->unk28, mem->unk2E);
    _glidmake_getMeshBounds(model, 2, mem->unk14, mem->unk1A);
    _idworldmake_replaceId(model, 0x8D, 1, 1);
    _idworldmake_replaceId(model, 0x8D, 2, 1);
}

void chpoolkids_setVertexAlpha(s32 arg0, Vtx *src, Vtx *dst, s32 count, ActorMarker *marker) {
    Struct_chpoolkids_B68 *mem;
    Vtx *end;
    f32 alpha;

    mem = actor_getAdditionalMem(actorList_getFromMarker(marker), 0);
    switch (arg0) {
        case 1:
            alpha = 1.0f - mem->unk20;
            end = count + src;
            for (; src < end; src++, dst++) {
                dst->v.cn[3] = src->v.cn[3] * alpha;
            }
            break;
        case 2:
            alpha = 1.0f - mem->unkC;
            end = count + src;
            for (; src < end; src++, dst++) {
                dst->v.cn[3] = src->v.cn[3] * alpha;
            }
            break;
    }
}

void chpoolkids_spawnParticles(Actor *arg0) {
    s32 emitter;
    s32 count;
    s32 i;

    emitter = graphics_getWeatherEmitter(0x23);
    count = 1;
    for (i = 0; i < count; i++) {
        func_800BABB8(emitter, D_808015EC_chpoolkids, D_808015EC_chpoolkids, arg0->scale * 1.15f, D_808015A0_chpoolkids);
    }
}
