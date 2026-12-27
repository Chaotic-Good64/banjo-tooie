#include "ch/factory/roofbits.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x30];
    f32 unk30;
} Struct_chfactoryroofbits_414;

typedef struct {
    ActorMarker *unk0;
} Struct_chfactoryroofbits_414_arg2;

typedef struct {
    f32 v[3];
} Struct_chfactoryroofbits_A98;

void _chdoormake_setEntryValue(Actor *, s32, s32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void _chexploder_queueAtPosition(void *, void *, u32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
f32 actor_getModelHeight(Actor *);
s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
Actor* actorList_getFromMarker(ActorMarker *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
ActorMarker *event_getPointerArg(void);
void _chexploder_setVelocityRange(Actor *, f32, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 actorMarker_mark_delete(s32);
void actor_mark_delete(Actor*);
void *func_800B53A4(s32);
void particleEmitter_setVelocityRange(void *, s32, s32, s32, s32, s32, s32);
void particleEmitter_emitN(void *, s32);
void modelRender_setAxisScale(f32, f32, s32);
void _glcutDll_startCutscene(MapId, u32);
void _chdoormake_openAlongYaw(s32, f32, u32, s32);
void _chdoormake_setMotionSpeed(s32, f32);
void _chdoormake_entrypoint_6(s32, f32);
void _chdoormake_setPreset(s32, u32);

void chfactoryroofbits_triggerExplosion(Actor *arg0);
s32 chfactoryroofbits_getObjectFlag(s32 arg0);
s32 chfactoryroofbits_getObjectPlacement(u32 id, f32 *position, f32 *size, f32 *rotation);

void func_80102EC0(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chfactoryroofbits_actor28B_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfactoryroofbits_actor28B_eventHandler(Actor *actor, s32 event, s32 arg2);
void chfactoryroofbits_actor3F2_draw(u8 *arg0, s32 arg1);
void chfactoryroofbits_actor3F2_init(Actor *actor);
s32 chfactoryroofbits_actor3F2_eventHandler(Actor *actor, s32 event, Struct_chfactoryroofbits_414_arg2 arg2);
void _chdoor_update(Actor *);
void chfactoryroofbits_actor3F3_init(Actor *actor);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);
void _chswitch_update(Actor *);
void chfactoryroofbits_actor3F4_init(s32 arg0);
void chfactoryroofbits_actor3F4_eventHandler(Actor *this, s32 arg1, s32 arg2);
extern u8 D_8011A248[];
void chfactoryroofbits_actor474_init(s32 arg0);
s32 chfactoryroofbits_actor474_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chfactoryroofbits_actor4D9_init(s32 arg0);
s32 chfactoryroofbits_actor4D9_eventHandler(s32 *arg0, s32 arg1, s32 arg2);

s32 D_80800920_chfactoryroofbits[18] = {
    0x0510001D, 0x09DD002B, 0x06000800, 0x00220200, 0x02800600, 0x08000015, 0x00000026, 0x00190000,
    0x0007002C, 0xFFEC0014, 0xFFEC0014, 0x00280014, 0x00206060, 0x6080000A, 0xFFECFFCE, 0xFFEC0014,
    0x00320014, 0x051A0000,
};

s32 D_80800968_chfactoryroofbits[3] = { 0x001304A0, 0x00166D60, 0x00000000 };

ActorData D_80800974_chfactoryroofbits = {
    /*0x0*/ 0x123,
    /*0x2*/ 0x28B,
    /*0x4*/ 0x710,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0x196,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactoryroofbits_actor28B_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chfactoryroofbits_actor28B_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808009BC_chfactoryroofbits[16] = {
    0x001D070F, 0x00161000, 0x002B0400, 0x0600001B, 0xFE70FE70, 0x00220066, 0x00800066, 0x00800027,
    0xFE70FE70, 0x01900190, 0x000AFFB5, 0x000FFFB5, 0x004B0032, 0x004B0015, 0x000000CC, 0x00000000,
};

s32 D_808009FC_chfactoryroofbits[3] = { 0x0013048D, 0x00166D60, 0x00000000 };

ActorData D_80800A08_chfactoryroofbits = {
    /*0x0*/ 0x135,
    /*0x2*/ 0x3F2,
    /*0x4*/ 0x70E,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ chfactoryroofbits_actor3F2_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactoryroofbits_actor3F2_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chfactoryroofbits_actor3F2_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800A50_chfactoryroofbits = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x3F3,
    /*0x4*/ 0x70D,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC04,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactoryroofbits_actor3F3_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chfactoryroofbits_A98 D_80800A98_chfactoryroofbits = { { -2260.0f, 5500.0f, -1139.0f } };

ActorData D_80800AA4_chfactoryroofbits = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x3F4,
    /*0x4*/ 0x889,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A220,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactoryroofbits_actor3F4_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chfactoryroofbits_actor3F4_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800AEC_chfactoryroofbits = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x474,
    /*0x4*/ 0x86D,
    /*0x6*/ 1,
    /*0x8*/ D_8011A248,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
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
    /*0x32*/ 0,
    /*0x34*/ chfactoryroofbits_actor474_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chfactoryroofbits_actor474_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800B34_chfactoryroofbits = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x4D9,
    /*0x4*/ 0x8CD,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactoryroofbits_actor4D9_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chfactoryroofbits_actor4D9_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfactoryroofbits_actor28B_init(Actor *actor) {
    ml_vec3f_assign_value(actor->position, -1124.0f, 9002.0f, 1596.0f);
}

s32 chfactoryroofbits_actor28B_eventHandler(Actor *actor, s32 event, s32 arg2) {
    f32 position[3];

    if (event == 0x40) {
        ml_vec3f_copy(position, actor->position);
        ml_translateAngleDist(position, actor->rotation[1], -150.0f);
        position[1] -= 50.0f;
        _chexploder_queueAtPosition(actor, position, 0xC);
        return 1;
    }
    if (event == 0x90) {
        chfactoryroofbits_triggerExplosion(actor);
        return 1;
    }
    return 0;
}

void chfactoryroofbits_triggerExplosion(Actor *arg0) {
    Actor *actor = actorList_getFromMarker(event_getPointerArg());
    _chexploder_setVelocityRange(actor, 600.0f, 800.0f);
    flag_setValueTrue(FLAG_196_UNK);
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800920_chfactoryroofbits);
    _subaddieaudioquick_playSound(arg0, arg0->position, D_80800968_chfactoryroofbits);
}

ActorData* chfactoryroofbits_actor28B_getActorData()
{
    return &D_80800974_chfactoryroofbits;
}

s32 chfactoryroofbits_getObjectFlag(s32 arg0) {
    switch (arg0) {                                 /* irregular */
    case 0x4B:
        return 0x197;
    case 0x4C:
        return 0x198;
    case 0x4D:
        return 0x199;
    case 0x4E:
        return 0x19A;
    case 0xE:
        return 0x19B;
    default:
        return 0;
    }
}

s32 chfactoryroofbits_getObjectPlacement(u32 id, f32 *position, f32 *size, f32 *rotation) {
    switch (id) {
        case 0x4B:
            ml_vec3f_assign_value(position, -1397.0f, 8063.0f, -632.0f);
            ml_vec3f_assign_value(size, 0.94f, 0.73f, 1.0f);
            rotation[0] = 312.0f;
            break;
        case 0x4C:
            ml_vec3f_assign_value(position, 174.0f, 8066.0f, -1017.0f);
            ml_vec3f_assign_value(size, 0.94f, 0.73f, 1.0f);
            rotation[0] = 312.0f;
            break;
        case 0x4D:
            ml_vec3f_assign_value(position, -1138.0f, 2148.0f, 2300.0f);
            ml_vec3f_assign_value(size, 1.8f, 1.8f, 1.8f);
            rotation[0] = 0.0f;
            break;
        case 0x4E:
            ml_vec3f_assign_value(position, 2303.0f, 2143.0f, -376.0f);
            ml_vec3f_assign_value(size, 1.8f, 1.8f, 1.8f);
            rotation[0] = 0.0f;
            break;
        case 0xE:
            ml_vec3f_assign_value(position, 2645.0f, 1494.0f, 2645.0f);
            ml_vec3f_assign_value(size, 1.14f, 1.0f, 1.0f);
            rotation[0] = 0.0f;
            break;
        default:
            return 1;
    }
    return flag_getValue(chfactoryroofbits_getObjectFlag(id));
}

void chfactoryroofbits_actor3F2_init(Actor *actor) {
    if (chfactoryroofbits_getObjectPlacement(actor->unk6C_21, actor->position, &actor->actorDataf[4], actor->rotation)) {
        actorMarker_mark_delete(actor->marker);
    }
}

s32 chfactoryroofbits_actor3F2_eventHandler(Actor *actor, s32 event, Struct_chfactoryroofbits_414_arg2 arg2) {
    void *emitter;

    if (event == 0x40) {
        if (arg2.unk0->unk18_16) {
            if (actorList_getFromMarker(arg2.unk0)->unk6C_9 == 0x15D) {
                emitter = func_800B53A4(0x20);
                func_800BABB8(emitter, actor->position, 0, ((Struct_chfactoryroofbits_414 *)actor)->unk30 * 0.5f, D_808009BC_chfactoryroofbits);
                particleEmitter_setVelocityRange(emitter, -0xC8, 0x190, -0xC8, 0xC8, 0x320, 0xC8);
                particleEmitter_emitN(emitter, 0x20);
            } else {
                emitter = func_800B53A4(0x10);
                func_800BABB8(emitter, actor->position, 0, ((Struct_chfactoryroofbits_414 *)actor)->unk30, D_808009BC_chfactoryroofbits);
                particleEmitter_emitN(emitter, 0x10);
            }
        } else {
            emitter = func_800B53A4(8);
            func_800BABB8(emitter, actor->position, 0, ((Struct_chfactoryroofbits_414 *)actor)->unk30 * 1.25f, D_808009BC_chfactoryroofbits);
            particleEmitter_emitN(emitter, 8);
        }
        _subaddieaudioquick_playSound(actor, actor->position, D_808009FC_chfactoryroofbits);
        flag_setValueTrue(chfactoryroofbits_getObjectFlag(actor->unk6C_21));
        actor_mark_delete(actor);
        return 1;
    }
    return 0;
}

void chfactoryroofbits_actor3F2_draw(u8 *arg0, s32 arg1) {
    modelRender_setAxisScale(*(f32 *)(arg0 + 0x28), *(f32 *)(arg0 + 0x2C), *(s32 *)(arg0 + 0x30));
    func_80101870(arg0, arg1);
}

ActorData* chfactoryroofbits_actor3F2_getActorData()
{
    return &D_80800A08_chfactoryroofbits;
}

void chfactoryroofbits_actor3F3_init(Actor *actor) {
    _chdoormake_openToOffset(actor, actor->rotation[1], 90.0f, actor_getModelHeight(actor), 0x20AE, 0xA08);
    _chdoormake_setMotionSpeed(actor, 3.0f);
    _chdoormake_entrypoint_6(actor, 7.0f);
    _chdoormake_setPreset(actor, 4);
    _chdoormake_entrypoint_9(actor, 0, 1, 0x10);
    _chdoormake_setEntryValue(actor, 0, 0x19C);
    _chdoormake_entrypoint_9(actor, 1, 0xB, 0x10);
    _chdoormake_setEntryValue(actor, 1, 0x19D);
}

ActorData* chfactoryroofbits_actor3F3_getActorData()
{
    return &D_80800A50_chfactoryroofbits;
}

void chfactoryroofbits_actor3F4_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG3_A08_UNK);
}

void chfactoryroofbits_actor3F4_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    Struct_chfactoryroofbits_A98 pos;

    switch (arg1) {
        case 0x3D:
            pos = D_80800A98_chfactoryroofbits;
            func_80108528(0x3F3, pos.v, 0x10E, &this);
            break;
        case 0x95:
            if (!_subaddiefind_findActorByPropId(0x3F3, 0)) {
                func_80108B04(this, 0);
            }
            break;
    }
    _chswitch_actor33F_eventHandler(this, arg1, arg2);
}

ActorData* chfactoryroofbits_actor3F4_getActorData()
{
    return &D_80800AA4_chfactoryroofbits;
}

void chfactoryroofbits_actor474_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG_163_STATION_UNLOCKED_GI);
    _chswitch_entrypoint_9(arg0);
}

s32 chfactoryroofbits_actor474_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        _glcutDll_startCutscene(0x102, 0x44);
    }
    return _chswitch_actor33F_eventHandler(actor, arg1, arg2);
}

ActorData* chfactoryroofbits_actor474_getActorData()
{
    return &D_80800AEC_chfactoryroofbits;
}

void chfactoryroofbits_actor4D9_init(s32 arg0) {
    _chdoormake_openAlongYaw(arg0, 90.0f, 0x80, 0x355);
    _chdoormake_setMotionSpeed(arg0, 3.0f);
    _chdoormake_entrypoint_6(arg0, 1.0f);
    _chdoormake_setPreset(arg0, 4);
}

s32 chfactoryroofbits_actor4D9_eventHandler(s32 *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x49) {
        if (arg2 == 0x86) {
            _capod_entrypoint_13(*arg0, 0, 0x12, 0x910);
            return _chdoor_eventHandler(arg0, 7, 0);
        }
        return 0;
    }
    return _chdoor_eventHandler(arg0, arg1, arg2);
}

ActorData* chfactoryroofbits_actor4D9_getActorData()
{
    return &D_80800B34_chfactoryroofbits;
}
