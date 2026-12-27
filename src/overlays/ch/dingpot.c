#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chdingpot_Anim;

void chdingpot_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chdingpot_init(u8 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chdingpot_eventHandler(Actor *actor, ActorEventId event, volatile s32 arg2);

s32 D_808004B0_chdingpot[10] = {
    0x00000001, 0x0CE90100, 0x00000601, 0x0CEA0200, 0x00000200, 0x0D080100, 0x00000400, 0x0D090100,
    0xFFFEDFFF, 0x120F0300,
};

Struct_chdingpot_Anim D_808004D8_chdingpot[5] = {
    { 0.0f, 0, 0 },
    { 6.4f, 0x2B0, 1 },
    { 6.4f, 0x2B0, 1 },
    { 3.4f, 0x2B1, 2 },
    { 1.0f, 0x2B2, 2 },
};

ActorData D_80800500_chdingpot = {
    /*0x0*/ 0x32F,
    /*0x2*/ 0x3D1,
    /*0x4*/ 0x7A7,
    /*0x6*/ 1,
    /*0x8*/ D_808004D8_chdingpot,
    /*0xC*/ chdingpot_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 4.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x908,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdingpot_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chdingpot_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800548_chdingpot[8] = { 0x3F122D0E, 0x3F1BA5E3, 0x3F251EB8, 0x3F2F5C29, 0x3F374BC7, 0x3F400000, 0x3F4A7EFA, 0xBF800000 };

s32 D_80800568_chdingpot[15] = {
    0x3E960419, 0x3EC08312, 0x3ED70A3D, 0x3EE7EF9E, 0x3EF9DB23, 0x3F05A1CB, 0x3F0E5604, 0x3F170A3D,
    0x3F204189, 0x3F29374C, 0x3F316873, 0x3F3A9FBE, 0x3F439581, 0x3F5CED91, 0xBF800000,
};

s32 D_808005A4_chdingpot[4] = { 0x43C80000, 0x43C80000, 0x43C80000, 0x43340000 };
s32 D_808005B4_chdingpot[1] = { 0x05550556 };
s32 D_808005B8_chdingpot[4] = { 0x0306000D, 0x01000119, 0x00162AF8, 0x00030000 };
s32 D_808005C8_chdingpot[4] = { 0x01AC0000, 0x015E00A4, 0x0000000C, 0x063C0200 };
s32 D_808005D8_chdingpot[4] = { 0x0013041F, 0x000D00C0, 0x00D90000, 0x00000000 };

ActorData* chdingpot_getActorData()
{
    return &D_80800500_chdingpot;
}
void actor_setScale(u8 *, f32);
void chdingpot_init(u8 *arg0) {
    actor_setScale(arg0, *(f32 *)(arg0 + 0x38) * 0.5f);
}

s32 actor_isAnimAt(Actor *, f32);
void chdingpot_playAnimationSound();
void chdingpot_startInteraction(Actor *);
s32 chdingpot_showDialog(Actor *);
void func_80102424(Actor *, s32);
void _subaddieDll_entrypoint_4(Actor *, u32);
void gcsfx_playPacked(u32);
void character_popControlFlags(s32);
void character_setControlState(s32, s32);
void character_launchToPositionWithParams(s32, f32 *, f32, f32);
void ml_translateAngleDist(f32 *, f32, f32);
void inventory_addValue(s32, s32);

void chdingpot_update(Actor *actor) {
    f32 pos[3];

    switch (actor->unk70_10) {
        case 1:
            chdingpot_playAnimationSound(actor, D_80800548_chdingpot);
            if (chdingpot_showDialog(actor) == 0) {
                chdingpot_startInteraction(actor);
            }
            break;
        case 2:
            chdingpot_playAnimationSound(actor, D_80800548_chdingpot);
            break;
        case 3:
            chdingpot_playAnimationSound(actor, D_80800568_chdingpot);
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 4);
            }
            break;
        case 4:
            if (actor_isAnimAt(actor, 0.596f)) {
                gcsfx_playPacked(0x6CBF441E);
            }
            if (actor_isAnimAt(actor, 0.63f)) {
                ml_vec3f_copy(pos, actor->position);
                ml_translateAngleDist(pos, actor->rotation[1], 400.0f);
                character_popControlFlags(character_getActiveIndex());
                character_setControlState(character_getActiveIndex(), 0);
                character_launchToPositionWithParams(character_getActiveIndex(), pos, 1620.0f, -4100.0f);
                inventory_addValue(0x40, 9999);
                inventory_addValue(0x41, 9999);
                inventory_addValue(0x42, 9999);
                inventory_addValue(0x43, 9999);
                inventory_addValue(0x44, 9999);
                inventory_addValue(0x46, 9999);
                inventory_addValue(0x47, 9999);
            }
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 1);
                _subaddieDll_entrypoint_4(actor, 0);
            }
            break;
    }
}

void character_setControlsLocked(u32, s32);
void func_80102424(Actor *, s32);
void _gcdialogcamera_setScaledView(s32 *, s32);
s32 chdingpot_eventHandler(Actor *actor, ActorEventId event, volatile s32 arg2) {
    switch (event) {
    case 0x2E:
        func_80102424(actor, 1);
        break;
    case 0x52:
        _gcdialogcamera_setScaledView(D_808005A4_chdingpot, *(s32 *)&actor->scale);
        break;
    case 0xB:
        character_setControlsLocked(character_getActiveIndex(), 0);
        return 3;
    default:
        return 0;
    }
    return 1;
}

void chdingpot_playAnimationSound(Actor *actor) {
    s32 soundIds = D_808005B4_chdingpot[0];
    s32 index;

    if (actor_findReachedAnimTime() == 0) {
        return;
    }
    if (actor->unk5F == 0) {
        actor->unk5F = _subaddieaudioquick_newSoundSource(actor, actor->position);
    }
    index = rand_iBounded(0, 2);
    sfxsource_setSfxId(actor->unk5F, ((s16 *)&soundIds)[index]);
    sfxsource_playSoundList(actor->unk5F, actor->position, D_808005B8_chdingpot);
    sfxsource_play(actor->unk5F);
}

s32 chdingpot_showDialog(Actor *arg0) {
    return _subaddiedialog_tryStartDialogSet(arg0, arg0->position, (s32)D_808005C8_chdingpot, (s32)D_808004B0_chdingpot, 5);
}

f32 ml_vec3f_distance_sq(f32 *, f32 *);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void character_pushControlFlags(s32, u32);
void timedFunc_restartMusicTrack(f32, u32, u32);
void character_setControlsLocked(u32, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);

void chdingpot_startInteraction(Actor *actor)
{
  s32 character;
  f32 pos[3];
  f32 *position;
  if (&actor)
  {
    if (!actor)
    {
    }
  }
  if (flag_getValue(FLAG_1AC_UNK))
  {
    character = _marker_getCharacterOnTop(actor->marker);
    if (((character_getActiveIndex() == character) && (character != (-1))) && character_includedInTransformMask(character, 0xB))
    {
      character_getCoords(character, pos);
      position = actor->position;
      if (actor)
      {
      }
      if (((!character) && (!character)) && (!character))
      {
      }
      if (ml_vec3f_distance_sq(position, pos) < 10000.0f)
      {
        _subaddieaudioquick_playSound(actor, position, D_808005D8_chdingpot);
        do
        {
          _subaddieDll_entrypoint_4(actor, 1);
        }
        while (0);
        func_80102424(actor, 3);
        character_setControlState(character, 2);
        character_setControlsLocked(character, 1);
        _capod_entrypoint_13(actor->marker, 0, 2, 0x10);
        character_pushControlFlags(character, 0x60);
        timedFunc_restartMusicTrack(0.5f, 0x15, 0x55F0);
      }
    }
  }
}
