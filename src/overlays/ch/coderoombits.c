#include "common.h"
#include "gameflags.h"
#include "abilities.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    s32 unk8;
} Struct_chcoderoombits_1C;

typedef struct {
    u8 pad0[0x18];
    u8 unk18;
    u8 unk19;
    Struct_chcoderoombits_1C unk1C[26];
    s16 unk154[23];
} Struct_chcoderoombits;

// a floor tile: 0xFF = no letter, unk1 = index into unk1C, counted from 1
typedef struct {
    char letter;
    u8 unk1;
} Struct_chcoderoombits_Tile;

typedef struct {
    char (*code)[];
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 unkA;
} Struct_chcoderoombits_Code;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chcoderoombits_eh_arg2;

void _chcoderoombits_setTileVertexColor(s32, Vtx *, Vtx *, s32, ActorMarker *);
s32 _gcfrontend_isEntryFlagSet(s32);
void _gcfrontend_markEntryComplete(s32);
void _glid_applyRangeCallbacks(s32, s32, void *, ActorMarker *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
Actor *_subaddiefind_findActorByPropId(s32, s32);
void _susubgame_init(Actor *, void *, s32);
void _susubgame_stopCameras(Actor *, void *);
void _susubgame_setPlayerViews(Actor *, void *, s32, s32, s32);
void _susubgame_setViewBounds(void *, f32 *);
Actor *actorList_getFromMarker(ActorMarker *);
void *actor_getAdditionalMem(Actor *, u32);
s32 character_getActiveIndex(void);
void character_getCoords(s32, f32 *);
void *character_getPlayerState(s32);
s32 character_includedInTransformMask(s32, s32);
s32 character_isStable(s32);
s32 cheat_isAvailable(s32);
s32 cheat_isLocked(s32);
void cheat_setAvailable(s32);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
void player_setModelFlags(void *, s32);
s32 mapModel_getSectionId(s32);
s32 mapModel_getRefPoints(void);
s32 func_800C064C(void);
s32 cheat_isUnavailable(s32);
void refPoints_getPosition(s32, s32, f32 *);
void actorMarker_getPosition(ActorMarker *, f32 *);
s32 ml_lerpColorBytes(u8 *, u8 *, u8 *, f32);
void character_resetDrone(s32);
void character_setDroneCallback(s32, void *, ActorMarker *);
void func_800F4A00(s32, s32);
void character_droneToPositionInTime(s32, f32 *, f32);
s32 character_getActionForTarget(s32, ActorMarker *);
s32 character_getMoveCategory(s32);
s32 character_canReadInput(s32);
s32 character_checkInterruptWithPosition(s32, s32, f32 *);
void character_setControlsLocked(u32, s32);
u32 *actor_resizeAdditionalMem(Actor *, u32, u32);
void func_80101FDC(Actor *, u32);
s32 func_8010C9B0(f32 *, s32);
s32 func_8010D5DC(s32, s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_vec3f_distance(f32 *, f32 *);
void ml_vec3u8_copy(u8 *, u8 *);
void soundEffect_play(s32);
s32 timer_reachedValueInc(f32 *, f32);
ActorData *chcoderoombits_getActorData(void);
void chcoderoombits_handleDialogueEvent(Actor *actor, s32 arg1, s32 arg2);
void chcoderoombits_resetCodeProgress(Actor *arg0);
s32 chcoderoombits_processTileInput(Actor *arg0, Struct_chcoderoombits_Tile *arg1);
s32 chcoderoombits_completeCode(Actor *arg0, Struct_chcoderoombits_Code *arg1);
void chcoderoombits_resetNormalCodes(Actor *arg0);
void chcoderoombits_resetCheatCodes(Actor *arg0);
void chcoderoombits_processBoardInput(s32 arg0, ActorMarker *arg1);
s32 chcoderoombits_isCodeUnavailable(Actor *arg0, Struct_chcoderoombits_Code *arg1);
void chcoderoombits_updateTileAnimations(Actor *arg0);
void chcoderoombits_startTileAnimation(Actor *arg0, s32 arg1);
void chcoderoombits_resetTileAnimations(Actor *arg0);
void chcoderoombits_setTileVertexColor(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, ActorMarker *arg4);
s32 chcoderoombits_countAvailableCheats(void);

void chcoderoombits_update(Actor *arg0);
void func_80105834();
void func_80101870();
void chcoderoombits_init(Actor *arg0);
void func_80107C2C();
s32 chcoderoombits_eventHandler(Actor *actor, s32 arg1, Struct_chcoderoombits_eh_arg2 arg2);

ActorData D_80801170_chcoderoombits = {
    /*0x0*/ 0x32E,
    /*0x2*/ 0x3CE,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcoderoombits_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x154,
    /*0x32*/ 0,
    /*0x34*/ chcoderoombits_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chcoderoombits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chcoderoombits_Tile D_808011B8_chcoderoombits[5][6] = {
    { { 0xFF, 0 }, { 'M', 23 }, { 'T', 24 }, { 'Z', 25 }, { 'J', 26 }, { 0xFF, 0 } },
    { { 'K', 17 }, { 'O', 18 }, { 'S', 19 }, { 'B', 20 }, { 'I', 21 }, { 'Y', 22 } },
    { { 'A', 11 }, { 'X', 12 }, { 'U', 13 }, { 'H', 14 }, { 'P', 15 }, { 'F', 16 } },
    { { 'G', 5 }, { 'V', 6 }, { 'R', 7 }, { 'E', 8 }, { 'L', 9 }, { 'C', 10 } },
    { { 0xFF, 0 }, { 'W', 1 }, { 'Q', 2 }, { 'D', 3 }, { 'N', 4 }, { 0xFF, 0 } },
};

Struct_chcoderoombits_Code D_808011F4_chcoderoombits[23] = {
    { "IPWNBZ", 0, 0, 0, 0 },
    { "CWNBPWDQ", 1, 1, 0x1150, 0 },
    { "WSSQ", 1, 2, 0x1151, 0 },
    { "CNYYGDZZC", 1, 3, 0x1152, 0 },
    { "PZKWFENIH", 1, 4, 0x1153, 0 },
    { "AXHWEZU", 1, 5, 0x1154, 0 },
    { "SWBAOSSF", 1, 6, 0x1155, 0 },
    { "PZVOKS", 1, 12, 0x1162, 0 },
    { "QXGWDENKAZ", 1, 7, 0x1156, 1 },
    { "QXGWDENTTF", 1, 8, 0x1157, 1 },
    { "PZKWFHOKS", 1, 9, 0x1158, 1 },
    { "KWQBHOKS", 1, 10, 0x1159, 1 },
    { "QDWPBNWC", 1, 1, 0x1150, 1 },
    { "QSSW", 1, 2, 0x1151, 1 },
    { "CZZDGYYNC", 1, 3, 0x1152, 1 },
    { "HINEFWKZP", 1, 4, 0x1153, 1 },
    { "UZEWHXA", 1, 5, 0x1154, 1 },
    { "FSSOABWS", 1, 6, 0x1155, 1 },
    { "SKOVZP", 1, 12, 0x1162, 1 },
    { "AOSSFJOSSFQGWIONY", 1, 11, 0x115F, 1 },
    { "INQBYOQB", 2, 133, 0x1160, 1 },
    { "GYNFOBNSNOKQZK", 3, 0, 0x1161, 1 },
    { NULL, 0, 0, 0, 0 },
};

f32 D_80801308_chcoderoombits[4] = { 150.0f, 200.0f, 300.0f, 0.0f };
u8 D_80801318_chcoderoombits[2] = { 255, 0 };

ActorData *chcoderoombits_getActorData(void) {
    return &D_80801170_chcoderoombits;
}

void chcoderoombits_init(Actor *arg0) {
    void *mem;

    mem = actor_resizeAdditionalMem(arg0, 0, 0x182);
    _susubgame_init(arg0, mem, 1);
    _susubgame_setViewBounds(mem, D_80801308_chcoderoombits);
}

void chcoderoombits_update(Actor *arg0) {
    f32 coords[3];
    Struct_chcoderoombits *mem;
    s32 index;
    s32 textId;

    mem = actor_getAdditionalMem(arg0, 0);
    index = character_getActiveIndex();
    character_getCoords(index, coords);
    switch (arg0->unk70_10) {
        case 1:
            if (!flag_getValue(FLAG_06A_FTT_MT_CODE_CHAMBER_PODIUM)) {
                if (func_8010C9B0(arg0->position, 0x15E) && character_includedInTransformMask(index, 0x201)) {
                    if (ability_getValue(ABILITY_16_EGG_AIM)) {
                        textId = 0x1140;
                    } else {
                        textId = 0x115C;
                    }
                    _susubgame_setPlayerViews(arg0, mem, 4, 0, 0);
                    _subaddiedialog_show(arg0->marker, textId, 0xE, arg0->position, 0);
                    flag_setValueTrue(FLAG_06A_FTT_MT_CODE_CHAMBER_PODIUM);
                }
            } else if (ability_getValue(ABILITY_16_EGG_AIM) && character_canReadInput(index)) {
                if (ml_vec3f_distance(arg0->position, coords) > 100.0f) {
                    mem->unk18 = FALSE;
                } else if (!mem->unk18 && character_isStable(index) && character_includedInTransformMask(index, 0x201) && character_getActionForTarget(index, NULL) != 6) {
                    character_resetDrone(index);
                    character_setDroneCallback(index, func_8010D5DC, arg0->marker);
                    character_droneToPositionInTime(index, arg0->position, 0.6f);
                    func_800F4A00(index, 0);
                    character_setControlsLocked(index, 1);
                    chcoderoombits_resetCodeProgress(arg0);
                    func_80101FDC(arg0, 2);
                    mem->unk18 = TRUE;
                }
            }
            break;
        case 2:
            if (character_getMoveCategory(index) == 4) {
                if (!flag_getValue(FLAG_06B_FTT_CHEATO_CODE_CHAMBER_INSTRUCTIONS_GIVEN)) {
                    _subaddiedialog_show(arg0->marker, 0x1141, 6, NULL, 0);
                    flag_setValueTrue(FLAG_06B_FTT_CHEATO_CODE_CHAMBER_INSTRUCTIONS_GIVEN);
                    func_80101FDC(arg0, 3);
                } else {
                    func_80101FDC(arg0, 4);
                    character_setControlsLocked(index, 0);
                }
            }
            break;
        case 3:
            break;
        case 4:
            if (character_getMoveCategory(index) != 4) {
                func_80101FDC(arg0, 1);
                player_setModelFlags(character_getPlayerState(index), 0);
            }
            break;
        case 5:
            if (func_800C064C() == -1) {
                func_80101FDC(arg0, 4);
            }
            break;
    }
    chcoderoombits_updateTileAnimations(arg0);
}

s32 chcoderoombits_eventHandler(Actor *actor, s32 arg1, Struct_chcoderoombits_eh_arg2 arg2) {
    f32 v[3];

    switch (arg1) {
        case 0x2E:
            chcoderoombits_handleDialogueEvent(actor, arg2.unk0, arg2.unk2);
            break;
        case 0x32:
            refPoints_getPosition(mapModel_getRefPoints(), 4, v);
            character_checkInterruptWithPosition(character_getActiveIndex(), 0x39, v);
            player_setModelFlags(character_getPlayerState(character_getActiveIndex()), 1);
            break;
        case 0x95:
            chcoderoombits_resetCodeProgress(actor);
            func_80101FDC(actor, 1);
            break;
        default:
            return 0;
    }
    return 1;
}

void chcoderoombits_handleDialogueEvent(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x1140:
        case 0x115C:
            _susubgame_stopCameras(actor, actor_getAdditionalMem(actor, 0));
            break;
        case 0x1141:
            character_setControlsLocked(character_getActiveIndex(), 0);
            func_80101FDC(actor, 4);
            break;
        default:
            character_setControlsLocked(character_getActiveIndex(), 0);
            func_80101FDC(actor, 4);
        case 0x115B:
            break;
    }
}

void chcoderoombits_resetCodeProgress(Actor *arg0) {
    Struct_chcoderoombits *mem;
    s16 *progress;
    Struct_chcoderoombits_Code *code;

    mem = actor_getAdditionalMem(arg0, 0);
    progress = ((Struct_chcoderoombits *)actor_getAdditionalMem(arg0, 0))->unk154;
    for (code = D_808011F4_chcoderoombits; code->code != NULL; code++, progress++) {
        *progress = 0;
    }
    mem->unk19 = FALSE;
    chcoderoombits_resetTileAnimations(arg0);
}

s32 chcoderoombits_processTileInput(Actor *arg0, Struct_chcoderoombits_Tile *arg1) {
    s16 *progress;
    Struct_chcoderoombits *mem;
    Struct_chcoderoombits_Code *code;
    s32 isCode;
    s32 isCheat;
    s32 played;
    s32 wasCheat;

    progress = ((Struct_chcoderoombits *)actor_getAdditionalMem(arg0, 0))->unk154;
    isCode = FALSE;
    isCheat = FALSE;
    played = FALSE;
    mem = actor_getAdditionalMem(arg0, 0);
    for (code = D_808011F4_chcoderoombits; code->code != NULL; code++, progress++) {
        if (chcoderoombits_isCodeUnavailable(arg0, code)) {
            continue;
        }
        if (arg1->letter != (*code->code)[*progress]) {
            *progress = 0;
            continue;
        }
        if (code->unkA && !mem->unk19) {
            *progress = 0;
            continue;
        }
        if (!code->unkA && mem->unk19) {
            *progress = 0;
            continue;
        }
        if (code->unkA) {
            isCheat = TRUE;
        } else {
            isCode = TRUE;
        }
        (*progress)++;
        if ((*code->code)[*progress] == '\0') {
            chcoderoombits_resetCodeProgress(arg0);
            return chcoderoombits_completeCode(arg0, code);
        }
        if (!code->unkA && !played) {
            played = TRUE;
            chcoderoombits_startTileAnimation(arg0, arg1->unk1 - 1);
            soundEffect_play(0xE);
        }
    }
    wasCheat = mem->unk19;
    if (!isCheat && isCode && mem->unk19) {
        chcoderoombits_resetNormalCodes(arg0);
    }
    if (isCheat && !isCode) {
        chcoderoombits_resetCheatCodes(arg0);
        chcoderoombits_resetTileAnimations(arg0);
    }
    if (!isCode && !isCheat) {
        chcoderoombits_resetCodeProgress(arg0);
        if (!wasCheat) {
            soundEffect_play(0xF);
            if (!flag_getValue(FLAG2_668_UNK)) {
                flag_setValueTrue(FLAG2_668_UNK);
                _subaddiedialog_show(arg0->marker, 0x115A, 6, NULL, 0);
                character_setControlsLocked(character_getActiveIndex(), 1);
                return TRUE;
            }
        }
    }
    return FALSE;
}

s32 chcoderoombits_completeCode(Actor *arg0, Struct_chcoderoombits_Code *arg1) {
    Struct_chcoderoombits *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 == D_808011F4_chcoderoombits) {
        soundEffect_play(0xE);
        mem->unk19 = TRUE;
        return FALSE;
    }
    soundEffect_play(0x10);
    switch (arg1->unk4) {
        case 1:
            cheat_setAvailable(arg1->unk6);
            break;
        case 2:
            _gcfrontend_markEntryComplete(arg1->unk6);
            break;
        case 3:
            for (i = 0x20; i < 0x2D; i++) {
                _gcfrontend_markEntryComplete(i);
            }
            for (i = 0x60; i < 0x77; i++) {
                _gcfrontend_markEntryComplete(i);
            }
            for (i = 0x80; i < 0x86; i++) {
                _gcfrontend_markEntryComplete(i);
            }
            flag_setValueTrue(0xC08);
            flag_setValueTrue(0xC09);
            flag_setValueTrue(0xC0A);
            flag_setValueTrue(0xC0C);
            break;
    }
    if (arg1->unk8) {
        if (chcoderoombits_countAvailableCheats() == 1 && !arg1->unkA) {
            _subaddiedialog_show(arg0->marker, 0x115B, 6, NULL, 0);
        }
        _subaddiedialog_show(arg0->marker, arg1->unk8, 6, NULL, 0);
        character_setControlsLocked(character_getActiveIndex(), 1);
    }
    return TRUE;
}

void chcoderoombits_resetNormalCodes(Actor *arg0) {
    Struct_chcoderoombits *mem;
    s16 *progress;
    Struct_chcoderoombits_Code *code;

    progress = ((Struct_chcoderoombits *)actor_getAdditionalMem(arg0, 0))->unk154;
    mem = actor_getAdditionalMem(arg0, 0);
    *progress = 0;
    mem->unk19 = FALSE;
    for (code = D_808011F4_chcoderoombits; code->code != NULL; code++, progress++) {
        if (code->unkA) {
            *progress = 0;
        }
    }
}

void chcoderoombits_resetCheatCodes(Actor *arg0) {
    s16 *progress;
    Struct_chcoderoombits_Code *code;

    progress = ((Struct_chcoderoombits *)actor_getAdditionalMem(arg0, 0))->unk154;
    for (code = D_808011F4_chcoderoombits; code->code != NULL; code++, progress++) {
        if (!code->unkA) {
            *progress = 0;
        }
    }
}

void chcoderoombits_processBoardInput(s32 arg0, ActorMarker *arg1) {
    f32 sp44[3];
    f32 sp38[3];
    s32 col;
    s32 row;
    s32 pad;
    Actor *actor;

    actor = _subaddiefind_findActorByPropId(0x3CE, 0);
    if (actor->unk70_10 == 4) {
        refPoints_getPosition(mapModel_getRefPoints(), 4, sp44);
        sp44[0] -= 510.0f;
        sp44[1] -= 425.0f;
        actorMarker_getPosition(arg1, sp38);
        col = (sp38[0] - sp44[0]) * 0.005882353f;
        row = (sp38[1] - sp44[1]) * 0.005882353f;
        if (col >= 0 && col < 6 && row >= 0 && row < 5) {
            if (D_808011B8_chcoderoombits[row][col].letter != 0xFF && chcoderoombits_processTileInput(actor, &D_808011B8_chcoderoombits[row][col])) {
                func_80101FDC(actor, 5);
                chcoderoombits_resetCodeProgress(actor);
            }
        }
    }
}

s32 chcoderoombits_isCodeUnavailable(Actor *arg0, Struct_chcoderoombits_Code *arg1) {
    switch (arg1->unk4) {
        case 1:
            if (arg1->unkA) {
                if (!cheat_isLocked(arg1->unk6)) {
                    return TRUE;
                }
            } else {
                if (!cheat_isUnavailable(arg1->unk6)) {
                    return TRUE;
                }
            }
            break;
        case 2:
            if (_gcfrontend_isEntryFlagSet(arg1->unk6)) {
                return TRUE;
            }
            break;
        case 3:
            if (flag_getValue(0xC0C)) {
                return TRUE;
            }
            break;
    }
    return FALSE;
}

void chcoderoombits_updateTileAnimations(Actor *arg0) {
    Struct_chcoderoombits *mem;
    ActorMarker *marker;
    s32 temp_s3;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    marker = arg0->marker;
    temp_s3 = mapModel_getSectionId(0);
    for (i = 0; i < 26; i++) {
        switch (mem->unk1C[i].unk8) {
            case 0:
                mem->unk1C[i].unk0 = 0.0f;
                break;
            case 1:
                if (timer_reachedValueInc(&mem->unk1C[i].unk4, 0.2f)) {
                    mem->unk1C[i].unk8 = 2;
                }
                mem->unk1C[i].unk0 = ml_map_f(mem->unk1C[i].unk4, 0.0f, 0.2f, 0.0f, 1.0f);
                break;
            case 2:
                mem->unk1C[i].unk0 = 1.0f;
                break;
            case 3:
                if (timer_reachedValueInc(&mem->unk1C[i].unk4, 0.6f)) {
                    mem->unk1C[i].unk8 = 0;
                }
                mem->unk1C[i].unk0 = ml_map_f(mem->unk1C[i].unk4, 0.0f, 0.6f, 1.0f, 0.0f);
                break;
        }
        if (temp_s3) {
            _glid_applyRangeCallbacks(temp_s3, i + 1, _chcoderoombits_setTileVertexColor, marker);
        }
    }
}

void chcoderoombits_startTileAnimation(Actor *arg0, s32 arg1) {
    Struct_chcoderoombits *mem;
    f32 fraction;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem->unk1C[arg1].unk8) {
        case 1:
        case 2:
            break;
        case 3:
            mem->unk1C[arg1].unk8 = 1;
            fraction = (0.6f - mem->unk1C[arg1].unk4) / 0.6f;
            mem->unk1C[arg1].unk4 = fraction * 0.2f;
            break;
        case 0:
            mem->unk1C[arg1].unk8 = 1;
            mem->unk1C[arg1].unk4 = 0.0f;
            break;
    }
}

void chcoderoombits_resetTileAnimations(Actor *arg0) {
    Struct_chcoderoombits *mem;
    f32 fraction;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 26; i++) {
        switch (mem->unk1C[i].unk8) {
            case 0:
                break;
            case 1:
                fraction = (0.2f - mem->unk1C[i].unk4) / 0.2f;
                mem->unk1C[i].unk8 = fraction * 0.6f;
                break;
            case 2:
                mem->unk1C[i].unk8 = 3;
                mem->unk1C[i].unk4 = 0.0f;
                break;
            case 3:
                break;
        }
    }
}

void chcoderoombits_setTileVertexColor(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, ActorMarker *arg4) {
    Actor *actor;
    Struct_chcoderoombits *mem;
    Vtx *end;
    u8 color[4];

    actor = actorList_getFromMarker(arg4);
    mem = actor_getAdditionalMem(actor, 0);
    ml_lerpColorBytes(color, arg1->v.cn, D_80801318_chcoderoombits, mem->unk1C[arg0 - 1].unk0);
    for (end = arg1 + arg3; arg1 < end; arg1++, arg2++) {
        ml_vec3u8_copy(arg2->v.cn, color);
    }
}

s32 chcoderoombits_countAvailableCheats(void) {
    s32 i;
    s32 n;

    n = 0;
    for (i = 1; i < 0xD; i++) {
        if (cheat_isAvailable(i) != 0) {
            n++;
        }
    }
    return n;
}
