#include "gc/goto.h"

void activePlayer_getCoords(f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void _plcamera_entrypoint_11(s32, f32 *);
void func_800A1618(s32);
void activePlayer_startTimedDrone(f32 *, f32, s32, s32);

typedef struct
{
    u32 unk0[0x10B];
    u8 unk42C;
} UNKD_80127194;

extern UNKD_80127194 D_80127194;

s32 gcgoto_isSpecialExit(s8 *exits, s16 exit) {
    s32 i = 0;

    while (exits[i] != -1) {
        if (exit == exits[i++]) {
            return TRUE;
        }
    }
    return FALSE;
}

extern s8 D_80800710_gcgoto[];
extern s8 D_80800720_gcgoto[];
extern s8 D_8080072C_gcgoto[];
extern s8 D_8080073C_gcgoto[];

void gcgoto_resolveSpecialMap(s32 *map, s32 *exit) {
    if (*map == 0xFB) {
        if (gcgoto_isSpecialExit(D_80800710_gcgoto, ((s16 *)exit)[1])) {
            *map = MAP_1A7_JRL_JOLLY_ROGERS_LAGOON;
        } else if (gcgoto_isSpecialExit(D_80800720_gcgoto, ((s16 *)exit)[1])) {
            *map = MAP_1A8_JRL_ATLANTIS;
        } else if (gcgoto_isSpecialExit(D_8080072C_gcgoto, ((s16 *)exit)[1])) {
            *map = MAP_1A9_JRL_SEA_BOTTOM;
        } else if (gcgoto_isSpecialExit(D_8080073C_gcgoto, ((s16 *)exit)[1])) {
            *map = MAP_1A6_JRL_SMUGGLERS_CAVERN;
        }
    }
}

void gcgoto_startTransition(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    if (D_80127194.unk42C == 0)
    {
        if ((arg0 == 0xCE) && (arg1 == 4))
        {
            flag_setValueTrue(FLAG_503_UNK);
        }
        gcgoto_resolveSpecialMap(&arg0, &arg1);
        map_startTransitionToMap(arg0, arg1, arg3);
        map_setUpdateEnabled(arg2);
        gcgoto_setTransitionActive(1);
    }
}

void gcgoto_warpToMap(u32 a0, u32 a1)
{
    gcgoto_startTransition(a0, a1, 0, 1);
}

void gcgoto_warpToMapWithStyle(s32 arg0, s32 arg1, s32 arg2) {
    gcgoto_startTransition(arg0, arg1, 0, arg2);
}

extern PropId D_80800740_gcgoto[];
void gcgoto_startTransitionNearPlayer(s32, s32, f32, f32, s32);
void _nodeprop_getPosition(Prop *, f32 *);
void activePlayer_startTimedDrone(f32 *, f32, s32, s32);

void gcgoto_movePlayerToExit(f32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 sp44[3];
    f32 sp38[3];
    Prop *prop;
    f32 range;

    if (D_80127194.unk42C == 0) {
        prop = (arg0 != NULL) ? _gccubesearch_findNearestProp(D_80800740_gcgoto, arg0) : NULL;
        activePlayer_getCoords(sp44);
        if (prop != NULL) {
            _nodeprop_getPosition(prop, sp38);
            if (arg3 != 0) {
                range = 500.0f;
                if (prop->PropID == 0x24F) {
                    range = 1000.0f;
                }
            } else {
                range = 1000.0f;
            }
            if (ml_vec3f_distance(arg0, sp38) < range) {
                if (prop->PropID == 0x24D) {
                    _plcamera_entrypoint_11(character_getActiveIndex(), sp38);
                    gcgoto_startTransition(arg1, arg2, 1, 1);
                    func_800A1618(1);
                    activePlayer_startTimedDrone(sp38, 1.0f, 0, 0);
                } else if (prop->PropID == 0x24E) {
                    gcgoto_startTransitionNearPlayer(arg1, arg2, sp38[1], prop->FlagOrRotation, prop->unkC_0);
                } else {
                    gcgoto_startTransitionNearPlayer(arg1, arg2, sp44[1], prop->FlagOrRotation, prop->unkC_0);
                }
                return;
            }
        }
        gcgoto_startTransition(arg1, arg2, 0, 1);
    }
}

void gcgoto_warpToPackedExit(s32 arg0, s32 arg1)
{
  s32 new_var4;
  f32 *new_var;
  f32 sp24;
  u8 new_var3;
  int new_var2;
  ;
  if (D_80127194.unk42C == 0)
  {
    new_var2 = 0xFF;
    new_var2 = arg1 & new_var2;
    new_var = &sp24;
    new_var4 = arg1;
    if (arg0)
    {
      new_var = new_var;
      ml_vec3s_to_vec3f(new_var, (s16 *) arg0);
      gcgoto_movePlayerToExit(new_var, new_var4 >> 8, new_var2, 0);
      return;
    }
    gcgoto_movePlayerToExit(NULL, arg1 >> 8, new_var2, 1);
  }
}

void gcgoto_warpToExit(s32 arg0, s32 arg1, s32 arg2) {
    gcgoto_warpToPackedExit(arg0, (arg1 << 8) + arg2);
}

void gcgoto_startTransitionNearPlayer(s32 map, s32 exit, f32 height, f32 yaw, s32 distance) {
    f32 player[3];
    f32 position[3];
    f32 offset[3];
    f32 radius;

    activePlayer_getCoords(player);
    radius = ml_map_f((f32)distance, 0.0f, 200.0f, 10.0f, 800.0f);
    ml_vec3f_getVecFromYaw(offset, yaw, radius);
    offset[0] += player[0];
    offset[1] += player[1];
    offset[2] += player[2];
    position[0] = offset[0];
    position[1] = height;
    position[2] = offset[2];
    _plcamera_entrypoint_11(character_getActiveIndex(), position);
    gcgoto_startTransition(map, exit, 1, 1);
    func_800A1618(1);
    activePlayer_startTimedDrone(position, 1.0f, 0, 0);
}

void gcgoto_movePlayerToYaw(s32 arg0, s32 arg1, f32 arg2) {
    f32 vec[3];
    activePlayer_getCoords(vec);
    gcgoto_startTransitionNearPlayer(arg0, arg1, vec[1], arg2, 0x25);
}

void gcgoto_startTransitionWithStyle(s32 arg0, s32 arg1) {
    gcgoto_startTransition(arg0, arg1, 0, 1);
}

void gcgoto_entrypoint_7(s32 arg0, s32 arg1) {
}
void comusic_fadeAllTracks(s32, s32);
void comusic_stopTracksWhenSilent(void);

void gcgoto_entrypoint_8(s32 arg0, s32 arg1) {
    if (controller_getStartFramesIfReady(0) == 1) {
        game_setMapTransitionWithStyle(1, 2);
        comusic_fadeAllTracks(0, 0x320);
        comusic_stopTracksWhenSilent();
        gcgoto_entrypoint_7(arg0, arg1);
    }
}

void gcgoto_warpStonyToExit(s32 arg0, s32 arg1) {
    if (activePlayer_getTransformation() == TRANSFORM_8_STONY) {
        gcgoto_warpToPackedExit(arg0, 0xBC02);
    }
}

void gcgoto_warpStonyToExit2(s32 arg0, s32 arg1) {
    if (activePlayer_getTransformation() == TRANSFORM_8_STONY) {
        gcgoto_warpToPackedExit(arg0, 0xC403);
    }
}

void gcgoto_warpToTempleExit(s32 arg0, u32 arg1)
{
    s32 sp1C;
    s32 sp18;

    _sutempleboss_findExit(arg0, &sp1C, &sp18);
    if (sp1C != 0)
    {
        gcgoto_warpToPackedExit(arg0, (sp1C << 8) + sp18);
    }
}

void gcgoto_entrypoint_12(void) {
}

typedef struct {
    u8 unk0;
    s32 unk4;
} Struct_gcgoto_801275C0;

extern Struct_gcgoto_801275C0 D_801275C0;

void gcgoto_resetTransitionState(void) {
    D_801275C0.unk0 = 0;
    D_801275C0.unk4 = 0;
}

void gcgoto_setTransitionActive(s32 arg0) {
    D_80127194.unk42C = (u8) arg0;
}

u8 gcgoto_isTransitionActive(void) {
    return D_80127194.unk42C;
}
