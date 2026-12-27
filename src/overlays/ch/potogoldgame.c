#include "common.h"
#include "gameflags.h"
#include "core1/1E2B200.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1EA78C0.h"
#include "core2/1EA9160.h"
#include "core2/1EAB8B0.h"
#include "core2/1EABAC0.h"
#include "core2/1EAD060.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECBCC0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE5DF0.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gc/frontend.h"
#include "gl/id.h"
#include "gs/propctrl.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddielink.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    s32 unk1C;
} Struct_chpotogoldgame_data;

typedef struct {
    u8 unk0[5][4][5];
    u8 unk64;
    u8 unk65;
    u8 unk66;
} Struct_chpotogoldgame_mem;

typedef struct {
    f32 unk0[3];
    s32 unkC[2];
    u8 unk14;
} Struct_chpotogoldgame_entry;

typedef struct {
    f32 unk0[8];
} Struct_chpotogoldgame_range;

typedef struct {
    s32 rgb[3];
} Struct_chpotogoldgame_color;

typedef struct {
    f32 unk0[3];
} Struct_chpotogoldgame_vec;

extern s32 _chpotogoldgame_startGame;
extern s32 _chpotogoldgame_setVertexColor;
void _chpotogoldgame_updateVertexAlpha();

void light_setAmbientColor(s32 *arg0);
s32 func_800D211C(s32);
void _capod_entrypoint_3(s32, void *);
s32 _subaddiefind_findActorsByPropId(s32, Actor **, s32);
void chpotogoldgame_resetLinks(Actor *arg0);
void chpotogoldgame_updateAction(Actor *arg0, s32 arg1);
s32 chpotogoldgame_updateCompletion(Actor *arg0);
void chpotogoldgame_resetBoard(Actor *arg0, s32 arg1);
void chpotogoldgame_updateColor(Actor *arg0);
void chpotogoldgame_setEntry(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 *arg5);
void chpotogoldgame_updateLinkedActors(Actor *arg0);
s32 chpotogoldgame_countClearedCells(Actor *arg0);
void chpotogoldgame_switchCamera(Actor *arg0, s32 arg1, s32 arg2);
void chpotogoldgame_startDialogCamera(Actor *arg0, s32 arg1, s32 arg2);
void chpotogoldgame_stopCamera(Actor *arg0);
void chpotogoldgame_spawnReward(Actor *arg0);
void chpotogoldgame_spawnRewardCollectable(Actor *arg0);
s32 chpotogoldgame_findGridCell(f32 *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
void chpotogoldgame_updateGridVertices(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 chpotogoldgame_getAngularSector(s16 *arg0);

void chpotogoldgame_update(Actor *arg0);
void chpotogoldgame_init(Actor *arg0);
s32 chpotogoldgame_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2);
void chpotogoldgame_saveScores(Actor *arg0);

Struct_chpotogoldgame_vec D_808024F0_chpotogoldgame = { { 0.0f, 1075.0f, -2700.0f } };

s32 D_808024FC_chpotogoldgame[17] = {
    0x001D09E2, 0x001BFDA8, 0xFCE0002D, 0x00C8012C, 0x000E000A, 0x00280022, 0x0026004C, 0x00190019,
    0x00150019, 0x00E6002B, 0x01000180, 0x002F0066, 0x005C0051, 0x00190014, 0x001E00C0, 0x0031FFCE,
    0xFF9C0000,
};

Struct_chpotogoldgame_color D_80802540_chpotogoldgame = { { 80, 80, 80 } };
Struct_chpotogoldgame_color D_8080254C_chpotogoldgame = { { 220, 220, 220 } };
Struct_chpotogoldgame_range D_80802558_chpotogoldgame = { { 1825.0f, 1570.0f, 1475.0f, 1125.0f, 1025.0f, 650.0f, 575.0f, 250.0f } };

ActorData D_80802578_chpotogoldgame = {
    /*0x0*/ 0x163,
    /*0x2*/ 0x405,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chpotogoldgame_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x67,
    /*0x32*/ 0xF0,
    /*0x34*/ chpotogoldgame_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2400,
    /*0x40*/ chpotogoldgame_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chpotogoldgame_init(Actor *arg0) {
    chpotogoldgame_resetLinks(arg0);
    arg0->unk64_20 = FALSE;
    if (flag_getValue(FLAG2_6B6_UNK) != 0) {
        chpotogoldgame_updateAction(arg0, 0xF);
    } else if ((collectable_isSpawned(0x49, 1) != 0) || (collectable_isSpawned(0x17, 4) != 0) || (flag_getValue(FLAG_1DB_PHYSICAL_CCL_PotOGoldActivated) != 0) || (game_isReplayMinigame() != 0)) {
        arg0->actorDataf[0] = 2.0f;
        arg0->actorDataf[5] = 2.0f;
        arg0->actorDataf[4] = 2.0f;
        arg0->actorDataf[6] = 2.0f;
        arg0->actorDataf[1] = 2.0f;
        if (game_isReplayMinigame() != 0) {
            chpotogoldgame_updateAction(arg0, 0xD);
        } else {
            chpotogoldgame_updateAction(arg0, 4);
        }
    } else {
        arg0->actorDataf[0] = 0.0f;
        arg0->actorDataf[5] = 0.0f;
        arg0->actorDataf[4] = 0.0f;
        arg0->actorDataf[6] = 0.0f;
        arg0->actorDataf[1] = 0.0f;
    }
    chpotogoldgame_updateCompletion(arg0);
    chpotogoldgame_resetBoard(arg0, 1);
    chpotogoldgame_updateColor(arg0);
    arg0->actorData[7] = 0;
    _sueggmisc_entrypoint_3();
}

void chpotogoldgame_update(Actor *arg0) {
    Struct_chpotogoldgame_mem *mem;
    s32 i;
    s32 count;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 1:
            chpotogoldgame_updateCompletion(arg0);
            if (flag_getValue(FLAG3_9F6_UNK) && flag_getValue(FLAG3_9F7_UNK) && flag_getValue(FLAG3_9F8_UNK) && flag_getValue(FLAG3_9F9_UNK)) {
                chpotogoldgame_updateAction(arg0, 2);
            }
            break;
        case 2:
            if (chpotogoldgame_updateCompletion(arg0)) {
                chpotogoldgame_setEntry(arg0, mem->unk64, mem->unk65, mem->unk66, 0, NULL);
                if (++mem->unk65 == 4) {
                    mem->unk65 = 0;
                    if (++mem->unk66 == 5) {
                        mem->unk66 = 0;
                        if (++mem->unk64 == 5) {
                            chpotogoldgame_updateAction(arg0, 4);
                        }
                    }
                }
            }
            break;
        case 4:
            if (arg0->unk64_20 && !_subaddiefind_findActorByPropId(0x1CD, 0)) {
                arg0->unk64_20 = FALSE;
                if (character_includedInTransformMask(character_getActiveIndex(), 0x10220)) {
                    chpotogoldgame_updateAction(arg0, 0xC);
                } else {
                    chpotogoldgame_updateAction(arg0, 5);
                }
            }
            break;
        case 5:
            if (mem->unk64 < 5) {
                chpotogoldgame_resetLinks(arg0);
                for (i = 0; i < 4; i++) {
                    chpotogoldgame_setEntry(arg0, mem->unk64, i, mem->unk66, 0, NULL);
                }
                if (++mem->unk66 == 5) {
                    mem->unk66 = 0;
                    mem->unk64++;
                }
            }
            break;
        case 7:
            chpotogoldgame_updateLinkedActors(arg0);
            count = chpotogoldgame_countClearedCells(arg0);
            hud_setItemValue(0xEB, count, 0);
            if (count == 0x64) {
                ((Struct_chpotogoldgame_data *)arg0->actorData)->unk8 = 45.0f - meter_getCount(0);
                if (game_isReplayMinigame()) {
                    chpotogoldgame_updateAction(arg0, 0xE);
                } else {
                    chpotogoldgame_updateAction(arg0, 8);
                }
                func_800CE88C(0, 0);
            }
            break;
        case 12:
            if (!player_isCachedWithinHorizontalRange(arg0->position, 500) && !character_includedInTransformMask(character_getActiveIndex(), 0x10220)) {
                func_80108B04(arg0, 0);
                chpotogoldgame_updateAction(arg0, 4);
            }
            break;
    }
    chpotogoldgame_updateColor(arg0);
}

void chpotogoldgame_updateAction(Actor *arg0, s32 arg1) {
    Struct_chpotogoldgame_mem *mem;
    s32 text;
    Struct_chpotogoldgame_vec sp5C;
    s32 i;
    s32 j;
    s32 k;
    s32 count;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 2:
            flag_setValueTrue(FLAG_1DB_PHYSICAL_CCL_PotOGoldActivated);
            func_80108B04(arg0, 0);
            mem->unk65 = 0;
            mem->unk66 = 0;
            mem->unk64 = 0;
            chpotogoldgame_switchCamera(arg0, 0, 0x10);
            break;
        case 5:
            if (func_800D211C(0x84) == 0x64) {
                text = 0x1425;
            } else if (collectable_isSpawned(0x49, 1)) {
                text = 0x13D1;
            } else if (collectable_isSpawned(0x17, 4)) {
                text = 0x13D0;
            } else if (flag_getValue(FLAG_1E2_UNK)) {
                text = 0x13CF;
            } else {
                text = 0x13CD;
            }
            character_warpToPosition(character_getActiveIndex(), arg0->position);
            chpotogoldgame_startDialogCamera(arg0, text, 0x4E);
            mem->unk65 = 0;
            mem->unk66 = 0;
            mem->unk64 = 0;
            arg0->unk64_20 = FALSE;
            break;
        case 6:
            chpotogoldgame_startDialogCamera(arg0, 0xCEC, 0xE);
            func_800CE8D8(0, 45.0f, 0x2D);
            meter_setEmptyCallback(0, (s32)&_chpotogoldgame_startGame, (s32)arg0->marker);
            _gcfrontend_markEntryComplete(0x71);
            break;
        case 7:
            sp5C = D_808024F0_chpotogoldgame;
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 4; j++) {
                    for (k = 0; k < 5; k++) {
                        chpotogoldgame_setEntry(arg0, i, j, k, 0, NULL);
                    }
                }
            }
            chpotogoldgame_resetLinks(arg0);
            chpotogoldgame_stopCamera(arg0);
            character_checkInterruptWithFloat(character_getActiveIndex(), 0x5F, -1.0f);
            character_checkInterruptWithPosition(character_getActiveIndex(), 0x5E, sp5C.unk0);
            func_800CE88C(0, 1);
            func_800FDC28(0xC);
            flag_setValueTrue(FLAG_1E2_UNK);
            break;
        case 8: {
            s32 count;
            s32 text;

            count = chpotogoldgame_countClearedCells(arg0);
            if (func_800D211C(0x84) == 0x64) {
                if (count < 0x64) {
                    func_800FC6B0(0x17);
                    text = 0x141E;
                } else if ((s32)arg0->actorData[2] < func_800D211C(0x89)) {
                    func_800FC6B0(0x16);
                    text = 0x1421;
                } else if (func_800D211C(0x89) == arg0->actorData[2]) {
                    func_800FC6B0(0x17);
                    text = 0x1420;
                } else {
                    func_800FC6B0(0x17);
                    text = 0x141F;
                }
            } else if (collectable_isSpawned(0x49, 1)) {
                if (func_800D211C(0x84) == count) {
                    func_800FC6B0(0x17);
                    text = 0x13D9;
                } else if (count < func_800D211C(0x84)) {
                    func_800FC6B0(0x17);
                    text = 0x13D7;
                } else if (count == 0x64) {
                    func_800FC6B0(0x16);
                    text = 0x1422;
                } else {
                    func_800FC6B0(0x16);
                    text = 0x13D8;
                }
            } else if (collectable_isSpawned(0x17, 4)) {
                if (count < 0x5A) {
                    func_800FC6B0(0x17);
                    text = 0x13D5;
                } else if (count == 0x64) {
                    func_800FC6B0(0x16);
                    text = 0x1423;
                } else {
                    func_800FC6B0(0x16);
                    text = 0x13D6;
                }
            } else if (count < 0x4B) {
                func_800FC6B0(0x17);
                text = 0x13D2;
            } else if (count < 0x5A) {
                func_800FC6B0(0x16);
                text = 0x13D3;
            } else if (count == 0x64) {
                func_800FC6B0(0x16);
                text = 0x1424;
            } else {
                func_800FC6B0(0x16);
                text = 0x13D4;
            }
            chpotogoldgame_startDialogCamera(arg0, text, 0xE);
            character_checkInterruptWithFloat(character_getActiveIndex(), 0x5F, 0);
            func_800FDC28(0);
            break;
        }
        case 9:
            chpotogoldgame_spawnReward(arg0);
            break;
        case 10:
            chpotogoldgame_spawnRewardCollectable(arg0);
            break;
        case 11:
            chpotogoldgame_spawnReward(arg0);
            break;
        case 12:
            if (!character_includedInTransformMask(character_getActiveIndex(), 0x10220)) {
                chpotogoldgame_startDialogCamera(arg0, 0x141D, 0xE);
            }
            break;
        case 4:
            chpotogoldgame_stopCamera(arg0);
            func_80108B04(arg0, 1);
            break;
        case 13:
            character_warpToPosition(character_getActiveIndex(), arg0->position);
            if (func_800D211C(0x84) == 0x64) {
                chpotogoldgame_startDialogCamera(arg0, 0x1439, 0xE);
            } else {
                chpotogoldgame_startDialogCamera(arg0, 0x1438, 0xE);
            }
            break;
        case 14: {
            s32 count;
            s32 text;

            count = chpotogoldgame_countClearedCells(arg0);
            if (func_800D211C(0x84) == 0x64) {
                if (count < 0x64) {
                    func_800FC6B0(0x17);
                    text = 0x143A;
                } else if ((s32)arg0->actorData[2] < func_800D211C(0x89)) {
                    func_800FC6B0(0x16);
                    text = 0x143D;
                } else if (func_800D211C(0x89) == arg0->actorData[2]) {
                    func_800FC6B0(0x17);
                    text = 0x143C;
                } else {
                    func_800FC6B0(0x17);
                    text = 0x143B;
                }
            } else if (func_800D211C(0x84) == count) {
                func_800FC6B0(0x17);
                text = 0x1440;
            } else if (count < func_800D211C(0x84)) {
                func_800FC6B0(0x17);
                text = 0x143F;
            } else if (count == 0x64) {
                func_800FC6B0(0x16);
                text = 0x143E;
            } else {
                func_800FC6B0(0x16);
                text = 0x1441;
            }
            chpotogoldgame_startDialogCamera(arg0, text, 0xE);
            func_800FDC28(0);
            break;
        }
    }
    func_80101FDC(arg0, arg1);
}

void _chappearfx_queueSpawn(Actor *, u32, u32, f32);

s32 chpotogoldgame_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2) {
    Actor *child;

    switch (arg1) {
        case 0x3D:
            if (!arg0->unk64_20) {
                child = func_80108528(0x1CD, arg0->position, 0, &arg0);
                child->unk74_7 = 0x32;
                arg0->unk64_20 = TRUE;
                if (arg2 == 0) {
                    _chappearfx_queueSpawn(child, 0x20, 0, 1.0f);
                }
                return 1;
            }
            return 0;
        case 0x30:
            switch (((s16 *)&arg2)[0]) {
                case 0x141F:
                case 0x1420:
                case 0x1421:
                    if (((s16 *)&arg2)[1]) {
                        return func_800D211C(0x89);
                    }
                    return arg0->actorData[2];
                case 0x1422:
                case 0x1423:
                case 0x1424:
                    return arg0->actorData[2];
                case 0x1425:
                    return func_800D211C(0x89);
                case 0x13D2:
                case 0x13D3:
                case 0x13D4:
                case 0x13D5:
                case 0x13D6:
                case 0x13D9:
                case 0x141E:
                    return chpotogoldgame_countClearedCells(arg0);
                case 0x13D7:
                case 0x13D8:
                    if (((s16 *)&arg2)[1]) {
                        return func_800D211C(0x84);
                    }
                    return chpotogoldgame_countClearedCells(arg0);
                case 0x13CD:
                case 0x13CF:
                    switch (((s16 *)&arg2)[1]) {
                        case 1:
                            return 0x2D;
                        case 2:
                            return 0x5A;
                        default:
                            return 0x4B;
                    }
                case 0x13D0:
                    if (((s16 *)&arg2)[1]) {
                        return 0x2D;
                    }
                    return 0x5A;
                case 0x13D1:
                    return func_800D211C(0x84);
                case 0x1438:
                    if (((s16 *)&arg2)[1]) {
                        return func_800D211C(0x84);
                    }
                    return 0x2D;
                case 0x1439:
                    if (((s16 *)&arg2)[1]) {
                        return func_800D211C(0x89);
                    }
                    return 0x2D;
                case 0x143A:
                    return chpotogoldgame_countClearedCells(arg0);
                case 0x143D:
                    if (((s16 *)&arg2)[1]) {
                        return func_800D211C(0x89);
                    }
                    return arg0->actorData[2];
                case 0x143C:
                    return arg0->actorData[2];
                case 0x143B:
                    if (((s16 *)&arg2)[1]) {
                        return func_800D211C(0x89);
                    }
                    return arg0->actorData[2];
                case 0x1440:
                    return chpotogoldgame_countClearedCells(arg0);
                case 0x143F:
                    if (((s16 *)&arg2)[1]) {
                        return func_800D211C(0x84);
                    }
                    return chpotogoldgame_countClearedCells(arg0);
                case 0x143E:
                    return arg0->actorData[2];
                case 0x1441:
                    if (((s16 *)&arg2)[1]) {
                        return func_800D211C(0x84);
                    }
                    return chpotogoldgame_countClearedCells(arg0);
            }
            return 1;
        case 0x2E:
            switch (((s16 *)&arg2)[0]) {
                case 0xCEC:
                    chpotogoldgame_updateAction(arg0, 7);
                    return 1;
                case 0x13CD:
                case 0x13CF:
                case 0x13D0:
                case 0x13D1:
                case 0x1425:
                    if (((s16 *)&arg2)[1]) {
                        chpotogoldgame_updateAction(arg0, 6);
                    } else {
                        chpotogoldgame_updateAction(arg0, 0xC);
                    }
                    return 1;
                case 0x13D3:
                    chpotogoldgame_saveScores(arg0);
                    chpotogoldgame_updateAction(arg0, 9);
                    return 1;
                case 0x13D6:
                case 0x1423:
                    chpotogoldgame_saveScores(arg0);
                    chpotogoldgame_updateAction(arg0, 0xA);
                    return 1;
                case 0x13D4:
                case 0x1424:
                    chpotogoldgame_saveScores(arg0);
                    chpotogoldgame_updateAction(arg0, 0xB);
                    return 1;
                case 0x13D2:
                case 0x13D5:
                case 0x13D7:
                case 0x13D8:
                case 0x13D9:
                case 0x141E:
                case 0x141F:
                case 0x1420:
                case 0x1421:
                case 0x1422:
                    chpotogoldgame_saveScores(arg0);
                    chpotogoldgame_updateAction(arg0, 5);
                    return 1;
                case 0x141D:
                    chpotogoldgame_stopCamera(arg0);
                    character_checkInterrupt(character_getActiveIndex(), 0x93);
                    return 1;
                case 0x1438:
                case 0x1439:
                    chpotogoldgame_updateAction(arg0, 6);
                    return 1;
                case 0x143A:
                case 0x143B:
                case 0x143C:
                case 0x143D:
                case 0x143E:
                case 0x143F:
                case 0x1440:
                case 0x1441:
                    chpotogoldgame_saveScores(arg0);
                    chpotogoldgame_startDialogCamera(arg0, 0x1442, 0x4E);
                    return 1;
                case 0x1442:
                    if (((s16 *)&arg2)[1]) {
                        chpotogoldgame_updateAction(arg0, 6);
                    } else {
                        chpotogoldgame_stopCamera(arg0);
                        func_800C0850();
                        _gcfrontend_resetCurrentAction();
                    }
                    return 1;
            }
            return 1;
        case 0xB:
            if (arg2 == 5 && (s32)arg0->unk70_10 == 0xB) {
                chpotogoldgame_spawnRewardCollectable(arg0);
            } else if (arg2 == 0) {
                chpotogoldgame_updateAction(arg0, 4);
            } else if (arg2 == 3 || arg2 == 5) {
                chpotogoldgame_updateAction(arg0, 5);
            } else {
                chpotogoldgame_updateAction(arg0, 5);
            }
            return 4;
        case 0x95:
            if (arg0->unk70_10 == 4) {
                func_80108B04(arg0, 1);
                arg0->unk64_20 = FALSE;
            }
            return 1;
        default:
            return 0;
    }
}

void chpotogoldgame_startGame(s32 arg0, ActorMarker *arg1) {
    if (game_isReplayMinigame() != 0) {
        chpotogoldgame_updateAction(actorList_getFromMarker(arg1), 0xE);
        return;
    }
    chpotogoldgame_updateAction(actorList_getFromMarker(arg1), 8);
}

void chpotogoldgame_saveScores(Actor *arg0) {
    s32 sp1C;

    sp1C = chpotogoldgame_countClearedCells(arg0);
    if (func_800D211C(0x84) == 0x64) {
        func_800D2054(1, 0x89, arg0->actorData[2]);
        return;
    }
    if (sp1C == 0x64) {
        func_800D2054(1, 0x89, arg0->actorData[2]);
    }
    func_800D2054(0, 0x84, sp1C);
}

void chpotogoldgame_spawnRewardCollectable(Actor *arg0) {
    f32 pos[3];

    _nodeprop_getPosition(_nodeprop_findByActorIdAndPosition_f32(0x1F6, arg0->position), pos);
    collectable_spawnItem(0x49, 1, pos, 1, NULL);
    chpotogoldgame_switchCamera(arg0, 3, 0x10);
}

void chpotogoldgame_spawnReward(Actor *arg0) {
    f32 pos[3];

    _nodeprop_getPosition(_nodeprop_findByActorIdAndPosition_f32(0x201, arg0->position), pos);
    collectable_spawnItem(0x17, 4, pos, 1, NULL);
    chpotogoldgame_switchCamera(arg0, 5, 0x10);
}

void chpotogoldgame_resetLinks(Actor *arg0) {
    Struct_chpotogoldgame_entry *entry;
    s32 i;

    entry = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < 10; i++) {
        entry[i].unk14 = 0;
        _subaddielink_init(entry[i].unkC);
    }
}

void chpotogoldgame_updateLinkedActors(Actor *arg0) {
    s32 i;
    s32 count;
    Actor *list[10];
    Struct_chpotogoldgame_entry *entry;
    s32 sp58;
    s32 sp54;
    s32 sp50;

    entry = actor_getAdditionalMem(arg0, 1);
    count = 0;
    if (entry->unk14) do {
        if (!_subaddielink_getActor(entry[count].unkC) && chpotogoldgame_findGridCell(entry[count].unk0, &sp58, &sp54, &sp50)) {
            chpotogoldgame_setEntry(arg0, sp54, sp58, sp50, 1, entry[count].unk0);
        }
        count++;
    } while (count < 10 && entry[count].unk14);
    count = _subaddiefind_findActorsByPropId(0x15F, list, 10);
    for (i = 0; i < count; i++) {
        ml_vec3f_copy(entry[i].unk0, list[i]->position);
        _subaddielink_setMarker(entry[i].unkC, (s32)list[i]->marker);
        entry[i].unk14 = 1;
    }
    for (; i < 10; i++) {
        entry[i].unk14 = 0;
    }
}

void chpotogoldgame_setEntry(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 *arg5) {
    Struct_chpotogoldgame_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg4 && !mem->unk0[arg1][arg2][arg3]) {
        if (arg5) {
            particleEmitter_spawnFromCommands(arg5, arg5, 1.0f, 0x1E, D_808024FC_chpotogoldgame);
        }
        soundEffect_play(0xE);
    }
    mem->unk0[arg1][arg2][arg3] = arg4;
    chpotogoldgame_updateGridVertices(arg2, arg1, arg3, arg4);
}

void chpotogoldgame_resetBoard(Actor *arg0, s32 arg1) {
    Struct_chpotogoldgame_mem *mem;
    s32 i;
    s32 j;
    s32 k;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 5; k++) {
                mem->unk0[i][j][k] = arg1;
                chpotogoldgame_updateGridVertices(j, i, k, arg1);
            }
        }
    }
}

void chpotogoldgame_updateColor(Actor *arg0) {
    s32 sp5C[3];
    Struct_chpotogoldgame_color sp50 = D_80802540_chpotogoldgame;
    Struct_chpotogoldgame_color sp44 = D_8080254C_chpotogoldgame;
    f32 t;

    t = ml_map_f(chpotogoldgame_countClearedCells(arg0), 100.0f, 0.0f, 0.0f, 0.5f);
    t += ml_map_f(arg0->actorDataf[5], 0.0f, 2.0f, 0.0f, 0.1f);
    t += ml_map_f(arg0->actorDataf[6], 0.0f, 2.0f, 0.0f, 0.1f);
    t += ml_map_f(arg0->actorDataf[0], 0.0f, 2.0f, 0.0f, 0.1f);
    t += ml_map_f(arg0->actorDataf[4], 0.0f, 2.0f, 0.0f, 0.1f);
    t += ml_map_f(arg0->actorDataf[1], 0.0f, 2.0f, 0.0f, 0.1f);
    ml_lerpColor((u32 *)sp5C, sp50.rgb, sp44.rgb, t);
    mapModel_setColor(sp5C[0], sp5C[1], sp5C[2]);
    light_setAmbientColor(sp5C);
}

s32 chpotogoldgame_findGridCell(f32 *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    f32 sp44;
    Struct_chpotogoldgame_range sp24 = D_80802558_chpotogoldgame;

    for (*arg1 = 0; *arg1 < 4; (*arg1)++) {
        if (sp24.unk0[*arg1 * 2] < arg0[1]) {
            return 0;
        }
        if (sp24.unk0[*arg1 * 2 + 1] < arg0[1]) {
            break;
        }
    }
    if (*arg1 >= 4) {
        return 0;
    }
    ml_getYawFromVector(arg0, &sp44);
    sp44 = ml_normalizeAngle_f(sp44 - 7.0f);
    *arg2 = sp44 / 72.0f;
    sp44 = ml_remainder_f(sp44, 72.0f);
    if (sp44 > 58.0f) {
        return 0;
    }
    *arg3 = sp44 / 12.0f;
    if (ml_remainder_f(sp44, 12.0f) > 10.0f) {
        return 0;
    }
    return 1;
}

void chpotogoldgame_updateGridVertices(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg1 = ((arg3 & 1) * 0x10) | arg1;
    arg1 = arg1;
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), ((arg0 * 5) - arg2) + 5, &_chpotogoldgame_setVertexColor, (ActorMarker *)arg1);
}

void chpotogoldgame_setVertexColor(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, s32 arg4) {
    Vtx *end;
    s32 flag;

    flag = arg4 & 0x10;
    arg4 &= 0xF;
    end = arg2 + arg3;
    for (; arg2 < end; arg2++, arg1++) {
        if (chpotogoldgame_getAngularSector(arg1->v.ob) == arg4) {
            if (flag) {
                arg2->v.cn[0] = 0x64;
                arg2->v.cn[1] = 0x64;
                arg2->v.cn[2] = 0x64;
            } else {
                arg2->v.cn[0] = 0xFF;
                arg2->v.cn[1] = 0xFF;
                arg2->v.cn[2] = 0xFF;
            }
        }
    }
}

s32 chpotogoldgame_getAngularSector(s16 *arg0) {
    f32 sp24;
    f32 sp18[3];

    ml_vec3s_to_vec3f(sp18, arg0);
    ml_getYawFromVector(sp18, &sp24);
    return (s32) (sp24 / 72.0f);
}

void chpotogoldgame_playPotMusic(s32 arg0, ActorMarker *arg1) {
    s32 flag;

    switch (actorList_getFromMarker(arg1)->unk6C_9) {
        case 0x15A:
            flag = FLAG3_9F6_UNK;
            break;
        case 0x15B:
            flag = FLAG3_9F7_UNK;
            break;
        case 0x15C:
            flag = FLAG3_9F8_UNK;
            break;
        case 0x15D:
            flag = FLAG3_9F9_UNK;
            break;
        default:
            return;
    }
    if (!flag_getValue(flag)) {
        func_800FC6B0(0xE);
        flag_setValueTrue(flag);
    }
}

s32 chpotogoldgame_updateCompletion(Actor *arg0) {
    s32 result = 1;

    if (flag_getValue(FLAG3_9F6_UNK) || flag_getValue(FLAG_1DB_PHYSICAL_CCL_PotOGoldActivated)) {
        result &= timer_reachedValueInc(&arg0->actorDataf[0], 2.0f);
    }
    if (flag_getValue(FLAG3_9F7_UNK) || flag_getValue(FLAG_1DB_PHYSICAL_CCL_PotOGoldActivated)) {
        result &= timer_reachedValueInc(&arg0->actorDataf[5], 2.0f);
    }
    if (flag_getValue(FLAG3_9F8_UNK) || flag_getValue(FLAG_1DB_PHYSICAL_CCL_PotOGoldActivated)) {
        result &= timer_reachedValueInc(&arg0->actorDataf[4], 2.0f);
    }
    if (flag_getValue(FLAG3_9F9_UNK) || flag_getValue(FLAG_1DB_PHYSICAL_CCL_PotOGoldActivated)) {
        result &= timer_reachedValueInc(&arg0->actorDataf[6], 2.0f);
    }
    if (flag_getValue(FLAG3_9F6_UNK) && flag_getValue(FLAG3_9F7_UNK) && flag_getValue(FLAG3_9F8_UNK) && flag_getValue(FLAG3_9F9_UNK)) {
        result &= timer_reachedValueInc(&arg0->actorDataf[1], 2.0f);
    }
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 0x18, &_chpotogoldgame_updateVertexAlpha, arg0->marker);
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 0x15, &_chpotogoldgame_updateVertexAlpha, arg0->marker);
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 0x17, &_chpotogoldgame_updateVertexAlpha, arg0->marker);
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 0x16, &_chpotogoldgame_updateVertexAlpha, arg0->marker);
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 0x19, &_chpotogoldgame_updateVertexAlpha, arg0->marker);
    return result;
}

void chpotogoldgame_updateVertexAlpha(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, ActorMarker *arg4) {
    Actor *actor;
    Vtx *end;
    u8 alpha;

    actor = actorList_getFromMarker(arg4);
    switch (arg0) {
        case 0x15:
            alpha = ml_map_f(actor->actorDataf[5], 0.0f, 2.0f, 100.0f, 255.0f);
            break;
        case 0x16:
            alpha = ml_map_f(actor->actorDataf[6], 0.0f, 2.0f, 100.0f, 255.0f);
            break;
        case 0x17:
            alpha = ml_map_f(actor->actorDataf[4], 0.0f, 2.0f, 100.0f, 255.0f);
            break;
        case 0x18:
            alpha = ml_map_f(actor->actorDataf[0], 0.0f, 2.0f, 100.0f, 255.0f);
            break;
        case 0x19:
            alpha = ml_map_f(actor->actorDataf[1], 0.0f, 2.0f, 100.0f, 255.0f);
            break;
    }
    end = arg2 + arg3;
    for (; arg2 < end; arg2++) {
        arg2->v.cn[0] = alpha;
        arg2->v.cn[1] = alpha;
        arg2->v.cn[2] = alpha;
    }
}

s32 chpotogoldgame_countClearedCells(Actor *arg0) {
    s32 i;
    s32 j;
    s32 k;
    s32 count = 0;
    Struct_chpotogoldgame_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 5; k++) {
                if (mem->unk0[i][j][k]) {
                    count++;
                }
            }
        }
    }
    return count;
}

void chpotogoldgame_switchCamera(Actor *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = arg0->actorData[7];
    switch (temp_v0) {
        case 0:
            _capod_entrypoint_2(arg0->marker, 0x29, 0x10, arg0);
            /* fallthrough */
        case 1:
            arg0->actorData[7] = 2;
            /* fallthrough */
        case 2:
            _capod_entrypoint_6(arg0->marker, arg1, arg2, arg0);
            return;
    }
}

void chpotogoldgame_startDialogCamera(Actor *arg0, s32 arg1, s32 arg2) {
    f32 sp3C[3];
    f32 sp30[3];

    switch ((s32)arg0->actorData[7]) {
        case 0:
            _capod_entrypoint_2(arg0->marker, 0x29, 0x10);
            /* fallthrough */
        default:
            _capod_entrypoint_8(1);
            arg0->actorData[7] = 1;
            _gcdialogcamera_updateActorFocus(arg0->marker);
            _gcdialogcamera_updatePlayerCamera();
            _capod_entrypoint_7(5, 1);
            break;
        case 1:
            break;
    }
    character_getCoords(character_getActiveIndex(), sp3C);
    ml_vec3f_getVecFromYaw(sp30, character_getYaw(character_getActiveIndex()), 300.0f);
    ml_vec3f_add(sp3C, sp30);
    _subaddiedialog_show(arg0->marker, arg1, arg2, sp3C, 0x22);
}

void chpotogoldgame_stopCamera(Actor *arg0) {
    if (arg0->actorData[7] != 0) {
        _capod_entrypoint_3(0, arg0);
        arg0->actorData[7] = 0;
    }
}

ActorData *chpotogoldgame_getActorData() {
    return &D_80802578_chpotogoldgame;
}
