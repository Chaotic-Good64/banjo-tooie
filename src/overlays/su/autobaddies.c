#include "common.h"
#include "gameflags.h"

void suautobaddies_startIntroText(void);
void suautobaddies_setupRevenge(void);
void suautobaddies_spawnQuizActor(void);
void suautobaddies_spawnActor(void);
void suautobaddies_scheduleItemCollection(void);
void suautobaddies_spawnLensFlare(void);
void suautobaddies_spawnJiggyGame(void);
s32 map_getCurrent(void);
s32 game_isBottlesRevenge(void);
s32 _gcsectionDll_getSectionIndex(s32);
s32 _gcsectionDll_hasSectionFlag(s32, s32);
void _chbaddiesetup_addCallbackWithFourArgs(void *, s32, s32, s32, s32);
extern s32 _spawnQueue_actor_s32;
s32 game_getMode(void);
void _chjiggygamenew_spawnBoardActors(void);
void _chbaddiesetup_addCallback(void (*)(void));
void suautobaddies_spawn(void) {
    s32 section;
    suautobaddies_startIntroText(); suautobaddies_setupRevenge();
    suautobaddies_spawnQuizActor(); suautobaddies_spawnActor();
    suautobaddies_scheduleItemCollection(); suautobaddies_spawnLensFlare();
    suautobaddies_spawnJiggyGame(); section = map_getCurrent();
    if (_gcsectionDll_hasSectionFlag(_gcsectionDll_getSectionIndex(section), 0x2000) != 0) {
        _chbaddiesetup_addCallbackWithFourArgs(&_spawnQueue_actor_s32, 0x374, 0, 0, 0);
    }
    if (game_getMode() == 1) _chbaddiesetup_addCallback(_chjiggygamenew_spawnBoardActors);
}

s32 _glcutDll_getCutsceneId();
s32 actorList_getLast(s32 *);
s32 actorList_getNext(s32 *);
s32 event_sendToActor(s32, s32, s32);

void suautobaddies_sendCutsceneEvent(void)
{
  s32 var_a0;
  s32 sp28;
  s32 temp_s0;
  s32 temp_v0_2;
  temp_s0 = _glcutDll_getCutsceneId();
  var_a0 = actorList_getLast(&sp28);
  var_a0 = var_a0;
  if (var_a0 != 0)
  {
    do
    {
      event_sendToActor(var_a0, 0x49, temp_s0);
 do { temp_v0_2 = actorList_getNext(&sp28); } while (0); temp_s0 = temp_s0;
      var_a0 = temp_v0_2;
    }
    while (temp_v0_2);
  }
}


void suautobaddies_startIntroText(void) {
    if ((_glcutDll_isTransitionActive() == 0) && (flag_getValue(FLAG2_647_UNK) == 0) && (game_isDemoActive() == 0) && (_gcintrotext_takePending() == 0) && (_glcutDll_isCutsceneActive(0x6F) == 0) && (_glcutDll_isSpecialCutsceneActive() == 0) && (_gclevel_hasLevelFlag(0x40) == 0)) {
        _chintrotext_showPending(0);
    }
}

void suautobaddies_setupRevenge(void) {
    s32 map;

    map = map_getCurrent();
    if ((func_800DB9B0() == 0) && (_glcutDll_isTransitionActive() == 0) &&
        (flag_getValue(0x647) == 0) && (game_isDemoActive() == 0) &&
        (_gcsectionDll_getMapLevel(map) != 0xD)) {
        if ((game_isBottlesRevenge() != 0) || (map == 0xAF)) {
            flag_setValueTrue(0x6A7);
            _chbaddiesetup_addCallbackWithFourArgs(&_spawnQueue_actor_s32, 0x153, 0, 0, 0);
        } else {
            flag_setValueFalse(0x6A7);
        }
    }
}


void suautobaddies_spawnQuizActor(void) {
    if ((flag_getValue(FLAG2_6B6_UNK) != 0) && (func_800DB9B0() != 0)) {
        _suquiz_spawnActor();
    }
}

Actor* actor_spawnWithYaw_f32(u32, f32*, s32);

void suautobaddies_spawnActor(void) {
    u8 pad_stack[8];
    s32 sp1C;
    s32 temp_v0;

    if (flag_getValue(FLAG2_650_UNK) != 0) {
        temp_v0 = map_getCurrent();
        if ((temp_v0 != 0x19C) && (temp_v0 != 0x19D)) {
            ml_vec3f_clear(&sp1C);
            actor_spawnWithYaw_f32(0x174, &sp1C, 0);
        }
    }
}

void timedFunc_set_0(f32, void *);
extern s32 _suautobaddies_entrypoint_2;

void suautobaddies_entrypoint_2(void) {
    if (inventory_getValue(0x4B) != 0) {
        inventory_setValueById(0x4B, 0, 1);
        if (inventory_getValue(0x4C) != 0) {
            timedFunc_set_0(1.5f, &_suautobaddies_entrypoint_2);
        }
    } else if (inventory_getValue(0x4C) != 0) {
        inventory_setValueById(0x4C, 0, 1);
    }
}

void timedFunc_set_0(f32, void *);
extern s32 _suautobaddies_entrypoint_2;

void suautobaddies_scheduleItemCollection(void) {
    s32 sp1C;

    sp1C = map_getCurrent();
    if ((func_800DB9B0() == 0) && ((sp1C == 0x154) || (sp1C == 0xCA) || (flag_getValue(FLAG2_6E7_UNK) != 0))) {
        flag_setValueFalse(FLAG2_6E7_UNK);
        timedFunc_set_0(1.5f, &_suautobaddies_entrypoint_2);
    }
}

extern s32 _spawnQueue_actor_s32;

void suautobaddies_spawnLensFlare(void) {
    if (_chlensflare_isMapSupported() != 0) {
        _chbaddiesetup_addCallbackWithFourArgs(&_spawnQueue_actor_s32, 0x3FE, 0, 0, 0);
    }
}


void suautobaddies_spawnJiggyGame(void) {
    if ((game_isReplayMinigame() == 0) && (func_800DB9B0() == 0) && (_gcfrontend_isEntryFlagSet(0x85) == 0) && (collectable_getCollected(1) == 0x5A)) {
        _chbaddiesetup_addCallbackWithFourArgs(&_spawnQueue_actor_s32, 0x524, 0, 0, 0);
    }
}
