#include "core2/1E6EC70.h"

typedef struct {
    f32 position[3];
    u8 state;
    u8 padD[3];
    s32 amount;
    s32 result;
} HeightState;

#define OFS(self, off, type) (*(type *)((u8 *)(self) + (off)))

s32 func_80095380(void)
{
	return 0x18;
}

typedef struct {
    s16 height;
    u8 unk2;
    u8 unk3;
} Struct_1E6EC70_entry;

s32 player_getFallResponse(s32 *out, s32 height, s32 *table, s32 offset) {
    s32 base = offset + 1000;
    Struct_1E6EC70_entry *entry = (Struct_1E6EC70_entry *)(table + 3);

    for (; entry->height >= 0; entry++) {
        if (entry->height + base < height) {
            *out = entry->unk2;
            return entry->unk3;
        }
    }
    return 0;
}

#include "bs/state.h"

extern s32 D_80117E60;


s32 player_getFallResponseForHeight(PlayerState *self, s32 *arg1, s32 arg2) {
    *arg1 = 0;
    if (arg2 < 0) {
        return 0;
    }
    switch (player_getTransformation(self)) {
        case TRANSFORM_A_BANJO:
            if (bs_matchesCurrentStateType(self, BS_STATETYPE_13_BANSHACK)) {
                return player_getFallResponse(arg1, arg2, &D_80117E60, 1000);
            }
            break;
        case TRANSFORM_2_SNOWBALL:
        case TRANSFORM_6_BEE:
        case TRANSFORM_7_WASHINGMACHINE:
        case TRANSFORM_8_STONY:
        case TRANSFORM_9_FIRSTPERSON:
        case TRANSFORM_B_KAZOOIE:
        case TRANSFORM_C_SUB:
        case TRANSFORM_D_MUMBO:
        case TRANSFORM_E_GOLDENGOLIATH:
        case TRANSFORM_F_DETONATOR:
        case TRANSFORM_10_VAN:
        case TRANSFORM_11_CLOCKWORK:
        case TRANSFORM_12_TREXSMALL:
        case TRANSFORM_13_TREXLARGE:
            break;
    }
    return player_getFallResponse(arg1, arg2, &D_80117E60, 0);
}

void player_updateFallResponse(PlayerState *self) {
    f32 position[3];

    do { player_getCoords(self, position); } while (0);
    OFS(self, 0x7C, HeightState *)->result = player_getFallResponseForHeight(
        self,
        &OFS(self, 0x7C, HeightState *)->amount,
        (s32)(OFS(self, 0x7C, HeightState *)->position[1] - position[1]));
}


s32 player_getCurrentFallResponse(PlayerState *arg0, s32 *arg1) {
    if (cheat_isActive(3) != 0) {
        *arg1 = 0;
    } else {
        *arg1 = (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x7C))) + 0x10));
    }
    return (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x7C))) + 0x14));
}

f32 player_getFallDistance(PlayerState *self) {
    f32 pos[3];
    s32 height;

    player_getCoords(self, pos);
    height = (s32)(OFS(OFS(self, 0x7C, void *), 4, f32) - pos[1]);
    return height;
}

s32 player_getFallState(PlayerState *self) {
    return OFS(OFS(self, 0x7C, u8 *), 0xC, u8);
}

void player_setFallState(PlayerState *arg0, s32 arg1) {
    u8 temp_v0;

    (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x7C))) + 0xC)) = (u8) arg1;
    temp_v0 = (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x7C))) + 0xC));
    if ((temp_v0 == 2) || (temp_v0 == 3)) {
        player_setFallPosition(arg0);
    }
}




void player_resetFallState(PlayerState *arg0) {
    HeightState *heightState;

    player_getCoords(arg0, (*(void **)((s8 *)(arg0) + 0x7C)));
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x7C))) + 0xC)) = 0;
    player_setFallState(arg0, 1);
    (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x7C))) + 0x10)) = 0;
    heightState = OFS(arg0, 0x7C, HeightState *);
    heightState->result = heightState->amount;
}

void player_updateFallState(PlayerState *arg0)
{
  s32 sp2C;
  s32 sp24;
  s32 temp_v0;
  sp2C = player_getMoveCategory();
  sp24 = player_isStable(arg0);
  temp_v0 = bs_getCurrentState(arg0);
  if (((((sp24 != 0) || ((sp24 = temp_v0, player_getMovementMode(arg0) != 0))) || (sp24 == 0xBE)) || (sp24 == 0x15C)) || (sp2C == 0xA))
  {
    player_setFallPosition(arg0);
    player_setFallState(arg0, 1);
  }
  player_updateFallResponse(arg0);
}

void player_setFallPosition(PlayerState *self) {
    player_getCoords(self, OFS(self, 0x7C, f32 *));
}
