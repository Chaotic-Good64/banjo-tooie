#include "common.h"
#include "gameflags.h"

extern ActorData D_80800B28_chpowerhutwitchy;
ActorData* chpowerhutwitchy_actor39C_getActorData()
{
    return &D_80800B28_chpowerhutwitchy;
}
extern ActorData D_80800B70_chpowerhutwitchy;
ActorData* chpowerhutwitchy_actor39D_getActorData()
{
    return &D_80800B70_chpowerhutwitchy;
}
extern ActorData D_80800BB8_chpowerhutwitchy;
ActorData* chpowerhutwitchy_actor39E_getActorData()
{
    return &D_80800BB8_chpowerhutwitchy;
}
extern ActorData D_80800C00_chpowerhutwitchy;
ActorData* chpowerhutwitchy_actor39F_getActorData()
{
    return &D_80800C00_chpowerhutwitchy;
}
extern s32 D_80800B00_chpowerhutwitchy;
void chpowerhutwitchy_registerVertexCallbacks(Actor *this);

void chpowerhutwitchy_init(Actor *arg0) {
    _chpowerhut_init(arg0, &D_80800B00_chpowerhutwitchy);
    ((u8 *)actor_getAdditionalMem(arg0, 0))[0x18] = 0;
}

extern s32 D_80800B00_chpowerhutwitchy;
void mapModel_setAppendageVisibility(s32, s32);

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[6];
    f32 unk14;
    u8 unk18;
} Struct_chpowerhutwitchy_68;

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chpowerhutwitchy_68_a;

void chpowerhutwitchy_update(Actor *this) {
    _chpowerhut_update(this, &D_80800B00_chpowerhutwitchy);
    switch (((Struct_chpowerhutwitchy_68_a *)this)->unk72_10) {
        case 3:
            if (((Struct_chpowerhutwitchy_68 *)actor_getAdditionalMem(this, 0))->unkC == 2) {
                mapModel_setAppendageVisibility(1, 0);
                mapModel_setAppendageVisibility(2, 1);
                mapModel_setAppendageVisibility(3, 0);
                mapModel_setAppendageVisibility(4, 1);
                mapModel_setAppendageVisibility(7, 0);
                mapModel_setAppendageVisibility(8, 1);
                ((Struct_chpowerhutwitchy_68 *)actor_getAdditionalMem(this, 0))->unk18 = 1;
            }
            if (((Struct_chpowerhutwitchy_68 *)actor_getAdditionalMem(this, 0))->unkC == 3) {
                *(f32 *)((u8 *)this + 0x28) = ((Struct_chpowerhutwitchy_68 *)actor_getAdditionalMem(this, 0))->unk14;
                chpowerhutwitchy_registerVertexCallbacks(this);
            }
            break;
        case 1:
        case 2:
            break;
    }
}

void chpowerhutwitchy_updateEvent(Actor *this, s32 arg1, s32 arg2) {
    s32 done;

    if (arg1 == 0x95) {
        done = flag_getValue(FLAG_0EB_MAGIC_POWER_SAUCER_OF_PERIL) || _glcutDll_isSpecialCutsceneActive();
        mapModel_setAppendageVisibility(1, !done);
        mapModel_setAppendageVisibility(2, done);
        mapModel_setAppendageVisibility(3, !done);
        mapModel_setAppendageVisibility(4, done);
        mapModel_setAppendageVisibility(7, !done);
        mapModel_setAppendageVisibility(8, done);
        this->actorDataf[4] = ((f32 *)actor_getAdditionalMem(this, 0))[5];
        if (!done) {
            chpowerhutwitchy_registerVertexCallbacks(this);
        }
    }
    _chpowerhut_updateEvent(this, arg1, arg2, &D_80800B00_chpowerhutwitchy);
}

void _glid_applyRangeCallbacks(s32, s32, void *, ActorMarker *);
void _chpowerhutwitchy_updateVertexColor();

void chpowerhutwitchy_registerVertexCallbacks(Actor *this) {
    s32 id;

    id = mapModel_getSectionId(0);
    _glid_applyRangeCallbacks(id, 1, _chpowerhutwitchy_updateVertexColor, this->marker);
    _glid_applyRangeCallbacks(id, 2, _chpowerhutwitchy_updateVertexColor, this->marker);
    _glid_applyRangeCallbacks(id, 3, _chpowerhutwitchy_updateVertexColor, this->marker);
    _glid_applyRangeCallbacks(id, 6, _chpowerhutwitchy_updateVertexColor, this->marker);
    id = mapModel_getSectionId(1);
    _glid_applyRangeCallbacks(id, 1, _chpowerhutwitchy_updateVertexColor, this->marker);
    _glid_applyRangeCallbacks(id, 2, _chpowerhutwitchy_updateVertexColor, this->marker);
    _glid_applyRangeCallbacks(id, 6, _chpowerhutwitchy_updateVertexColor, this->marker);
}

Actor* actorList_getFromMarker(ActorMarker *);

extern u8 D_80800C48_chpowerhutwitchy[];
void ml_scaleColorBytes(u8 *, u8 *, f32);
void ml_lerpColorBytes(u8 *, u8 *, u8 *, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);

void chpowerhutwitchy_updateVertexColor(s32 arg0, Vtx *src, Vtx *dst, s32 count, ActorMarker *marker) {
    f32 scale;
    f32 alpha;

    scale = actorList_getFromMarker(marker)->actorDataf[4];
    switch (arg0) {
    case 1:
        for (; count > 0; src++, dst++, count--) {
            ml_scaleColorBytes(dst->v.cn, src->v.cn, scale);
        }
        break;
    case 2:
        for (; count > 0; src++, dst++, count--) {
            ml_lerpColorBytes(dst->v.cn, D_80800C48_chpowerhutwitchy, src->v.cn, scale);
        }
        break;
    case 3:
        alpha = ml_map_f(scale, 0.0f, 1.0f, 0.3f, 1.0f);
        for (; count > 0; src++, dst++, count--) {
            dst->v.cn[3] = (u32)src->v.cn[3] * alpha;
        }
        break;
    case 6:
        for (; count > 0; src++, dst++, count--) {
            dst->v.cn[3] = (u32)src->v.cn[3] * scale;
        }
        break;
    }
}

extern s32 D_80800B14_chpowerhutwitchy;

void chpowerhutwitchy_initPowerHut(s32 arg0) {
    _chpowerhut_init(arg0, &D_80800B14_chpowerhutwitchy);
    ((u8 *) actor_getAdditionalMem(arg0, 0))[0x18] = 0;
    ((u8 *) actor_getAdditionalMem(arg0, 0))[0x19] = 0;
}



void chpowerhutwitchy_updateWorldState(s32 arg0);
void chpowerhutwitchy_registerAlphaCallbacks(Actor *);
f32 ml_map_f(f32, f32, f32, f32, f32);

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[6];
    f32 unk14;
    u8 unk18;
    u8 unk19;
} Struct_chpowerhutwitchy_610;

void chpowerhutwitchy_updatePowerHut(Actor *this) {
    f32 progress;

    _chpowerhut_update(this, &D_80800B14_chpowerhutwitchy);
    switch (((Struct_chpowerhutwitchy_68_a *)this)->unk72_10) {
        case 3:
        case 4:
            if (((Struct_chpowerhutwitchy_610 *)actor_getAdditionalMem(this, 0))->unkC == 2) {
                mapModel_setAppendageVisibility(5, 0);
                mapModel_setAppendageVisibility(6, 1);
                ((Struct_chpowerhutwitchy_610 *)actor_getAdditionalMem(this, 0))->unk18 = 1;
            }
            if (((Struct_chpowerhutwitchy_610 *)actor_getAdditionalMem(this, 0))->unk19 == 0) {
                progress = ((Struct_chpowerhutwitchy_610 *)actor_getAdditionalMem(this, 0))->unk14;
                if (((Struct_chpowerhutwitchy_610 *)actor_getAdditionalMem(this, 0))->unkC == 4) {
                    chpowerhutwitchy_updateWorldState((s32)this);
                }
                if (((Struct_chpowerhutwitchy_610 *)actor_getAdditionalMem(this, 0))->unkC == 3) {
                    *(f32 *)((u8 *)this + 0x28) = ml_map_f(progress, 0.0f, 1.0f, 0.3f, 1.0f);
                    chpowerhutwitchy_registerAlphaCallbacks(this);
                }
            }
            break;
    }
}

void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);

s32 chpowerhutwitchy_handlePowerHutEvent(Actor *arg0, s32 arg1, s32 arg2) {
    s32 done;

    switch (arg1) {
        case 0xB:
            if (arg2 == 0x31) {
                _capod_entrypoint_14();
                _capod_entrypoint_13(arg0->marker, NULL, 0x35, 0x2010);
                event_sendToActorsOfType(0x39E, 7, 0);
                event_sendToActorsOfType(0x39F, 7, 0);
                return 4;
            }
            return 3;
        case 0x95:
            done = flag_getValue(FLAG_0EC_MAGIC_POWER_DODGEM_DOME) || _glcutDll_isSpecialCutsceneActive();
            mapModel_setAppendageVisibility(5, !done);
            mapModel_setAppendageVisibility(6, done);
            arg0->actorDataf[4] = ml_map_f(((Struct_chpowerhutwitchy_610 *)actor_getAdditionalMem(arg0, 0))->unk14, 0.0f, 1.0f, 0.3f, 1.0f);
            if (!done) {
                chpowerhutwitchy_registerAlphaCallbacks(arg0);
            } else {
                chpowerhutwitchy_updateWorldState((s32)arg0);
            }
            break;
    }
    return _chpowerhut_updateEvent(arg0, arg1, arg2, &D_80800B14_chpowerhutwitchy);
}

extern void _chpowerhutwitchy_scaleVertexColor(void);

void chpowerhutwitchy_registerAlphaCallbacks(Actor *arg0) {
    s32 sp24;
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = mapModel_getSectionId(0);
    sp24 = temp_v0;
    _glid_applyRangeCallbacks(temp_v0, 4, (void *) _chpowerhutwitchy_scaleVertexColor, arg0->marker);
    _glid_applyRangeCallbacks(sp24, 5, (void *) _chpowerhutwitchy_scaleVertexColor, arg0->marker);
    temp_v0_2 = mapModel_getSectionId(1);
    sp24 = temp_v0_2;
    _glid_applyRangeCallbacks(temp_v0_2, 4, (void *) _chpowerhutwitchy_scaleVertexColor, arg0->marker);
    _glid_applyRangeCallbacks(sp24, 5, (void *) _chpowerhutwitchy_scaleVertexColor, arg0->marker);
}


Actor *func_80106790(ActorMarker *);

void chpowerhutwitchy_scaleVertexColor(s32 type, Vtx *src, Vtx *dst, s32 count, ActorMarker *marker) {
    f32 scale = actorList_getFromMarker(marker)->actorDataf[4];
    switch (type) {
    case 4:
        while (count > 0) {
            ml_scaleColorBytes(dst->v.cn, src->v.cn, scale);
            count--;
            src++;
            dst++;
        }
        break;
    case 5:
        while (count > 0) {
            ml_scaleColorBytes(dst->v.cn, src->v.cn, scale);
            count--;
            src++;
            dst++;
        }
        break;
    }
}



void chpowerhutwitchy_updateWorldState(s32 arg0) {
    if (map_getCurrent() == 0xD6) {
        _idworldmake_replaceId(mapModel_getSectionId(0), 0x89D, 4, 1);
    }
    (*(s8 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 0x19)) = 1;
}

s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_6(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);

typedef struct {
    u8 pad0[0x6C];
    u32 pad6C_21 : 11;
    u32 unk6C_9 : 12;
    u32 pad6C_0 : 9;
} Struct_chpowerhutwitchy_A58;

void chpowerhutwitchy_initDoor(Actor *this) {
    f32 ang = -90.0f;
    s32 flag = 0;

    if (((Struct_chpowerhutwitchy_A58 *)this)->unk6C_9 == 0x39E) {
        ang = 90.0f;
        flag = 1;
    }
    if (_chdoormake_openToOffset(this, ang, 0.0f, 100.0f, 1, 0xEC)) {
        _chdoormake_entrypoint_6(this, 0.75f);
        if (flag) {
            _chdoormake_setPreset(this, 0x10);
        }
    }
}

