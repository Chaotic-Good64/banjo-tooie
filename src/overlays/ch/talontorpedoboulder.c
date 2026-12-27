#include "common.h"

typedef struct {
    s16 kind;
    s16 cutscene;
} Struct_chtalontorpedoboulder_Cutscene;

void actor_setScale(Actor *, f32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void _chexploder_queueAtPosition(Actor *, f32[3], s32);
void _chexploder_setAppendageVisibility(Actor *, s32, s32);
void _subaddieaudioquick_playSound(Actor *, f32[3], void *);

s32 chtalontorpedoboulder_getModelId(u8 *arg0);
s32 chtalontorpedoboulder_getCutsceneId(Actor *this);

void func_80102EC0(Actor *);
void func_80105834(Actor *);
void chtalontorpedoboulder_draw(s32 arg0, s32 arg1);
void *func_80108ED0();
void chtalontorpedoboulder_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtalontorpedoboulder_eventHandler(Actor *this, s32 event, s32 arg2);

s32 D_80800240_chtalontorpedoboulder[29] = {
    0x04100016, 0x8000001D, 0x09DD002B, 0x08000A00, 0x00220180, 0x02000480, 0x06000015, 0x00000026,
    0x00190000, 0x0007002D, 0x00320064, 0x0020DEA7, 0x71C0000A, 0xFF9C0019, 0xFF9C0064, 0x004B0064,
    0x041A0F10, 0x001D092F, 0x00140016, 0x8586002D, 0x01900258, 0x001BFCE0, 0xFDA80022, 0x00B300CC,
    0x00B300B3, 0x001E0032, 0x0032000D, 0x004B0F1A, 0x00000000,
};

ActorData D_808002B4_chtalontorpedoboulder = {
    /*0x0*/ 0x10B,
    /*0x2*/ 0x472,
    /*0x4*/ 0x92A,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ chtalontorpedoboulder_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtalontorpedoboulder_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0xC10,
    /*0x40*/ chtalontorpedoboulder_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808002FC_chtalontorpedoboulder[6] = { 0x001B0013, 0x0413000A, 0x00E60016, 0x6D600001, 0x04E209C4, 0x00000000 };
Struct_chtalontorpedoboulder_Cutscene D_80800314_chtalontorpedoboulder[1] = { { 0, 2 } };
s32 D_80800318_chtalontorpedoboulder[1] = { 0 };

ActorData* chtalontorpedoboulder_getActorData()
{
    return &D_808002B4_chtalontorpedoboulder;
}

void chtalontorpedoboulder_init(Actor *actor) {
    s32 flag = chtalontorpedoboulder_getModelId((u8 *)actor);

    if (flag && flag_getValue(flag)) {
        actor_mark_delete(actor);
    } else {
        actor_setScale(actor, actor->scale * 2.0f);
    }
}

s32 chtalontorpedoboulder_eventHandler(Actor *this, s32 event, s32 arg2) {
    s32 flag;
    s32 cutscene;
    s32 pad;

    switch (event) {
        case 0x40:
            flag = chtalontorpedoboulder_getModelId(this);
            cutscene = chtalontorpedoboulder_getCutsceneId(this);
            _chexploder_queueAtPosition(this, this->position, 0xF);
            func_800BABB8(0, this->position, this->position, this->scale, D_80800240_chtalontorpedoboulder);
            _subaddieaudioquick_playSound(this, this->position, D_808002FC_chtalontorpedoboulder);
            if (flag) {
                flag_setValueTrue(flag);
            }
            if (cutscene != -1) {
                _capod_entrypoint_13(this->marker, NULL, cutscene, 0x10);
                return 1;
            }
            break;
        case 0x90:
            this = actorList_getFromMarker(event_getPointerArg());
            _chexploder_setAppendageVisibility(this, 1, 2);
            _chexploder_setAppendageVisibility(this, 2, 0);
            break;
        default:
            return 0;
    }
    return 1;
}

void chtalontorpedoboulder_draw(s32 arg0, s32 arg1) {
    modelRender_setAppendageVisibility(0x2, 1);
    func_80101870(arg0, arg1);
}

s32 chtalontorpedoboulder_getModelId(u8 *arg0) {
    s32 v = ((u32)*(u16 *)(arg0 + 0x76) >> 7) - 0x32;
    if (v < 0 || v >= 5) {
        return 0;
    }
    return v + 0x3EF;
}

s32 chtalontorpedoboulder_getCutsceneId(Actor *this) {
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_80800314_chtalontorpedoboulder[i].kind == (s32)this->unk74_7 - 0x32) {
            return D_80800314_chtalontorpedoboulder[i].cutscene;
        }
    }
    return -1;
}
