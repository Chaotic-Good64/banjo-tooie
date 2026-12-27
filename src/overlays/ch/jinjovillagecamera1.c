#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x58];
    f32 unk58;
} Struct_ch_jinjovillagecamera1_arg0;

void _capod_entrypoint_13(ActorMarker *, void *, s32, s32);
void _subaddiedialog_show(ActorMarker *, s32, s32, f32 *, s32);
s32 _chjinjo_getColorTextId(s32);
s32 _chjinjo_findMapByColor(s32);
s32 _glcutDll_getReturnMap(void);
s32 _glcutDll_isCutsceneActive(s32);
s32 flag_getMultipleValue(s32, s32);
s32 flag_getAndSetValue(s32, s32);
void _glcutDll_setCutscene(u32, u32, u32);
void flag_setValueTrue(s32);
s32 _chjinjo_findColorByMap(s32);
s32 collectable_getNumJinjoCollectedColor(s32);
s32 collectable_getNumJinjoOfColor(s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 func_800FDC28(s32);
s32 map_getCurrent();

void chjinjovillagecamera1_handleDialogResult(Struct_ch_jinjovillagecamera1_arg0 *arg0, s32 arg1, s32 arg2);
void chjinjovillagecamera1_highlightJinjo(Actor *this);

void chjinjovillagecamera1_update(u8 *arg0);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chjinjovillagecamera1_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chjinjovillagecamera1_eventHandler(Actor *this, s32 arg1, s32 arg2);

u8 D_80800470_chjinjovillagecamera1[12] = {
    16, 24, 0, 22, 13, 6, 3, 10,
    19, 0, 0, 0,
};

u8 D_8080047C_chjinjovillagecamera1[12] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};

u8 D_80800488_chjinjovillagecamera1[12] = {
    4, 5, 1, 9, 6, 8, 3, 7,
    2, 0, 0, 0,
};

ActorData D_80800494_chjinjovillagecamera1 = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x48E,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chjinjovillagecamera1_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x404,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chjinjovillagecamera1_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ chjinjovillagecamera1_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chjinjovillagecamera1_handleDialogResult(Struct_ch_jinjovillagecamera1_arg0 *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {                                 /* irregular */
    case 0x1522:
        _glcutDll_finishMapTransition();
        return;
    case 0x1523:
    case 0x1524:
    case 0x1565:
        func_80101FDC(arg0, 2);
        arg0->unk58 = 1.5f;
        return;
    }
}

s32 chjinjovillagecamera1_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xB: {
            s32 color = flag_getMultipleValue(FLAG2_6D0_UNK, 4);

            if (map_getCurrent() == 0x142) {
                s32 map = _chjinjo_findMapByColor(color);

                _glcutDll_setCutscene(map, _glcutDll_getReturnMap(), 0x84);
            } else if (arg2 == D_8080047C_chjinjovillagecamera1[color]) {
                flag_setValueTrue(FLAG_39E_FTT_COMPLETE_JINJO_FAMILY_UNK);
            }
            return 3;
        }
        case 0x49: {
            s32 color = flag_getMultipleValue(FLAG2_6D0_UNK, 4);
            s32 unused;
            s32 dialog;
            s32 collected;

            if (!_glcutDll_isCutsceneActive(0x84)) {
                return 0;
            }
            if (map_getCurrent() == 0x142) {
                _capod_entrypoint_13(this->marker, NULL, D_80800470_chjinjovillagecamera1[color], 0x810);
                return 1;
            }
            _capod_entrypoint_13(this->marker, NULL, D_8080047C_chjinjovillagecamera1[color], 0x2830);
            if (!flag_getAndSetValue(FLAG_43C_UNK, 1)) {
                collected = collectable_getNumJinjoCollectedColor(color);
                if (collected == collectable_getNumJinjoOfColor(color)) {
                    flag_setValueTrue(FLAG_43D_FTT_COMPLETE_JINJO_FAMILY);
                    _subaddiedialog_show(this->marker, 0x1524, 4, NULL, _chjinjo_getColorTextId(color));
                    return 1;
                }
                _subaddiedialog_show(this->marker, 0x1522, 4, NULL, _chjinjo_getColorTextId(color));
                return 1;
            }
            if (!flag_getAndSetValue(FLAG_43D_FTT_COMPLETE_JINJO_FAMILY, 1)) {
                dialog = color == 0 ? 0x1565 : 0x1523;
                _subaddiedialog_show(this->marker, dialog, 4, NULL, _chjinjo_getColorTextId(color));
                return 1;
            }
            break;
        }
        case 0x2E:
            chjinjovillagecamera1_handleDialogResult(this, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void chjinjovillagecamera1_highlightJinjo(Actor *this) {
    s32 color;

    color = _chjinjo_findColorByMap(-1);
    if (color != -1) {
        mapModel_setAppendageVisibility(9, 0);
        mapModel_setAppendageVisibility(D_80800488_chjinjovillagecamera1[color], 1);
    }
}

void chjinjovillagecamera1_init(Actor *this)
{
  s32 sp24;
  s32 sp20;
  s32 sp1C;
  s32 sp18;
  s32 temp_v0;
  s32 temp_v0_2;
  chjinjovillagecamera1_highlightJinjo(this);
  if (map_getCurrent() != 0x142)
  {
    temp_v0 = _chjinjo_findColorByMap(-1);
    sp24 = temp_v0;
    sp20 = collectable_getNumJinjoCollectedColor(temp_v0);
    temp_v0_2 = collectable_getNumJinjoOfColor(sp24);
    sp1C = temp_v0_2;
    sp18 = sp20 == temp_v0_2;
    sp18 = sp18;
    if (_glcutDll_isCutsceneActive(0x84) != 0)
    {
      if ((sp18 == 0) || (sp1C == 1))
      {
        event_sendToActorsOfType(0x48F, 0x7E, 0);
      }
    }
    else
      if (sp18 != 0)
    {
      func_800FDC28(0x12);
    }
  }
}

void chjinjovillagecamera1_update(u8 *arg0)
{
  u32 temp_t6;
  temp_t6 = (u16) (*((u16 *) (((s8 *) arg0) + 0x72)));
  temp_t6 = temp_t6 >> 0xA;
  switch (temp_t6)
  {
    case 2:
      if (timer_reachedZero(arg0 + 0x58) != 0)
    {
      _chjinjo_setColorJiggyCollected(_chjinjo_findColorByMap(-1), 0);
      func_80101FDC(arg0, 3);
      *((f32 *) (((s8 *) arg0) + 0x58)) = 2.5f;
      return;
    }
      return;

    case 3:
      if (timer_reachedZero(arg0 + 0x58) != 0)
    {
      _glcutDll_finishMapTransition();
    }
      break;

  }

}

ActorData* chjinjovillagecamera1_getActorData()
{
    return &D_80800494_chjinjovillagecamera1;
}
