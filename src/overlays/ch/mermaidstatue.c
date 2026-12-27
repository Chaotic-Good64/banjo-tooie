#include "common.h"
#include "gameflags.h"

s32 chmermaidstatue_getPuzzleOrder(void);
void chmermaidstatue_checkInput(Actor *);
void mapModel_setAppendageVisibility(s32, s32);

typedef struct {
    u8 pad0[0x30];
    s32 unk30;
    u8 pad34[0x42];
    u16 unk76;
} Struct_ch_mermaidstatue_arg0;

void chmermaidstatue_update(s32 arg0);
void func_80105834(Actor *);
void chmermaidstatue_actor3C0_draw(Struct_ch_mermaidstatue_arg0 *arg0, s32 arg1);
void *func_80108ED0();
void chmermaidstatue_init(Struct_ch_mermaidstatue_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chmermaidstatue_eventHandler(Actor *, ActorEventId, s32);
void _chdoor_update(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chmermaidstatue_actor3C1_init(s32 arg0);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);

s16 D_80800330_chmermaidstatue[3][6] = {
    { 0, 3, 0, 0, 1, 2 },
    { 1, 0, 2, 0, 3, 3 },
    { 2, 1, 3, 0, 2, 1 },
};

ActorData D_80800354_chmermaidstatue = {
    /*0x0*/ 0x324,
    /*0x2*/ 0x3C0,
    /*0x4*/ 0x6E9,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmermaidstatue_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chmermaidstatue_actor3C0_draw,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmermaidstatue_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2450,
    /*0x40*/ chmermaidstatue_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080039C_chmermaidstatue = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x3C1,
    /*0x4*/ 0x6FF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmermaidstatue_actor3C1_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chmermaidstatue_actor3C0_getActorData()
{
    return &D_80800354_chmermaidstatue;
}
ActorData* chmermaidstatue_actor3C1_getActorData()
{
    return &D_8080039C_chmermaidstatue;
}

void chmermaidstatue_init(Struct_ch_mermaidstatue_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = _subaddiesect_findSection();
    arg0->unk30 = temp_v0;
    _subaddiesect_snapToSection(arg0, temp_v0, 0);
    flag_setMultipleValue(FLAG2_6B1_JRL_MERMAID_PUZZLE_CURRENT_PLAYER_INPUT_1, 0, 3);
    actor_setFlags(arg0, 0x40);
    if (flag_getValue(FLAG_18D_PROGRESS_JRL_MERMAID_PUZZLE_COMPLETE) != 0) {
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 2);
    }
}

void chmermaidstatue_update(s32 arg0) 
{
}

void chmermaidstatue_actor3C0_draw(Struct_ch_mermaidstatue_arg0 *arg0, s32 arg1) {
    modelRender_setAppendageVisibility(3, ((u32) arg0->unk76 >> 7) - 0x31);
    func_80101870(arg0, arg1);
}

s32 chmermaidstatue_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    switch (event) {
        case 0x40:
            chmermaidstatue_checkInput(actor);
            break;
        case 0x95:
            mapModel_setAppendageVisibility(1, chmermaidstatue_getPuzzleOrder() + 1);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 chmermaidstatue_getPuzzleOrder(void) {
    s32 temp_v0;

    if (flag_getValue(FLAG2_6AE_RANDOMISER_JRL_MERMAID_PUZZLE_SET) == 0) {
        temp_v0 = rand_iBounded(0, 3);
        flag_setMultipleValue(FLAG2_6AF_RANDOMISER_JRL_MERMAID_PUZZLE_1, temp_v0, 2);
        flag_setValueTrue(FLAG2_6AE_RANDOMISER_JRL_MERMAID_PUZZLE_SET);
        return temp_v0;
    }
    return flag_getMultipleValue(FLAG2_6AF_RANDOMISER_JRL_MERMAID_PUZZLE_1, 2);
}

void chmermaidstatue_checkInput(Actor *this) {
    s32 input = this->unk74_7 - 0x32;
    s32 order;
    s32 progress = flag_getMultipleValue(FLAG2_6B1_JRL_MERMAID_PUZZLE_CURRENT_PLAYER_INPUT_1, 3);

    if (progress == 6) {
        return;
    }
    order = chmermaidstatue_getPuzzleOrder();
    if (input == D_80800330_chmermaidstatue[order][progress]) {
        progress++;
        flag_setMultipleValue(FLAG2_6B1_JRL_MERMAID_PUZZLE_CURRENT_PLAYER_INPUT_1, progress, 3);
        if (progress == 6) {
            if (!flag_getValue(FLAG_18D_PROGRESS_JRL_MERMAID_PUZZLE_COMPLETE)) {
                soundEffect_play(0x10);
                _capod_entrypoint_13(this->marker, NULL, 0x1E, 0x10);
                event_sendToActorsOfType(0x3C1, 7, 0);
                flag_setValueTrue(FLAG_18D_PROGRESS_JRL_MERMAID_PUZZLE_COMPLETE);
            }
        } else {
            soundEffect_play(0xE);
        }
    } else {
        flag_setMultipleValue(FLAG2_6B1_JRL_MERMAID_PUZZLE_CURRENT_PLAYER_INPUT_1, 0, 3);
        soundEffect_play(0xF);
    }
}

s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setPreset(Actor*, u32);
void _chdoormake_setMotionSpeed(Actor*, f32);
void _chdoormake_entrypoint_6(Actor*, s32);

void chmermaidstatue_actor3C1_init(s32 arg0) {
    if (_chdoormake_openToOffset(arg0, 0, 90.0f, 400.0f, 1, 0x18D) != 0) {
        _chdoormake_setPreset(arg0, 0xD);
        _chdoormake_setMotionSpeed(arg0, 2.0f);
        _chdoormake_entrypoint_6(arg0, 0x40400000);
    }
}
