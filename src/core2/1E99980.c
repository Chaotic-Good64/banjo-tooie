#include <ultra64.h>
#include "gameflags.h"
#include "gfx.h"
#include "core2/1E99980.h"
#include "gc/newpause.h"
void func_800C0FD8(Gfx **arg0);
void func_800C0F8C(Gfx **gfx);
void func_800C1044(s32 arg0);

typedef struct {
    u8 pad0[0x104];
    void *unk104[2];
    u8 pad10C[0x14];
    void *unk120[2]; // zoomboxes
    u8 pad128[4];
    void *unk12C; // zoombox
    u8 pad130[0x2E];
    u16 unk15E_15 : 1;
    u16 unk15E_14 : 1;
    u16 unk15E_13 : 1;
    u16 unk15E_12 : 1;
    u16 unk15E_rest : 12;
    u8 pad160[6];
    s8 unk166;
    u8 pad167;
    void *zoombox;
    s32 zoombox_id;
} DialogState;
extern DialogState D_801288B0;
extern s32 D_801288B8;
extern s32 D_801289DC;
extern s32 D_80128AF4;
extern void* D_80128AF0;
extern s32 D_8011A7D0;
extern s32 D_80128A0C;

typedef struct {
    u8 pad0[0x12];
    u16 unk12_1 : 15;
    u16 unk12_0 : 1;
} Struct_800C0090;
void _gcdialogcamera_updateDialogCamera(s32 *, s32, s32);
void _gcdialogexec_entrypoint_5(s32 *, s32, s32);
void func_800EA34C(s32);
void _gcdialogexec_entrypoint_6(s32 *, s32);
void _gcdialogexec_entrypoint_7(s32 *);
void func_800FECB8(u32);
s32 func_800C0090(Struct_800C0090 *, s32);
void func_800C0BC0(Gfx **gfx, void *destination, void *source);
void *zbuffer_get(void);
s32 func_80014F00();
extern s32 D_80128B00;
#define DIALOG D_801288B0
#define DLG(off, type) (*(type *)((u8 *)&D_801288B0 + (off)))

/* dialog flags word at 0x15C (BK g_Dialog 0x128 union: byte and word views) */
typedef union {
    struct {
        u8 unk15C;
        u8 unk15D;
        u8 active_zoombox : 1;
        u8 unk6 : 1;
        u8 queueZoomboxYPositionModify : 1;
        u8 zoomboxYPositionIndexDecremented : 1;
        u8 unk3_0 : 4;
        u8 unk15F;
    } u8;
    struct {
        u32 unk15C : 16;
        u32 active_zoombox : 1;
        u32 unk6 : 1;
        u32 queueZoomboxYPositionModify : 1;
        u32 zoomboxYPositionIndexDecremented : 1;
        u32 unk3_0 : 12;
    } u32;
} DialogFlags15C;

typedef struct {
    u8 unk4 : 4;
    u8 pad0 : 4;
} DialogFlags161;

extern u8 D_8012762C;
void *func_800C7150(void *);
void _gcdialogexec_startQueued(s32 *);
void _gcdialogexec_update(s32 *);
void _gczoombox_update(s32);

s32 func_800C0090(Struct_800C0090 *arg0, s32 arg1) {
    return (arg1 == -1) ? FALSE : arg1 == arg0->unk12_1;
}

void func_800C00BC()
{
    _gcdialogDll_init(&D_801288B0);
}

void func_800C00E0(void) {
    if (func_800C0638()) {
        func_800FECB8(0);
    }
    func_800C0658();
    _gcdialogexec_entrypoint_7(&D_801288B0);
    DLG(0x15C, u8) = 0;
    DLG(0x180, u8) = 0;
}

void func_800C0130(GraphicsBuffers *arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (((s32 *)&D_801288B0)[i + 0x48] != 0) {
            _gczoombox_draw(((s32 *)&D_801288B0)[i + 0x48], arg0);
        }
    }
    if (D_801289DC != 0) {
        _gczoombox_draw(D_801289DC, arg0);
    }
}

void func_800C01A8(s16 arg0, s32 arg1) {
    _gcdialogcamera_updateDialogCamera(&D_801288B0, arg0, arg1);
}

void func_800C01D8(s32 arg0, s32 arg1) { _gcdialogexec_entrypoint_5(&D_801288B0, arg0, arg1);
}

extern s32 D_80128A18;
s32 func_800C0208(void) {
    if (DIALOG.zoombox == NULL) {
        return 0;
    }
    if (func_800C0090(DIALOG.zoombox, DIALOG.zoombox_id) != 0) {
        return D_80128A18;
    }
    return 0;
}

s16 func_800C0258(void) {
    return ((s16 *)((u8 *)&D_801288B0 + 0x118))[DIALOG.unk15E_15] + 0xC;
}

void func_800C0284(void) {
    s32 i;

    if (*(u8 *)&D_80128A0C != 0) {
        _gcdialogexec_update(&D_801288B0);
    }
    for (i = 0; i < 2; i++) {
        if (((s32 *)&D_801288B0)[i + 0x48] != 0) {
            _gczoombox_update(((s32 *)&D_801288B0)[i + 0x48]);
        }
    }
    if (D_801289DC != 0) {
        _gczoombox_update(D_801289DC);
    }
}

extern s8 D_8011A7C0[]; /* Y_POSITION_MODIFIERS */
void _gczoombox_setPosition(void *zoombox, s32 y);

/* updateDialogYPositions: slide the two dialog boxes in/out */
void func_800C0308(void) {
    s32 y_position_change;

    if (DLG(0x15C, DialogFlags15C).u32.zoomboxYPositionIndexDecremented) {
        DLG(0x166, s8)++;
        y_position_change = D_8011A7C0[DLG(0x166, s8)];
        if (DLG(0x120, void *) != NULL) {
            DLG(0x128, s16) -= y_position_change;
            _gczoombox_setPosition(DLG(0x120, void *), DLG(0x128, s16));
        }
        if (DLG(0x124, void *) != NULL) {
            DLG(0x12A, s16) += y_position_change;
            _gczoombox_setPosition(DLG(0x124, void *), DLG(0x12A, s16));
        }
        if (DLG(0x166, s8) == 12) {
            DLG(0x15C, DialogFlags15C).u8.queueZoomboxYPositionModify = FALSE;
        }
    } else {
        DLG(0x166, s8)--;
        y_position_change = D_8011A7C0[DLG(0x166, s8)];
        if (DLG(0x120, void *) != NULL) {
            DLG(0x128, s16) += y_position_change;
            _gczoombox_setPosition(DLG(0x120, void *), DLG(0x128, s16));
        }
        if (DLG(0x124, void *) != NULL) {
            DLG(0x12A, s16) -= y_position_change;
            _gczoombox_setPosition(DLG(0x124, void *), DLG(0x12A, s16));
        }
        if (DLG(0x166, s8) == 0) {
            DLG(0x15C, DialogFlags15C).u8.queueZoomboxYPositionModify = FALSE;
        }
    }
}

void func_800C0438(void) {
    if (DLG(0x15C, DialogFlags15C).u32.queueZoomboxYPositionModify) {
        func_800C0308();
    }
    if (func_800A819C() && !DLG(0x15C, DialogFlags15C).u32.queueZoomboxYPositionModify) {
        if (!func_800C0638() && DLG(0x161, DialogFlags161).unk4 > 0) {
            _gcdialogexec_startQueued(&D_801288B0);
        } else {
            func_800C0284();
        }
    }
}

extern u8 D_80128A30;

s32 func_800C04C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 var_v1;

    if (D_80128A30 != 0) {
        var_v1 = _gcdialogexec_startItemDialog(&D_801288B0, arg0, arg1, arg2, arg3, arg4);
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

u32 func_800C0534(u32 arg0, u32 arg1, f32 *arg2, ActorMarker *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    u32 var_v1;

    if (D_80128A30 != 0) {
        var_v1 = _gcdialogexec_startOrQueue(&D_801288B0, arg0, arg1, arg2, arg3, arg4, arg5, arg6, (s32) (s16) arg7);
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

s32 func_800C05B8(s32 arg0, s32 arg1, f32 *arg2, ActorMarker *arg3, s32 arg4, s32 arg5, s32 arg6) {
    u32 var_v1;

    if (D_80128A30 != 0) {
        var_v1 = _gcdialogexec_startOrQueue(&D_801288B0, (u32) arg0, (u32) arg1, arg2, arg3, arg4, arg5, 0, (s32) (s16) arg6);
    } else {
        var_v1 = 0;
    }
    return (s32) var_v1;
}

extern s16 D_80128A12;

s32 func_800C0638(void) {
    return (D_80128A12 + 1) != 0;
}

s32 func_800C064C(void) {
    return (s32) D_80128A12;
}

void func_800C0658()
{
    _gcdialogexec_updateQueued(&D_801288B0);
}

s32 func_800C067C(s32 arg0) {
    if (func_800C064C() != arg0) {
        return FALSE;
    }
    _gcdialogexec_entrypoint_6(&D_801288B0, 6);
    return TRUE;
}

void gcdialog_incrementYPositionModifier(void) {
    if (func_800C0638()) {
        DIALOG.unk15E_13 = TRUE;
        DIALOG.unk15E_12 = FALSE;
        DIALOG.unk166++;
    }
}

void gcdialog_decrementYPositionModifier(void) {
    if (func_800C0638()) {
        DIALOG.unk15E_13 = TRUE;
        DIALOG.unk15E_12 = TRUE;
        DIALOG.unk166--;
    }
}

void func_800C075C(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_801288B0.unk120[i] != NULL) {
            D_801288B0.unk120[i] = func_800C7150(D_801288B0.unk120[i]);
        }
        if (D_801288B0.unk12C != NULL) {
            D_801288B0.unk12C = func_800C7150(D_801288B0.unk12C);
        }
        if (D_801288B0.unk104[i] != NULL) {
            D_801288B0.unk104[i] = defrag(D_801288B0.unk104[i]);
        }
    }
}

u32 func_800C07F4(void) {
    return (u32) (D_80128A0C << 0x15) >> 0x1F;
}

void func_800C0808()
{
    _gcdialogexec_showText(&D_801288B0);
}

typedef struct {
    u8 unk7_4 : 4;
    u8 unk3 : 1;
    u8 unk2_0 : 3;
} DialogFlags15E;

void func_800C082C(s32 arg0) {
    DLG(0x15E, DialogFlags15E).unk3 = arg0;
}

void func_800C0850(void) {
    DLG(0x11C, u8) &= ~0xC0;
    DLG(0x11D, u8) &= ~0xC0;
    _gcdialogexec_entrypoint_6(&D_801288B0, 6);
}

s32 _gcdialogexec_entrypoint_9(s32 *, s32, s32);        /* extern */

void func_800C0890(s32 arg0, s32 arg1) {
    _gcdialogexec_entrypoint_9(&D_801288B0, arg0, arg1);
}

void func_800C08C0(void) {
    if (D_80128AF0 != 0) {
        D_80128AF0 = defrag(D_80128AF0);
    }
}


void func_800C08F8(void) {
    D_80128AF0 = _gcnewpause_create(D_80128AF4);
}


void func_800C0920(void) {
    _gcnewpause_free(D_80128AF0);
    D_80128AF0 = NULL;
}

s32 func_800C0948(void) {
    s32 ret;

    if (D_80128AF0 != NULL) {
        ret = _gcnewpause_update(D_80128AF0);
    } else {
        ret = 0;
    }
    return ret;
}

void func_800C0984(GraphicsBuffers* arg0)
{
	if (func_800A8184() != 4)
	{
		if (D_8011A7D0 == 0) {
			func_800C1044(arg0);
		}
		D_8011A7D0 = 1;
		return;
	}
	if (func_800A8178() == 0)
	{
		if (D_8011A7D0 != 0)
		{
			func_800D58CC();
			func_800C0F8C(arg0);
			D_8011A7D0 = 0;
		}
		else
		{
			func_800C0FD8(arg0);
		}
		if (D_80128AF0 != NULL)
		{
			_gcnewpause_draw(arg0, D_80128AF0);
		}
	}
	
}

void func_800C0A2C(void) {
}

// Whether a player pressed start and the game can be paused; that player becomes D_80128AF4.
s32 func_800C0A34(void) {
    s32 canPause;
    s32 temp;
    s32 i;
    s32 player;

    temp = D_8012762C != 0 && func_800C95D4() != 0 && !func_800C9510() && !func_800C0638();
    canPause = temp;
    if (!game_isMultiplayer()) {
        player = character_getActiveIndex();
        temp = func_800F6438(player) != 0 && !func_800DB9B0();
        canPause &= temp;
        if (canPause && func_800F6774(player) && controller_getStartFramesIfReady(0) == 1) {
            D_80128AF4 = 0;
            return TRUE;
        }
    } else if (temp) {
        player = _gcstatusDll_getPlayerCount();
        temp = flag_getValue(FLAG2_6B6_UNK) != 0 && !flag_getValue(FLAG2_6E3_UNK);
        for (i = 0; i < player; i++) {
            if (controller_getStartFramesIfReady(i) == 1 && (temp || (func_800F6438(i) && func_800F6774(i)))) {
                D_80128AF4 = i;
                return TRUE;
            }
        }
    }
    return FALSE;
}

s32 func_800C0BB4()
{
    return D_80128AF4;
}

// Probably a file split here based on bk decomp and bss (D_80128AF4)

extern Gfx D_8011A7E0[];
extern Gfx D_8011A840[];

#define ROUND_UP_DIVIDE(x, y) (((x) + (y) - 1) / (y))

// Copy the framebuffer one 32x32 tile at a time.
// IDO uses logical source lines to schedule the stores and the rectangle shift.
// Keep both #line directives and the line continuations.
#define TILE_X (col * 32)
#define TILE_Y (row * 32)
#define TILE_RIGHT ((col + 1) * 32 - 1)
#define TILE_BOTTOM ((row + 1) * 32 - 1)
#line 469
void func_800C0BC0(Gfx **gfx, void *destination, void *source) {
    s32 row;
    s32 col;
    Gfx *cur_gfx = *gfx;

    gSPDisplayList(cur_gfx++, OS_K0_TO_PHYSICAL(D_8011A7E0));
    gDPSetColorImage(cur_gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, OS_K0_TO_PHYSICAL(destination));

    for (row = 0; row < ROUND_UP_DIVIDE(SCREEN_HEIGHT, 32); row++) {
        for (col = 0; col < ROUND_UP_DIVIDE(SCREEN_WIDTH, 32); col++) {
            Gfx *image, *loadTile, *loadSync, *load, *pipeSync;
            Gfx *renderTile, *tileSize, *rect, *origin, *step;

            image = cur_gfx++;
            image->words.w0 = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_SIZ_16b, 19, 2) | (SCREEN_WIDTH - 1);
            image->words.w1 = osVirtualToPhysical(source);

            loadTile = cur_gfx++;
            loadTile->words.w0 = _SHIFTL(G_SETTILE, 24, 8) | _SHIFTL(G_IM_SIZ_16b, 19, 2) |
                                 _SHIFTL(((TILE_RIGHT - TILE_X + 1) * 2 + 7) >> 3, 9, 9);
            loadTile->words.w1 = _SHIFTL(G_TX_LOADTILE, 24, 3) | _SHIFTL(G_TX_CLAMP, 18, 2) | _SHIFTL(G_TX_CLAMP, 8, 2);

            loadSync = cur_gfx++;
            loadSync->words.w0 = _SHIFTL(G_RDPLOADSYNC, 24, 8);
            loadSync->words.w1 = 0;

            load = cur_gfx++;
            load->words.w0 = _SHIFTL(G_LOADTILE, 24, 8) |
                             _SHIFTL(TILE_X << 2, 12, 12) | _SHIFTL(TILE_Y << 2, 0, 12);
            load->words.w1 = _SHIFTL(G_TX_LOADTILE, 24, 3) | \
                             _SHIFTL(TILE_RIGHT << 2, 12, 12) | _SHIFTL(TILE_BOTTOM << 2, 0, 12); \
            pipeSync = cur_gfx++;
            pipeSync->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8);
            pipeSync->words.w1 = 0; \
            renderTile = cur_gfx++;
            renderTile->words.w0 = _SHIFTL(G_SETTILE, 24, 8) | _SHIFTL(G_IM_SIZ_16b, 19, 2) |
                                   _SHIFTL(((TILE_RIGHT - TILE_X + 1) * 2 + 7) >> 3, 9, 9);
            renderTile->words.w1 = _SHIFTL(G_TX_RENDERTILE, 24, 3) | _SHIFTL(G_TX_CLAMP, 18, 2) | _SHIFTL(G_TX_CLAMP, 8, 2);

            tileSize = cur_gfx++;
            tileSize->words.w0 = _SHIFTL(G_SETTILESIZE, 24, 8) |
                                 _SHIFTL(TILE_X << 2, 12, 12) | _SHIFTL(TILE_Y << 2, 0, 12);
            tileSize->words.w1 = _SHIFTL(G_TX_RENDERTILE, 24, 3) |
                                 _SHIFTL(TILE_RIGHT << 2, 12, 12) | _SHIFTL(TILE_BOTTOM << 2, 0, 12);

#line 488
            rect = cur_gfx++;
            rect->words.w0 = _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX((s16)((TILE_RIGHT + 1) * 4), 0), 12, 12) |
                             _SHIFTL(MAX((s16)((TILE_BOTTOM + 1) * 4), 0), 0, 12);
            rect->words.w1 = _SHIFTL(MAX((s16)(TILE_X * 4), 0), 12, 12) | _SHIFTL(MAX((s16)(TILE_Y * 4), 0), 0, 12);

            origin = cur_gfx++;
            origin->words.w0 = _SHIFTL(G_RDPHALF_1, 24, 8);
            origin->words.w1 = _SHIFTL((TILE_X << 5) - ((s16)(TILE_X * 4) < 0 ?
                                           MIN(((s16)(TILE_X * 4) * (1 << 10)) >> 7, 0) : 0), 16, 16) |
                               _SHIFTL((TILE_Y << 5) - (TILE_Y * 4 < 0 ?
                                           MIN(((s16)(TILE_Y * 4) * (1 << 10)) >> 7, 0) : 0), 0, 16);

            step = cur_gfx++;
            step->words.w0 = _SHIFTL(G_RDPHALF_2, 24, 8); \
            step->words.w1 = _SHIFTL(1 << 10, 16, 16) | _SHIFTL(1 << 10, 0, 16);
        }
    }

    gSPDisplayList(cur_gfx++, OS_K0_TO_PHYSICAL(D_8011A840));
    gDPSetColorImage(cur_gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, OS_K0_TO_PHYSICAL(func_80014F00()));

    *gfx = cur_gfx;
}
#undef TILE_X
#undef TILE_Y
#undef TILE_RIGHT
#undef TILE_BOTTOM

void func_800C0F8C(Gfx **gfx) {
    s32 pad;
    void *zbuf;

    func_800EA34C(0);
    D_80128B00 = 2;
    zbuf = zbuffer_get();
    func_800C0BC0(gfx, zbuf, (void *)func_80014F00());
}

s32 func_80014F00();

void func_800C0FD8(Gfx **arg0) {
    s32 pad_top;
    s32 sp18;

    if (D_80128B00 == 0) {
        func_800D6E54(2);
        func_800FFD10(2);
    } else {
        D_80128B00 -= 1;
    }
    sp18 = func_80014F00();
    func_800C0BC0(arg0, (void *) sp18, zbuffer_get());
}

void func_800C1044(s32 arg0) {
    func_800EA34C(1);
}
