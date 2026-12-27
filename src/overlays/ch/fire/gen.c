#include "common.h"
#include "gameflags.h"

void _capod_entrypoint_13(s32, s32, s32, s32);
void _dbmorph_applyTargets(void *, void *, void *, s32, void *);
s32 _idworld_getWorldObject(s32);
void _subaddieaudioloop_freeActorSource(Actor *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);
s32 actor_isAnimAt(Actor *, f32);
void actor_setAnimDuration(Actor *, f32);
void *modelbin_getMorphList(s32);
s32 func_800B53A4(s32);
void particleEmitter_setAsset(s32, s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void light_getPosition(s32, f32 *);
void light_getColor(s32, s32 *);
s32 light_findClosest(f32 *);
u8 asset_getModelVariant(s32);
f32 time_getUnclampedDelta(void);
void modelRender_setTextureOffset(u8, s32, s32);
void refPoints_getPosition(u32 *, s32, f32 *);
void func_800EDDDC(s32, f32 *, f32 *, f32);
void comusic_restartTrack(s32, s32);
s32 actor_preDraw(Actor *);
f32 actor_getAnimDuration(Actor *);
s32 marker_loadModel(ActorMarker *);
void *actor_getMorphVtxBuffer(Actor *, s32);
void light_setColors(s32, s32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_to_vec3i(s32 dst[3], f32 src[3]);
void ml_vec3i_assign_value(s32[3], s32, s32, s32);
void ml_vec3i_to_vec3f(f32 dst[3], s32 src[3]);
void *modelbin_getVtxList(s32);
void particleEmitter_emitN(s32, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);
void sfxsource_setPitch(u8, f32);
f32 time_getDelta(void);

s32 chfiregen_getFlagIndex(Actor *actor);
s32 chfiregen_getCutsceneIndex(Actor *actor);
void chfiregen_setLit(Actor *actor, s32 lit);
void chhoopswoop_hitHoop(Actor *actor, ActorMarker *marker);
void chfiregen_spawnParticles(Actor *actor, s32 count);
s32 chfiregen_findWorldObject(Actor *arg0);
s32 chfiregen_getWorldObject(Actor *arg0);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfiregen_Anim;

void chfiregen_updateFlame(Actor *actor);
void func_80105834(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chfiregen_initLight(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfiregen_updateEvent(Actor *actor, s32 arg1, s32 arg2);
void chfiregen_updateLight(Actor *actor);
void func_8010A730(Actor *, GraphicsBuffers *);
void chfiregen_setLightColor(Actor *actor);
void chfiregen_initLightColor(Actor *actor);
void chfiregen_updateWorldObject(Actor *arg0);
void func_808012F8_chfiregen(Actor *actor);
void chfiregen_updateWorldObjects(Actor *arg0);

s32 D_80801570_chfiregen[4] = { 0x001304B5, 0x000D00E6, 0x01190018, 0x00000000 };

s16 D_80801580_chfiregen[10] = {
    0x0206, 0x0013, 0x04B4, 0x0016, 0x61A8, 0x0001, 0x01F4, 0x1388,
    0x0000, 0x0000,
};

Struct_chfiregen_Anim D_80801594_chfiregen[4] = {
    { 0.0f, 0, 0 },
    { 10000000.0f, 0x1D8, 0 },
    { 0.4f, 0x1D8, 0 },
    { 0.6f, 0x1D8, 0 },
};

ActorData D_808015B4_chfiregen = {
    /*0x0*/ 0x244,
    /*0x2*/ 0x1AA,
    /*0x4*/ 0x66C,
    /*0x6*/ 1,
    /*0x8*/ D_80801594_chfiregen,
    /*0xC*/ chfiregen_updateFlame,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x88,
    /*0x26*/ 0x44,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLight,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chfiregen_updateEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808015FC_chfiregen = {
    /*0x0*/ 0x244,
    /*0x2*/ 0x1AC,
    /*0x4*/ 0x66C,
    /*0x6*/ 1,
    /*0x8*/ D_80801594_chfiregen,
    /*0xC*/ chfiregen_updateFlame,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x88,
    /*0x26*/ 0x44,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLight,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chfiregen_updateEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801644_chfiregen = {
    /*0x0*/ 0x244,
    /*0x2*/ 0x1AE,
    /*0x4*/ 0x66C,
    /*0x6*/ 1,
    /*0x8*/ D_80801594_chfiregen,
    /*0xC*/ chfiregen_updateFlame,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x88,
    /*0x26*/ 0x44,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLight,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chfiregen_updateEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080168C_chfiregen = {
    /*0x0*/ 0x244,
    /*0x2*/ 0x1B0,
    /*0x4*/ 0x66C,
    /*0x6*/ 1,
    /*0x8*/ D_80801594_chfiregen,
    /*0xC*/ chfiregen_updateFlame,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x88,
    /*0x26*/ 0x44,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLight,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chfiregen_updateEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808016D4_chfiregen = {
    /*0x0*/ 0x244,
    /*0x2*/ 0x1B2,
    /*0x4*/ 0x66C,
    /*0x6*/ 1,
    /*0x8*/ D_80801594_chfiregen,
    /*0xC*/ chfiregen_updateFlame,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x88,
    /*0x26*/ 0x44,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLight,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chfiregen_updateEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080171C_chfiregen = {
    /*0x0*/ 0x244,
    /*0x2*/ 0x1B4,
    /*0x4*/ 0x66C,
    /*0x6*/ 1,
    /*0x8*/ D_80801594_chfiregen,
    /*0xC*/ chfiregen_updateFlame,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x88,
    /*0x26*/ 0x44,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLight,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chfiregen_updateEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80801764_chfiregen[8] = { 0x000000FF, 0x000000FF, 0x000000FF, 0x00000064, 0x00000028, 0x00000000, 0x42C80000, 0x43960000 };

s32 D_80801784_chfiregen[14] = {
    0x00190001, 0x00062302, 0x002C0000, 0x00600000, 0x000000D8, 0x00000022, 0x010A01EB, 0x02000399,
    0x002A0000, 0x00020400, 0x07000015, 0x004C00B3, 0x00160004, 0x00000000,
};

ActorData D_808017BC_chfiregen = {
    /*0x0*/ 0x245,
    /*0x2*/ 0x1AB,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateLight,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ chfiregen_setLightColor,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLightColor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801804_chfiregen = {
    /*0x0*/ 0x245,
    /*0x2*/ 0x1AD,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateLight,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ chfiregen_setLightColor,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLightColor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080184C_chfiregen = {
    /*0x0*/ 0x245,
    /*0x2*/ 0x1AF,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateLight,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ chfiregen_setLightColor,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLightColor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801894_chfiregen = {
    /*0x0*/ 0x245,
    /*0x2*/ 0x1B1,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateLight,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ chfiregen_setLightColor,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLightColor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808018DC_chfiregen = {
    /*0x0*/ 0x245,
    /*0x2*/ 0x1B3,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateLight,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ chfiregen_setLightColor,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLightColor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801924_chfiregen = {
    /*0x0*/ 0x245,
    /*0x2*/ 0x1B5,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateLight,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ chfiregen_setLightColor,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_initLightColor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080196C_chfiregen = {
    /*0x0*/ 0x207,
    /*0x2*/ 0x2A7,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateWorldObject,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ func_808012F8_chfiregen,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_updateWorldObjects,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808019B4_chfiregen = {
    /*0x0*/ 0x207,
    /*0x2*/ 0x2A8,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateWorldObject,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ func_808012F8_chfiregen,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_updateWorldObjects,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808019FC_chfiregen = {
    /*0x0*/ 0x207,
    /*0x2*/ 0x2A9,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateWorldObject,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ func_808012F8_chfiregen,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_updateWorldObjects,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801A44_chfiregen = {
    /*0x0*/ 0x207,
    /*0x2*/ 0x2AA,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateWorldObject,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ func_808012F8_chfiregen,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_updateWorldObjects,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801A8C_chfiregen = {
    /*0x0*/ 0x207,
    /*0x2*/ 0x2AB,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateWorldObject,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ func_808012F8_chfiregen,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_updateWorldObjects,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801AD4_chfiregen = {
    /*0x0*/ 0x207,
    /*0x2*/ 0x2AC,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chfiregen_updateWorldObject,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ func_808012F8_chfiregen,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfiregen_updateWorldObjects,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chfiregen_updateEvent(Actor *actor, s32 arg1, s32 arg2) {
    u8 temp;

    switch (arg1) {
        case 0x1F:
            temp = asset_getModelVariant(actor->marker->unk14);
            actor_preDraw(actor);
            if (temp) {
                modelRender_setTextureOffset(temp, 0, actor->unk79_4);
            }
            break;
        case 0x40:
            chhoopswoop_hitHoop(actor, *(ActorMarker **)&arg2);
            return 1;
        default:
            return 0;
    }
    return 1;
}

ActorData* chfiregen_actor1AA_getActorData()
{
    return &D_808015B4_chfiregen;
}

ActorData* chfiregen_actor1AC_getActorData()
{
    return &D_808015FC_chfiregen;
}

ActorData* chfiregen_actor1AE_getActorData()
{
    return &D_80801644_chfiregen;
}

ActorData* chfiregen_actor1B0_getActorData()
{
    return &D_8080168C_chfiregen;
}

ActorData* chfiregen_actor1B2_getActorData()
{
    return &D_808016D4_chfiregen;
}

ActorData* chfiregen_actor1B4_getActorData()
{
    return &D_8080171C_chfiregen;
}

void chfiregen_updateFlame(Actor *actor) {
    f32 duration;
    f32 delta = time_getUnclampedDelta();
    s32 model;
    void *morph;

    _sudeflect_updateCylinderCollisions(actor->position, 80.0f, 0, 75.0f, 0xA);
    if (actor->unk64_19) {
        actor->actorDataf[0] -= delta;
        if (actor->actorDataf[0] < 0.0f) {
            actor->actorDataf[0] = 0;
            actor->unk64_19 = FALSE;
        }
    } else {
        actor->actorDataf[0] += delta;
        if (actor->actorDataf[0] > 0.3f) {
            actor->actorDataf[0] = 0.3f;
            actor->unk64_19 = TRUE;
        }
    }
    actor->unk79_4 = (s32)ml_map_f(actor->actorDataf[0], 0, 0.3f, 0.0f, 4.49f);
    if (delta < actor->unk58) {
        actor->unk58 -= delta;
    } else {
        actor->unk58 = 0.0f;
        actor->actorDataf[5] = 0.0f;
    }
    actor->unk6C_0++;
    switch (actor->unk70_10) {
        case 2:
            if (actor->actorDataf[6] <= 0.95f) {
                actor->actorDataf[6] += 0.05f;
            }
            if (actor->actorDataf[7] <= 1.0f - 0.16f) {
                actor->actorDataf[7] += 0.16f;
            }
            actor->unk54 += 0.0075f;
            if (actor->unk54 > 1.0f) {
                actor->unk54 = 1.0f;
            }
            if (actor->unk54 < 0.6f) {
                actor->unk54 = 0.6f;
            }
            if (actor->unk5F == 0) {
                actor->unk5F = sfxsource_playSoundList(0, actor->position, D_80801580_chfiregen);
            }
            sfxsource_setPitch(actor->unk5F, actor->unk54);
            sfxsource_playSoundList(actor->unk5F, NULL, NULL);
            if (actor->unk58 <= 0.0f) {
                _subaddieaudioloop_freeActorSource(actor);
                chfiregen_setLit(actor, 0);
                actor->unk70_10 = 1;
            }
            if (rand_f() < 0.005f) {
                actor->unk70_10 = 3;
                actor->rotation[0] = 1;
                chfiregen_setLit(actor, 0);
                actor_setAnimDuration(actor, 0.7f);
            }
            if (rand_f() < 0.08f && actor_isAnimAt(actor, 0.1f)) {
                chfiregen_spawnParticles(actor, 3);
                _subaddieaudioquick_playSound(actor, actor->position, D_80801570_chfiregen);
            }
            if (rand_f() < 0.25f) {
                chfiregen_spawnParticles(actor, 1);
            }
            break;
        case 1:
            if (actor->actorDataf[6] > 0.02f) {
                actor->actorDataf[6] -= 0.02f;
            }
            if (actor->actorDataf[7] >= 0.16f) {
                actor->actorDataf[7] -= 0.16f;
            }
            if (actor->unk58 != 0.0f) {
                chfiregen_setLit(actor, 1);
                actor->unk70_10 = 2;
                actor_setAnimDuration(actor, 0.4f);
                actor->unk54 = 0.6f;
            }
            duration = actor_getAnimDuration(actor);
            if (duration != 10000000.0f) {
                actor->unk54 -= 0.02f;
                if (actor->unk54 < 0.6f) {
                    actor->unk54 = 0.6f;
                }
                if (actor->unk5F == 0) {
                    actor->unk5F = sfxsource_playSoundList(0, actor->position, D_80801580_chfiregen);
                }
                sfxsource_setPitch(actor->unk5F, actor->unk54);
                sfxsource_playSoundList(actor->unk5F, NULL, NULL);
                duration += rand_fBounded(0.05f, 0.15f);
                if (duration > 4.0f) {
                    chfiregen_spawnParticles(actor, 3);
                    _subaddieaudioquick_playSound(actor, actor->position, D_80801570_chfiregen);
                    duration = 10000000.0f;
                    _subaddieaudioloop_freeActorSource(actor);
                }
                actor_setAnimDuration(actor, duration);
            }
            break;
        case 3:
            if (actor->actorDataf[6] > 0.02f) {
                actor->actorDataf[6] -= 0.02f;
            }
            if (actor->actorDataf[7] >= 0.16f) {
                actor->actorDataf[7] -= 0.16f;
            }
            if (rand_f() < 0.03f && actor_isAnimAt(actor, 0.1f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80801570_chfiregen);
            }
            if (actor->unk54 < 0.6f) {
                actor->unk54 = 0.6f;
            }
            if (actor->unk5F == 0) {
                actor->unk5F = sfxsource_playSoundList(0, actor->position, D_80801580_chfiregen);
            } else {
                sfxsource_setPitch(actor->unk5F, actor->unk54 - 0.2f);
                sfxsource_playSoundList(actor->unk5F, NULL, NULL);
            }
            actor->unk70_10 = 2;
            chfiregen_setLit(actor, 1);
            break;
    }
    if (actor->rotation[2] != actor->actorDataf[6] && (s32)actor->unk50 != -1) {
        if (actor->actorDataf[3] < 0.0f) {
            actor->rotation[2] = actor->actorDataf[6];
            actor->actorDataf[3] = 0.25f;
        } else {
            actor->actorDataf[3] -= delta;
        }
    }
    if (actor->actorDataf[7] > 0.02f) {
        model = marker_loadModel(actor->marker);
        morph = actor_getMorphVtxBuffer(actor, model);
        _dbmorph_applyTargets(modelbin_getMorphList(model), morph, modelbin_getVtxList(model), 1, &actor->actorDataf[7]);
    }
}

s32 chfiregen_getFlagIndex(Actor *actor) {
    switch (actor->unk6C_9) {
        case 0x1AA:
            return 0;
        case 0x1AC:
            return 1;
        case 0x1AE:
            return 2;
        case 0x1B0:
            return 3;
        case 0x1B2:
            return 4;
        case 0x1B4:
            return 5;
    }
    return 0;
}

s32 chfiregen_getCutsceneIndex(Actor *actor) {
    switch (actor->unk6C_9) {
        case 0x1AA:
            return 0;
        case 0x1AC:
            return 5;
        case 0x1AE:
            return 8;
        case 0x1B0:
            return 11;
        case 0x1B2:
            return 15;
    }
    return -1;
}

void chfiregen_setLit(Actor *actor, s32 lit) {
    s32 temp_v0;

    flag_setValue(chfiregen_getFlagIndex(actor), lit);
    if ((lit != 0) && (flag_getValue(FLAG2_678_UNK) == 0)) {
        temp_v0 = chfiregen_getCutsceneIndex(actor);
        if (temp_v0 != -1) {
            flag_setValue(FLAG2_678_UNK, 1);
            _capod_entrypoint_13((s32)actor->marker, 0, temp_v0, 0x10);
        }
    }
}

void chhoopswoop_hitHoop(Actor *actor, ActorMarker *marker) {
    if (marker->unk24_22 != 0x26D) {
        return;
    }
    if ((s32)actor->actorDataf[5] == 0) {
        actor->unk6C_0 = 0;
    }
    if ((s32)actor->actorDataf[5] < 2) {
        actor->actorDataf[5] += 1.0f;
        actor->unk58 = (s32)actor->unk74_7 - 0x32;
    } else if ((s32)actor->actorDataf[5] == 2) {
        actor->actorDataf[5] += 1.0f;
        if (actor->unk6C_0 < 0x28) {
            comusic_restartTrack(0xE, 0x7FBC);
            actor->unk58 = ((s32)actor->unk74_7 - 0x32) * 1.5f;
        }
    }
}

void chfiregen_initLight(Actor *actor) {
    actor->unk64_20 = 0;
    actor->scale = 3.0f;
    actor->unk50 = -1.0f;
    actor->actorDataf[3] = rand_fBounded(0.0f, 0.25f);
    actor->actorDataf[0] = rand_fBounded(0.0f, 1.0f);
    actor->unk64_19 = rand_percentChance(0.5f);
    if (flag_getValue(chfiregen_getFlagIndex(actor))) {
        actor->unk58 = (s32)actor->unk74_7 - 0x32;
        actor->unk70_10 = 2;
    }
}

void chfiregen_spawnParticles(Actor *actor, s32 count) {
    s32 emitter;
    f32 position[3];

    if (actor->unk7C_12) {
        refPoints_getPosition(actor->marker->unk4, 4, position);
        position[1] -= 100.0f;
        emitter = func_800B53A4(count);
        particleEmitter_setAsset(emitter, rand_percentChance(0.7f) ? 0x9DC : 0x9CA);
        func_800BABB8(emitter, position, NULL, 1.0f, D_80801784_chfiregen);
        particleEmitter_emitN(emitter, count);
    }
}

ActorData* chfiregen_actor1AB_getActorData()
{
    return &D_808017BC_chfiregen;
}

ActorData* chfiregen_actor1AD_getActorData()
{
    return &D_80801804_chfiregen;
}

ActorData* chfiregen_actor1AF_getActorData()
{
    return &D_8080184C_chfiregen;
}

ActorData* chfiregen_actor1B1_getActorData()
{
    return &D_80801894_chfiregen;
}

ActorData* chfiregen_actor1B3_getActorData()
{
    return &D_808018DC_chfiregen;
}

ActorData* chfiregen_actor1B5_getActorData()
{
    return &D_80801924_chfiregen;
}

void chfiregen_updateLight(Actor *actor) {
    f32 delta;
    s32 i;
    s32 color[3];

    delta = time_getDelta();
    if (actor->actorDataf[3] > 0.0f) {
        actor->actorDataf[3] -= delta;
        return;
    }
    if (flag_getValue(actor->unk6C_0)) {
        if (actor->unk70_10 != 3) {
            actor->unk70_10 = 2;
        }
    } else {
        if (actor->unk70_10 != 1) {
            actor->unk70_10 = 4;
        }
    }
    switch (actor->unk70_10) {
        case 2:
            if (actor->actorDataf[6] <= 0.85f) {
                actor->actorDataf[6] += 0.15f;
            } else {
                actor->unk70_10 = 3;
            }
            break;
        case 4:
            if (actor->actorDataf[6] >= 0.08f) {
                actor->actorDataf[6] -= 0.08f;
            } else {
                actor->unk70_10 = 1;
            }
            break;
    }
    if (actor->rotation[2] != actor->actorDataf[6]) {
        for (i = 0; i < 3; i++) {
            color[i] = actor->actorDataf[i] * actor->actorDataf[6];
        }
        light_setColors(actor->unk50, color);
        actor->rotation[2] = actor->actorDataf[6];
        actor->actorDataf[3] = 0.15f;
    }
}

void chfiregen_setLightColor(Actor *actor) {
    s32 color[3];

    if ((s32)actor->unk50 != -1) {
        ml_vec3f_to_vec3i(color, actor->actorDataf);
        light_setColors(actor->unk50, color);
    }
}

void chfiregen_initLightColor(Actor *actor) {
    s32 light;
    f32 sp30[3];
    s32 sp24[3];

    actor->actorDataf[3] = rand_fBounded(0.0f, 0.15f);
    actor->unk50 = -1.0f;
    switch (actor->unk6C_9) {
        case 0x1AB:
            actor->unk6C_0 = 0;
            break;
        case 0x1AD:
            actor->unk6C_0 = 1;
            break;
        case 0x1AF:
            actor->unk6C_0 = 2;
            break;
        case 0x1B1:
            actor->unk6C_0 = 3;
            break;
        case 0x1B3:
            actor->unk6C_0 = 4;
            break;
        case 0x1B5:
            actor->unk6C_0 = 5;
            break;
    }
    light = light_findClosest(actor->position);
    actor->unk50 = light;
    light_getPosition(light, sp30);
    ml_vec3f_copy(actor->actorDataf, sp30);
    light_getColor(light, sp24);
    ml_vec3i_to_vec3f(actor->actorDataf, sp24);
    ml_vec3i_assign_value(sp24, 0, 0, 0);
    light_setColors(actor->unk50, sp24);
}

ActorData* chfiregen_actor2A7_getActorData()
{
    return &D_8080196C_chfiregen;
}

ActorData* chfiregen_actor2A8_getActorData()
{
    return &D_808019B4_chfiregen;
}

ActorData* chfiregen_actor2A9_getActorData()
{
    return &D_808019FC_chfiregen;
}

ActorData* chfiregen_actor2AA_getActorData()
{
    return &D_80801A44_chfiregen;
}

ActorData* chfiregen_actor2AB_getActorData()
{
    return &D_80801A8C_chfiregen;
}

ActorData* chfiregen_actor2AC_getActorData()
{
    return &D_80801AD4_chfiregen;
}

s32 chfiregen_findWorldObject(Actor *arg0) {
    s32 sp1C;

    switch (arg0->unk6C_9) {
    case 0x2AA:
        sp1C = 0x1AD;
        break;
    case 0x2AB:
        sp1C = 0x1AE;
        break;
    }
    return _idworld_getWorldObject(sp1C);
}

s32 chfiregen_getWorldObject(Actor *arg0) {
    s32 sp1C;

    switch (arg0->unk6C_9) {
    case 0x2AA:
        sp1C = 0x1B0;
        break;
    case 0x2AB:
        sp1C = 0x1B1;
        break;
    }
    return _idworld_getWorldObject(sp1C);
}

void chfiregen_updateWorldObject(Actor *arg0) {
    f32 temp_f0;
    s32 temp_v0;
    f32 sp28[4];

    temp_f0 = time_getDelta();
    if (arg0->actorDataf[3] > 0.0f) {
        arg0->actorDataf[3] -= temp_f0;
        return;
    }
    if (flag_getValue(arg0->unk6C_0)) {
        if (arg0->unk70_10 != 3) {
            arg0->unk70_10 = 2;
        }
    } else {
        if (arg0->unk70_10 != 1) {
            arg0->unk70_10 = 4;
        }
    }
    switch (arg0->unk70_10) {
        case 2:
            if (arg0->actorDataf[6] <= 0.85f) {
                arg0->actorDataf[6] += 0.15f;
            } else {
                arg0->unk70_10 = 3;
            }
            break;
        case 4:
            if (arg0->actorDataf[6] >= 0.08f) {
                arg0->actorDataf[6] -= 0.08f;
            } else {
                arg0->unk70_10 = 1;
            }
            break;
    }
    if (arg0->rotation[2] != arg0->actorDataf[6]) {
        sp28[0] = arg0->actorDataf[6];
        sp28[1] = arg0->actorDataf[6];
        sp28[2] = arg0->actorDataf[6];
        sp28[3] = arg0->actorDataf[6];
        if ((temp_v0 = chfiregen_findWorldObject(arg0))) {
            func_800EDDDC(temp_v0, sp28, sp28, 5.0f);
        }
        if ((temp_v0 = chfiregen_getWorldObject(arg0))) {
            func_800EDDDC(temp_v0, sp28, sp28, 5.0f);
        }
        arg0->rotation[2] = arg0->actorDataf[6];
        arg0->actorDataf[3] = 0.15f;
    }
}

void func_808012F8_chfiregen(Actor *actor) {
}

void chfiregen_updateWorldObjects(Actor *arg0) {
    s32 temp_v0;
    f32 sp24[4];

    sp24[0] = arg0->actorDataf[6];
    sp24[1] = arg0->actorDataf[6];
    sp24[2] = arg0->actorDataf[6];
    sp24[3] = arg0->actorDataf[6];
    arg0->actorDataf[3] = rand_fBounded(0.0f, 0.15f);
    switch (arg0->unk6C_9) {
    case 0x2A7:
        arg0->unk6C_0 = 0;
        break;
    case 0x2A8:
        arg0->unk6C_0 = 1;
        break;
    case 0x2A9:
        arg0->unk6C_0 = 2;
        break;
    case 0x2AA:
        arg0->unk6C_0 = 3;
        break;
    case 0x2AB:
        arg0->unk6C_0 = 4;
        break;
    case 0x2AC:
        arg0->unk6C_0 = 5;
        break;
    }
    if ((temp_v0 = chfiregen_findWorldObject(arg0))) {
        func_800EDDDC(temp_v0, sp24, sp24, 5.0f);
    }
    if ((temp_v0 = chfiregen_getWorldObject(arg0))) {
        func_800EDDDC(temp_v0, sp24, sp24, 5.0f);
    }
}
