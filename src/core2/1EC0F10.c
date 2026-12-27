#include <ultra64.h>
#include "core2/1EC0F10.h"

typedef struct {
    /* 0x00 */ u32 prim_color[4];
    /* 0x10 */ u32 texture_lut;
    /* 0x14 */ u32 cycle_type;
    /* 0x18 */ u32 filtering_mode;
    /* 0x1C */ u32 texture_persp;
    /* 0x20 */ u32 combiner;
    /* 0x24 */ u8 needs_pipesync;
    /* 0x25 */ u8 unk25;
} RenderState;

extern RenderState D_8012D580;

// reset_render_state
void gfx_resetState(void) {
    RenderState* state = &D_8012D580;
    
    D_8012D580.prim_color[0] =
    D_8012D580.prim_color[1] =
    D_8012D580.prim_color[2] =
    D_8012D580.prim_color[3] =
    D_8012D580.cycle_type =
    D_8012D580.combiner =
    D_8012D580.filtering_mode = (u32)-1;

    D_8012D580.texture_lut = 0;
    D_8012D580.texture_persp = G_TP_PERSP;
    D_8012D580.needs_pipesync = FALSE;
}

// do_pipesync
void gfx_syncPipes(Gfx** gfx) {
    if (D_8012D580.needs_pipesync) {
        gDPPipeSync((*gfx)++);
        D_8012D580.needs_pipesync = FALSE;
    }
}

// set_needs_pipesync
void gfx_requirePipeSync() {
    D_8012D580.needs_pipesync = TRUE;
}

// set_combiner
void gfx_setCombiner(Gfx** gfx, s32 arg1) {
    if (D_8012D580.combiner != arg1) {
        D_8012D580.combiner = arg1;
        gfx_syncPipes(gfx);
        switch (arg1) {
            case 0:
                gDPSetCombineLERP((*gfx)++,
                    TEXEL0, 0, PRIMITIVE, 0,
                    TEXEL0, 0, PRIMITIVE, 0, 
                    TEXEL0, 0, PRIMITIVE, 0,
                    TEXEL0, 0, PRIMITIVE, 0);
                break;
            case 1:
                gDPSetCombineLERP((*gfx)++,
                    0, 0, 0, TEXEL0,
                    TEXEL0, 0, TEXEL1, 0,
                    COMBINED, 0, PRIMITIVE, 0,
                    COMBINED, 0, PRIMITIVE, 0);
                break;
            case 2:
                gDPSetCombineLERP((*gfx)++,
                    0, 0, 0, PRIMITIVE,
                    0, 0, 0, PRIMITIVE,
                    0, 0, 0, PRIMITIVE,
                    0, 0, 0, PRIMITIVE);
                break;
        }
    }
}

// set_cycle_type
void gfx_setCycleType(Gfx** gfx, u32 cycle_type) {
    if (D_8012D580.cycle_type != cycle_type) {
        D_8012D580.cycle_type = cycle_type;
        gfx_syncPipes(gfx);
        gDPSetCycleType((*gfx)++, cycle_type);

        // Pick a render mode suitable for the cycle type.
        if (cycle_type == G_CYC_1CYCLE) {
            gDPSetRenderMode((*gfx)++, G_RM_XLU_SURF | ZMODE_XLU, G_RM_XLU_SURF2 | ZMODE_XLU);
        }
        else {
            gDPSetRenderMode((*gfx)++, G_RM_PASS, G_RM_XLU_SURF2 | ZMODE_XLU);
        }
    }
}

// set_primitive_color
void gfx_setPrimitiveColor(Gfx** gfx, u8 color[4]) {
    u32 color_u32[4];
    ml_vec4u8_toVec4i(color_u32, color);
    if (!ml_vec4i_isEqual(D_8012D580.prim_color, color_u32)) {
        ml_vec4i_copy(D_8012D580.prim_color, color_u32);
        gfx_syncPipes(gfx);

        gDPSetPrimColor((*gfx)++, 0, 0, color_u32[0], color_u32[1], color_u32[2], color_u32[3]);
    }
}

// set_texture_filtering_mode
void gfx_setTextureFilter(Gfx** gfx, u32 mode) {
    if (D_8012D580.filtering_mode != mode) {
        D_8012D580.filtering_mode = mode;
        gfx_syncPipes(gfx);
        gDPSetTextureFilter((*gfx)++, mode);
    }
}

// set_texture_lut
void gfx_setTextureLut(Gfx** gfx, u32 texture_lut) {
    if (D_8012D580.texture_lut != texture_lut) {
        D_8012D580.texture_lut = texture_lut;
        gfx_syncPipes(gfx);
        gDPSetTextureLUT((*gfx)++, texture_lut);
    }
}

// set_texture_persp
void gfx_setTexturePerspective(Gfx** gfx, u32 texture_persp) {
    if (D_8012D580.texture_persp != texture_persp) {
        D_8012D580.texture_persp = texture_persp;
        gfx_syncPipes(gfx);
        gDPSetTexturePersp((*gfx)++, texture_persp);
    }
}

extern Gfx D_80123310[];

void gfx_initState(Gfx** gfx) {
    gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_80123310));
    gfx_resetState();
    D_8012D580.unk25 = 1;
}

void gfx_resetInlineImageState(Gfx** gfx) {
    gfx_resetState();
}

void gfx_setDefaultTextureState(Gfx** gfx) {
    gfx_setTextureLut(gfx, G_TT_NONE);
    gfx_setTexturePerspective(gfx, G_TP_PERSP);
    gfx_setTextureFilter(gfx, G_TF_BILERP);
    D_8012D580.unk25 = 0;
}
