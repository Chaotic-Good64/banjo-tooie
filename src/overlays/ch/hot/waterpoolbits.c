#include "common.h"
#include "gameflags.h"

extern ActorData D_80800930_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_actor427_getActorData()
{
    return &D_80800930_chhotwaterpoolbits;
}
extern ActorData D_80800978_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_actor428_getActorData()
{
    return &D_80800978_chhotwaterpoolbits;
}
extern ActorData D_808009C0_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_actor439_getActorData()
{
    return &D_808009C0_chhotwaterpoolbits;
}
extern ActorData D_80800A08_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_actor43A_getActorData()
{
    return &D_80800A08_chhotwaterpoolbits;
}
void _chswitch_setFlags(Actor*, s32);
void _chswitch_entrypoint_9(Actor*);

void chhotwaterpoolbits_setSwitch(s32 arg0) {
    s32 sp1C;

    sp1C = _chswitch_initWithAnimation(arg0, FLAG_167_PHYSICAL_HFP_DrainedHotPool);
    _chswitch_setFlags(arg0, 0x200);
    if (sp1C != 0) {
        _chswitch_entrypoint_9(arg0);
    }
}

s32 chhotwaterpoolbits_updateSwitchEvent(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 7:
            if (!flag_getValue(FLAG_31B_PROGRESS_HFP_WATER_COOLED)) {
                _subaddiedialog_show(this->marker, 0x12B0, 0xF, this->position, 0);
            } else {
                event_sendToActorsOfType(0x428, arg1, 0);
                event_sendToActorsOfType(0x439, 0xA, 0x427);
                func_80103110(this, 0);
                _chswitch_entrypoint_9(this);
            }
            break;
        default:
            return _chswitch_actor33F_eventHandler(this, arg1, arg2);
    }
    return 1;
}

s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor*, f32);
void _chdoormake_entrypoint_6(Actor*, s32);
void _chdoormake_setPreset(Actor*, u32);

void chhotwaterpoolbits_initDoor(s32 arg0) {
    if (_chdoormake_openToOffset(arg0, 0, 90.0f, 300.0f, 0x60, 0x167) != 0) {
        _chdoormake_setMotionSpeed(arg0, 2.0f);
        _chdoormake_entrypoint_6(arg0, 0x3E19999A);
        _chdoormake_entrypoint_9(arg0, 0, 0xD, 0x10);
        _chdoormake_setPreset(arg0, 0xD);
    }
}


s32 chhotwaterpoolbits_updateDoorEvent(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg1 == 0xB) && (arg2 == 0xD)) {
        _capod_entrypoint_14();
        _glcutDll_startCutscene(0x1A7, 0x29);
        actor_mark_delete(arg0);
        return 4;
    }
    return _chdoor_eventHandler(arg0);
}

extern s32 D_80800A50_chhotwaterpoolbits[3];
void ml_vec3i_copy_dupe(s32 *, s32 *);

void chhotwaterpoolbits_initSurface(Actor *actor) {
    ml_vec3i_copy_dupe((s32 *)&actor->actorData[4], D_80800A50_chhotwaterpoolbits);
    actor->actorDataf[1] = 0.0f;
    actor->actorDataf[0] = 127.0f;
}

s32 timer_reachedZero(f32*);
void func_80101FDC(Actor*, u32);
void ml_lerpColor(u32*, s32*, s32*, f32);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
void ml_vec3i_copy_dupe(s32[3], s32[3]);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);

extern s32 D_80800A50_chhotwaterpoolbits[3];
extern s32 D_80800A5C_chhotwaterpoolbits[3];
void chhotwaterpoolbits_registerVertexCallback();

void chhotwaterpoolbits_updateSurface(Actor *actor) {
    switch (actor->unk70_10) {
        case 2:
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 3);
                func_80103110(actor, 0);
            }
            ml_lerpColor((s32 *) &actor->actorData[4], D_80800A50_chhotwaterpoolbits, D_80800A5C_chhotwaterpoolbits, ml_map_f(actor->unk58, 0, 4.0f, 1.0f, 0));
            actor->actorDataf[1] = 0.0f;
            break;
        case 3:
            ml_vec3i_copy_dupe((s32 *) &actor->actorData[4], D_80800A5C_chhotwaterpoolbits);
            actor->actorDataf[1] = 0.0f;
            actor->actorDataf[0] = 100.0f;
            break;
        case 4:
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 3);
                func_80103110(actor, 0);
            }
            actor->actorDataf[1] = ml_mapEaseInOut_f(actor->unk58, 0, 10.0f, -800.0f, 0);
            actor->actorDataf[0] = ml_mapEaseInOut_f(actor->unk58, 0, 10.0f, 100.0f, 127.0f);
            ml_vec3i_copy_dupe((s32 *) &actor->actorData[4], D_80800A5C_chhotwaterpoolbits);
            break;
        case 5:
            ml_vec3i_copy_dupe((s32 *) &actor->actorData[4], D_80800A5C_chhotwaterpoolbits);
            actor->actorDataf[0] = 100.0f;
            actor->actorDataf[1] = -800.0f;
            actor_mark_delete(actor);
            break;
    }
    chhotwaterpoolbits_registerVertexCallback(actor);
}

extern s32 D_80800A5C_chhotwaterpoolbits[3];
extern s32 D_80800A68_chhotwaterpoolbits;
void func_80101FDC(Actor *, u32);
void chhotwaterpoolbits_registerVertexCallback();
void ml_vec3i_copy_dupe(s32[3], s32[3]);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);

s32 chhotwaterpoolbits_updateSurfaceEvent(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xA:
            if (arg2 == 0x3E7) {
                func_80101FDC(actor, 2);
                func_80103110(actor, 1);
                actor->unk58 = 4.0f;
            } else {
                _subaddieaudioquick_playSound(actor, actor->position, &D_80800A68_chhotwaterpoolbits);
                func_80101FDC(actor, 4);
                func_80103110(actor, 1);
                actor->unk58 = 10.0f;
            }
            break;
        case 0x95:
            if (flag_getValue(FLAG_167_PHYSICAL_HFP_DrainedHotPool)) {
                ml_vec3i_copy_dupe((s32 *)&actor->actorData[4], D_80800A5C_chhotwaterpoolbits);
                actor->actorDataf[0] = 100.0f;
                actor->actorDataf[1] = -800.0f;
                actor_mark_delete(actor);
            } else if (flag_getValue(FLAG_31B_PROGRESS_HFP_WATER_COOLED)) {
                ml_vec3i_copy_dupe((s32 *)&actor->actorData[4], D_80800A5C_chhotwaterpoolbits);
                actor->actorDataf[1] = 0.0f;
                actor->actorDataf[0] = 100.0f;
                func_80101FDC(actor, 3);
            }
            chhotwaterpoolbits_registerVertexCallback(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

extern s32 _chhotwaterpoolbits_updateVertex;

void chhotwaterpoolbits_registerVertexCallback(s32 *arg0) {
    s32 temp_v0;

    temp_v0 = mapModel_getSectionId(1);
    if (temp_v0 != 0) {
        _glid_applyRangeCallbacks(temp_v0, 0xA, &_chhotwaterpoolbits_updateVertex, *arg0);
    }
}

Actor *actorList_getFromMarker(ActorMarker *);

void chhotwaterpoolbits_updateVertex(s32 arg0, Vtx *src, Vtx *dst, s32 count, ActorMarker *marker) {
    Actor *actor;
    Vtx *end;
    s32 i;
    u8 alpha;
    s16 offset;

    actor = actorList_getFromMarker(marker);
    alpha = actor->actorDataf[0];
    offset = actor->actorDataf[1];
    for (end = dst + count; dst < end; dst++, src++) {
        for (i = 0; i < 3; i++) {
            dst->v.cn[i] = (src->v.cn[i] * (s32)actor->actorData[4 + i]) >> 8;
        }
        dst->v.cn[3] = alpha;
        dst->v.ob[1] = src->v.ob[1] + offset;
    }
}

void ml_vec3f_copy(f32 *, f32 *);

void chhotwaterpoolbits_initBit(Actor *actor) {
    if (actor->unk74_7 == 0x33 && flag_getValue(FLAG_31B_PROGRESS_HFP_WATER_COOLED)) {
        actor_mark_delete(actor);
    } else {
        ml_vec3f_copy(actor->actorDataf, actor->position);
    }
}

u32 character_getActiveIndex(void);
s32 character_isInToxicWater(s32);
s32 character_getMovementMode(s32);
s32 character_includedInTransformMask(s32 characterIndex, s32 transformationType);
s32 timer_reachedZero(f32*);
void character_getCoords(s32, f32[3]);
f32 character_getGroundHeight(s32);
s32 character_getFloorProperties(s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 character_getCurrentHealth(s32);
s32 character_getMoveCategory(s32);
s32 character_checkInterruptWithPositionAndValue(s32, s32, f32 *, s32);
void chhotwaterpoolbits_spawnSplash(Actor *, f32);

void chhotwaterpoolbits_updateBit(Actor *actor) {
    s32 character;
    s32 sp38;
    s32 sp34;
    s32 temp_v0;
    f32 pos[3];

    switch (actor->unk70_10) {
        case 1:
            character = character_getActiveIndex();
            if (character_isInToxicWater(character)) {
                sp38 = character_getMoveCategory(character);
                sp34 = character_getMovementMode(character);
                temp_v0 = character_includedInTransformMask(character, 2);
                if ((sp38 != 0xC) && (sp38 != 0xE) && (sp34 || temp_v0) && timer_reachedZero(&actor->unk58)) {
                    character_checkInterruptWithPositionAndValue(character, 0x52, actor->actorDataf, 1);
                    func_80101FDC(actor, 2);
                    chhotwaterpoolbits_spawnSplash(actor, 1.0f);
                    actor->unk58 = 1.0f;
                }
            } else {
                character_getCoords(character, pos);
                pos[1] = character_getGroundHeight(character);
                if (character_getFloorProperties(character) & 0x08000000) {
                    ml_vec3f_copy(actor->actorDataf, pos);
                }
                actor->unk58 = 0.04f;
            }
            break;
        case 2:
            if (timer_reachedZero(&actor->unk58) && (character_getCurrentHealth(character_getActiveIndex()) > 0)) {
                func_80101FDC(actor, 1);
                actor->unk58 = 0.04f;
            }
            break;
    }
}

s32 func_800BABB8(s32, f32 *, s32 *, f32, s32 *);
s32 character_playMotorSound(u32, s32, s32, s32);
s32 ml_vec3f_sum(s32 *, f32 *, s32 *);
extern s32 D_80800A88_chhotwaterpoolbits;
extern s32 D_80800AC0_chhotwaterpoolbits;
extern s32 D_80800AD8_chhotwaterpoolbits;

void chhotwaterpoolbits_spawnSplash(Actor *arg0, f32 arg1)
{
  f32 *new_var2;
  f32 *new_var;
  s32 sp34;
  s32 *new_var3;
  long new_var4;
  f32 sp28;
  u32 sp24;
  u32 temp_v0;
  new_var2 = &sp28;
  if (new_var2)
  {
  }
  temp_v0 = character_getActiveIndex();
  sp24 = temp_v0;
  character_playMotorSound(temp_v0, 0x3F800000, 0x3F000000, 0x3ECCCCCD);
  new_var3 = &sp34;
  character_getCoords((s32) sp24, new_var2);
  ml_vec3f_sum(new_var3, new_var2, &D_80800AD8_chhotwaterpoolbits);
  new_var4 = 0;
  new_var = &arg1;
  func_800BABB8(new_var4, new_var2, new_var3, *new_var, &D_80800A88_chhotwaterpoolbits);
  _subaddieaudioquick_playSound(arg0, new_var2, &D_80800AC0_chhotwaterpoolbits);
}
