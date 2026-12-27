#include "common.h"
#include "gameflags.h"

typedef struct {
    s16 unk0;
    u8 pad2[6];
    s16 unk8;
    u8 padA[6];
    s16 unk10;
    u8 pad12[6];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
} Struct_chboilerid_D00;

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
    u8 pad20[0x38];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    u8 unk60[0x10];
} Struct_chboilerid_init;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[4];
    s16 unk8;
    s16 unkA;
    u8 padC[4];
    s16 unk10;
    s16 unk12;
    u8 pad14[4];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
} Struct_chboilerid_5;

typedef struct {
    u8 unk0[0x20];
    u8 unk20[0x1C];
    u8 unk3C[0x1C];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
} Struct_chboilerid_5_local;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[4];
    s16 unkC;
    s16 unkE;
    u8 pad10[4];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
} Struct_chboilerid_6;

typedef struct {
    u8 pad0[0x5E];
    s16 unk5E;
} Struct_boiler_id_arg0;

typedef struct {
    u8 pad0[0x20];
    f32 unk20;
    f32 unk24;
    u8 pad28[0x14];
    u8 unk3C[0x1C];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
} Struct_chboilerid_waves;

f32 func_800136D0(f32);
f32 func_800138BC(f32);
void _chboilerid_applyWaveColor();
void _chboilerid_applyWaveAndUv();
void _chboilerid_applyUvWave();
void _chboilerid_applyVertexWaves();
f32 time_getDelta(void);
void player_getCachedCoords(f32 *);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
u32 character_getActiveIndex(void);
s32 timer_reachedZero(f32 *);
s32 character_isStable(s32);
s32 character_canReadInput(s32);
s32 character_includedInTransformMask(s32, s32);
s32 character_getFloorProperties(s32);
s32 character_checkInterrupt(s32, u32);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void func_800C4AF0(f32 *, void *);
void meter_stopAirDrain();
s32 mapModel_getSectionId(s32);
void _glid_applyRangeCallbacks(s32, s32, void *, ActorMarker *);
Actor *actorList_getFromMarker(ActorMarker *);
s32 actor_getAdditionalMem();
void _subaddielink_init();
void _mlwave_init(void *, f32, f32);
s32 _subaddielink_findMarker(s32);
f32 _mlwave_getWaveAtDistance(void *, f32, f32, f32);
void ml_scaleColorBytes(u8 *, u8 *, f32);
void ml_lerpColorBytes(u8 *, u8 *, u8 *, f32);
f32 ml_vec3f_magnitude(f32 *);
void ml_vec3s_to_vec3f(f32 *, s16 *);
void func_80101FDC(Actor *, u32);
void _mlwave_setRange(void *, f32, f32);
void meter_startAirDrain(s32);
void flag_setValue(GameFlag, s32);

void chboilerid_updateWave(Actor *arg0);
void chboilerid_updateWave2(Actor *arg0);
void chboilerid_updateWave3(Actor *arg0);
void chboilerid_updateWaveColor(Vtx *arg0, Vtx *arg1, s32 arg2);
void chboilerid_updateTextureCoords(Vtx *arg0, Vtx *arg1, Struct_chboilerid_waves *arg2);
void chboilerid_getWaveOffset(Struct_chboilerid_waves *arg0, Vtx *arg1, f32 *arg2);
void chboilerid_updateVertexHeight(Vtx *arg0, Vtx *arg1, Struct_chboilerid_waves *arg2);
void func_80800998_chboilerid(s32 arg0);
void chboilerid_setWaveState(Actor *actor);
s32 chboilerid_linkNearbyActor(s32 arg0);
s32 chboilerid_getWaveType(Struct_boiler_id_arg0 *arg0);

void chboilerid_update(Actor *actor);
void func_80102EC0(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chboilerid_free(s32 arg0);
void chboilerid_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chboilerid_eventHandler(s32 arg0, s32 arg1, s32 arg2);

Struct_chboilerid_D00 D_80800D00_chboilerid[3] = {
    { 300, { 0, 100, 2, 38, 0, 250 }, 100, { 0, 40, 1, 44, 0, 150 }, 200, { 0, 40, 1, 244, 0, 250 }, 25, 64, 15 },
    { 300, { 0, 100, 2, 38, 0, 250 }, 80, { 0, 40, 0, 150, 0, 150 }, 200, { 0, 40, 1, 244, 0, 250 }, 25, 64, 50 },
    { 300, { 0, 100, 2, 38, 0, 250 }, 100, { 0, 40, 1, 44, 0, 150 }, 200, { 0, 40, 1, 244, 0, 250 }, 25, 64, 20 },
};

ActorData D_80800D5C_chboilerid = {
    /*0x0*/ 0x1AE,
    /*0x2*/ 0x321,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chboilerid_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chboilerid_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x68,
    /*0x32*/ 0,
    /*0x34*/ chboilerid_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chboilerid_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800DA4_chboilerid[3] = { 0x00130486, 0x000A0040, 0x00140000 };

s32 D_80800DB0_chboilerid[14] = {
    0x001D09DD, 0x0020B4B4, 0xB4C0002B, 0x01000133, 0x00220033, 0x004C0180, 0x02000015, 0x00000080,
    0x00190000, 0x0007002C, 0x00000064, 0x00000000, 0x00C80000, 0x00000000,
};

s32 D_80800DE8_chboilerid[5] = { 0x001304DC, 0x000D00B3, 0x00CC0015, 0x00190080, 0x00190000 };
u8 D_80800DFC_chboilerid[3] = { 255, 170, 0 };

ActorData* chboilerid_getActorData()
{
    return &D_80800D5C_chboilerid;
}

void chboilerid_init(Actor *this) {
    Struct_chboilerid_init *local = (Struct_chboilerid_init *)actor_getAdditionalMem(this, 0);
    s32 type;

    local->unk5E = map_getCurrent();
    _subaddielink_init(local->unk60);
    chboilerid_linkNearbyActor((s32)this);
    local->unk1C = 0.0f;
    type = chboilerid_getWaveType(local);
    _mlwave_init(local, 500.0f, D_80800D00_chboilerid[type].unk0);
    _mlwave_init((u8 *)local + 0x3C, 200.0f, D_80800D00_chboilerid[type].unk8);
    _mlwave_init((u8 *)local + 0x20, 300.0f, D_80800D00_chboilerid[type].unk10);
    local->unk58 = D_80800D00_chboilerid[type].unk1A;
    local->unk5A = D_80800D00_chboilerid[type].unk18;
    local->unk5C = D_80800D00_chboilerid[type].unk1C;
    flag_setValueFalse(FLAG2_66F_UNK);
}

void chboilerid_update(Actor *actor) {
    f32 position[3];
    Struct_chboilerid_init *mem = (Struct_chboilerid_init *)actor_getAdditionalMem(actor, 0);
    f32 delta = time_getDelta();
    s32 active;
    s32 player;

    player_getCachedCoords(position);
    active = actor->unk70_10 != 1;
    if (active || (!active && actor->unk5F)) {
        _subaddieaudioloop_update(actor, NULL, active, D_80800DA4_chboilerid);
    }
    switch (actor->unk70_10) {
        case 2:
            mem->unk1C += delta;
            if (mem->unk1C >= 1.5f) {
                mem->unk1C = 1.5f;
                func_80101FDC(actor, 3);
            }
            break;
        case 3:
            player = character_getActiveIndex();
            if (timer_reachedZero(&actor->unk58)) {
                chboilerid_setWaveState(actor);
            }
            if (character_isStable(player) && character_canReadInput(player) && character_includedInTransformMask(player, 0x601) && (character_getFloorProperties(player) & 0x08000000) && character_checkInterrupt(player, 0x51) == 2) {
                particleEmitter_spawnFromCommands(position, NULL, 1.0f, 1, D_80800DB0_chboilerid);
                func_800C4AF0(position, D_80800DE8_chboilerid);
            }
            break;
        case 4:
            if (timer_reachedZero(&mem->unk1C)) {
                mem->unk1C = 0.0f;
                func_80101FDC(actor, 1);
                flag_setValue(FLAG2_66F_UNK, FALSE);
                meter_stopAirDrain();
            }
            break;
    }
    chboilerid_updateWave(actor);
    chboilerid_updateWave2(actor);
    chboilerid_updateWave3(actor);
    func_80800998_chboilerid(actor);
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 0x3C, _chboilerid_applyWaveColor, actor->marker);
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 0x3D, _chboilerid_applyWaveAndUv, actor->marker);
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 0x3E, _chboilerid_applyUvWave, actor->marker);
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 0x3F, _chboilerid_applyVertexWaves, actor->marker);
}

s32 chboilerid_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        _subaddielink_findMarker(actor_getAdditionalMem(arg0, 0) + 0x60);
        return 1;
    }
    return 0;
}

void chboilerid_free(s32 arg0) {
    flag_setValueFalse(FLAG2_66F_UNK);
    meter_stopAirDrain();
}

void chboilerid_updateWave(Actor *arg0) {
    _mlwave_update(actor_getAdditionalMem(arg0, 0));
}

void chboilerid_updateWave2(Actor *arg0) {
    _mlwave_update(actor_getAdditionalMem(arg0, 0) + 0x20);
}

void chboilerid_updateWave3(Actor *arg0) {
    _mlwave_update(actor_getAdditionalMem(arg0, 0) + 0x3C);
}

void chboilerid_applyWaveColor(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, s32 arg4) {
    s32 mem;
    Vtx *end;

    mem = actor_getAdditionalMem(actorList_getFromMarker(arg4), 0);
    for (end = arg2 + arg3; arg2 < end; arg1++, arg2++) {
        chboilerid_updateWaveColor(arg1, arg2, mem);
    }
}

void chboilerid_applyWaveAndUv(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, s32 arg4) {
    s32 mem;
    Vtx *end;

    mem = actor_getAdditionalMem(actorList_getFromMarker(arg4), 0);
    for (end = arg2 + arg3; arg2 < end; arg1++, arg2++) {
        chboilerid_updateWaveColor(arg1, arg2, mem);
        chboilerid_updateTextureCoords(arg1, arg2, mem);
    }
}

void chboilerid_applyUvWave(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, s32 arg4) {
    s32 mem;
    Vtx *end;

    mem = actor_getAdditionalMem(actorList_getFromMarker(arg4), 0);
    for (end = arg2 + arg3; arg2 < end; arg1++, arg2++) {
        chboilerid_updateTextureCoords(arg1, arg2, mem);
    }
}

void chboilerid_applyVertexWaves(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, s32 arg4) {
    s32 mem;
    Vtx *end;

    mem = actor_getAdditionalMem(actorList_getFromMarker(arg4), 0);
    for (end = arg2 + arg3; arg2 < end; arg1++, arg2++) {
        chboilerid_updateWaveColor(arg1, arg2, mem);
        chboilerid_updateTextureCoords(arg1, arg2, mem);
        chboilerid_updateVertexHeight(arg1, arg2, mem);
    }
}

void chboilerid_updateWaveColor(Vtx *arg0, Vtx *arg1, s32 arg2) {
    f32 v[3];
    u8 color[4];
    f32 wave;

    ml_vec3s_to_vec3f(v, arg0->v.ob);
    wave = _mlwave_getWaveAtDistance((void *)arg2, ml_vec3f_magnitude(v), 0.6f, 1.0f);
    ml_lerpColorBytes(color, arg0->v.cn, D_80800DFC_chboilerid, ((f32 *)arg2)[7] * 0.6666667f);
    ml_scaleColorBytes(arg1->v.cn, color, wave);
}

void chboilerid_updateTextureCoords(Vtx *arg0, Vtx *arg1, Struct_chboilerid_waves *arg2) {
    f32 offset[2];

    chboilerid_getWaveOffset(arg2, arg0, offset);
    arg1->v.tc[0] = arg0->v.tc[0] + offset[0] * arg2->unk58;
    arg1->v.tc[1] = arg0->v.tc[1] + offset[1] * arg2->unk58;
}

void chboilerid_getWaveOffset(Struct_chboilerid_waves *arg0, Vtx *arg1, f32 *arg2) {
    f32 distance;
    f32 scale;
    f32 position[3];
    f32 factor;
    f32 height;

    ml_vec3s_to_vec3f(position, arg1->v.ob);
    distance = ml_vec3f_magnitude(position);
    scale = func_800138BC(func_800136D0(arg0->unk24 * (distance - arg0->unk20))) * arg0->unk5A * arg0->unk24;
    if (distance != 0.0f) {
        factor = scale / distance;
        arg2[0] = position[0] * factor;
        arg2[1] = position[2] * factor;
    } else {
        arg2[0] = position[0] * scale;
        arg2[1] = position[2] * scale;
    }
}

void chboilerid_updateVertexHeight(Vtx *arg0, Vtx *arg1, Struct_chboilerid_waves *arg2) {
    f32 position[3];
    f32 distance;
    s16 height;

    ml_vec3s_to_vec3f(position, arg0->v.ob);
    distance = ml_vec3f_magnitude(position);
    height = _mlwave_getWaveAtDistance(arg2->unk3C, distance, 0.0f, arg2->unk5C);
    arg1->v.ob[1] = arg0->v.ob[1] + height;
}

void func_80800998_chboilerid(s32 arg0) 
{
}

void chboilerid_setWaveState(Actor *actor) {
    Struct_chboilerid_5_local *local = (Struct_chboilerid_5_local *)actor_getAdditionalMem(actor, 0);
    s32 type;

    if ((actor->unk70_10 != 1) && (actor->unk70_10 != 4)) {
        type = chboilerid_getWaveType(local);
        _mlwave_setRange(local->unk0, ((Struct_chboilerid_5 *)D_80800D00_chboilerid)[type].unk0, ((Struct_chboilerid_5 *)D_80800D00_chboilerid)[type].unk2);
        _mlwave_setRange(local->unk3C, ((Struct_chboilerid_5 *)D_80800D00_chboilerid)[type].unk8, ((Struct_chboilerid_5 *)D_80800D00_chboilerid)[type].unkA);
        _mlwave_setRange(local->unk20, ((Struct_chboilerid_5 *)D_80800D00_chboilerid)[type].unk10, ((Struct_chboilerid_5 *)D_80800D00_chboilerid)[type].unk12);
        local->unk58 = ((Struct_chboilerid_5 *)D_80800D00_chboilerid)[type].unk1A;
        local->unk5A = ((Struct_chboilerid_5 *)D_80800D00_chboilerid)[type].unk18;
        local->unk5C = ((Struct_chboilerid_5 *)D_80800D00_chboilerid)[type].unk1C;
        func_80101FDC(actor, 4);
    }
}

void chboilerid_startWaveState(Actor *actor, f32 arg1) {
    Struct_chboilerid_5_local *local = (Struct_chboilerid_5_local *)actor_getAdditionalMem(actor, 0);
    s32 type;

    actor->unk58 = arg1;
    if ((actor->unk70_10 != 3) && (actor->unk70_10 != 2)) {
        type = chboilerid_getWaveType(local);
        _mlwave_setRange(local->unk0, ((Struct_chboilerid_6 *)D_80800D00_chboilerid)[type].unk4, ((Struct_chboilerid_6 *)D_80800D00_chboilerid)[type].unk6);
        _mlwave_setRange(local->unk3C, ((Struct_chboilerid_6 *)D_80800D00_chboilerid)[type].unkC, ((Struct_chboilerid_6 *)D_80800D00_chboilerid)[type].unkE);
        _mlwave_setRange(local->unk20, ((Struct_chboilerid_6 *)D_80800D00_chboilerid)[type].unk14, ((Struct_chboilerid_6 *)D_80800D00_chboilerid)[type].unk16);
        local->unk58 = ((Struct_chboilerid_6 *)D_80800D00_chboilerid)[type].unk1A;
        local->unk5A = ((Struct_chboilerid_6 *)D_80800D00_chboilerid)[type].unk18;
        local->unk5C = ((Struct_chboilerid_6 *)D_80800D00_chboilerid)[type].unk1C;
        func_80101FDC(actor, 2);
        flag_setValue(FLAG2_66F_UNK, TRUE);
        meter_startAirDrain(3);
    }
}

s32 chboilerid_linkNearbyActor(s32 arg0) {
    s32 sp1C;
    s32 *temp_v0;

    sp1C = actor_getAdditionalMem(arg0, 0);
    temp_v0 = _subaddiefind_findNearestActor(arg0 + 4, 0x118, -1, 0);
    if (temp_v0 != NULL) {
        _subaddielink_setMarker(sp1C + 0x60, *temp_v0);
        return 1;
    }
    _subaddielink_init(sp1C + 0x60);
    return 0;
}

s32 chboilerid_getWaveType(Struct_boiler_id_arg0 *arg0) {
    s16 temp_v0;

    temp_v0 = arg0->unk5E;
    switch (temp_v0) {                              /* irregular */
    case 0xD1:
        return 0;
    case 0xE7:
        return 1;
    default:
        return 2;
    }
}
