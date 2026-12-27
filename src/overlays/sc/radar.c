#include "common.h"
#include "ba/playerstate.h"

typedef struct {
    f32 unk0;
    s16 x;
    s16 y;
    u8 color[3];
    u8 alpha;
    u8 unkC;
    u8 unkD;
} Struct_scradar_blip;

typedef struct {
    s32 x;
    s32 y;
    u8 unk8;
    s16 imageId;
    s16 unkC;
    s16 unkE;
    Struct_scradar_blip unk10[6];
    Struct_scradar_blip unk70[8];
} Struct_scradar;

extern Struct_scradar B_80800E50_scradar[4];

s32 _gcstatusDll_getPlayerTeam(s32);
void *asset_load(s32);
void character_getCoords(s32, f32 *);
PlayerState *character_getPlayerState(s32);
s32 character_getTransform(s32);
f32 character_getYaw(u32);
void draw_2D_Image(GraphicsBuffers *, void *, s32, s32 *);
s32 main_getFrameCountBits(s32);
s32 player_getModelAlpha(PlayerState *);
s32 bs_hasCurrentStateFlags(PlayerState *, s32);
void map_getViewportRect(s32, s32 *, s32 *, s32 *, s32 *);
s32 gcbound_getViewport(s32);
s32 gcbound_isCameraSelected(s32);
s32 gcbound_getViewportCount(void);
void func_800B9990(Gfx **);
void draw_setAlphaCompare(s32);
void draw_setScale(f32);
void draw_setAlpha(s32);
s32 func_800F6438(u32);
GraphicsBuffers *graphics_getGraphicsBuffer(void);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
f32 sqrtf(f32);
f32 func_80013B70(f32, f32, f32);
f32 ml_normalizeAngle_f(f32);
f32 ml_sin2f(f32);
f32 ml_cos2f(void);
f32 ml_clamp_abs_f(f32, f32);

void scradar_drawBlip(Gfx **gfx, Struct_scradar *radar, Struct_scradar_blip *blip);
void scradar_setBlipColor(u8 *arg0, u8 arg1, u8 arg2, u8 arg3);
s32 scradar_getPlayerBlipType(s32 arg0);
void scradar_updateBlip(Struct_scradar_blip *arg0, f32 *arg1, f32 arg2);

s16 D_80800E30_scradar[6] = { 0x0B81, 0x0B81, 0x0B81, 0x0B81, 0x0B84, 0x0B83 };

u8 D_80800E3C_scradar[7][2] = {
    { 64, 96 },
    { 64, 96 },
    { 64, 96 },
    { 64, 96 },
    { 96, 128 },
    { 112, 144 },
    { 0, 0 },
};

void scradar_drawBlip(Gfx **gfx, Struct_scradar *radar, Struct_scradar_blip *blip) {
    s32 x;
    s32 y;

    x = (blip->x + radar->x) & ~3;
    y = (blip->y + radar->y) & ~3;
    gDPPipeSync((*gfx)++);
    switch (blip->unkC) {
        case 0:
            gDPSetFogColor((*gfx)++, 0xFF, 0xFF, 0xFF, 0x80);
            gSPTextureRectangle((*gfx)++, x - 4, y, x + 8, y + 4, 0, 0, 0, 0x100, 0x100);
            gSPTextureRectangle((*gfx)++, x, y - 4, x + 4, y + 8, 0, 0, 0, 0x100, 0x100);
            break;
        case 1: {
            s32 alpha = blip->alpha;
            s32 dimAlpha = (alpha >> 1) + (alpha >> 2);

            gDPSetFogColor((*gfx)++, blip->color[0] >> 2, blip->color[1] >> 2, blip->color[2] >> 2, dimAlpha);
            gSPTextureRectangle((*gfx)++, x - 8, y - 8, x + 8, y + 8, 0, 0, 0, 0x100, 0x100);
            gDPPipeSync((*gfx)++);
            gDPSetFogColor((*gfx)++, blip->color[0], blip->color[1], blip->color[2], alpha);
            gSPTextureRectangle((*gfx)++, x - 4, y - 4, x + 4, y + 4, 0, 0, 0, 0x100, 0x100);
            break;
        }
        case 2:
            if (main_getFrameCountBits(4)) {
                gDPSetFogColor((*gfx)++, blip->color[0], blip->color[1], blip->color[2], blip->alpha);
                gSPTextureRectangle((*gfx)++, x - 4, y, x + 8, y + 4, 0, 0, 0, 0x100, 0x100);
                gSPTextureRectangle((*gfx)++, x, y - 4, x + 4, y + 8, 0, 0, 0, 0x100, 0x100);
            }
            break;
        case 4: {
            s32 offset = blip->unk0 * 8.0f;

            gDPSetFogColor((*gfx)++, 0, 0, 0, blip->alpha >> 1);
            gSPTextureRectangle((*gfx)++, x - 6, y - 0xE, x + 6, y + 0xE, 0, 0, 0, 0x100, 0x100);
            gSPTextureRectangle((*gfx)++, x - 0xA, y + offset - 6, x + 0xA, y + offset + 6, 0, 0, 0, 0x100, 0x100);
            gDPPipeSync((*gfx)++);
        }
        case 3: {
            s32 offset = blip->unk0 * 8.0f;

            gDPSetFogColor((*gfx)++, blip->color[0], blip->color[1], blip->color[2], blip->alpha);
            gSPTextureRectangle((*gfx)++, x - 2, y - 0xA, x + 2, y + 0xA, 0, 0, 0, 0x100, 0x100);
            gSPTextureRectangle((*gfx)++, x - 6, y + offset - 2, x + 6, y + offset + 2, 0, 0, 0, 0x100, 0x100);
            break;
        }
    }
}

void scradar_setBlipColor(u8 *arg0, u8 arg1, u8 arg2, u8 arg3) {
    arg0[0] = arg1;
    arg0[1] = arg2;
    arg0[2] = arg3;
}

s32 scradar_getPlayerBlipType(s32 arg0) {
    switch (character_getTransform(arg0)) {
        case 0xC:
            return 3;
        case 6:
            return 4;
        default:
            if (bs_hasCurrentStateFlags(character_getPlayerState(arg0), 0x20)) {
                return 2;
            }
            return 1;
    }
}

void scradar_updateBlip(Struct_scradar_blip *arg0, f32 *arg1, f32 arg2) {
    s32 sp44;
    f32 sp38[3];
    f32 dist;
    f32 angle;

    sp44 = arg0->unkD;
    character_getCoords(sp44, sp38);
    ml_getdiff_vec3f(sp38, arg1, sp38);
    dist = sqrtf(sp38[0] * sp38[0] + sp38[2] * sp38[2]);
    angle = ml_normalizeAngle_f(func_80013B70(sp38[0], sp38[2], dist) - arg2);
    if (dist > 5000.0f) {
        dist = 5000.0f;
    }
    dist *= 0.01f;
    arg0->x = -ml_sin2f(angle) * dist;
    arg0->y = -ml_cos2f() * dist;
    arg0->unkC = scradar_getPlayerBlipType(sp44);
    switch (arg0->unkC) {
    default:
        angle = 0.0f;
        break;
    case 1:
    case 2:
        angle = 0.0f;
        break;
    case 3:
    case 4:
        angle = ml_clamp_abs_f(sp38[1] * 0.001f, 1.0f);
        break;
    }
    arg0->unk0 = angle;
}

void scradar_update(void) {
    s32 count;
    s32 i;
    s32 j;
    s32 player;
    s32 team;
    s32 wide;
    u8 alpha;
    Struct_scradar_blip *blip;
    Struct_scradar *radar;
    f32 yaw;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    f32 sp6C[3];
    s32 k;
    Struct_scradar_blip *ownBlip;
    s32 otherTeam;

    wide = 0;
    count = gcbound_getViewportCount();
    if (scradar_getPlayerBlipType(0) == 4) {
        wide = 1;
    }
    for (player = 0; player < count; player++) {
        team = _gcstatusDll_getPlayerTeam(player);
        radar = B_80800E50_scradar + player;
        radar->unkC = 1;
        radar->unkE = 0;
        radar->imageId = D_80800E30_scradar[team];
        radar->unk8 = D_80800E3C_scradar[team][wide];
    }
    for (i = 0; i < 8; i++) {
        if (func_800F6438(i)) {
            player = gcbound_getViewport(i);
            otherTeam = _gcstatusDll_getPlayerTeam(player);
            alpha = player_getModelAlpha(character_getPlayerState(i));
            for (j = 0; j < count; j++) {
                radar = &B_80800E50_scradar[j];
                if (_gcstatusDll_getPlayerTeam(j) == otherTeam) {
                    if (j == player && gcbound_isCameraSelected(i)) {
                        blip = &radar->unk10[0];
                        blip->alpha = 0xC0;
                    } else {
                        blip = radar->unk10 + radar->unkC++;
                        blip->alpha = 0x60;
                    }
                } else {
                    blip = radar->unk70 + radar->unkE++;
                    blip->alpha = alpha;
                }
                blip->unkD = i;
            }
        }
    }
    for (player = 0; player < count; player++) {
        radar = &B_80800E50_scradar[player];
        map_getViewportRect(player, &sp84, &sp80, &sp7C, &sp78);
        radar->x = (sp7C + sp84 - 0x19) << 2;
        radar->y = (sp78 + sp80 - 0x13) << 2;
        if (radar->unkC) {
            ownBlip = &radar->unk10[0];
            ownBlip->x = 0;
            ownBlip->y = 0;
            ownBlip->unkC = 0;
            character_getCoords(ownBlip->unkD, sp6C);
            yaw = character_getYaw(ownBlip->unkD) + 180.0f;
            for (k = 1; k < radar->unkC; k++) {
                ownBlip = radar->unk10 + k;
                scradar_updateBlip(ownBlip, sp6C, yaw);
                scradar_setBlipColor(&ownBlip->color, 0xFF, 0xFF, 0xFF);
            }
            for (k = 0; k < radar->unkE; k++) {
                ownBlip = radar->unk70 + k;
                scradar_setBlipColor(&ownBlip->color, 0xFF, 0x20, 0x20);
                scradar_updateBlip(ownBlip, sp6C, yaw);
            }
        }
    }
}

void scradar_draw(Gfx **gfx) {
    s32 count;
    s32 i;
    s32 j;
    Struct_scradar *radar;
    GraphicsBuffers *buffers;

    count = gcbound_getViewportCount();
    for (i = 0; i < count; i++) {
        radar = &B_80800E50_scradar[i];
        if (radar->unkC) {
            draw_setScale(1.25f);
            draw_setAlpha(radar->unk8);
            draw_setAlphaCompare(1);
            buffers = graphics_getGraphicsBuffer();
            draw_2D_Image(buffers, asset_load(radar->imageId), 0, &radar->x);
        }
    }
    func_800B9990(gfx);
    for (i = 0; i < count; i++) {
        radar = &B_80800E50_scradar[i];
        if (radar->unkC) {
            for (j = 0; j < radar->unkC; j++) {
                scradar_drawBlip(gfx, radar, radar->unk10 + j);
            }
            for (j = 0; j < radar->unkE; j++) {
                scradar_drawBlip(gfx, radar, radar->unk70 + j);
            }
        }
    }
    gDPPipeSync((*gfx)++);
    gDPSetCycleType((*gfx)++, G_CYC_2CYCLE);
}
