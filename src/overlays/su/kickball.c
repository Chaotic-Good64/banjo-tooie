#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EABAC0.h"
#include "core2/1EB57A0.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDCA30.h"
#include "core2/1EDD9C0.h"
#include "core2/anctrl.h"

typedef struct {
    f32 v[3];
} Struct_sukickball_Vec;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8[3];
    f32 unk14;
} Struct_sukickball_Ball;

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[2];
    u8 unkA[4];
    u8 padE[2];
    s32 unk10[4];
    s32 score[4];
    u8 unk30[4];
    u8 unk34[4];
    u8 unk38;
    u8 unk39;
} Struct_sukickball_Game;

s32 mapModel_moveToCollision(f32 *, f32 *, f32 *, s32, f32);
s32 hud_triggerItemAnimation(s32);
s32 modelRender_wasLastDrawVisible(void);
void sukickball_drawShadow(ActorMarker *arg0, GraphicsBuffers *arg1, f32 *arg2, f32 arg3);
void sukickball_drawBall(Actor *arg0, GraphicsBuffers *arg1);
void sukickball_drawController(Actor *arg0, GraphicsBuffers *arg1);
void sukickball_updateKickAnimation(Actor *actor, f32 arg1, f32 arg2);
s32 sukickball_getArenaIndex(void);
void sukickball_setArenaEdgePosition(s32 arg0, f32 *arg1);
s32 sukickball_updateBallPosition(Actor *arg0, f32 *arg1);
s32 sukickball_isPlayerBallOwner(Actor *arg0, s32 arg1);
s32 sukickball_isPlayerBallTarget(Actor *arg0, s32 arg1);
s32 sukickball_getPlayerMarker(Actor *arg0, s32 arg1);
void sukickball_updatePlayerScore(Actor *arg0, s32 arg1, s32 arg2);
void sukickball_setPlayerReady(Actor *arg0, s32 arg1, s32 arg2);
void sukickball_clearPlayerReady(Actor *arg0, s32 arg1);
u8 sukickball_isPlayerReady(Actor *arg0, s32 arg1);
s32 sukickball_separatePlayers(f32 *arg0, f32 *arg1, f32 arg2);
void sukickball_updatePlayerYaw(Actor *arg0);
f32 sukickball_getPlayerYaw(s32 i);
void sukickball_setPlayerStartPosition(s32 arg0, f32 *arg1);
void sukickball_warpPlayersToStart(Actor *arg0);
void sukickball_setHudItems(Actor *arg0);
void sukickball_updateScoreHud(Actor *arg0, s32 arg1, s32 arg2);

Struct_sukickball_Vec D_80801200_sukickball = { { 0.0f, 0.0f, 0.0f } };
Struct_sukickball_Vec D_8080120C_sukickball = { { 0.0f, 0.0f, 0.0f } };
s32 D_80801218_sukickball[4] = { 4, 2, 1, 3 };
Struct_sukickball_Vec D_80801228_sukickball = { { 0.0f, 0.0f, 0.0f } };
f32 D_80801234_sukickball[4] = { 270.0f, 90.0f, 180.0f, 0.0f };

void sukickball_drawShadow(ActorMarker *arg0, GraphicsBuffers *arg1, f32 *arg2, f32 arg3) {
    Struct_sukickball_Vec rotation = D_80801200_sukickball;

    func_800DF830(3);
    modelRender_drawModel(arg2, rotation.v, arg3, NULL, marker_loadModel(arg0));
}

void sukickball_drawBall(Actor *arg0, GraphicsBuffers *arg1) {
    Struct_sukickball_Ball *mem = actor_getAdditionalMem(arg0, 0);
    Struct_sukickball_Vec rotation = D_8080120C_sukickball;
    s32 alpha;
    f32 position[3];
    f32 scale;

    do {
        rotation.v[0] = arg0->rotation[0];
        rotation.v[1] = 0.0f;
        rotation.v[2] = arg0->rotation[2];
    } while (0);
    modelRender_setPreDrawCallback(actor_preDraw, arg0);
    scale = func_800138D0(mem->unk14);
    alpha = arg0->alpha * scale;
    if (alpha < 0) {
        alpha = -alpha;
    }
    if (alpha > 0x60) {
        modelRender_setAppendageVisibility(3, 1);
        modelRender_setEnvAlpha(alpha);
        modelRender_drawModel(arg0->position, rotation.v, arg0->scale, NULL, actor_setSecondaryModel(arg0->marker));
        if (modelRender_wasLastDrawVisible()) {
            refPoints_getPosition(refPoints_getBuffer(), 4, mem->unk8);
        }
    }
    if (alpha < 0xA0) {
        modelRender_setAppendageVisibility(3, 2);
        modelRender_setEnvAlpha(arg0->alpha - alpha);
        modelRender_drawModel(arg0->position, rotation.v, arg0->scale, NULL, actor_setSecondaryModel(arg0->marker));
        if (modelRender_wasLastDrawVisible()) {
            refPoints_getPosition(refPoints_getBuffer(), 5, mem->unk8);
        }
    }
    if (modelRender_wasLastDrawVisible()) {
        position[0] = arg0->position[0];
        position[1] = arg0->position[1] - 30.0f;
        position[2] = arg0->position[2];
        sukickball_drawShadow(arg0->unk3C, arg1, position, 0.4f);
    }
}

void sukickball_drawController(Actor *arg0, GraphicsBuffers *arg1) {
    modelRender_setAppendageVisibility(1, D_80801218_sukickball[arg0->unk6C_0]);
    func_80101870(arg0, arg1);
    if (arg0->unk7C_12) {
        sukickball_drawShadow(arg0->unk3C, arg1, arg0->position, 0.5f);
    }
}

void sukickball_updateKickAnimation(Actor *actor, f32 arg1, f32 arg2) {
    Struct_sukickball_Game *mem = actor_getAdditionalMem(actor, 0);

    if (actor->actorDataf[3] > 0.5f) {
        if (actor_getAnimIndex(actor) == 0x63) {
            anctrl_setIndex(actor_getAnimCtrl(actor), 0x1D7);
            anctrl_start(actor_getAnimCtrl(actor));
        }
        actor_setAnimDuration(actor, ml_map_f(actor->actorDataf[3], arg1, arg2, 1.0f, 0.5f));
    } else if (actor_getAnimIndex(actor) != 0x63) {
        anctrl_setIndex(actor_getAnimCtrl(actor), 0x63);
        actor_setAnimDuration(actor, 8.0f);
        anctrl_start(actor_getAnimCtrl(actor));
    }
    if (mem->unk4 <= 0.0f && (actor_isAnimAt(actor, 0.5f) || actor_isAnimAt(actor, 0.0f))) {
        sfxsource_playPackedAtPosition(0xE627D4AE, actor->position, 0x3E800640);
        mem->unk4 = 1.0f;
    }
}

s32 sukickball_getArenaIndex(void) {
    switch (map_getCurrent()) {
        case 0xC6:
        case 0x12E:
            return 0;
        case 0xC8:
        case 0x12F:
            return 1;
        case 0xC9:
        case 0x130:
            return 2;
        case 0x17F:
        case 0x180:
            return 4;
        case 0xBB:
            return 3;
    }
    return 0;
}

void sukickball_setArenaEdgePosition(s32 arg0, f32 *arg1) {
    arg1[1] = 0.0f;
    switch (arg0) {
        case 0:
            arg1[0] = 846.0f;
            if (arg1[2] < -108.0f || arg1[2] > 108.0f) {
                arg1[2] = rand_fBounded(-108.0f, 108.0f);
            }
            break;
        case 2:
            if (arg1[0] < -108.0f || arg1[0] > 108.0f) {
                arg1[0] = rand_fBounded(-108.0f, 108.0f);
            }
            arg1[2] = 846.0f;
            break;
        case 1:
            arg1[0] = -846.0f;
            if (arg1[2] < -108.0f || arg1[2] > 108.0f) {
                arg1[2] = rand_fBounded(-108.0f, 108.0f);
            }
            break;
        case 3:
            if (arg1[0] < -108.0f || arg1[0] > 108.0f) {
                arg1[0] = rand_fBounded(-108.0f, 108.0f);
            }
            arg1[2] = -846.0f;
            break;
    }
}

s32 sukickball_updateBallPosition(Actor *arg0, f32 *arg1) {
    f32 normal[3];
    f32 step[3];
    f32 position[3];
    s32 moved = FALSE;
    s32 pad;
    f32 slide[3];

    ml_getdiff_vec3f(step, arg0->position, arg1);
    ml_vec3f_copy(position, arg0->position);
    if (mapModel_moveToCollision(arg1, position, normal, 0x20020, 30.0f)) {
        ml_vec3f_reflect(slide, step, normal);
        slide[1] = 0.0f;
        ml_vec3f_getVectorOfMagnitude(slide, slide, 5.0f);
        ml_vec3f_sum(arg0->position, position, slide);
        ml_vec3f_copy(arg1, arg0->position);
        return TRUE;
    }
    if (arg0->position[2] > 690.0f) {
        if (arg0->position[0] > -159.0f && arg0->position[0] < 159.0f) {
            if (arg0->position[2] > 822.0f) {
                arg0->position[2] = 816.0f;
                moved = TRUE;
            }
        } else {
            arg0->position[2] = 690.0f;
            moved = TRUE;
        }
    }
    if (arg0->position[2] < -696.0f) {
        if (arg0->position[0] > -159.0f && arg0->position[0] < 159.0f) {
            if (arg0->position[2] < -822.0f) {
                arg0->position[2] = -816.0f;
                moved = TRUE;
            }
        } else {
            arg0->position[2] = -690.0f;
            moved = TRUE;
        }
    }
    if (arg0->position[0] < -696.0f) {
        if (arg0->position[2] < 159.0f && arg0->position[2] > -159.0f) {
            if (arg0->position[0] < -822.0f) {
                arg0->position[0] = -816.0f;
                moved = TRUE;
            }
        } else {
            arg0->position[0] = -690.0f;
            moved = TRUE;
        }
    }
    if (arg0->position[0] > 696.0f) {
        if (arg0->position[2] > -159.0f && arg0->position[2] < 159.0f) {
            if (arg0->position[0] > 822.0f) {
                arg0->position[0] = 816.0f;
                moved = TRUE;
            }
        } else {
            arg0->position[0] = 690.0f;
            moved = TRUE;
        }
    }
    if (moved) {
        ml_vec3f_copy(arg0->position, arg1);
    }
    return moved;
}

s32 sukickball_isPlayerBallOwner(Actor *arg0, s32 arg1) {
    Struct_sukickball_Game *mem = actor_getAdditionalMem(arg0, 0);

    return mem->unkA[arg1] == 2;
}

s32 sukickball_isPlayerBallTarget(Actor *arg0, s32 arg1) {
    Struct_sukickball_Game *mem = actor_getAdditionalMem(arg0, 0);

    return mem->unkA[arg1] == 1;
}

s32 sukickball_getPlayerMarker(Actor *arg0, s32 arg1) {
    Struct_sukickball_Game *mem = actor_getAdditionalMem(arg0, 0);

    return mem->unk10[arg1];
}

void sukickball_updatePlayerScore(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_sukickball_Game *mem = actor_getAdditionalMem(arg0, 0);
    s32 sound = 0;

    if ((s32)arg0->unk70_10 == 4) {
        switch (arg2) {
            case 1:
                mem->score[arg1] += 2;
                if ((arg1 == 0 && mem->unk39 != 4) || (mem->unk39 == 4 && rand_percentChance(0.5f))) {
                    sound = 2;
                } else {
                    sound = 1;
                }
                break;
            case 5:
                mem->score[arg1] += 4;
                if ((arg1 == 0 && mem->unk39 != 4) || (mem->unk39 == 4 && rand_percentChance(0.5f))) {
                    sound = 2;
                } else {
                    sound = 1;
                }
                break;
            case 2:
                mem->score[arg1] -= 1;
                if (mem->score[arg1] < 0) {
                    mem->score[arg1] = 0;
                }
                if ((arg1 == 0 && mem->unk39 != 4) || (mem->unk39 == 4 && rand_percentChance(0.5f))) {
                    sound = 1;
                } else {
                    sound = 2;
                }
                break;
            case 4:
                mem->score[arg1] -= 2;
                if (mem->score[arg1] < 0) {
                    mem->score[arg1] = 0;
                }
                if ((arg1 == 0 && mem->unk39 != 4) || (mem->unk39 == 4 && rand_percentChance(0.5f))) {
                    sound = 1;
                } else {
                    sound = 2;
                }
                break;
        }
        switch (sound) {
            case 1:
                if (mem->unk0 <= 0.0f) {
                    sfxsource_playPackedAtPosition(0x7FFF453A, arg0->position, 0x3E800640);
                    mem->unk0 = 1.0f;
                }
                break;
            case 2:
                if (mem->unk4 <= 0.0f) {
                    sfxsource_playPackedAtPosition(0x7FFF453B, arg0->position, 0x3E800640);
                    mem->unk4 = 1.0f;
                }
                break;
        }
    }
}

void sukickball_setPlayerReady(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_sukickball_Game *mem = actor_getAdditionalMem(arg0, 0);

    mem->unk34[arg1] = arg2;
}

void sukickball_clearPlayerReady(Actor *arg0, s32 arg1) {
    Struct_sukickball_Game *mem = actor_getAdditionalMem(arg0, 0);

    mem->unk34[arg1] = 0;
}

u8 sukickball_isPlayerReady(Actor *arg0, s32 arg1) {
    Struct_sukickball_Game *mem = actor_getAdditionalMem(arg0, 0);

    return mem->unk34[arg1];
}

s32 sukickball_separatePlayers(f32 *arg0, f32 *arg1, f32 arg2) {
    if (ml_vec3f_within_horizontal_distance(arg0, arg2, arg1)) {
        Struct_sukickball_Vec sp4C = D_80801228_sukickball;
        f32 sp40[3];
        f32 sp34[3];
        f32 sp30;
        f32 sp2C;

        sp30 = arg1[1];
        sp2C = arg0[1];
        ml_vec3f_copy(sp40, arg0);
        ml_vec3f_copy(sp34, arg1);
        if (arg1[0] == arg0[0] && arg1[2] == arg0[2]) {
            arg1[0] += rand_fBounded(-5.0f, 5.0f);
            arg1[2] += rand_fBounded(-5.0f, 5.0f);
        }
        sp4C.v[0] = arg0[0] - arg1[0];
        sp4C.v[1] = arg0[1] - arg1[1];
        sp4C.v[2] = arg0[2] - arg1[2];
        ml_vec3f_set_length(sp4C.v, arg2 * 1.1f);
        ml_getdiff_vec3f(arg1, sp40, sp4C.v);
        ml_vec3f_sum(arg0, sp34, sp4C.v);
        arg1[1] = sp30;
        arg0[1] = sp2C;
        return TRUE;
    }
    return FALSE;
}

void sukickball_updatePlayerYaw(Actor *arg0) {
    arg0->unk54 = func_80102D78(arg0, arg0->actorDataf);
    if (arg0->unk70_10 == 3) {
        arg0->unk54 = sukickball_getPlayerYaw(arg0->unk6C_0);
    }
    if (!actor_isNearIdealYaw(arg0, 8.0f)) {
        actor_turnToIdealYaw(arg0, 8.0f);
    }
}

f32 sukickball_getPlayerYaw(s32 i) {
    return D_80801234_sukickball[i];
}

void sukickball_setPlayerStartPosition(s32 arg0, f32 *arg1) {
    switch (arg0) {
        case 0:
            arg1[1] = 0.0f;
            arg1[2] = 0.0f;
            arg1[0] = 720.0f;
            break;
        case 2:
            arg1[0] = 0.0f;
            arg1[1] = 0.0f;
            arg1[2] = 720.0f;
            break;
        case 1:
            arg1[1] = 0.0f;
            arg1[2] = 0.0f;
            arg1[0] = -720.0f;
            break;
        case 3:
            arg1[0] = 0.0f;
            arg1[1] = 0.0f;
            arg1[2] = -720.0f;
            break;
    }
}

void sukickball_warpPlayersToStart(Actor *arg0) {
    Struct_sukickball_Game *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;
    f32 sp2C[3];

    if (mem->unk39 != 3) {
        for (i = 0; i < 4; i++) {
            if (sukickball_isPlayerBallOwner(arg0, i)) {
                sukickball_setPlayerStartPosition(i, sp2C);
                character_warpToPosition(i, sp2C);
            }
        }
    }
}

void sukickball_setHudItems(Actor *arg0) {
    Struct_sukickball_Game *mem = actor_getAdditionalMem(arg0, 0);

    switch (mem->unk39) {
        case 0:
        case 1:
        case 2:
            hud_setItemIcon(0xC3, 0x2D);
            break;
        case 4:
            hud_setItemIcon(0xC3, 0x1F);
            break;
    }
    hud_setItemIcon(0xC4, 0x20);
    hud_setItemIcon(0xC5, 0x21);
    hud_setItemIcon(0xC6, 0x22);
}

void sukickball_updateScoreHud(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_sukickball_Game *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < arg2; i++) {
        if (!mem->unk38) {
            func_800D2770(i + 0xC3, 0);
        } else {
            func_800D24E8(i + 0xC3, mem->score[i], 0);
        }
        if (arg1 && mem->unk30[i]) {
            hud_triggerItemAnimation(i + 0xC3);
        }
    }
    mem->unk38 = TRUE;
}
