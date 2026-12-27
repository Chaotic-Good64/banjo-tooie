#define MERGE_OWN_func_800A9AA4
#include "core2/1E831D0.h"

void game_queueStartingProgress(void);
extern u8 D_8011A470[];
extern s16 D_8011A478[], D_8011A47C[];

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} D_80127760Struct;
extern D_80127760Struct D_80127760;
#define D_80127760_pm (*(u8 *)&D_80127760)


typedef struct { u8 unk0; u8 pad1; u8 unk2; u8 pad3[7]; s16 unkA; s16 unkC; } Struct_80127760;
#define D_80127760_s (*(Struct_80127760 *)&D_80127760)

extern s8 D_80127763;

s32 map_getReturnMap(void);


void game_requestAttractAdvance(void) {
    if ((D_80127760_pm != 1) && (D_80127760_pm == 2)) {
        _gsattract_advanceDemo();
    }
    D_80127763 = 1;
}

void game_saveProgress(s16 arg0, u8 arg1)
{
  u8 temp_t6;
  temp_t6 = (*((u8 *) (((s8 *) (&D_80127760_pm)) + 0)) = (*((u8 *) (((s8 *) (&D_80127760_pm)) + 1))) ^ 0);
  *((u8 *) (((s8 *) (&D_80127760_pm)) + 1)) = 0U;
  game_beginProgressSave();
  if (((*((u8 *) (((s8 *) (&D_80127760_pm)) + 0))) == 1) || ((*((u8 *) (((s8 *) (&D_80127760_pm)) + 0))) == 2))
  {
    _glrecord_loadSection(*((s16 *) (((s8 *) (&D_80127760_pm)) + 6)), *((s16 *) (((s8 *) (&D_80127760_pm)) + 8)));
  }
  game_queueStartingProgress();
  controller_update();
}

s32 func_800A1618(s32);
void _gsattract_resetTimer(void);
void picturebox_init(void);

void game_initAttractMode(void) {
    switch (D_80127760.unk0) {
        case 1:
            picturebox_init();
            break;
        case 2:
            _gsattract_resetTimer();
            break;
    }
    if (D_80127760.unk4 != 0) {
        D_80127760.unk4 = 0;
    }
    func_800A1618(1);
}


void game_updateAttractMode(void) {
    func_8001211C();
    _gcgoto_setTransitionActive(1);
    if (((*(u8 *)((s8 *)(&D_80127760_pm) + 2)) != 0) && ((*(u8 *)((s8 *)(&D_80127760_pm) + 3)) == 0)) {
        game_requestAttractAdvance();
    }
    switch ((*(u8 *)((s8 *)(&D_80127760_pm) + 0))) {      /* irregular */
    case 1:
        picturebox_capture();
        return;
    case 2:
        _gsattract_update();
        return;
    }
}


void bsDroneGoTo_update(void) {
    switch (D_80127760_pm) {                           /* irregular */
    case 1:
        picturebox_draw();
        return;
    case 2:
        _gsattract_entrypoint_2();
        return;
    }
}

s32 _glrecord_freeSection();
s32 func_800A1618(s32);
s32 game_advanceProgressSave();
s32 picturebox_freeBuffer();

void game_restoreProgress(void)
{
  switch (D_80127760.unk0)
  {
    case 2:
      break;

    case 1:
      picturebox_freeBuffer();
      break;

  }

  if (D_80127760.unk4 == ((0, 0)))
  {
    game_advanceProgressSave();
 do { D_80127760.unk0 = 0; } while (0);
    _glrecord_freeSection();
  }
  D_80127760.unk3 = 0;
  D_80127760.unk2 = 0;
  func_800A1618(0);
}

void func_800A9B84(void) {
}

void demo_setReturnMap(s32 arg0, s32 arg1) {
    D_80127760.unkA = arg0;
    D_80127760.unkC = arg1;
}

void demo_playDemo(DemoState arg0, MapId mapToEnter, s32 entranceToUse) {
    D_80127760.unk1 = arg0;
    if (D_80127760.unk0 != 0) {
        D_80127760.unk4 = 1;
    }
    D_80127760.unk6 = mapToEnter;
    D_80127760.unk8 = entranceToUse;
    map_setTarget(mapToEnter, entranceToUse);
    map_setTransition(1);
    map_activateTransition(3U);
}

void demo_start(s32 arg0, s32 arg1, s32 arg2) {
    s32 pad_top;
    s32 sp18;

    func_800A9B84();
    sp18 = map_getCurrent();
    demo_setReturnMap(sp18, map_getReturnMap());
    demo_playDemo(arg0, arg1, arg2);
}


void game_returnToTargetMap(void) {
    if (map_isInputLocked() == 0) {
        map_setTarget((*(s16 *)((s8 *)(&D_80127760) + 0xA)), (*(s16 *)((s8 *)(&D_80127760) + 0xC)));
        map_setTransition(1);
        map_activateTransition(1);
    }
}


s32 game_isDemoActive(void) {
    return D_80127760_pm != 0;
}

s32 func_800A9CAC(void) {
    s32 ret;

    if (D_80127760_pm != 0) {
        ret = TRUE;
    } else {
        ret = FALSE;
    }
    return ret;
}

u8 game_getMode(void) {
    return D_80127760_pm;
}

void game_requestSave(void) {
    if (D_80127760_s.unk2 == 0) {
        D_80127760_s.unk2 = 1;
    }
}

void func_800A9D00(void) {
}

void game_queueStartingProgress(void) {
    u32 i;
    u8 *button;
    s16 *entry;
    s16 *end;

    game_initStartActions();
    game_queuePlayVariant(0);
    game_queueLearnAllAbilities();
    button = D_8011A470;
    i = 0;
    do {
        game_queueMaxInventory(*button);
        button++;
        i++;
    } while (i <= (6 | (0, 0)));
    entry = D_8011A478; end = D_8011A47C;
    do {
        game_queueSetFlag(*entry);
        entry++;
    } while (entry != end);
}
