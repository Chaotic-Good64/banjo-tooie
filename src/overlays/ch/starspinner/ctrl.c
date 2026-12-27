#include "common.h"
#include "gameflags.h"


extern ActorData D_8080092C_chstarspinnerctrl;
ActorData* chstarspinnerctrl_actor337_getActorData()
{
    return &D_8080092C_chstarspinnerctrl;
}
extern ActorData D_80800974_chstarspinnerctrl;
ActorData* chstarspinnerctrl_actor338_getActorData()
{
    return &D_80800974_chstarspinnerctrl;
}
extern f32 D_80800918_chstarspinnerctrl[3];

void chstarspinnerctrl_initPowerHut(f32 *dst) {
    _chpowerhut_init(dst, D_80800918_chstarspinnerctrl);
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[6];
    f32 unk14;
    f32 unk18;
} Struct_chstarspinnerctrl_3C;

extern s32 D_80800900_chstarspinnerctrl;
extern s32 D_8080090C_chstarspinnerctrl[3];
s32 _chpowerhut_update(Actor *, f32 *);
s32 _chpowerhut_isProgressBetween(Actor *, f32, f32 *);
void mapModel_setAppendageVisibility(s32, s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_lerpColor(s32 *, s32 *, s32 *, f32);
void light_setDirectionalLight(s32 *, s32);
void chstarspinnerctrl_registerVertexCallback(s32 *arg0);
void chstarspinnerctrl_updateStarColors(Actor *);

void chstarspinnerctrl_update(Actor *this) {
    s32 color[3];
    s32 pad;
    Struct_chstarspinnerctrl_3C *local;

    _chpowerhut_update(this, D_80800918_chstarspinnerctrl);
    switch (this->unk70_10) {
    case 1:
        break;
    case 3:
        if (((Struct_chstarspinnerctrl_3C *)actor_getAdditionalMem(this, 0))->unkC == 2) {
            mapModel_setAppendageVisibility(2, 0);
            mapModel_setAppendageVisibility(1, 1);
        }
        if (((Struct_chstarspinnerctrl_3C *)actor_getAdditionalMem(this, 0))->unkC == 3) {
            local = (Struct_chstarspinnerctrl_3C *)actor_getAdditionalMem(this, 0);
            local->unk18 = ml_map_f(((Struct_chstarspinnerctrl_3C *)actor_getAdditionalMem(this, 0))->unk14, 0.0f, 1.0f, 0.3f, 1.0f);
            ml_lerpColor(color, &D_80800900_chstarspinnerctrl, D_8080090C_chstarspinnerctrl, ((Struct_chstarspinnerctrl_3C *)actor_getAdditionalMem(this, 0))->unk18);
            light_setDirectionalLight(color, 0);
            chstarspinnerctrl_registerVertexCallback((s32 *)this);
        }
        if (_chpowerhut_isProgressBetween(this, 10.75f, D_80800918_chstarspinnerctrl)) {
            flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
        }
        break;
    }
    chstarspinnerctrl_updateStarColors(this);
}

extern s32 D_80800900_chstarspinnerctrl;
void mapModel_setAppendageVisibility(s32, s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void light_setDirectionalLight(s32 *, s32);
s32 _chpowerhut_updateEvent(Actor *, s32, s32, f32 *);
void func_80103110(Actor *, u32);
void chstarspinnerctrl_registerVertexCallback(s32 *arg0);

typedef struct {
    u8 pad0[0x14];
    f32 unk14;
    f32 unk18;
} Struct_chstarspinnerctrl_184;

s32 chstarspinnerctrl_updateEvent(Actor *this, s32 event, s32 arg2) {
    s32 done;
    s32 pad;
    Struct_chstarspinnerctrl_184 *local;

    if (event == 0x95) {
        done = flag_getValue(FLAG_0EA_MAGIC_POWER_STAR_SPINNER) || _glcutDll_isSpecialCutsceneActive();
        mapModel_setAppendageVisibility(2, !done);
        mapModel_setAppendageVisibility(1, done);
        local = (Struct_chstarspinnerctrl_184 *)actor_getAdditionalMem(this, 0);
        local->unk18 = ml_map_f(((Struct_chstarspinnerctrl_184 *)actor_getAdditionalMem(this, 0))->unk14, 0.0f, 1.0f, 0.3f, 1.0f);
        if (!done) {
            chstarspinnerctrl_registerVertexCallback((s32 *)this);
            light_setDirectionalLight(&D_80800900_chstarspinnerctrl, 0);
        } else {
            flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
        }
        _chpowerhut_updateEvent(this, event, arg2, D_80800918_chstarspinnerctrl);
        func_80103110(this, 1);
        return 1;
    }
    return _chpowerhut_updateEvent(this, event, arg2, D_80800918_chstarspinnerctrl);
}

extern s32 _chstarspinnerctrl_updateVertexAlpha;

void chstarspinnerctrl_registerVertexCallback(s32 *arg0) {
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 1, &_chstarspinnerctrl_updateVertexAlpha, *arg0);
}

Actor *actorList_getFromMarker(ActorMarker *);
void ml_scaleColorBytes(u8 *, u8 *, f32);
void chstarspinnerctrl_updateVertexAlpha(ActorMarker *arg0, f32 *arg1, f32 *arg2, s32 arg3, ActorMarker *arg4) {
    void *unused = &arg0;
    Actor *actor = actorList_getFromMarker(arg4);
    f32 value = ((f32 *)actor_getAdditionalMem(actor, 0))[6];
    while (arg3 > 0) {
        ml_scaleColorBytes((u8 *)(arg2 + 3), (u8 *)(arg1 + 3), value);
        arg3--;
        arg1 += 4;
        arg2 += 4;
    }
}


void chstarspinnerctrl_disable(void *arg0) {
    if (flag_getValue(FLAG2_679_UNK) != 0) {
        actor_disableCollision(arg0);
        ((Actor *)(arg0))->unk64_20 = 1;
    }
}

extern s32 D_808009BC_chstarspinnerctrl;
s32 main_getFrameCountBits(s32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);

void chstarspinnerctrl_spawnParticles(Actor *actor) {
    f32 position[3];

    if (!actor->unk64_20) {
        return;
    }
    if (main_getFrameCountBits(3)) {
        return;
    }
    ml_vec3f_copy(position, actor->position);
    ml_translateAngleDist(position, actor->rotation[1], 40.0f);
    position[1] += 30.0f;
    particleEmitter_spawnFromCommands(position, position, 0.8f, 1, &D_808009BC_chstarspinnerctrl);
}

void modelRender_setAppendageVisibility(s32, s32);
s32 actor_preDraw(Actor *);
void *actor_drawModelWithCallback(Actor *, s32 (*)(Actor *));

void chstarspinnerctrl_draw(Actor *arg0, s32 arg1) {
    modelRender_setAppendageVisibility(1, arg0->unk64_20 ? 0 : 1);
    modelRender_setAppendageVisibility(2, arg0->unk64_20 ? 1 : 0);
    actor_drawModelWithCallback(arg0, actor_preDraw);
}

void chstarspinnerctrl_spawnBreakEffects(s32);

s32 _subaddiedialog_show(ActorMarker*, u32, u32, f32*, u32);
void soundEffect_play(s32);

s32 chstarspinnerctrl_break(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x40:
            actor_disableCollision(actor);
            actor->unk64_20 = TRUE;
            flag_setValueTrue(FLAG2_679_UNK);
            chstarspinnerctrl_spawnBreakEffects((s32)actor);
            soundEffect_play(0xE);
            _subaddiedialog_show(actor->marker, 0x10F4, 4, actor->position, 0x22);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 func_800C4AF0(s32, s32 *);
s32 func_800E1610(s32, s32, s32, s32);
s32 rumble_playEven(s32, s32, s32);
extern s32 D_80800A00_chstarspinnerctrl;
extern s32 D_80800A50_chstarspinnerctrl;
extern s32 D_80800A98_chstarspinnerctrl;
extern s32 D_80800AA8_chstarspinnerctrl;

void chstarspinnerctrl_spawnBreakEffects(s32 arg0)
{
  s32 temp_s0;
  ;
  particleEmitter_spawnFromCommands((f32 *)(arg0 + 4), NULL, 1.0f, 8, &D_80800A50_chstarspinnerctrl);
  particleEmitter_spawnFromCommands((f32 *)(arg0 + 4), NULL, 1.0f, 0xC, &D_80800A00_chstarspinnerctrl);
  func_800C4AF0(arg0 + 4, &D_80800A98_chstarspinnerctrl);
  func_800C4AF0(arg0 + 4, &D_80800AA8_chstarspinnerctrl);
  func_800E1610(0, 0x41200000, 0x3F666666, arg0 + 4);
  rumble_playEven(0, 0x40000000, 0x3E800000);
}

extern s32 D_808008E0_chstarspinnerctrl;
extern s32 D_808008F4_chstarspinnerctrl;

s32 chstarspinnerctrl_spawnLight(s32 arg0, s32 arg1) {
    s32 temp_v0;

    if ((flag_getValue(FLAG_0EA_MAGIC_POWER_STAR_SPINNER) == 0) && (_glcutDll_isSpecialCutsceneActive() == 0)) {
        return 0;
    }
    temp_v0 = light_createNew();
    light_setRange(temp_v0, &D_808008E0_chstarspinnerctrl);
    light_setColors(temp_v0, &D_808008F4_chstarspinnerctrl);
    light_setPosition(temp_v0, arg1);
    light_setFlags(temp_v0, 9);
    return temp_v0;
}

extern s32 D_808008E8_chstarspinnerctrl[3];
void ml_vec3i_copy_dupe(s32[3], s32[3]);
void ml_lerpColor(s32 *, s32 *, s32 *, f32);
Actor *_subaddiefind_findActorByPropId(s32 propId, s32 *);
Actor *_subaddiefind_findNextActorByPropId(s32 propId, s32 *);
void _subaddiefade_setColor(Actor *, s32 *);

typedef struct {
    u8 pad0[0x14];
    f32 unk14;
} Struct_chstarspinnerctrl_69C;

void chstarspinnerctrl_updateStarColors(Actor *this) {
    Actor *actor;
    s32 sp30;
    s32 color[3];

    switch (this->unk70_10) {
    case 1:
    case 2:
        ml_vec3i_copy_dupe(color, D_808008E8_chstarspinnerctrl);
        break;
    case 3: {
        f32 t;

        t = ((Struct_chstarspinnerctrl_69C *)actor_getAdditionalMem(this, 0))->unk14;
        ml_lerpColor(color, D_808008E8_chstarspinnerctrl, (s32 *)&D_808008F4_chstarspinnerctrl, t);
        break;
    }
    case 4:
    case 5:
        ml_vec3i_copy_dupe(color, (s32 *)&D_808008F4_chstarspinnerctrl);
        break;
    }
    actor = _subaddiefind_findActorByPropId(0x336, &sp30);
    while (actor != NULL) {
        _subaddiefade_setColor(actor, color);
        actor = _subaddiefind_findNextActorByPropId(0x336, &sp30);
    }
}

s32 chstarspinnerctrl_updateStarLight(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *actor;
    s32 done;

    done = flag_getValue(FLAG_0EA_MAGIC_POWER_STAR_SPINNER) || _glcutDll_isSpecialCutsceneActive();
    if (arg0->unk3C == NULL) {
        return 0;
    }
    actor = actorList_getFromMarker(arg0->unk3C);
    if (done && (arg2 == 0)) {
        arg2 = chstarspinnerctrl_spawnLight((s32)arg0, arg1);
        if (arg2 != 0) {
            light_setColors(arg2, D_808008E8_chstarspinnerctrl);
        }
    }
    if (arg2 == 0) {
        return 0;
    }
    light_setPosition(arg2, arg1);
    switch (actor->unk70_10) {
        case 1:
        case 2:
            light_free(arg2);
            arg2 = 0;
            break;
        case 3:
            light_setColors(arg2, &D_808008F4_chstarspinnerctrl);
            return arg2;
        case 4:
        case 5:
            light_setColors(arg2, &D_808008F4_chstarspinnerctrl);
            break;
    }
    return arg2;
}
