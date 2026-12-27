#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    f32 unk28[3];
    u8 unk34;
} Struct_chworlddoors_214;

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
    u8 pad74[5];
    u8 unk79_4 : 4;
    u8 unk79_0 : 4;
} Struct_chworlddoors_eh;

s32 _sujiggy_getDoorLinkId(s32);
void particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
s32 _gspropctrl_entrypoint_12(Prop *);
s32 _gspropctrl_entrypoint_13(Prop *);
s32 _gspropctrl_getPosition(Prop *);
void graphics_drawViewportColorOverlay(GraphicsBuffers *, s32, s32 *);
f32 _capod_getUcamTime(void);
s32 _gccubesearch_findPropsByActorId(s32, Prop **, s32);
void _nodeprop_getPosition(Prop *, f32 *);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
void ml_vec3f_add(f32[3], f32[3]);
void camShake_setStrength(s32 arg0, f32 arg1);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void sfxsource_setSoundListVolume(s32);
s32 timer_reachedZero_dupe(f32 *);
void ml_vec3f_copy(f32 *, f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
u8 _subaddieaudioloop_setActive(u8, f32 *, s32, s32 *, s32);
s8 _subaddieaudioloop_freeSource(u8);
void _glcutDll_finishMapTransition();
f32 actor_getModelRadius(Actor *);
void func_800DF830(s32);
void *asset_load(s32);
void *modelRender_drawModelToBuffer(GraphicsBuffers *, f32 *, f32 *, f32, f32 *, s32);
void func_80101870(Actor *, GraphicsBuffers *);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
void _capod_entrypoint_13(ActorMarker*, ActorMarker*, u32, u32); 
void gcsfx_playPacked(u32);
void camShake_stop(s32 arg0);
void _subaddieaudioloop_freeActorSource(Actor*);
void actor_setDrawListBit(Actor*, s32);
s32 event_sendToActorsOfType(s32 propId, s32 eventId, s32);
s32 camShake_play(s32, f32, f32);
void rumble_playEven(s32, f32, f32);
void func_80101FDC(Actor*, u32);
s32 _sujiggy_getDoorActorId(s32);

void chworlddoors_spawnDoorParticles(Actor *actor);
s32 chworlddoors_findJiggyDoor(Actor *actor);
void chworlddoors_setState(Actor *arg0, s32 arg1);

void chworlddoors_update(Actor *actor);
void func_80105834(Actor *);
void chworlddoors_draw(Actor *actor, GraphicsBuffers *buffers);
void chworlddoors_free(Actor *arg0);
void *func_80108ED0();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chworlddoors_eventHandler(Actor *this, s32 arg1, s32 arg2);

s32 D_80800990_chworlddoors[18] = {
    0x001D09E5, 0x001BFCE0, 0xFDA8002D, 0x032003E8, 0x000E0000, 0x00280016, 0x10020022, 0x0033004C,
    0x009900E6, 0x00150000, 0x00CC002B, 0x00C00180, 0x0004004C, 0x00070002, 0x00000000, 0xC3350000,
    0xC3100000, 0xC30B0000,
};

s32 D_808009D8_chworlddoors[4] = { 0x00130673, 0x00200002, 0x000A00D9, 0x00000000 };
s32 D_808009E8_chworlddoors[4] = { 0x001304A9, 0x0002001E, 0x000A0100, 0x00000000 };
s32 D_808009F8_chworlddoors[3] = { 255, 255, 255 };

ActorData D_80800A04_chworlddoors = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x51B,
    /*0x4*/ 0x966,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chworlddoors_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chworlddoors_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1000,
    /*0x28*/ chworlddoors_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8040,
    /*0x3E*/ 0x402,
    /*0x40*/ chworlddoors_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chworlddoors_spawnDoorParticles(Actor *actor) {
    f32 pos[3];

    ml_vec3f_copy(pos, &actor->actorDataf[4]);
    ml_translateAngleDist_3D(pos, actor->rotation[0], actor->rotation[1], -50.0f);
    particleEmitter_spawnFromCommands(&actor->actorDataf[4], pos, 1.0f, 6, D_80800990_chworlddoors);
}

s32 chworlddoors_findJiggyDoor(Actor *actor) {
    Prop *props[2];
    f32 angles[2];
    s32 result;
    s32 count;
    s32 i;
    s32 jiggy;
    Prop **prop;

    jiggy = _sujiggy_getDoorLinkId(actor->unk79_4);
    count = _gccubesearch_findPropsByActorId(0x4DC, props, 2);
    i = 0;
    if (count > 0) {
        prop = props;
        do {
            if (_gspropctrl_getPosition(*prop) == jiggy + 0x32) {
                _nodeprop_getPosition(*prop, actor->actorDataf);
                result = _gspropctrl_entrypoint_13(*prop) - 1;
                actor->rotation[2] = _gspropctrl_entrypoint_12(*prop);
            }
            i++;
            prop++;
        } while (i != count);
    }
    count = _gccubesearch_findPropsByActorId(0x4DD, props, 2);
    i = 0;
    if (count > 0) {
        prop = props;
        do {
            if (_gspropctrl_getPosition(*prop) == jiggy + 0x32) {
                _nodeprop_getPosition(*prop, &actor->actorDataf[4]);
                actor->unk54 = _gspropctrl_entrypoint_13(*prop) / 10.0f;
                actor->unk50 = _gspropctrl_entrypoint_12(*prop) / 10.0f;
            }
            i++;
            prop++;
        } while (i != count);
    }
    ml_getAnglesBetween(&actor->actorDataf[4], actor->actorDataf, angles);
    actor->rotation[0] = angles[0];
    actor->rotation[1] = angles[1];
    ml_getOffsetFromRotation(actor->actorDataf, angles, 4000.0f);
    ml_vec3f_add(actor->actorDataf, &actor->actorDataf[4]);
    return result;
}

void chworlddoors_setState(Actor *arg0, s32 arg1) {
    u32 temp;

    switch (arg1) {
        case 1:
            temp = chworlddoors_findJiggyDoor(arg0);
            ml_vec3f_copy(arg0->position, arg0->actorDataf);
            _capod_entrypoint_13(arg0->marker, arg0->marker, temp, 0x6830);
            arg0->unk58 = 0.0f;
            break;
        case 2:
            ((Struct_chworlddoors_214 *)arg0)->unk34 = 0;
            arg0->unk58 = 1.0f;
            break;
        case 3:
            arg0->unk58 = 0.8f;
            ((Struct_chworlddoors_214 *)arg0)->unk34 = 0;
            gcsfx_playPacked(0x7FFFFC90);
            break;
        case 4:
            camShake_stop(((Struct_chworlddoors_214 *)arg0)->unk24 - 1);
            _subaddieaudioloop_freeActorSource(arg0);
            arg0->unk58 = 2.0f;
            actor_setDrawListBit(arg0, 3);
            break;
        case 5:
            event_sendToActorsOfType(_sujiggy_getDoorActorId(arg0->unk79_4), 7, arg0->unk50);
            arg0->unk58 = arg0->unk50;
            break;
        case 6:
            if (arg0->unk79_4 == 0) {
                ((Struct_chworlddoors_214 *)arg0)->unk24 = camShake_play(2, 50.0f, 0.5f);
                rumble_playEven(0, 1.0f, 0.4f);
            }
            arg0->unk58 = arg0->unk54;
            break;
    }
    func_80101FDC(arg0, arg1);
}

void chworlddoors_update(Actor *actor) {
    f32 strength;

    switch (actor->unk70_10) {
        case 1:
            strength = _capod_getUcamTime();
            if (strength < 0.1f) {
                strength = 0.1f;
            }
            if (actor->actorData[3] == 0) {
                actor->actorData[3] = camShake_play(0, 0.0f, 1.0f) + 1;
            }
            camShake_setStrength(actor->actorData[3] - 1, strength * 10.0f);
            _subaddieaudioloop_update(actor, actor->position, 1, D_808009E8_chworlddoors);
            sfxsource_setSoundListVolume(24000.0f * strength);
            rumble_playEven(0, strength, 0.1f);
            break;
        case 2:
            _subaddieaudioloop_update(actor, actor->position, 1, D_808009E8_chworlddoors);
            sfxsource_setSoundListVolume(24000);
            rumble_playEven(0, 1.0f, 0.1f);
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chworlddoors_setState(actor, 3);
                ml_vec3f_copy(actor->position, &actor->actorDataf[4]);
            } else {
                ml_vec3f_interpolate(actor->position, actor->actorDataf, &actor->actorDataf[4], ml_map_f(actor->unk58, 1.0f, 0.0f, 0.0f, 1.0f));
            }
            ((Struct_chworlddoors_214 *)actor)->unk34 = _subaddieaudioloop_setActive(((Struct_chworlddoors_214 *)actor)->unk34, actor->position, 1, D_808009D8_chworlddoors, 0);
            break;
        case 3:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chworlddoors_setState(actor, 4);
                ((Struct_chworlddoors_214 *)actor)->unk34 = _subaddieaudioloop_freeSource(((Struct_chworlddoors_214 *)actor)->unk34);
                _subaddieaudioloop_freeActorSource(actor);
            } else {
                _subaddieaudioloop_update(actor, actor->position, 1, D_808009E8_chworlddoors);
                sfxsource_setSoundListVolume(24000);
                rumble_playEven(0, 1.0f, 0.1f);
                chworlddoors_spawnDoorParticles(actor);
                actor->scale = ml_map_f(actor->unk58, 0.8f, 0.0f, 1.0f, 0.001f);
                ((Struct_chworlddoors_214 *)actor)->unk34 = _subaddieaudioloop_setActive(((Struct_chworlddoors_214 *)actor)->unk34, actor->position, 1, D_808009D8_chworlddoors, 0);
                _subaddieaudioloop_update(actor, actor->position, 1, D_808009E8_chworlddoors);
                sfxsource_setSoundListVolume(24000);
            }
            break;
        case 4:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chworlddoors_setState(actor, 5);
            }
            break;
        case 5:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chworlddoors_setState(actor, 6);
            }
            break;
        case 6:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                _glcutDll_finishMapTransition();
            }
            break;
    }
}

s32 chworlddoors_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x49:
            if ((arg2 >= 0x7A) && (arg2 < 0x84)) {
                ((Struct_chworlddoors_eh *)this)->unk79_4 = arg2 - 0x7A;
                actor_setDrawListBit(this, 0);
                chworlddoors_setState(this, 1);
                return 1;
            }
            actor_mark_delete(this);
            return 0;
        case 0xB:
            if (((Struct_chworlddoors_eh *)this)->unk72_10 == 1) {
                chworlddoors_setState(this, 2);
            }
            return 3;
    }
    return 0;
}

void chworlddoors_free(Actor *arg0)
{
  u32 temp_v0;
  temp_v0 = arg0->actorData[3];
  if (temp_v0 != 0)
  {
    camShake_stop(temp_v0 - 1);
  }
  if (arg0->unk5F != 0)
  {
    _subaddieaudioloop_freeActorSource(arg0);
  }
}

void chworlddoors_draw(Actor *actor, GraphicsBuffers *buffers) {
    f32 savedPosition[3];
    f32 scale;
    s32 alpha;
    s32 fade;

    ml_vec3f_copy(savedPosition, actor->position);
    ml_translateAngleDist_3D(actor->position, actor->rotation[0], actor->rotation[1], actor_getModelRadius(actor));
    switch (actor->unk70_10) {
        case 3:
            scale = ml_map_f(actor->unk58, 0.8f, 0.0f, 0.0001f, 20.0f);
            alpha = ml_map_f(actor->unk58, 0.8f, 0.0f, 0.0f, 255.0f);
            func_800DF830(0);
            modelRender_drawModelToBuffer(buffers, &actor->actorDataf[4], actor->rotation, scale, NULL, asset_load(0x8CB));
            func_80101870(actor, buffers);
            graphics_drawViewportColorOverlay(buffers, alpha, D_808009F8_chworlddoors);
            break;
        case 2:
            func_80101870(actor, buffers);
            break;
        case 4:
            fade = ml_map_f(actor->unk58, 2.0f, 0.0f, 255.0f, 0.0f);
            graphics_drawViewportColorOverlay(buffers, fade, D_808009F8_chworlddoors);
            break;
    }
    ml_vec3f_copy(actor->position, savedPosition);
}

ActorData* chworlddoors_getActorData()
{
    return &D_80800A04_chworlddoors;
}
