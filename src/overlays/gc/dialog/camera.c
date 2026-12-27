#include "common.h"

typedef struct {
    u8 pad0[0x168];
    s32 unk168;
} Struct_dialog_camera_arg0;

typedef struct {
    u8 pad0[0x167];
    u8 unk167;
    s32 unk168;
    s32 unk16C;
} Struct_gcdialogcamera_10;

typedef struct {
    u8 pad0[0x68];
    u32 unk68_16 : 16;
    u32 pad68_0 : 16;
} Struct_gcdialogcamera_actor;

void _capod_entrypoint_9(s32, f32 *);
f32 character_getSnowballSize(s32);
Actor *actorList_getFromMarker();
s32 func_800F67EC(s32);
s32 character_isFlying(s32);
s32 character_getShoeType(s32);
s32 character_getMovementMode(s32);
s32 character_getTransformBit(s32);

void gcdialogcamera_splitDialogId(s32 arg0, s32 *arg1, s32 *arg2);
s32 gcdialogcamera_isDialogForActor(u8 *arg0, s32 arg1);
void gcdialogcamera_setActorView(ActorMarker *marker);
void gcdialogcamera_updateActorView(s32 arg0);
void func_808002A4_gcdialogcamera(void);
void gcdialogcamera_setPlayerFocus(void);
void gcdialogcamera_setPlayerView(void);
s32 gcdialogcamera_startUcam(s32 arg0);

f32 D_808007C0_gcdialogcamera[21][4] = {
    { 130.0f, 70.0f, 100.0f, 75.0f },
    { 130.0f, 70.0f, 100.0f, 75.0f },
    { 90.0f, 60.0f, 180.0f, 20.0f },
    { 190.0f, 150.0f, 180.0f, 80.0f },
    { 120.0f, 60.0f, 60.0f, 40.0f },
    { 90.0f, 60.0f, 70.0f, 40.0f },
    { 165.0f, 80.0f, 100.0f, 50.0f },
    { 100.0f, 70.0f, 100.0f, 45.0f },
    { 150.0f, 150.0f, 150.0f, 0.0f },
    { 165.0f, 165.0f, 165.0f, 25.0f },
    { 90.0f, 90.0f, 90.0f, 0.0f },
    { 120.0f, 120.0f, 160.0f, 50.0f },
    { 150.0f, 150.0f, 150.0f, 0.0f },
    { 180.0f, 220.0f, 240.0f, 0.0f },
    { 180.0f, 150.0f, 150.0f, 0.0f },
    { 45.0f, 40.0f, 40.0f, 10.0f },
    { 115.0f, 100.0f, 120.0f, 50.0f },
    { 120.0f, 100.0f, 70.0f, 60.0f },
    { 90.0f, 90.0f, 90.0f, 20.0f },
    { 725.0f, 300.0f, 300.0f, 350.0f },
    { 650.0f, 600.0f, 800.0f, 150.0f },
};

void gcdialogcamera_splitDialogId(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = arg0;
    if (arg0 < 0x32) {
        var_v1 = 0;
    } else {
        var_v0 = arg0 - 0x32;
        if (arg0 >= 0x64) {
            var_v0 = arg0 - 0x64;
            var_v1 = 1;
        } else {
            var_v1 = 0x32;
        }
    }
    *arg2 = var_v1;
    *arg1 = var_v0;
}

s32 gcdialogcamera_isDialogForActor(u8 *arg0, s32 arg1) {
    return (arg1 == -1) ? 0 : (arg1 == ((u32)*(u16 *)(arg0 + 0x12) >> 1));
}

s32 gcdialogcamera_isDialogStateDifferent(s32 arg0, s32 arg1) {
    return 1 - _ncpoddialog_matchesState(arg0, arg1, 0);
}

s32 gcdialogcamera_updateEndEvent(s32 arg0, s32 arg1, s32 arg2)
{
  s32 sp1C;
  s32 sp18;
  gcdialogcamera_splitDialogId(arg1, &sp1C, &sp18);
  arg2 = 0;
  if (arg0 == 0x58)
  {
    if (_ncpoddialog_matchesState(sp1C, sp18, 0) != 0)
    {
      _capod_entrypoint_3(0);
      return 4;
    }
    arg2 = 3;
    return arg2;
  }
  return arg2;
}

void gcdialogcamera_entrypoint_2(Struct_dialog_camera_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = _capod_entrypoint_4();
    if ((temp_v0 != -1) && (temp_v0 != 1)) {
        if (temp_v0 == 6) {
            _capod_entrypoint_7(0, 0x64);
            return;
        }
        _capod_entrypoint_0(0x57, 0x10000, arg0->unk168);
    }
}

void gcdialogcamera_setActorView(ActorMarker *marker) {
    f32 scale;
    Actor *actor = actorList_getFromMarker(marker);
    f32 view[4];

    scale = actor->unk68 * actor->scale;
    view[0] = scale;
    view[1] = scale;
    view[2] = scale;
    view[3] = scale * 0.5f;
    _capod_entrypoint_9(0, view);
}

void gcdialogcamera_setScaledView(f32 *arg0, f32 scale) {
    f32 view[4];

    view[0] = arg0[0] * scale;
    view[1] = arg0[1] * scale;
    view[2] = arg0[2] * scale;
    view[3] = arg0[3] * scale;
    _capod_entrypoint_9(0, view);
}

void gcdialogcamera_setFocusPosition(s32 arg0) {
    _capod_entrypoint_10(0, arg0);
}

void gcdialogcamera_setFocusRotation(s32 arg0) {
    _capod_entrypoint_11(0, arg0);
}

void gcdialogcamera_updateActorView(s32 arg0) {
    if (event_sendToActorByMarker(arg0, 0x52, 0) <= 0) {
        gcdialogcamera_setActorView(arg0);
    }
}

void func_808002A4_gcdialogcamera(void) {
    s32 sp1C;
    s32 temp_v0;

    temp_v0 = actorList_getFromMarker();
    sp1C = temp_v0;
    _capod_entrypoint_10(0, temp_v0 + 4);
    _capod_entrypoint_11(0, sp1C + 0x44);
}

void gcdialogcamera_updateActorFocus(s32 arg0)
{
    func_808002A4_gcdialogcamera();
    gcdialogcamera_updateActorView(arg0);
}

void gcdialogcamera_setPlayerFocus(void)
{
  s32 *new_var;
  int new_var2;
  s32 sp2C;
  s32 temp_v0;
  s32 *new_var3;
  s32 sp20;
  s32 sp1C;
  temp_v0 = character_getActiveIndex();
  sp1C = temp_v0;
  new_var = &sp20;
  character_getCoords(temp_v0 ^ 0, &sp2C);
  character_getIdealRotation(sp1C, new_var);
  new_var3 = &sp20;
  new_var2 = 1;
  _capod_entrypoint_10(new_var2, &sp2C);
  _capod_entrypoint_11(new_var2, new_var3);
}

void gcdialogcamera_getPlayerView(s32 player, f32 *view) {
    s32 index;
    s32 i;
    f32 scale = 1.0f;

    switch (character_getTransformBit(player)) {
        case 1:
            if (character_getShoeType(player)) {
                index = 0x10;
                break;
            }
        case 0x200:
            switch (character_getMovementMode(player)) {
                case 0:
                    if (character_isFlying(player)) {
                        index = 0xC;
                    } else {
                        index = 1;
                    }
                    break;
                case 1:
                    index = 7;
                    break;
                case 2:
                    index = 8;
                    break;
            }
            break;
        case 0x80:
            index = 2;
            break;
        case 0x8000:
            index = 3;
            break;
        case 0x4000:
            index = 4;
            break;
        case 0x400:
            if (func_800F67EC(player)) {
                index = 0x11;
            } else {
                index = 5;
            }
            break;
        case 0x1000:
            index = 6;
            break;
        case 0x40:
            index = 9;
            break;
        case 0x20:
            index = 0xA;
            break;
        case 0x100:
            index = 0xB;
            break;
        case 0x20000:
            index = 0xD;
            break;
        case 0x800:
            index = 0xE;
            break;
        case 0x10000:
            index = 0xF;
            break;
        case 2:
            index = 0x12;
            scale = character_getSnowballSize(player);
            break;
        case 0x2000:
            index = 0x13;
            break;
        case 0x40000:
            index = 0x14;
            break;
        default:
            index = 0;
            break;
    }
    for (i = 0; i < 4; i++) {
        view[i] = D_808007C0_gcdialogcamera[index][i] * scale;
    }
}

void gcdialogcamera_setPlayerView(void) {
    f32 sp20[4];

    gcdialogcamera_getPlayerView(character_getActiveIndex(), sp20);
    _capod_entrypoint_9(1, sp20);
}

void gcdialogcamera_updatePlayerCamera()
{
    gcdialogcamera_setPlayerFocus();
    gcdialogcamera_setPlayerView();
}

s32 gcdialogcamera_startUcam(s32 arg0) {
    if (_capod_entrypoint_2(0, 6, arg0) != 0) {
        _capod_entrypoint_8(1);
        return 1;
    }
    return 0;
}

void gcdialogcamera_startDialogCamera(s32 arg0, s32 arg1, s32 arg2) {
    gcdialogcamera_updateActorFocus(arg0);
    gcdialogcamera_updatePlayerCamera();
    if (arg1 == 7) {
        _capod_entrypoint_5(0x200);
    }
    _capod_entrypoint_7(arg1, arg2);
}

void gcdialogcamera_updateDialogCamera(Struct_gcdialogcamera_10 *arg0, s32 arg1, s32 arg2) {
    s32 sp24;
    s32 sp20;

    gcdialogcamera_splitDialogId(arg1, &sp24, &sp20);
    if (arg0->unk167) {
        if (gcdialogcamera_isDialogForActor((u8 *)arg0->unk168, arg0->unk16C)) {
            switch (_capod_entrypoint_4()) {
                case -1:
                    gcdialogcamera_startUcam(arg2);
                case 6:
                    gcdialogcamera_startDialogCamera(arg0->unk168, sp24, sp20);
                    break;
                default:
                    switch (_capod_entrypoint_0(0x57, (sp20 << 16) | sp24, (void *)arg0->unk168)) {
                        case 0:
                        case 1:
                            break;
                        case 2:
                            gcdialogcamera_startDialogCamera(arg0->unk168, sp24, sp20);
                            break;
                    }
                    break;
            }
        } else if (_capod_entrypoint_4() == 6) {
            gcdialogcamera_startDialogCamera(arg0->unk168, sp24, sp20);
        }
    }
}
