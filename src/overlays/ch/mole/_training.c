#include "ch/mole_training.h"
#include "gameflags.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s8 unk4;
    s8 unk5;
    s16 unk6;
} Struct_chmole_training_Entry;

extern u32 _chmole_training_selectOption;

s32 _sumole_updateDialog(Actor *, s16, s32, s32);
void _sumole_setPlayerControlState(Actor *, s32);
s32 _sumole_isPlayerNear(Actor *, s32, s32, s32);
s32 _sumole_isPlayerNearDialog(Actor *, s32, f32);

void chmole_training_updateProximity(Actor *arg0);
void chmole_training_setProgress(Actor *actor);
void chmole_training_setOptions(Actor *actor, OptionState *options);
void chmole_training_setOptionLabels(Actor *actor, OptionState *options, s32 count);
void chmole_training_startOptions(Actor *arg0, u32 arg1, u32 arg2);
void chmole_training_updateOptions(Actor *arg0);
void chmole_training_setReturnState(Actor *actor);
void func_80800C28_chmole_training(Actor *actor);
void chmole_training_resetTraining(Actor *actor);

void chmole_training_update(Actor *actor);
void chmole_training_draw(Actor *actor, GraphicsBuffers *arg1);
void chmole_training_free(Actor* arg0);
void chmole_training_init(Actor *arg0);

Struct_chmole_training_Entry D_80800E30_chmole_training[27] = {
    { -1, -1, -1, -1, 0 },
    { -1, -1, -1, -1, 0 },
    { -1, -1, -1, -1, 0 },
    { -1, -1, -1, -1, 0 },
    { -1, -1, -1, -1, 0 },
    { -1, -1, -1, -1, 0 },
    { -1, -1, -1, -1, 0 },
    { -1, -1, -1, -1, 0 },
    { -1, -1, -1, -1, 0 },
    { -1, -1, -1, -1, 0 },
    { 0xD59, 0xD59, 10, 60, 0 },
    { 0xD5A, 0xD5A, 5, 64, 0 },
    { 0xD5D, 0xD5D, 13, 69, 0 },
    { 0xD62, 0xD62, -1, -1, 0 },
    { 0xD5B, 0xD5B, -1, -1, 0 },
    { 0xD5C, 0xD5C, -1, -1, 0 },
    { 0xD60, 0xD60, -1, -1, 0 },
    { 0xD61, 0xD61, -1, -1, 0 },
    { 0xD5E, 0xD5E, -1, -1, 0 },
    { 0xD5F, 0xD5F, -1, -1, 0 },
    { 0xD52, 0xD52, -1, -1, 0 },
    { 0xD53, 0xD53, -1, -1, 0 },
    { 0xD54, 0xD54, -1, -1, 0 },
    { 0xD55, 0xD55, -1, -1, 0 },
    { 0xD56, 0xD56, -1, -1, 0 },
    { 0xD57, 0xD57, -1, -1, 0 },
    { 0xD58, 0xD58, -1, -1, 0 },
};

s16 D_80800F08_chmole_training[4] = { 10, 21, 22, 0 };
s16 D_80800F10_chmole_training[4] = { 11, 12, 26, 0 };
s16 D_80800F18_chmole_training[4] = { 23, 24, 25, 0 };
s16 D_80800F20_chmole_training[2] = { 20, 13 };
s16 D_80800F24_chmole_training[2] = { 14, 15 };
s16 D_80800F28_chmole_training[2] = { 16, 17 };
s16 D_80800F2C_chmole_training[2] = { 18, 19 };

ActorData D_80800F30_chmole_training = {
    /*0x0*/ 0x2EA,
    /*0x2*/ 0x1A9,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmole_training_update,
    /*0x10*/ NULL,
    /*0x14*/ chmole_training_draw,
    /*0x18*/ 0x1F4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0xA,
    /*0x26*/ 0x4,
    /*0x28*/ chmole_training_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmole_training_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chmole_training_free(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 0U) != NULL)
    {
        _gcnewoption_freeActor((OptionState*)arg0, 0U);
    }
}

void chmole_training_draw(Actor *actor, GraphicsBuffers *arg1) {
    u32 state = actor->unk70_10;

    if (state == 5 || state == 7 || state == 6) {
        _gcnewoption_draw(actor_getAdditionalMem(actor, 0), arg1);
    }
}

void chmole_training_update(Actor *actor) {
    s8 ability;

    if (actor->unk3C != NULL) {
        switch (actor->unk70_10) {
            case 1:
                chmole_training_updateProximity(actor);
                break;
            case 2:
                chmole_training_setProgress(actor);
                break;
            case 3:
                actor->unk70_10 = 4;
                break;
            case 4:
                chmole_training_updateOptions(actor);
                break;
            case 5:
                _gcnewoption_update(actor_getAdditionalMem(actor, 0));
                break;
            case 7:
                _gcnewoption_freeActor((OptionState *)actor, 0);
                if (D_80800E30_chmole_training[(s32)actor->unk54].unk4 != -1 && !ability_getValue(D_80800E30_chmole_training[(s32)actor->unk54].unk4)) {
                    func_80101FDC(actor, 8);
                } else {
                    func_80101FDC(actor, 0xA);
                }
                break;
            case 6:
                _gcnewoption_freeActor((OptionState *)actor, 0);
                func_80101FDC(actor, 0xB);
                break;
            case 10:
                if (_sumole_updateDialog(actor, D_80800E30_chmole_training[(s32)actor->unk54].unk2, -1, 0)) {
                    _sumole_setPlayerControlState(actor, 0);
                    func_80101FDC(actor, 0xC);
                }
                break;
            case 9:
                chmole_training_setReturnState(actor);
                break;
            case 11:
                func_80800C28_chmole_training(actor);
                break;
            case 12:
                chmole_training_resetTraining(actor);
                break;
            case 13:
                _sumole_setPlayerControlState(actor, 0);
                actor->unk70_10 = 0xC;
                break;
        }
    }
}

void chmole_training_updateProximity(Actor *arg0) {
    switch ((u32) arg0->unk54) {
        case 6:
            if (!flag_getValue(FLAG_053_UNK)) {
                if (_sumole_isPlayerNearDialog(arg0, -1, 350.0f)) {
                    func_80101FDC(arg0, 2);
                }
            } else if ((activePlayer_getTransformationBit() & 0x701) && _sumole_isPlayerNear(arg0, -1, 0, 0)) {
                func_80101FDC(arg0, 2);
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            if ((activePlayer_getTransformationBit() & 0x701) && _sumole_isPlayerNear(arg0, -1, 0, 0)) {
                func_80101FDC(arg0, 2);
            }
            break;
    }
}

void chmole_training_setProgress(Actor *actor) {
    switch ((u32)actor->unk54) {
        case 6:
            if (!flag_getValue(FLAG_053_UNK)) {
                flag_setValue(FLAG_053_UNK, TRUE);
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            _sumole_setPlayerControlState(actor, 3);
            actor->unk70_10 = 3;
            break;
    }
}

void chmole_training_setOptions(Actor *actor, OptionState *options) {
    switch ((u32)actor->unk54) {
        case 1:
            _gcnewoption_setOptionText(options, 0, 0xA);
            _gcnewoption_setOptionText(options, 1, 0x15);
            _gcnewoption_setOptionText(options, 2, 0x16);
            break;
        case 2:
            _gcnewoption_setOptionText(options, 0, 0xB);
            _gcnewoption_setOptionText(options, 1, 0xC);
            _gcnewoption_setOptionText(options, 2, 0x1A);
            break;
        case 4:
            _gcnewoption_setOptionText(options, 0, 0x17);
            _gcnewoption_setOptionText(options, 1, 0x18);
            _gcnewoption_setOptionText(options, 2, 0x19);
            break;
        case 0:
            _gcnewoption_setOptionText(options, 0, 0x14);
            _gcnewoption_setOptionText(options, 1, 0xD);
            break;
        case 3:
            _gcnewoption_setOptionText(options, 0, 0xE);
            _gcnewoption_setOptionText(options, 1, 0xF);
            break;
        case 7:
            _gcnewoption_setOptionText(options, 0, 0x10);
            _gcnewoption_setOptionText(options, 1, 0x11);
            break;
        case 5:
            _gcnewoption_setOptionText(options, 0, 0x12);
            _gcnewoption_setOptionText(options, 1, 0x13);
            break;
    }
}

void chmole_training_selectOption(ActorMarker *marker, OptionState *options, s32 option, s32 event) {
    Actor *actor = actorList_getFromMarker(marker);

    switch (event) {
        case 3:
            switch ((u32)actor->unk54) {
                case 1:
                    actor->unk54 = D_80800F08_chmole_training[option];
                    break;
                case 2:
                    actor->unk54 = D_80800F10_chmole_training[option];
                    break;
                case 4:
                    actor->unk54 = D_80800F18_chmole_training[option];
                    break;
                case 0:
                    actor->unk54 = D_80800F20_chmole_training[option];
                    break;
                case 3:
                    actor->unk54 = D_80800F24_chmole_training[option];
                    break;
                case 7:
                    actor->unk54 = D_80800F28_chmole_training[option];
                    break;
                case 5:
                    actor->unk54 = D_80800F2C_chmole_training[option];
                    break;
            }
            func_80101FDC(actor, 7);
            break;
        case 0:
            chmole_training_setOptions(actor, options);
            break;
        case 2:
            func_80101FDC(actor, 6);
            break;
    }
}

void chmole_training_setOptionLabels(Actor *actor, OptionState *options, s32 count) {
    s32 i;

    if (&actor) {}
    _gcnewoption_setTitleTextId(options, (s16)(flag_getValue(FLAG_578_PROGRESS_BOTTLES_ENERGY_RESTORED) ? 0xF : 0x9E));
    for (i = 0; i < count; i++) {
        _gcnewoption_setOptionTextId(options, i, (i & 1) ? 0xD : 0xC);
    }
}

void chmole_training_startOptions(Actor *arg0, u32 arg1, u32 arg2) {
    OptionState *temp_v0;

    _gcnewoption_initActor(arg0, 0U, &_chmole_training_selectOption, 0U, 0x184A);
    temp_v0 = actor_getAdditionalMem(arg0, 0U);
    _gcnewoption_setOptionCount(temp_v0, arg1);
    _gcnewoption_setTotalOptionCount(temp_v0, arg2);
    _gcnewoption_setMode(temp_v0, 0U);
    chmole_training_setOptionLabels(arg0, temp_v0, arg2);
    _gcnewoption_setTitleScroll(temp_v0, 0U, 1U, 3U, 4.0f);
    _gcnewoption_start(temp_v0);
    func_80101FDC(arg0, 5U);
}

void chmole_training_updateOptions(Actor *arg0) {
    switch ((u32) arg0->unk54) {
        case 1:
            chmole_training_startOptions(arg0, 3, 3);
            break;
        case 2:
            chmole_training_startOptions(arg0, 3, 3);
            break;
        case 4:
            chmole_training_startOptions(arg0, 3, 3);
            break;
        case 0:
            chmole_training_startOptions(arg0, 2, 2);
            break;
        case 3:
            chmole_training_startOptions(arg0, 2, 2);
            break;
        case 7:
            chmole_training_startOptions(arg0, 2, 2);
            break;
        case 5:
            chmole_training_startOptions(arg0, 2, 2);
            break;
        case 6:
            func_80101FDC(arg0, 4);
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
            func_80101FDC(arg0, 4);
            break;
    }
}

void chmole_training_setReturnState(Actor *actor) {
    switch ((s32)actor->unk54) {
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        actor->unk54 = (s32)actor->rotation[1];
        actor->unk70_10 = 4;
        break;
    default:
        actor->unk70_10 = 0xB;
        break;
    }
}

void func_80800C28_chmole_training(Actor *actor) {
    actor->unk70_10 = 0xD;
}

void chmole_training_resetTraining(Actor *actor) {
    actor->unk54 = (s32)actor->rotation[1];
    actor->unk70_10 = 1;
}

void chmole_training_init(Actor *arg0) {
    arg0->unk54 = (f32) (s32) arg0->rotation[1];
    _sumole_init(arg0, 1U);
}

ActorData* chmole_training_getActorData()
{
    return &D_80800F30_chmole_training;
}
