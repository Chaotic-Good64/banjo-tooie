#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 unk0; /* current credits page */
    u8 unk1; /* 1: first table, 2: second table */
    s8 unk2;
} Struct_chcredits_80127610;

typedef struct {
    s16 map;
    s16 unk2;
    s8 unk4;
    s8 unk5;
    s8 unk6;
} Struct_chcredits_page;

extern Struct_chcredits_80127610 D_80127610;

void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _capod_entrypoint_14(void);
s32 _capod_entrypoint_21(ActorMarker *, ActorMarker *, s32, s32);
void _gcfrontend_resetCurrentAction(void);
void _gcfrontend_markEntryComplete(s32);
u32 _gcgoto_warpToMap(u32, u32);
void _glcutDll_init(void);
void _glcutDll_startUpdate(void);
void _glcutDll_finishMapTransition(void);
void _glcutDll_setCutsceneId(u32);
void _glcutDll_setCutscene(u32, u32, u32);
void _glcutDll_setTargetMap(MapId);
char *_gldbstring_load(char *, u32);
char *_gldbstring_getLine(char *, s16);
void _gldbstring_free(s32);
s32 _settings_isWideScreenEnabled(void);
void *actor_getAdditionalMem(Actor *, u32);
void *asset_load(s32);
void controller_getFirstFaceButtons(s32, s32 *);
s32 flag_getAndSetValue(GameFlag, s32);
void flag_setValueTrue(GameFlag);
s32 cadbmgr_getNodeType(s32);
void graphics_startTextDraw(Gfx **);
void graphics_setTextPrimColor(Gfx **);
void graphics_stopTextDraw(Gfx **);
void graphics_setProportionalText(s32);
s32 graphics_getStringWidth(char *);
void graphics_drawViewportColorOverlay(Gfx **, s32, s32 *);
s32 gctransitionDll_isMapTransitionActive(void);
void modelRender_drawModelToBuffer(Gfx **, f32 *, f32 *, f32, f32 *, s32);
void func_800DF830(s32);
void coords_setCameraTransform(f32 *, f32 *);
void coords_setClipPlanes(f32, f32);
void coords_update(void);
void coords_startView(void);
void coords_endView(void);
void coords_setProjection(Gfx **);
void gfx_clearDepthBuffer(Gfx **);
void gfx_setColorImage(Gfx **);
void func_80101870(Actor *, Gfx **);
void func_80102424(Actor *, s32);
s32 game_isReplayMinigame(void);
void graphics_drawString(Gfx **, s32, s32, char *);
void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32);
void graphics_setTextColors(s32, s32, s32);
void graphics_setTextScale(f32);
s32 map_getCurrent(void);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void string_copy(char *, char *);
s32 string_length(char *);
f32 time_getDelta(void);

void chcredits_updateActor(Actor *actor);
void chcredits_advance(Actor *actor);
void chcredits_updateMap(void);
void chcredits_startEntryCamera(Actor *actor, s32 arg1);
void chcredits_loadText(Actor *actor);
void chcredits_setState(Actor *actor, s32 arg1);

void chcredits_update(Actor *actor);
void func_80105834(Actor *);
void chcredits_draw(Actor *actor, Gfx **gfx);
void chcredits_free(Actor *actor);
void chcredits_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

Struct_chcredits_page D_80801200_chcredits[23] = {
    { 175, 31, 5, 0, 0 },
    { 322, 85, 0, 0, 0 },
    { 335, 24, 0, 0, 0 },
    { 341, 42, 0, 0, 0 },
    { 346, 18, 0, 0, 0 },
    { 348, 23, 0, 0, 0 },
    { 184, 41, 1, 0, 0 },
    { 199, 12, 1, 0, 0 },
    { 214, 74, 1, 0, 0 },
    { 423, 65, 1, 0, 0 },
    { 274, 90, 1, 0, 0 },
    { 256, 26, 2, 0, 0 },
    { 295, 46, 2, 0, 0 },
    { 310, 99, 2, 0, 0 },
    { 184, 42, 3, 0, 0 },
    { 199, 14, 3, 0, 0 },
    { 230, 16, 3, 0, 0 },
    { 424, 65, 3, 0, 0 },
    { 274, 91, 4, 0, 0 },
    { 256, 27, 4, 0, 0 },
    { 296, 76, 4, 0, 0 },
    { 310, 109, 5, 0, 0 },
    { 349, 83, 6, 0, 0 },
};

Struct_chcredits_page D_808012B8_chcredits[82] = {
    { 184, 40, 0, 0, 1 },
    { 184, 35, -1, 0, 0 },
    { 196, 9, -1, 0, 2 },
    { 184, 48, -1, 0, 3 },
    { 197, 0, -1, 0, 4 },
    { 378, 40, -1, 0, 5 },
    { 216, 6, -1, 1, 0 },
    { 216, 12, -1, 1, 1 },
    { 199, 26, -1, 1, 2 },
    { 209, 37, -1, 1, 3 },
    { 249, 55, -1, 2, 1 },
    { 214, 78, -1, 2, 0 },
    { 214, 79, -1, 2, 2 },
    { 214, 76, -1, 2, 3 },
    { 249, 54, -1, 2, 4 },
    { 237, 14, -1, 3, 0 },
    { 237, 15, -1, 3, 1 },
    { 238, 12, -1, 3, 4 },
    { 423, 43, -1, 3, 7 },
    { 423, 67, -1, 3, 2 },
    { 237, 16, -1, 3, 6 },
    { 423, 68, -1, 3, 3 },
    { 255, 6, -1, 3, 5 },
    { 241, 18, -1, 3, 8 },
    { 241, 19, -1, 3, 9 },
    { 241, 20, -1, 3, 10 },
    { 250, 10, -1, 3, 11 },
    { 252, 55, -1, 3, 12 },
    { 274, 97, -1, 4, 0 },
    { 276, 19, -1, 4, 1 },
    { 274, 98, -1, 4, 2 },
    { 277, 30, -1, 4, 3 },
    { 280, 32, -1, 4, 7 },
    { 280, 33, -1, 4, 8 },
    { 280, 34, -1, 4, 9 },
    { 280, 35, -1, 4, 10 },
    { 282, 20, -1, 4, 4 },
    { 278, 60, -1, 4, 5 },
    { 275, 62, -1, 4, 6 },
    { 259, 9, -1, 5, 0 },
    { 259, 10, -1, 5, 1 },
    { 272, 74, -1, 5, 2 },
    { 305, 4, -1, 6, 1 },
    { 305, 8, -1, 6, 2 },
    { 305, 5, -1, 6, 3 },
    { 305, 7, -1, 6, 4 },
    { 305, 6, -1, 6, 5 },
    { 296, 134, -1, 6, 9 },
    { 296, 124, -1, 6, 6 },
    { 296, 135, -1, 6, 7 },
    { 296, 136, -1, 6, 8 },
    { 297, 28, -1, 6, 0 },
    { 296, 133, -1, 6, 10 },
    { 296, 132, -1, 6, 11 },
    { 299, 49, -1, 6, 12 },
    { 300, 49, -1, 6, 13 },
    { 310, 112, -1, 7, 0 },
    { 314, 9, -1, 7, 1 },
    { 311, 15, -1, 7, 2 },
    { 310, 114, -1, 7, 3 },
    { 319, 25, -1, 7, 4 },
    { 337, 22, -1, 8, 5 },
    { 335, 25, -1, 8, 6 },
    { 336, 9, -1, 8, 7 },
    { 339, 5, -1, 8, 8 },
    { 173, 8, -1, 8, 9 },
    { 352, 6, -1, 8, 20 },
    { 341, 43, -1, 8, 10 },
    { 323, 8, -1, 8, 11 },
    { 323, 9, -1, 8, 12 },
    { 323, 10, -1, 8, 13 },
    { 361, 0, -1, 8, 14 },
    { 350, 28, -1, 8, 4 },
    { 324, 21, -1, 8, 2 },
    { 324, 22, -1, 8, 3 },
    { 182, 16, -1, 8, 1 },
    { 362, 0, -1, 8, 15 },
    { 362, 1, -1, 8, 16 },
    { 362, 2, -1, 8, 17 },
    { 183, 1, -1, 8, 0 },
    { 359, 0, 1, 8, 18 },
    { 360, 0, -1, 8, 19 },
};

f32 D_80801548_chcredits[3] = { 0.0f, 562.5f, -1125.0f };
f32 D_80801554_chcredits[3] = { 0.0f, 0.0f, 0.0f };

f32 D_80801560_chcredits[2][3] = {
    { 357.9f, 0.16f, 0.0f },
    { 0.15f, 0.16f, 0.0f },
};

f32 D_80801578_chcredits[2][3] = {
    { -9.29f, 635.68f, 224.39f },
    { -3.29f, 568.34f, -99.52f },
};

s32 D_80801590_chcredits[3] = { 0, 0, 0 };

ActorData D_8080159C_chcredits = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x174,
    /*0x4*/ 0x9A0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcredits_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chcredits_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40,
    /*0x26*/ 0x404,
    /*0x28*/ chcredits_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x280,
    /*0x32*/ 0,
    /*0x34*/ chcredits_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s16 chcredits_getMapId(s32 arg0) {
    if (D_80127610.unk1 == 2) {
        return D_808012B8_chcredits[arg0 + 1].map;
    }
    return D_80801200_chcredits[arg0 + 1].map;
}

s16 chcredits_getEntryTextId(s32 arg0) {
    if (D_80127610.unk1 == 2) {
        return D_808012B8_chcredits[arg0].unk2;
    }
    return D_80801200_chcredits[arg0].unk2;
}

int chcredits_hasFinished(void) {
    if (D_80127610.unk1 == 2) {
        return D_80127610.unk0 >= 0x51U;
    }
    return D_80127610.unk0 >= 0x16U;
}

void chcredits_setSequence(s32 arg0) {
    D_80127610.unk1 = arg0;
    D_80127610.unk0 = 0;
}

void chcredits_finishMapTransition(void) {
    _glcutDll_finishMapTransition();
}

void chcredits_updateSequence(void) {
    switch ((u8)D_80127610.unk2) {
        case 0:
            switch (D_80127610.unk1) {
                case 0:
                    chcredits_setSequence(1);
                    break;
                case 1:
                    chcredits_finishMapTransition();
                    break;
            }
            break;
        case 1:
            _gcfrontend_markEntryComplete(0x85);
            switch (D_80127610.unk1) {
                case 0:
                    chcredits_setSequence(2);
                    break;
                case 2:
                    chcredits_finishMapTransition();
                    break;
            }
            break;
        case 2:
            switch (D_80127610.unk1) {
                case 0:
                    chcredits_setSequence(1);
                    break;
                case 1:
                    chcredits_setSequence(2);
                    break;
                case 2:
                    chcredits_finishMapTransition();
                    break;
            }
            break;
    }
}

void chcredits_start(s32 arg0) {
    D_80127610.unk1 = 0;
    D_80127610.unk2 = arg0;
    chcredits_updateSequence();
    flag_setValueTrue(FLAG2_650_UNK);
    _glcutDll_init();
    _glcutDll_setTargetMap(chcredits_getMapId(-1));
    _glcutDll_setCutsceneId(0x8C);
    _glcutDll_startUpdate();
}

s16 chcredits_getCurrentTextId(void) {
    if (D_80127610.unk1 == 2) {
        return chcredits_getEntryTextId(D_80127610.unk0);
    }
    return -1;
}

void chcredits_updateActor(Actor *actor) {
    if (D_80127610.unk0 == 0) {
        chcredits_setState(actor, 2);
    } else {
        chcredits_setState(actor, 3);
    }
    chcredits_startEntryCamera(actor, chcredits_getEntryTextId(D_80127610.unk0));
}

void chcredits_advance(Actor *actor) {
    s32 map;

    if (chcredits_hasFinished()) {
        chcredits_updateSequence();
    } else {
        map = chcredits_getMapId(D_80127610.unk0);
        D_80127610.unk0++;
        if (map_getCurrent() != map) {
            _glcutDll_setCutscene(map, -1, -1);
        } else {
            _capod_entrypoint_14();
            chcredits_updateActor(actor);
        }
    }
}

void chcredits_updateMap(void) {
    switch (map_getCurrent()) {
        case 0x19C:
        case 0x19D:
            if (game_isReplayMinigame()) {
                _gcfrontend_resetCurrentAction();
            } else {
                _gcgoto_warpToMap(0x194, 0);
            }
            break;
    }
}

void chcredits_startEntryCamera(Actor *actor, s32 arg1) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getNodeType(arg1);
    if (temp_v0 != 2) {
        if ((temp_v0 == 5) || (temp_v0 == 6) || (temp_v0 == 8)) {
            _capod_entrypoint_13(actor->marker, 0, arg1, 0x834);
        }
    } else {
        _capod_entrypoint_21(actor->marker, 0, arg1, 0x814);
    }
}

void chcredits_loadText(Actor *actor) {
    char *text = actor_getAdditionalMem(actor, 0);
    char *strings;
    s32 id;
    char *line;
    s32 i;

    if (D_80127610.unk1 == 2) {
        if (D_808012B8_chcredits[D_80127610.unk0].unk4 >= 0) {
            id = D_808012B8_chcredits[D_80127610.unk0].unk4 + 0x1B86;
            strings = _gldbstring_load(NULL, id);
            for (i = 0; i != 2; i++) {
                line = _gldbstring_getLine(strings, i);
                if (line != NULL) {
                    string_copy(text + i * 0x80, line);
                } else {
                    string_copy(text + i * 0x80, "");
                }
            }
            _gldbstring_free(id);
        } else {
            for (i = 0; i != 2; i++) {
                string_copy(text + i * 0x80, "");
            }
        }
        id = D_808012B8_chcredits[D_80127610.unk0].unk5 + 0x1B88;
        string_copy(text + 0x100, _gldbstring_getLine(_gldbstring_load(NULL, id), D_808012B8_chcredits[D_80127610.unk0].unk6));
        _gldbstring_free(id);
    } else {
        if (D_80801200_chcredits[D_80127610.unk0].unk4 >= 0) {
            id = D_80801200_chcredits[D_80127610.unk0].unk4 + 0x1B68;
            strings = _gldbstring_load(NULL, id);
            for (i = 0; i != 2; i++) {
                line = _gldbstring_getLine(strings, i);
                if (line != NULL) {
                    string_copy(text + i * 0x80, line);
                } else {
                    string_copy(text + i * 0x80, "");
                }
            }
            _gldbstring_free(id);
        } else {
            for (i = 0; i != 2; i++) {
                string_copy(text + i * 0x80, "");
            }
        }
        id = D_80127610.unk0 + 0x1B6F;
        strings = _gldbstring_load(NULL, id);
        for (i = 0; i != 3; i++) {
            line = _gldbstring_getLine(strings, i);
            if (line != NULL) {
                string_copy(text + 0x100 + i * 0x80, line);
            } else {
                string_copy(text + 0x100 + i * 0x80, "");
            }
        }
        _gldbstring_free(id);
    }
}

void chcredits_setState(Actor *actor, s32 arg1) {
    func_80102424(actor, arg1);
    switch (actor->unk70_10) {
    case 2:
        actor->unk64_19 = 1;
        actor->actorDataf[7] = 1.0f;
        break;
    case 3:
        chcredits_loadText(actor);
        actor->unk58 = 0.75f;
        break;
    case 4:
        actor->unk64_19 = 0;
        if (map_getCurrent() == 0x116) {
            actor->unk58 = 10.0f;
        } else {
            actor->unk58 = 7.0f;
        }
        break;
    case 5:
        actor->unk58 = 0.75f;
        break;
    case 8:
        chcredits_updateMap();
        break;
    case 6:
        actor->actorDataf[7] = 1.0f;
        break;
    }
}

void chcredits_update(Actor *actor) {
    f32 delta = time_getDelta();
    s32 buttons[6];

    if ((s32)actor->unk70_10 >= 3 && (s32)actor->unk70_10 < 6) {
        controller_getFirstFaceButtons(0, buttons);
        if (buttons[1] == 1) {
            chcredits_finishMapTransition();
        }
    }
    switch (actor->unk70_10) {
        case 2:
            if (actor->actorDataf[7] <= 0.0f) {
                chcredits_setState(actor, 3);
            } else {
                actor->actorDataf[7] -= delta;
            }
            break;
        case 3:
            if (actor->unk58 <= 0.0f) {
                chcredits_setState(actor, 4);
                actor->unk6C_0 = 0xFF;
            } else {
                actor->unk58 -= delta;
                actor->unk6C_0 = ml_map_f(actor->unk58, 0.75f, 0, 0, 255.0f);
            }
            break;
        case 4:
            if (actor->unk58 <= 0.0f) {
                chcredits_setState(actor, 5);
            } else {
                actor->unk58 -= delta;
            }
            break;
        case 5:
            if (actor->unk58 <= 0.0f) {
                chcredits_advance(actor);
                actor->unk6C_0 = 0;
            } else {
                actor->unk58 -= delta;
                actor->unk6C_0 = ml_map_f(actor->unk58, 0.75f, 0, 255.0f, 0);
            }
            break;
        case 7:
            if (!gctransitionDll_isMapTransitionActive()) {
                switch (map_getCurrent()) {
                    case 0x19C:
                        if (flag_getAndSetValue(FLAG2_650_UNK, FALSE)) {
                            chcredits_updateMap();
                        } else {
                            chcredits_start(0);
                        }
                        break;
                    case 0x19D:
                        if (flag_getAndSetValue(FLAG2_650_UNK, FALSE)) {
                            chcredits_updateMap();
                        } else {
                            chcredits_start(1);
                        }
                        break;
                }
            }
            break;
        case 6:
            if (actor->actorDataf[7] <= 0.0f) {
                chcredits_setState(actor, 8);
            } else {
                actor->actorDataf[7] -= delta;
            }
            break;
        case 8:
            break;
    }
}

void chcredits_free(Actor *actor) {
}
void chcredits_init(Actor *actor) {
    actor->unk7A_14 = 0;
    ml_vec3f_assign_value(actor->position, 0.0f, 0.0f, 0.0f);
    switch (map_getCurrent()) {
        case 0x19C:
        case 0x19D:
            if (flag_getAndSetValue(FLAG2_650_UNK, FALSE)) {
                chcredits_setState(actor, 6);
            } else {
                chcredits_setState(actor, 7);
            }
            chcredits_startEntryCamera(actor, 0);
            break;
        default:
            chcredits_updateActor(actor);
            break;
    }
}

void chcredits_drawModel(Actor *actor, Gfx **gfx) {
    f32 scale = 0.0f;
    s32 wide = _settings_isWideScreenEnabled();

    coords_startView();
    coords_setClipPlanes(50.0f, 2000.0f);
    coords_setCameraTransform(D_80801578_chcredits[wide], D_80801560_chcredits[wide]);
    coords_update();
    coords_setProjection(gfx);
    gfx_clearDepthBuffer(gfx);
    gfx_setColorImage(gfx);
    switch (actor->unk70_10) {
        case 2:
            scale = ml_map_f(actor->actorDataf[7], 1.0f, 0, 1.0f, 0.0f);
            D_80801554_chcredits[2] = scale * 360.0f;
            break;
        case 6:
            scale = ml_map_f(actor->actorDataf[7], 1.0f, 0.0f, 0.0f, 1.0f);
            D_80801554_chcredits[2] = scale * 360.0f;
            break;
        case 7:
        case 8:
            scale = 1.0f;
            break;
    }
    if (scale > 0.0f) {
        func_800DF830(1);
        modelRender_drawModelToBuffer(gfx, D_80801548_chcredits, D_80801554_chcredits, scale, NULL, asset_load(0x9A1));
    }
    func_80101870(actor, gfx);
    coords_endView();
    coords_setProjection(gfx);
}

void chcredits_drawTextLine(char *str, s32 y, Gfx **gfx, s32 alpha) {
    f32 scale;
    s32 x;
    s32 y2;

    if (_settings_isWideScreenEnabled()) {
        scale = 0.95f;
    } else {
        scale = 1.0f;
    }
    x = (304.0f - graphics_getStringWidth(str) * scale) / 2;
    graphics_setTextAlpha(alpha);
    graphics_setTextColors(0, 0, 0);
    graphics_setTextScale(scale);
    graphics_setTextPrimColor(gfx);
    y2 = y + 1;
    graphics_drawString(gfx, x + 1, y2, str);
    graphics_setTextColors(0xFF, 0xFF, 0xFF);
    graphics_setTextScale(scale);
    graphics_setTextPrimColor(gfx);
    graphics_drawString(gfx, x, y2, str);
}

void chcredits_drawText(Actor *actor, Gfx **gfx) {
    char *text = actor_getAdditionalMem(actor, 0);
    s32 i;
    s32 y;
    s32 y2;

    graphics_resetTextParams();
    graphics_startTextDraw(gfx);
    graphics_setProportionalText(1);
    y = 0x55;
    y2 = 0x78;
    if (D_80127610.unk1 == 2) {
        y = 0xA0;
        y2 = 0xAF;
        if (string_length(text + 0x80)) {
            y = 0x91;
        }
    } else {
        y = 0x55;
        y2 = 0x78;
    }

    if (string_length(text)) {
        if (string_length(text + 0x80)) {

            chcredits_drawTextLine(text, y - 7.5f, gfx, actor->unk6C_0);
            chcredits_drawTextLine(text + 0x80, y + 7.5f, gfx, actor->unk6C_0);
        } else {
            chcredits_drawTextLine(text, y, gfx, actor->unk6C_0);
        }
    }
    for (i = 0; i != 3; i++) {
        if (string_length(text + 0x100 + i * 0x80)) {
            chcredits_drawTextLine(text + 0x100 + i * 0x80, i * 0xF + y2, gfx, actor->unk6C_0);
        }
    }
    graphics_stopTextDraw(gfx);
}

void chcredits_draw(Actor *actor, Gfx **gfx) {
    s32 alpha;

    if (!actor->unk64_19) {
        alpha = 0xFF - actor->unk6C_0;
        if (alpha >= 0xF6) {
            alpha = 0xFF;
        } else if (alpha < 0xA) {
            alpha = 0;
        }
        graphics_drawViewportColorOverlay(gfx, alpha, D_80801590_chcredits);
    }
    chcredits_drawText(actor, gfx);
    chcredits_drawModel(actor, gfx);
}

ActorData *chcredits_getActorData() {
    return &D_8080159C_chcredits;
}
