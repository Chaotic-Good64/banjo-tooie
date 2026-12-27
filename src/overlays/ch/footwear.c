#include "common.h"
#include "gameflags.h"

typedef struct {
    s16 ability;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 text_id;
} Struct_chfootwear_808006E0;

s32 _subaddieaudioquick_playAtAnimTimes(Actor *, f32 *, u32 *, u32 *);
f32 character_statetimer_get(s32, s32);
void ml_getHorizontalOffsetByYaw(f32[3], f32, f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
f32 time_getDelta(void);
f32 ml_normalizeAngle_f(f32);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
s16 player_hasTarget(void);
void player_getCachedCoords(f32 *);
void camera_getCoords(f32[3]);
void func_8010D600(f32 *);
f32 func_80102D78(Actor *, f32 *);
void func_80102BF8(Actor *, f32, f32, f32);
u32 character_getActiveIndex(void);
s32 _glcutDll_isSpecialCutsceneActive();
s32 timer_reachedZero_dupe(f32 *);
s32 flag_getValue(s32);
s32 ml_vec3f_copy(void *, void *, void *);
void _fxsparkle_spawnAtPosition(f32*, u32);
void _subaddieDll_entrypoint_4(Actor*, u32);
s32 actor_disableCollision(Actor*);
s32 actor_enableCollision(Actor*);
s32 character_isSelected(s32);
s32 character_isUncontrolled(s32);
s32 character_checkInterruptWithFloat(s32, s32, f32);
void _sudialog_showProgressDialog(s32, s32);

s32 chfootwear_setState(Actor *actor, s32 state);
s32 chfootwear_checkAbility(Actor *this, s32 arg1, s32 arg2);
s32 chfootwear_canUseAbility(Actor *arg0, s32 arg1);
s32 chfootwear_canHitActor(Actor *arg0,s32 arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfootwear_Anim;

void chfootwear_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chfootwear_init(u8 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void actor_getShadowDataOrDefault(Actor *);
s32 chfootwear_eventHandler(Actor *actor, s32 event, s32 arg2);

Struct_chfootwear_808006E0 D_808006E0_chfootwear[5] = {
    { 17, 26, 3, 13, 0 },
    { 14, 27, 2, 16, 0 },
    { 38, 43, 3, 14, 78 },
    { 37, 41, 3, 15, 79 },
    { 17, 26, 0, 13, 0 },
};

Struct_chfootwear_Anim D_80800714_chfootwear[2] = {
    { 0.0f, 0, 0 },
    { 1.5f, 0xD6, 0 },
};

Struct_chfootwear_Anim D_80800724_chfootwear[2] = {
    { 0.0f, 0, 0 },
    { 0.7f, 0x67, 0 },
};

Struct_chfootwear_Anim D_80800734_chfootwear[2] = {
    { 0.0f, 0, 0 },
    { 0.8f, 0x214, 0 },
};

Struct_chfootwear_Anim D_80800744_chfootwear[2] = {
    { 0.0f, 0, 0 },
    { 1.8f, 0x299, 0 },
};

u32 D_80800754_chfootwear[5] = { 0x00130404, 0x000A0199, 0x00161B58, 0x00010258, 0x05DC0000 };
u32 D_80800768_chfootwear[3] = { 0x3EC28F5C, 0x3F6147AE, 0xBF800000 };
u32 D_80800774_chfootwear[5] = { 0x001303F0, 0x000A0166, 0x001659D8, 0x00010258, 0x05DC0000 };

ActorData D_80800788_chfootwear = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x21A,
    /*0x4*/ 0x617,
    /*0x6*/ 1,
    /*0x8*/ D_80800714_chfootwear,
    /*0xC*/ chfootwear_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1F4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfootwear_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8010,
    /*0x3E*/ 0x4410,
    /*0x40*/ chfootwear_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808007D0_chfootwear = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x22E,
    /*0x4*/ 0x616,
    /*0x6*/ 1,
    /*0x8*/ D_80800724_chfootwear,
    /*0xC*/ chfootwear_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1F4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfootwear_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8010,
    /*0x3E*/ 0x6410,
    /*0x40*/ chfootwear_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800818_chfootwear = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x3DB,
    /*0x4*/ 0x7AA,
    /*0x6*/ 1,
    /*0x8*/ D_80800734_chfootwear,
    /*0xC*/ chfootwear_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1F4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfootwear_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8010,
    /*0x3E*/ 0x6450,
    /*0x40*/ chfootwear_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800860_chfootwear = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x16A,
    /*0x4*/ 0x832,
    /*0x6*/ 1,
    /*0x8*/ D_80800744_chfootwear,
    /*0xC*/ chfootwear_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1F4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfootwear_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8010,
    /*0x3E*/ 0x6450,
    /*0x40*/ chfootwear_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808008A8_chfootwear = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x471,
    /*0x4*/ 0x617,
    /*0x6*/ 1,
    /*0x8*/ D_80800714_chfootwear,
    /*0xC*/ chfootwear_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1F4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfootwear_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8010,
    /*0x3E*/ 0x4410,
    /*0x40*/ chfootwear_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfootwear_init(u8 *arg0)
{
  u32 temp_t7;
  temp_t7 = ((u32) ((*((s32 *) (((s8 *) arg0) + 0x6C))) << 0xB)) >> 0x14;
  switch (temp_t7)
  {
    case 0x21A:
      *((s32 *) (((s8 *) arg0) + 0x2C)) = 0;
      break;

    case 0x22E:
      *((s32 *) (((s8 *) arg0) + (0x2C ^ 0))) = 1;
      break;

    case 0x3DB:
      *((s32 *) (((s8 *) arg0) + 0x2C)) = 2;
      break;

    case 0x16A:
      *((s32 *) (((s8 *) arg0) + 0x2C)) = 3;
      break;

    case 0x471:
      *((s32 *) (((s8 *) arg0) + 0x2C)) = 4;
      break;

  }

  ml_vec3f_copy(arg0 + 0x18, arg0 + 4, arg0);
  *((f32 *) (((s8 *) arg0) + 0x50)) = (f32) (*((f32 *) (((s8 *) arg0) + 0x48)));
  *((f32 *) (((s8 *) arg0) + 0x34)) = 0.0f;
  chfootwear_setState(arg0, 1);
}

void chfootwear_update(Actor *actor) {
    f32 offset[3];
    f32 target[3];

    switch (actor->actorData[6]) {
        case 1:
            switch (actor->actorData[5]) {
                case 0:
                case 4:
                    _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80800754_chfootwear, D_80800768_chfootwear);
                    ml_getHorizontalOffsetByYaw(offset, actor->actorDataf[7], 40.0f);
                    offset[1] = 0.0f;
                    ml_vec3f_sum(actor->position, actor->actorDataf, offset);
                    actor->actorDataf[7] += 70.0f * time_getDelta();
                    actor->rotation[1] = ml_normalizeAngle_f(actor->actorDataf[7] + 90.0f);
                    break;
                case 1:
                    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800774_chfootwear, 0.25f);
                    break;
                case 2:
                case 3:
                    if (player_hasTarget()) {
                        player_getCachedCoords(target);
                    } else {
                        camera_getCoords(target);
                    }
                    func_8010D600(target);
                    actor->unk54 = func_80102D78(actor, target);
                    func_80102BF8(actor, 0.1f, 3.0f, 120.0f);
                    break;
            }
            if (chfootwear_canUseAbility(actor, character_getActiveIndex()) || _glcutDll_isSpecialCutsceneActive()) {
                actor->actorData[4] = 0xFF;
            } else {
                actor->actorData[4] = 0x78;
            }
            if (actor->alpha < (s32)actor->actorData[4] - 5) {
                actor->alpha += 5;
            } else if (actor->alpha > (s32)actor->actorData[4] + 5) {
                actor->alpha -= 5;
            } else {
                actor->alpha = (s32)actor->actorData[4];
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->actorDataf[3])) {
                chfootwear_setState(actor, D_808006E0_chfootwear[actor->actorData[5]].unk4 != 0 ? 3 : 4);
            }
            break;
        case 3:
            if (character_statetimer_get(actor->unk79_4, D_808006E0_chfootwear[actor->actorData[5]].unk4) == 0.0f) {
                chfootwear_setState(actor, 4);
            }
            break;
        case 4:
            if (timer_reachedZero_dupe(&actor->actorDataf[3])) {
                chfootwear_setState(actor, 1);
            }
            break;
    }
}

s32 chfootwear_eventHandler(Actor *actor, s32 event, s32 arg2) {
    ActorMarker *other;

    if (event == 0x3E) {
        other = *(ActorMarker **)&arg2;
        if (other->unk24_22 == 0 && flag_getValue(FLAG2_64F_UNK) && chfootwear_canHitActor(actor, other->unk18_5)) {
            actor->unk79_4 = other->unk18_5;
            chfootwear_setState(actor, 2);
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 chfootwear_setState(Actor *actor, s32 state) {
    switch (state) {
        case 3:
            break;
        case 1:
            _subaddieDll_entrypoint_4(actor, 0);
            actor->unk64_16 = TRUE;
            actor_enableCollision(actor);
            break;
        case 2:
            actor_disableCollision(actor);
            _fxsparkle_spawnAtPosition(actor->position, D_808006E0_chfootwear[actor->actorData[5]].unk6);
            _subaddieDll_entrypoint_4(actor, 1);
            actor->unk64_16 = FALSE;
            actor->actorDataf[3] = 1.0f;
            break;
        case 4:
            actor->alpha = 0;
            actor->actorDataf[3] = 1.0f;
            break;
    }
    actor->actorData[6] = state;
}

s32 chfootwear_checkAbility(Actor *this, s32 arg1, s32 arg2) {
    s32 text_id;

    if (!this->unk64_16) {
        return 0;
    }
    if (character_isUncontrolled(arg1)) {
        return 0;
    }
    if (!character_isSelected(arg1)) {
        return 0;
    }
    if (!ability_getValue(D_808006E0_chfootwear[this->actorData[5]].ability)) {
        if (arg2) {
            text_id = D_808006E0_chfootwear[this->actorData[5]].text_id;
            if (text_id != 0) {
                _sudialog_showProgressDialog(text_id, 0xE);
            }
        }
        return 0;
    }
    if (!character_includedInTransformMask(arg1, 0x501)) {
        return 0;
    }
    if (arg2 && (character_checkInterruptWithFloat(arg1, D_808006E0_chfootwear[this->actorData[5]].unk2, this->unk50) != 2)) {
        return 0;
    }
    return 1;
}

s32 chfootwear_canUseAbility(Actor *arg0, s32 arg1) {
    return chfootwear_checkAbility(arg0, arg1, FALSE);
}

s32 chfootwear_canHitActor(Actor *arg0,s32 arg1)
{
    return chfootwear_checkAbility(arg0, arg1, TRUE);
}

ActorData* chfootwear_actor21A_getActorData()
{
    return &D_80800788_chfootwear;
}

ActorData* chfootwear_actor22E_getActorData()
{
    return &D_808007D0_chfootwear;
}

ActorData* chfootwear_actor3DB_getActorData()
{
    return &D_80800818_chfootwear;
}

ActorData* chfootwear_actor16A_getActorData()
{
    return &D_80800860_chfootwear;
}

ActorData* chfootwear_actor471_getActorData()
{
    return &D_808008A8_chfootwear;
}
