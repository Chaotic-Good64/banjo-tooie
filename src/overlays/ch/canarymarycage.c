#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chcanarymarycage_update;

void _chexploder_queueAtMarkerPosition(Actor *, s16 *, s32);
void flag_setValueTrue(s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void ml_vec3f_add(f32[3], f32[3]);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void func_8010D5DC(void);
void func_80101FDC(Actor *, u32);
s32 func_800F6438(u32);
void character_getCoords(s32, f32 [3]);
int position_isWithinRangeOf(f32 *, f32, f32 [3]);
void character_resetDrone(s32);
void character_setDroneCallback(s32 arg0, void *arg1, ActorMarker *arg2);
void character_droneToPositionAtAverageSpeed(s32, f32 *, f32);
void flag_setValue(s32 index, s32 set);
s32 actor_disableCollision(Actor *);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void activePlayer_pushOutOfCylinder(f32 *, f32, f32, f32);
void activePlayer_pushOutOfBoxAroundPoint(f32 *, f32, f32, f32);
Actor* actorList_getFromMarker(ActorMarker *);
void* event_getPointerArg(void);
void _chexploder_setAppendageVisibility(Actor*, s32, s32);
void _subaddielink_setMarker(s32*, s32);
void actor_drawWithOnscreenEvent(Actor *arg0, s32 arg1);
s32 event_sendToActorByMarker(ActorMarker*, s32, s32);
s32 actor_preDraw(Actor*);
void modelRender_setAppendageVisibility(s32, s32);
s32 func_80090270(void);
void _chexploder_setVelocityRange(Actor *, f32, f32);
Actor *_subaddielink_getActor(void *);

void chcanarymarycage_setState(Actor *actor, s32 arg1);
void chcanarymarycage_break(Actor *this, ActorMarker *marker);

void chcanarymarycage_update(Actor *this);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chcanarymarycage_free(s32 arg0);
void *func_80108ED0();
void chcanarymarycage_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chcanarymarycage_eventHandler(Actor *actor, s32 arg1, s32 arg2);

f32 D_80800610_chcanarymarycage[3] = { 0.0f, 0.0f, 1592.0f };
f32 D_8080061C_chcanarymarycage[3] = { 145.0f, -16.0f, 390.0f };

s32 D_80800628_chcanarymarycage[16] = {
    0x001D09DC, 0x00190001, 0x00062302, 0x000AFF6A, 0xFF38FF6A, 0x00960032, 0x0096002C, 0xFFB00060,
    0xFFB00050, 0x00D80050, 0x00220200, 0x04000200, 0x0300002B, 0x04000700, 0x00160004, 0x00000000,
};

s32 D_80800668_chcanarymarycage[3] = { 0x001304C8, 0x00167D00, 0x00000000 };

ActorData D_80800674_chcanarymarycage = {
    /*0x0*/ 0x25A,
    /*0x2*/ 0x176,
    /*0x4*/ 0x67D,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcanarymarycage_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0xC04,
    /*0x28*/ chcanarymarycage_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x8,
    /*0x32*/ 0,
    /*0x34*/ chcanarymarycage_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2000,
    /*0x40*/ chcanarymarycage_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chcanarymarycage_setState(Actor *actor, s32 arg1)
{
  f32 sp54[3];
  s32 i;
  func_80101FDC(actor, arg1);
  switch (actor->unk70_10)
  {
    case 3:
      for (i = 0; i != 8; i++)
    {
      if (func_800F6438(i))
      {
        character_getCoords(i, sp54);
        if (position_isWithinRangeOf(sp54, 420.0f, D_80800610_chcanarymarycage))
        {
          character_resetDrone(i);
          func_800F49A8(i, 1);
          func_800F4A00(i, 1);
          character_setDroneCallback(i, func_8010D5DC, actor->marker);
          character_droneToPositionAtAverageSpeed(i, D_8080061C_chcanarymarycage, 200.0f);
          actor->unk79_4++;
        }
      }
    }

      if (actor->unk79_4 == 0)
    {
      chcanarymarycage_setState(actor, 4);
    }
      break;

    case 4:
      flag_setValue((i != 8) * 0, 1);
      actor_disableCollision(actor);
      break;

    case 2:
      break;

  }

}

void chcanarymarycage_update(Actor *this) {

    switch (((Struct_chcanarymarycage_update *)this)->unk72_10) {
        case 1:
            ml_vec3f_getVecFromYaw((f32 *)((u8 *)this + 0x18), *(f32 *)((u8 *)this + 0x48) + 180.0f, 60.0f);
            ml_vec3f_add((f32 *)((u8 *)this + 0x18), this->position);
            activePlayer_pushOutOfCylinder((f32 *)((u8 *)this + 0x18), 440.0f, 0.0f, 280.0f);
            ml_vec3f_getVecFromYaw((f32 *)((u8 *)this + 0x18), *(f32 *)((u8 *)this + 0x48), 145.0f);
            ml_vec3f_add((f32 *)((u8 *)this + 0x18), this->position);
            ((f32 *)((u8 *)this + 0x18))[1] += 150.0f;
            activePlayer_pushOutOfBoxAroundPoint((f32 *)((u8 *)this + 0x18), 150.0f, 300.0f, 50.0f);
            break;
        case 2:
            chcanarymarycage_setState(this, 3);
            break;
        case 4:
            break;
    }
}

void chcanarymarycage_init(s32 arg0) {
    s32 sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0);
    if ((flag_getValue(FLAG_066_PROGRESS_GGM_CANARY_MARY_FREED_1) != 0) || (_glcutDll_isSpecialCutsceneActive() != 0)) {
        chcanarymarycage_setState(arg0, 4);
    }
    _subaddielink_init(sp1C);
}

void chcanarymarycage_free(s32 arg0) {
    if ((func_800DB9B0() == 0) && (flag_getValue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN) != 0) && (flag_getValue(FLAG_507_PROGRESS_GGM_CANARY_MARY_FREED_READY_TO_RACE) == 0)) {
        flag_setValueTrue(FLAG_066_PROGRESS_GGM_CANARY_MARY_FREED_1);
        flag_setValueTrue(FLAG_507_PROGRESS_GGM_CANARY_MARY_FREED_READY_TO_RACE);
    }
}

void chcanarymarycage_break(Actor *this, ActorMarker *marker) {
    _subaddieaudioquick_playSound(this, this->position, D_80800668_chcanarymarycage);
    ml_vec3f_getVecFromYaw(&this->actorDataf[0], this->rotation[1] - 100.0f, 300.0f);
    this->actorDataf[1] = 180.0f;
    ml_vec3f_add(&this->actorDataf[0], this->position);
    particleEmitter_spawnFromCommands(&this->actorDataf[0], NULL, 1.0f, 0xA, D_80800628_chcanarymarycage);
    _chexploder_queueAtMarkerPosition(this, &marker->unk0->unk4, 0x44);
    this->unk64_16 = TRUE;
    flag_setValueTrue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
    chcanarymarycage_setState(this, 2);
}

s32 chcanarymarycage_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    void *mem = actor_getAdditionalMem(actor, 0);
    Actor *other;
    Actor *linked;
    void *unused = &arg2;

    switch (arg1) {
        case 0x90:
            other = actorList_getFromMarker(event_getPointerArg());
            _chexploder_setAppendageVisibility(other, 1, 0);
            _chexploder_setAppendageVisibility(other, 2, 1);
            _chexploder_setAppendageVisibility(other, 3, 0);
            _chexploder_setVelocityRange(other, 200.0f, 300.0f);
            _subaddielink_setMarker(mem, other->marker);
            break;
        case 0xAB:
            linked = _subaddielink_getActor(mem);
            actor_drawWithOnscreenEvent(actor, event_getPointerArg());
            if (linked != NULL) {
                event_sendToActorByMarker(linked->marker, 0xAB, 0);
            }
            break;
        case 0x1F:
            actor_preDraw(actor);
            if (actor->unk70_10 == 1) {
                modelRender_setAppendageVisibility(1, 1);
            } else {
                modelRender_setAppendageVisibility(1, 2);
            }
            modelRender_setAppendageVisibility(2, 0);
            modelRender_setAppendageVisibility(3, 1);
            break;
        case 0x32:
            actor->unk79_4--;
            if (actor->unk79_4 == 0) {
                chcanarymarycage_setState(actor, 4);
            }
            break;
        case 0x40:
            if (!func_80090270()) {
                chcanarymarycage_break(actor, arg2);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chcanarymarycage_getActorData()
{
    return &D_80800674_chcanarymarycage;
}
