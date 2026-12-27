#include "common.h"
s32 gctransitionDll_isMapTransitionActive(void);
void _chbaddiesetup_addCallbackWithThreeArgs(void *, s32, s32, s32);

extern ActorData D_808003A0_chlightfader;
ActorData* chlightfader_getActorData()
{
    return &D_808003A0_chlightfader;
}
void chlightfader_init(s32 arg0) 
{
}
typedef struct {
    f32 unk0[2];
    s32 unk8[3];
} ChLightFaderColors;

typedef struct {
    s32 light;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    f32 unk10;
    ChLightFaderColors unk14[2];
} ChLightFader;

s32 timer_reachedZero(f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_scaleColor(u32 *, u32 *, f32);
void ml_vec3i_copy_dupe(s32 *, s32 *);
s32 main_getFrameCountBits(s32);
s32 gcbound_getViewportCount(void);
s32 func_800F6438(u32);
s32 gcbound_isCameraSelected(s32);
f32 *gcbound_getCameraPosition(s32);
s32 camera_isSphereVisible(void *, f32 *, f32);
s32 coords_isSphereVisible(f32 *, f32);
void light_setColors(s32, s32 *);
void light_setRange(s32, f32 *);
void light_free(s32);
void actorMarker_mark_delete(ActorMarker *);

void chlightfader_update(Actor *actor) {
    s32 done;
    ChLightFader *fader;
    f32 t;
    s32 i;
    f32 u;
    s32 pos[3];
    s32 changed;
    s32 visible;
    s32 j;

    fader = actor_getAdditionalMem(actor, 0);
    changed = FALSE;
    done = timer_reachedZero(&actor->unk58);
    t = ml_map_f(actor->unk58, 0.0f, fader->unk4, 1.0f, 0.1f);
    u = 1.0f - t;
    if (fader->unk8 & 1) {
        for (j = 0; j < 2; j++) {
            fader->unk14[1].unk0[j] = fader->unk14[0].unk0[j] * u;
        }
        changed = TRUE;
    }
    if (fader->unk8 & 2) {
        ml_scaleColor((u32 *)fader->unk14[1].unk8, (u32 *)fader->unk14[0].unk8, 1.0f - t);
    }
    ml_vec3i_copy_dupe(pos, fader->unk14[1].unk8);
    if (fader->unk8 & 4) {
        ml_scaleColor((u32 *)pos, (u32 *)pos, main_getFrameCountBits(1) ? 1.0f : 0.6f);
    }
    if (gcbound_getViewportCount() >= 2) {
        visible = FALSE;
        for (i = 0; i != 8; i++) {
            if (func_800F6438(i) && gcbound_isCameraSelected(i)) {
                f32 *point = gcbound_getCameraPosition(i);

                if (point != NULL && camera_isSphereVisible(point, actor->position, fader->unk10)) {
                    visible = TRUE;
                    break;
                }
            }
        }
    } else {
        visible = coords_isSphereVisible(actor->position, fader->unk10);
    }
    if (visible) {
        fader->unk10 = fader->unk14[1].unk0[1];
        light_setColors(fader->light, pos);
        if (changed) {
            light_setRange(fader->light, fader->unk14[1].unk0);
        }
    }
    if (done) {
        light_free(fader->light);
        actorMarker_mark_delete(actor->marker);
    }
}

extern s32 _chlightfader_startFade;
s32 chlightfader_updateLight(s32 arg0, s32 arg1, s32 arg2) {
    if (gctransitionDll_isMapTransitionActive() != 0) goto call_light;
    _chbaddiesetup_addCallbackWithThreeArgs(&_chlightfader_startFade, arg0, arg1, arg2);
    goto done;
call_light:
    light_free(arg0);
done:
    return 0;
}


void light_getPosition(s32, f32 *);
Actor *actor_spawnWithYaw_f32(u32, f32 *, s32);
u8 light_getFlags(s32);
void light_getColor(s32, s32 *);
void light_getRange(s32, f32 *);

void chlightfader_startFade(s32 light, s32 arg1, s32 arg2) {
    Actor *actor;
    ChLightFader *fader;
    f32 time;
    f32 pos[3];
    s32 i;

    time = *(f32 *)&arg1;
    light_getPosition(light, pos);
    actor = actor_spawnWithYaw_f32(0x33C, pos, 0);
    fader = actor_getAdditionalMem(actor, 0);
    fader->unkC = light_getFlags(light);
    for (i = 0; i < 2; i++) {
        light_getColor(light, fader->unk14[i].unk8);
        light_getRange(light, fader->unk14[i].unk0);
    }
    fader->light = light;
    fader->unk4 = time;
    fader->unk8 = arg2;
    fader->unk10 = fader->unk14[1].unk0[1];
    actor->unk58 = time;
}
